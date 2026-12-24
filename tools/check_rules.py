#!/usr/bin/env python3
"""Checks our C++ against CODING_STANDARD.md. Run from anywhere: python tools/check_rules.py [--list] [folder ...]

Exits with 1 when a rule is broken. Exceptions, each with its reason, are in tools/rule_exceptions.txt.
It also reports shaders whose HLSL changed without tools/build_shaders.py being run.
Recursion, shadowing and the rest of rule 10 are checked by the compiler and clang-tidy.
"""
import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

from build_shaders import find_outdated

ROOT = Path(__file__).resolve().parent.parent
MAX_FUNCTION_LINES = 60
MIN_COUNTED_LINES = 10  # A function's lines, braces included, before it counts toward the assertion average
MIN_ASSERTS = 2.0
NOT_OURS = ("libs/vendor/", "tests/")
NO_RAYLIB = ("app/", "examples/", "libs/editor/", "libs/engine/include/", "libs/video/")
RAYLIB = re.compile(r"(raylib|raymath|rlgl|rlImGui|engine/RaylibTypes)\.h$")
KEYWORDS = {"if", "for", "while", "switch", "catch", "return", "sizeof", "do", "else", "noexcept", "alignas", "decltype"}


def blank(text):
    """Replaces comments and strings with spaces, so later searches only see code."""
    pattern = r'R"(\w*)\(.*?\)\1"|"(?:\\.|[^"\\\n])*"|(?<![0-9a-fA-F])\'(?:\\.|[^\'\\\n])+\'|//[^\n]*|/\*.*?\*/'
    return re.sub(pattern, lambda m: re.sub(r"[^\n]", " ", m[0]), text, flags=re.S)


def find_functions(code):
    """Yields (name, start, end) for every function body that isn't a lambda, as offsets of its braces."""
    stack = []
    for match in re.finditer(r"[{}]", code):
        if match[0] == "}":
            if stack:
                name, start = stack.pop()
                if name and not any(outer for outer, _ in stack):
                    yield name, start, match.start()
            continue
        head = re.split(r"[;{}]", code[max(0, match.start() - 1500):match.start()])
        head = re.sub(r"^\s*#.*$", "", head[-1], flags=re.M)
        head = re.sub(r"^\s*(public|private|protected)\s*:", "", head).strip()
        found = re.search(r"([\w:~]+|operator\s*\S+?)\s*\(", head)
        is_function = bool(found) and found[1] not in KEYWORDS and head.count("(") == head.count(")") \
            and not re.match(r"(namespace|class|struct|enum|union|extern)\b", head) \
            and not re.search(r"=[^=]*$", head.split("(")[0]) and not re.match(r"(if|for|while|switch|catch|else|do|try)\b", head)
        stack.append((found[1] if is_function else None, match.start()))


def line_of(code, offset):
    return code.count("\n", 0, offset) + 1


def check_patterns(path, raw, code, report):
    simple = [
        ("1", r"\bgoto\b|\bsetjmp\b|\blongjmp\b", "goto or longjmp"),
        ("1", r"for\s*\(\s*;[^;]*;\s*\)|while\s*\(\s*(true|1)\s*\)", "endless loop"),
        ("2", r"(?<!operator )\bnew\b(?!\s*\()|\b(malloc|calloc|realloc)\s*\(", "allocates by hand"),
        ("6", r"\bthrow\b(?!\s*\(\s*\))", "throws"),
        ("6", r"\btry\b|\bcatch\s*\(", "handles an exception"),
        ("6", r"\bdynamic_cast\b|\btypeid\b", "uses RTTI"),
        ("6", r"#\s*include\s*<(iostream|sstream|fstream|iomanip|ostream|istream)>", "uses streams"),
        ("7", r"\[\s*[&=]\s*[\],]", "lambda captures everything"),
        ("7", r"\(\s*\*\s*\w*\s*\)\s*\(", "raw function pointer"),
        ("9", r"#\s*define\s+\w+\([^)]*\.\.\.|#\s*define[^\n]*##", "complicated macro"),
        ("9", r"#\s*(if|ifdef|ifndef|elif)\b(?![^\n]*_H(_|\b))", "conditional compilation"),
    ]
    for rule, pattern, what in simple:
        for match in re.finditer(pattern, code):
            report(rule, path, line_of(code, match.start()), what)
    lines = raw.split("\n")
    for match in re.finditer(r"\bwhile\s*\(|\bdo\b\s*\{", code):
        line = line_of(code, match.start())
        before = code[:match.start()].rstrip()
        ends_do = before.endswith("}") and re.search(r"\bdo\s*$", code[:matching_open(code, len(before) - 1)])
        if not ends_do and "Bounded:" not in "\n".join(lines[max(0, line - 3):line]):
            report("1", path, line, "loop without a 'Bounded:' comment saying what ends it")
    for match in re.finditer(r"\bauto\b", code):
        statement = re.split(r"[;{}]", code[match.start():match.start() + 400])[0]
        is_lambda = re.match(r"auto&?&?\s+\w+\s*=\s*\[", statement)
        is_iterator = re.search(r"\.(begin|end|rbegin|rend|find|lower_bound|upper_bound|equal_range|erase|insert|emplace)\s*\(|std::(find|find_if|lower_bound|upper_bound)\s*\(", statement)
        is_iterator = is_iterator or re.match(r"auto it\w*\b", statement)
        if not is_lambda and not is_iterator:
            report("8", path, line_of(code, match.start()), "auto hides the type")
    if path.endswith(".h"):
        for match in re.finditer(r"^[ \t]*((?:static |virtual |inline |constexpr |explicit )*)bool [A-Za-z_]\w*\s*\([^;{]*\)[^;{]*[;{]", code, flags=re.M):
            if "override" not in match[0]:
                report("5", path, line_of(code, match.start() + len(match[0]) - len(match[0].lstrip())), "bool result without [[nodiscard]]")


def matching_open(code, close):
    depth = 0
    for offset in range(close, -1, -1):
        depth += {"}": 1, "{": -1}.get(code[offset], 0)
        if depth == 0:
            return offset
    return 0


def includes(path):
    return re.findall(r'^\s*#\s*include\s*["<]([^">]+)[">]', (ROOT / path).read_text(encoding="utf8"), re.M)


def find_raylib(header, seen):
    """The trail of engine headers that ends in raylib, or None."""
    if RAYLIB.match(header):
        return [header]
    path = f"libs/engine/include/{header if header.startswith('engine/') else 'engine/' + header}"
    if header in seen or not (ROOT / path).exists():
        return None
    seen.add(header)
    trails = (find_raylib(inner, seen) for inner in includes(path))
    trail = next((trail for trail in trails if trail), None)
    return [header] + trail if trail else None


def check_raylib(path, report):
    """Games go through the engine, so that raylib can be replaced one day without changing them."""
    for header in includes(path):
        trail = find_raylib(header, set()) if RAYLIB.match(header) or header.startswith("engine/") else None
        if trail:
            report("raylib", path, 1, "uses raylib, which is for the engine alone: " + " -> ".join(trail))


def load_exceptions():
    allowed = {}
    for line in (ROOT / "tools/rule_exceptions.txt").read_text(encoding="utf8").splitlines():
        if line.strip() and not line.startswith("#"):
            rule, path, reason = (part.strip() for part in line.split("|"))
            assert reason, f"No reason given for {rule} in {path}"
            allowed[(rule, path)] = False
    return allowed


def main():
    arguments = sys.argv[1:]
    list_functions = "--list" in arguments
    folders = [a.rstrip("/") + "/" for a in arguments if not a.startswith("--")]
    files = subprocess.run(["git", "ls-files", "-co", "--exclude-standard", "*.cpp", "*.h"], cwd=ROOT, capture_output=True, text=True, check=True).stdout.split()
    allowed = load_exceptions()
    problems = []

    def report(rule, path, line, what):
        if (rule, path) in allowed:
            allowed[(rule, path)] = True
        else:
            problems.append(f"{path}:{line}: rule {rule}: {what}")

    counts = defaultdict(lambda: [0, 0])
    for path in sorted(set(files)):
        if path.startswith(NOT_OURS) or (folders and not path.startswith(tuple(folders))) or not (ROOT / path).exists():
            continue
        raw = (ROOT / path).read_text(encoding="utf8")
        code = blank(raw)
        check_patterns(path, raw, code, report)
        if path.startswith(NO_RAYLIB):
            check_raylib(path, report)
        module = "/".join(path.split("/")[:2])
        for name, start, end in find_functions(code):
            length = line_of(code, end) - line_of(code, start) + 1
            asserts = len(re.findall(r"\b(?:CORE_ASSERT|static_assert)\s*\(", code[start:end]))
            if length > MAX_FUNCTION_LINES:
                report("3", path, line_of(code, start), f"{name} is {length} lines long")
            counts[module][1] += asserts
            if length >= MIN_COUNTED_LINES:
                counts[module][0] += 1
                if list_functions:
                    print(f"{path}:{line_of(code, start)} {name} lines={length} asserts={asserts}")
    for module, (functions, asserts) in sorted(counts.items()):
        average = asserts / functions if functions else MIN_ASSERTS
        print(f"{module}: {functions} counted functions, {asserts} assertions, {average:.2f} on average")
        if average < MIN_ASSERTS:
            problems.append(f"{module}: rule 4: {average:.2f} assertions per function, needs {MIN_ASSERTS:g}")
    if not folders:
        problems += [f"tools/rule_exceptions.txt: {path} no longer needs its exception to rule {rule}" for (rule, path), used in allowed.items() if not used]
        problems += [f"{path}: {what}" for path, what in find_outdated()]
    print("\n".join(problems))
    print(f"{len(problems)} problems")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
