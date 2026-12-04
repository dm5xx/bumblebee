# Bumblebxx 0.3.0 firmware

Written by `python tools/make_dist.py` (do not edit). Checksums: `SHA256SUMS`.

| Folder | Firmware |
|---|---|
| `normal/` | the regular firmware |
| `simulation/` | the same plus the CI-V simulation (virtual Icom rig, Settings card) for tests |

## Update from the web UI (usual way)

Settings > **Firmware update** > choose `normal/bumblebxx-0.3.0-normal.bin` (or the simulation file) > Install.
The device checks the file, writes it to the free app slot and restarts. If the new firmware does not come up
(running 60 s with Ethernet connected and the web server listening), the device returns to the previous firmware
on the next restart. Settings and rules are kept.

## USB flash (first time with the update layout, or to repair)

Needed once on a device that still has the old single-app partition table (the UI then says it has no update
partition). Settings and rules are kept (same LittleFS offset), still download a backup first (Settings > Backup).

1. USB-serial adapter on the WT32-ETH01 (TX0/RX0, GND, 5 V), IO0 to GND, then reset or power on.
2. In this folder's variant (e.g. `dist/normal`):

```
python -m esptool --chip esp32 --port COM3 --baud 460800 --before no_reset --after no_reset write_flash -z \
  --flash_mode keep --flash_freq keep --flash_size keep 0x1000 usb/bootloader.bin 0x8000 usb/partitions.bin 0xe000 usb/boot_app0.bin 0x10000 usb/firmware.bin
```

   (with PlatformIO's Python: `~/.platformio/penv/Scripts/python.exe ~/.platformio/packages/tool-esptoolpy/esptool.py`
   instead of `python -m esptool`; replace COM3 with your port).
3. Remove IO0 from GND, reset.

`boot_app0.bin` resets the update slot selection (otadata), so the device starts the firmware at 0x10000.
There is no merged single image on purpose: it would overwrite the nvs area between 0x9000 and 0xE000.
