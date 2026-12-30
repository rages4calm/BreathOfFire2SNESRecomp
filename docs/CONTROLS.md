# Controls

Every key and button can be changed, in two places. You never need to edit a file.

- **In the game:** press Esc (Select+L on a controller) and open **Controls**.
- **In the Breath of Fire II Companion:** the Keyboard and Controller pages, while the game is closed.

## Changing a key or button in the game

1. Go to its row, and to the **Key** or the **Gamepad** column.
2. Press A or Enter (or click it), then press the new key or button. It counts at once and is saved.

- Esc, or eight seconds without a press, keeps the old one. X or Delete takes a shortcut's key or button away.
- Two of the game's own buttons that want the same key swap. A shortcut cannot take a key the game needs.
- Fast-forward, rewind, the settings and the save states can also be two gamepad buttons held together, or a key with Shift, Ctrl or Alt.
- **Everything back to default** resets all keys and buttons.
- The Field Guide's key is on the Field Guide's own page of the settings.

## Keyboard

| Key | SNES button | In the game |
|---|---|---|
| Arrow keys | D-pad | walk, move the cursor |
| X | A | confirm, talk |
| Z | B | cancel |
| S | X | menu |
| A | Y | |
| C / V | L / R | |
| Enter | Start | |
| Right Shift | Select | |

| Hotkey | What it does |
|---|---|
| Esc | In-game settings |
| Tab (hold) | Fast-forward |
| F8 | Rewind |
| F9 | Report a problem |
| Shift+F1 to Shift+F4 | Save state in slot 1 to 4 |
| F1 to F4 | Load state from slot 1 to 4 |
| F7 | Save-state list: loads and saves every slot |
| P / Shift+P | Pause with a dimmed picture / pause |
| Alt+Enter | Window or fullscreen |
| Ctrl+Up / Ctrl+Down | Bigger or smaller window |
| Keypad + / Keypad - | Volume |
| Print Screen | Screenshot |
| F | Show the frame rate |
| Ctrl+R | Reset |
| E | Change party while you walk, when "Change party" is on (Definitive page) |
| M | Field Guide, when it is on (docs/FIELD_GUIDE.md) |

## Controller

Buttons follow the places on a Super Nintendo pad: the right face button is A (confirm) and the bottom one is B
(cancel). On an Xbox pad that means B confirms and A cancels. To make A confirm and B cancel,
set **Confirm button** to "A (Xbox layout)" in the Companion or on the Gameplay page of the in-game settings.

| Hold together | What it does |
|---|---|
| Select+L | In-game settings |
| Select+R | Save-state list |
| Select+R3 | Rewind (R3 is the right stick, pressed) |
| R3 alone | Field Guide, when it is on |

L3 (the left stick, pressed) changes the party while you walk, when "Change party" is on. The game never sees this button. You can choose
another one in the Companion or under Controls in the game, or have Start do it too.

### More buttons of your own

The Companion's **Controller** page and the game's **Controls** page have more shortcuts. They have no button until you pick one, and come on top of the pairs above. Each can
be one button or two held together: hold the first (Select, a shoulder button or a trigger), then press the second.

| Shortcut | What it does |
|---|---|
| Fast-forward (hold) | as long as you hold it |
| Rewind, In-game settings, Save-state list | the same as the pairs above |
| Save state (slot 1) | saves at once and replaces what is in slot 1 |
| Load state (slot 1) | loads at once; what came after that save is gone |

Saving and loading say on the screen how it went. For those two, two buttons held together are safer than one.

### Back buttons on Android handhelds

Many handhelds send their two back buttons as extra buttons, which Android calls C and Z. On the **Controller** page, pick what you want, then
press the back button. Each can do one thing: a game button, **Change party**, or one of the shortcuts above. The **Field Guide** has its own row on
its page, where C is the first left paddle and Z the first right one. They are shown as C and Z because which one is on the left differs between
handhelds; an AYN Odin 3 shows M1 and M2. If nothing happens, your handheld sends something else: let the back button act as L3 or R3 in the
handheld's own settings, and pick that. We had no handheld with back buttons to try this on, so please say how it goes.

On a computer, back buttons (paddles) work for **Change party** and the **Field Guide**. For anything else, give them another button's job in the
controller's own settings.

Xbox, PlayStation, Switch and most other PC pads work, and you can plug one in while the game is open.

### A joystick that is not recognised, or whose buttons are mixed up

Some cheap or old USB joysticks do not tell the computer which button is which. In the Companion, open **Controller**, choose the joystick and press
**Set up this controller** (or **Buttons mixed up? Set it up**). It asks for one button or direction at a time, D-pad and sticks included; skip what your
joystick does not have. The game uses the setup from its next start. If you had already changed buttons to work around the mix-up, press **Restore default
controls** once, then save. **Remove its setup** goes back to how it was. The setup is kept in `controller-mappings.txt` beside `config.ini`, and updates
keep it. It is for Windows and Linux; Android has its own way of reading controllers.

**Handhelds (ROG Ally, Legion Go):** the built-in buttons are a controller only in the handheld's gamepad mode. In
desktop mode they act as a mouse and keyboard, and no game sees a controller.

## Rewind

Rewind opens a strip of pictures of the last seconds. Left and Right move through it, A goes back to that moment, B
closes it and changes nothing. It holds 6 seconds unless you choose 12 or 24 (**Rewind length**). Loading a save state
starts the strip again.

## Save states and the game's own saves

Saving at a Dragon God statue works as on the Super Nintendo, and the game writes it to disk within a second. The last
save before it is kept beside it, in `saves/save.srm.bak`. A save state keeps any moment, in twelve slots. Loading one never
replaces your statue saves with older ones: the saves you have now stay. The Companion's **Saves** page makes full
backups.

States from version 0.2.2 and earlier are converted when the game starts. The original stays beside each one, with `.old`
after its name.

**Resume on start** saves the moment in slot 1 when you quit and goes on from it the next time. It is off at first.
