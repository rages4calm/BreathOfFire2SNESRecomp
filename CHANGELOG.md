# Changes

## 0.5.20

For Windows and Linux. Android stays on 0.5.18.

- **New: Compare gear in shops and Show what you own in shops work in the Definitive Edition**, with the hack's own numbers, and in Ryusui's English, Portuguese and German.
  Requested by telmotrooper ([issue 44](https://github.com/rages4calm/BreathOfFire2SNESRecomp/issues/44)).
- **Linux also gets everything since 0.5.6**, such as the shop fix of 0.5.19.

## 0.5.19

For Windows. Android stays on 0.5.18, Linux on 0.5.6.

- **Fixed: Compare gear in shops and Show what you own in shops did nothing in some shops**, among them the ones in Township (Hekkeller, Lemington, Beretta and others).
  They only worked where exactly five or eight things were for sale. Now they work however long the list is. Reported by blacjokr
  ([issue 43](https://github.com/rages4calm/BreathOfFire2SNESRecomp/issues/43)).

## 0.5.18

For Android. Windows stays on 0.5.16, Linux on 0.5.6.

- **New: your saves in Android's own Files app.** In the Companion, on the **Tools** page, press **Open the saves folder**. Saves, backups, music, palette packs and logs are there,
  to copy out or put in, also where the device hides the Files app ([guide](docs/ANDROID.md#saves-and-updates)). Not tried on a real device yet. Requested by beefchief7, after Triforge's by Lejiww.

## 0.5.17

For Android. Windows stays on 0.5.16, Linux on 0.5.6.

- **New: the Field Guide on a second screen.** For a device with two screens, or a screen plugged in: the guide stays on one while you play on the other, and you can
  touch it without stopping the game. **Swap screens** is on the guide itself and in the **...** panel. It is off at first ([guide](docs/FIELD_GUIDE.md#on-a-second-screen-android)).
  **We have no such device, so it has not been tried on one.** Requested by beefchief7. Finding and using the second screen follows Triforge's, by Ficus117 and Krystovirus.
- **Also new on Android, from the Windows versions since 0.5.12:** monsters you beat before you turned the guide on, no more getting stuck after running after Habaruku in
  the Grand Church, no stuck sound when fast-forward or Battle speed switches on, and a new version on a button beside Play.
- Plugging in a touch screen while playing no longer restarts the app.

## 0.5.16

For Windows. Android stays on 0.5.12, Linux on 0.5.6.

- **New: a guided setup for joysticks that are not recognised or whose buttons are mixed up.** In the Companion, on the **Controller** page, choose the joystick
  and press **Set up this controller**. It asks for one button or direction at a time, and the game then plays by that ([guide](docs/CONTROLS.md#a-joystick-that-is-not-recognised-or-whose-buttons-are-mixed-up)).
  Requested by atomicfuthum.
- **The Field Guide fills in the monsters you beat before you turned it on**, also in a save from another copy of the game. The game remembers which enemies you
  have beaten, and the guide now reads that. It does not remember how many, so those have no number. Suggested by beefchief7.
- **Companion:** a new version now shows on a button beside Play until you install or skip it, and the check for updates tries again if the first one fails.
  A tool that takes long has a Stop button, and importing music can no longer close the Companion.

## 0.5.15

For Windows. Android stays on 0.5.12, Linux on 0.5.6.

- **RecompLauncher now opens the Companion** instead of the game, so every setting, translation and tool is there too. Your saves, settings and ROM stay
  where RecompLauncher keeps them and are used as before. Its own short list of settings is gone; the Companion has all of them.
  In RecompLauncher's Big Picture mode the game still starts straight away.

## 0.5.14

For Windows. Android stays on 0.5.12, Linux on 0.5.6.

- **Fixed: a short bit of sound got stuck and repeated when fast-forward or Battle speed switched on**, and the music then jumped ahead by a tenth of a second. Now the
  music plays straight on. With **Music while fast-forwarding** on Mute it fades out instead.

## 0.5.13

For Windows. Android stays on 0.5.12, Linux on 0.5.6.

- **Fixed: nobody could move any more after catching Habaruku in the Grand Church with Run on.** After the second Archer he walks ahead to the trapdoor. Whoever
  ran after him and talked to him on the way was stuck there. Now you can go on: follow him to where he stops and talk to him there. A save state made while
  stuck works again too. Without Run the scene is as it always was. Thanks to Tentamon01 for the report.
- **Companion:** the note at the top of a page no longer blames the translation for greyed-out rows that have another reason, such as a shader.

## 0.5.12

For Windows and Android. Linux stays on 0.5.6.

- **Fixed on Windows: Vertical sync did nothing with Smooth motion on**, on screens of 90 Hz and faster, so the picture tore. Now the setting decides, also with
  Smooth motion: On and Adaptive wait for the screen, Off does not. If waiting slows the game on your screen, it stops waiting by itself after a few seconds.
  With Frame pacing on Variable refresh it never waits. Thanks to Galahaddulac for the report.
- **Fixed on Android: the Map button on the screen did nothing.** It pressed Select, which the game only uses for its World Map item. Now it opens the **Field Guide** on
  the map of the place you are in, or on the world map outside. The guide is off at first; the first tap switches it on, and it records from then on.
  Select is in the **…** panel now, below the Start button. Thanks to amnher for the report.
- **Fixed on Android 10 and older:** the phone's status bar could stay over the top of the picture.

## 0.5.11

For Windows and Android. Linux stays on 0.5.6.

- **Windows: the game needs less of your processor**, 13 to 20% less in our tests, because it is now built with a profile of real play. It plays the same,
  frame for frame.
- **Vertical sync now also works on screens faster than 60 Hz with Smooth motion off**, so the picture should no longer tear there.
- **New: add a save from an emulator.** Companion, **Tools**, **Add a save from an emulator** takes a plain `.srm` or `.sav`. It says so when the file is damaged
  or belongs to another translation, and backs up the saves you have. On Android there was no way to do this. Thanks to beefchief7.
- **Fixed: no translation worked with a ROM that has a copier header** (512 bytes more, often `.smc`). The launcher took the patch, and then the game said
  "No patch for German in the languages folder". Thanks to baumkuchen for the report.
- **Fixed on Android: Field guide and Change party in the touch panel did nothing**, and neither did they on a handheld's back buttons. Now they open, and
  the first tap switches them on. Thanks to amnher for the report.
- **Fixed on Android: the Back button of a handheld with built-in controls** was taken for Select. It opens the settings now.
- **"Open the Field Guide" in the in-game settings** switches the guide on by itself.
- **When the sound device does not open at first**, the game tries again.
- **Widescreen:** in a hack with battle grounds of its own, the ground reaches both edges in the widest picture.

## 0.5.10

For Windows and Android. Linux stays on 0.5.6. Android also gets everything new since 0.5.6, listed below.

- **Fixed: Android never found an update.** The app did not know the name of its own download, so it always said there was none. Now the Companion tells you
  about a new version, and **Updates** has **Download in the browser**; Android then installs it over the app, with saves and settings kept. **It works from this
  version on, so this one has to be installed by hand once.** Thanks to amnher for the report.
- **The Companion moved to the Companion Launcher kit 0.28.0.** On Android and Linux, a file picked with Browse is saved at once, Play stays on the screen when the
  phone is held sideways, and the launcher no longer uses the processor while it does nothing. On Windows, nothing is cut off when Windows' display scaling
  is above 100%, and pages no longer flicker when they change. "Press…" on the Controller page ends by itself instead of waiting for ever, and
  a restore of saves that fails half way puts everything back. Several of these fixes are by g8x0.

## 0.5.9

Windows only. Android and Linux stay on 0.5.6.

- **A slow sound device no longer slows the game.** The game waited for the sound to be played. On a device that plays too slowly the whole game ran slow
  with it: with a device 20% slow, 49 frames a second instead of 60. Now it stops waiting after about two seconds and fits the sound to the device. The
  sound can click for a moment while it does.
- **Smooth motion on screens below 90 Hz:** the toolkit now watches the speed itself and stops waiting for the screen when that slows the game.
- **"Report a problem" (F9) reaches further back:** up to about two minutes of buttons before the report instead of 15 to 30 seconds, so more bugs can be
  played again here.
- **New in the questions and answers:** why Bolt X and Missile can be grey although there is enough AP. It is the original game's hidden mood, not a bug.
  Thanks to ryan7251 for asking.

## 0.5.8

Windows only. Android and Linux stay on 0.5.6.

- **Smooth motion can no longer slow the game on fast screens.** With Smooth motion on, the game waited for the screen before every picture. On some fast
  screens that wait is so long that the game runs at about 50 frames a second instead of 60 and the sound stutters. A player saw this on a 200 Hz screen
  in the Breath of Fire 1 port, and this port waited in the same way. From 90 Hz up the game now keeps its own time. On slower screens it still waits,
  but stops doing so when that costs speed.

## 0.5.7

Windows only. Android and Linux stay on 0.5.6.

- **Wide picture: nobody floats in the black beside a room any more.** In some scenes the game parks people just outside the old 4:3 picture until it is
  their turn. With wide sides one of them stood in the black, for example during the dinner at Kilgore's after the fight with Trout. They now stay out of
  sight until they come in. Thanks to spkpal for the screenshot.

## 0.5.6

For Windows, Linux and Android. Linux and Android also get everything new since 0.5.2, listed below.

- **Android: a handheld's own controller works again after sleep.** Android takes the built-in controller away when the device sleeps and brings it back
  as a new one. The game gave it to player 2, whom this game does not listen to, so the buttons were dead until a restart. Now it goes back to player 1.
  Thanks to TheSparda, who reported it, found the cause and wrote the first fix.
- **New options: Enemy toughness and Enemy damage**, on the Gameplay page. Each goes from 50% to 300%, bosses too. Bosses that change how they fight when
  they are hurt still do it at the same share of their HP.
- **New option: Shared houses**, on the Definitive page. In Township, people who open no shop can live together in one house, so you turn fewer of them
  away. A shop still needs its house alone, as do the one with the cats and the one who keeps things safe. The fifth house takes one person, as before.
  The Field Guide's Town page shows who can still move in. The idea is from the Definitive Edition.
- **Engine fixes by g8x0:** a save state that cannot be written completely no longer replaces the one before it, fast-forward stops when you let go of a
  key with Shift, controllers whose D-pad reports as a stick work, and long messages on the screen wrap.

## 0.5.5

Windows only. Android and Linux stay on 0.5.2.

- **Change every key and controller button inside the game.** Press Esc (Select+L on a controller) and open **Controls**. It lists the Super Nintendo
  buttons, fast-forward, rewind, the settings, the save-state list, save and load state 1, Change party and the Field Guide, each with its key and its
  gamepad button. Pick one and press the new one: it counts at once and is saved. Two buttons that want the same place swap, and "Everything back to
  default" undoes it all. Until now this was only in the Companion, which RecompLauncher does not open.
- **The first few starts say where the settings are** and which key fast-forwards.
- The Companion's Controllers page picks up buttons changed in the game.

## 0.5.4

Windows only. Android and Linux stay on 0.5.2.

- **The start of a new game no longer looks frozen.** The story opens with about half a minute of black, and then its first text stands still with no sign
  that it waits for a button. The original does the same, but it looks like a freeze. Now a short message says so in the dark, and another one says
  "Press a button to read on" when nothing has been pressed for ten seconds. Each comes once per start.

## 0.5.3

Windows only. Android and Linux stay on 0.5.2.

- **Fixed: Save states in the Esc menu loaded slot 1 by itself.** The button that chose the row was still held when the list opened, so it also chose the
  slot. Now the list opens and waits for you. Reported by a player.
- **The game says when your save is somewhere else.** Each language, randomizer game and Archipelago room has its own saves, so after a switch a save can
  look lost. At the start you now read, for example, "No save here. You have one in English".
- **Messages at the start are no longer cut off**, such as the one for a language without its patch.

If a save went missing in 0.4.4 or older, in Ryusui's English, Portuguese, German or the Definitive Edition: loading a save state could put an older save
over a newer one there. That was fixed in 0.5.0. The README says how to look for the save from before.

## 0.5.2

- **New option: Cursor memory**, on **Battles and menus**. In battle, each member's menu opens on the command, spell or item that member chose last, also in
  the next battle. So a spellcaster casts the same spell again with a few presses of one button. Off by default. Asked for by a player.

## 0.5.1

- **French.** The translation by Final Translation (beta 4) now works. Download it from [TRAF](https://traf.romhack.org/?p=patchs&pid=652), add the zip on
  **Translations and mods** and choose **Français** on the Language page. The options work as in the original English, but for
  RetroAchievements, reading aloud and the Definitive names.
- **Definitive names** stay off in Spanish and French: a translation keeps its own names.

## 0.5.0

- **Experience: 32x, 64x and Max.** Max gives everyone in the fight 160,000 for every battle, the most the results can show. A new character is
  around level 29 after the first one.
- **New cheat: God mode.** Nothing hurts the party, and HP and AP are always full. In the few fights the story needs you to lose it does nothing.
- **New cheat: Endless items.** What you use is not used up, in battle and in the menu.
- **New cheat: Skip the dungeon inside the queen** of Tunlan, on the Gameplay page. All the fat in there counts as beaten.
- **Android: the save state list says Load and Save** on its buttons, with pictures to match, instead of Select and X.

These fixes are by [g8x0](https://github.com/g8x0). Thank you!

- **Fixed: a save state could undo your in-game saves** in Ryusui's English, Portuguese, German and the Definitive Edition. Loading a state now keeps the
  newer statue saves there too, as it does in English and Spanish.
- **Fixed: randomizer games and normal games shared one Field Guide record and one set of lifetime stats.** Each seed now has its own.
- **Speedrun timer:** your own split list has its own best run.
- **Companion:** a comma as the key of a save slot moved the other slots' keys; now it is refused and says so. Music packs that have the game's name in front
  of the song names are recognised.
- **Jukebox:** no short gap where a song starts to fade.

## 0.4.4

Every fix here is by [g8x0](https://github.com/g8x0). Thank you!

- **Fixed: a translation could stop for good at its first start** with "Failure! Did you patch it correctly?" ("Falhou!! Aplicou patch corretamente?" in
  Portuguese), although the patch was right. It happened in Ryusui's English, German and Portuguese when the randomizer, **Uncapped damage** or
  one of the switches on the Definitive page that change the game's data was on. If you
  are stuck there, just start the game again: nothing has to be switched off or installed anew.
- **Fixed: no sound device, no game.** If no audio device could be opened, the window went black and closed again. Now the game plays on without sound
  and says so.
- **Android: when the game cannot start, the Companion says why,** instead of only "Game closed".
- **Android: an unfolded phone held upright** shows the game over the whole width of its screen, with the controls below. A 4:3 tablet held upright does
  too. If you moved the buttons there, that layout stays with the narrow screen, and the wide one has its own. Not tried on a real foldable yet.
- **Fixed:** a joystick or other device the game cannot use, listed first, no longer takes the place of your gamepad.
- **Fixed on Windows:** lines in the log no longer overwrite each other, so problem reports are complete.

## 0.4.3

- **New switch: Better Holy Scarf and Collar,** on the Gameplay page. The Holy Scarf (HolySF) really halves random battles and the Collar really doubles
  them, whoever in the party wears them. In the original they do work, but so little that many players think they are broken: about a quarter fewer
  and a third more, and only on the member who walks in front. Off until you turn it on. Not in the Definitive Edition, which has its own code there.
- **Smoke** has had a switch of its own for a while: **Smoke stops battles,** on the Definitive page, for 128 steps without a single random battle.
- **Clearer descriptions** now says what the Collar does: you meet more enemies. The original only asks "It has strange powers?"
- **Fixed:** with **Stronger gear effects** on, the clearer descriptions left out DreamBR's line, "Halves AP costs".

## 0.4.2

- **Report a problem.** When something looks wrong, press **F9** or pick **Report a problem** in the in-game settings, and say what it is. The game saves
  one zip with your words, a picture, the last seconds of play and a save state, so the bug can be seen exactly as you saw it. Attach it to an issue on
  GitHub. It never holds your ROM and nothing is ever sent by itself, but anyone can download what is attached to an issue.
- **Record for reports** keeps those last seconds in memory. It is on; the switch is in the in-game settings and on the Companion's **Game** page. If your
  settings already use F9 for something else, it stays with that.
- **Whole-number scaling is in the in-game settings too,** on the **Picture** page. It makes every pixel the same size.
- **Fixed on Linux:** the game, started from inside another AppImage, could look for its settings beside that one.

## 0.4.1

- **Linux AppImage: languages, patches and settings work.** The game that the Companion started ignored every choice made there and played the plain
  original, because the AppImage told it to look for its settings beside the AppImage file. It also saved there. The Companion now brings those saves
  along the first time it starts; the old ones stay where they are. The zip never had this. (Issue 6)
- **The well under Capitan no longer gets stuck.** After Ray's magic, running out with the **Run** setting was quicker than Ray himself, so the story stopped:
  no thanks, and the picture shook everywhere. If your game is stuck like that, load it (outside that last cave) and the story goes on by itself. (Issue 8)
- **New cheat: Max stats,** on the Gameplay page. Everyone in the party has the highest attack, defence, agility, wisdom and luck. HP and AP stay as they
  are. Off gives your own stats back, with every level gained meanwhile. (Issue 7)
- **Back buttons of Android handhelds can be used.** On the **Controller** page, pick what you want and press the back button: a game button,
  Change party, or one of the new shortcuts. They are shown as C and Z, on an AYN Odin 3 as M1 and M2. Not tried on a real handheld yet, so please
  say how it goes.
- **More controller shortcuts, on every system:** fast-forward, rewind, the in-game settings, the save-state list, and saving and loading slot 1 can
  each have a button, or two held together. They have none until you pick one, and Select+L, Select+R and Select+R3 still work.
- **Saving or loading a state with a key or button says how it went,** such as "Slot 01 saved" or "Slot 01 empty".
- **The Companion moved to the Companion Launcher kit 0.20.0.** A button that your connected controller does not have is now named in the list instead of
  "Not bound", and the DualSense Edge and Switch 2 Pro no longer show four back buttons instead of two.

## 0.4.0

- **Widescreen in caves:** after a battle in a mostly black cave such as Mt. Rocko, the wide sides could be drawn too high or too low until you
  left the map, so walls and chests were cut at the edges of the middle picture. They fit again.
- **Widescreen, smaller things:** the sides stay on during the earthquake on the world map after Trout; no strip of stone, black or
  clearing in the forest beside three of the township's looks; no green bars beside the whale's throat; the forest at W-Cape reaches the
  edge from the first picture on; nothing drifts past beside "THE END". All of these were found by the robot player, which now plays the story.
- **Widescreen, six battle backgrounds:** the sides now go on properly in the cellar fights (the cockroach, the gold fly, Kuwadora) and three
  other backgrounds. Walls, ledges and floors there used to break off in straight blocks.
- **Widescreen in the last chapter and the ending:** the run over the bridge before the last fight had pieces of the wrong picture at the side
  and even in the middle; the bridge goes on properly now. When the township comes down in the ending, the hill and the sky fill the whole width.
- **Widescreen in battle, eight places redrawn:** the church gate, the courtyard wall, the ruined house, the water below the cliff, the hall with the carpet, the
  factory, the corn field and the cliff no longer have pieces cut off at the sides.
- **Widescreen at the Colosseum:** no more black box beside the building.
- **Widescreen, two more:** the forest around the inn in the woods reaches the left edge, and no slices of stone blocks lie on the floor in the
  fights in the brick hall.
- **Widescreen at Highfort:** no second tower in the water beside the island, no loose castle pieces beside the broken bridge, and the castle
  no longer disappears when you stand on the far side of it.
- **Music packs no longer make the game wait for the disk.** Each track was opened and read while the game stood still for it, so a slow or
  sleeping disk, a virus scanner or a synced folder could stop the picture, mostly when a battle began. Tracks are now read in the
  background. This may be the freeze from issue 5; that is not confirmed yet.
- **Many more options work in the translations.** Ryusui's English, German and Portuguese now also have the Field Guide, enemy HP, battle
  speed, stats and timer, smooth motion, the sorted bag, the randomizer and the switches of the **Definitive** page, such as **Fusion lasts**.
  They were off there because nobody had tested them.
- **An obvious way back from a translation:** **Original English** is now the first button on **Translations and mods**, and every page with
  greyed-out settings names it. The translation stays added.
- **Android: picture filters.** The launcher's Filters page and the in-game settings now have the same shaders as Windows: **crt soft** for an
  old TV, LCD, sharp pixels, HQx and xBRZ. New, and not tried on a real phone yet: if one looks wrong or is slow, please say which phone and
  which filter. Asked for in issue 3.
- **Ryusui's English, German and the Definitive Edition:** no more solid block after an enemy's name when you choose a target. It was the
  port's, not the translations'.
- **Enemy HP numbers in Ryusui's English:** they turned into bits of letters after the first target was chosen. They stay numbers now.
- **Enemy HP in the fight on the rafts:** the bar is whole; half of it was hidden behind the enemy's raft. In widescreen, the start of
  that fight no longer shows smeared stripes at the sides.
- **German translation in widescreen:** no more stray pieces of rock beside its see-through battle box. The sides are black there, as beside
  every other box.
- **The Companion moved to the Companion Launcher kit 0.19.0.** Greyed-out settings now also explain themselves to a screen reader and a
  controller, and there is a **Credits** page.

## 0.3.3

- **Ryusui's English translation comes installed.** Nothing to download any more: one button on the new
  **Translations and mods** page switches it on, and the same button switches it off. The original English stays the default. It ships unchanged with its
  readme, as the readme allows.
- **The whole Definitive Edition, as an option.** ThegreatBen's hack 2.3 now runs here as it is, with its new script, its
  music and Patty's return, together with widescreen, save states, rewind, text speed, random battle and experience rates, and music packs. Download it once from
  its own page and leave it packed: the button on **Translations and mods** finds it, adds it and switches it on and off. The Definitive switches for the
  original story are still there. It has its own saves.
- **A new launcher page, Translations and mods,** second in the menu: what is supported, one button for each, and a list of what goes
  together, with a button that checks your own settings.
- **What does not go together is greyed out and says why,** on every page of the launcher and in the Esc menu: for example the randomizer
  with a translation, achievements with the randomizer, or a shader with smooth motion. Your setting is kept for when it works again, and the
  Play page names what is on hold.
- The README starts with **Is it supported?** and **What works together**.
- The Companion reads `.7z` downloads, on Android too.
- In a translation, the achievements line of the Esc menu no longer runs out of the picture.

## 0.3.2

- **Android: choosing your ROM no longer closes the app.** Every Android version until now did that on every phone, so
  nobody could start the game. Reported by thabans and MrYoso, thank you.
- **Android: a problem report.** After a crash, **Tools**, **Problem report** opens your phone's share menu with the last
  error, the end of the game's log and the device model. Nothing is sent by itself. An unexpected error in the Companion now
  shows a message instead of closing it.
- **Widescreen with Ryusui's, the Portuguese and the German translation: the picture beside a text window.** With the
  window set to **Opaque** the sides went black there, and in a dark place the window's blue ran across the whole screen.
  Reported by slayzerhiryu-design, thank you.
- **Android: a START button on the opening and the title.** It was only in the **…** panel. Ryusui's translation waits for
  Start and accepts nothing else, so on a phone it looked frozen. In the original game, tapping the picture works too, and so
  does a mouse click on a computer.
- **Ryusui's English translation with one button.** The Companion has a new card on its **Tools** page: it finds the download
  in your Downloads folder, adds it and switches the game to it, or opens the download page when you don't have it yet. On
  Android it is two buttons. The translation itself is still your own download; it is not in this release.
- It is now called **English (Ryusui)** in the launcher and in the game, and the README and `docs/LANGUAGES.md` say step by
  step how to add it.

## 0.3.1

- **Linux and Steam Deck.** The same game and the same Companion, as one AppImage or as a zip, with nothing to install. It
  is new: it starts on five distributions in our tests, but we have not played it on a real Linux PC or a Steam Deck, so
  please report what goes wrong. See `docs/LINUX.md`.
- Windows and Android are the same as 0.3.0.

## 0.3.0

- **Android.** The same game and the same Companion as an app, with touch controls that change with what you are doing.
  It is new and has not been run on a phone by us yet, so please report what goes wrong. See `docs/ANDROID.md`.
- Widescreen battles: the ground reaches the edges of a 32:9 screen everywhere. Spells and breath attacks go on into the
  sides instead of stopping in a straight line, an earthquake shakes the sides too, and the opening of a battle starts at
  the edges of the whole screen.
- Widescreen outdoors: grass, water, forest and rock no longer end in a straight line on about twenty more maps. The burnt
  fields late in the story are wide now. A room with a sliding part is no longer cut off at the right.
- Widescreen: no more half chests and floating chests in the sides.
- Item shops with "Compare gear in shops" on: "Own" and "Stored" are readable.
- Field Guide: opening it at a bad moment can no longer go wrong.

## 0.2.5

- Widescreen, dark cave with a circle of light around the party: a piece of the circle no longer shows at the far left and right.
- Widescreen battles on a cliff or a castle bridge, where flying enemies carry the fight to another height: the sides follow
  the view all the way instead of turning into flat sky. Grounds that crack, burn or dry out during a fight have matching
  sides too.
- Widescreen: the sides no longer flash black when the screen shakes, for example while a rock rolls down.
- Compare gear in shops: works in every shop that sells gear, also those that showed only "Own". Item shops that sell
  accessories show the list beside the picture. "Own" no longer covers a portrait.
- The equip page says "same" when a thing changes no number, such as a fishing rod. (With "Compare gear in shops" on.)
- Change party: when the party screen cannot open yet, a message says why.

## 0.2.4

- Places with lit and dark areas, such as the night grass field near the start: the black strip on the right side in
  widescreen is gone, and so are the fine vertical lines over the whole picture. The dark parts are no longer too dark.

## 0.2.3

- New snesrecomp engine.
- Save-state keys are now the same as in the other ports: F1 to F4 load slots 1 to 4, Shift+F1 to Shift+F4 save them, F7
  opens the list with all twelve slots, F8 opens rewind. Your settings move over once; keys you chose yourself stay.
- Save states from earlier versions still load. The game converts them when it starts and keeps the originals.
- A hotkey with Alt, Ctrl or Shift no longer also presses the game button on its key.

## 0.2.2

- Definitive names: gear has a small sign for its kind in front (sword, dagger, bow, claws, staff, ring, whip, armor,
  clothes, helmet, shield, gloves), in the bag, equipment, shops, battles and messages. The names got room for fuller words.
  Read aloud, the randomizer and Archipelago say the kind in words.

## 0.2.1

- Battle speed, 2x to 4x: attacks, spells and enemy turns play out faster. Menus, messages and the music keep their speed.
  In the Companion and in the Esc menu, off at first.

## 0.2.0

Everything new is off until you turn it on, except the first and the last three points.

- Widescreen battles: the ground now joins up at the sides in all battle grounds. Walls, rims
  and rivers go on at their own angle, with the ground's own tiles.
- Random battles, experience and zenny up to 16 times.
- Field Guide (M, or R3): maps of where you have been, the world map, a monster book, shaman and town help, your own
  notes and a map window. Off until you turn it on.
- Music packs (MSU-1): choose a downloaded pack in the Companion and play.
- Jukebox with all 47 songs, in the Companion and in the Esc menu.
- Dialogue, shop talk and battle messages read aloud by a Windows voice, and large captions.
- Fast-forward keeps the music at its normal speed. You can also have it sped up or muted.
- A Definitive page: rules, numbers and names of the Definitive Edition hack as switches on the original game, shared
  experience, changing the party while you walk, damage up to 9999, and playing on after the ending (docs/DEFINITIVE.md).
- Enemy HP on the battle screen, as a bar or with numbers.
- Shops show what a piece of gear changes and how many you own. Item and spell descriptions give numbers, and the bag
  can keep itself in order.
- From your own Game Boy Advance version: its portraits, and its battle windows and enemy names.
- Translations from your own patch file: Spanish, Brazilian Portuguese, German and a new English one. Each keeps its own
  saves.
- Randomizer: chests, dressers, sunken chests, shops and enemy drops, by seed. Each seed keeps its own saves.
- Archipelago multiworld: join a room from the Companion; the client is in the game.
- The mouse works in the game's own menus, shops and battles: point, click, scroll. Off until you turn it on.
- Smooth motion for screens faster than 60 Hz: walking and scrolling glide, with nothing blended.
- Palette packs: other colours for characters, enemies and dragons, made by people. None comes with the game.
- Lifetime stats, and a speedrun timer with splits.
- Releasing Fast-forward no longer leaves the game uneven for a moment.
- The settings for HD Mode 7 are gone: this game never uses it.
- Loading an old save state no longer replaces newer saves made at a Dragon God statue.

## 0.1.1

- The logo, in the launcher and on the project page. The launcher's colours now match it.
- New icons for the game and for the Companion. They are no longer the same, so you can tell them apart in the taskbar.

## 0.1.0

The first release: Breath of Fire II (USA) as a native Windows program, played from your own ROM.

- It plays as the original, except that a crash at the weapon shop is fixed. That can be switched off.
- Widescreen for the field, the world map and battles: 16:9, 21:9, 32:9 or fitted to the screen.
- Slowdown in busy battles can be removed.
- Text speed, running, random battles on, off or at another rate, experience and zenny multipliers.
- Reduced flashing and still pictures instead of wavy ones.
- Breath of Fire II Companion, the launcher: settings, controllers, saves, updates.
- In-game settings: Esc, or Select+L on a controller.
- Switches for bugs of the original game: crash fixes are on, fixes that change battles or stats are off (docs/FIXES.md).
- Save states in ten slots, rewind, fast-forward, screenshots, resume on start.
- Statue saves reach the disk within a second, so a crash or a power cut does not lose them.
- Fourteen shaders, colour-blind filters, pixel shape, blurred borders, frame pacing for variable refresh screens.
- RetroAchievements in Casual mode, with sign-in in the launcher and in the game.
