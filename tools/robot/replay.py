#!/usr/bin/env python3
"""Play a bug again on two builds and say where they part.

  replay.py WHAT --old OLD.exe --new NEW.exe --rom ROM --to FOLDER [--after 10] [--every 4]
  replay.py WHAT --new GAME.exe ...                 one build only: its pictures and what the memory did
  replay.py WHAT --new GAME.exe --middle 21:9 ...   one build in 4:3 and wide: is the middle of the wide picture the console's?

WHAT is one of
  mark-<id>.sav    a mark of the playtest keys or of the robot (src/bof2_playtest.c), in the folder it was written to
  REPORT.zip       a player's F9 report (snesrecomp/docs/PROBLEM_REPORTS.md)
  STATE.sav        any save state; --inputs FILE for buttons, --before 0

The buttons are played, not a film, so the game really runs again: the report that shows the bug in the old build is also the test
of the fix in the new one. Works with player builds. No window, no sound; the two runs go side by side.

FOLDER gets old/ and new/ (pictures, log), compare.png (the old picture above the new one, where they part most) and
result.json. It holds game data: keep it outside the repo. Needs Pillow.

How to read the answer
  only the picture differs     the game did the same on every frame: a fix of the drawing, and it changed nothing else
  the game parts at frame N    from there the buttons may no longer fit; what comes long after proves nothing
  nothing differs              the bug is not in these seconds, or both builds have it
"""
import argparse, bisect, csv, json, os, re, shutil, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / "snesrecomp" / "tools"))
import open_report  # noqa: E402

SHAPES = {"0": 256, "16:9": 342, "21:9": 448, "32:9": 682}
BUTTONS = re.compile(r"(\d+) (\S*)$")
QUIET = dict(SDL_AUDIODRIVER="dummy", SDL_VIDEODRIVER="dummy", SDL_XINPUT_ENABLED="0", SDL_JOYSTICK_HIDAPI="0", SDL_JOYSTICK_RAWINPUT="0",
             SDL_JOYSTICK_DIRECTINPUT="0", SDL_JOYSTICK_WGI="0", SDL_JOYSTICK_GAMEINPUT="0")


def buttons(path, base, last):
    """Lines of an --input-script counted from `base`, with what was held there first."""
    held, out = "-", []
    for line in Path(path).read_text(errors="replace").splitlines():
        m = BUTTONS.match(line)
        if not m: continue
        f = int(m[1]) - base - 1                # the script's frame 1 is the second one after a loaded state
        if f <= 1: held = m[2]
        elif f <= last: out.append(f"{f} {m[2]}")
    return "\n".join([f"1 {held}"] + out) + "\n"


def from_mark(sav, work, after):
    """The newest start this session wrote before the mark, the buttons since, and the settings."""
    d, mark = sav.parent, sav.stem.split("-")[1]
    for log in sorted(d.glob("session-*.txt")):
        text = log.read_text(errors="replace")
        m = re.search(rf"^(\d+) MARK (\w+) .*\bmark-{mark}\.sav.*$", text, re.M)
        if m: break
    else: raise SystemExit(f"no session log names mark-{mark}")
    session, at = log.stem.split("-", 1)[1], int(m[1])
    text = text[:m.end()]
    jumps = [int(j) for j in re.findall(r"^(\d+) RESUME ", text, re.M)]
    since = max([j for j in jumps if j <= at], default=0)
    starts = [(int(b[1]), d / f"mark-{mark}-before.sav") for b in [re.search(rf"^\d+ BEFORE (\d+) mark-{mark}-before\.sav", log.read_text(errors="replace"), re.M)] if b]
    starts += [(int(c[0]), d / c[1]) for c in re.findall(r"^(\d+) CHECK .* (check-\S+\.sav)$", text, re.M)]
    if since: starts.append((since, d / f"resume-{session}-{since}.sav"))
    starts = [s for s in starts if since <= s[0] < at and s[1].exists()]
    config = re.sub(r"(?m)^# config\.ini: ?", "", "\n".join(re.findall(r"^# config\.ini: .*$", text, re.M)))
    setup = dict(re.findall(r"(?m)^# setup: (\w+)=(.*)$", text))      # the robot's; as settings, so that a player build has them too
    forced = {("Gameplay", k): v for k, _, v in (o.partition("=") for o in setup.pop("BOF2_OPTIONS", "").split(",") if o)}
    shape = setup.pop("BOF2_WS", "")
    if shape: forced.update({("Widescreen", "Enabled"): str(int(shape != "0")), **({("Widescreen", "Shape"): shape} if ":" in shape else {})})
    (work / "settings.txt").write_text(open_report.settings(config, forced) if forced else config + "\n", encoding="utf-8")
    note = sav.with_suffix(".txt")
    said = note.read_text(encoding="utf-8-sig", errors="replace").strip() if note.exists() else ""
    x, y = m[0].split()[3:5]
    info = {"said": said, "env": setup, "map": m[2], "place": [int(m[2], 16), int(x, 16), int(y, 16)], "picture": sav.with_suffix(".bmp")}
    if not starts: return dict(info, state=sav, before=0, inputs=None)
    base, state = max(starts)
    source = d / f"inputs-{session}.txt"
    (work / "inputs.txt").write_text(buttons(source, base, at - base + after))
    return dict(info, state=state, before=at - base, inputs=work / "inputs.txt", base=base, recorded=hashes(d / f"hashes-{session}.txt", base, at))


def hashes(path, first, last):
    """The recording's own memory check, once a second: frame -> hash. After a jump back the later one counts."""
    t = {}
    for line in Path(path).read_text().splitlines() if Path(path).exists() else ():
        w = line.split()
        if len(w) > 1 and w[0].isdigit():
            f = int(w[0])
            for k in [k for k in t if k >= f] if t and f <= max(t) else (): del t[k]
            if first < f <= last: t[f] = (w[1], w[5] if len(w) > 5 else "")
    return t


def from_report(zip_, work):
    r = open_report.unpack(zip_, work / "report")
    if (work / "report/settings.txt").exists(): shutil.copy(work / "report/settings.txt", work / "settings.txt")
    text = (work / "report/report.txt").read_text(encoding="utf-8", errors="replace") if (work / "report/report.txt").exists() else ""
    info = {"said": "".join(c for c in text.split("\nTo see it:")[0] if c == "\n" or c.isprintable()).removeprefix("Problem report").strip(), "map": "", "picture": work / "report/picture.png"}
    if r.get("before_frames"): return dict(info, state=work / "report/before.sav", before=int(r["before_frames"]), inputs=work / "report/inputs.txt")
    return dict(info, state=work / "report/state.sav", before=0, inputs=None)


def resolve(what, work, after, before=0, inputs=None):
    if what.suffix == ".zip": return from_report(what, work)
    if re.fullmatch(r"mark-\d+", what.stem) and list(what.parent.glob("session-*.txt")): return from_mark(what, work, after)
    return {"state": what, "before": before, "inputs": inputs, "said": "", "map": "", "picture": None}


def shape(job, wide):
    """SNES pixels across, and a window of that shape (one pixel is 7:6): what was asked for, or the marked picture's own."""
    w = SHAPES.get(wide or "", 0)
    if not w:
        w, p = 448, job["picture"]
        if p and p.suffix == ".bmp" and p.exists(): w = int.from_bytes(p.read_bytes()[18:22], "little")
    return w, (round(w * 7 / 3), 448)


def play(a, name, exe, job, size, work, wide=None):
    out = work / name
    data = out / "run"
    data.mkdir(parents=True)
    forced = {**open_report.HIDDEN, ("Gameplay", "KeysShown"): "3"}   # without the message of the first starts
    if a.middle: forced[("Graphics", "IgnoreAspectRatio")] = "1"        # one dot of the capture is one dot of the game
    wide = wide or a.wide
    if wide: forced.update({("Widescreen", "Enabled"): str(int(wide != "0")), **({("Widescreen", "Shape"): wide} if wide != "0" else {})})
    text = work / "settings.txt"
    (data / "config.ini").write_text(open_report.settings(text.read_text(encoding="utf-8", errors="replace") if text.exists() else "", forced), encoding="utf-8")
    if a.languages: shutil.copytree(a.languages, data / "languages")
    last = job["before"] + a.after * 60
    cmd = [str(exe), "--no-launcher", "--unpaced", "--data-dir", str(data), "--config", str(data / "config.ini"), "--rom", str(a.rom), "--load-state", str(job["state"]),
           "--exit-at-frame", str(last), "--capture-out", str(out), "--capture-size", "%dx%d" % size, "--capture-from", str(max(1, job["before"] - a.back * 60)),
           "--capture-to", str(last), "--capture-every", str(a.every)]
    if job["inputs"]: cmd += ["--input-script", str(job["inputs"])]
    env = {k: v for k, v in os.environ.items() if not k.startswith(("BOF2_", "SNESRECOMP_")) or k == "BOF2_HASH_DUMP"}
    env.update(QUIET, BOF2_DIAG_DIR=str(out / "diagnostics"), SNESRECOMP_STATE_TRACE=str(out / "frames.csv"), SNESRECOMP_WRAM_TRACE_FILE=str(out / "memory.jsonl"))
    env.update(job.get("env") or {})
    with open(out / "game.log", "w") as log:
        r = subprocess.run(cmd, cwd=exe.parent, env=env, stdout=log, stderr=subprocess.STDOUT, timeout=a.timeout,
                           creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0) | getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0))
    if r.returncode or not (out / "frames.csv").exists(): raise SystemExit(f"{name}: the game stopped with code {r.returncode}; see {out / 'game.log'}")
    with open(out / "frames.csv") as f: rows = [(int(x[0]), x[1]) for x in csv.reader(f) if x and x[0].isdigit()]
    return {n: crc for n, crc in rows}


def names():
    t = []
    for line in (HERE / "names.txt").read_text().splitlines():
        if line and line[0] != "#":
            at, size, name = line.split(" ", 2)
            t.append((int(at, 16), int(size, 16), name))
    return sorted(t)


def called(at, table):
    i = bisect.bisect(table, (at, 1 << 30, "")) - 1
    if i >= 0 and at < table[i][0] + table[i][1]: return table[i][2] + (f"+{at - table[i][0]:X}" if at > table[i][0] else "")
    return f"${at:04X}"


CHANGE = re.compile(r'\{"f":(\d+),"adr":"0x(\w+)","old":"0x(\w+)","val":"0x(\w+)"\}')


def changes(path, first, last):
    """What the game wrote in $0000-$1FFF, by frame."""
    t = {}
    with open(path) as f:
        for line in f:
            m = CHANGE.match(line)
            if m and first <= int(m[1]) <= last: t.setdefault(int(m[1]), {})[int(m[2], 16)] = (m[3], m[4])
    return t


def place(path, frame):
    """Map and tile at the end of a frame, from the memory trace: did the buttons lead where the mark was made?"""
    v = dict.fromkeys((0x0C99, 0x0C9A, 0x0E50, 0x0E51), 0)
    with open(path) as f:
        for line in f:
            m = CHANGE.match(line)
            if not m: continue
            if int(m[1]) > frame: break
            if int(m[2], 16) in v: v[int(m[2], 16)] = int(m[4], 16)
    return [v[0x0C99] | v[0x0C9A] << 8, v[0x0E50], v[0x0E51]]


def told(change, table, most=12):
    keep = [(at, v) for at, v in sorted(change.items()) if not 0x1E00 <= at < 0x2000 and at >= 0x40]   # the stacks and scratch say little
    s = ", ".join(f"{called(at, table)} {o}>{n}" for at, (o, n) in keep[:most])
    return s + (f" and {len(keep) - most} more" if len(keep) > most else "") if s else "only scratch memory"


def pictures(old, new):
    from PIL import Image, ImageChops
    out = []
    for p in sorted(new.glob("frame_*.png")):
        q = old / p.name
        if not q.exists(): continue
        x, y = Image.open(q).convert("RGB"), Image.open(p).convert("RGB")
        if x.size != y.size and x.height == y.height: y = y.crop(((y.width - x.width) // 2, 0, (y.width + x.width) // 2, y.height))
        d = ImageChops.difference(x, y) if x.size == y.size else y
        box = d.getbbox()
        if box:
            n = sum(d.convert("L").point(lambda v: 255 if v else 0).histogram()[255:])
            out.append((int(p.stem[6:]), box, n))
    return out


def show(old, new, frame, to):
    from PIL import Image
    im = [Image.open(d / f"frame_{frame:06d}.png").convert("RGB") for d in (old, new)]
    s = Image.new("RGB", (max(i.width for i in im), im[0].height + im[1].height + 8), (255, 0, 255))
    s.paste(im[0], (0, 0)); s.paste(im[1], (0, im[0].height + 8)); s.save(to)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    exe = lambda p: Path(p).resolve()
    ap.add_argument("what", type=exe); ap.add_argument("--old", type=exe); ap.add_argument("--new", type=exe, required=True)
    ap.add_argument("--rom", type=exe, required=True); ap.add_argument("--to", type=exe, required=True)
    ap.add_argument("--after", type=int, default=5, help="seconds after the mark")
    ap.add_argument("--back", type=int, default=10, help="seconds of pictures before the mark (the memory is compared from the start)")
    ap.add_argument("--every", type=int, default=4, help="every how many frames a picture")
    ap.add_argument("--wide", help="another picture shape than the player's: 0, 16:9, 21:9, 32:9")
    ap.add_argument("--middle", choices=("16:9", "21:9", "32:9"), help="compare the build's own 4:3 picture with the middle of this wide one")
    ap.add_argument("--inputs", type=exe); ap.add_argument("--before", type=int, default=0, help="frames from a plain state to the moment")
    ap.add_argument("--languages", type=exe, help="folder with the tester's own translation patches")
    ap.add_argument("--timeout", type=float, default=150)
    a = ap.parse_args()
    if a.to.exists() and any(a.to.iterdir()): raise SystemExit(f"{a.to} is not empty")
    a.to.mkdir(parents=True, exist_ok=True)
    sys.stdout.reconfigure(errors="replace")
    job = resolve(a.what, a.to, a.after * 60, a.before, a.inputs)
    wide, size = shape(job, a.wide)
    if job["said"]: print("said: " + job["said"].splitlines()[0][:300])
    print(f"{job['before']} frames before the moment, {a.after * 60} after, from {job['state'].name}")
    if a.middle: a.old, wide, size = a.new, 256, (256, 224)
    builds = [(n, e) for n, e in (("old", a.old), ("new", a.new)) if e]
    shapes = {"old": ("0", (256, 224)), "new": (a.middle, (SHAPES[a.middle], 224))} if a.middle else {n: (None, size) for n, _ in builds}
    with ThreadPoolExecutor(2) as pool: runs = dict(zip([n for n, _ in builds], pool.map(lambda b: play(a, *b, job, shapes[b[0]][1], a.to, shapes[b[0]][0]), builds)))
    if a.middle: print(f"old is 4:3 here, new is {a.middle}; only the middle 256 dots are compared")
    result = {"what": a.what.name, "map": job["map"], "moment": job["before"], "frames": len(runs["new"]), "crc": runs["new"].get(max(runs["new"]))}
    if job.get("place") and job["before"]:
        for n, _ in builds:
            there = place(a.to / n / "memory.jsonl", job["before"])
            result.setdefault("arrived", {})[n] = there == job["place"]
            if there != job["place"]: print("%s does NOT arrive at the marked place (map %X at %X,%X; the mark: %X at %X,%X): the answer says little" % (n, *there, *job["place"]))
    if job.get("recorded"):
        for n, _ in builds[1:] if a.middle else builds:      # 4:3 keeps fewer sprites in memory
            now = {}
            for p in (a.to / n / "diagnostics").glob("hashes-*.txt"): now.update(hashes(p, job["base"], job["base"] + job["before"]))
            both = [f for f in sorted(job["recorded"]) if f in now]
            same = [any(x == y != "" for x, y in zip(now[f], job["recorded"][f])) for f in both]
            last = max((i for i, s in enumerate(same) if s), default=-1)   # left-over bytes can differ for a while and be gone again
            left = both[last + 1] - job["base"] if last + 1 < len(both) else 0
            result.setdefault("follows", {})[n] = bool(both) and (left or True)
            print(f"{n}: " + ("no second to compare with the recording" if not both else "plays as recorded" if not left
                              else f"leaves the recording at frame {left}, {(job['before'] - left) / 60:.0f} s before the moment"))
    if a.middle:
        pics = pictures(a.to / "old", a.to / "new")
        result["pictures"] = pics
        n = len(list((a.to / "new").glob("frame_*.png")))
        if pics:
            worst = max(pics, key=lambda p: p[2])
            show(a.to / "old", a.to / "new", worst[0], a.to / "compare.png")
            print(f"look at {a.to / 'compare.png'} (4:3 above {a.middle}, frame {worst[0]}, {worst[2]} dots inside {worst[1]})")
        print("ANSWER " + (f"the middle differs on {len(pics)} of {n} pictures" if pics else f"the middle is the console's own on all {n} pictures"))
    elif a.old:
        table = names()
        parts = next((f for f in sorted(runs["new"]) if runs["old"].get(f) != runs["new"][f]), None)
        pics = pictures(a.to / "old", a.to / "new")
        sx, sy = size[0] / wide, size[1] / 224
        result.update(memory_parts=parts, pictures=[(f, [round(b[0] / sx), round(b[1] / sy), round(b[2] / sx), round(b[3] / sy)], n) for f, b, n in pics])
        if parts is None: print(f"the game: the same on all {len(runs['new'])} frames")
        else:
            print(f"the game parts at frame {parts} ({(parts - job['before']) / 60:+.1f} s from the moment)")
            for n in ("old", "new"): print(f"  {n}: " + told(changes(a.to / n / "memory.jsonl", parts, parts).get(parts, {}), table))
        if pics:
            worst = max(pics, key=lambda p: p[2])
            show(a.to / "old", a.to / "new", worst[0], a.to / "compare.png")
            r = result["pictures"]
            box = [f(p[1][i] for p in r) for i, f in enumerate((min, min, max, max))]
            print(f"the picture: differs on {len(pics)} of {len(list((a.to / 'new').glob('frame_*.png')))}, first at frame {pics[0][0]}, inside x {box[0]}-{box[2]}, y {box[1]}-{box[3]} of {wide} x 224")
            print(f"  look at {a.to / 'compare.png'} (old above new, frame {worst[0]})")
        else: print("the picture: the same")
        print("ANSWER " + ("nothing differs" if parts is None and not pics else "only the picture differs" if parts is None else f"the game parts at frame {parts}"))
    for n, _ in builds: (a.to / n / "memory.jsonl").unlink(missing_ok=True)
    (a.to / "result.json").write_text(json.dumps(result, indent=1))


if __name__ == "__main__":
    main()
