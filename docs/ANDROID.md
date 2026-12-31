# Android

The same game and the same Companion, as an app. You need your own **Breath of Fire II (USA)** SNES ROM, as on Windows.
Nothing of the game is included.

1. Download `breathoffire2-x.y.z-android-arm64.apk` on the phone or tablet and open it. Android asks once to allow
   installing from your browser or file manager. It needs a 64-bit ARM device with Android 8 or newer.
2. Open **Breath of Fire II**, press **Choose your ROM** and pick your `.sfc` or `.smc` file. The app keeps its own copy.
3. Press **Play**.

It can stand beside the first game's app; they share nothing.

## Touch controls

The buttons say what they do and change with the situation: **Talk** on the field becomes **Select** in menus, and in the save state list the two
are **Load** and **Save**. The stick
is a floating one: put your thumb down near it and push. Hold the phone upright for the game on top and the controls
below, or sideways for the whole screen. An unfolded phone held upright has a layout of its own: the game over the whole
width, and lower, wider controls.

On the opening and the title there is a **START** button. In the original game tapping the picture there does the same.

While you walk, the **Map** button opens the [Field Guide](FIELD_GUIDE.md) on the map of the place you are in, or on the world map. The first tap switches
the guide on, and it records from then on. The game's own World Map item works with **Select**, which is in the panel below.

The **…** button opens the pause panel: settings, save states, rewind, the **Field Guide**, **Change party**, the SNES
Start and Select buttons, touch options (size, vibration and more) and **Move buttons**, where you drag each button where you want
it. **Settings** there is the same menu as Esc on a computer. **Field Guide** and **Change party** work while you walk; the first tap switches them on.

**Two screens?** The [Field Guide can stay on the second one](FIELD_GUIDE.md#on-a-second-screen-android) while you play. New, and not tried on a real device yet.

The phone's **Back** button opens the settings and closes them again. So does the Back button of a handheld with built-in controls.

Tap the picture to use the game's own menus: a tap moves the cursor there and chooses. It can be switched off in the
touch options.

The controls fade when unused, and vanish when you press a button on a connected controller; touch the screen to bring
them back.

## Cheats and multipliers

The app has every cheat and multiplier the Windows version has ([the list](CHEATS.md)).

- **Before you play:** open the app, tap the second box at the top (it says **Play**), choose **Gameplay** and scroll down. The rest is on **Definitive**.
- **While you play:** the phone's **Back** button, or **…** and **Settings**, then **Gameplay**.

<img src="images/cheats-android.png" alt="The app's Gameplay page at phone size, scrolled in four steps: Random battles, Battle speed, Enemy toughness, Enemy damage, Experience, Zenny, Max stats, God mode, Endless items and Skip the dungeon inside the queen" width="100%">

## Saves and updates

The game saves when you leave the app, so a call or an empty battery costs nothing you had already saved in the game.

**Uninstalling the app deletes its saves.** On the Companion's **Saves** page, *Save a copy elsewhere…* first, and *Add
a backup from a file…* brings them back.

**A save from an emulator** (`.srm` or `.sav`): on the **Tools** page, press **Add a save from an emulator**. First choose the language the save was made in:
a save from Ryusui's translation only works in Ryusui's translation. The saves you have are backed up first.

**The app's folders in Android's Files app:** on the **Tools** page, press **Open the saves folder**. Many devices hide that app from the app list; the button
opens it anyway. In its side menu the place is called **Breath of Fire II**, and other apps' file pickers show it too. It has five folders: **Saves**,
**Save backups**, **Music**, **Palette packs** and **Logs**. You can copy, add, rename and delete there. Settings, your ROM and the RetroAchievements
sign-in are not shown. It is new and has not been tried on a real device yet.

- **Close the game first.** While it runs, the saves can only be copied out, because the game writes its own save when it closes.
- The original game's save is `Saves/save.srm`. A translation has a folder of its own, `Saves/en-ryusui` for Ryusui's. `save.srm.fieldguide` beside it is
  the [Field Guide](FIELD_GUIDE.md)'s record of that save, so copy the two together.
- A file with a name that is taken gets a number, such as `save (2).srm`. To replace a save, rename or delete the old one first.
- A backup from a PC can go straight into **Save backups**, zip and all. It is then in the list on the **Saves** page.

The Companion says when there is a new version for Android. Open **Updates**, press **Download in the browser**, and open the file when it is there. Android
installs it over the app, and saves and settings stay. Do not remove the app first. Most releases are for Windows only; the page shows the ones that have an
Android file.

Versions before 0.5.10 never find an update. Install the newer APK over them by hand once. If Android refuses, the file is not from this project's
release page.

## When something goes wrong

**In the game:** open the in-game settings and pick **Report a problem**. It saves one zip with a picture, the last seconds of play and a save state, copies
it to Downloads (Android 10 and later) and opens the share menu. Attach it to a new issue on the
[Issues page](https://github.com/rages4calm/BreathOfFire2SNESRecomp/issues/new/choose). Anyone can download it there. Nobody has tried this on a real phone yet.

**After a crash:**

Open the Companion again and press **Tools**, then **Open** beside **Problem report**. Your phone's share menu opens with
the last error, the end of the game's log, the version and the device model. Send it to yourself or paste it into a report
on the [Issues page](https://github.com/rages4calm/BreathOfFire2SNESRecomp/issues). Nothing is sent by itself.

## What is different from Windows

**Picture filters:** the same shaders as on Windows (CRT, LCD, sharp pixels, warm, HQ2x to HQ4x, xBRZ), on the launcher's
Filters page and in the in-game settings. They need OpenGL ES 3; without it the plain picture stays and a message says so.
They are new and have not been tried on a real phone yet. HQ4x and xBRZ are the heaviest.

Not on Android: keyboard and mouse settings, the Field Guide in a window of its own (a second screen can show it), reading
dialogue aloud (large captions are there), the Companion's jukebox (the one in the in-game settings works), and
installing Breath of Fire II into Archipelago. Joining a room works.

Everything else is there: widescreen, the Definitive switches, translations, music packs, palette packs, the GBA look
from your own copy, the randomizer, RetroAchievements and every cheat.

## Building it

Generate the C first ([README](../README.md#build)), then configure with the Android NDK's toolchain file:

```sh
cmake -S . -B build-android-arm64 -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-26
cmake --build build-android-arm64 -j 8
DEFAULT_CONFIG=<config.default.ini of a Windows release> scripts/package_android.sh
```

`scripts/package_android.sh` says what it needs and how to sign.
