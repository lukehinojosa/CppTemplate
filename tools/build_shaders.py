#!/usr/bin/env python3
"""Turns the HLSL shaders into the GLSL that OpenGL and browsers use. Building the project runs this by itself.

    python tools/build_shaders.py [--all | --check | --get-tools]

Every shaders/<name>.vert.hlsl and .frag.hlsl becomes shaders/generated/<name>.vert or .frag beside it. Those are
committed, so only someone who edits a shader needs the tools. Run by hand, it converts whatever was edited and offers
to download the tools if they're missing. --all converts every shader again, for after changing this script. --check
only reports what's out of date, and --get-tools only offers the tools. The build uses --in-build <file>, which never asks.
"""
import hashlib
import re
import shutil
import subprocess
import sys
import tarfile
import tempfile
import urllib.request
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TOOLS = ROOT / ".cpm-cache" / "shader-tools"  # Ignored by git
IS_WINDOWS = sys.platform == "win32"
EXE = ".exe" if IS_WINDOWS else ""

# Microsoft's HLSL compiler, as released
DXC_VERSION = "v1.10.2611"
DXC_URL = f"https://github.com/microsoft/DirectXShaderCompiler/releases/download/{DXC_VERSION}/"
DXC_FILE, DXC_HASH, DXC_PROGRAM = (
    ("dxc_2026_11_26.zip", "c3a3a2ae487b80907671eb2b141749a875fe316f50de228d1bf20eb96374f113", "bin/x64/dxc.exe")
    if IS_WINDOWS
    else ("linux_dxc_2026_11_25.x86_x64.tar.gz", "71ee050836a94a9086dd8dfae37c7aa82e7bec55743f4601c3c38d6fb648f005", "bin/dxc")
)
# Khronos's converter from what dxc makes, which only comes as source
CROSS_VERSION = "vulkan-sdk-1.4.363.0"
CROSS_COMMIT = "f11ba9f0b21ba8fc15153d50a2a1ae31ab1cf8f7"
CROSS_URL = "https://github.com/KhronosGroup/SPIRV-Cross.git"

DXC_DIR = TOOLS / f"dxc-{DXC_VERSION}"
CROSS_DIR = TOOLS / f"spirv-cross-{CROSS_VERSION}"
DXC = DXC_DIR / DXC_PROGRAM
CROSS = CROSS_DIR / "bin" / f"spirv-cross{EXE}"

# The names raylib looks for, by what HLSL calls each input
INPUT_NAMES = {
    "POSITION": "vertexPosition",
    "TEXCOORD0": "vertexTexCoord",
    "NORMAL": "vertexNormal",
    "COLOR0": "vertexColor",
    "INSTANCE0": "instanceTransform",  # Its other three rows follow it
}


def find_shaders():
    return sorted(p for folder in ("app", "examples", "libs") for p in (ROOT / folder).glob("**/shaders/*.hlsl") if re.search(r"\.(vert|frag)\.hlsl$", p.name))


def get_output(source):
    return source.parent / "generated" / source.name.removesuffix(".hlsl")


def read_whole(path):
    """A shader's text with every file it includes."""
    text = path.read_text(encoding="utf8")
    return text + "".join(read_whole(path.parent / name) for name in re.findall(r'^\s*#include\s+"([^"]+)"', text, re.M))


def make_stamp(source, glsl):
    """Changes with the shader, with anything it includes, and with the result, so edits to any of them show."""
    return hashlib.sha256((read_whole(source) + glsl).encode()).hexdigest()[:16]


def is_current(source):
    output = get_output(source)
    if not output.exists():
        return False
    first, _, glsl = output.read_text(encoding="utf8").partition("\n")
    return first.endswith(" " + make_stamp(source, glsl))


def find_outdated():
    """What's wrong with the generated shaders, as (file, problem) pairs."""
    problems = []
    expected = set()
    for source in find_shaders():
        expected.add(get_output(source))
        if not is_current(source):
            problems.append((source, "has changed since it was converted; build the project or run python tools/build_shaders.py"))
    for output in (p for folder in {p.parent for p in expected} for p in folder.glob("*")):
        if output not in expected:
            problems.append((output, "has no .hlsl file; delete it"))
    return [(path.relative_to(ROOT).as_posix(), what) for path, what in problems]


def run(*command, **options):
    result = subprocess.run([str(part) for part in command], capture_output=True, text=True, encoding="utf8", errors="replace", **options)
    if result.returncode != 0:
        sys.exit(f"{Path(command[0]).name} failed:\n{result.stdout}{result.stderr}")
    return result.stdout


def find_cmake():
    """The one on PATH, or else whichever made one of the build folders, such as CLion's own."""
    if shutil.which("cmake"):
        return shutil.which("cmake")
    for cache in ROOT.glob("build/*/CMakeCache.txt"):
        found = re.search(r"^CMAKE_COMMAND:INTERNAL=(.+)$", cache.read_text(encoding="utf8", errors="replace"), re.M)
        if found and Path(found[1]).exists():
            return found[1]
    return None


def get_dxc():
    print(f"  Downloading dxc {DXC_VERSION}...", flush=True)
    with tempfile.TemporaryDirectory(dir=TOOLS) as temp:
        archive = Path(temp) / DXC_FILE
        with urllib.request.urlopen(DXC_URL + DXC_FILE, timeout=60) as response, open(archive, "wb") as out:
            shutil.copyfileobj(response, out)
        if hashlib.sha256(archive.read_bytes()).hexdigest() != DXC_HASH:
            sys.exit(f"{DXC_FILE} isn't the file this script expects, so it wasn't used")
        unpacked = Path(temp) / "dxc"
        if DXC_FILE.endswith(".zip"):
            with zipfile.ZipFile(archive) as files:
                files.extractall(unpacked)
        else:
            with tarfile.open(archive) as files:
                files.extractall(unpacked, filter="data")
        shutil.rmtree(DXC_DIR, ignore_errors=True)
        unpacked.rename(DXC_DIR)


def get_cross():
    cmake = find_cmake()
    if cmake is None:
        sys.exit("CMake wasn't found, and SPIRV-Cross needs it. Build the project once, or install CMake, then try again.")
    print(f"  Downloading SPIRV-Cross {CROSS_VERSION}...", flush=True)
    with tempfile.TemporaryDirectory(dir=TOOLS, ignore_cleanup_errors=True) as temp:
        source = Path(temp) / "source"
        build = Path(temp) / "build"
        run("git", "-c", "advice.detachedHead=false", "clone", "--quiet", "--depth", "1", "--branch", CROSS_VERSION, CROSS_URL, source)
        if run("git", "-C", source, "rev-parse", "HEAD").strip() != CROSS_COMMIT:
            sys.exit(f"SPIRV-Cross {CROSS_VERSION} isn't the version this script expects, so it wasn't used")
        print("  Building it, which takes a minute or two...", flush=True)
        run(cmake, "-S", source, "-B", build, "-DCMAKE_BUILD_TYPE=Release", "-DSPIRV_CROSS_ENABLE_TESTS=OFF")
        run(cmake, "--build", build, "--config", "Release", "--target", "spirv-cross", "--parallel")
        program = next((p for p in build.rglob(f"spirv-cross{EXE}") if p.is_file()), None)
        if program is None:
            sys.exit("SPIRV-Cross was built but its program wasn't found")
        CROSS.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(program, CROSS)


def offer_tools():
    """Whether the tools are here, after offering to get any that aren't."""
    missing = [name for name, path in (("dxc (31 MB, from Microsoft)", DXC), ("SPIRV-Cross (18 MB, from Khronos)", CROSS)) if not path.exists()]
    if not missing:
        print("The shader tools are installed.")
        return True
    print("Converting shaders you've edited needs tools that aren't here yet. Building the project otherwise doesn't.")
    print("\n".join(f"  {name}" for name in missing))
    if not sys.stdin.isatty():
        print("Run python tools/build_shaders.py --get-tools in a terminal to get them.")
        return False
    try:
        answer = input(f"Download them from GitHub into {TOOLS.relative_to(ROOT).as_posix()}? (Y/n) ").strip().lower()
    except EOFError:
        answer = "n"
    if answer not in ("", "y", "yes"):
        print("Nothing was downloaded.")
        return False
    TOOLS.mkdir(parents=True, exist_ok=True)
    if not DXC.exists():
        get_dxc()
    if not CROSS.exists():
        get_cross()
    print("The shader tools are installed.")
    return True


def loosen_uniforms(glsl):
    """OpenGL takes uniforms one at a time by name, so the block they come in is taken apart."""
    block = re.compile(r"layout\([^)]*\) uniform type_(\w+)\n\{\n(.*?)\n\} (\w+);\n", re.S)
    for name, members, instance in block.findall(glsl):
        lines = [f"uniform {line.strip()}" for line in members.split("\n") if not re.match(r"\s*\w+ unused", line)]
        glsl = block.sub(lambda _: "\n".join(lines) + "\n", glsl, count=1)
        glsl = re.sub(rf"\b{instance}\.(\w+)", r"\1", glsl)
    return glsl


def tidy(glsl, stage):
    glsl = re.sub(r"^#version.*\n", "", glsl, flags=re.M)
    glsl = loosen_uniforms(glsl)
    # A texture and its sampler are one thing here, under the texture's name
    glsl = re.sub(r"SPIRV_Cross_Combined(\w+?)\1Sampler", r"\1", glsl)
    if stage == "vert":
        glsl = re.sub(r"\bin_var_(\w+)", lambda m: INPUT_NAMES.get(m[1], "input" + m[1].capitalize()), glsl)
        glsl = re.sub(r"\bout_var_(\w+)", r"pass_\1", glsl)
    else:
        glsl = re.sub(r"\bin_var_(\w+)", r"pass_\1", glsl)
        glsl = re.sub(r"\bout_var_SV_Target0?\b", "finalColor", glsl)
    return glsl.strip() + "\n"


def convert(source):
    stage = source.name.split(".")[-2]
    profile = "vs_6_0" if stage == "vert" else "ps_6_0"
    with tempfile.TemporaryDirectory() as temp:
        middle = Path(temp) / "shader.spv"
        # Matrices are read a row at a time, which is how the engine's own are laid out
        run(DXC, "-spirv", "-T", profile, "-E", "main", "-Zpr", "-WX", "-fspv-target-env=vulkan1.0", source, "-Fo", middle)
        glsl = run(CROSS, middle, "--version", "330", "--no-es", "--no-420pack-extension", "--relax-nan-checks")
    glsl = tidy(glsl, stage)
    leftover = re.search(r"\b(in_var|out_var|type|SPIRV_Cross)_\w+|\brow_major\b", glsl)
    if "void main()" not in glsl or leftover:
        sys.exit(f"{source.name} came out wrong" + (f": {leftover[0]} is still in it" if leftover else " or empty"))
    output = get_output(source)
    output.parent.mkdir(exist_ok=True)
    first = f"// Made from {source.name} by tools/build_shaders.py; edit that file instead. {make_stamp(source, glsl)}\n"
    output.write_text(first + glsl, encoding="utf8", newline="\n")
    print(f"  {output.relative_to(ROOT).as_posix()}")


def convert_in_build(source):
    """Builds can't ask questions, so a missing tool stops one with what to run."""
    if is_current(source):
        return 0
    if not DXC.exists() or not CROSS.exists():
        print(f"{source.name} was edited, and converting it needs tools that aren't here yet. To get them, run this in a terminal:")
        print("  python tools/build_shaders.py --get-tools")
        return 1
    convert(source)
    return 0


def convert_by_hand(everything):
    sources = [source for source in find_shaders() if everything or not is_current(source)]
    if not sources:
        print("Every shader is up to date")
        return 0
    if not offer_tools():
        return 1
    for source in sources:
        convert(source)
    return 0


def main():
    arguments = sys.argv[1:]
    if len(arguments) == 2 and arguments[0] == "--in-build":
        return convert_in_build(Path(arguments[1]).resolve())
    if arguments == ["--check"]:
        problems = find_outdated()
        print("\n".join(f"{path}: {what}" for path, what in problems) or "Every shader is up to date")
        return 1 if problems else 0
    if arguments == ["--get-tools"]:
        return 0 if offer_tools() else 1
    if arguments not in ([], ["--all"]):
        sys.exit(__doc__)
    return convert_by_hand(bool(arguments))


if __name__ == "__main__":
    sys.exit(main())
