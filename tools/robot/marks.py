#!/usr/bin/env python3
"""Fixed marks as checks: a bug that was fixed once is played again whenever its code changes.

  marks.py --store FOLDER --rom ROM add NAME MARK --exe FIXED.exe --covers src/a.c,src/b.c [--wide 21:9]
  marks.py --store FOLDER --rom ROM run --exe NEW.exe [NAME ...]          these, or all
  marks.py --store FOLDER --rom ROM run --exe NEW.exe --since v0.5.7      only those whose files changed since that commit
  marks.py --store FOLDER list

add takes a mark, an F9 report or a save state, like replay.py, and keeps the start, the buttons, the settings and pictures of the
fixed build round the moment. Look at those pictures (STORE/NAME/right) before you trust them. run plays the same buttons and
compares: "right" when every picture is the same; "CHANGED" with a picture, the kept one above the new one. A change can be meant:
then add the mark again with the new build.

STORE holds game data: outside the repo. MARK, REPORT and what else add takes are not changed.
"""
import argparse, json, shutil, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import replay

ROOT = Path(__file__).resolve().parents[2]


def options(a, wide, after):
    return argparse.Namespace(rom=a.rom, wide=wide, after=after, back=1, every=20, languages=a.languages, timeout=150, middle=None)


def play(a, box, exe, work):
    """The pictures of one kept mark on a build: a second before the moment to `after` seconds behind it."""
    about = json.loads((box / "about.json").read_text(encoding="utf-8"))
    job = {"state": box / "start.sav", "before": about["before"], "inputs": box / "inputs.txt" if (box / "inputs.txt").exists() else None}
    if (box / "settings.txt").exists(): shutil.copy(box / "settings.txt", work / "settings.txt")
    replay.play(options(a, about["wide"], about["after"]), "now", exe, job, tuple(about["size"]), work)
    return sorted((work / "now").glob("frame_*.png"))


def add(a):
    box = a.store / a.name
    if box.exists(): shutil.rmtree(box) if (box / "about.json").exists() else sys.exit(f"{box} holds something else")
    with tempfile.TemporaryDirectory(prefix="marks-", ignore_cleanup_errors=True) as t:
        t = Path(t)
        job = replay.resolve(a.mark, t, a.after * 60, a.before, a.inputs)
        box.mkdir(parents=True)
        shutil.copy(job["state"], box / "start.sav")
        if job["inputs"]: shutil.copy(job["inputs"], box / "inputs.txt")
        if (t / "settings.txt").exists(): shutil.copy(t / "settings.txt", box / "settings.txt")
        size = replay.shape(job, a.wide)[1]
        (box / "about.json").write_text(json.dumps({"said": job["said"], "map": job["map"], "before": job["before"], "after": a.after, "wide": a.wide,
                                                    "size": size, "covers": [c for c in a.covers.split(",") if c]}, indent=1), encoding="utf-8")
        run = t / "play"; run.mkdir()
        (box / "right").mkdir()
        pics = play(a, box, a.exe, run)
        for p in pics: shutil.copy(p, box / "right" / p.name)
    print(f"kept {a.name}: {len(pics)} pictures in {box / 'right'}; look at them once")


def check(a, box):
    work = Path(tempfile.mkdtemp(prefix=f"mark-{box.name}-"))
    try:
        pics = play(a, box, a.exe, work)
        if [p.name for p in pics] != [p.name for p in sorted((box / "right").glob("*.png"))]: return box.name, "CHANGED: another number of pictures"
        diff = replay.pictures(box / "right", work / "now")
        if not diff: return box.name, "right"
        worst = max(diff, key=lambda d: d[2])
        replay.show(box / "right", work / "now", worst[0], box / "changed.png")
        return box.name, f"CHANGED: {len(diff)} of {len(pics)} pictures, most at frame {worst[0]}, {worst[2]} dots inside {worst[1]}; look at {box / 'changed.png'}"
    except (SystemExit, subprocess.TimeoutExpired) as e: return box.name, f"FAIL {e}"
    finally: shutil.rmtree(work, ignore_errors=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    exe = lambda p: Path(p).resolve()
    ap.add_argument("--store", type=exe, required=True); ap.add_argument("--rom", type=exe); ap.add_argument("--languages", type=exe)
    sub = ap.add_subparsers(dest="do", required=True)
    p = sub.add_parser("add"); p.add_argument("name"); p.add_argument("mark", type=exe); p.add_argument("--exe", type=exe, required=True)
    p.add_argument("--covers", default=""); p.add_argument("--wide"); p.add_argument("--after", type=int, default=2)
    p.add_argument("--before", type=int, default=0); p.add_argument("--inputs", type=exe)
    p = sub.add_parser("run"); p.add_argument("names", nargs="*"); p.add_argument("--exe", type=exe, required=True); p.add_argument("--since")
    sub.add_parser("list")
    a = ap.parse_args()
    sys.stdout.reconfigure(errors="replace")
    if a.do != "list" and not a.rom: ap.error("--rom is needed")
    if a.do == "add": return add(a)
    boxes = {b.parent.name: b.parent for b in sorted(a.store.glob("*/about.json"))}
    about = {n: json.loads((b / "about.json").read_text(encoding="utf-8")) for n, b in boxes.items()}
    if a.do == "list":
        for n, i in about.items(): print(f"{n}: {(i['said'].splitlines() or ['no note'])[0][:120]} | {', '.join(i['covers']) or 'covers no file'}")
        return
    todo = a.names or list(boxes)
    if unknown := [n for n in todo if n not in boxes]: sys.exit(f"no such mark: {unknown}")
    if a.since:
        changed = set(subprocess.run(["git", "diff", "--name-only", a.since], cwd=ROOT, capture_output=True, text=True, check=True).stdout.split())
        todo = [n for n in todo if changed & set(about[n]["covers"]) or not about[n]["covers"]]
    with ThreadPoolExecutor(2) as pool: results = list(pool.map(lambda n: check(a, boxes[n]), todo))
    for n, r in results: print(f"{n}: {r}")
    bad = sum(r != "right" for _, r in results)
    print(f"{'FAIL' if bad else 'PASS'} {len(results) - bad} of {len(results)} marks right, {len(boxes) - len(todo)} not touched")
    sys.exit(bool(bad))


if __name__ == "__main__":
    main()
