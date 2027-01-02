> [!TIP]
> **New here?** Go to [Quick start](#quick-start). The full guide, with every option and help for problems, is
> **[README-SWITCH.md](README-SWITCH.md)**.
>
> This is a fork of [3DNewLand](https://github.com/gminustwo/3DNewLand), the PC version. Its authors do not look after this fork, so please
> do not report problems with it there.

<div align="center">

<img src="repo/tools/package/3dnewland.png" width="140" alt="3DNewLand icon">

# 3DSwitchLand

### Super Mario 3D Land, running natively on the Nintendo Switch

A native port of the 3DS game: its code is translated for the Switch's processor ahead of time and runs as a real program.<br>
No emulator, 30 FPS like the original, 720p in handheld mode, and everything on one screen.

**[Quick start](#quick-start)** ·
**[Full guide](README-SWITCH.md)** ·
**[Controls](#controls)** ·
**[State of the port](#state-of-the-port)** ·
**[FAQ](#faq)**

</div>

> [!IMPORTANT]
> **No game files are included.** You need your own copy of Super Mario 3D Land. The build script makes the game from it on your computer.

> [!NOTE]
> The build script asks whether to build for the first **Nintendo Switch** or for the **Switch 2**. The Switch 2 version is new and
> has been tested on one console so far.

<br>

## Highlights

- **Steady 30 FPS**, the speed of the 3DS game, with three times its resolution: 720p, the Switch's own screen.
- **One screen.** The touch screen is not shown. Its menus appear over the game and its buttons are on the controller.
- **Widescreen.** The picture fills the screen, and you see more of the level than on the 3DS.
- **3DS mode**, if you prefer the original: both screens, one above the other.
- **Shaders are kept on the SD card**, so each place only has to be prepared once.
- **A small settings menu** (**+** and **-** together) that stops the game while it is open, with two presets for the picture.
- **Quick save and quick load** anywhere.
- **Back to the Homebrew Menu** from the settings, without closing it through the HOME Menu.

<br>

## Quick start

You need:

- your own copy of Super Mario 3D Land as a **decrypted** `.3ds`, `.cci` or `.cxi` file;
- a Switch 1 (Atmosphère) or Switch 2 (kaiHEN) that already runs homebrew, with about 400 MB free on its SD card;
- a computer with Windows, macOS or Linux, and about 3 GB of free space.

Get the project: at the top of this page choose **Code**, then **Download ZIP**, and unpack all of it. Then start the script for your
system in the unpacked folder:

| System | Script |
| --- | --- |
| [Windows](README-SWITCH.md#windows) | double-click `build-windows.bat` |
| [macOS](README-SWITCH.md#macos) | in Terminal: `bash build-macos.command` |
| [Linux](README-SWITCH.md#linux) | in a terminal: `bash build-linux.sh` |
| [Bazzite, SteamOS, NixOS and other read-only systems](README-SWITCH.md#linux-with-a-read-only-system) | in a terminal: `bash build-immutable.sh` |

The script looks for everything the build needs, asks before it installs what is missing, asks for your console and your game file, and
puts together a folder for the SD card.

Then copy the finished `switch` folder to the top of the SD card. On the Switch, **hold R while you start any game** until the Homebrew
Menu opens, and choose **3DNewLand** (on the Switch 2: **3DNewLand (Switch 2)**).

<br>

## Controls

| Button | What it does |
| --- | --- |
| Left stick or D-pad | move |
| A or B | jump, confirm / back in menus |
| X or Y | run, throw, use a power-up |
| L, R, ZL or ZR | crouch; in the air: ground pound |
| Right stick | turn the camera |
| + | pause |
| - | use the stocked item |
| **+ and - together** | settings |
| - and R | quick save |
| - and L | quick load |
| Press the right stick | fast-forward while held |

<br>

## State of the port

Tested on one original Switch (handheld, system 23.0.1, Atmosphère 1.12.1) with the European version of the game.

| | |
| --- | --- |
| Starting, title screen, saving | works |
| World 1 and World 2: 1-1, 1-2, 2-1, 2-2 and the maps | played, steady 30 FPS |
| The rest of the game | not played on a console yet |
| Docked | not tested yet |
| American, Japanese, Korean and Taiwanese versions | the script accepts them, not tested on a console yet |
| Switch 2 | works on one console, built with the script |

Known problems:

- The first visit to a place can stutter for a moment, because the console prepares new shaders. It keeps them for the next time.
- On the Switch 1, preparing the shaders takes a long time at first. A later version is meant to improve this.
- Online play, downloads and in-app updates of the PC version are not part of this one.

<br>

## FAQ

<details>
<summary><b>Where do I get the game?</b></summary>
<br>

From your own cartridge or download. With a 3DS that runs homebrew, GodMode9 turns a game you own into a file. This project does not
provide one and does not help to find one.
</details>

<details>
<summary><b>Why do I have to build it myself?</b></summary>
<br>

A part of the finished game is made from your copy's code, which belongs to Nintendo and cannot be shared. So this project only contains
the tools, and your computer makes the rest from your copy.
</details>

<details>
<summary><b>Is it an emulator?</b></summary>
<br>

No. An emulator reads the 3DS's instructions while you play. Here they are translated once, on your computer, into a normal program for
the Switch's processor. Only the hardware around the game (graphics, sound, buttons, storage) is recreated.
</details>

<details>
<summary><b>Does it overclock my Switch?</b></summary>
<br>

On the Switch 2, no. On the first Switch, the processor is set to 1785 MHz while the game runs. That is a speed the system has itself,
for loading screens, and more than games normally get (1020 MHz). In handheld mode the graphics chip is set to 460 MHz, the highest speed
games get there. Both go back when you leave the game.
</details>

<details>
<summary><b>Where are my saves, and what do I send when something goes wrong?</b></summary>
<br>

Saves are on the SD card in `switch/3dnewland/user/native-save`. Keep a copy of your own. The logs are in `switch/3dnewland/user/logs`, one
file for each start, the newest ten. Say where in the game you were and whether the console was docked.
</details>

<br>

## What is in this repository

| | |
| --- | --- |
| `build-windows.bat`, `build-macos.command`, `build-linux.sh`, `build-immutable.sh` | the build scripts |
| `repo/` | 3DNewLand with the changes for the Switch. [Its own README](repo/README.md) describes the PC version |
| `tools/` | the rest of the build scripts, the graphics driver and its recipe, and tools for testing |

## Credits

- **[3DNewLand](https://github.com/gminustwo/3DNewLand)** by gminustwo and contributors: the native port this is a fork of, built on
  **[msr2ds](https://github.com/gminustwo/msr2ds)**.
- **[RedPepper](https://github.com/3dsdecomp/redpepper)** by 3dsdecomp and contributors: the names of the game's functions and classes.
- **[devkitPro](https://devkitpro.org)** and **[switchbrew](https://github.com/switchbrew)**: the compiler, libnx and nx-hbloader.
- **[ouncebrew](https://pkg.ouncebrew.org)**: libounce, the graphics driver OunceVK and libkaihen, for the Switch 2.
- **[Mesa](https://mesa3d.org)**, and **[SwitchWaker](https://github.com/centollOS/SwitchWaker)** for the changes that keep finished shaders on
  the SD card.
- Everyone else is in the settings under **Credits**.
- The Switch version was made entirely with the help of [Claude](https://claude.com/claude-code), Anthropic's AI assistant.

## Legal

Independent fan project, not affiliated with or endorsed by Nintendo. Super Mario and Nintendo Switch are trademarks of Nintendo. You must
supply your own legally obtained copy of the game.

The licenses are those of 3DNewLand: `repo/native` is [GPL-3.0-or-later](repo/native/LICENSE), `repo/src` and `repo/tools` are
[GPL-2.0-or-later](repo/license.txt). The build scripts and `tools/` are GPL-3.0-or-later; the graphics driver and the patches in `tools/mesa` are MIT. These licenses
cover the port, not the game: what 3DNewLand says about [the game's code](repo/README.md#license) applies here too.
