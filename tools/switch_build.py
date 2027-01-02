"""Builds 3DSwitchLand, Super Mario 3D Land for the Nintendo Switch or the Switch 2, from your own copy of the game.

Started by build-linux.sh (and in a container by build-immutable.sh), build-windows.bat and build-macos.command, which
install Python and, on Linux and macOS, devkitPro's package manager. Everything after that is here: install what is missing,
check it, ask for the console and the game, translate the game's code, make the graphics driver ready, build the program,
and put together the folder for the SD card.

On Windows everything is a normal Windows program in the project's own folder; nothing is installed in Windows itself.
Only devkitPro's packages need more, MSYS2's package manager, which is unpacked there, too.
"""
import argparse
import contextlib
import ctypes
import hashlib
import io
import json
import os
import platform
import re
import shlex
import shutil
import struct
import subprocess
import sys
import tarfile
import zipfile
from pathlib import Path

sys.dont_write_bytecode = True
ROOT = Path(__file__).resolve().parent.parent
SOURCE = ROOT / "repo"
RECOMPILER = SOURCE / "tools" / "nl" / "recomp"
sys.path[:0] = [str(RECOMPILER), str(ROOT / "tools")]  # (the small Python on Windows does not look beside this file by itself)
import build_module  # noqa: E402  (knows the releases of the game and translates its code)
import ready_shaders  # noqa: E402  (the Switch 2's shaders in compiled form)

WINDOWS = os.name == "nt"
MAC = sys.platform == "darwin"
LINUX = not WINDOWS and not MAC
SCRIPT = "build-windows.bat" if WINDOWS else "build-macos.command" if MAC else "build-linux.sh"
EXAMPLE = "C:\\3DSwitchLand" if WINDOWS else "~/3DSwitchLand"  # a good place for the project
TOOLS = ROOT / ".deps"  # everything downloaded for this project alone
MSYS = TOOLS / "msys64"  # Windows: MSYS2, a small Unix environment, for devkitPro's package manager
MSYS_SETTINGS = MSYS / "etc" / "pacman-3dswitchland.conf"  # the package manager's, with devkitPro's sources
DEVKITPRO = MSYS / "opt" / "devkitpro" if WINDOWS else Path("/opt/devkitpro")
BUILD_TOOLS = TOOLS / "tools"  # Windows and macOS: CMake and Ninja
KIT = TOOLS / "kit"
DRIVER = TOOLS / "mesa"  # Linux: tools/mesa.sh works there
READY_DRIVER = ROOT / "tools" / "mesa" / "driver.tar.xz"  # Windows and macOS: the same driver, built already (tools/mesa-pack.sh)
WORK = ROOT / "build"
LOG = ROOT / "logs" / "switch-build.log"
LAST_GAME = WORK / "game" / "last-game.txt"
# Which shaders the game uses, if this computer has such a list (tools/programs.py makes it from a console's own). It comes
# from the game, so the repository has none; without it the console makes each shader when it is first wanted, and keeps it.
SHADER_LIST = TOOLS / "seen-programs.bin"
SHADER_LISTS_2 = [TOOLS / "seed2" / name for name in ("pwr_shaders.start.bin", "pwr_fragments.start.bin")]  # the same for the Switch 2 (tools/vkseed.py)
CARD = Path("switch") / "3dnewland"  # the program's folder on the SD card
STEPS = 6
OLDEST_CMAKE = (3, 20)
OLDEST_COMPILER = 16  # the builds that ran on a console were made with devkitA64 16.1.0
# Set by build-immutable.sh, which runs all of this in a container: the folders the container shares with the real system.
SHARED = [Path(folder) for folder in os.environ.get("NL_CONTAINER_FOLDERS", "").split(":") if folder]
STARTED_IN = Path(os.environ.get("NL_STARTED_IN") or os.getcwd())  # (the starting scripts go to the project's folder)
PYTHON = [sys.executable] + (["-X", "utf8"] if WINDOWS else [])
REAL_SYSTEM = Path("/run/host")  # the rest of the real system as the container sees it, only for reading
LONGEST_FOLDER = 90  # Windows: devkitPro's longest path below the project's folder has 160 characters, and 259 is the most there can be
# File systems that cannot hold a build folder, or only a very slow one: Windows' drives in WSL, shared folders, memory cards.
UNFIT_FOR_BUILDING = {"vboxsf", "9p", "drvfs", "cifs", "smb3", "nfs", "nfs4", "vfat", "exfat"}

# Linux: programs of the system itself: name, what to look for (a program, or a module of Python), which consoles need it, and its
# package for apt, dnf and pacman. Most are for the Switch 1's graphics driver, which is built here.
SYSTEM = [
    ("CMake", "cmake", (1, 2), ("cmake", "cmake", "cmake")),
    ("Ninja", "ninja", (1, 2), ("ninja-build", "ninja-build", "ninja")),
    ("Meson", "meson", (1,), ("meson", "meson", "meson")),
    ("Mako for Python", "python:mako", (1,), ("python3-mako", "python3-mako", "python-mako")),
    ("Bison", "bison", (1,), ("bison", "bison", "bison")),
    ("Flex", "flex", (1,), ("flex", "flex", "flex")),
    ("Patch", "patch", (1,), ("patch", "patch", "patch")),
    ("XZ", "xz", (1,), ("xz-utils", "xz", "xz")),
    ("pkg-config", "pkg-config", (1,), ("pkg-config", "pkgconf-pkg-config", "pkgconf")),
    ("Binutils (nm)", "nm", (1,), ("binutils", "binutils", "binutils")),
    ("Which", "which", (1,), ("debianutils", "which", "which")),  # devkitPro's Meson files use it; a small Fedora has none
]
INSTALLERS = [("apt-get", "apt", 0), ("dnf", "dnf", 1), ("pacman", "pacman", 2)]  # (Fedora can have a pacman too, for devkitPro)

# What a build needs from devkitPro: name, file (a program's without Windows' .exe), consoles, package.
PARTS = [
    ("Compiler (devkitA64)", "devkitA64/bin/aarch64-none-elf-g++", (1, 2), "devkitA64"),
    ("CMake files for the Switch", "cmake/Switch.cmake", (1, 2), "switch-cmake"),
    ("NRO tool", "tools/bin/elf2nro", (1, 2), "switch-tools"),
    ("Title and version tool", "tools/bin/nacptool", (1, 2), "switch-tools"),
    ("SDL 2", "portlibs/switch/lib/libSDL2.a", (1, 2), "switch-sdl2"),
    ("libpng", "portlibs/switch/lib/libpng.a", (1, 2), "switch-libpng"),
    ("zlib", "portlibs/switch/lib/libz.a", (1, 2), "switch-zlib"),
    ("Zstandard", "portlibs/switch/lib/libzstd.a", (1, 2), "switch-libzstd"),
    ("Switch 1 library (libnx)", "libnx/lib/libnx.a", (1,), "libnx"),
    ("Switch 1 graphics library (libdrm_nouveau)", "portlibs/switch/lib/libdrm_nouveau.a", (1,), "switch-libdrm_nouveau"),
    ("pkg-config for the Switch 1", "portlibs/switch/bin/aarch64-none-elf-pkg-config", (1,), "switch-pkg-config"),
] + ([
    ("Meson files for the Switch 1", "meson-cross.sh", (1,), "dkp-meson-scripts"),
    ("Compiler settings for the Switch 1", "switchvars.sh", (1,), "dkp-toolchain-vars"),
] if LINUX else []) + [
    ("Switch 2 library (libounce)", "libounce/cmake/Switch2.cmake", (2,), "libounce"),
    ("Switch 2 graphics (OunceVK)", "portlibs/switch2/lib/libouncevk.a", (2,), "ouncevk"),
    ("Switch 2 loader library (libkaihen)", "portlibs/switch2/lib/libkaihen.a", (2,), "libkaihen"),
]
# These do not come from devkitPro but from the ouncebrew project, a second source for the same package manager.
OUNCE_PACKAGES = {"libounce": 38, "ouncevk": 28, "libkaihen": 1}  # with the MB to download
OUNCE_SERVER = "https://pkg.ouncebrew.org"
OUNCE_KEY = "DFEAE7FA965D1E6C0D41D4D75DB9FDBFA4A4DE29"
DEVKITPRO_PUBLIC_KEY = ROOT / "tools" / "devkitpro.asc"  # signs its packages
DEVKITPRO_KEY = "BC26F752D25B92CE272E0F44F7FD5492264BB9D0"

# Downloads for this project alone, each from its own project and checked. Zig and Capstone are the ones 3DNewLand's start
# screen uses (repo/native/runtime/nl/launcher.cpp).
PYPI = "https://files.pythonhosted.org/packages/"
MACHINE = "x86_64" if WINDOWS else {"arm64": "aarch64"}.get(platform.machine(), platform.machine())
SYSTEM_NAME = ("windows-" if WINDOWS else "macos-" if MAC else "linux-") + MACHINE
ZIG = {
    "linux-x86_64": ("https://ziglang.org/download/0.15.2/zig-x86_64-linux-0.15.2.tar.xz",
                     "02aa270f183da276e5b5920b1dac44a63f1a49e55050ebde3aecc9eb82f93239"),
    "linux-aarch64": ("https://ziglang.org/download/0.15.2/zig-aarch64-linux-0.15.2.tar.xz",
                      "958ed7d1e00d0ea76590d27666efbf7a932281b3d7ba0c6b01b0ff26498f667f"),
    "windows-x86_64": ("https://ziglang.org/download/0.15.2/zig-x86_64-windows-0.15.2.zip",
                       "3a0ed1e8799a2f8ce2a6e6290a9ff22e6906f8227865911fb7ddedc3cc14cb0c"),
    "macos-x86_64": ("https://ziglang.org/download/0.15.2/zig-x86_64-macos-0.15.2.tar.xz",
                     "375b6909fc1495d16fc2c7db9538f707456bfc3373b14ee83fdd3e22b3d43f7f"),
    "macos-aarch64": ("https://ziglang.org/download/0.15.2/zig-aarch64-macos-0.15.2.tar.xz",
                      "3cc2bab367e185cdfb27501c4b30b1b0653c28d9f73df8dc91488e66ece5fa6b"),
}
CAPSTONE = {
    "linux-x86_64": (PYPI + "d1/39/17747862222bb062e86b501f1f148d5ff589b77908b080d30f7f085cbfb7/"
                     "capstone-5.0.9-py3-none-manylinux_2_17_x86_64.manylinux2014_x86_64.whl",
                     "273fd8d747d2e35c88f91450be51a603ecfaafb00d96d9f315dcb8689c86193e"),
    "linux-aarch64": (PYPI + "45/d9/dbeadb9fcd461e608ce79b1cb647fed6baa812fa6e1c68b0ba5ef81291af/"
                      "capstone-5.0.9-py3-none-manylinux_2_17_aarch64.manylinux2014_aarch64.whl",
                      "41772ad0c71aa5d3e97d541e802593c2e71fb94ac7e20d4202f97ce2a3eb8ed5"),
    "windows-x86_64": (PYPI + "50/e6/6f06fdb6a9ed32b2f7cd9c036b92d5324112c3ef7080f2c71efc367d40dd/capstone-5.0.9-py3-none-win_amd64.whl",
                       "732cedbbb56d42e723f14d7af6387f1454194a820b4b96b56d1e53f865ef85d0"),
    "macos-x86_64": (PYPI + "70/74/d00de02c62ce864c6b43796c524516ea064e3e6fc1327d452f78270e8323/capstone-5.0.9-py3-none-macosx_10_9_x86_64.whl",
                     "8c4a1d7134d7d5290e5d77066500385f2c7a4bf66835ccbfde5180042d508b3c"),
    "macos-aarch64": (PYPI + "42/9a/4eecfbc94961cda70301fd13de69042be1943bee456e37bc1369840601b1/capstone-5.0.9-py3-none-macosx_11_0_arm64.whl",
                      "fc269c5082e17d7f9f265cd6980e2fdc6ab572df913951d76db0357e06b8001d"),
}
# CMake and Ninja as their projects publish them for Python: plain archives with the finished programs in them.
CMAKE = (PYPI + "2c/ce/475f5b71b30c31072d2ad0740fac7a34c9971e94aea4ee9bf64813dba7ad/cmake-4.5.2-py3-none-win_amd64.whl",
         "e09c9d6a270c6c2dbf3cc281003c2e9b99d6675a17256b6ea8bbf27be88c88e4") if WINDOWS else \
        (PYPI + "7e/39/d0cde8b4b9ff1966d42aa3da75e23274462f4735f631e8398bd561387287/cmake-4.5.2-py3-none-macosx_10_10_universal2.whl",
         "3babd61f17ad99759fc0f1a3a2ad44bf1afd710bee360874d5c9533ee2af22f8")
NINJA = (PYPI + "3f/dd/3766b5f4d32e8a9b97d195496b0b01fbbe2e1a41669dab0cd6492a6ce199/ninja-1.13.2-py3-none-win_amd64.whl",
         "1293f4078278b70d0ee4b6cc8f3a9e030656c9b2f59909970343c4fe76070118") if WINDOWS else \
        (PYPI + "b5/b8/90a9518f2264637084d6199bc20c2f3fb97fefc4c474d277720150c3bd6d/ninja-1.13.2-py3-none-macosx_10_9_universal2.whl",
         "fd82e26c0706ad4ab88e5fdd26f3fab0a987a90f810160f6c322e752c6af298b")
CMAKE_PROGRAM = BUILD_TOOLS / "cmake" / "data" / "bin" / "cmake"
NINJA_PROGRAM = BUILD_TOOLS / "ninja-1.13.2.data" / "scripts" / "ninja"
MSYS2 = ("https://github.com/msys2/msys2-installer/releases/download/2026-12-16/msys2-base-x86_64-20261216.tar.xz",
         "4fc0648206189b7a97146dcd52ab305e26f64475910d7933f2e905d3d5c2b702")
VULKAN_VERSION = "1.4.341"
VULKAN = (f"https://github.com/KhronosGroup/Vulkan-Headers/archive/refs/tags/v{VULKAN_VERSION}.tar.gz",
          "8876aad926b2e72bdefddc34885472d5332e2d20aa3ed57313466f0bc982cf3f")
VULKAN_FOLDER = TOOLS / f"Vulkan-Headers-{VULKAN_VERSION}"

CONSOLES = {
    1: {"console": "Switch 1", "toolchain": "cmake/Switch.cmake", "on Windows": "switch-windows.cmake",
        "folder": WORK / "switch1", "finished": WORK / "finished", "menu": "3DNewLand"},
    2: {"console": "Switch 2", "toolchain": "libounce/cmake/Switch2.cmake", "on Windows": "switch2-windows.cmake",
        "folder": WORK / "switch2", "finished": WORK / "finished-switch2", "menu": "3DNewLand (Switch 2)"},
}


class Problem(Exception):
    """Something the person has to know about; ends the script with this text."""


def title(number, text):
    print(f"\n== Step {number} of {STEPS}: {text} ==\n", flush=True)


def note(text):
    LOG.parent.mkdir(parents=True, exist_ok=True)
    with open(LOG, "a", encoding="utf-8", errors="replace") as file:
        file.write(text.rstrip("\n") + "\n")


def ask(question):
    try:
        return input(question + " ").strip()
    except EOFError:
        raise Problem("The script needs an answer here, but there is no keyboard to read from.")


def agree(question, options, default=True):
    if options.yes:
        return default
    while True:
        answer = ask(f"{question} [{'Y/n' if default else 'y/N'}]").lower()
        if not answer:
            return default
        if answer in ("y", "yes"):
            return True
        if answer in ("n", "no"):
            return False


def agree_to_install(question, options):
    # For the container it was asked once, before the container was made.
    return bool(SHARED) or agree(question, options)


def exe(path):
    """The file of a program: on Windows its name ends with .exe."""
    return path.with_name(path.name + ".exe") if WINDOWS else path


def environment():
    # (Someone who builds other things, too, may have settings for those. They do not belong in here.)
    values = {name: value for name, value in os.environ.items() if name.upper() not in
              ("CFLAGS", "CXXFLAGS", "CPPFLAGS", "ASMFLAGS", "LDFLAGS", "CMAKE_GENERATOR", "CMAKE_TOOLCHAIN_FILE", "CMAKE_PREFIX_PATH")}
    values.update(DEVKITPRO=DEVKITPRO.as_posix(), DEVKITA64=(DEVKITPRO / "devkitA64").as_posix(), PYTHONUTF8="1", PYTHONDONTWRITEBYTECODE="1",
                  TAR_OPTIONS="--no-same-owner")  # (root in the container: what it unpacks has to belong to the person)
    return values


def run(command, what, line_seen=None):
    """Runs a program quietly. Its output goes to the log; the lines that matter are shown when it fails."""
    command = [str(part) for part in command]
    note("\n> " + shlex.join(command))
    process = subprocess.Popen(command, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, encoding="utf-8",
                               errors="replace", cwd=ROOT, env=environment())
    lines = []
    try:
        for line in process.stdout:
            note(line)
            if line.strip():
                lines.append(line.rstrip())
            if line_seen:
                line_seen(line)
        code = process.wait()
    except KeyboardInterrupt:
        process.terminate()
        process.wait()
        raise
    if code != 0:
        problems = [line for line in lines if re.search(r"\berror\b|fatal", line, re.IGNORECASE)][:6]
        shown = problems or lines[-12:]
        raise Problem(f"{what} did not work (code {code}).\n\n" + "\n".join("  " + line[:300] for line in shown) + f"\n\nEverything is in {LOG}")
    return "\n".join(lines)


class Progress:
    """"Building: 40 %" on one line in a terminal, every 10 % elsewhere."""

    def __init__(self, what):
        self.what, self.shown = what, -1

    def at(self, done, total):
        percent = 100 * done // total if total else 100
        if percent == self.shown:
            return
        if sys.stdout.isatty():
            print(f"\r{self.what}: {percent} %  ", end="", flush=True)
        elif percent // 10 != self.shown // 10:
            print(f"{self.what}: {percent} %", flush=True)
        self.shown = percent

    def end(self):
        if sys.stdout.isatty() and self.shown >= 0:
            print()


def sha256(path):
    value = hashlib.sha256()
    with open(path, "rb") as file:
        while True:
            block = file.read(1 << 20)
            if not block:
                return value.hexdigest()
            value.update(block)


def typed_path(text):
    """A path as people type it or drop it into the window: with quotes, backslashes before spaces, or a ~."""
    text = text.strip()
    if WINDOWS:  # (the last \\ of "E:\\" is lost on the way here, and the quote after it is not)
        text = text.strip("\"'")
        return STARTED_IN / Path(text + "\\" if text.endswith(":") else text).expanduser()
    plain = STARTED_IN / Path(text).expanduser()
    if os.path.exists(plain):
        return plain
    try:
        parts = shlex.split(text)
    except ValueError:
        parts = []
    return STARTED_IN / Path(parts[0]).expanduser() if len(parts) == 1 else plain


def typed_game(text):
    path = typed_path(text)
    real = REAL_SYSTEM / str(path).lstrip("/")
    return real if SHARED and not os.path.exists(path) and os.path.exists(real) else path


def lost_in_container(folder):
    """Whether a folder would be in the container only, where nobody finds it."""
    return bool(SHARED) and not any(shared == folder.resolve() or shared in folder.resolve().parents for shared in SHARED)


def file_system(path):
    """The kind of file system a folder is on, or "" where that is not known."""
    try:
        mounts = [line.split() for line in Path("/proc/mounts").read_text().splitlines()]
    except OSError:
        return ""
    best = ("", "")
    for _, place, kind, *_ in mounts:
        place = place.replace("\\040", " ")
        if (str(path) + "/").startswith(place.rstrip("/") + "/") and len(place) >= len(best[0]):
            best = (place, kind)
    return best[1]


def check_folder():
    wrong = sorted(set(re.findall(r"[^A-Za-z0-9_.:\\/+-]" if WINDOWS else r"""['"`*?\[\]$;&|<>\s]""", str(ROOT))))
    if wrong:
        shown = " or ".join("a space" if sign.isspace() else sign for sign in wrong)
        raise Problem(f"The build tools cannot work in a folder with {shown} in its name:\n  {ROOT}\nMove the project to another folder, for example "
                      f"{EXAMPLE}.")
    if WINDOWS:
        if len(str(ROOT)) > LONGEST_FOLDER:
            raise Problem(f"The name of the project's folder is too long for the build tools:\n  {ROOT}\nMove the project to a folder with a short name, "
                          f"for example {EXAMPLE}.")
        if "onedrive" in str(ROOT).lower():
            raise Problem(f"The project is in a folder that OneDrive copies to the internet, and the build makes about 2 GB of files:\n  {ROOT}\nMove the "
                          f"project to another folder, for example {EXAMPLE}.")
        if str(ROOT).startswith("\\\\") or ctypes.windll.kernel32.GetDriveTypeW(ROOT.anchor) == 4:
            raise Problem(f"The project is on a network drive:\n  {ROOT}\nMove it to a drive of this computer, for example to {EXAMPLE}.")
    if file_system(ROOT) in UNFIT_FOR_BUILDING:
        raise Problem(f"The project is on a Windows drive, a shared folder or a memory card:\n  {ROOT}\nBuilding does not work there. Copy the project into "
                      "your Linux home folder, for example ~/3DSwitchLand, and start the script there.")


def check_space(folder, gigabytes):
    while not folder.exists():
        folder = folder.parent
    free = shutil.disk_usage(folder).free / (1 << 30)
    if free < gigabytes:
        raise Problem(f"There is too little free space in {folder}: {free:.1f} GB, but this step needs about {gigabytes} GB.")


def jobs(options):
    if options.jobs:
        return options.jobs
    cores = os.cpu_count() or 1
    try:
        if WINDOWS:
            numbers = (ctypes.c_ulonglong * 8)()  # MEMORYSTATUSEX: its own size, then the memory in bytes
            numbers[0] = ctypes.sizeof(numbers)
            megabytes = numbers[1] >> 20 if ctypes.windll.kernel32.GlobalMemoryStatusEx(numbers) else 0
        elif MAC:
            megabytes = int(subprocess.run(["sysctl", "-n", "hw.memsize"], capture_output=True, text=True).stdout) >> 20
        else:
            megabytes = int(re.search(r"MemTotal:\s+(\d+)", Path("/proc/meminfo").read_text()).group(1)) >> 10
    except (OSError, AttributeError, ValueError):
        return cores
    if not megabytes:
        return cores
    return max(1, min(cores, (megabytes - 1536) // 1024))


# Step 1

def have(what):
    if what.startswith("python:"):
        return subprocess.run([sys.executable, "-c", "import " + what.split(":")[1]], capture_output=True).returncode == 0
    return shutil.which(what) is not None


def version_of(command):
    """The first line a program says about its version, or None when it does not run."""
    try:
        result = subprocess.run([str(part) for part in command], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace", timeout=60)
    except (OSError, subprocess.TimeoutExpired):
        return None
    lines = result.stdout.strip().splitlines()
    return lines[0] if result.returncode == 0 and lines else None


def compiler_version():
    """For example 16.2.0, or None when there is no compiler or it does not run."""
    return version_of([exe(DEVKITPRO / PARTS[0][1]), "-dumpfullversion"])


def missing_parts():
    return [part for part in PARTS if not (DEVKITPRO / part[1]).is_file() and not exe(DEVKITPRO / part[1]).is_file()]


def as_root(command, what, **more):
    if os.geteuid() != 0:
        if not shutil.which("sudo"):
            raise Problem(f"{what} needs the administrator, but there is no \"sudo\" here. Install sudo, or start the script as root.")
        command = ["sudo"] + command
    note("\n> " + shlex.join(command))
    if subprocess.run(command, **more).returncode != 0:
        raise Problem(f"{what} did not work. The lines above say why.")


def install_system_programs(options):
    missing = [part for part in SYSTEM if not have(part[1])] if LINUX else []
    if not missing:
        return False
    found = next(((program, name, column) for program, name, column in INSTALLERS if shutil.which(program)), None)
    if not found:
        raise Problem("These are missing. Install them with your system's package manager, then start the script again:\n  "
                      + ", ".join(part[0] for part in missing))
    program, name, column = found
    packages = sorted({part[3][column] for part in missing})
    print(f"These come from your system and are installed with {name}:\n  " + ", ".join(packages))
    if not agree_to_install("Install them now?", options):
        raise Problem("Nothing was installed. The build needs these programs.")
    if name == "apt":
        as_root([program, "update"], "Asking for the newest packages")
    command = {"apt": ["env", "DEBIAN_FRONTEND=noninteractive", program, "install", "-y"], "dnf": [program, "install", "-y"],
               "pacman": [program, "-S", "--needed", "--noconfirm"]}[name]
    as_root(command + packages, "Installing the packages")
    return True


def install_devkitpro_packages(options):
    packages = {part[3] for part in missing_parts()}
    version = compiler_version()
    if version and int(version.split(".")[0]) < OLDEST_COMPILER:
        print(f"\nYour devkitPro has the compiler {version}. This project needs {OLDEST_COMPILER} or newer. An update changes devkitPro for everything\n"
              "else you build with it, too.")
        if not agree_to_install("Update devkitPro's compiler and Switch libraries?", options):
            raise Problem("Nothing was updated. The build needs a newer compiler.")
        packages = {part[3] for part in PARTS}
    ounce = packages & set(OUNCE_PACKAGES)
    common = packages - ounce
    if not packages:
        return False
    manager = None if WINDOWS else shutil.which("dkp-pacman") or shutil.which("pacman")
    if not WINDOWS and not manager:
        raise Problem("devkitPro's package manager is missing. See https://devkitpro.org/wiki/devkitPro_pacman")
    if common and WINDOWS:
        install_on_windows(sorted(common), options)
    elif common:
        print(f"\nThese come from devkitPro and are installed in {DEVKITPRO}:\n  " + ", ".join(sorted(common)))
        if not agree_to_install("Install them now?", options):
            raise Problem("Nothing was installed. The build needs these packages.")
        as_root([manager, "-Sy", "--needed", "--noconfirm"] + sorted(common), "Installing the packages")
    if ounce:
        print(f"\nThe Switch 2 needs more: {', '.join(sorted(ounce))} ({sum(OUNCE_PACKAGES[name] for name in ounce)} MB). This does not come from devkitPro but from the\n"
              f"ouncebrew project ({OUNCE_SERVER}), which is added to devkitPro's package manager as a second source.\n"
              "Without it you can only build for the Switch 1.")
        if agree_to_install("Add this source and install it?", options):
            add_ounce(manager)
            if WINDOWS:
                packages_in_msys(sorted(ounce), "Installing the Switch 2 packages")
            else:
                as_root([manager, "-Sy", "--needed", "--noconfirm"] + sorted(ounce), "Installing the Switch 2 packages")
    return True


def add_ounce(manager):
    """Makes ouncebrew's packages known to devkitPro's package manager."""
    dkp = not WINDOWS and Path(manager).name == "dkp-pacman"
    settings = MSYS_SETTINGS if WINDOWS else Path("/opt/devkitpro/pacman/etc/pacman.conf" if dkp else "/etc/pacman.conf")
    if re.search(r"^\[ounce\]", settings.read_text(encoding="utf-8", errors="replace"), re.MULTILINE):
        return
    source = f"\n[ounce]\nServer = {OUNCE_SERVER}\n"
    key = MSYS / "tmp" / "ounce.gpg" if WINDOWS else TOOLS / "downloads" / "ounce.gpg"
    fetch(OUNCE_SERVER + "/ounce.gpg", key)
    # Both ways only sign the key with exactly this fingerprint, and fail when the download held another one.
    if WINDOWS:
        in_msys(f"set -e; pacman-key --add /tmp/ounce.gpg; pacman-key --lsign-key {OUNCE_KEY}", "Trusting the key of the Switch 2 packages")
        with open(settings, "a", encoding="utf-8", newline="\n") as file:
            file.write(source)
    else:
        keys = shutil.which("dkp-pacman-key" if dkp else "pacman-key")
        if not keys:
            raise Problem("devkitPro's package manager is not complete: its program for keys is missing. See https://devkitpro.org/wiki/devkitPro_pacman")
        as_root([keys, "--add", str(key)], "Adding the key of the Switch 2 packages")
        as_root([keys, "--lsign-key", OUNCE_KEY], "Trusting the key of the Switch 2 packages")
        as_root(["tee", "-a", str(settings)], "Adding the source of the Switch 2 packages", text=True, input=source, stdout=subprocess.DEVNULL)
    key.unlink()


@contextlib.contextmanager
def window_kept():
    """MSYS2's programs leave the window in a mode of their own, in which lines do not end any more. Puts it back."""
    import msvcrt  # (only Windows has it)
    modes = []
    for stream in (sys.stdin, sys.stdout):
        handle, mode = ctypes.c_void_p(msvcrt.get_osfhandle(stream.fileno())), ctypes.c_ulong()
        if ctypes.windll.kernel32.GetConsoleMode(handle, ctypes.byref(mode)):
            modes.append((handle, mode))
    try:
        yield
    finally:
        for handle, mode in modes:
            ctypes.windll.kernel32.SetConsoleMode(handle, mode)


def msys(script, **more):
    """Runs lines of bash in MSYS2. Returns whether they worked."""
    values = {**environment(), "MSYSTEM": "MSYS", "CHERE_INVOKING": "1", "MSYS2_PATH_TYPE": "strict"}
    with window_kept():
        return subprocess.run([str(MSYS / "usr" / "bin" / "bash.exe"), "-lc", script], env=values, cwd=ROOT, **more).returncode == 0


def in_msys(script, what):
    note("\n> (MSYS2) " + script)
    if not msys(script):
        raise Problem(f"{what} did not work. The lines above say why.")


def packages_in_msys(packages, what):
    try:
        in_msys(f"pacman --config /etc/{MSYS_SETTINGS.name} -Sy --needed --noconfirm --disable-download-timeout " + " ".join(packages)
                + " && rm -f /var/cache/pacman/pkg/*", what)
    finally:
        # (what it leaves running would keep the folder from being deleted)
        msys("gpgconf --homedir /etc/pacman.d/gnupg --kill all", stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


def install_on_windows(packages, options):
    """devkitPro's packages, as it describes for people who have MSYS2 (https://devkitpro.org/wiki/devkitPro_pacman)."""
    print(f"The compiler and the libraries for the Switch come from devkitPro (150 MB). MSYS2 (43 MB) installs them.\n"
          f"Both go into the project's own folder {TOOLS.name}. Nothing is installed in Windows itself.")
    if not agree("Download and set them up now?", options):
        raise Problem("Nothing was installed. The build needs these packages.")
    ready = MSYS / "3dswitchland.ready"
    if not ready.is_file():
        check_space(TOOLS, 2.5)
        archive = TOOLS / "downloads" / "msys2.tar.xz"
        download(MSYS2, archive)
        print("Unpacking MSYS2...", flush=True)
        shutil.rmtree(MSYS, ignore_errors=True)
        unpack(archive, TOOLS)
        # Its own list of sources, with devkitPro's two alone: MSYS2's are not needed.
        MSYS_SETTINGS.write_text(
            "[options]\nHoldPkg = pacman\nArchitecture = auto\nSigLevel = Required DatabaseOptional\nLocalFileSigLevel = Optional\n\n"
            "[dkp-libs]\nServer = https://pkg.devkitpro.org/packages\n\n[dkp-windows]\nServer = https://pkg.devkitpro.org/packages/windows/$arch/\n", newline="\n")
        shutil.copyfile(DEVKITPRO_PUBLIC_KEY, MSYS / "tmp" / "devkitpro.asc")
        print("Setting up MSYS2. This takes a minute or two...", flush=True)
        in_msys("true", "Starting MSYS2")  # (the first start sets itself up)
        # Only signs the key with exactly this fingerprint, and fails when the file has another one.
        in_msys(f"set -e; [ -s /etc/pacman.d/gnupg/trustdb.gpg ] || pacman-key --init; pacman-key --add /tmp/devkitpro.asc; pacman-key --lsign-key {DEVKITPRO_KEY}; "
                f"rm /tmp/devkitpro.asc; pacman --config /etc/{MSYS_SETTINGS.name} -U --needed --noconfirm https://pkg.devkitpro.org/devkitpro-keyring.pkg.tar.zst",
                "Setting up devkitPro's package manager")
        ready.write_text("")
        archive.unlink()
    packages_in_msys(packages, "Installing devkitPro's packages")


def unpack(archive, folder):
    with tarfile.open(archive) as content:
        content.extractall(folder, **({"filter": "data"} if hasattr(tarfile, "data_filter") else {}))


def fetch(url, target):
    target.parent.mkdir(parents=True, exist_ok=True)
    command = ["curl", "--fail", "--location", "--retry", "3", "--progress-bar", "--output", str(target), url]
    if WINDOWS:
        # Its curl also asks another server whether a certificate was revoked, and gives up when that one does not answer.
        number = re.match(r"curl (\d+)\.(\d+)", version_of(["curl", "--version"]) or "")
        if number and tuple(map(int, number.groups())) >= (7, 70):
            command.insert(1, "--ssl-revoke-best-effort")
    result = subprocess.run(command)
    if result.returncode != 0:
        target.unlink(missing_ok=True)
        raise Problem(f"The download did not work: {url}\nCheck the internet connection and start the script again.")


def download(details, target):
    url, expected = details
    if target.is_file() and sha256(target) == expected:
        return
    fetch(url, target)
    if sha256(target) != expected:
        target.unlink()
        raise Problem(f"{target.name} did not arrive as expected (wrong checksum), so it was deleted. Start the script again.")


def kit_stamp():
    return ZIG[SYSTEM_NAME][1] + " " + CAPSTONE[SYSTEM_NAME][1]


def kit_ready():
    stamp = KIT / ".ready"
    return stamp.is_file() and stamp.read_text().strip() == kit_stamp() and exe(KIT / "zig" / "zig").is_file()


def build_tools_ready():
    return LINUX or ((BUILD_TOOLS / ".ready").is_file() and (BUILD_TOOLS / ".ready").read_text() == CMAKE[1] + NINJA[1])


def vulkan_ready():
    return (VULKAN_FOLDER / "include" / "vulkan" / "vulkan.h").is_file()


def install_downloads(options):
    wanted = ([] if build_tools_ready() else ["CMake 4.5.2 and Ninja 1.13.2, which run the build (%d MB)" % (44 if WINDOWS else 57)]) + \
             ([] if kit_ready() else ["Zig 0.15.2, which compiles the translated game (%d MB)" % (93 if WINDOWS else 56), "Capstone 5.0.9, which reads the game's code (1 MB)"]) + \
             ([] if vulkan_ready() else [f"Vulkan headers {VULKAN_VERSION} (3 MB)"])
    if not wanted:
        return False
    print(f"\nThese are downloaded into the project's own folder {TOOLS.name}:")
    for line in wanted:
        print("  " + line)
    if not agree_to_install("Download them now?", options):
        raise Problem("Nothing was downloaded. The build needs these tools.")
    downloads = TOOLS / "downloads"
    if not build_tools_ready():
        shutil.rmtree(BUILD_TOOLS, ignore_errors=True)
        for details, program in ((CMAKE, CMAKE_PROGRAM), (NINJA, NINJA_PROGRAM)):
            wheel = downloads / "tool.whl"
            download(details, wheel)
            with zipfile.ZipFile(wheel) as content:
                content.extractall(BUILD_TOOLS)
            exe(program).chmod(0o755)
            wheel.unlink()
        (BUILD_TOOLS / ".ready").write_text(CMAKE[1] + NINJA[1])
    if not kit_ready():
        zig, wheel = downloads / ("zig.zip" if WINDOWS else "zig.tar.xz"), downloads / "capstone.whl"
        download(ZIG[SYSTEM_NAME], zig)
        download(CAPSTONE[SYSTEM_NAME], wheel)
        print("Unpacking Zig...", flush=True)
        run([*PYTHON, RECOMPILER / "build_module.py", "--setup-kit", KIT, "--zig-archive", zig, "--wheel", wheel], "Unpacking the tools")
        if not WINDOWS and os.geteuid() == 0:  # root, as in the container: Python unpacked it with the owners in the archive
            owner = ROOT.stat()
            for folder, _, files in os.walk(KIT):
                for name in [".", *files]:
                    os.chown(os.path.join(folder, name), owner.st_uid, owner.st_gid, follow_symlinks=False)
        (KIT / ".ready").write_text(kit_stamp())
        zig.unlink()
        wheel.unlink()
    if not vulkan_ready():
        headers = downloads / "vulkan-headers.tar.gz"
        download(VULKAN, headers)
        shutil.rmtree(VULKAN_FOLDER, ignore_errors=True)
        unpack(headers, TOOLS)
        headers.unlink()
    return True


def install_missing(options):
    # (each one asked and done, even when the one before had something to do)
    if not any([install_system_programs(options), install_devkitpro_packages(options), install_downloads(options)]):
        print("Everything is installed already.")


# Step 2

def check_dependencies():
    """Prints every part with its state and returns the consoles that can be built for."""
    ready = {1, 2}
    missing = []

    def row(name, state, good, consoles=(1, 2)):
        print(f"  {'ok     ' if good else 'MISSING'}  {name}{': ' + state if state else ''}")
        if not good:
            missing.append(name)
            ready.difference_update(consoles)

    row("Python", platform.python_version(), sys.version_info >= (3, 9))
    for name, program in () if LINUX else (("CMake", CMAKE_PROGRAM), ("Ninja", NINJA_PROGRAM)):
        number = re.search(r"\d+(\.\d+)+", (version_of([exe(program), "--version"]) or "") if build_tools_ready() else "")
        row(name, number.group(0) if number else "", number is not None)
    for name, what, consoles, _ in SYSTEM if LINUX else ():
        good, state = have(what), ""
        if good and what in ("cmake", "ninja", "meson", "bison", "flex"):
            state = version_of([what, "--version"]) or "does not run"
            number = re.search(r"\d+(\.\d+)+", state)
            good, state = number is not None, number.group(0) if number else state
            if good and what == "cmake" and tuple(int(part) for part in state.split(".")[:2]) < OLDEST_CMAKE:
                good, state = False, f"{state}, but {'.'.join(map(str, OLDEST_CMAKE))} or newer is needed"
        row(name, state, good, consoles)
    zig = version_of([exe(KIT / "zig" / "zig"), "version"]) if kit_ready() else None
    row("Zig", zig or "", zig is not None)
    row("Capstone", "", kit_ready() and (KIT / "site" / "capstone").is_dir())
    row("Vulkan headers", VULKAN_VERSION if vulkan_ready() else "", vulkan_ready(), (1,))
    absent = missing_parts()
    for part in PARTS:
        good, state = part not in absent, ""
        if good and part is PARTS[0]:
            state = compiler_version()
            good, state = state is not None and int(state.split(".")[0]) >= OLDEST_COMPILER, state or "does not run"
        row(part[0], state, good, part[2])
    if not ready:
        raise Problem("The build cannot start without: " + ", ".join(missing) + ".\nStart the script again (without --check) to install them.")
    if len(ready) == 1:
        print(f"\nOnly the {CONSOLES[min(ready)]['console']} can be built for until the missing parts are installed.")
    else:
        print("\nEverything is there, for both consoles.")
    return ready


# Step 3

def ask_for_console(options, ready):
    if options.console:
        if options.console not in ready:
            raise Problem(f"The parts for the {CONSOLES[options.console]['console']} are not installed. Start the script again to install them.")
        return options.console
    if len(ready) == 1:
        only = min(ready)
        if not agree(f"Build for the {CONSOLES[only]['console']}?", options):
            raise Problem("Nothing was built.")
        return only
    while True:
        try:
            answer = ask("Which console do you want to build for? Type 1 for Switch 1 or 2 for Switch 2:")
        except Problem:
            raise Problem("\nSay which console to build for, with --console 1 or --console 2.")
        if answer in ("1", "2"):
            return int(answer)


def unpack_shaders():
    """The Switch 2: the renderer's shaders, which come with this project in compiled form. Before the long steps, as it can say no."""
    folder = WORK / "ready-shaders"
    if not ready_shaders.unpack(folder):
        raise Problem("The ready-made shaders do not belong to this version of the source. Get a complete, fresh copy of the project.")
    return folder


def look_at(game):
    """Returns (the release's program ID, None) for a game file that can be used, or (None, what is wrong with it)."""
    if os.path.isdir(game):
        return None, "That is a folder. The game is a single file."
    if not os.path.isfile(game):
        return None, f"There is no file at {game}" + ("\nIf it is there, copy it into your home folder. The container cannot see every place." if SHARED else "")
    with open(game, "rb") as file:
        header = file.read(0x200)
    if header[:4] == b"Z3DS":
        return None, "That file is compressed (.zcci or .zcxi). Decompress it first, for example with the 3DS emulator Azahar."
    if header[0x100:0x104] not in (b"NCSD", b"NCCH"):
        return None, "That is not a file the game can be made from. It has to be a .3ds, .cci or .cxi file; a .cia file does not work."
    try:
        with contextlib.redirect_stdout(io.StringIO()) as said:
            layout = build_module.check_dump(str(game))[2]
        note(said.getvalue())
    except build_module.BuildError as problem:
        if "encrypted" in str(problem):
            return None, "That file is encrypted. The game can only be made from a decrypted one."
        return None, str(problem)
    # The code was looked at just now, the pictures and courses after it were not: at least all of the file has to be there.
    start, blocks = struct.unpack_from("<II", header, 0x120) if header[0x100:0x104] == b"NCSD" else (0, struct.unpack_from("<I", header, 0x104)[0])
    whole, there = (start + blocks) * 0x200, os.path.getsize(game)
    if there < whole:
        return None, f"The file is not complete: it has {there >> 20} MB, and the game alone is {whole >> 20} MB. Copy or dump it again."
    return layout["program_id"], None


def ask_for_game(options):
    """Returns the game file and its release's program ID."""
    if options.game:
        game = typed_game(options.game)
        print("Checking the game file...", flush=True)
        program_id, problem = look_at(game)
        if problem:
            raise Problem(problem)
        return game.resolve(), program_id
    if LAST_GAME.is_file():
        game = Path(LAST_GAME.read_text(encoding="utf-8").strip())
        if game.is_file():
            print(f"The game file of the last build: {game}")
            if agree("Use it?", options):
                program_id, problem = look_at(game)
                if not problem:
                    return game, program_id
                print(problem + "\n")
    if options.yes:
        raise Problem("Say where your game file is, with --game FILE.")
    print("The game is made from your own copy of Super Mario 3D Land: a decrypted .3ds, .cci or .cxi file.\n"
          "The American, European, Japanese, Korean and Taiwanese versions can be used.")
    while True:
        answer = ask("Type its path or drop the file into this window, then press Enter:\n>")
        if not answer:
            continue
        game = typed_game(answer)
        print("Checking the game file...", flush=True)
        program_id, problem = look_at(game)
        if not problem:
            return game.resolve(), program_id
        print(problem + "\n")


def find_game(options):
    game, program_id = ask_for_game(options)
    LAST_GAME.parent.mkdir(parents=True, exist_ok=True)
    LAST_GAME.write_text(str(game) + "\n", encoding="utf-8")
    print(f"Found: Super Mario 3D Land, {build_module.RELEASES[program_id][0]} version.")
    return game, program_id


# Step 4

def port_version():
    return re.search(r'set\(NL_NATIVE_VERSION "([^"]+)"\)', (SOURCE / "native" / "CMakeLists.txt").read_text(encoding="utf-8")).group(1)


def translate(options, game, program_id):
    """Translates the game's ARM code for the Switch's processor. Returns the folder with the library."""
    user = WORK / "game" / build_module.RELEASES[program_id][0].lower()
    made = user / "nl" / "recomp-android"  # (the Switch runs the same library as 3DNewLand's Android app)
    library, details = made / "libnl_aot.so", made / "module.json"
    if library.is_file() and details.is_file():
        try:
            known = json.loads(details.read_text())
        except ValueError:
            known = {}
        if (known.get("code_sha256") == build_module.RELEASES[program_id][1] and known.get("library_bytes") == library.stat().st_size
                and known.get("runtime_sha256") == build_module.runtime_sha256(build_module.ANDROID)
                and known.get("recipe_sha256") == build_module.recipe_sha256(build_module.ANDROID)):
            print("The game's code is translated already.")
            return made
    check_space(WORK, 1.5)
    print("Translating the game's code and compiling it for the Switch. This takes some minutes.", flush=True)
    progress = Progress("Compiling the game")

    def seen(line):
        match = re.match(r"@progress (\d+) (\d+)", line)
        if match:
            progress.at(int(match.group(1)), int(match.group(2)))

    try:
        run([*PYTHON, RECOMPILER / "build_module.py", "--dump", game, "--user", user, "--kit", KIT, "--target", build_module.ANDROID,
             "--port-version", port_version(), "--jobs", jobs(options)], "Translating the game", seen)
    except Problem as problem:
        raise Problem(f"{problem}\n\nIf it says \"Killed\" or \"out of memory\", start the script again with --jobs 1.")
    finally:
        progress.end()
    return made


# Step 5

def unpack_driver():
    """Windows and macOS: the driver comes with the project. Mesa's own build needs tools these systems do not have."""
    stamp, known = TOOLS / "driver" / ".ready", sha256(READY_DRIVER)
    if stamp.is_file() and stamp.read_text() == known:
        print("The graphics driver is unpacked already.")
    else:
        shutil.rmtree(TOOLS / "driver", ignore_errors=True)
        unpack(READY_DRIVER, TOOLS)
        stamp.write_text(known)
        print("The graphics driver comes with this project. It is unpacked now.")
    return TOOLS / "driver"


def build_driver():
    """The Switch 1: the OpenGL driver with the shader cache on the SD card (tools/mesa.sh). Nothing to do when it is there already."""
    if not LINUX:
        return unpack_driver()
    check_space(TOOLS, 1)
    stamp, compiler = DRIVER / "compiler.txt", compiler_version()
    if stamp.is_file() and stamp.read_text().strip() != compiler:
        (DRIVER / "source.stamp").unlink(missing_ok=True)  # made with another compiler: from the start
    print("Building the graphics driver. This takes a few minutes the first time.", flush=True)
    DRIVER.mkdir(parents=True, exist_ok=True)
    run(["bash", ROOT / "tools" / "mesa.sh"], "Building the graphics driver")
    stamp.write_text(compiler + "\n")
    print("The graphics driver is ready.")
    return DRIVER / "prefix"


# Step 6

def build_program(options, console, graphics):
    """graphics: the folder with the driver for the Switch 1, with the compiled shaders for the Switch 2."""
    check_space(WORK, 1)
    details = CONSOLES[console]
    folder = details["folder"]
    cache = folder / "CMakeCache.txt"
    if cache.is_file():
        made_for = re.search(r"^CMAKE_HOME_DIRECTORY:INTERNAL=(.*)$", cache.read_text(encoding="utf-8", errors="replace"), re.MULTILINE)
        made_with = {found.group(1) for file in folder.glob("CMakeFiles/*/CMakeCXXCompiler.cmake")
                     for found in [re.search(r'^set\(CMAKE_CXX_COMPILER_VERSION "(.*)"\)$', file.read_text(encoding="utf-8", errors="replace"), re.MULTILINE)] if found}
        if not made_for or Path(made_for.group(1)) != SOURCE / "native" or made_with != {compiler_version()}:
            shutil.rmtree(folder)
    program = folder / "3dnewland.nro"
    print("Preparing the program...", flush=True)
    cmake = "cmake" if LINUX else exe(CMAKE_PROGRAM)
    toolchain = ROOT / "tools" / details["on Windows"] if WINDOWS else DEVKITPRO / details["toolchain"]
    settings = [f"-DNL_READY_SHADERS={graphics.as_posix()}"] if console == 2 else \
               [f"-DNL_VULKAN_HEADERS={(VULKAN_FOLDER / 'include').as_posix()}", f"-DNL_SWITCH_MESA={graphics.as_posix()}"]
    run([cmake, "-S", SOURCE / "native", "-B", folder, "-G", "Ninja", f"-DCMAKE_TOOLCHAIN_FILE={toolchain.as_posix()}", "-DCMAKE_BUILD_TYPE=Release"]
        + settings + ([] if LINUX else [f"-DCMAKE_MAKE_PROGRAM={exe(NINJA_PROGRAM).as_posix()}"]), "Preparing the program")
    progress = Progress("Building")

    def seen(line):
        match = re.match(r"\[(\d+)/(\d+)\]", line)
        if match:
            progress.at(int(match.group(1)), int(match.group(2)))

    try:
        run([cmake, "--build", folder, "--parallel", jobs(options)], "Building the program", seen)
    except Problem as problem:
        raise Problem(f"{problem}\n\nIf it says \"Killed\" or \"out of memory\", start the script again with --jobs 1. What is built already is kept.")
    finally:
        progress.end()
    if not program.is_file():
        raise Problem(f"The finished program is not where it should be: {program}")
    return program


def ask_for_output(options, console):
    standard = CONSOLES[console]["finished"]
    while True:
        answer = options.output or ("" if options.yes else ask(f"Folder for the finished files (it can be the SD card itself) [{standard}]:"))
        folder = Path(os.path.normpath(typed_path(answer))) if answer else standard
        problem = None
        if lost_in_container(folder):
            problem = "The container only writes in your home folder. Choose a folder there; the files can be copied anywhere afterwards."
        else:
            try:
                folder.mkdir(parents=True, exist_ok=True)
                probe = folder / ".3dswitchland-test"
                probe.write_text("")
                probe.unlink()
                return folder
            except OSError as error:
                problem = f"The folder cannot be used: {error}"
        if options.output or not answer:
            raise Problem(problem)
        print(problem)


def put_together(options, console, folder, program, library, game):
    """The SD card's folder. Saves and settings that are there stay as they are."""
    target = folder / CARD
    files = [(program, target / "3dnewland.nro"),
             (library / "libnl_aot.so", target / "user" / "nl" / "recomp-android" / "libnl_aot.so"),
             (library / "module.json", target / "user" / "nl" / "recomp-android" / "module.json"),
             (game, target / "user" / "game.3ds")]
    if console == 1 and SHADER_LIST.is_file():
        files.append((SHADER_LIST, target / "pwr_gl_programs.start.bin"))
    if console == 2 and all(file.is_file() for file in SHADER_LISTS_2):
        files += [(file, target / file.name) for file in SHADER_LISTS_2]

    def same(one, other):
        return other.is_file() and one.stat().st_size == other.stat().st_size and sha256(one) == sha256(other)

    changed = [(source, place) for source, place in files if not same(source, place)]
    if any(place.exists() for _, place in changed):
        if not agree(f"{target} has an earlier build. Replace it? Saves and settings stay.", options):
            raise Problem(f"Nothing was copied. The finished program is {program}\nStart the script again and choose another folder.")
    check_space(folder, round(sum(source.stat().st_size for source, _ in changed) / (1 << 30) + 0.05, 2))
    for source, place in changed:
        place.parent.mkdir(parents=True, exist_ok=True)
        part = place.with_name(place.name + ".part")
        try:
            shutil.copyfile(source, part)
            os.replace(part, place)
        except OSError as error:
            part.unlink(missing_ok=True)
            raise Problem(f"Copying to {place} did not work: {error}")
    return target


def explain(console, target):
    details = CONSOLES[console]
    folder = target.parent.parent
    size = sum(file.stat().st_size for file in target.rglob("*") if file.is_file()) / (1 << 20)
    print(f"""
== Super Mario 3D Land for the {details['console']} is ready ==

It is in:  {target}  ({size:.0f} MB)

What to do now:

1. Copy the folder "switch" from
     {folder}
   to the top of your {details['console']}'s SD card. If the card has a "switch" folder already, let them be merged.
   The card should then look like this:

     switch/3dnewland/3dnewland.nro
     switch/3dnewland/user/game.3ds
     switch/3dnewland/user/nl/recomp-android/libnl_aot.so
     switch/3dnewland/user/nl/recomp-android/module.json

2. On the {details['console']}, hold R while you start any game, until the Homebrew Menu opens. Choose {details['menu']} there.
   (From the album the Homebrew Menu has too little memory for it.)

3. While you play for the first time the console prepares the graphics, so new places can stutter for a moment. It keeps
   what it made on the SD card, and the next time is smoother.

For a newer build, copy the folder again. Your saves and settings stay. If you played on the other console before, copy
switch/3dnewland/user/native-save from its card, too: these are your saves.

These files contain your copy of the game. They are for you only; please do not share them.""")


def main():
    parser = argparse.ArgumentParser(prog=SCRIPT, description="Builds Super Mario 3D Land for the Switch 1 or the Switch 2 from your own copy of the game. "
                                     "Without options it asks.")
    parser.add_argument("--game", metavar="FILE", help="your game file: a decrypted .3ds, .cci or .cxi")
    parser.add_argument("--console", type=int, choices=(1, 2), help="1 for Switch 1, 2 for Switch 2")
    parser.add_argument("--output", metavar="FOLDER", help="folder for the finished files; it can be the SD card itself")
    parser.add_argument("--jobs", type=int, metavar="NUMBER", help="how many files to compile at once; fewer need less memory")
    parser.add_argument("--yes", action="store_true", help="install without asking, and use the standard answers")
    parser.add_argument("--check", action="store_true", help="only check what is installed")
    options = parser.parse_args()
    if options.jobs is not None and options.jobs < 1:
        parser.error("--jobs needs a number of 1 or more")
    if SYSTEM_NAME not in ZIG:
        raise Problem("This needs a 64-bit Intel, AMD or Arm processor.")
    check_folder()
    note(f"\n===== {platform.platform()}, Python {platform.python_version()}, {shlex.join(sys.argv[1:])}")
    if options.check:
        check_dependencies()
        return
    title(1, "installing what is missing")
    install_missing(options)
    title(2, "checking what the build needs")
    ready = check_dependencies()
    title(3, "what to build")
    console = ask_for_console(options, ready)
    graphics = unpack_shaders() if console == 2 else None
    print()
    game, program_id = find_game(options)
    folder = ask_for_output(options, console)
    title(4, "translating the game")
    library = translate(options, game, program_id)
    title(5, "the graphics driver")
    if console == 2:
        print("The Switch 2's graphics driver is OunceVK, which is installed already. Nothing has to be built for it.")
    else:
        graphics = build_driver()
    title(6, f"building the program for the {CONSOLES[console]['console']}")
    program = build_program(options, console, graphics)
    explain(console, put_together(options, console, folder, program, library, game))


if __name__ == "__main__":
    try:
        main()
    except Problem as problem:
        print(f"\n{problem}")
        sys.exit(1)
    except KeyboardInterrupt:
        print("\nStopped. Start the script again to go on; what is finished is kept.")
        sys.exit(130)
