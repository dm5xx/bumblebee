"""Builds both firmware variants and writes the release files to dist/ (checked in).

dist/<variant>/bumblebxx-<version>-<variant>.bin   update file for the web UI (Settings > Firmware update)
dist/<variant>/usb/                                 bootloader, partition table, boot_app0, firmware for a USB flash
dist/README.md, dist/SHA256SUMS

Usage: python tools/make_dist.py [--no-build]
  --no-build  take the existing build output (PLATFORMIO_BUILD_DIR or .pio/build) instead of building.
"""

import hashlib
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DIST = ROOT / "dist"
VARIANTS = {"normal": "wt32_eth01", "simulation": "wt32_eth01_sim"}
MARKER = b"BUMBLEBXX-FIRMWARE:"

# Offsets from the PlatformIO Arduino builder (framework-arduinoespressif32/tools/platformio-build.py,
# FLASH_EXTRA_IMAGES; app offset: platforms/espressif32/builder/main.py ESP32_APP_OFFSET) and partitions.csv.
USB_IMAGES = [
    ("0x1000", "bootloader.bin"),
    ("0x8000", "partitions.bin"),
    ("0xe000", "boot_app0.bin"),
    ("0x10000", "firmware.bin"),
]


def version():
    text = (ROOT / "platformio.ini").read_text(encoding="utf-8")
    match = re.search(r'-DBUMBLEBXX_VERSION=\\"([^"\\]+)\\"', text)
    if not match:
        sys.exit("BUMBLEBXX_VERSION not found in platformio.ini")
    return match.group(1)


def build_dir():
    custom = os.environ.get("PLATFORMIO_BUILD_DIR")
    return Path(custom) if custom else ROOT / ".pio" / "build"


def boot_app0():
    path = Path.home() / ".platformio/packages/framework-arduinoespressif32/tools/partitions/boot_app0.bin"
    if not path.is_file():
        sys.exit(f"missing {path}")
    return path


def firmware_info(image):
    """'<version>:<variant>' after the marker; skips the bare marker constant (followed by '\\0')."""
    start = 0
    while True:
        at = image.find(MARKER, start)
        if at < 0:
            return None
        end = image.find(b"\0", at + len(MARKER))
        info = image[at + len(MARKER):end].decode("ascii", "replace")
        if info:
            return info
        start = at + 1


def sha256(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    no_build = "--no-build" in sys.argv[1:]
    ver = version()
    out = build_dir()
    if not no_build:
        for env in VARIANTS.values():
            print(f"building {env} ...")
            subprocess.run(["pio", "run", "-s", "-e", env], cwd=ROOT, check=True)

    if DIST.exists():
        shutil.rmtree(DIST)
    sums = []
    for variant, env in VARIANTS.items():
        src = out / env
        firmware = src / "firmware.bin"
        image = firmware.read_bytes()
        info = firmware_info(image)
        if image[:1] != b"\xe9" or info != f"{ver}:{variant}":
            sys.exit(f"{firmware}: marker {info!r}, expected {ver}:{variant} (rebuild?)")
        target = DIST / variant
        usb = target / "usb"
        usb.mkdir(parents=True)
        update = target / f"bumblebxx-{ver}-{variant}.bin"
        shutil.copyfile(firmware, update)
        for _, name in USB_IMAGES:
            shutil.copyfile(boot_app0() if name == "boot_app0.bin" else src / name, usb / name)
        for path in [update] + [usb / name for _, name in USB_IMAGES]:
            sums.append(f"{sha256(path)}  {path.relative_to(DIST).as_posix()}")
        print(f"{variant}: {update.relative_to(ROOT).as_posix()} ({len(image)} bytes)")

    (DIST / "SHA256SUMS").write_text("\n".join(sums) + "\n", encoding="utf-8", newline="\n")
    (DIST / "README.md").write_text(readme(ver), encoding="utf-8", newline="\n")


def readme(ver):
    flash = " ".join(f"{offset} usb/{name}" for offset, name in USB_IMAGES)
    return f"""# Bumblebxx {ver} firmware

Written by `python tools/make_dist.py` (do not edit). Checksums: `SHA256SUMS`.

| Folder | Firmware |
|---|---|
| `normal/` | the regular firmware |
| `simulation/` | the same plus the CI-V simulation (virtual Icom rig, Settings card) for tests |

## Update from the web UI (usual way)

Settings > **Firmware update** > choose `normal/bumblebxx-{ver}-normal.bin` (or the simulation file) > Install.
The device checks the file, writes it to the free app slot and restarts. If the new firmware does not come up
(running 60 s with Ethernet connected and the web server listening), the device returns to the previous firmware
on the next restart. Settings and rules are kept.

## USB flash (first time with the update layout, or to repair)

Needed once on a device that still has the old single-app partition table (the UI then says it has no update
partition). Settings and rules are kept (same LittleFS offset), still download a backup first (Settings > Backup).

1. USB-serial adapter on the WT32-ETH01 (TX0/RX0, GND, 5 V), IO0 to GND, then reset or power on.
2. In this folder's variant (e.g. `dist/normal`):

```
python -m esptool --chip esp32 --port COM3 --baud 460800 --before no_reset --after no_reset write_flash -z \\
  --flash_mode keep --flash_freq keep --flash_size keep {flash}
```

   (with PlatformIO's Python: `~/.platformio/penv/Scripts/python.exe ~/.platformio/packages/tool-esptoolpy/esptool.py`
   instead of `python -m esptool`; replace COM3 with your port).
3. Remove IO0 from GND, reset.

`boot_app0.bin` resets the update slot selection (otadata), so the device starts the firmware at 0x10000.
There is no merged single image on purpose: it would overwrite the nvs area between 0x9000 and 0xE000.
"""


if __name__ == "__main__":
    main()
