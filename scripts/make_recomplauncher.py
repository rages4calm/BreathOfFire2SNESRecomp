"""make_recomplauncher.py DEFAULT_INI OUT_JSON

Writes recomplauncher.json for the ready-built release. RecompLauncher checks the player's USA ROM by size and CRC32
(read from rom_identity.txt), then opens the Companion with it. The Companion and the game keep everything in RecompLauncher's
data folder (RECOMPLAUNCHER_DATA, launcher/RecompLauncherHome.cs), which an update never replaces. There are no "settings"
here: the Companion has them all, and two places would undo each other. "new" is the game's own first-run config.ini, so a setting
changed before the first start does not leave a partial file. Only {data}/saves is listed as saves: saves can be
uploaded, and the RetroAchievements sign-in file must never be.
"""
import configparser
import json
import re
import sys
from pathlib import Path

ROM_SIZE = 3145728


def crc32():
    text = (Path(__file__).resolve().parents[1] / "rom_identity.txt").read_text(encoding="utf-8")
    return re.search(r"^\s*expected_crc32\s*[=:]\s*\"?([0-9A-Fa-f]{8})", text, re.M).group(1).lower()


def main(default_ini, out):
    cp = configparser.ConfigParser(interpolation=None, strict=False, delimiters=("=",))
    cp.optionxform = str
    with open(default_ini, encoding="utf-8") as f:
        cp.read_file(f)
    new = {f"{s}/{k}": " ".join(v.split()) if s in ("KeyMap", "GamepadMap") else v.strip()
           for s in cp.sections() for k, v in cp.items(s)}

    manifest = {
        "$schema": "https://recomplauncher.com/schema/recomplauncher.json",
        "format": 1,
        "name": "Breath of Fire II",
        "repo": "rages4calm/BreathOfFire2SNESRecomp",
        "inputs": [{
            "id": "game",
            "label": "Your own Breath of Fire II (USA) cartridge dump for the SNES, .sfc or .smc. It is only read. "
                     "A dump with a 512-byte copier header works too. Other regions and patched ROMs do not.",
            "formats": [{"type": "file", "extensions": ["sfc", "smc"]}],
            "dumps": [{"name": "USA", "size": ROM_SIZE, "crc32": crc32()}],
        }],
        "start": {
            "program": ["Breath of Fire II Companion.exe", "BreathOfFire2-Linux-x64.AppImage", "Breath of Fire II Companion"],
            "args": ["--companion", "--rom", "{input:game}"],
            "opens": "launcher",
        },
        "config": [{"id": "main", "format": "ini", "file": [{"path": "{data}/config.ini"}], "new": new}],
        "saves": ["{data}/saves"],
        "folders": {"saves": [{"path": "{data}/saves"}]},
        "exit_codes": {"0": "ok"},
    }
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        json.dump(manifest, f, indent=2)
        f.write("\n")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
