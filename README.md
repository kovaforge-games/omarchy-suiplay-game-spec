# Omarchy SuiPlay Game Spec

How to build games that feel at home on a **SuiPlay0X1** running **Omarchy**: every button works, the picture fills the screen, and nobody needs a keyboard.

> **Draft 0.1, 31 December 2026.** Measured on one device. Expect changes, and please open an issue when your device disagrees.

| Read | For |
| --- | --- |
| [SPEC.md](SPEC.md) | The rules a first-class game follows, and the test it has to pass |
| [DEVICE.md](DEVICE.md) | The device: buttons, codes, screen, graphics, what is installed |
| [examples/sdl3](examples/sdl3) | A small native program that follows the display, input and session rules, with an installer |

## The short version

1. Make a **native Linux program** for x86-64 and Wayland.
2. Open **full screen** and draw **1920x1200** at a steady 60 frames a second. Ask for high pixel density, or you get 960x600 stretched.
3. Make **everything playable with the built-in pad**, from the first menu to leaving the game.
4. Read the pad through a **gamepad library** such as SDL3, and expect the pad to be **replaced while you play**.
5. Leave the **Sui button**, **Quick Access** and **RC** alone. Treat **LC** as an extra.
6. **Pause** when the game loses focus. **Save early**, because a handheld sleeps and runs flat.
7. Work **offline**, install with **one command**, and never touch saves in an update.

## Try the example

On Omarchy, with `sdl3`, `gcc` and `pkgconf` installed:

```bash
cd examples/sdl3
./install.sh
```

Then start **Pad Check** from the app menu.

## Scope

- **Covered:** the SuiPlay0X1 with [Omarchy-SuiPlay](https://github.com/KovaForge/omarchy-suiplay), a community version of Omarchy for this device.
- **Not covered:** GameOS, the system the SuiPlay ships with. Its controller setup is different, so test there separately.
- **Other Omarchy computers:** most of the spec is good practice there too, but only the SuiPlay was measured.

This is an unofficial community project. It is not made or endorsed by Mysten Labs, Playtron or the makers of Omarchy.

## License

[MIT](LICENSE)
