"""Runs clang-tidy over our own code, the second half of rule 10 in CODING_STANDARD.md.

    python tools/run_clang_tidy.py build/windows-release-vulkan                     what that build is made of
    python tools/run_clang_tidy.py build/windows-release-vulkan libs/net tests      only some folders of it
    python tools/run_clang_tidy.py build/android-opengl --only android              only what no other computer builds

The build folder must have been configured first. Several can be given, and each file is checked as the first of them that
has it builds it. Findings inside other people's code are left out.

--all also fails when some of our code is in none of the builds, unless ONLY_ON says who else checks it. --part 2/3 does
the second third of the files, so that several machines can share the work.
"""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import android

ROOT = Path(__file__).resolve().parent.parent
# The second is for Microsoft's library of early 2026, whose faster searches don't compile with clang for some of our types
FLAGS = ["--extra-arg=-Wno-unknown-warning-option", "--extra-arg=-D_USE_STD_VECTOR_ALGORITHMS=0"]
OURS = re.compile(r"(libs/(?!vendor/)|app/|examples/|server/|tools/|tests/)")
# What makes a compiler use precompiled headers, which clang-tidy can't read when another compiler made them
PRECOMPILED = re.compile(r'\s(?:[/-](?:Yu|Fp|FI)|-include\s+|-include-pch\s+|-Xclang\s+-include-pch\s+-Xclang\s+)"?[^\s"]*cmake_pch[^\s"]*"?|\s-Winvalid-pch')
FINDING = re.compile(r"(.+?):(\d+):\d+: (?:warning|error): (.*)")
# What the Windows builds don't have. CI checks these where they're built.
ONLY_ON = {
    "android": ("libs/engine/src/AndroidStart.cpp", "libs/engine/src/BothEyesEs.cpp", "libs/engine/src/BothEyesVulkan.cpp",
                "libs/engine/src/CrashPosix.cpp", "libs/engine/src/GuiWindowsNone.cpp", "libs/engine/src/SwitchProNone.cpp",
                "libs/engine/src/openxr/OpenXrAndroid.cpp", "libs/engine/src/openxr/OpenXrBindingOpenGlesAndroid.cpp",
                "libs/music/src/MidiInputNone.cpp", "libs/renderer/src/vulkan/upscalers/None.cpp"),
    "linux": ("libs/editor/src/LaunchSdl.cpp", "libs/editor/src/SystemCoderNone.cpp", "libs/engine/src/ProgramJob.cpp",
              "libs/music/src/MidiInputLinux.cpp", "libs/net/src/OwnAddressesUnix.cpp"),
    "web": ("libs/engine/src/CrashWeb.cpp", "libs/engine/src/PlatformWeb.cpp", "libs/engine/src/opengl/ComputeNone.cpp",
            "libs/engine/src/webxr/HeadsetWebXr.cpp", "libs/net/src/PeerLinkWeb.cpp", "libs/net/src/PlatformWeb.cpp",
            "libs/net/src/WebSocketWeb.cpp"),
}


# Nobody builds these, so there's no telling how they'd be read
UNCHECKED = {"libs/gpu/src/PlatformWeb.cpp": "the web is only built without TEMPLATE_GPU_COMPUTE"}


def relative(path):
    try:
        return Path(path).resolve().relative_to(ROOT).as_posix()
    except ValueError:
        return ""


def list_our_files():
    listed = subprocess.run(["git", "ls-files", "-co", "--exclude-standard", "*.cpp"], cwd=ROOT, capture_output=True, text=True, check=True)
    return {path for path in listed.stdout.splitlines() if OURS.match(path) and (ROOT / path).exists()}


def find_compiler(command):
    """The program a build uses, which can be in a folder with spaces."""
    quoted = re.match(r'"([^"]+)"', command)
    return Path(quoted[1] if quoted else command.split(" ")[0])


def add_what_it_knows(command):
    """Tells clang-tidy what Emscripten's compiler knows without being told."""
    compiler = find_compiler(command)
    if not compiler.name.startswith("em++"):
        return command
    sysroot = (compiler.parent / "cache/sysroot").as_posix()
    known = f'--target=wasm32-unknown-emscripten "--sysroot={sysroot}" -D__EMSCRIPTEN__ -isystem "{sysroot}/include/compat"'
    rest = command[command.index(compiler.name) + len(compiler.name):].lstrip('"')
    return f"clang++ {known}{rest}"


def make_headers(build):
    """Makes the headers that are made while building, such as those with shaders in, and nothing else."""
    cache = (build / "CMakeCache.txt").read_text(encoding="utf8", errors="replace")
    ninja = re.search(r"^CMAKE_MAKE_PROGRAM:\w+=(.+)$", cache, re.MULTILINE)
    if ninja is None or "ninja" not in Path(ninja[1]).name.lower():
        return ""
    run = [ninja[1], "-C", str(build)]
    listed = subprocess.run([*run, "-t", "targets", "all"], capture_output=True, text=True, errors="replace").stdout
    wanted = [name for name in re.findall(r"^(.+\.h): CUSTOM_COMMAND", listed, re.MULTILINE) if not Path(name).is_absolute()]
    if not wanted:
        return ""
    made = subprocess.run([*run, *wanted], capture_output=True, text=True, errors="replace")
    return "" if made.returncode == 0 else made.stdout[-3000:] + made.stderr[-1000:]


def read_builds(builds):
    """Gives each file of ours with how it's built."""
    commands = {}
    for build in builds:
        found = {}
        for command in json.loads((build / "compile_commands.json").read_text(encoding="utf8")):
            path = relative(command["file"])
            if path.endswith(".cpp") and OURS.match(path) and (ROOT / path).exists() and path not in commands:
                plain = add_what_it_knows(PRECOMPILED.sub("", command["command"]))
                found.setdefault(path, []).append({**command, "command": plain})
        commands.update(found)
    return commands


def find_tool(only):
    if only != "android":
        return "clang-tidy"
    ndk = android.find_ndk()
    found = sorted(ndk.glob("toolchains/llvm/prebuilt/*/bin/clang-tidy*")) if ndk is not None else []
    return str(found[0]) if found else "clang-tidy"


def check(tool, path, folder, flags):
    result = subprocess.run([tool, "-p", folder, "--quiet", *flags, str(ROOT / path)], cwd=ROOT, capture_output=True, text=True,
                            encoding="utf8", errors="replace")
    found = set()
    for line in result.stdout.splitlines():
        match = FINDING.match(line)
        # A header that can't be read makes clang-tidy wrong about everything after it
        if match and (OURS.match(relative(match[1])) or "[clang-diagnostic-error" in match[3]):
            found.add((relative(match[1]) or match[1], int(match[2]), match[3].replace(",-warnings-as-errors", "")))
    # Failing without a finding means it didn't run properly, unless the finding was in other people's code
    if result.returncode != 0 and not FINDING.search(result.stdout):
        found.add((path, 0, "clang-tidy failed: " + result.stderr.strip()[-500:]))
    return found


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("places", nargs="+", metavar="build or folder")
    parser.add_argument("--clang-tidy", help="the program's path, if it isn't found")
    parser.add_argument("--only", choices=sorted(ONLY_ON), help="only what the Windows builds don't have")
    parser.add_argument("--all", action="store_true", help="fail when nothing checks some of our code")
    parser.add_argument("--part", default="1/1", help="such as 2/3 for the second third")
    arguments = parser.parse_args()
    tool = shutil.which(arguments.clang_tidy or find_tool(arguments.only))
    if tool is None:
        print("clang-tidy wasn't found; give its path with --clang-tidy")
        return 2
    builds = [(ROOT / place).resolve() for place in arguments.places if (ROOT / place / "compile_commands.json").exists()]
    folders = tuple(place.replace("\\", "/").rstrip("/") + "/" for place in arguments.places if not (ROOT / place / "compile_commands.json").exists())
    unknown = [folder for folder in folders if not OURS.match(folder)]
    if not builds or unknown:
        print(f"{', '.join(unknown) or 'That'} isn't a build folder yet. Configure it first.")
        return 2
    for build in builds:
        trouble = make_headers(build)
        if trouble:
            print(f"The headers made while building {build} couldn't be made:\n{trouble}")
            return 2

    commands = read_builds(builds)
    elsewhere = {path for paths in ONLY_ON.values() for path in paths} | set(UNCHECKED)
    problems = set()
    if arguments.all:
        problems |= {(path, 0, "nothing checks this; give a build that has it, or add it to ONLY_ON or UNCHECKED in tools/run_clang_tidy.py")
                     for path in list_our_files() - set(commands) - elsewhere}
    files = sorted(path for path in commands if not folders or path.startswith(folders))
    if arguments.only:
        files = [path for path in files if path in ONLY_ON[arguments.only]]
        problems |= {(path, 0, "none of these builds has this") for path in ONLY_ON[arguments.only] if path not in commands}
    part, parts = (int(number) for number in arguments.part.split("/"))
    files = files[part - 1::parts]
    if not files:
        print("Nothing to check")
        return 2

    with tempfile.TemporaryDirectory() as folder, ThreadPoolExecutor(os.cpu_count()) as pool:
        (Path(folder) / "compile_commands.json").write_text(json.dumps([each for path in files for each in commands[path]]), encoding="utf8")
        for found in pool.map(lambda path: check(tool, path, folder, FLAGS), files):
            problems |= found
    for path, line, what in sorted(problems):
        print(f"{path}:{line}: {what}")
    print(f"{len(problems)} problems in {len(files)} files")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
