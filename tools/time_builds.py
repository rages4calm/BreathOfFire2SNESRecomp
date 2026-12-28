#!/usr/bin/env python3
"""Time two builds on the same play, in turns: processor time of the game's main thread for a frame. Windows only.

  time_builds.py --a OLD.exe --b NEW.exe --rom ROM [--ws 16:9] [--pairs 6] [--frames 3000] STATE.sav ...

Use states tools/train.py did not see. One game at a time; nothing else heavy may run on the PC. Loading is taken off (a
run of 60 frames). Also checks that both builds end with the same machine: the same work RAM on every frame.
No window, no sound.
"""
import argparse, ctypes, hashlib, os, statistics, subprocess, tempfile
from ctypes import wintypes as w
from pathlib import Path

from train import QUIET, command

K = ctypes.WinDLL("kernel32", use_last_error=True)


class ThreadEntry(ctypes.Structure):
    _fields_ = [("size", w.DWORD), ("usage", w.DWORD), ("tid", w.DWORD), ("pid", w.DWORD), ("pri", w.LONG), ("delta", w.LONG), ("flags", w.DWORD)]


K.CreateToolhelp32Snapshot.restype = K.OpenThread.restype = w.HANDLE
K.CreateToolhelp32Snapshot.argtypes = [w.DWORD, w.DWORD]
K.OpenThread.argtypes = [w.DWORD, w.BOOL, w.DWORD]
K.Thread32First.argtypes = K.Thread32Next.argtypes = [w.HANDLE, ctypes.POINTER(ThreadEntry)]
K.GetThreadTimes.argtypes = [w.HANDLE] + [ctypes.POINTER(w.FILETIME)] * 4
K.CloseHandle.argtypes = [w.HANDLE]


def main_thread(pid):
    """The process's only thread, right after its start."""
    snap, e, found = K.CreateToolhelp32Snapshot(4, 0), ThreadEntry(), []
    e.size = ctypes.sizeof(e)
    more = K.Thread32First(snap, ctypes.byref(e))
    while more:
        if e.pid == pid: found.append(e.tid)
        more = K.Thread32Next(snap, ctypes.byref(e))
    K.CloseHandle(snap)
    return K.OpenThread(0x0040, False, found[0])


def run(exe, rom, state, seed, frames, ws, trace=False):
    """Milliseconds of the main thread; with trace, the hash of the state trace instead."""
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as tmp:
        folder = Path(tmp) / "run"
        cmd = command(exe, rom, state, folder, seed, frames)
        env = os.environ | QUIET | {"BOF2_WS": ws}
        if trace: env["SNESRECOMP_STATE_TRACE"] = str(folder / "trace.csv")
        with open(folder / "out.log", "wb") as log:
            p = subprocess.Popen(cmd, cwd=folder, stdin=subprocess.DEVNULL, stdout=log, stderr=log, env=env)
            thread = main_thread(p.pid)
            p.wait(300)
        t = [w.FILETIME() for _ in range(4)]
        K.GetThreadTimes(thread, *map(ctypes.byref, t)); K.CloseHandle(thread)
        assert p.returncode == 0 and f"after {frames} frames" in (folder / "out.log").read_text(errors="replace"), (exe, state, p.returncode)
        if trace: return hashlib.sha256((folder / "trace.csv").read_bytes()).hexdigest()
        return sum((x.dwHighDateTime << 32 | x.dwLowDateTime) / 1e4 for x in t[2:])


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for k in ("--a", "--b", "--rom"): ap.add_argument(k, required=True, type=Path)
    ap.add_argument("--ws", default="16:9"); ap.add_argument("--pairs", type=int, default=6); ap.add_argument("--frames", type=int, default=3000)
    ap.add_argument("states", nargs="+", type=Path)
    a = ap.parse_args()
    exes, rom = (a.a.resolve(), a.b.resolve()), a.rom.resolve()
    faster = total = 0
    for i, state in enumerate(map(Path.resolve, a.states)):
        seed, times = 1000 + i, ([], [])
        same = len({run(e, rom, state, seed, a.frames, a.ws, True) for e in exes}) == 1
        load = [min(run(e, rom, state, seed, 60, a.ws) for _ in range(2)) for e in exes]
        for n in range(a.pairs):
            for k in ((0, 1), (1, 0))[n & 1]:
                times[k].append((run(exes[k], rom, state, seed, a.frames, a.ws) - load[k]) / (a.frames - 60))
        ratio = statistics.median(y / x for x, y in zip(*times))
        faster += sum(y < x for x, y in zip(*times)); total += a.pairs
        print(f"{state.name} {state.parent.parent.name}/{state.parent.name} {a.ws}: {statistics.median(times[0]):.3f} -> {statistics.median(times[1]):.3f} ms a frame, "
              f"{100 * (ratio - 1):+.1f}%  [{min(times[0]):.3f}-{max(times[0]):.3f}] [{min(times[1]):.3f}-{max(times[1]):.3f}]  "
              f"{'same machine on every frame' if same else 'THE GAME DIFFERS'}", flush=True)
    print(f"b was faster in {faster} of {total} pairs")


if __name__ == "__main__":
    main()
