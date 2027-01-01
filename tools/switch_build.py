"""Builds 3DSwitchLand, Super Mario 3D Land for the Nintendo Switch, from your own copy of the game.

Started by build-linux.sh (and in a container by build-immutable.sh), which install Python and devkitPro's package manager.
Everything after that is here: install what is missing, check it, look at the game, translate its code, build the graphics
driver and the program, and put together the folder for the SD card.
"""
import argparse
import contextlib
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
from pathlib import Path

sys.dont_write_bytecode = True
ROOT = Path(__file__).resolve().parent.parent
SOURCE = ROOT / "repo"
RECOMPILER = SOURCE / "tools" / "nl" / "recomp"
sys.path.insert(0, str(RECOMPILER))
import build_module  # noqa: E402  (knows the releases of the game and translates its code)

DEVKITPRO = Path("/opt/devkitpro")
TOOLS = ROOT / ".deps"  # everything downloaded for this project alone
KIT = TOOLS / "kit"
DRIVER = TOOLS / "mesa"  # tools/mesa.sh works there
WORK = ROOT / "build"
PROGRAM_FOLDER = WORK / "switch1"
LOG = ROOT / "logs" / "switch-build.log"
LAST_GAME = WORK / "game" / "last-game.txt"
# Which shaders the game uses, if this computer has such a list (tools/programs.py makes it from a console's own). It comes
# from the game, so the repository has none; without it the console makes each shader when it is first wanted, and keeps it.
SHADER_LIST = TOOLS / "seen-programs.bin"
CARD = Path("switch") / "3dnewland"  # the program's folder on the SD card
STEPS = 6
OLDEST_CMAKE = (3, 20)
OLDEST_COMPILER = 16  # the builds that ran on a console were made with devkitA64 16.1.0
# Set by build-immutable.sh, which runs all of this in a container: the folders the container shares with the real system.
SHARED = [Path(folder) for folder in os.environ.get("NL_CONTAINER_FOLDERS", "").split(":") if folder]
STARTED_IN = Path(os.environ.get("NL_STARTED_IN") or os.getcwd())  # (the starting scripts go to the project's folder)
REAL_SYSTEM = Path("/run/host")  # the rest of the real system as the container sees it, only for reading
# File systems that cannot hold a build folder, or only a very slow one: Windows' drives in WSL, shared folders, memory cards.
UNFIT_FOR_BUILDING = {"vboxsf", "9p", "drvfs", "cifs", "smb3", "nfs", "nfs4", "vfat", "exfat"}

# Programs of the system itself: name, what to look for (a program, or a module of Python), and its package for apt, dnf and pacman.
SYSTEM = [
    ("CMake", "cmake", ("cmake", "cmake", "cmake")),
    ("Ninja", "ninja", ("ninja-build", "ninja-build", "ninja")),
    ("Meson", "meson", ("meson", "meson", "meson")),
    ("Mako for Python", "python:mako", ("python3-mako", "python3-mako", "python-mako")),
    ("Bison", "bison", ("bison", "bison", "bison")),
    ("Flex", "flex", ("flex", "flex", "flex")),
    ("Patch", "patch", ("patch", "patch", "patch")),
    ("XZ", "xz", ("xz-utils", "xz", "xz")),
    ("pkg-config", "pkg-config", ("pkg-config", "pkgconf-pkg-config", "pkgconf")),
    ("Binutils (nm)", "nm", ("binutils", "binutils", "binutils")),
    ("Which", "which", ("debianutils", "which", "which")),  # devkitPro's Meson files use it; a small Fedora has none
    ("Shader compiler (glslang)", "glslangValidator", ("glslang-tools", "glslang", "glslang")),
]
INSTALLERS = [("apt-get", "apt", 0), ("dnf", "dnf", 1), ("pacman", "pacman", 2)]  # (Fedora can have a pacman too, for devkitPro)

# What comes from devkitPro: name, file, package.
PARTS = [
    ("Compiler (devkitA64)", "devkitA64/bin/aarch64-none-elf-g++", "devkitA64"),
    ("Switch library (libnx)", "libnx/lib/libnx.a", "libnx"),
    ("CMake files for the Switch", "cmake/Switch.cmake", "switch-cmake"),
    ("NRO tool", "tools/bin/elf2nro", "switch-tools"),
    ("Title and version tool", "tools/bin/nacptool", "switch-tools"),
    ("SDL 2", "portlibs/switch/lib/libSDL2.a", "switch-sdl2"),
    ("Graphics library (libdrm_nouveau)", "portlibs/switch/lib/libdrm_nouveau.a", "switch-libdrm_nouveau"),
    ("libpng", "portlibs/switch/lib/libpng.a", "switch-libpng"),
    ("zlib", "portlibs/switch/lib/libz.a", "switch-zlib"),
    ("Zstandard", "portlibs/switch/lib/libzstd.a", "switch-libzstd"),
    ("Meson files for the Switch", "meson-cross.sh", "dkp-meson-scripts"),
    ("Compiler settings for the Switch", "switchvars.sh", "dkp-toolchain-vars"),
    ("pkg-config for the Switch", "portlibs/switch/bin/aarch64-none-elf-pkg-config", "switch-pkg-config"),
]

# Downloads for this project alone, each from its own project and checked. Zig and Capstone are the ones 3DNewLand's start
# screen uses (repo/native/runtime/nl/launcher.cpp).
MACHINE = platform.machine()
ZIG = {
    "x86_64": ("https://ziglang.org/download/0.15.2/zig-x86_64-linux-0.15.2.tar.xz",
               "02aa270f183da276e5b5920b1dac44a63f1a49e55050ebde3aecc9eb82f93239"),
    "aarch64": ("https://ziglang.org/download/0.15.2/zig-aarch64-linux-0.15.2.tar.xz",
                "958ed7d1e00d0ea76590d27666efbf7a932281b3d7ba0c6b01b0ff26498f667f"),
}
CAPSTONE = {
    "x86_64": ("https://files.pythonhosted.org/packages/d1/39/17747862222bb062e86b501f1f148d5ff589b77908b080d30f7f085cbfb7/"
               "capstone-5.0.9-py3-none-manylinux_2_17_x86_64.manylinux2014_x86_64.whl",
               "273fd8d747d2e35c88f91450be51a603ecfaafb00d96d9f315dcb8689c86193e"),
    "aarch64": ("https://files.pythonhosted.org/packages/45/d9/dbeadb9fcd461e608ce79b1cb647fed6baa812fa6e1c68b0ba5ef81291af/"
                "capstone-5.0.9-py3-none-manylinux_2_17_aarch64.manylinux2014_aarch64.whl",
                "41772ad0c71aa5d3e97d541e802593c2e71fb94ac7e20d4202f97ce2a3eb8ed5"),
}
VULKAN_VERSION = "1.4.341"
VULKAN = (f"https://github.com/KhronosGroup/Vulkan-Headers/archive/refs/tags/v{VULKAN_VERSION}.tar.gz",
          "8876aad926b2e72bdefddc34885472d5332e2d20aa3ed57313466f0bc982cf3f")
VULKAN_FOLDER = TOOLS / f"Vulkan-Headers-{VULKAN_VERSION}"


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


def environment():
    values = dict(os.environ)
    values.update(DEVKITPRO=str(DEVKITPRO), DEVKITA64=str(DEVKITPRO / "devkitA64"), PYTHONUTF8="1", PYTHONDONTWRITEBYTECODE="1",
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
    wrong = sorted(set(re.findall(r"""['"`*?\[\]$;&|<>\s]""", str(ROOT))))
    if wrong:
        shown = " ".join("a space" if sign.isspace() else sign for sign in wrong)
        raise Problem(f"The build tools cannot work in a folder with {shown} in its name:\n  {ROOT}\nMove the project to another folder, for example "
                      "~/3DSwitchLand.")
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
        megabytes = int(re.search(r"MemTotal:\s+(\d+)", Path("/proc/meminfo").read_text()).group(1)) >> 10
    except (OSError, AttributeError):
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
    return version_of([DEVKITPRO / PARTS[0][1], "-dumpfullversion"])


def missing_parts():
    return [part for part in PARTS if not (DEVKITPRO / part[1]).is_file()]


def as_root(command, what):
    if os.geteuid() != 0:
        if not shutil.which("sudo"):
            raise Problem(f"{what} needs the administrator, but there is no \"sudo\" here. Install sudo, or start the script as root.")
        command = ["sudo"] + command
    note("\n> " + shlex.join(command))
    if subprocess.run(command).returncode != 0:
        raise Problem(f"{what} did not work. The lines above say why.")


def install_system_programs(options):
    missing = [part for part in SYSTEM if not have(part[1])]
    if not missing:
        return False
    found = next(((program, name, column) for program, name, column in INSTALLERS if shutil.which(program)), None)
    if not found:
        raise Problem("These are missing. Install them with your system's package manager, then start the script again:\n  "
                      + ", ".join(part[0] for part in missing))
    program, name, column = found
    packages = sorted({part[2][column] for part in missing})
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
    packages = {part[2] for part in missing_parts()}
    version = compiler_version()
    if version and int(version.split(".")[0]) < OLDEST_COMPILER:
        print(f"\nYour devkitPro has the compiler {version}. This project needs {OLDEST_COMPILER} or newer. An update changes devkitPro for everything\n"
              "else you build with it, too.")
        if not agree_to_install("Update devkitPro's compiler and Switch libraries?", options):
            raise Problem("Nothing was updated. The build needs a newer compiler.")
        packages = {part[2] for part in PARTS}
    if not packages:
        return False
    manager = shutil.which("dkp-pacman") or shutil.which("pacman")
    if not manager:
        raise Problem("devkitPro's package manager is missing. See https://devkitpro.org/wiki/devkitPro_pacman")
    print(f"\nThese come from devkitPro and are installed in {DEVKITPRO}:\n  " + ", ".join(sorted(packages)))
    if not agree_to_install("Install them now?", options):
        raise Problem("Nothing was installed. The build needs these packages.")
    as_root([manager, "-Sy", "--needed", "--noconfirm"] + sorted(packages), "Installing the packages")
    return True


def download(details, target):
    url, expected = details
    if target.is_file() and sha256(target) == expected:
        return
    target.parent.mkdir(parents=True, exist_ok=True)
    result = subprocess.run(["curl", "--fail", "--location", "--retry", "3", "--progress-bar", "--output", str(target), url])
    if result.returncode != 0:
        target.unlink(missing_ok=True)
        raise Problem(f"The download did not work: {url}\nCheck the internet connection and start the script again.")
    if sha256(target) != expected:
        target.unlink()
        raise Problem(f"{target.name} did not arrive as expected (wrong checksum), so it was deleted. Start the script again.")


def kit_stamp():
    return ZIG[MACHINE][1] + " " + CAPSTONE[MACHINE][1]


def kit_ready():
    stamp = KIT / ".ready"
    return stamp.is_file() and stamp.read_text().strip() == kit_stamp() and (KIT / "zig" / "zig").is_file()


def vulkan_ready():
    return (VULKAN_FOLDER / "include" / "vulkan" / "vulkan.h").is_file()


def install_downloads(options):
    wanted = ([] if kit_ready() else ["Zig 0.15.2, which compiles the translated game (51 MB)", "Capstone 5.0.9, which reads the game's code (1 MB)"]) + \
             ([] if vulkan_ready() else [f"Vulkan headers {VULKAN_VERSION} (3 MB)"])
    if not wanted:
        return False
    print(f"\nThese are downloaded into the project's own folder {TOOLS.name}:")
    for line in wanted:
        print("  " + line)
    if not agree_to_install("Download them now?", options):
        raise Problem("Nothing was downloaded. The build needs these tools.")
    downloads = TOOLS / "downloads"
    if not kit_ready():
        zig, wheel = downloads / "zig.tar.xz", downloads / "capstone.whl"
        download(ZIG[MACHINE], zig)
        download(CAPSTONE[MACHINE], wheel)
        print("Unpacking Zig...", flush=True)
        run([sys.executable, RECOMPILER / "build_module.py", "--setup-kit", KIT, "--zig-archive", zig, "--wheel", wheel], "Unpacking the tools")
        if os.geteuid() == 0:  # root, as in the container: Python unpacked it with the owners in the archive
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
        with tarfile.open(headers) as archive:
            archive.extractall(TOOLS, **({"filter": "data"} if hasattr(tarfile, "data_filter") else {}))
        headers.unlink()
    return True


def install_missing(options):
    # (each one asked and done, even when the one before had something to do)
    if not any([install_system_programs(options), install_devkitpro_packages(options), install_downloads(options)]):
        print("Everything is installed already.")


# Step 2

def check_dependencies():
    missing = []

    def row(name, state, good):
        print(f"  {'ok     ' if good else 'MISSING'}  {name}{': ' + state if state else ''}")
        if not good:
            missing.append(name)

    row("Python", platform.python_version(), sys.version_info >= (3, 9))
    for name, what, _ in SYSTEM:
        good, state = have(what), ""
        if good and what in ("cmake", "ninja", "meson", "bison", "flex"):
            state = version_of([what, "--version"]) or "does not run"
            number = re.search(r"\d+(\.\d+)+", state)
            good, state = number is not None, number.group(0) if number else state
            if good and what == "cmake" and tuple(int(part) for part in state.split(".")[:2]) < OLDEST_CMAKE:
                good, state = False, f"{state}, but {'.'.join(map(str, OLDEST_CMAKE))} or newer is needed"
        row(name, state, good)
    absent = missing_parts()
    for part in PARTS:
        good, state = part not in absent, ""
        if good and part is PARTS[0]:
            state = compiler_version()
            good, state = state is not None and int(state.split(".")[0]) >= OLDEST_COMPILER, state or "does not run"
        row(part[0], state, good)
    zig = version_of([KIT / "zig" / "zig", "version"]) if kit_ready() else None
    row("Zig", zig or "", zig is not None)
    row("Capstone", "", kit_ready() and (KIT / "site" / "capstone").is_dir())
    row("Vulkan headers", VULKAN_VERSION if vulkan_ready() else "", vulkan_ready())
    if missing:
        raise Problem("The build cannot start without: " + ", ".join(missing) + ".\nStart the script again (without --check) to install them.")
    print("\nEverything is there.")


# Step 3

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
    print("The game is made from your own copy of Super Mario 3D Land: a decrypted .3ds, .cci or .cxi file. The American, European, Japanese,\n"
          "Korean and Taiwanese versions can be used.")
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
        run([sys.executable, RECOMPILER / "build_module.py", "--dump", game, "--user", user, "--kit", KIT, "--target", build_module.ANDROID,
             "--port-version", port_version(), "--jobs", jobs(options)], "Translating the game", seen)
    except Problem as problem:
        raise Problem(f"{problem}\n\nIf it says \"Killed\" or \"out of memory\", start the script again with --jobs 1.")
    finally:
        progress.end()
    return made


# Step 5

def build_driver():
    """The OpenGL driver with the shader cache on the SD card (tools/mesa.sh). Nothing to do when it is there already."""
    check_space(TOOLS, 1)
    stamp, compiler = DRIVER / "compiler.txt", compiler_version()
    if stamp.is_file() and stamp.read_text().strip() != compiler:
        (DRIVER / "source.stamp").unlink(missing_ok=True)  # made with another compiler: from the start
    print("Building the graphics driver. This takes a few minutes the first time.", flush=True)
    DRIVER.mkdir(parents=True, exist_ok=True)
    run(["bash", ROOT / "tools" / "mesa.sh"], "Building the graphics driver")
    stamp.write_text(compiler + "\n")
    print("The graphics driver is ready.")


# Step 6

def build_program(options):
    check_space(WORK, 1)
    cache = PROGRAM_FOLDER / "CMakeCache.txt"
    if cache.is_file():
        made_for = re.search(r"^CMAKE_HOME_DIRECTORY:INTERNAL=(.*)$", cache.read_text(encoding="utf-8", errors="replace"), re.MULTILINE)
        made_with = {found.group(1) for file in PROGRAM_FOLDER.glob("CMakeFiles/*/CMakeCXXCompiler.cmake")
                     for found in [re.search(r'^set\(CMAKE_CXX_COMPILER_VERSION "(.*)"\)$', file.read_text(encoding="utf-8", errors="replace"), re.MULTILINE)] if found}
        if not made_for or Path(made_for.group(1)) != SOURCE / "native" or made_with != {compiler_version()}:
            shutil.rmtree(PROGRAM_FOLDER)
    program = PROGRAM_FOLDER / "3dnewland.nro"
    print("Preparing the program...", flush=True)
    run(["cmake", "-S", SOURCE / "native", "-B", PROGRAM_FOLDER, "-G", "Ninja", f"-DCMAKE_TOOLCHAIN_FILE={DEVKITPRO / 'cmake' / 'Switch.cmake'}",
         "-DCMAKE_BUILD_TYPE=Release", f"-DNL_VULKAN_HEADERS={VULKAN_FOLDER / 'include'}", f"-DNL_SWITCH_MESA={DRIVER / 'prefix'}"], "Preparing the program")
    progress = Progress("Building")

    def seen(line):
        match = re.match(r"\[(\d+)/(\d+)\]", line)
        if match:
            progress.at(int(match.group(1)), int(match.group(2)))

    try:
        run(["cmake", "--build", PROGRAM_FOLDER, "--parallel", jobs(options)], "Building the program", seen)
    except Problem as problem:
        raise Problem(f"{problem}\n\nIf it says \"Killed\" or \"out of memory\", start the script again with --jobs 1. What is built already is kept.")
    finally:
        progress.end()
    if not program.is_file():
        raise Problem(f"The finished program is not where it should be: {program}")
    return program


def ask_for_output(options):
    standard = WORK / "finished"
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


def put_together(options, folder, program, library, game):
    """The SD card's folder. Saves and settings that are there stay as they are."""
    target = folder / CARD
    files = [(program, target / "3dnewland.nro"),
             (library / "libnl_aot.so", target / "user" / "nl" / "recomp-android" / "libnl_aot.so"),
             (library / "module.json", target / "user" / "nl" / "recomp-android" / "module.json"),
             (game, target / "user" / "game.3ds")]
    if SHADER_LIST.is_file():
        files.append((SHADER_LIST, target / "pwr_gl_programs.start.bin"))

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


def explain(target):
    folder = target.parent.parent
    size = sum(file.stat().st_size for file in target.rglob("*") if file.is_file()) / (1 << 20)
    print(f"""
== Super Mario 3D Land for the Switch is ready ==

It is in:  {target}  ({size:.0f} MB)

What to do now:

1. Copy the folder "switch" from
     {folder}
   to the top of your Switch's SD card. If the card has a "switch" folder already, let them be merged.
   The card should then look like this:

     switch/3dnewland/3dnewland.nro
     switch/3dnewland/user/game.3ds
     switch/3dnewland/user/nl/recomp-android/libnl_aot.so
     switch/3dnewland/user/nl/recomp-android/module.json

2. On the Switch, hold R while you start any game, until the Homebrew Menu opens. Choose 3DNewLand there.
   (From the album the Homebrew Menu has too little memory for it.)

3. While you play for the first time the Switch prepares the graphics, so new places can stutter for a moment. It keeps
   what it made on the SD card, and the next time is smoother.

For a newer build, copy the folder again. Your saves and settings stay.

These files contain your copy of the game. They are for you only; please do not share them.""")


def main():
    parser = argparse.ArgumentParser(prog="build-linux.sh", description="Builds Super Mario 3D Land for the Nintendo Switch from your own copy of the game. "
                                     "Without options it asks.")
    parser.add_argument("--game", metavar="FILE", help="your game file: a decrypted .3ds, .cci or .cxi")
    parser.add_argument("--output", metavar="FOLDER", help="folder for the finished files; it can be the SD card itself")
    parser.add_argument("--jobs", type=int, metavar="NUMBER", help="how many files to compile at once; fewer need less memory")
    parser.add_argument("--yes", action="store_true", help="install without asking, and use the standard answers")
    parser.add_argument("--check", action="store_true", help="only check what is installed")
    options = parser.parse_args()
    if options.jobs is not None and options.jobs < 1:
        parser.error("--jobs needs a number of 1 or more")
    if MACHINE not in ZIG:
        raise Problem("This needs a 64-bit Intel, AMD or Arm processor.")
    check_folder()
    note(f"\n===== {platform.platform()}, Python {platform.python_version()}, {shlex.join(sys.argv[1:])}")
    if options.check:
        check_dependencies()
        return
    title(1, "installing what is missing")
    install_missing(options)
    title(2, "checking what the build needs")
    check_dependencies()
    title(3, "your game")
    game, program_id = find_game(options)
    folder = ask_for_output(options)
    title(4, "translating the game")
    library = translate(options, game, program_id)
    title(5, "the graphics driver")
    build_driver()
    title(6, "building the program")
    program = build_program(options)
    explain(put_together(options, folder, program, library, game))


if __name__ == "__main__":
    try:
        main()
    except Problem as problem:
        print(f"\n{problem}")
        sys.exit(1)
    except KeyboardInterrupt:
        print("\nStopped. Start the script again to go on; what is finished is kept.")
        sys.exit(130)
