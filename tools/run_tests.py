"""Runs the tests of a build, several files of them at once.

    python tools/run_tests.py build/windows-release-vulkan             runs them all
    python tools/run_tests.py build/windows-release-vulkan --changed   only those that something changed for since they last passed

It builds the tests first if anything changed, which on Windows needs Visual Studio's command prompt or build.ps1. A file
of tests counts as changed when it did, or any header it reads, or anything in a library it uses, or in a library that one
uses. Levels, animations and build files count for all of them.
"""

import argparse
import concurrent.futures
import hashlib
import json
import os
import re
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
EXE = ".exe" if os.name == "nt" else ""
PASSED_FILE = "tests_passed.json"  # In the build folder: what each file of tests was like when it last passed
SHARED_FOLDERS = ("tests/assets", "examples/playground/assets", "examples/gallery/assets", "examples/creatures/assets", "cmake")
LIMIT_SECONDS = 1800
SHARED_PROJECT = "EditorTester.h"  # Tests that use this all work in one project folder, so they take turns


def find_test_files():
    listed = re.findall(r"^\s+(\w+Tests\.cpp)$", (ROOT / "tests/CMakeLists.txt").read_text(encoding="utf-8"), re.MULTILINE)
    if not listed:
        sys.exit("tests/CMakeLists.txt lists no tests.")
    return listed


def hash_file(path, known={}):
    if path not in known:
        known[path] = hashlib.sha256(path.read_bytes()).hexdigest() if path.is_file() else "gone"
    return known[path]


def list_folder(folder):
    return sorted(path for path in folder.rglob("*") if path.is_file())


def find_libraries():
    """Gives each folder in libs with every other one it needs, however far down."""
    texts = {path.parent.name: path.read_text(encoding="utf-8") for path in (ROOT / "libs").glob("*/CMakeLists.txt")}
    owners = {name: folder for folder, text in texts.items() for name in re.findall(r"add_library\((\w+)", text)}
    needs = {}
    for folder, text in texts.items():
        linked = " ".join(re.findall(r"target_link_libraries\(([^)]*)\)", text)).split()
        needs[folder] = {owners[name] for name in linked if name in owners} | {folder}
    for _ in needs:  # Each round reaches at least one further, so this is always enough
        needs = {folder: set().union(*(needs[other] for other in others)) for folder, others in needs.items()}
    return needs


def run_ninja(build, *arguments):
    """Gives how it went, or None when something else does the building."""
    cache = (build / "CMakeCache.txt").read_text(encoding="utf-8", errors="replace")
    ninja = re.search(r"^CMAKE_MAKE_PROGRAM:\w+=(.+)$", cache, re.MULTILINE)
    if ninja is None or "ninja" not in Path(ninja[1]).name.lower():
        return None
    return subprocess.run([ninja[1], "-C", str(build), *arguments], capture_output=True, text=True, errors="replace")


def read_headers(build):
    """What the compiler read for each test, as ninja noted it."""
    result = run_ninja(build, "-t", "deps")
    listed = result.stdout if result is not None else ""
    headers = {}
    for block in re.split(r"\n\s*\n", listed):
        name, _, rest = block.partition(": #deps")
        test = re.search(r"tests\.dir[/\\](\w+\.cpp)\.o", name)
        if test:
            headers[test[1]] = [line.strip() for line in rest.splitlines()[1:]]
    return headers


def find_prints(build, files):
    """A fingerprint for each file of tests, which changes when anything it depends on does. None when that isn't known."""
    libraries = find_libraries()
    headers = read_headers(build)
    shared = [path for folder in SHARED_FOLDERS for path in list_folder(ROOT / folder)]
    shared += [path for path in list_folder(ROOT / "tests") if path.name not in files]
    shared += [ROOT / "CMakeLists.txt", ROOT / "CMakePresets.json", build / "CMakeCache.txt"]
    shared_print = "".join(hash_file(path) for path in shared)
    folders = {name: "".join(hash_file(path) for path in list_folder(ROOT / "libs" / name)) for name in libraries}
    prints = {}
    for file in files:
        if file not in headers:
            prints[file] = None
            continue
        used = set()
        for header in headers[file]:
            path = Path(os.path.normpath(build / header))
            if path.is_relative_to(ROOT / "libs"):
                used |= libraries.get(path.relative_to(ROOT / "libs").parts[0], set())
        parts = [shared_print, hash_file(ROOT / "tests" / file)] + [folders[name] for name in sorted(used)]
        prints[file] = hashlib.sha256("".join(parts).encode()).hexdigest()
    return prints


def run_file(program, file):
    started = time.monotonic()
    command = [str(program), f"-sf=*\\tests\\{file},*/tests/{file}", "-nv"]
    try:
        result = subprocess.run(command, cwd=program.parent, capture_output=True, text=True, errors="replace", timeout=LIMIT_SECONDS)
        output, is_good = result.stdout + result.stderr, result.returncode == 0
    except subprocess.TimeoutExpired:
        output, is_good = f"Stopped after {LIMIT_SECONDS} seconds", False
    counts = re.search(r"test cases:\s*(\d+)", output)
    cases = int(counts[1]) if counts else 0
    return file, is_good and counts is not None, cases, time.monotonic() - started, output


def share_out(files):
    """Gives the groups that can run at once. The files in a group run one after another."""
    turns = [file for file in files if SHARED_PROJECT in (ROOT / "tests" / file).read_text(encoding="utf-8")]
    return ([turns] if turns else []) + [[file] for file in files if file not in turns]


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("build", help="the build folder, such as build/windows-release-vulkan")
    parser.add_argument("--changed", action="store_true", help="leave out tests that nothing changed for since they last passed")
    parser.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) - 2), help="how many files of tests run at once")
    args = parser.parse_args()
    build = Path(args.build).resolve()
    program = build / "bin" / f"tests{EXE}"
    if not (build / "CMakeCache.txt").exists():
        sys.exit(f"{build} isn't a build folder yet. Configure it first.")
    built = run_ninja(build, "tests")
    if built is not None and built.returncode != 0:
        sys.exit(f"The tests didn't build:\n{built.stdout[-4000:]}")
    if not program.exists():
        sys.exit(f"{program} doesn't exist yet. Build it first.")
    files = find_test_files()
    prints = find_prints(build, files)
    notes = build / PASSED_FILE
    try:
        passed = json.loads(notes.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        passed = {}
    wanted = [file for file in files if not args.changed or prints[file] is None or passed.get(file) != prints[file]]
    print(f"Running {len(wanted)} of {len(files)} files of tests, up to {args.jobs} at once", flush=True)

    started = time.monotonic()
    failed, cases, times = [], 0, []
    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
        jobs = [pool.submit(lambda group: [run_file(program, file) for file in group], group) for group in share_out(wanted)]
        for file, is_good, count, seconds, output in (result for job in concurrent.futures.as_completed(jobs) for result in job.result()):
            cases += count
            times.append((seconds, file))
            passed[file] = prints[file] if is_good else None
            if not is_good:
                failed.append(file)
                print(f"\n{file} failed:\n{output}", flush=True)
    notes.write_text(json.dumps(passed, indent=1), encoding="utf-8")
    slowest = ", ".join(f"{file} {seconds:.0f} s" for seconds, file in sorted(times, reverse=True)[:3])
    print(f"{cases} tests in {time.monotonic() - started:.0f} s" + (f", the slowest being {slowest}" if slowest else ""))
    if wanted and cases == 0 and not args.changed:
        sys.exit("No tests were found, which can't be right.")
    print(f"{len(failed)} files failed: {', '.join(failed)}" if failed else "All passed")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
