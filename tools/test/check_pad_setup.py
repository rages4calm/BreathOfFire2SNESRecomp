#!/usr/bin/env python3
"""The Companion's guided controller setup reaches the game: controller-mappings.txt beside config.ini moves a button.

usage: check_pad_setup.py --exe build-lua/BreathOfFire2SNESRecomp.exe --rom ROM --data EMPTY_DIR

The engine's scripted runs press buttons on a virtual controller. The first run has no file and the button is the usual one; in the
second the file says that the buttons are the other way round, and the game must believe it. No window, no sound.
"""
import argparse, ctypes as c, os, re, subprocess
from pathlib import Path


class Desc(c.Structure):   # SDL_VirtualJoystickDesc
    _fields_ = [("version", c.c_uint32)] + [(n, c.c_uint16) for n in ("type", "pad", "vendor", "product", "naxes", "nbuttons", "nballs", "nhats",
                "ntouch", "nsensors", "pad2", "pad3")] + [("bmask", c.c_uint32), ("amask", c.c_uint32), ("name", c.c_char_p)] + [(f"p{i}", c.c_void_p) for i in range(11)]


class Guid(c.Structure):
    _fields_ = [("data", c.c_uint8 * 16)]


def guid_of_test_pad(dll):
    """The engine's virtual controller as SDL identifies it (snesrecomp host_main.c, OverlaySelftestPadAttach)."""
    s = c.CDLL(str(dll))
    s.SDL_GetJoystickGUIDForID.restype, s.SDL_GetJoystickGUIDForID.argtypes = Guid, [c.c_uint32]
    s.SDL_AttachVirtualJoystick.restype, s.SDL_AttachVirtualJoystick.argtypes = c.c_uint32, [c.POINTER(Desc)]
    s.SDL_Init.argtypes, s.SDL_Init.restype = [c.c_uint32], c.c_bool
    assert s.SDL_Init(0x200)
    d = Desc(version=c.sizeof(Desc), type=1, naxes=6, nbuttons=15, name=b"snesrecomp self-test pad")
    pad = s.SDL_AttachVirtualJoystick(c.byref(d))
    assert pad, "no virtual controller"
    out = bytes(s.SDL_GetJoystickGUIDForID(pad).data).hex()
    s.SDL_Quit()
    return out


def run(a, script):
    env = dict(os.environ, SDL_AUDIODRIVER="dummy", SDL_VIDEODRIVER="dummy")
    r = subprocess.run([str(Path(a.exe).resolve()), "--no-launcher", "--rom", a.rom, "--data-dir", a.data, "--unpaced", "--script", str(script)], env=env,
                       capture_output=True, text=True, timeout=120, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    log = r.stdout + r.stderr
    return dict(re.findall(r"pad '(\w+)' released: pad1=(\w+)", log)), "using controller-mappings.txt" in log, log


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for name in ("--exe", "--rom", "--data"): ap.add_argument(name, required=True)
    a = ap.parse_args()
    data = Path(a.data)
    data.mkdir(parents=True, exist_ok=True)
    script = data / "pad.txt"
    script.write_text("wait 200\npad a 10\nwait 30\npad b 10\nwait 30\nquit\n")
    before, used, log = run(a, script)
    assert set(before) == {"a", "b"} and before["a"] != before["b"] and "000" not in before.values() and not used, log[-1500:]
    guid = guid_of_test_pad(Path(a.exe).resolve().parent / "SDL3.dll")
    crc = guid[6:8] + guid[4:6]
    line = f"{guid[:4]}0000{guid[8:]},Mixed up,a:b1,b:b0,x:b2,y:b3,back:b4,start:b6,crc:{crc},platform:Windows,"
    (data / "controller-mappings.txt").write_text(line + "\n")
    after, used, log = run(a, script)
    assert used and (after.get("a"), after.get("b")) == (before["b"], before["a"]), f"{before} {after}\n{log[-1500:]}"
    print(f"PASS the game plays by the setup made in the Companion: A and B {before} became {after}")


if __name__ == "__main__":
    main()
