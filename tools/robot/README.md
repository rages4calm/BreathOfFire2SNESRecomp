# The robot player

Plays Breath of Fire II by itself, hidden, silent and about 12 times as fast as a person, to find bugs in this port. It uses
the pad only and knows where it is from the game's memory; it does not look at pictures. When something looks wrong it makes a
mark: the same files a person gets with the playtest key B, to be played again on any other build (below).

It needs a build with the Lua bridge and the test tools (`BOF2_LUA_BRIDGE`, tools/playtest/README.md). Nothing of it is in a release.

    python tools/robot/robot.py --exe build-lua/BreathOfFire2SNESRecomp.exe --rom ROM --work DIR --setup original --start SAVE --fast tools/robot/story/04-trout.lua

`SAVE` is a battery save (`.srm`) or a save state (`.sav`) of your own from where the file begins; its first comment says where that
is. A run that gets to its end leaves `DIR/NAME/end.sav` (`NAME`: `--name`), the start of the next file. Several files, or a pattern
such as `story/0[4-6]*.lua`, run one after the other. Begin with the file of the save's own chapter: a goal left out in an earlier
one is tried first and stops the run. `--minutes` (20) is the time for the whole run.

From a new game: `--start new` with `1_newgame`, `2_field`, `3_battle`, `4a_bow` and `4b_cave` of `tools/route/lua`, up to ten years
later. From there to Bow's flight, where `01-coursair.lua` begins, there is no script yet. Files 05 to 10 are rough: every step has
worked, but not always from the file, and some goals need another start (see their first comments).

`DIR` holds saves, pictures and dialogue, which are game data: keep it outside the repo.

| File | What |
|---|---|
| `robot.py` | starts the game in one of the setups, runs the story goal by goal, repeats a failed one, collects the report |
| `player.lua` | the player: walking, doors, travel between maps, talking, choices, shops, inns, party, battles, searching a dungeon |
| `watch.lua` | looks for trouble in every frame: black or frozen picture, blank widescreen sides, impossible numbers, people standing in the black beside a room or cut in half there; lists the ones the port hides |
| `replay.py` | plays a mark, a player's F9 report or a save state again on two builds and says where they part |
| `marks.py` | keeps fixed marks as checks and plays those again whose files changed |
| `names.txt` | work RAM by name, for the answers of `replay.py` |
| `survey.lua` | loads every map once and writes the road atlas (which doors can be reached from where); run once per work folder |
| `story/*.lua` | the story as goals: a name, how to tell that it is done, and what to do |

**Setups** (`--setup`): `original`, `everything` (all comforts, 32:9), `wide`, `rules` (all Definitive Edition rules), `randomizer`,
`ryusui`, `definitive`, `spanish`, `portuguese`, `german`, `gba`. Translations and GBA art come from the tester's own files
(`--patches FOLDER`, `--gba ROM`). `--album` keeps one picture of every place in `DIR/NAME/found/album`.

**Learning.** What it finds out goes to `DIR/memory.json` and is there in the next run: shopkeepers and innkeepers, the best time
for each goal, what failed. A failed goal starts again from its beginning: first more careful, then stronger, last by looking round
by itself. `--fast` learns the way without random battles and with a strong party; the honest run comes after.

**Orders.** `--live --name N` keeps the game open; `robot.py --work DIR --ask N "lua"` gives it one order and prints what happened and
every line of dialogue. `draw(14)` draws the neighbourhood as text.

**From a mark to a proof.** A mark holds the game about two minutes earlier and every button since (`DIR/NAME/marks` for the
robot's, `diagnostics` for a person's), so the bug can be played again instead of described:

    python tools/robot/replay.py DIR/NAME/marks/mark-N.sav --old OLD.exe --new NEW.exe --rom ROM --to FOLDER

It plays the same buttons on both builds, hidden, and says what differs: `only the picture differs`, `the game parts at frame N`
(with the values, by name) or `nothing differs`, and leaves the two pictures one above the other. It also works with a player's F9
report (`.zip`) and with released builds, which need nothing added. The recording has a memory check for every second, so it also
says whether the bug was really played as recorded, or from which second on it was not.

    python tools/robot/replay.py MARK --new GAME.exe --rom ROM --to FOLDER --middle 21:9

runs one build in 4:3 and wide at the same time: the middle of the wide picture must be the console's own, dot for dot.

Once fixed, the mark stays as a check:

    python tools/robot/marks.py --store FOLDER --rom ROM add NAME MARK --exe FIXED.exe --covers src/bof2_widescreen.c
    python tools/robot/marks.py --store FOLDER --rom ROM run --exe NEW.exe --since v0.5.7

`--since` plays only the marks whose files changed. The idea of proving a fix with the report itself comes from Lejiww's
[Triforge](https://github.com/Lejiww/Triforge); no code of it is used.

**Before the first run:** `--start SAVE --survey 0/4`, `1/4`, `2/4`, `3/4`. About half a minute each.
