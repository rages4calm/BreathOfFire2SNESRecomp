#!/usr/bin/env python3
"""Profile-guided optimization for the Windows release: play an instrumented build and save which code is busy.

  train.py --exe build-train/BreathOfFire2SNESRecomp.exe --rom ROM --out bof2.profdata STATE.sav ...

1. Configure build-train like a release, with -DSNESRECOMP_PGO=GENERATE, and build it.
2. Run this. Every save state is played with made-up buttons: walking, talking, fighting, menus. Take states from all over
   the game (field, world map, a battle, a shop, the menu), and keep some back to time the result on: tools/time_builds.py.
3. BOF2_PROFILE=<bof2.profdata> scripts/package_release.sh builds the release with it.

Train again after each tools/regen.sh: a profile fits one set of generated C. It is for the compiler that made it, so the
Android build does not use it. The profile names code generated from the ROM: keep it outside the repo.
No window, no sound. Two games at a time.
"""
import argparse, os, random, shutil, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

QUIET = dict(SDL_AUDIODRIVER="dummy", SDL_VIDEODRIVER="dummy", SDL_XINPUT_ENABLED="0", SDL_JOYSTICK_HIDAPI="0", SDL_JOYSTICK_RAWINPUT="0",
             SDL_JOYSTICK_DIRECTINPUT="0", SDL_JOYSTICK_WGI="0", SDL_JOYSTICK_GAMEINPUT="0")
WIDTHS = ("16:9", "0", "16:9", "32:9")


def buttons(seed, frames):
    """Lines of an --input-script: mostly walking, with A to talk and fight, and now and then the menu and back."""
    r, f, out = random.Random(seed), 10, []
    while f < frames:
        what = r.random()
        if what < 0.6:
            out.append(f"{f} {r.choice(('Up', 'Down', 'Left', 'Right'))}"); f += r.randrange(16, 90)
        else:
            out.append(f"{f} {'A' if what < 0.88 else 'B' if what < 0.96 else 'X'}"); f += 5
            out.append(f"{f} -"); f += r.randrange(8, 24)
    return "\n".join(out) + "\n"


def command(exe, rom, state, folder, seed, frames):
    folder.mkdir(parents=True)
    (folder / "buttons.txt").write_text(buttons(seed, frames))
    return [str(exe), "--no-launcher", "--rom", str(rom), "--data-dir", str(folder), "--unpaced", "--load-state", str(state),
            "--input-script", str(folder / "buttons.txt"), "--exit-at-frame", str(frames)]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--exe", required=True, type=Path); ap.add_argument("--rom", required=True, type=Path); ap.add_argument("--out", required=True, type=Path)
    ap.add_argument("--frames", type=int, default=3000); ap.add_argument("states", nargs="+", type=Path)
    a = ap.parse_args()
    exe, raw = a.exe.resolve(), a.exe.resolve().parent / "pgo-raw"
    shutil.rmtree(raw, ignore_errors=True)
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as tmp:
        def play(i):
            folder = Path(tmp) / str(i)
            cmd = command(exe, a.rom.resolve(), a.states[i].resolve(), folder, i + 1, a.frames)
            with open(folder / "out.log", "wb") as log:
                rc = subprocess.run(cmd, cwd=folder, stdin=subprocess.DEVNULL, stdout=log, stderr=log,
                                    env=os.environ | QUIET | {"BOF2_WS": WIDTHS[i % len(WIDTHS)]}).returncode
            text = (folder / "out.log").read_text(errors="replace")
            ok = rc == 0 and f"after {a.frames} frames" in text
            print("ok  " if ok else "FAIL", a.states[i], WIDTHS[i % len(WIDTHS)], "" if ok else f"rc={rc} {text[-400:]}", flush=True)
            return ok
        with ThreadPoolExecutor(2) as pool:
            if not all(pool.map(play, range(len(a.states)))): sys.exit("no profile written: a run failed")
    files = sorted(raw.glob("*.profraw"))
    if not files: sys.exit(f"no counts in {raw}: is this a -DSNESRECOMP_PGO=GENERATE build?")
    subprocess.run(["llvm-profdata", "merge", "-o", str(a.out), *map(str, files)], check=True)
    print(f"{a.out}: {len(a.states)} runs of {a.frames} frames")


if __name__ == "__main__":
    main()
