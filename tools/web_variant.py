"""Builds the variant of web/index.html that goes into a firmware build.

Simulation-only parts of the page are enclosed in markers:
  HTML:        <!--sim-->  ...  <!--/sim-->
  JavaScript:  //sim:begin  ...  //sim:end   (each on its own line)
Without simulation they are removed with their content, so a normal firmware contains no simulation UI;
with simulation only the markers go.

Used by tools/build_web.py (PlatformIO pre-build) and by the UI tests:
  python tools/web_variant.py [--sim] [input]   -> writes the variant to stdout (input defaults to web/index.html)
"""
import os
import re
import sys

BLOCK = re.compile(r"<!--sim-->.*?<!--/sim-->|^[ \t]*//sim:begin[^\n]*\n.*?^[ \t]*//sim:end[^\n]*\n?", re.S | re.M)
MARKER = re.compile(r"<!--/?sim-->|^[ \t]*//sim:(begin|end)[^\n]*\n?", re.M)
FLAG = "BUMBLEBXX_SIMULATION"


def variant(html, simulation):
    return MARKER.sub("", html) if simulation else BLOCK.sub("", html)


def simulation_enabled(build_flags):
    """True when the build flags define BUMBLEBXX_SIMULATION (other than =0)."""
    text = " ".join(build_flags) if isinstance(build_flags, (list, tuple)) else str(build_flags or "")
    match = re.search(r"-D\s*" + FLAG + r"(=(\S+))?", text)
    return bool(match) and match.group(2) not in ("0",)


def main(argv):
    simulation = "--sim" in argv
    paths = [a for a in argv if not a.startswith("--")]
    source = paths[0] if paths else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "web", "index.html")
    with open(source, "r", encoding="utf-8") as handle:
        text = handle.read()
    sys.stdout.reconfigure(encoding="utf-8", newline="\n")
    sys.stdout.write(variant(text, simulation))


if __name__ == "__main__":
    main(sys.argv[1:])
