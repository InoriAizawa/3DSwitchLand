"""The Vulkan shaders in compiled form, so that a Switch 2 build does not need a shader compiler.

After a change to the shaders, build once with glslc (README-SWITCH.md, "Building by hand") and pack the result again:
    python3 tools/ready_shaders.py <build folder>/shaders
switch_build.py refuses an archive that was made from other shaders than the ones in the source.
"""
import hashlib
import io
import re
import sys
import tarfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SOURCES = ROOT / "repo" / "native" / "runtime" / "shaders"
LIST = ROOT / "repo" / "native" / "CMakeLists.txt"
ARCHIVE = ROOT / "tools" / "ready-shaders.tar.xz"
STAMP = "made-from.sha256"


def made_from():
    """Stands for the shader sources and the way they are compiled; the same with Windows line endings."""
    value = hashlib.sha256()
    files = {file.relative_to(SOURCES).as_posix(): file for file in SOURCES.rglob("*") if file.is_file()}
    for name in sorted(files):  # (by the text: Windows sorts its own paths without regard to capital letters)
        value.update(name.encode() + b"\0" + hashlib.sha256(files[name].read_bytes().replace(b"\r\n", b"\n")).digest())
    for line in LIST.read_text(encoding="utf-8").splitlines():  # which shaders, and the compiler's options
        if re.search(r"\bnl_shader\(|COMMAND \$\{GLSLC\}|NL_FRAG_DEFS", line):
            value.update(line.split("#")[0].strip().encode() + b"\n")
    return value.hexdigest()


def pack(folder):
    files = {file.name: file.read_bytes() for file in sorted(Path(folder).glob("*.inc"))}
    if not files:
        sys.exit(f"No compiled shaders in {folder}")
    files[STAMP] = made_from().encode()
    with tarfile.open(ARCHIVE, "w:xz", preset=9) as archive:
        for name, content in files.items():
            entry = tarfile.TarInfo(name)
            entry.size = len(content)
            archive.addfile(entry, io.BytesIO(content))
    print(f"{len(files) - 1} shaders, {ARCHIVE.stat().st_size / 1e3:.0f} KB: {ARCHIVE}")


def unpack(folder):
    """Puts the shaders into the folder. False when they do not belong to the shaders in the source."""
    folder = Path(folder)
    state = made_from()
    stamp = folder / STAMP
    if stamp.is_file() and stamp.read_text() == state:
        return True
    if not ARCHIVE.is_file():
        return False
    with tarfile.open(ARCHIVE, "r:xz") as archive:
        content = {entry.name: archive.extractfile(entry).read() for entry in archive if entry.isfile()}
    if content.pop(STAMP, b"").decode() != state:
        return False
    folder.mkdir(parents=True, exist_ok=True)
    for name, data in content.items():
        (folder / Path(name).name).write_bytes(data)
    stamp.write_text(state)
    return True


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    pack(sys.argv[1])
