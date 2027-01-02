<h1 align="center"><img src="docs/images/logo.png" alt="Breath of Fire II Recomp" width="720"></h1>

**Breath of Fire II** (SNES, USA) as a native game for Windows, Linux and Android: widescreen up to 32:9, smooth motion, save anywhere, a Field
Guide, a randomizer, Archipelago, music packs, translations and more than a hundred settings, all changed in the launcher or
**while you play with Esc**. It is built on [snesrecomp](https://github.com/rages4calm/snesrecomp) from your own ROM.

**It plays exactly as the original until you turn something on.** You never edit a file.

[**Download**](https://github.com/rages4calm/BreathOfFire2SNESRecomp/releases/latest) · [**Trailer**](https://www.youtube.com/watch?v=BSvCgMME4ac) · [**Is it supported?**](#is-it-supported) · [Quick start](#quick-start) · [Esc menu](#the-in-game-menu-press-esc) ·
[Features](#features) · [Cheats](#cheats) · [Ryusui's translation](#how-to-play-in-ryusuis-english-translation) · [Definitive Edition](#how-to-play-the-definitive-edition) · [Controls](#controls) · [Launcher](#the-companion-launcher) · [FAQ](#faq) · [Every setting](docs/SETTINGS.md)

**Discord:** `chrono.trigger` (project author) · [**R.A.I.D. — Retro AI Development**](https://discord.gg/Ad9BwSzctP)

<p align="center">
  <a href="https://www.youtube.com/watch?v=BSvCgMME4ac"><img src="docs/images/trailer.jpg" alt="Watch the trailer on YouTube" width="80%"></a><br>
  <a href="https://www.youtube.com/watch?v=BSvCgMME4ac"><b>▶ Watch the trailer</b></a> (3:47)
</p>

<p align="center">
  <img src="docs/images/ultrawide-world.png" alt="The world map in 32:9 ultrawide" width="98%">
</p>
<p align="center">
  <img src="docs/images/battle-32x9.png" alt="A battle in 32:9 with Ryu, Rand, Spar and Nina" width="98%">
</p>

> **You need your own copy of the game.** No ROM data is in this repository or in any release. The recompiled C is
> generated from your own copy and is never committed.

## Is it supported?

**Yes, all of these.** You switch them on in the launcher, on the page **Translations and mods** or on their own page. Never patch your ROM.

| | Supported? | How |
|---|---|---|
| **Ryusui's English translation** (v1.2b) | **Yes, already installed** | Translations and mods: **Turn on** |
| **Definitive Edition** (v2.3), the whole hack | **Yes** | Translations and mods: **Get or add it**. One free download, left packed |
| **The Definitive Edition's rules** with the original story | **Yes, built in** | 22 switches on the **Definitive** page |
| **Spanish, French, Portuguese and German translations** | **Yes** | Your own download, added on Translations and mods |
| **Music packs (MSU-1)** | **Yes** | Your own pack, on the **Music** page |
| **Faces and battle screen of the GBA version** | **Yes** | From your own GBA ROM, on **GBA version** |
| **Randomizer, Archipelago, RetroAchievements** | **Yes, built in** | Their own pages |
| **Widescreen up to 32:9, Android, Linux, Steam Deck** | **Yes** | [Quick start](#quick-start) |
| Other hacks, or a ROM that is already patched | **No** | The game needs the plain USA ROM |

### What works together

Pick **one** of the columns to play. Each has its own saves, and you can switch at any time.

| | Original English | Spanish, French | Ryusui's English, Portuguese, German | Definitive Edition |
|---|---|---|---|---|
| Widescreen, save states, rewind, shaders | ✅ | ✅ | ✅ ¹ | ✅ |
| Text speed, random battles, experience, zenny | ✅ | ✅ | ✅ | ✅ |
| Music packs, reduced flashing, bug fixes | ✅ | ✅ | ✅ | ✅ |
| Field Guide, enemy HP, battle speed, stats and timer, smooth motion | ✅ | ✅ | ✅ | ✅ |
| The switches of the Definitive page, such as **Fusion lasts** | ✅ | ✅ | ✅ | already in it |
| Randomizer | ✅ | ✅ | ✅ | ❌ |
| Shop comparison, what you own | ✅ | ✅ | ✅ | ✅ |
| Archipelago, mouse in menus, GBA look, palette packs | ✅ | ✅ | ❌ | ❌ |
| Run | ✅ | ✅ | their own: hold B | its own: hold B |
| RetroAchievements, reading aloud, Definitive names | ✅ | ❌ | ❌ | ❌ ² |

¹ The German world map stays 4:3. ² It has names of its own.

**Not together:** the randomizer and Archipelago (Archipelago wins), and achievements with either of them. **You don't have to remember
this:** what does not fit your choice is **greyed out in the launcher and says why**, and your setting is kept for later.
**To go back** from a translation, open **Translations and mods** and turn on **Original English**. The translation stays added.

<p align="center">
  <img src="docs/images/launcher-mods.png" alt="The launcher page Translations and mods: Ryusui's translation is installed and has a Turn on button, the Definitive Edition has a Get or add it button" width="49%">
  <img src="docs/images/launcher-greyed-out.png" alt="The Gameplay page while Ryusui's translation is on: Run and Battle speed are greyed out, each with the reason" width="49%">
</p>

## Quick start

1. Download `breathoffire2-x.y.z-windows-x64.zip` from the
   [**latest release**](https://github.com/rages4calm/BreathOfFire2SNESRecomp/releases/latest) and unzip it anywhere you can write.
2. Run **Breath of Fire II Companion.exe**, choose your own **Breath of Fire II (USA)** SNES ROM (`.sfc` or `.smc`) and
   press **Play**.
3. Press **Esc** in the game (**Select+L** on a controller) to change settings. Try **Widescreen**, **Run: Hold B** and **Text speed:
   Instant** first.

You need Windows 10 or 11, 64-bit. The Companion also needs Microsoft's free
[.NET 8 Desktop Runtime](https://dotnet.microsoft.com/download/dotnet/8.0) (x64); Windows offers the download if it is
missing. The game itself does not need it: `BreathOfFire2SNESRecomp.exe` asks for the ROM when you start it alone.

Updates come from the Companion's **Updates** page and keep your saves and settings. New versions come out for Windows first; Linux and Android
get one when something there needs fixing.

**Linux and Steam Deck:** open `BreathOfFire2-0.5.20-Linux-x64.AppImage` from [**0.5.20**](https://github.com/rages4calm/BreathOfFire2SNESRecomp/releases/tag/v0.5.20), or unzip
`breathoffire2-0.5.20-linux-x64.zip`. Nothing else has to be installed. It is new: it starts on five distributions in our
tests, and people play it, but we have no Linux PC or Steam Deck ourselves. More in [docs/LINUX.md](docs/LINUX.md).

**Android:** install `breathoffire2-0.5.18-android-arm64.apk` from [**0.5.18**](https://github.com/rages4calm/BreathOfFire2SNESRecomp/releases/tag/v0.5.18) (64-bit ARM, Android 8 or newer). It has
touch controls that change with what you are doing, and nearly every feature of the Windows version. It is new. A player has run
it on an AYANEO Pocket Micro 2; we have no Android device to test on ourselves, so please [say what you find](https://github.com/rages4calm/BreathOfFire2SNESRecomp/issues).
More in [docs/ANDROID.md](docs/ANDROID.md).

## The in-game menu: press Esc

**Esc**, or **Select+L** on a controller, opens the settings over the game. Changes show at once, and picture settings show the
game before and after, side by side.


<table>
  <tr>
    <td width="50%" align="center"><img src="docs/images/esc-gameplay-0.png" alt="Esc menu: Gameplay"><br><b>Gameplay</b></td>
    <td width="50%" align="center"><img src="docs/images/esc-main-0.png" alt="Esc menu: main menu, part 1"><br><b>Main menu, part 1</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/esc-main-1.png" alt="Esc menu: main menu, part 2"><br><b>Main menu, part 2</b></td>
    <td width="50%" align="center"><img src="docs/images/esc-main-2.png" alt="Esc menu: main menu, part 3"><br><b>Main menu, part 3</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/esc-main-3.png" alt="Esc menu: main menu, part 4"><br><b>Main menu, part 4</b></td>
    <td width="50%" align="center"><img src="docs/images/esc-main-4.png" alt="Esc menu: main menu, part 5"><br><b>Main menu, part 5</b></td>
  </tr>
</table>

<details>
<summary><b>Show the other Esc menu pages (13)</b></summary>

<table>
  <tr>
    <td width="50%" align="center"><img src="docs/images/esc-archipelago-0.png" alt="Esc menu: Archipelago"><br><b>Archipelago</b></td>
    <td width="50%" align="center"><img src="docs/images/esc-battles-0.png" alt="Esc menu: Battles"><br><b>Battles</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/esc-comfort-0.png" alt="Esc menu: Comfort"><br><b>Comfort</b></td>
    <td width="50%" align="center"><img src="docs/images/esc-definitive-0.png" alt="Esc menu: Definitive"><br><b>Definitive</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/esc-definitive-1.png" alt="Esc menu: Definitive"><br><b>Definitive</b></td>
    <td width="50%" align="center"><img src="docs/images/esc-fixes-0.png" alt="Esc menu: Fixes"><br><b>Fixes</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/esc-gba-0.png" alt="Esc menu: Gba"><br><b>Gba</b></td>
    <td width="50%" align="center"><img src="docs/images/esc-guide-0.png" alt="Esc menu: Guide"><br><b>Guide</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/esc-mouse-0.png" alt="Esc menu: Mouse"><br><b>Mouse</b></td>
    <td width="50%" align="center"><img src="docs/images/esc-music-0.png" alt="Esc menu: Music"><br><b>Music</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/esc-picture-0.png" alt="Esc menu: Picture"><br><b>Picture</b></td>
    <td width="50%" align="center"><img src="docs/images/esc-randomizer-0.png" alt="Esc menu: Randomizer"><br><b>Randomizer</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/esc-stats-0.png" alt="Esc menu: Stats"><br><b>Stats</b></td>
  </tr>
</table>

</details>


The menu has nearly everything the launcher has. Choosing files (ROM, patches, music), changing keys and updating are in the launcher only.
**[Every setting, its choices and what it does](docs/SETTINGS.md)**

## Features

| | |
|---|---|
| **Picture** | [Widescreen 16:9, 21:9, 32:9](#picture) · 14 shaders (8 on Android) · smooth motion for 75 to 240 Hz · no sprite flicker · palette packs · colour-blind filters |
| **Play** | [Sprint](#play) · instant text · battle speed to 4x · random battles off to 16x · easier or harder enemies · experience to the maximum · zenny to 16x |
| **Saving and time** | [Save states with pictures](#saving-and-time) · rewind · fast-forward · resume where you quit · speedrun timer · lifetime stats |
| **Battles and menus** | [Enemy HP](#battles-and-menus) · cursor memory · shop comparison · clearer descriptions · sorted bag · mouse · GBA look from your own copy |
| **Field Guide** | [Maps with chests](#field-guide) · world map · monsters · shamans · Township · your notes · on a second screen (Android, new) |
| **Definitive Edition and party** | [22 switches for its rules](#definitive-edition-and-party) · change party while you walk · shared experience · damage to 9999 · play on after the ending |
| **New games** | [Randomizer](#randomizer-and-archipelago) · Archipelago multiworld |
| **Sound** | [MSU-1 music packs](#sound-and-reading) · jukebox with all 47 songs · text read aloud · captions |
| **Languages** | [Ryusui's new English](#how-to-play-in-ryusuis-english-translation), installed already · the whole [Definitive Edition](#how-to-play-the-definitive-edition), Spanish, French, Brazilian Portuguese and German, from your own download |
| **Services** | [RetroAchievements](#services) · controllers of every kind, with a guided setup for old joysticks · one-button updates · save backups |

### Picture

- **Widescreen** in 16:9, 21:9, 32:9 or fitted to your screen: more of the towns, dungeons, world map and battle
  grounds, drawn from the game's own maps and tiles. Nothing is stretched or mirrored. Menus and story pictures keep their width
  ([docs/WIDESCREEN.md](docs/WIDESCREEN.md)).
- **Shaders:** CRT Soft, LCD grid, HQ2x to HQ4x, xBRZ, sharp and warm composite, and RetroArch's CRT-Royale,
  crt-guest-advanced, crt-geom, crt-easymode, ScaleFX and Blargg NTSC. Android has the eight that come with the engine, among them CRT soft, LCD, HQx and xBRZ (new there, not tried on a real phone yet).
- **Smooth motion** for 75, 120, 144 and 240 Hz: the map and the characters glide between the game's 60
  pictures a second, with nothing blended ([docs/SMOOTH_MOTION.md](docs/SMOOTH_MOTION.md)).
- **No sprite flicker** when many characters stand in a row.
- **Fit:** TV or square pixels, smoothing, whole-number scaling, blurred borders.
- **Palette packs:** other colours for characters, enemies and dragons, made by people. None comes with
  the game ([docs/PALETTE_PACKS.md](docs/PALETTE_PACKS.md)).
- **Comfort:** less flashing, wavy pictures held still, and colour-blind filters with adjustable strength.
- **Frame pacing** for 60 Hz, other refresh rates and variable refresh screens (G-Sync, FreeSync), and less input lag with run-ahead.

**The original picture and 16:9,** at the same spot.

<p align="center">
  <img src="docs/images/widescreen-compare.png" alt="The same place at 4:3 on the left and at 16:9 on the right" width="98%">
</p>

**Shaders:** none, CRT Soft and CRT-Royale.

<p align="center">
  <img src="docs/images/shader-compare.png" alt="The same spot with no shader, with CRT Soft and with CRT-Royale" width="98%">
</p>

### Play

- **Sprint:** hold B to walk twice as fast, or always run. The original has no such button.
- **Text speed:** original, fast or instant.
- **Battle speed** 2x to 4x: attacks and spells play out faster; menus, messages and music do not.
- **Random battles:** none, 1/4, 1/2, normal, or up to 16 times as many.
- **Better Holy Scarf and Collar:** they really halve or double random battles, whoever in the party wears them. **Smoke stops battles** does
  what its name says for 128 steps. In the original all three do so little that they seem broken.
- **Easier or harder:** **Enemy toughness** (their HP) and **Enemy damage** go from 50% to 300%, bosses too.
- **Experience** up to 64x, or **Max**: 160,000 for everyone, every battle. **Zenny** up to 16x.
- **God mode**: nothing hurts the party, and HP and AP are always full. **Endless items**: what you use is not used up.
- **Skip the dungeon inside the queen** of Tunlan, if you have seen enough of it.
- **Fixes for the original:** a crash at the weapon shop is fixed from the start. Slowdown in busy battles can be removed. Bugs
  that change battles each have a switch: the Ag-Up spell doing nothing, the shamans' luck bonus, Kuwadora,
  Babaruku, and enemies that ignore their own HP and AP ([docs/FIXES.md](docs/FIXES.md)).

### Saving and time

- **Save anywhere:** twelve save-state slots with pictures plus a quick slot, and **Resume** to go on where you quit.
- **Safe saves:** a save at a Dragon God statue is on disk within a second, and the one before is kept.
- **Rewind** through the last 6, 12 or 24 seconds, also out of a battle.
- **Fast-forward** at 2x to 16x or without a limit. The music keeps its normal speed.
- **Speedrun timer** with splits, and **lifetime stats** for each save and for everything you played ([docs/STATS.md](docs/STATS.md)).

<table>
  <tr>
    <td width="50%" align="center"><img src="docs/images/states.png" alt="The save-state menu with pictures"><br><b>Save states</b></td>
    <td width="50%" align="center"><img src="docs/images/rewind.png" alt="The rewind strip"><br><b>Rewind</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/timer.png" alt="The speedrun timer with splits"><br><b>Speedrun timer</b></td>
  </tr>
</table>

### Battles and menus

- **Enemy HP** as a bar, with or without numbers.
- **Cursor memory**: in battle, each member's menu opens on the command, spell or item used last.
- **Shops** show how each member's stats would change and how many of the item you own.
- **Clearer descriptions** with the numbers behind items and spells, and a **bag** that keeps itself in order
  ([docs/BATTLES_AND_MENUS.md](docs/BATTLES_AND_MENUS.md)).
- **Mouse** in the game's own menus, shops and battles ([docs/MOUSE.md](docs/MOUSE.md)).
- **From your own Game Boy Advance copy:** its portraits and its battle screen ([docs/GBA.md](docs/GBA.md)).

<table>
  <tr>
    <td width="50%" align="center"><img src="docs/images/hp_bars.png" alt="A battle with an HP bar for each enemy"><br><b>Enemy HP</b></td>
    <td width="50%" align="center"><img src="docs/images/shop_compare.png" alt="A shop showing how each member would change"><br><b>Shop comparison</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/notes.png" alt="An item description with its numbers"><br><b>Clearer descriptions</b></td>
  </tr>
</table>

### Field Guide

Press **M** or **R3** while you walk. It fills in as you play.

- **Map** of where you have been, with chests, exits and your own notes, and the **world map** you have seen.
- **Monsters** you have fought: strength, weak spots, drops and where they live. The ones you beat before you turned the guide on are filled in from your save.
- **Shamans:** every union for your party, with what it changes. **Township:** who can move in and what they do.
- A short **notice** when someone could still move to your town ([docs/FIELD_GUIDE.md](docs/FIELD_GUIDE.md)).

<table>
  <tr>
    <td width="50%" align="center"><img src="docs/images/guide_map.png" alt="The Field Guide map"><br><b>Map</b></td>
    <td width="50%" align="center"><img src="docs/images/guide_world.png" alt="The Field Guide world map"><br><b>World map</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/guide_monsters.png" alt="The Field Guide monster page"><br><b>Monsters</b></td>
    <td width="50%" align="center"><img src="docs/images/guide_shamans.png" alt="The Field Guide shaman page"><br><b>Shamans</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/guide_township.png" alt="The Field Guide Township page"><br><b>Township</b></td>
  </tr>
</table>

### Definitive Edition and party

- **The hack's rules, numbers and names** as separate switches on the original game, with a small sign for
  each kind of gear in front of its name. The story keeps its original text.
- **Change party** while you walk, almost anywhere. **Shared experience** for members who stay out.
- **Damage up to 9999, stats up to 999,** and playing on after the ending ([docs/DEFINITIVE.md](docs/DEFINITIVE.md)).

<p align="center">
  <img src="docs/images/gear-signs.png" alt="The bag, the weapon shop and a battle's item list with a small sword, dagger, bow, claw, staff or armor sign in front of each piece of gear" width="98%">
</p>

### Randomizer and Archipelago

- **Randomizer:** chests, dressers, sunken chests, shops and enemy drops, by seed. Every seed can be finished, and each keeps
  its own saves ([docs/RANDOMIZER.md](docs/RANDOMIZER.md)).
- **Archipelago:** play with friends across many games. Your items can be in their worlds, and theirs in yours. The client is in
  the game and the Companion guides you into a room ([docs/ARCHIPELAGO.md](docs/ARCHIPELAGO.md)).

<table>
  <tr>
    <td width="50%" align="center"><img src="docs/images/rando.png" alt="A chest in a randomized game"><br><b>Randomizer</b></td>
    <td width="50%" align="center"><img src="docs/images/ap.png" alt="Items sent to and received from another player"><br><b>Archipelago, in a test room</b></td>
  </tr>
</table>

### Sound and reading

- **Music packs:** choose a downloaded MSU-1 pack in the Companion and play. Songs it lacks play the original music. No pack is
  included ([docs/MUSIC.md](docs/MUSIC.md)).
- **Jukebox:** all 47 songs from your own ROM, in the Companion and in the game ([docs/JUKEBOX.md](docs/JUKEBOX.md)).
- **Read aloud (Windows):** a Windows voice reads dialogue, shop talk and battle messages, with or without large captions
  ([docs/READ_ALOUD.md](docs/READ_ALOUD.md)).

<table>
  <tr>
    <td width="50%" align="center"><img src="docs/images/jukebox.png" alt="The jukebox"><br><b>Jukebox</b></td>
    <td width="50%" align="center"><img src="docs/images/captions.png" alt="A dialogue with large captions"><br><b>Read aloud, with captions</b></td>
  </tr>
</table>

### Languages

- **Ryusui's new English is installed already,** one press switches it on. The **whole Definitive Edition**, Spanish, French, Brazilian
  Portuguese and German work from your own download.
- Each language keeps its own saves. [What works together](#what-works-together) is at the top; who made each is in [docs/LANGUAGES.md](docs/LANGUAGES.md).

#### How to play in Ryusui's English translation

It is **already installed**. The game still starts in the original English until you choose it.
**Don't patch your ROM.** The game does it in memory and needs the plain USA ROM.

1. In the Companion open **Translations and mods** and press **Turn on** beside **Ryusui's English translation**. The same button turns it off.
2. Press **Play**. The first start checks itself for about half a minute on a black screen. At *Press Start Button* press
   **Start** (Enter on a keyboard, the START button on Android).

#### How to play the Definitive Edition

ThegreatBen's hack as it is: its new script, music, balance, Patty and all. It is its author's own download, so you get it once:

1. In the Companion open **Translations and mods** and press **Get or add it** beside **Definitive Edition**. Its
   [download page](https://www.romhacking.net/hacks/9157/) opens. Download **version 2.3** and leave it packed (`.7z`).
2. Press the same button again. It finds the file in your **Downloads** folder, adds it and switches the game to it. On Android
   press **2. add it** and pick the file. From then on the button switches it on and off.
3. Press **Play**, and at *Press Start Button* press **Start**, as above.

If you only want its rules with the original story, use the switches on the [Definitive page](#definitive-edition-and-party) instead.

The other translations are added on the same page and chosen on the **Language** page. Problems, and what is switched off in them: [step by step](docs/LANGUAGES.md).

### Services

- **RetroAchievements** in Casual mode, with sign-in in the Companion and in the game
  ([docs/RETROACHIEVEMENTS.md](docs/RETROACHIEVEMENTS.md)).
- **Controllers:** Xbox, PlayStation, Switch and most other pads, plugged in at any time. Fast-forward, rewind and save states can have a
  button of their own, and so can the back buttons of Android handhelds ([docs/CONTROLS.md](docs/CONTROLS.md)).
- **Updates** with one button, and backups of your saves.

## Cheats

There are no Game Genie codes; settings do the same jobs. All are off until you want them.

| I want to... | Setting |
|---|---|
| walk in peace | **Random battles: Off** |
| level up faster, get rich | **Experience** up to **64x** or **Max**, **Zenny** up to **16x** |
| be as strong as can be | **Max stats** for the whole party |
| level everybody at once | **Shared experience** |
| never lose a fight | **God mode** |
| never run out of herbs | **Endless items** |
| get the queen of Tunlan over with | **Skip the dungeon inside the queen** |
| an easier or a harder game | **Enemy toughness** and **Enemy damage**, from 50% to 300% |
| hit harder, grow further | **Uncapped damage** (9999) and **Uncapped stats** (999) |
| never lose progress | **Save states** (Shift+F1 to F4, load with F1 to F4), **Rewind** (F8) |
| skip the waiting | **Fast-forward** (hold Tab), **Battle speed**, **Instant text** |
| find everything | **Field Guide** with **Spoilers** |
| change my party anywhere | **Change party** (E or L3) |

The full list, with an easy set-up in one minute: **[docs/CHEATS.md](docs/CHEATS.md)**

## Controls

| Keyboard | SNES button | | Hotkey | Default |
|---|---|---|---|---|
| Arrow keys | D-pad | | **In-game settings** | **Esc** |
| X | A (confirm) | | Fast-forward (hold) | Tab |
| Z | B (cancel) | | Rewind | F8 |
| S | X (menu) | | Save state, slots 1-4 | Shift+F1 to Shift+F4 |
| A | Y | | Load state, slots 1-4 | F1 to F4 |
| C / V | L / R | | Save-state list, all slots | F7 |
| Enter | Start | | Window or fullscreen | Alt+Enter |
| Right Shift | Select | | Screenshot | Print Screen |
| | | | Field Guide, when it is on | M |
| | | | Change party, when it is on | E |

**On a controller:** **Select+L** opens the settings, **Select+R** the save states, **Select+R3** rewinds. **R3**
opens the Field Guide and **L3** changes the party, when those are on. Everything
can be changed: press **Esc** and open **Controls**, or use the Companion. More in [docs/CONTROLS.md](docs/CONTROLS.md).

## The Companion launcher

**Breath of Fire II Companion** checks your ROM, changes every setting, sets keys and buttons, adds music packs, translations and
palette packs, plays the jukebox, backs up saves and updates the game.


<table>
  <tr>
    <td width="50%" align="center"><img src="docs/images/launcher-definitive.png" alt="Companion: Definitive"><br><b>Definitive</b></td>
    <td width="50%" align="center"><img src="docs/images/launcher-gameplay.png" alt="Companion: Gameplay"><br><b>Gameplay</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/launcher-music.png" alt="Companion: Music"><br><b>Music</b></td>
    <td width="50%" align="center"><img src="docs/images/launcher-play.png" alt="Companion: Play"><br><b>Play</b></td>
  </tr>
</table>

<details>
<summary><b>Show the other launcher pages (25)</b></summary>

<table>
  <tr>
    <td width="50%" align="center"><img src="docs/images/launcher-archipelago.png" alt="Companion: Archipelago"><br><b>Archipelago</b></td>
    <td width="50%" align="center"><img src="docs/images/launcher-audio.png" alt="Companion: Audio"><br><b>Audio</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/launcher-battles-and-menus.png" alt="Companion: Battles-and-menus"><br><b>Battles-and-menus</b></td>
    <td width="50%" align="center"><img src="docs/images/launcher-comfort.png" alt="Companion: Comfort"><br><b>Comfort</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/launcher-controller.png" alt="Companion: Controller"><br><b>Controller</b></td>
    <td width="50%" align="center"><img src="docs/images/launcher-display.png" alt="Companion: Display"><br><b>Display</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/launcher-field-guide.png" alt="Companion: Field-guide"><br><b>Field-guide</b></td>
    <td width="50%" align="center"><img src="docs/images/launcher-filters.png" alt="Companion: Filters"><br><b>Filters</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/launcher-game.png" alt="Companion: Game"><br><b>Game</b></td>
    <td width="50%" align="center"><img src="docs/images/launcher-gba-version.png" alt="Companion: Gba-version"><br><b>Gba-version</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/launcher-hotkeys.png" alt="Companion: Hotkeys"><br><b>Hotkeys</b></td>
    <td width="50%" align="center"><img src="docs/images/launcher-input.png" alt="Companion: Input"><br><b>Input</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/launcher-jukebox.png" alt="Companion: Jukebox"><br><b>Jukebox</b></td>
    <td width="50%" align="center"><img src="docs/images/launcher-keyboard.png" alt="Companion: Keyboard"><br><b>Keyboard</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/launcher-language.png" alt="Companion: Language"><br><b>Language</b></td>
    <td width="50%" align="center"><img src="docs/images/launcher-performance.png" alt="Companion: Performance"><br><b>Performance</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/launcher-randomizer.png" alt="Companion: Randomizer"><br><b>Randomizer</b></td>
    <td width="50%" align="center"><img src="docs/images/launcher-reading.png" alt="Companion: Reading"><br><b>Reading</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/launcher-retroachievements.png" alt="Companion: Retroachievements"><br><b>Retroachievements</b></td>
    <td width="50%" align="center"><img src="docs/images/launcher-save-states.png" alt="Companion: Save-states"><br><b>Save-states</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/launcher-saves.png" alt="Companion: Saves"><br><b>Saves</b></td>
    <td width="50%" align="center"><img src="docs/images/launcher-stats-and-timer.png" alt="Companion: Stats-and-timer"><br><b>Stats-and-timer</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/launcher-tools.png" alt="Companion: Tools"><br><b>Tools</b></td>
    <td width="50%" align="center"><img src="docs/images/launcher-updates.png" alt="Companion: Updates"><br><b>Updates</b></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="docs/images/launcher-widescreen.png" alt="Companion: Widescreen"><br><b>Widescreen</b></td>
  </tr>
</table>

</details>

## FAQ

### Getting it running

**Which ROM works?** Only the unpatched USA version [below](#rom-identity), with or without a 512-byte copier header. The game and the
Companion check it and refuse any other file. Please don't ask where to find one.

**Is this an emulator?** Not in the usual sense. The game's code was translated to C and compiled into a normal program.
Parts that could not be translated safely still run in a built-in interpreter, and the console's picture and sound chips
are recreated in software. How much is native: [docs/NATIVE_CODE.md](docs/NATIVE_CODE.md).

**It freezes at the start of a new game!** It most likely waits. The story begins with about half a minute of black, in the original too. Then an eye
opens and text appears; press **A** to read on, there is no arrow that asks for it. If it still stands after that, please
use **Report a problem**.

**The Companion does not start.** Install the .NET 8 Desktop Runtime ([link](https://dotnet.microsoft.com/download/dotnet/8.0), x64).

**Windows warns about an unknown publisher.** The programs are not signed. Compare the zip with the `.sha256` file on the
release page.

**Is there a version for Android, Linux, Steam Deck or Mac?** Yes, except Mac: see [docs/ANDROID.md](docs/ANDROID.md) and [docs/LINUX.md](docs/LINUX.md).

**How do I update?** Companion, **Updates**. Or unzip the new version over the old one. Settings and saves stay. On Android the page finds updates from 0.5.10
on; from an older version, install the new APK over the app once.

### Saves

**Where are my saves?** In the `saves` folder beside the game, with your settings. If you start it from RecompLauncher,
they are in RecompLauncher's data folder.

**My save is gone!** Three things to check:
1. **Did you switch the language, or turn the randomizer or Archipelago on or off?** Each has its own saves. Switch back and your save is there. The game
   says so when it starts.
2. **Did you unzip a new version into a new folder?** Your saves are in the `saves` folder of the old one. Copy that folder over.
3. **Did you play 0.4.4 or older in Ryusui's English, Portuguese, German or the Definitive Edition?** There, loading a save state could put an older save
   over a newer one. Close the game and look in `saves/en-ryusui`, `saves/pt-BR`, `saves/de` or `saves/en-definitive`: `save.srm.bak` is the save from
   before. Make a copy of both files, then rename `save.srm.bak` to `save.srm`.

**Can I use my old emulator save?** Yes, a normal battery save (`.srm` or `.sav`), also on Android. Choose the language it was made in, then open **Tools**
in the Companion and press **Add a save from an emulator**. It checks the file first and backs up the saves you have. Save states from emulators do not work.

**Can I use a save from the Definitive Edition hack?** In the Definitive Edition here, it should work: switch to it, then add the
save the same way. We have not tried one from an emulator, so keep a copy. The original game cannot read it.

**A setting is greyed out.** It does not work with something you switched on, usually a translation. The row says what. **Translations and
mods**, **What goes together** lists all of it, and its button checks your own settings.

### Playing

**Are there cheats?** Yes, as settings: [Cheats](#cheats).

**Everything looks like the original. Where are the features?** They are off until you turn them on. Press **Esc**.

**Which button is confirm?** The right face button, as on a Super Nintendo pad. **Confirm button** in the settings swaps it for
the Xbox layout.

**How do I change the keys or buttons?** Press **Esc** in the game (**Select+L** on a controller) and open **Controls**. Pick a row, then press the
new key or button.

**How do I fast-forward?** Hold **Tab**. A controller has no button for it until you pick one: Esc, **Controls**, **Fast-forward**.

**No controller is listed in the Companion.** `SDL3.dll` must be beside the game; unzip the whole download again. On a
handheld, switch the controls to gamepad mode.

**My joystick is not recognised, or its buttons are mixed up.** In the Companion, open **Controller**, choose it and press **Set up this controller**. It
asks for one button at a time ([docs/CONTROLS.md](docs/CONTROLS.md#a-joystick-that-is-not-recognised-or-whose-buttons-are-mixed-up)).

**E or L3 does not change the party.** Switch on **Change party** (page Definitive). The party screen needs five members and a home in
Township, and some story moments keep it shut. A message says why.

**The Field Guide does not open.** Switch on **Keep the Field Guide**. It records from then on, and opens while you can walk.

**Is this the Definitive Edition hack?** Both ways work. Its rules, numbers and names are optional switches for the original game. The
whole hack, with its script, music and Patty's return, [runs too](#how-to-play-the-definitive-edition) once you have downloaded it.

**Does it work with Ryusui's translation?** Yes, version 1.2b is installed already. [Here is how to switch it on](#how-to-play-in-ryusuis-english-translation). The
original English text is the default.

**Why are Bolt X and Missile grey although I have the AP?** That is the original game, not a bug. Everyone has a hidden mood from 0 to 255 and starts at 128.
Bolt X and Missile need 175, Cure X 200 and Renew X 250. Mood goes up a little with every battle won, so take the member along in fights. Bleu joins at
level 35 with a mood of 128, so hers are grey at first. With **Shared experience** on, members on the bench get the same mood as the fighters.

### Picture and sound

**Why do some screens go back to 4:3?** Menus and story pictures were drawn for that width. And when a picture cannot be
widened correctly, it is shown as the original rather than drawn wrong.

**Smooth motion does nothing.** It needs a screen faster than 60 Hz, and it is not used together with a shader.

**How do I add music?** Download an MSU-1 pack, then Companion, **Music**, **Import ZIP**. Known packs are listed there and in
[docs/MUSIC.md](docs/MUSIC.md).

**Can I have the GBA version's look?** Yes, its portraits and battle screen, from your own GBA ROM ([docs/GBA.md](docs/GBA.md)). Everything else stays SNES.

### The project

**Is it finished?** Every feature on this page works. The game is still being played through from start to end, and fixes come out as bugs are found: see
[CHANGELOG.md](CHANGELOG.md).

**I found a bug.** Press **F9** in the game, or pick **Report a problem** in the in-game settings (Esc, or Select+L on a controller), and say what is wrong.
The game saves one zip in the `reports` folder: your words, a picture, the last seconds of play and a save state of that moment. Then
[open an issue](https://github.com/rages4calm/BreathOfFire2SNESRecomp/issues/new/choose) and drop the zip into it.

- **Anyone can download a file attached to an issue,** and this one holds a save state of your game. Look inside first if you like: it is an ordinary zip.
- It never holds your ROM. Names, folders and sign-ins are taken out of the settings and the log in it, but what you type stays as you typed it.
- Nothing is ever sent by itself. **Record for reports** in the same menu, or on the Companion's **Game** page, turns the recording off; a report then
  holds only the moment itself.
- On a phone the zip goes to Downloads and the share menu opens (Android 10 and later).

An issue without a zip is welcome too: say which version you have and where you were.

**Was AI used?** Yes. The code, tools and documents were written with Claude. The game's graphics, music and text are Capcom's
originals, read from your own ROM.

**Is there one for the first game?** Yes: [Breath of Fire Recomp](https://github.com/rages4calm/BreathOfFireSNESRecomp).

## ROM identity

| | |
|---|---|
| File | `Breath of Fire II (USA).sfc` |
| Publisher | Capcom |
| Mapping | HiROM, 3 MB (3145728 bytes) |
| Region | USA (North America) |
| CRC32 | `67cdacc5` |
| SHA-256 | `fede9d4aec8c35ed11e2868c3c517bce53ee3e6af724085c92500e99e43e63de` |

## Build

You need CMake, Ninja, clang (llvm-mingw), Python 3 and, for the launcher, the .NET 8 SDK.

```sh
git submodule update --init --recursive
bash tools/regen.sh --rom "/path/to/Breath of Fire II (USA).sfc"
bash tools/shaders/fetch_slang.sh        # optional: the RetroArch shaders
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DSNESRECOMP_LIBRASHADER=ON
cmake --build build -j 8
```

Keep the ROM outside the repository. `.gitignore` blocks it, saves, patches and the generated C from being committed.

The release zip is made with `scripts/package_release.sh` and tested with `scripts/test_release.py`.

## Run

```sh
./build/BreathOfFire2SNESRecomp --rom "/path/to/Breath of Fire II (USA).sfc"
```

`--data-dir <folder>` keeps settings and saves in another folder. `--version` prints the version.

## Layout

| Path | What lives there |
|---|---|
| `recomp/` | Analysis input: `bank*.cfg`, `symbols.toml` |
| `src/` | Host code for this game |
| `src/gen/` | Generated C. Never committed |
| `launcher/` | The Breath of Fire II Companion; `launcher/desktop/` is its Linux program, `launcher/android/` the app with the touch controls |
| `scripts/` | Packaging and release tests |
| `tools/` | `regen.sh`, the headless test route, developer test tools |
| `snesrecomp/` | Framework submodule |

## All documents

| For players | For the curious |
|---|---|
| [Every setting](docs/SETTINGS.md) · [Cheats](docs/CHEATS.md) · [Controls](docs/CONTROLS.md) · [Mouse](docs/MOUSE.md) · [Android](docs/ANDROID.md) · [Linux](docs/LINUX.md) | [How widescreen works](docs/WIDESCREEN.md) · [Smooth motion](docs/SMOOTH_MOTION.md) |
| [Field Guide](docs/FIELD_GUIDE.md) · [Battles and menus](docs/BATTLES_AND_MENUS.md) · [Definitive](docs/DEFINITIVE.md) · [Stats and timer](docs/STATS.md) | [Bugs of the original](docs/FIXES.md) · [Slowdown](docs/LAG.md) |
| [Randomizer](docs/RANDOMIZER.md) · [Archipelago](docs/ARCHIPELAGO.md) · [RetroAchievements](docs/RETROACHIEVEMENTS.md) | [Native code](docs/NATIVE_CODE.md) · [How the options work](docs/OPTIONS.md) |
| [Music packs](docs/MUSIC.md) · [Jukebox](docs/JUKEBOX.md) · [Read aloud](docs/READ_ALOUD.md) · [Languages](docs/LANGUAGES.md) · [GBA look](docs/GBA.md) · [Palette packs](docs/PALETTE_PACKS.md) | [Changes in each version](CHANGELOG.md) · [Libraries and licences](THIRD-PARTY.md) |

## Credits

This project stands on other people's work. Thank you to all of them. Of the hacks, patches, translations and music
packs below only Ryusui's translation is included, with its readme, as the readme allows. Naming them here does not mean their authors endorse this project.

**Fan work the game uses or reimplements**
- [Breath of Fire II Definitive Edition](https://www.romhacking.net/hacks/9157/) by **ThegreatBen**, with
  **chillyfeez** (ASM), **Nitrodon** (data), **Colmines92** (hacking) and **Ryusui** (retranslation). Its rules, numbers, item and
  enemy names are what the Definitive switches bring to the original game. The code here was written new.
- Translations: **Ryusui** and **d4s** (English, included), and from your own patch file **Vegetal Gibber** and **CHRoNo** of Vegetal
  Translations (Spanish), **Elfe Noire**, **Lag**, **Meradrin**, **Baudry**, **Bitos33**, **Crono**, **Fei**, **Hroþgar SCRB**, **Magus**
  and **Noble Bahamut** of Final Translation (French), **Dindo**, **denim**, **Taihen**, **Saty** and **Venom Snake** (Brazilian Portuguese), and
  **d4s**, **Bredator**, **Reaper84**, **Flobo** and **Hydr0x** of Team BOF2 (German). Links: [docs/LANGUAGES.md](docs/LANGUAGES.md).
- GBA Portraits by **GoodLuckTrying**, with **Zarby89** (compression) and **abyssonym** (palettes): the patch can be used directly, and it
  showed which pictures belong where ([docs/GBA.md](docs/GBA.md)).
- MSU-1 music: **Cubear** (the patch whose track numbers all packs use), **Nolan** (the orchestral music), **JUD6MENT** and
  **Craig** (packs). Links: [docs/MUSIC.md](docs/MUSIC.md).

**Contributors to this port**
- [**g8x0**](https://github.com/g8x0): the translations' first start with changed game data, playing on without a sound device, gamepads that lost their place, complete logs, the reason when the game cannot start on
  Android, the layout for unfolded phones, in-game saves kept when a translation loads a save state, records of their own for randomizer games, and more.
- [**TheSparda**](https://github.com/TheSparda): a handheld's own controller that stopped working after sleep on Android.

**Framework and tools**
- [snesrecomp](https://github.com/RetroPortingToolKit/snesrecomp) by **mstan** and contributors, the static recompilation
  framework this port is built on (this project uses [a fork](https://github.com/rages4calm/snesrecomp)).
- **snesrev** ([zelda3](https://github.com/snesrev/zelda3), [smw](https://github.com/snesrev/smw)) and **elzo_d** (LakeSnes),
  whose SNES hardware code the framework builds on.
- [Triforge](https://github.com/Lejiww/Triforge) (MIT): its second screen, by **Ficus117** and **Krystovirus**, showed how to find and use one on Android, and its Files folder, by **Lejiww**, how to show the saves there.
- [SDL](https://github.com/libsdl-org/SDL): window, input and sound. [curl](https://curl.se): the Archipelago connection.
- [**BreathOfFire2-Disassembly**](https://github.com/rages4calm/BreathOfFire2-Disassembly), the project author's own complete disassembly of
  the USA version. It was the map for this port: where the game keeps its enemies, items, spells, shops, chests, maps and script.
  None of its files are copied here.

**Shaders and colours**
- [librashader](https://github.com/SnowflakePowered/librashader), and from libretro's
  [slang-shaders](https://github.com/libretro/slang-shaders): CRT-Royale (**TroggleMonkey**), crt-guest-advanced (**guest(r)**),
  crt-geom (**cgwg**), crt-easymode (**EasyMode**), ScaleFX (**Sp00kyFox**) and the NTSC filter (**blargg**).
- hqx (**Maxim Stepin**) and xBRZ (**Zenju**).
- The GBA screen colour correction: **Pokefan531** and **hunterk**.

**Services**
- [RetroAchievements](https://retroachievements.org), its [rcheevos](https://github.com/RetroAchievements/rcheevos) library and
  the authors of the [Breath of Fire II set](https://retroachievements.org/game/450).
- [Archipelago](https://archipelago.gg), the multiworld randomizer, and its contributors.

Every library with its licence: [THIRD-PARTY.md](THIRD-PARTY.md).

Breath of Fire II is © Capcom. This project is not affiliated with or endorsed by Capcom.

## Community and contact

Discord: **chrono.trigger**

[**R.A.I.D. — Retro AI Development**](https://discord.gg/Ad9BwSzctP) · a Discord for AI-assisted retro reverse-engineering, decomp & recomp. I post my work there; join to discuss this project and the others.

[**Gaia Labs**](https://discord.gg/kmcDSSrYXD) · prefer games the old-fashioned way, with disassembly and ROM hacks? Check out my friends' Discord.

## License

This project's own source is under the license in `LICENSE`. The framework
carries its own terms — see `snesrecomp/LICENSE` and
`snesrecomp/THIRD_PARTY_ATTRIBUTION.md`. Neither covers the game data, which
is not distributed here.
