# The device: SuiPlay0X1 on Omarchy

Measured on one SuiPlay0X1 on 31 December 2026 unless a line says otherwise. Versions change often on Omarchy, so read them as "worked with", not as a promise.

The drivers and system details are in [HARDWARE.md](https://github.com/KovaForge/omarchy-suiplay/blob/quattro/docs/HARDWARE.md) of Omarchy-SuiPlay. This page holds what a game needs.

## At a glance

| Part | What a game sees |
| --- | --- |
| Processor | AMD Ryzen 7 7840U, 8 cores and 16 threads |
| Graphics | Radeon 780M, Vulkan 1.4 through Mesa's RADV driver |
| Memory | About 14GB usable, shared with the graphics. 512MB is set aside for graphics, and it can use about 8GB more (the driver reports 8.0GB) |
| Screen | 1920x1200 in the hand, 60Hz, about 151 by 94 mm, 5-finger touch |
| Controller | One Xbox Elite 2 pad |
| Battery | About 47Wh. About 10W at the desktop (measured on GameOS) |
| System | Omarchy 4.6.3, kernel 7.3.11, Hyprland 0.57.2, Wayland |

## Screen

| | Wayland | X11 through XWayland |
| --- | --- | --- |
| Size a program is told | 960x600 units, density 2 | 1920x1200, density 1 |
| Real pixels, full screen | 1920x1200, if the program asks for high density | 1920x1200 |
| Refresh | 60.00Hz | 59.95Hz |

- The panel itself is 1200x1920, in portrait. The desktop turns the picture and the touch, so a game sees landscape for both.
- The scale is 2 as Omarchy-SuiPlay sets it, and the owner can change it. Read it, do not assume it.
- No variable refresh and no HDR.
- The desktop bar takes 26 units at the top, unless a program is full screen.
- One unit is 0.157 mm, and one pixel half of that.

The same SDL3 program, full screen on a test display with this shape and scale:

| Window made with | Units | Pixels |
| --- | --- | --- |
| `SDL_WINDOW_FULLSCREEN` | 960x600 | 960x600, stretched by the desktop |
| `SDL_WINDOW_FULLSCREEN \| SDL_WINDOW_HIGH_PIXEL_DENSITY` | 960x600 | 1920x1200 |

## Controller

### Where the buttons are

With the screen facing you:

| Place | Buttons |
| --- | --- |
| Front left, top to bottom | Left stick, D-pad, then two small round buttons: **View** (two windows) on the left, **Menu** (three lines) on the right |
| Front right, top to bottom | **Y, X, B, A** as on an Xbox pad, right stick, then a pill in two halves: the **Sui button** (water drop, the larger left half) and **Quick Access** (two short lines, the smaller right half) |
| Top edge, left to right | **L2** and **L1**, **LC** (small, blue), power, volume, microphone, USB-C, charge light, USB-C, air outlet, **RC** (small, blue), **R1** and **R2** |

LC is right beside the power button, so a missed press can hit power.

### What each button sends

"Linux" is the event code on the pad named `Microsoft X-Box One Elite 2 pad`. "SDL3" is the name after `SDL_GAMEPAD_BUTTON_` or `SDL_GAMEPAD_AXIS_`. "Browser" is the number in the standard gamepad, read in Chrome.

| Button | Linux | SDL3 | Browser |
| --- | --- | --- | --- |
| A | 304 `BTN_SOUTH` | `SOUTH` | 0 |
| B | 305 `BTN_EAST` | `EAST` | 1 |
| X | 307 `BTN_NORTH` | `WEST` | 2 |
| Y | 308 `BTN_WEST` | `NORTH` | 3 |
| L1, R1 | 310 `BTN_TL`, 311 `BTN_TR` | `LEFT_SHOULDER`, `RIGHT_SHOULDER` | 4, 5 |
| L2, R2 | Axis 2 `ABS_Z`, axis 5 `ABS_RZ` | Axes `LEFT_TRIGGER`, `RIGHT_TRIGGER` | 6, 7 |
| View | 314 `BTN_SELECT` | `BACK` | 8 |
| Menu | 315 `BTN_START` | `START` | 9 |
| Stick clicks, left and right | 317 `BTN_THUMBL`, 318 `BTN_THUMBR` | `LEFT_STICK`, `RIGHT_STICK` | 10, 11 |
| D-pad up, down | Axis 17 `ABS_HAT0Y`, -1 and 1 | `DPAD_UP`, `DPAD_DOWN` | 12, 13 |
| D-pad left, right | Axis 16 `ABS_HAT0X`, -1 and 1 | `DPAD_LEFT`, `DPAD_RIGHT` | 14, 15 |
| Left stick | Axes 0 and 1 | Axes `LEFTX`, `LEFTY` | Axes 0, 1 |
| Right stick | Axes 3 and 4 | Axes `RIGHTX`, `RIGHTY` | Axes 2, 3 |
| Sui button | 316 `BTN_MODE` | `GUIDE` | 16 |
| LC | 710 | `LEFT_PADDLE1` | Not visible |
| RC, see below | 708 | `RIGHT_PADDLE1` | Not visible |
| Quick Access | Not on the pad | Not on the pad | Not on the pad |

Up is negative on both sticks.

**RC is being given to the desktop.** The codes above were measured before that. With the Omarchy-SuiPlay package that brings the on-screen keyboard, RC shows and hides that keyboard and no longer reaches games.

**X and Y trap:** Linux calls X "north" and Y "west", the reverse of where they sit. A program that reads evdev itself by those names swaps the two. SDL3 gets it right.

SDL3 also lists `MISC1`, `LEFT_PADDLE2` and `RIGHT_PADDLE2` on this pad. The SuiPlay has no buttons for them.

### Things to know

- **The pad is a copy.** A service called InputPlumber reads the built-in Xbox 360 pad, hides it, and offers an Xbox Elite 2 pad instead.
- **It can be replaced.** When InputPlumber restarts, the Elite pad goes away, the Xbox 360 pad shows for a moment, and a new Elite pad appears. In Chrome the new one had index 1 instead of 0.
- **The old joystick files show both.** `/dev/input/js0` is the hidden original and `js1` the Elite pad, and a player's programs can open both (tried on the device). The evdev file of the original is closed to them, so SDL3 finds one pad.
- **Motion:** there is a sensor (`bmi323`), but only root can read it, and the pad reports no gyroscope or accelerometer.
- **Vibration:** the pad says it can. Nobody has felt it yet.

## Desktop

- Omarchy starts its screensaver after 150 seconds without activity and locks after 300. Both can be changed by the owner.
- A program that calls `Inhibit` on `org.freedesktop.ScreenSaver` stops both (read in Omarchy's code). SDL3 makes that call for every program with a window, unless the program turns it off.
- Omarchy locks the screen before sleep (read in its code).
- The D-pad and A do not work in the desktop menu yet. Quick Access opens and closes it.
- The desktop menu takes the keyboard focus while it is open (read in its code). A full-screen game stays visible behind it.
- Other than sound, picture and input, do not expect gaming tools. **Not installed** on the test device: Steam, gamescope, GameMode, MangoHud, Flatpak, FUSE 2.
- Installed there: Mesa 26.3.1, SDL 3.4.22 and the SDL2 replacement on top of it, PipeWire 1.6.12, glibc 2.44, Google Chrome 159. Some of these came with tools the owner added, so declare what you need.

## Not tested yet

Help is welcome with any of these:

- Buttons, sound and picture after sleep
- The feel of vibration, and the sound of the speaker and headphones
- How long a demanding game runs on battery, and how hot the device gets
- How a full-screen game behaves behind the Quick Access menu
- A second pad over Bluetooth or USB, and a dock with an external screen
- Any engine other than SDL3 and a browser
- The example's window on the device itself. It ran on a hidden Omarchy display with the same shape and scale, and SDL's view of the pad was read on the device
