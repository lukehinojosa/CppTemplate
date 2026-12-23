"""Runs clang-tidy over our own code, the second half of rule 10 in CODING_STANDARD.md.

    python tools/run_clang_tidy.py build/windows-release-vulkan [--clang-tidy <path>] [folders, such as libs/net]

The build folder must have been configured first. Findings inside other people's code are left out.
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

ROOT = Path(__file__).resolve().parent.parent
OURS = re.compile(r"(libs/(?!vendor/)|app/|examples/|server/|tools/)")
# What makes a compiler use precompiled headers, which clang-tidy can't read when another compiler made them
PRECOMPILED = re.compile(r'\s(?:[/-](?:Yu|Fp|FI)|-include\s+|-include-pch\s+|-Xclang\s+-include-pch\s+-Xclang\s+)"?[^\s"]*cmake_pch[^\s"]*"?|\s-Winvalid-pch')
FINDING = re.compile(r"(.+?):(\d+):\d+: (?:warning|error): (.*)")


def relative(path):
    try:
        return Path(path).resolve().relative_to(ROOT).as_posix()
    except ValueError:
        return ""


def write_plain_commands(commands, folder):
    plain = [{**command, "command": PRECOMPILED.sub("", command["command"])} for command in commands]
    (Path(folder) / "compile_commands.json").write_text(json.dumps(plain), encoding="utf8")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("build")
    parser.add_argument("folders", nargs="*")
    parser.add_argument("--clang-tidy", default="clang-tidy")
    arguments = parser.parse_args()
    tool = shutil.which(arguments.clang_tidy)
    if tool is None:
        print("clang-tidy wasn't found; give its path with --clang-tidy")
        return 2

    build = (ROOT / arguments.build).resolve()
    commands = json.loads((build / "compile_commands.json").read_text(encoding="utf8"))
    folders = tuple(folder.rstrip("/") + "/" for folder in arguments.folders)
    files = {relative(command["file"]) for command in commands}
    files = sorted(f for f in files if f.endswith(".cpp") and OURS.match(f) and (not folders or f.startswith(folders)))
    if not files:
        print("Nothing to check")
        return 2

    def check(path, folder):
        result = subprocess.run([tool, "-p", folder, "--quiet", str(ROOT / path)], cwd=ROOT, capture_output=True, text=True,
                                encoding="utf8", errors="replace")
        found = set()
        for line in result.stdout.splitlines():
            match = FINDING.match(line)
            if match and OURS.match(relative(match[1])):
                found.add((relative(match[1]), int(match[2]), match[3].replace(",-warnings-as-errors", "")))
        # Failing without a finding means it didn't run properly, unless the finding was in other people's code
        if result.returncode != 0 and not FINDING.search(result.stdout):
            found.add((path, 0, "clang-tidy failed: " + result.stderr.strip()[-500:]))
        return found

    problems = set()
    with tempfile.TemporaryDirectory() as folder, ThreadPoolExecutor(os.cpu_count()) as pool:
        write_plain_commands(commands, folder)
        for found in pool.map(lambda path: check(path, folder), files):
            problems |= found
    for path, line, what in sorted(problems):
        print(f"{path}:{line}: {what}")
    print(f"{len(problems)} problems in {len(files)} files")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
