# The spec

Draft 0.1, 31 December 2026.

**MUST** is needed to call a game first class on the SuiPlay. **SHOULD** is strongly advised, and you may skip it for a reason you can state. **MAY** is optional.

The facts behind the rules are in [DEVICE.md](DEVICE.md), with what was measured and what was not. Limits marked *our bar* are this project's choice, not a limit of the device.

## Two levels

| Level | Means |
| --- | --- |
| **First class** | Every MUST here is met, and the [acceptance test](#acceptance-test) passed on a real device |
| **Playable** | It starts, and can be played and left with the built-in pad, but breaks at least one other MUST. Say which |

A web game can be Playable but not first class, because of rule P1. See [Web games](#web-games).

## P. The program

- **P1.** It MUST be a native Linux program for x86-64. No browser, no Windows build through Proton.
- **P2.** It SHOULD run on Wayland directly. X11 programs work through XWayland, with the differences in [DEVICE.md](DEVICE.md#screen).
- **P3.** It MUST NOT need a processor newer than `x86-64-v3`. The device can do more, but the game then fails on many other Omarchy computers.
- **P4.** It MUST bring or declare every library it needs. Steam, gamescope, GameMode, MangoHud, Flatpak and FUSE 2 were not installed on the test device. Older AppImages need FUSE 2.
- **P5.** It MUST NOT need root, change system settings, or write outside the user's home folder while playing, except temporary files in `$XDG_RUNTIME_DIR` and `/tmp`.

Any engine or language is fine. This spec was tested with SDL3 and with a browser, and with no other engine yet.

## D. Display

- **D1.** It MUST open full screen by itself. In a normal window, the desktop bar takes some of the height.
- **D2.** It MUST fill a 16:10 screen without cutting off anything the player needs. Bars at the edges are fine for a fixed-shape picture.
- **D3.** It MUST draw text and menus in real pixels, 1920x1200. On Wayland a window is 960x600 *units* and 1920x1200 *pixels*. A program that ignores this draws 960x600 and the desktop stretches it, which looks soft. In SDL3, use `SDL_WINDOW_HIGH_PIXEL_DENSITY`. A 3D scene MAY be drawn smaller and scaled up.
- **D4.** It MUST take the size from the window and never turn the picture itself. The panel is mounted in portrait (1200x1920) and the desktop already turns it.
- **D5.** It MUST wait for the screen's refresh. The panel is 60Hz only, with no variable refresh.
- **D6.** The font size SHOULD be at least 18 units, and MUST NOT be below 14 (*our bar*). One unit is 0.157 mm, so 14 is 2.2 mm.

## C. Controls

### Everything works on the pad

- **C1.** Everything MUST be reachable with the built-in pad: first start, menus, settings, playing, pausing and leaving. No step may need a keyboard, mouse or touch.
- **C2.** It MUST NOT need typed text, unless it offers its own on-screen entry that works with the pad. Do not count on a system on-screen keyboard.

### Reading the pad

- **C3.** It MUST read the pad through a gamepad library or the evdev interface, not the old `/dev/input/js*` files. There, a hidden second pad is still visible.
- **C4.** It MUST cope with a pad that disappears and comes back while the game runs, possibly with another name and number:
  - Listen for pads being added and removed. Do not remember "pad 0".
  - Let go of every held button when a pad disappears, and pause.
  - Ignore a button that is already held when a pad appears, until it is released. SDL3 sends no press event for it, but asking SDL3 for the state of the button does show it as held.
  - In a one-player game, treat all pads as one.
- **C5.** It MUST show the names this device uses: **A, B, X, Y, L1, R1, L2, R2, View, Menu**. The pad reports itself as an Xbox pad, so an engine may show LB, RB, LT and RT by itself. Show pad hints from the start. When the player uses something else, the hints SHOULD follow.
- **C6.** Sticks MUST have a dead zone, and triggers MUST be read as a range from 0 to 1. Good starting points for menus: a push counts from 0.35 and ends below 0.25, and a trigger counts as pressed from 0.5.
- **C7.** It MUST stop acting on the pad and pause when its window loses focus. Quick Access opens the desktop menu on top of the game, and the pad must not play the game behind it. SDL3 ignores the pad without focus unless you turn that off. A program that reads evdev itself has to check.

### What the buttons mean

Players learn these once, so they should be the same in every game.

| Button | Use | Rule |
| --- | --- | --- |
| **A** | Confirm, main action | MUST confirm in menus |
| **B** | Back, cancel | MUST go back in menus. MUST NOT leave the game without asking |
| **Menu** | Pause menu | MUST open it, with a way to leave the game |
| **View** | Map, score, or a second menu | SHOULD |
| **D-pad and left stick** | Move in menus | MUST, both |
| **X, Y, L1, R1, L2, R2, right stick, stick clicks** | Up to the game | |
| **LC** | Extra | MAY use it, MUST NOT be the only way to do something |
| **RC** | None | MUST NOT use. The desktop shows and hides its on-screen keyboard with it |
| **Sui button** (water drop) | None | MUST NOT use. It arrives as Guide |
| **Quick Access** (two short lines) | None | MUST NOT use. The desktop opens its menu with it |
| **Power, volume** | None | MUST NOT use |

- **C8.** Players SHOULD be able to change the buttons. Holding or pressing fast SHOULD have an easier option.

### Touch, motion and vibration

- **C9.** Touch MAY be supported as an extra. Then anything to tap MUST be at least 44 units (6.9 mm) in both directions (*our bar*).
- **C10.** It MUST NOT need motion control. The device has a motion sensor, but games cannot read it today.
- **C11.** Vibration MAY be used, and MUST NOT be the only sign of something.

## S. Session

- **S1.** It MUST keep the screen awake while someone plays. Omarchy starts its screensaver after 150 seconds and locks after 300, and unlocking needs a typed password. SDL3 handles this by itself, for as long as the program runs. Otherwise call `Inhibit` on the D-Bus name `org.freedesktop.ScreenSaver`, or use Wayland's idle-inhibit protocol.
- **S2.** It SHOULD let the screen sleep again when paused for a few minutes. In SDL3, call `SDL_EnableScreenSaver()`, and `SDL_DisableScreenSaver()` when play goes on. The device then locks, and unlocking needs the password.
- **S3.** It MUST save without being asked, at every point the player would hate to repeat. The device can sleep or run flat at any moment.
- **S4.** It MUST survive sleep. The next frame may come hours later: cap the time step, and reconnect to sound and network. Linux's monotonic clock, which SDL3 uses, stands still during sleep, and the time of day does not. Omarchy locks the screen before sleep, so the game comes back without focus.
- **S5.** Leaving MUST end every process it started. Starting it twice MUST NOT run two copies on the same save.
- **S6.** A one-player game MUST start and play with no network. Online features MUST say what is wrong and offer another try.
- **S7.** It MUST play through the system's default sound output and follow it when headphones are plugged in. PipeWire does this, also through its PulseAudio and ALSA interfaces.
- **S8.** It MUST save and leave within 2 seconds when its window is closed or it receives `SIGTERM`. Omarchy closes every window at shutdown and waits no longer than that (read in its code). In an SDL3 game with one window, both arrive as `SDL_EVENT_QUIT`.

## I. Installing

- **I1.** It MUST have one permanent ID in reverse-domain form, such as `com.example.MyGame`. Use it for the Wayland app ID, the name of the `.desktop` file and the folders below. All lowercase is safest, because some toolkits change the app ID to lowercase and it then no longer matches the `.desktop` file.
- **I2.** It MUST have a `.desktop` file with `Categories=Game;`, an icon and full paths, so it shows up in the app menu.
- **I3.** It MUST install and update with one command and no questions. An update that fails halfway MUST leave the old version working: prepare the new one beside it, then swap. For an Arch package, the package manager's password and confirmation are fine, and its own way of updating replaces the swap.
- **I4.** An update or removal MUST NOT touch saves or settings.
- **I5.** It MUST show its version somewhere in the game.

Two good ways to ship: an Arch package, or an archive with a script such as [the example's](examples/sdl3/install.sh).

| What | Where, for a game installed by one user |
| --- | --- |
| The game | `~/Games/<id>/`, replaced by every update |
| Saves | `$XDG_DATA_HOME/<id>/`, normally `~/.local/share/<id>/` |
| Settings | `$XDG_CONFIG_HOME/<id>/`, normally `~/.config/<id>/` |
| Anything it can make again | `$XDG_CACHE_HOME/<id>/`, normally `~/.cache/<id>/` |

## F. Performance

- **F1.** With its default settings it MUST hold a steady 60 frames a second for ten minutes of its heaviest normal play, or be locked to an even 30 (*our bar*). Steady means at least 99% of frames on time and none over 100 ms. Count from the moment the player has control: opening the window and loading do not count. Measure on battery as well as on the charger.
- **F2.** It SHOULD use Vulkan, or an engine that does.
- **F3.** It MUST NOT choose its quality from the amount of graphics memory alone. The device reports 512MB, but can use about 8GB more from normal memory.
- **F4.** It SHOULD draw less in menus and when paused. The battery is about 47Wh: at 10W that is under five hours, at 25W under two.

## Web games

A good way to start, and useful as a stopgap. All rules except P1 still apply, plus these:

- **W1.** Serve the files from a small server on `127.0.0.1`, not from `file://`, and always on the same port. Browsers tie saves to the address, port included.
- **W2.** Close that server when the window closes.
- **W3.** Use the [standard gamepad](https://w3c.github.io/gamepad/#remapping) numbers in [DEVICE.md](DEVICE.md#what-each-button-sends). LC, RC and Quick Access do not exist for a page.
- **W4.** Read all pads from `navigator.getGamepads()` every frame. When the built-in pad was replaced in our test, it came back under another index.
- **W5.** Do not count on the browser to stop the pad when the page has no focus. Check `document.hasFocus()`.
- **W6.** Start the browser full screen, and ask for a [screen wake lock](https://w3c.github.io/screen-wake-lock/) while playing. Ask again when the page becomes visible, because the browser drops it when the page is hidden. Not tested on the device yet.

## Acceptance test

On a real SuiPlay0X1, with nothing plugged in except the charger where it says so. Copy this list into your release notes with the date, the game version and the Omarchy version.

- [ ] Install with the one command. The game is in the app menu, with its icon.
- [ ] Start it from the menu. It fills the screen, upright and sharp.
- [ ] Play from the first menu to the end of a round using only the pad.
- [ ] Press every button once in play and once in a menu. Nothing surprising happens, and the hints match the device.
- [ ] Press Quick Access in the middle of play. The game pauses. Press the D-pad and A, then press Quick Access again to close the menu: nothing happened in the game.
- [ ] Restart the controller service during play, holding a button: `sudo systemctl restart inputplumber`, typed on another computer over SSH. The game pauses, no button sticks, and play goes on.
- [ ] Turn off Omarchy's Stay Awake, then play for six minutes using only the pad. No screensaver, no lock.
- [ ] Put it to sleep during play, wake it and unlock it. The game is paused or carries on, with sound and controls.
- [ ] Turn Wi-Fi off and start it again.
- [ ] Ten minutes of the heaviest play on battery, with the frame rate noted.
- [ ] Leave from the pause menu. No process is left.
- [ ] Start it again, play, and close its window from the desktop. It is gone within 2 seconds and the progress is saved.
- [ ] Install a newer version. The save is still there.

## Changing this spec

Open an issue with what you saw, on which version, and how you tested it. A measurement on a real device beats an opinion, including ours.
