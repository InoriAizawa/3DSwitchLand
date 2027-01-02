# Super Mario 3D Land for the Switch: the full guide

The build script turns your own copy of Super Mario 3D Land into a program for your Switch 1 or Switch 2. You need no programming
knowledge: start the script and answer its questions. [README.md](README.md) says what this port is and how far it has come.

| System | Script |
| --- | --- |
| Windows 10 and 11 | `build-windows.bat` |
| macOS 13 and newer | `build-macos.command` |
| Linux | `build-linux.sh` |
| Linux with a read-only system: NixOS, Silverblue, Bazzite, SteamOS and others | `build-immutable.sh` |

**Contents:** [What you need](#what-you-need) · [Windows](#windows) · [macOS](#macos) · [Linux](#linux) ·
[Linux with a read-only system](#linux-with-a-read-only-system) · [What the script asks](#what-the-script-asks) · [SD card](#putting-it-on-the-sd-card) · [Playing](#playing) ·
[Settings](#settings) · [Saves and logs](#saves-and-logs) · [New version](#building-a-new-version) · [Options](#options) ·
[Problems](#if-something-goes-wrong) · [What gets installed](#what-gets-installed-and-how-to-remove-it) ·
[What has been tested](#what-has-been-tested) · [By hand](#building-by-hand)

## What you need

- **Your own copy of the game** as a decrypted `.3ds`, `.cci` or `.cxi` file. The script accepts these versions:

  | Version | Revision |
  | --- | --- |
  | America (`CTR-P-AREE`) | 1 |
  | Europe (`CTR-P-AREP`) | 2 |
  | Japan (`CTR-P-AREJ`) | 2 |
  | Korea (`CTR-P-AREK`) | the first |
  | Taiwan (`CTR-P-AREW`) | the first |

  The script checks the file and says so if it is another one, encrypted or not complete.
- **A console that already runs homebrew**, with about 400 MB free on its SD card: a Switch 1 with Atmosphère, or a Switch 2 with kaiHEN.
- **A 64-bit computer** with about 3 GB of free space (4 GB to build for both consoles), and an internet connection for the first run.
- Some patience. From nothing to the finished folder it took 10 to 13 minutes with 4 processor cores, and 5 to 9 minutes with 6 to 12.
  Building for the other console afterwards takes another minute or two. A slow internet connection adds to that. Later builds take
  seconds to a few minutes.

Put the project into a folder with a plain name, for example `C:\3DSwitchLand` on Windows or `3DSwitchLand` in your home folder elsewhere. The
build tools cannot work with spaces or characters like `'`, `&` or `$` in the path, on Windows also not with letters like `ü`. The script
tells you if it finds one.

## Windows

1. On the project's GitHub page choose **Code**, then **Download ZIP**.
2. Right-click the ZIP and choose **Extract All**. The suggested folder is fine. Do not use a folder that OneDrive keeps in the cloud; on
   many computers that includes the desktop and the documents.
3. Open the unpacked folder until you see `build-windows` (`build-windows.bat`), and double-click it.
4. Windows warns that it cannot verify the publisher, because the script is not signed. Choose **Run**. If it says "Windows protected your
   PC" instead, choose **More info**, then **Run anyway**.
5. Answer [the questions](#what-the-script-asks). You can drop the game file into the window.

Nothing is installed in Windows itself, and no administrator rights are needed. Everything goes into the folder `.deps` of the project:
Python, CMake, Ninja, Zig, and devkitPro's compiler with the package manager of [MSYS2](https://www.msys2.org).

For the [options](#options), open the Command Prompt in the project's folder: type `cmd` into the address bar of the Explorer and press
Enter. Then, for example: `build-windows.bat --check`.

## macOS

1. On the project's GitHub page choose **Code**, then **Download ZIP**, and unpack it with a double-click.
2. Open **Terminal**. Type `cd` and a space, drop the unpacked folder into the window, and press Enter.
3. Start the script:

   ```sh
   bash build-macos.command
   ```

   Use Terminal for this, not a double-click: macOS normally blocks downloaded scripts that are not signed by a registered developer.
4. If macOS asks whether Terminal may use your downloads folder, allow it.
5. Answer [the questions](#what-the-script-asks), and enter your password when asked; it installs devkitPro's package manager.

On a Mac with an Apple processor the script also installs **Rosetta** if it is missing, because devkitPro makes its compiler for Intel
processors. Rosetta is a part of macOS and is there up to macOS 27. Apple's developer tools are not needed.

## Linux

1. Get the project, and open a terminal in its folder:

   ```sh
   git clone --depth 1 https://github.com/InoriAizawa/3DSwitchLand.git
   cd 3DSwitchLand
   ```

   Without Git: on the project's GitHub page choose **Code**, then **Download ZIP**, and unpack it.
2. Start the script:

   ```sh
   bash build-linux.sh
   ```

3. Enter your password when asked; it installs the tools.
4. Answer [the questions](#what-the-script-asks).

On Ubuntu, Debian, Fedora and their relatives the script sets up everything. On Arch and others, set up devkitPro's package manager once
[as described by devkitPro](https://devkitpro.org/wiki/devkitPro_pacman), then start the script.

On Fedora, devkitPro's packages are installed with Fedora's own `pacman` program. It comes with the package sources of Arch Linux; the
script switches those off, because their packages do not belong on Fedora. The original settings stay in `/etc/pacman.conf.original`.

## Linux with a read-only system

On some Linux systems programs cannot be installed the usual way: NixOS, Fedora Silverblue and Kinoite, Bazzite, SteamOS, openSUSE Aeon
and others. For these there is `build-immutable.sh`.

It changes nothing on your system. Everything the build needs goes into a **container**, a small Fedora Linux that runs beside your
system, and the normal script runs in there. It only writes in your home folder.

1. Put the project in your home folder. The game file can be anywhere.
2. Open a terminal in the project's folder and start the script:

   ```sh
   bash build-immutable.sh
   ```

3. Press Enter when it asks whether to make the container. After that it installs everything without asking again.
4. Answer [the questions](#what-the-script-asks) about the game file and the folder. The folder for the finished files has to be in your
   home folder.

The script needs Podman or Docker, and most of these systems bring one of them along. If you have neither, it tells you what to do.

## What the script asks

It works in six steps and asks before it installs anything. Where it shows `[Y/n]`, Enter means yes.

1. **Installing what is missing.** It lists what it wants to install and asks. The parts for the Switch 2 have a question of their own,
   because they come from another project, [ouncebrew](https://pkg.ouncebrew.org). If you only want to build for the Switch 1, you can answer
   `n` there.
2. **Checking.** It prints a list with `ok` or `MISSING` for every part. There is nothing to answer.
3. **What to build.**
   - Type `1` for the Switch 1 or `2` for the Switch 2. To build for both, start the script twice.
   - Type the path of your game file, or drop the file into the window, and press Enter. On later runs it offers the same file again.
   - Type the folder for the finished files, or press Enter for `build/finished` in the project (Switch 2: `build/finished-switch2`). It
     can also be the SD card itself.
4. **Translating the game.** The game's code becomes code for the Switch's processor. This is the longest part, and it is only done once;
   both consoles use the same result.
5. **The graphics driver.** For the Switch 1 this is an OpenGL driver with an addition that keeps finished shaders on the SD card. On Linux
   it is built, also only once. On Windows and macOS it comes with the project, because its own build needs tools these systems do not have.
   The Switch 2 uses the Vulkan driver OunceVK, which was installed in step 1.
6. **Building the program.** At the end you see where the files are.

You can stop with Ctrl+C at any time. Start the script again to go on; what is finished is kept.

## Putting it on the SD card

Copy the folder `switch` from `build/finished` (Switch 2: `build/finished-switch2`) to the top of the SD card. If the card has a `switch` folder already, let them be merged.
The card should then look like this:

```text
switch/3dnewland/
  3dnewland.nro
  user/game.3ds
  user/nl/recomp-android/libnl_aot.so
  user/nl/recomp-android/module.json
```

The name `recomp-android` is right: the Switch runs the same translated code as 3DNewLand's Android version.

The program `3dnewland.nro` only runs on the console it was built for. The other files are the same for both.

These files contain your copy of the game. They are for you only; please do not share them.

## Playing

Start the Homebrew Menu **with full memory**: hold R while you start any game, until the menu opens. Then choose **3DNewLand**, on the
Switch 2 **3DNewLand (Switch 2)**. From the album the program does not get enough memory.

While you play for the first time, new places can stutter for a moment, because the console prepares the shaders for them. It keeps them on
the SD card, and the next time is smoother.

| Button | What it does |
| --- | --- |
| Left stick or D-pad | move |
| A or B | jump. In menus, A confirms and B goes back |
| X or Y | run, throw, use a power-up |
| L, R, ZL or ZR | crouch; in the air: ground pound |
| Right stick | turn the camera |
| + | pause |
| - | use the stocked item |
| + and - together | settings |
| - and R | quick save |
| - and L | quick load |
| Press the right stick | fast-forward while held |

To leave, open the settings and choose **Return to Homebrew Menu**, twice to confirm. Save in the game first.

On the Switch 1, the processor runs at 1785 MHz instead of 1020 MHz during the game, and in handheld mode the graphics chip at 460 MHz. Both are
speeds the system uses itself. They go back when you leave. On the Switch 2 the program does not change any speeds.

## Settings

Press **+** and **-** together. The game stands still while the settings are open.

**Game**

| Setting | Meaning |
| --- | --- |
| Language | the language of the game's text, as far as your version of the game has several. Changes at the next start |
| 3DS mode | both screens as on the 3DS, one above the other. Changes at the next start |
| Credits | the projects this port is made with |
| Return to Homebrew Menu | ends the game |

**Display**

| Setting | Meaning |
| --- | --- |
| Video preset: Recommended | Switch 1: 3x resolution (720p), Switch 2: 5x (1200p). Both at 30 FPS. This is the standard |
| Video preset: Minimum | Switch 1: 2x resolution (480p), Switch 2: 3x (720p). Both at 30 FPS, and saves power |
| More video options | resolution, frame rate, colors and more, one by one. More than Recommended can be too much for the console |
| The HUD and More HUD options | what the game shows at the edges, where, and how large |

If a setting makes the game unplayable, delete `switch/3dnewland/user/nl/settings.ini` on the SD card. The next start uses the standard
settings again.

## Saves and logs

Everything is in `switch/3dnewland/user` on the SD card:

| Folder or file | What it is |
| --- | --- |
| `native-save` | your saves. Keep a copy of your own. To go on playing on the other console, copy this folder |
| `states` | quick saves. They only work with the build they were made with |
| `nl/settings.ini` | your settings |
| `shaders` | Switch 1: finished shaders. Can be deleted; the console makes them again |
| `logs` | one log for each start, the newest ten |

The Switch 2 keeps its finished shaders beside the program, in `pwr_pipelines.bin` and `pwr_shaders.bin`. These can be deleted, too.

## Building a new version

If you got the project with Git, run `git pull` and start the script again. It only builds what has changed. Then copy the `switch` folder to the SD card again and replace the files there. Your saves and
settings stay. Quick saves from the older build no longer load, so save in the game before you change versions.

If you downloaded a ZIP, unpack the new one into a new folder and start the script there. It downloads its tools again; afterwards you can
delete the old folder.

## Options

Without options the script asks for everything. With options it can run without questions, for example:

```sh
bash build-linux.sh --console 2 --game "/path/to/game.3ds" --output ~/switch-card --yes
```

```bat
build-windows.bat --console 2 --game "D:\Games\game.3ds" --output E:\ --yes
```

| Option | Meaning |
| --- | --- |
| `--console 1` or `--console 2` | which console to build for: Switch 1 or Switch 2 |
| `--game FILE` | your game file |
| `--output FOLDER` | folder for the finished files. It can be the SD card itself |
| `--jobs NUMBER` | how many files are compiled at once. Less needs less memory |
| `--yes` | installs without asking, takes the standard answers and replaces an earlier build in the folder. It still asks for the console if `--console` is missing |
| `--check` | only shows what is installed |
| `--help` | lists the options |
| `--remove` | only for `build-immutable.sh`: deletes the container with everything installed in it |

Even with `--yes`, the first run can ask for your password on Linux and macOS, and a Mac shows Apple's license for Rosetta.

## If something goes wrong

The last lines on the screen say what happened. Starting the script again is safe: it goes on with what is still missing.

| Message or problem | What to do |
| --- | --- |
| A part is `MISSING` | Start the script again without `--check` and agree to install it |
| `That file is encrypted` | The script needs a decrypted file |
| `The file is not complete` | Copy or dump it again |
| `This is not Super Mario 3D Land` or `Another revision, or a modified or damaged dump?` | Compare your file with [the list of versions](#what-you-need) |
| `That is not a file the game can be made from` | It has to be a `.3ds`, `.cci` or `.cxi` file. A `.cia` file does not work |
| `That file is compressed` | Decompress it first, for example with the 3DS emulator Azahar |
| `Only the Switch 1 can be built for…` | The Switch 2's parts are not installed. Start the script again and agree to them |
| `The ready-made shaders do not belong to this version…` | Files of two versions are mixed. Unpack the project into a new, empty folder |
| `wrong checksum` | The download was incomplete or changed, and was deleted. Start again |
| `The build tools cannot work in a folder with…` | Move the project to a folder with a plain name |
| `The rest of the project is not here` | The script was started inside the ZIP. Unpack all of it first |
| `The project is in a folder that OneDrive copies…` | Move the project to another folder, for example `C:\3DSwitchLand` |
| `The name of the project's folder is too long…` | Move the project to a folder with a short name |
| `The project is on a Windows drive…` | Linux only: move the project into your Linux home folder |
| `Rosetta is still missing` | Start the script again and type `A` when Apple shows its license |
| `Your devkitPro has the compiler…` | Yours is older than the one this version is made with. Agree to the update |
| `Killed` or `out of memory` | Start again with `--jobs 1` |
| `This Linux keeps its system read-only…` | Use [`build-immutable.sh`](#linux-with-a-read-only-system) |
| `The container could not be made` or `does not start` | Start `bash build-immutable.sh --remove`, then try again |
| The game does not start on the console | Check that you built for this console, compare the SD card with [the list above](#putting-it-on-the-sd-card), and start with full memory (hold R) |

For a problem with the build, the file `logs/switch-build.log` in the project's folder has the details. For a problem on the console, use the
newest file in `switch/3dnewland/user/logs` on the SD card, and say where in the game you were. Both can contain names of your folders; the
build log's often include your user name.

## What gets installed, and how to remove it

| What | Where | Size |
| --- | --- | --- |
| devkitPro: the compiler and the Switch libraries | Linux and macOS: `/opt/devkitpro`. Windows: `.deps` in the project | about 0.7 GB |
| For the Switch 2, from ouncebrew: libounce, OunceVK and libkaihen | beside devkitPro's | 0.3 GB |
| Linux only, from your system: CMake, Ninja, Meson, Mako, Bison, Flex, Patch, XZ, pkg-config, Binutils, Which, and if missing Python, `curl`, `wget`, `tar`, `gzip` and `ca-certificates` | your system | up to 0.6 GB, depending on what is there |
| macOS only, on Apple processors: Rosetta | your system | |
| Zig, Capstone, Vulkan headers and the graphics driver; on Windows and macOS also Python, CMake and Ninja | `.deps` in the project | about 0.6 GB |
| Build files and the finished folder | `build` in the project | about 0.6 GB, for both consoles 1.1 GB |

With `build-immutable.sh`, devkitPro and the programs are in the container `3dswitchland-build` instead, which takes about 1.5 GB. It stays
there for the next build.

To remove everything, delete the project's folder. **On Windows that is all.** Remove devkitPro only if you do not build other homebrew with
it:

- **macOS:** delete `/opt/devkitpro`, the files that begin with `dkp-` in `/usr/local/bin`, `/etc/paths.d/devkitpro-tools` and
  `/Library/LaunchAgents/devkit.env.plist`.
- **Ubuntu and Debian:** `sudo apt remove devkitpro-pacman`, then delete `/opt/devkitpro`.
- **Fedora:** `sudo pacman -Rns $(pacman -Qq)`, then `sudo dnf remove pacman`. The first command removes everything that was installed with
  `pacman`; on Fedora that is normally only devkitPro and the Switch 2's parts.
- **Read-only systems:** `bash build-immutable.sh --remove`, before you delete the project's folder.

## What has been tested

The script:

| System | State |
| --- | --- |
| Windows | Complete for both consoles, on a fresh Windows 11 Home (26H2, Intel/AMD) in a virtual machine, from the ZIP to the finished folder. **Not run on Windows 10 yet** |
| macOS | **Not run on a real Mac yet.** Only rehearsed on Linux, for both consoles, with the real downloads for Macs and stand-ins for Apple's programs |
| Ubuntu | Complete for both consoles, on a fresh Ubuntu 24.04 (Intel/AMD), from installing to the finished folder |
| Fedora | Complete for both consoles, on a fresh Fedora 45 (Intel/AMD), from installing to the finished folder |
| Linux with a read-only system | `build-immutable.sh` complete with Podman for both consoles, from installing to the finished folder, but on Ubuntu. **Not run on a read-only system yet**, and not with Docker |
| Windows with WSL | **Not run yet.** `build-windows.bat` is the better way |
| Linux on Arm processors | **Not run yet** |

- The European version was built as a `.3ds` and as a `.cxi` file. The other four versions were not built with this script yet.
- The fresh Linux systems were containers. They contain less than an installed system does, so nothing was there by accident.
- From the same game file, every system made exactly the same translated code as the build that runs on the Switch. Windows and Linux also
  made the same program, except for the number that the linker gives to every build.
- devkitPro always installs its newest compiler, 16.2.0 in these tests. The versions that ran on a console so far were made with 16.1.0.
- On the Switch 2, the version that ran also had a list of the game's shaders with it. The script cannot include that list, because it is
  made from the game. Without it the console prepares more while you play for the first time, and uses a slower general shader for a part of
  the drawing. This has not been tried on a console yet.

The program on the console: see [State of the port](README.md#state-of-the-port).

## Building by hand

The script runs these steps, here for Linux; you need them only for changes to the port. They expect the tools from the table above, and Zig and Capstone
in `.deps/kit`, where the script puts them.

```sh
export DEVKITPRO=/opt/devkitpro

# the game's code
python3 repo/tools/nl/recomp/build_module.py --dump game.3ds --user build/game/mine --kit "$PWD/.deps/kit" --target android-arm64

# the graphics driver, into .deps/mesa/prefix
bash tools/mesa.sh

# the program, build/switch1/3dnewland.nro
cmake -S repo/native -B build/switch1 -G Ninja -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_TOOLCHAIN_FILE=/opt/devkitpro/cmake/Switch.cmake \
    -DNL_SWITCH_MESA="$PWD/.deps/mesa/prefix" -DNL_VULKAN_HEADERS="$PWD/.deps/Vulkan-Headers-1.4.341/include"
cmake --build build/switch1

# the program for the Switch 2, build/switch2/3dnewland.nro; it needs the packages libounce, ouncevk and libkaihen, and glslc
cmake -S repo/native -B build/switch2 -G Ninja -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_TOOLCHAIN_FILE=/opt/devkitpro/libounce/cmake/Switch2.cmake
cmake --build build/switch2
```

`tools/mesa-pack.sh` packs the finished driver into `tools/mesa/driver.tar.xz`, which the scripts for Windows and macOS use. Do that after
a change to the driver.

The Switch 2's shaders are in `tools/ready-shaders.tar.xz` in compiled form, so the script does not need `glslc`. After a change to the
shaders, build by hand as above, then pack them again: `python3 tools/ready_shaders.py build/switch2/shaders`. The script refuses shaders
that do not match the source.

`3dnewland.elf` in the same folder belongs to the program with the same build; keep it to read crash reports.
