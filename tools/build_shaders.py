#!/usr/bin/env python3
"""Turns the HLSL shaders into what OpenGL, browsers, SDL3 and Vulkan use. Building the project runs this by itself.

    python tools/build_shaders.py [--all | --check | --get-tools]

Every shaders/<name>.vert.hlsl and .frag.hlsl becomes two files in shaders/generated/: GLSL, named <name>.vert or .frag,
and the same with .gpu added, which holds compiled code for SDL3 and Vulkan. Both are committed, so only someone who edits a shader
needs the tools. Those in a folder inside one named "headset" draw both eyes at once with nothing changed about them, and only
become what headsets use: GLSL for OpenGL ES and code for Vulkan, or just the latter inside one named "vulkan". Run by hand, it converts whatever was edited and offers
to download the tools if they're missing. --all converts every shader again, for after changing this script. --check
only reports what's out of date, and --get-tools only offers the tools. The build uses --in-build <files>, which never asks.
Shaders for a camera are among a game's assets instead, and get their two files the same way.
A <name>.comp.hlsl is a compute shader, which works things out rather than drawing, and gets the same two files.
"""
import base64
import hashlib
import json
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
SHARED = ROOT / "libs" / "engine" / "shaders"  # Where games' own shaders find what they include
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
    "TEXCOORD1": "vertexTexCoord2",
    "NORMAL": "vertexNormal",
    "COLOR0": "vertexColor",
    "BLENDINDICES": "vertexBoneIndices",
    "BLENDWEIGHT": "vertexBoneWeights",
    "INSTANCE0": "instanceTransform",  # Its other three rows follow it
}
RAY_SPACE = 3  # Where compute shaders find the scene that rays go through, as rays.hlsli has it in 0 for all others


def find_shaders():
    found = {p for folder in ("app", "examples", "libs", "packages", "tests") for where in ("**/shaders/*.hlsl", "**/assets/**/*.hlsl") for p in (ROOT / folder).glob(where)}
    return sorted(p for p in found if re.search(r"\.(vert|frag|comp)\.hlsl$", p.name))


def is_for_headsets(source):
    return "headset" in source.relative_to(ROOT).parts


def is_only_vulkan(source):
    return is_for_headsets(source) and "vulkan" in source.relative_to(ROOT).parts


def get_outputs(source):
    """The GLSL, and the compiled code for SDL3 and Vulkan."""
    glsl = source.parent / "generated" / source.name.removesuffix(".hlsl")
    compiled = glsl.with_name(glsl.name + ".gpu")
    return (compiled,) if is_only_vulkan(source) else (glsl, compiled)


def find_included(path, name):
    beside = path.parent / name
    return beside if beside.exists() else SHARED / name


def read_whole(path):
    """A shader's text with every file it includes."""
    text = path.read_text(encoding="utf8")
    return text + "".join(read_whole(find_included(path, name)) for name in re.findall(r'^\s*#include\s+"([^"]+)"', text, re.M))


def make_stamp(source, made):
    """Changes with the shader, with anything it includes, and with the result, so edits to any of them show."""
    return hashlib.sha256((read_whole(source) + made).encode()).hexdigest()[:16]


def is_current(source):
    for output in get_outputs(source):
        if not output.exists():
            return False
        first, _, made = output.read_text(encoding="utf8").partition("\n")
        if not first.endswith(" " + make_stamp(source, made)):
            return False
    return True


def find_outdated():
    """What's wrong with the generated shaders, as (file, problem) pairs."""
    problems = []
    expected = set()
    for source in find_shaders():
        expected.update(get_outputs(source))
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
    glsl = re.sub(r"SPIRV_Cross_Combined(\w+?)(\1Sampler|SPIRV_Cross_DummySampler)", r"\1", glsl)
    if stage == "vert":
        glsl = re.sub(r"\bin_var_(\w+)", lambda m: INPUT_NAMES.get(m[1], "input" + m[1].capitalize()), glsl)
        glsl = re.sub(r"\bout_var_(\w+)", r"pass_\1", glsl)
    else:
        glsl = re.sub(r"\bin_var_(\w+)", r"pass_\1", glsl)
        glsl = re.sub(r"\bout_var_SV_Target0?\b", "finalColor", glsl)
    return glsl.strip() + "\n"


def follows_rays(source):
    """Whether it has parts for cards that can follow rays. Those get a version of their own, next to one without."""
    return "#ifdef HAS_RAYS" in read_whole(source)


def suit_sdl(source, stage, for_both_eyes=False):
    """SDL3's and Vulkan's depth runs from 0 rather than -1, and their pictures are stored the other way up. Vertex
    shaders get an ending that turns OpenGL's way into that, so nothing else has to know. The one for both eyes runs once
    for each of them, and moves what was drawn for the place between them to where that eye sees it."""
    hlsl = source.read_text(encoding="utf8")
    if stage == "frag":
        return hlsl
    # OpenGL is given the numbers of bones as floats, and SDL3 only has whole numbers for that
    hlsl = re.sub(r"\bfloat4 (\w+ : BLENDINDICES)\b", r"uint4 \1", hlsl)
    begins = re.search(r"^(\w+) main\((.*)\)$", hlsl, re.M)
    place = re.search(r"float4 (\w+) : SV_Position", read_whole(source))
    if not begins or not place:
        sys.exit(f"{source.name} needs a main on one line, and a struct with a float4 for SV_Position")
    given = ", ".join(re.sub(r"\s*:.*", "", part).split()[-1] for part in re.sub(r"\[\[.*?\]\]", "", begins[2]).split(","))
    hlsl = hlsl[:begins.start()] + f"{begins[1]} drawn({begins[2]})" + hlsl[begins.end():]
    out = f"output.{place[1]}"
    block = "\ncbuffer Eyes : register(b1, space1)\n{\n    float4x4 eyeMoves[2];\n};\n" if for_both_eyes else ""
    eye = ", uint eye : SV_ViewID" if for_both_eyes else ""
    move = f"\n    {out} = mul({out}, eyeMoves[eye]);" if for_both_eyes else ""
    if for_both_eyes and "eyeSide" in hlsl:
        # It works some things out for each eye by itself
        declared, used = hlsl.split("float eyeSide;")
        hlsl = declared + "float eyeSide;" + re.sub(r"\beyeSide\b", "sideNow", used)
        hlsl = "static float sideNow;\n" + hlsl
        begin = "\n    sideNow = eye == 0 ? -1.0 : 1.0;"
    else:
        begin = ""
    return hlsl + block + f"""
{begins[1]} main({begins[2]}{eye})
{{{begin}
    {begins[1]} output = drawn({given});{move}
    {out}.y = -{out}.y;
    {out}.z = ({out}.z + {out}.w) * 0.5;
    return output;
}}
"""


def describe(reflected, stage, compared, beginning="gpu-shader"):
    """The names and places of what a shader is given, a line each, from SPIRV-Cross's JSON."""
    sizes = {"float": 4, "int": 4, "uint": 4, "vec2": 8, "vec3": 12, "vec4": 16, "ivec2": 8, "ivec3": 12, "ivec4": 16, "uvec2": 8, "uvec3": 12, "uvec4": 16, "mat4": 64}
    lines = [f"{beginning} {stage}"]
    for block in reflected.get("ubos", []):
        lines.append(f"block {block['block_size']}")
        for member in reflected["types"][block["type"]]["members"]:
            count = member.get("array", [1])[0]
            stride = member.get("array_stride", sizes[member["type"]])
            lines.append(f"uniform {member['name']} {member['offset']} {sizes[member['type']]} {count} {stride}")
    for texture in reflected.get("separate_images", []):
        if texture["set"] != 2:  # Those of the scene that rays go through
            continue
        kind = "cube" if "Cube" in texture["type"] else "eyes" if "Array" in texture["type"] else "compared" if texture["name"] in compared else "plain"
        lines.append(f"texture {texture['name']} {texture['binding']} {kind}")
    if stage == "vert":
        for given in reflected.get("inputs", []):
            name = given["name"].removeprefix("in.var.")
            lines.append(f"input {INPUT_NAMES.get(name, 'input' + name.capitalize())} {given['location']}")
    return "\n".join(lines) + "\n"


def pack(kind, code):
    text = base64.b64encode(code).decode()
    return f"{kind} {len(code)}\n" + "\n".join(text[i:i + 120] for i in range(0, len(text), 120)) + "\n"


def keeps_inside(source):
    """Whether it keeps anything inside its triangles, which phones and headsets take too long over. Those shaders get a
    version without it, and cmake/EmbedShader.cmake picks one of the two for each platform."""
    return re.search(r"^\s*centroid ", read_whole(source), re.M) is not None


def compile_rays(source, stage, temp):
    """A second part of the file, with its own description, as following rays can take more than doing without."""
    rays = temp / "rays.spv"
    profile, more = ("cs_6_5", f"RAY_SPACE={RAY_SPACE}") if stage == "comp" else ("ps_6_5", "HAS_PAGES")
    run(DXC, "-spirv", "-fspv-target-env=vulkan1.1spirv1.4", "-fvk-use-dx-layout", "-T", profile, "-E", "main", "-Zpr", "-WX", "-D", "HAS_RAYS", "-D", more, "-I", SHARED, source, "-Fo", rays)
    reflected = json.loads(run(CROSS, rays, "--reflect"))
    if stage == "comp":
        return describe_compute(source, reflected, "rays-shader") + pack("spirv", rays.read_bytes())
    compared = re.findall(r"SamplerComparisonState (\w+)Sampler", read_whole(source))
    return describe(reflected, stage, compared, "rays-shader") + pack("spirv", rays.read_bytes())


def compare_places(source, without, rays):
    """Drawing goes by the places of the version with rays for both, so what's in both has to be in the same ones."""
    plain, rayed = ({name: place for name, place in re.findall(r"^texture (\w+) (\d+)", text, re.M)} for text in (without, rays))
    for name, place in plain.items():
        if rayed.get(name) != place:
            sys.exit(f"{source.name}: {name} is in place {place} without rays, but in {rayed.get(name)} with them")


def compile_for_sdl(source, stage, profile, temp, for_mobile=False):
    spirv, dxil, text = (temp / name for name in ("sdl.spv", "sdl.dxil", "sdl.hlsl"))
    hlsl = suit_sdl(source, stage)
    shared = ["-T", profile, "-E", "main", "-Zpr", "-WX", "-I", source.parent, "-I", SHARED, text]
    if for_mobile:
        shared += ["-D", "centroid="]
    else:
        shared += ["-D", "HAS_PAGES"]  # Shadow maps in pages, which only our own renderer can read back and phones have no time for
    text.write_text(hlsl, encoding="utf8")
    run(DXC, "-spirv", "-fspv-target-env=vulkan1.0", "-fvk-use-dx-layout", *shared, "-Fo", spirv)
    reflected = json.loads(run(CROSS, spirv, "--reflect"))
    compared = re.findall(r"SamplerComparisonState (\w+)Sampler", read_whole(source))
    made = describe(reflected, stage, compared, "mobile-shader" if for_mobile else "gpu-shader") + pack("spirv", spirv.read_bytes())
    if not for_mobile:
        # Direct3D finds a vertex's parts by their names, and SDL3 calls them all TEXCOORD with their number
        text.write_text(re.sub(r"\[\[vk::location\((\d+)\)\]\]\s*(\w+ \w+) : \w+", r"\2 : TEXCOORD\1", hlsl), encoding="utf8")
        run(DXC, "-Qstrip_debug", "-Qstrip_reflect", *shared, "-Fo", dxil)
        made += pack("dxil", dxil.read_bytes())
    if stage == "vert":
        both = temp / "both.spv"
        text.write_text(suit_sdl(source, stage, for_both_eyes=True), encoding="utf8")
        shared[1] = "vs_6_1"  # The oldest that knows which eye it's drawing
        run(DXC, "-spirv", "-fspv-target-env=vulkan1.1", "-fvk-use-dx-layout", *shared, "-Fo", both)
        made += pack("spirv-both-eyes", both.read_bytes())
    if for_mobile:
        return made
    if follows_rays(source):
        rays = compile_rays(source, stage, temp)
        compare_places(source, made, rays)
        made += rays
    if keeps_inside(source):
        made += compile_for_sdl(source, stage, profile, temp, for_mobile=True)
    return made + "end\n"


def convert_for_headsets(source, stage, temp):
    """The GLSL, if it gets any, and the file for Vulkan."""
    made = []
    profile = "vs_6_1" if stage == "vert" else "ps_6_1"  # The oldest that know which eye they're drawing
    compile_it = [DXC, "-spirv", "-T", profile, "-E", "main", "-Zpr", "-WX", "-fspv-target-env=vulkan1.1", "-I", source.parent]
    if not is_only_vulkan(source):
        middle, text = temp / "es.spv", temp / "es.hlsl"
        # SPIRV-Cross can't say which eye it is in a fragment shader, so that's put in by its name in OpenGL ES afterwards
        text.write_text(source.read_text(encoding="utf8").replace("uint eye : SV_ViewID", "nointerpolation uint eye : EYE"), encoding="utf8")
        run(*compile_it, text, "-Fo", middle)
        glsl = tidy(run(CROSS, middle, "--version", "300", "--es", "--relax-nan-checks"), stage)
        glsl = re.sub(r"^flat in .*\bpass_EYE;\n", "", glsl, flags=re.M).replace("pass_EYE", "gl_ViewID_OVR")
        glsl = re.sub(r"^precision .*\n", "", glsl, flags=re.M)  # The engine puts its own at the top
        made.append(glsl.strip() + "\n")
    spirv = temp / "vulkan.spv"
    run(*compile_it, "-fvk-use-dx-layout", "-D", "STARTS_AT_TOP", source, "-Fo", spirv)
    made.append(describe(json.loads(run(CROSS, spirv, "--reflect")), stage, []) + pack("spirv", spirv.read_bytes()) + "end\n")
    return made


def convert_for_all(source, stage, temp):
    """The GLSL, and the file for SDL3 and Vulkan."""
    profile = "vs_6_0" if stage == "vert" else "ps_6_0"
    middle = temp / "shader.spv"
    # Matrices are read a row at a time, which is how the engine's own are laid out. Values are spaced as OpenGL has them,
    # or SPIRV-Cross refuses a float3 right after a float.
    run(DXC, "-spirv", "-T", profile, "-E", "main", "-Zpr", "-WX", "-fspv-target-env=vulkan1.0", "-fvk-use-gl-layout", "-I", SHARED, source, "-Fo", middle)
    compiled = compile_for_sdl(source, stage, profile, temp)
    glsl = run(CROSS, middle, "--version", "330", "--no-es", "--no-420pack-extension", "--relax-nan-checks")
    return [tidy(glsl, stage), compiled]


def find_places(source, reflected):
    """What a compute shader is given, in the order SDL3 wants it: textures before buffers in space0, which it reads, and
    pictures before buffers in space1, which it writes."""
    textures, pictures, buffers = (sorted((given for given in reflected.get(kind, []) if given["set"] != RAY_SPACE), key=lambda given: given["binding"])
                                   for kind in ("separate_images", "images", "ssbos"))
    read = [b for b in buffers if b["set"] == 0]
    written = [b for b in buffers if b["set"] == 1]
    for space, given in ((0, textures + read), (1, pictures + written)):
        for place, one in enumerate(given):
            if (one["set"], one["binding"]) != (space, place):
                letter = "u" if space else "t"
                sys.exit(f"{source.name}: {one['name']} has to be at register({letter}{place}, space{space}). Textures and pictures come before buffers, and numbers start at 0.")
    if any(block["set"] != 2 for block in reflected.get("ubos", [])):
        sys.exit(f"{source.name}: its values have to be at register(b0, space2)")
    return textures, pictures, read, written


def describe_compute(source, reflected, beginning="gpu-shader"):
    textures, pictures, read, written = find_places(source, reflected)
    lines = describe({**reflected, "separate_images": []}, "comp", [], beginning).splitlines()
    lines.append("threads " + " ".join(str(size) for size in reflected["entryPoints"][0]["workgroup_size"]))
    lines += [f"texture {given['name']} {given['binding']} plain" for given in textures]
    lines += [f"picture {given['name']} {given['binding']}" for given in pictures]
    lines += [f"buffer {given['name']} {given['binding']} {kind}" for kind, all_given in (("read", read), ("written", written)) for given in all_given]
    return "\n".join(lines) + "\n"


def list_layouts(reflected):
    """Where each part of what's in its buffers is. Its own values are spaced as each kind of graphics likes."""
    values = {block["type"] for block in reflected.get("ubos", [])}
    kinds = [kind for name, kind in reflected.get("types", {}).items() if name not in values]
    return {kind["name"]: [(member["name"], member["offset"], member.get("array_stride")) for member in kind["members"]] for kind in kinds}


def tidy_compute(glsl, reflected):
    """Buffers are found by their names, and each gets a number of its own, as OpenGL has one row of them."""
    glsl = tidy(re.sub(r"^precision .*\n", "", glsl, flags=re.M), "comp")
    for place, given in enumerate(sorted(reflected.get("ssbos", []), key=lambda given: (given["set"], given["binding"]))):
        # The second of two alike gets a number after its name
        found = re.compile(r"layout\(binding = \d+, std430\)([ \w]*) buffer \w+(\n\{[^}]*\} " + given["name"] + r"(?:_\d+)?;)")
        glsl, count = found.subn(rf"layout(binding = {place}, std430)\1 buffer {given['name']}Block\2", glsl)
        if count != 1:
            sys.exit(f"The buffer {given['name']} got lost")
    return glsl


def convert_for_compute(source, stage, temp):
    """The GLSL, which suits OpenGL and phones alike, and the file for SDL3 and Vulkan."""
    shared = ["-T", "cs_6_0", "-E", "main", "-Zpr", "-WX", "-Wno-ignored-attributes", "-I", SHARED, source]
    middle, spirv, dxil = (temp / name for name in ("shader.spv", "gpu.spv", "gpu.dxil"))
    run(DXC, "-spirv", "-fspv-target-env=vulkan1.0", "-fvk-use-gl-layout", *shared, "-Fo", middle)
    run(DXC, "-spirv", "-fspv-target-env=vulkan1.0", "-fvk-use-dx-layout", *shared, "-Fo", spirv)
    run(DXC, "-Qstrip_debug", "-Qstrip_reflect", *shared, "-Fo", dxil)
    for_gl, reflected = (json.loads(run(CROSS, code, "--reflect")) for code in (middle, spirv))
    if list_layouts(for_gl) != list_layouts(reflected):
        sys.exit(f"{source.name}: what's in a buffer has to be the same everywhere, so put a float after each float3, and floats together in fours")
    glsl = run(CROSS, middle, "--version", "310", "--es", "--relax-nan-checks")
    renamed = [value["name"] for block in for_gl.get("ubos", []) for value in for_gl["types"][block["type"]]["members"] if not re.search(rf"^\s*(?:highp )?\w+ {value['name']}(\[\d+\])?;$", glsl, re.M)]
    if renamed:
        sys.exit(f"{source.name}: OpenGL has a use of its own for the name {renamed[0]}, so call it something else")
    made = describe_compute(source, reflected) + pack("spirv", spirv.read_bytes()) + pack("dxil", dxil.read_bytes())
    if follows_rays(source):
        made += compile_rays(source, stage, temp)
    return [tidy_compute(glsl, for_gl), made + "end\n"]


def convert(source):
    stage = source.name.split(".")[-2]
    with tempfile.TemporaryDirectory() as temp:
        way = convert_for_compute if stage == "comp" else convert_for_headsets if is_for_headsets(source) else convert_for_all
        results = way(source, stage, Path(temp))
    if not is_only_vulkan(source):
        leftover = re.search(r"\b(in_var|out_var|type|SPIRV_Cross)_\w+|\brow_major\b", results[0])
        if "void main()" not in results[0] or leftover:
            sys.exit(f"{source.name} came out wrong" + (f": {leftover[0]} is still in it" if leftover else " or empty"))
    for output, made in zip(get_outputs(source), results):
        output.parent.mkdir(exist_ok=True)
        first = f"// Made from {source.name} by tools/build_shaders.py; edit that file instead. {make_stamp(source, made)}\n"
        output.write_text(first + made, encoding="utf8", newline="\n")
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
    if len(arguments) > 1 and arguments[0] == "--in-build":
        return max(convert_in_build(Path(file).resolve()) for file in arguments[1:])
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
