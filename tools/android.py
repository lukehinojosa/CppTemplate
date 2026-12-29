#!/usr/bin/env python3
"""Gets the Android tools, turns a game's build into an app, and puts it on a phone or headset.

    python tools/android.py --get-tools     offers to download whatever Android pieces are missing
    python tools/android.py --check         only reports which are missing
    python tools/android.py run <game.apk>  installs it on the connected device, starts it and shows its log
    python tools/android.py resume <game.apk>  leaves the game and comes back a few times, and reports any crash
    python tools/android.py link --game <game> --door <file>  what the editor runs to reach a game on the device
    python tools/android.py unlock          opens a window to draw a Quest's unlock pattern in

The android preset's build runs "package" itself, which makes <game>.apk beside the game's library. Android Studio
isn't needed: the app is put together from Google's command-line tools and a JDK, which this looks for in the usual
places, including those Android Studio and Visual Studio use.
"""
import argparse
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time
import urllib.request
import zipfile
from pathlib import Path
from xml.sax.saxutils import escape

import make_icon

ROOT = Path(__file__).resolve().parent.parent
OWN_SDK = ROOT / ".cpm-cache" / "android-sdk"  # Where downloads go; ignored by git
HOST = "windows" if sys.platform == "win32" else "macosx" if sys.platform == "darwin" else "linux"
EXE = ".exe" if HOST == "windows" else ""
BAT = ".bat" if HOST == "windows" else ""

MIN_SDK = 26  # Android 8
TARGET_SDK = 35
MIN_NDK = 27  # Older ones lack parts of C++20 that the code uses
MIN_BUILD_TOOLS = 34
MIN_JAVA = 17
ACTIVITY = "org.cpptemplate.GameActivity"
SECONDS_TO_START = 6
SECONDS_AWAY = 5
SECONDS_TO_UNLOCK = 3
LOG_LINES = 50
QUEST_DOTS = [(0, 1), (0, 2), (0, 3), (1, 0), (1, 4), (2, 1), (2, 2), (2, 3)]  # Rows and columns of its unlock pattern
REPOSITORY = "https://dl.google.com/android/repository/"
LICENSE = "https://developer.android.com/studio/terms"

# What gets downloaded when a piece is missing: its folder in the SDK, then its file, size and SHA-1 for each system
PIECES = {
    "NDK": ("ndk/28.2.13676358", {
        "windows": ("android-ndk-r28c-windows.zip", 748118221, "086bba43ff2f5eb0e387b15c8278bb4e0d89ba1d"),
        "linux": ("android-ndk-r28c-linux.zip", 722261334, "a7b54a5de87fecd125a17d54f73c446199e72a64"),
        "macosx": ("android-ndk-r28c-darwin.zip", 952495160, "fc20a6bf15a30fb3428c9b60a7308793a362dc6d"),
    }),
    "build tools": ("build-tools/35.0.0", {
        "windows": ("build-tools_r35_windows.zip", 59878107, "af059bb67cf7786f45ee0db85e2d24985df1b4b6"),
        "linux": ("build-tools_r35_linux.zip", 61958799, "2cfaa0bbb2336e9ec18ed3ecea84fa2e2af607bc"),
        "macosx": ("build-tools_r35_macosx.zip", 76857898, "93ab8ce91230e067b5add4bfa79919c52b27f072"),
    }),
    "Android 15 platform": ("platforms/android-35", {
        "any": ("platform-35_r02.zip", 64273788, "0bb560a90a7a2cbd0dd8348224d518b638fe7949"),
    }),
    "platform tools": ("platform-tools", {
        "windows": ("platform-tools_r37.0.3-win.zip", 8188601, "7fea85bc18d0480bc81d3603952d666f49496e5a"),
        "linux": ("platform-tools_r37.0.3-linux.zip", 9571024, "e1579b288a7ae4e9bc28dedec6a154d78b3c04ed"),
        "macosx": ("platform-tools_r37.0.3-darwin.zip", 16597626, "d48920e2650321710b4d15d3acd9e277d59cd55b"),
    }),
}


def sdk_folders():
    """Every place an Android SDK might be, this project's own first."""
    found = [OWN_SDK]
    for name in ("ANDROID_HOME", "ANDROID_SDK_ROOT"):
        if os.environ.get(name):
            found.append(Path(os.environ[name]))
    home = Path.home()
    found += [Path(os.environ.get("LOCALAPPDATA", home)) / "Android" / "Sdk", home / "Android" / "Sdk", home / "Library" / "Android" / "sdk"]
    if HOST == "windows":
        found.append(Path(os.environ.get("ProgramFiles(x86)", "C:/Program Files (x86)")) / "Android" / "android-sdk")
    return [folder for folder in found if folder.is_dir()]


def number_in(text):
    match = re.search(r"\d+", text)
    return int(match[0]) if match else 0


def revision_of(folder):
    """The version an SDK piece says it is, as numbers to compare, or () when it doesn't say."""
    try:
        text = (folder / "source.properties").read_text(encoding="utf8", errors="replace")
    except OSError:
        return ()
    match = re.search(r"Pkg\.Revision\s*=\s*([\d.]+)", text)
    return tuple(int(part) for part in match[1].split(".") if part) if match else ()


def newest(candidates, minimum):
    """The highest version of a piece among the candidates, if one is at least the minimum."""
    usable = [(revision_of(folder), folder) for folder in candidates if revision_of(folder)[:1] >= (minimum,)]
    return max(usable)[1] if usable else None


def find_ndk():
    candidates = [Path(os.environ["ANDROID_NDK_HOME"])] if os.environ.get("ANDROID_NDK_HOME") else []
    for sdk in sdk_folders():
        candidates += sorted((sdk / "ndk").glob("*")) + [sdk / "ndk-bundle"]
    if HOST == "windows":
        candidates += sorted((Path(os.environ.get("ProgramFiles(x86)", "C:/Program Files (x86)")) / "Android" / "AndroidNDK").glob("*"))
    return newest([folder for folder in candidates if (folder / "build" / "cmake" / "android.toolchain.cmake").exists()], MIN_NDK)


def find_build_tools():
    candidates = [folder for sdk in sdk_folders() for folder in (sdk / "build-tools").glob("*")]
    return newest([folder for folder in candidates if (folder / f"aapt2{EXE}").exists() and (folder / f"d8{BAT}").exists()], MIN_BUILD_TOOLS)


def find_platform():
    jars = [folder / "android.jar" for sdk in sdk_folders() for folder in (sdk / "platforms").glob("android-*")]
    usable = [(number_in(jar.parent.name), jar) for jar in jars if jar.exists() and number_in(jar.parent.name) >= TARGET_SDK]
    return max(usable)[1] if usable else None


def find_adb():
    return next((sdk / "platform-tools" / f"adb{EXE}" for sdk in sdk_folders() if (sdk / "platform-tools" / f"adb{EXE}").exists()), None)


def java_version(jdk):
    javac = jdk / "bin" / f"javac{EXE}"
    if not javac.exists():
        return 0
    try:
        result = subprocess.run([str(javac), "-version"], capture_output=True, text=True, timeout=30)
    except (OSError, subprocess.SubprocessError):
        return 0
    match = re.search(r"javac (\d+)", result.stdout + result.stderr)
    return int(match[1]) if match else 0


def find_java():
    """A JDK new enough for Google's tools: the one JAVA_HOME names, then any on PATH, then the usual folders."""
    candidates = [Path(os.environ["JAVA_HOME"])] if os.environ.get("JAVA_HOME") else []
    if shutil.which("javac"):
        candidates.append(Path(shutil.which("javac")).resolve().parent.parent)
    if HOST == "windows":
        programs = [Path(os.environ.get(name, "")) for name in ("ProgramFiles", "ProgramFiles(x86)") if os.environ.get(name)]
        for folder in programs:
            for pattern in ("Android/Android Studio/jbr", "Android/openjdk/jdk-*", "Eclipse Adoptium/jdk-*", "Microsoft/jdk-*", "Java/jdk-*"):
                candidates += sorted(folder.glob(pattern), reverse=True)
    else:
        candidates += sorted(Path("/usr/lib/jvm").glob("*"), reverse=True) + [Path("/opt/android-studio/jbr")]
    return next((jdk for jdk in candidates if java_version(jdk) >= MIN_JAVA), None)


def missing_pieces():
    found = {"NDK": find_ndk(), "build tools": find_build_tools(), "Android 15 platform": find_platform(), "platform tools": find_adb()}
    return [name for name, place in found.items() if place is None]


def download(name):
    folder, files = PIECES[name]
    file_name, size, sha1 = files.get(HOST) or files["any"]
    print(f"  Downloading the {name} ({size // 1_000_000} MB)...", flush=True)
    OWN_SDK.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=OWN_SDK, ignore_cleanup_errors=True) as temp:
        archive = Path(temp) / file_name
        digest = hashlib.sha1()
        with urllib.request.urlopen(REPOSITORY + file_name, timeout=60) as response, open(archive, "wb") as out:
            while chunk := response.read(1 << 20):  # Bounded: the download's length
                digest.update(chunk)
                out.write(chunk)
        if digest.hexdigest() != sha1:
            sys.exit(f"{file_name} isn't the file this script expects, so it wasn't used")
        print("  Unpacking it...", flush=True)
        unpacked = Path(temp) / "u"
        if HOST == "windows":
            with zipfile.ZipFile(archive) as files_in:
                files_in.extractall(unpacked)
        else:
            # Python's own unzipping would lose the programs' permissions and links
            subprocess.run(["unzip", "-q", str(archive), "-d", str(unpacked)], check=True)
        archive.unlink()
        top = [entry for entry in unpacked.iterdir()]
        made = top[0] if len(top) == 1 and top[0].is_dir() else unpacked
        destination = OWN_SDK / folder
        shutil.rmtree(destination, ignore_errors=True)
        destination.parent.mkdir(parents=True, exist_ok=True)
        made.rename(destination)


def offer_tools(check_only):
    """Whether everything an Android build needs is here, after offering to download what isn't."""
    missing = missing_pieces()
    has_java = find_java() is not None
    if not has_java:
        print(f"A JDK {MIN_JAVA} or newer is needed for Android builds and wasn't found.")
        if HOST == "windows":
            print("  winget install Microsoft.OpenJDK.17 installs one.")
    if not missing:
        if has_java:
            print("The Android tools are installed.")
        return has_java
    print("Building for Android needs pieces of Google's Android SDK that aren't here yet. Nothing else needs them.")
    for name in missing:
        file_name, size, _ = PIECES[name][1].get(HOST) or PIECES[name][1]["any"]
        print(f"  The {name}: {file_name}, {size // 1_000_000} MB")
    if check_only:
        return False
    if not sys.stdin.isatty():
        print("Run python tools/android.py --get-tools in a terminal to get them.")
        return False
    print(f"Downloading them means accepting the Android SDK licence: {LICENSE}")
    try:
        answer = input(f"Download them from Google into {OWN_SDK.relative_to(ROOT).as_posix()}? (Y/n) ").strip().lower()
    except EOFError:
        answer = "n"
    if answer not in ("", "y", "yes"):
        print("Nothing was downloaded.")
        return False
    for name in missing:
        download(name)
    print("The Android tools are installed." if has_java else "The Android SDK pieces are installed; a JDK is still needed.")
    return has_java


def run(*command, env=None):
    result = subprocess.run([str(part) for part in command], capture_output=True, text=True, encoding="utf8", errors="replace", env=env)
    if result.returncode != 0:
        sys.exit(f"{Path(str(command[0])).name} failed:\n{result.stdout}{result.stderr}")
    return result.stdout


def java_env(jdk):
    env = dict(os.environ, JAVA_HOME=str(jdk))
    env["PATH"] = str(jdk / "bin") + os.pathsep + env.get("PATH", "")
    return env


def make_dex(java_folders, jar, tools, env, work):
    """Compiles the Java side, unless nothing in it has changed since last time."""
    sources = sorted(path for folder in java_folders for path in Path(folder).rglob("*.java"))
    stamp = hashlib.sha256("".join(f"{path}{path.stat().st_mtime_ns}" for path in sources).encode()).hexdigest()
    dex = work / "dex" / "classes.dex"
    stamp_file = work / "dex.stamp"
    if dex.exists() and stamp_file.exists() and stamp_file.read_text() == stamp:
        return dex
    classes = work / "classes"
    shutil.rmtree(classes, ignore_errors=True)
    shutil.rmtree(dex.parent, ignore_errors=True)
    dex.parent.mkdir(parents=True)
    javac = Path(env["JAVA_HOME"]) / "bin" / f"javac{EXE}"
    run(javac, "-encoding", "UTF-8", "--release", "11", "-nowarn", "-Xlint:none", "-classpath", jar, "-d", classes, *sources, env=env)
    class_files = sorted(classes.rglob("*.class"))
    run(tools / f"d8{BAT}", "--release", "--min-api", MIN_SDK, "--lib", jar, "--output", dex.parent, *class_files, env=env)
    stamp_file.write_text(stamp)
    return dex


def debug_key(env):
    """The usual debug key Android's own tools make, so an app built here can replace one built in Android Studio."""
    keystore = Path.home() / ".android" / "debug.keystore"
    if not keystore.exists():
        keystore.parent.mkdir(parents=True, exist_ok=True)
        # Apps are signed side by side, so none may see it half written
        making = keystore.with_name(f"making_{os.getpid()}.keystore")
        keytool = Path(env["JAVA_HOME"]) / "bin" / f"keytool{EXE}"
        run(keytool, "-genkeypair", "-keystore", making, "-storepass", "android", "-alias", "androiddebugkey", "-keypass", "android",
            "-keyalg", "RSA", "-keysize", "2048", "-validity", "10000", "-dname", "CN=Android Debug,O=Android,C=US", env=env)
        if keystore.exists(): # Another was quicker, and all are to have the same
            making.unlink()
        else:
            making.replace(keystore)
    return keystore


# What a device needs to have, or stores don't offer it the app
OPENGL_ES = """    <uses-feature android:glEsVersion="0x00030000" android:required="true" />
"""
VULKAN = """    <uses-feature android:name="android.hardware.vulkan.version" android:version="{version}" android:required="true" />
"""
NEEDS = {"opengl": OPENGL_ES, "sdl3": VULKAN.format(version="0x400000"), "vulkan": VULKAN.format(version="0x401000")}

# A headset starts an app with these in VR, rather than in a window; phones ignore them
VR_FEATURES = """    <uses-feature android:name="android.hardware.vr.headtracking" android:required="false" android:version="1" />
"""
VR_CATEGORIES = """                <category android:name="com.oculus.intent.category.VR" />
                <category android:name="org.khronos.openxr.intent.category.IMMERSIVE_HMD" />
"""


# A headset that isn't named here may run the app as it would one made for the first Quest
VR_DEVICES = """        <meta-data android:name="com.oculus.supportedDevices" android:value="quest2|questpro|quest3|quest3s" />
"""
# The engine leaves most of the processor unused, so the headset may give some of its power to the graphics
VR_SPEED = """        <meta-data android:name="com.oculus.trade_cpu_for_gpu_amount" android:value="1" />
"""
# In VR the window only holds the menus, so it's kept at the game's window size rather than the whole headset's
VR_SIZE = """            <meta-data android:name="org.cpptemplate.vr_size" android:value="{width}x{height}" />
"""


ICON = """        android:icon="@mipmap/icon"
"""
ICON_SIZE = 192


def version_code(version):
    """A number that goes up with the version, as updates need: 10203 for 1.2.3."""
    parts = ([int(part) for part in re.findall(r"\d+", version)] + [0, 0, 0])[:3]
    return max(parts[0] * 10000 + parts[1] * 100 + parts[2], 1)


def read_settings(settings):
    """The "key: value" pairs one level into each section of a game's settings file, by (section, key)."""
    found = {}
    if not settings.exists():
        return found
    section = ""
    for line in settings.read_text(encoding="utf8", errors="replace").splitlines():
        if re.match(r"\S", line):
            section = line.split(":")[0].strip()
            continue
        pair = re.match(r"\s+(\w+):\s*([^#\s]+)", line)
        if pair:
            found[(section, pair.group(1))] = pair.group(2)
    return found


def make_package(args):
    tools, jar, jdk = find_build_tools(), find_platform(), find_java()
    if tools is None or jar is None or jdk is None:
        sys.exit("Some Android tools are missing. Run python tools/android.py --get-tools, or install.bat on Windows.")
    env = java_env(jdk)
    out = Path(args.out)
    work = out.parent / f"{out.stem}_apk"
    work.mkdir(parents=True, exist_ok=True)
    dex = make_dex(args.java, jar, tools, env, work)

    assets = Path(args.assets)
    assets.mkdir(parents=True, exist_ok=True)
    for original in [*assets.rglob("*.blend"), *assets.rglob("*.blend[0-9]*"), *assets.rglob("*.fbx")]:
        original.unlink()  # From this copy only, as games read what was prepared from them
    configs = [assets / "game" / "config" / name for name in (f"{out.stem}.yaml", "game.yaml")]
    settings = read_settings(next((config for config in configs if config.exists()), configs[-1]))
    # SDL can't draw in a headset yet, so those games get a window there
    is_vr = settings.get(("vr", "enabled")) == "true" and args.graphics != "sdl3"
    size = VR_SIZE.format(width=settings.get(("window", "width"), "1280"), height=settings.get(("window", "height"), "720"))
    template = Path(args.manifest).read_text(encoding="utf8")
    manifest = work / "AndroidManifest.xml"
    filled = template.replace("@PACKAGE@", args.package).replace("@LABEL@", escape(args.label, {'"': "&quot;"}))
    has_icon = args.icon is not None and Path(args.icon).exists()
    filled = filled.replace("@ICON@", ICON if has_icon else "")
    filled = filled.replace("@GRAPHICS@", NEEDS[args.graphics])
    filled = filled.replace("@VR_FEATURES@", VR_FEATURES if is_vr else "").replace("@VR_CATEGORIES@", VR_CATEGORIES if is_vr else "")
    filled = filled.replace("@VR_SIZE@", size if is_vr else "").replace("@VR_DEVICES@", VR_DEVICES + VR_SPEED if is_vr else "")
    manifest.write_text(filled, encoding="utf8")
    pictures = []
    if has_icon:
        picture = work / "res" / "mipmap-xxxhdpi" / "icon.png"
        make_icon.write_scaled(args.icon, ICON_SIZE, picture)
        pictures = [work / "pictures.zip"]
        run(tools / f"aapt2{EXE}", "compile", "--dir", work / "res", "-o", pictures[0])
    unaligned = work / "unaligned.apk"
    run(tools / f"aapt2{EXE}", "link", "-o", unaligned, "--manifest", manifest, "-I", jar, "-A", assets,
        "--min-sdk-version", MIN_SDK, "--target-sdk-version", TARGET_SDK, "--version-code", str(version_code(args.version)), "--version-name", args.version, *pictures)

    library = work / "libmain.so"
    run(args.strip, "--strip-unneeded", "-o", library, args.library)  # The build keeps the unstripped one for debugging
    with zipfile.ZipFile(unaligned, "a", zipfile.ZIP_DEFLATED) as apk:
        apk.write(dex, "classes.dex")
        apk.write(library, f"lib/{args.abi}/libmain.so")
    aligned = work / "aligned.apk"
    run(tools / f"zipalign{EXE}", "-f", "4", unaligned, aligned)
    keystore = debug_key(env)
    run(tools / f"apksigner{BAT}", "sign", "--ks", keystore, "--ks-pass", "pass:android", "--ks-key-alias", "androiddebugkey",
        "--key-pass", "pass:android", "--out", out, aligned, env=env)
    print(f"Made {out.name}" + (", which starts in VR on a headset" if is_vr else ""))


def connected_devices(adb):
    lines = run(adb, "devices").splitlines()[1:]
    return [line.split()[0] for line in lines if line.strip().endswith("\tdevice")]


def is_locked(adb):
    return "mDreamingLockscreen=true" in run(adb, "shell", "dumpsys", "window")


def find_process(adb, package):
    return subprocess.run([str(adb), "shell", "pidof", package], capture_output=True, text=True).stdout.strip()


def find_device():
    """Gives adb, or stops when nothing is plugged in."""
    adb = find_adb()
    if adb is None:
        sys.exit("Some Android tools are missing. Run python tools/android.py --get-tools, or install.bat on Windows.")
    if not connected_devices(adb):
        sys.exit("No phone or headset is connected. Turn on developer mode and USB debugging on it, plug it in, and accept "
                 "the question it asks about this computer.")
    return adb


def find_pattern_dots(adb):
    """Where each dot of a Quest's unlock pattern is on its lock screen, by row and column."""
    screen = run(adb, "exec-out", "uiautomator", "dump", "/dev/tty")
    view = re.search(r'<node[^>]*id/vr_lockpattern_view"[^>]*bounds="\[(\d+),(\d+)\]\[(\d+),(\d+)\]"', screen)
    if view is None:
        sys.exit("There's no Quest unlock pattern on the device's screen, so unlock it by hand. PINs and phones don't work here.")
    left, top, right, bottom = (int(number) for number in view.groups())
    # From the layout in the headset's own lock screen: it's 200 units high, with a border, and the end dots are further in
    scale = (bottom - top) / 200
    side, edge = int(6 * scale + 0.5), int(10 * scale + 0.5)
    width, height = (right - left - 2 * side) / 5, (bottom - top - 2 * edge) / 3
    inwards = {0: 0.4, 4: -0.4}
    return {(row, column): (round(left + side + width * (column + 0.5 + inwards.get(column, 0))), round(top + edge + height * (row + 0.5)))
            for row, column in QUEST_DOTS}


def draw_pattern(adb, places):
    """Draws the pattern on the lock screen, once. Says whether that unlocked it."""
    moves = [("DOWN", places[0])] + [("MOVE", place) for place in places] + [("UP", places[-1])]
    commands = "".join(f"input touchscreen -d 0 motionevent {kind} {x} {y} </dev/null\n" for kind, (x, y) in moves)
    # Sent this way rather than as arguments, which other programs on this computer could see
    subprocess.run([str(adb), "shell"], input=commands.encode(), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    time.sleep(SECONDS_TO_UNLOCK)
    return not is_locked(adb)


def unlock():
    """Asks a person for the pattern each time: it's never saved, or taken from a file or an environment variable."""
    try:
        from unlock_window import UnlockWindow
    except ImportError:
        sys.exit("Python's tkinter is missing, which draws the window. On Linux it's the python3-tk package.")
    adb = find_device()
    if not is_locked(adb):
        print("The device isn't locked.")
        return
    run(adb, "shell", "input", "keyevent", "KEYCODE_WAKEUP")
    time.sleep(1)
    dots = find_pattern_dots(adb)
    if not UnlockWindow(dots, lambda pattern: draw_pattern(adb, [dots[dot] for dot in pattern])).show():
        sys.exit("The device is still locked.")
    print("Unlocked.")


def install(adb, apk):
    """Puts an app on the device. Gives its ID."""
    tools = find_build_tools()
    if tools is None:
        sys.exit("Some Android tools are missing. Run python tools/android.py --get-tools, or install.bat on Windows.")
    apk = Path(apk)
    if not apk.exists():
        sys.exit(f"{apk} doesn't exist yet. Build with the android-vulkan or android-opengl preset first.")
    package = re.search(r"\S+", run(tools / f"aapt2{EXE}", "dump", "packagename", apk))[0]
    print(f"Installing {apk.name}...", flush=True)
    result = subprocess.run([str(adb), "install", "-r", str(apk)], capture_output=True, text=True, errors="replace")
    if result.returncode != 0:
        hint = " It was signed by another computer, so uninstall it from the device first." if "UPDATE_INCOMPATIBLE" in result.stdout + result.stderr else ""
        sys.exit(f"Installing failed:{hint}\n{result.stdout}{result.stderr}")
    return package


def start(adb, package):
    run(adb, "shell", "am", "start", "-n", f"{package}/{ACTIVITY}")


def find_unlocked_device():
    adb = find_device()
    if is_locked(adb):
        sys.exit("The device is locked, and a headset starts nothing while it is. Unlock it, or run python tools/android.py unlock.")
    return adb


def find_game(adb, game):
    """The installed app that a target of the build was made into, whatever its ID starts with."""
    lines = run(adb, "shell", "pm", "list", "packages").splitlines()
    packages = [line.removeprefix("package:").strip() for line in lines if line.strip().endswith("." + game)]
    if not packages:
        sys.exit(f"{game} isn't installed on the device. Build it with the android-vulkan or android-opengl preset, then run "
                 f"python tools/android.py run on its .apk.")
    return packages[0]


def door_folder(package):
    return f"/sdcard/Android/data/{package}/files"  # What Android's getExternalFilesDir() gives the game


def link(args):
    """Lets a game on the device reach a port of this computer, and tells it so, starting it if it isn't running."""
    adb = find_device()
    package = find_game(adb, args.game)
    door = Path(args.door)
    asked = json.loads(door.read_text(encoding="utf8"))
    port = run(adb, "reverse", "tcp:0", f"tcp:{asked['port']}").strip()
    if not port.isdigit():
        sys.exit("The device's software is too old to reach this computer over its cable.")
    door.write_text(json.dumps({**asked, "device": f"tcp:{port}"}), encoding="utf8")  # For unlink()
    with tempfile.TemporaryDirectory() as folder:
        told = Path(folder) / door.name
        told.write_text(json.dumps({"port": int(port), "key": asked["key"]}), encoding="utf8")
        run(adb, "shell", "mkdir", "-p", door_folder(package))
        run(adb, "push", told, f"{door_folder(package)}/{door.name}")
    if find_process(adb, package):
        print(f"{args.game} is running on the device")
        return
    if is_locked(adb):
        sys.exit("The device is locked, and a headset starts nothing while it is, so unlock it first.")
    start(adb, package)
    print(f"Started {args.game} on the device")


def unlink(args):
    """Takes back what link() did. The device may have gone meanwhile, and then so has most of that."""
    door = Path(args.door)
    device = json.loads(door.read_text(encoding="utf8")).get("device") if door.exists() else None
    door.unlink(missing_ok=True)
    adb = find_adb()
    if device and adb is not None and connected_devices(adb):
        subprocess.run([str(adb), "reverse", "--remove", device], capture_output=True)
        subprocess.run([str(adb), "shell", "rm", "-f", f"{door_folder(find_game(adb, args.game))}/{door.name}"], capture_output=True)


def run_on_device(args):
    adb = find_unlocked_device()
    package = install(adb, args.apk)
    run(adb, "logcat", "-c")
    start(adb, package)
    if args.no_log:
        return
    print("Started. Its log follows; Ctrl+C stops showing it, and the game keeps running.", flush=True)
    time.sleep(1)  # The new process needs a moment before logcat can follow it by its id
    pid = find_process(adb, package)
    follow = ["--pid", pid] if pid else ["SDL:V", "SDL/APP:V", "AndroidRuntime:E", "DEBUG:V", "*:S"]
    try:
        subprocess.run([str(adb), "logcat", "-v", "brief", *follow])
    except KeyboardInterrupt:
        pass


def test_resuming(args):
    adb = find_unlocked_device()
    package = install(adb, args.apk)
    cover = install(adb, args.cover) if args.cover else None
    if cover == package:
        sys.exit("--cover needs a different game, as the same one only replaces it.")
    run(adb, "logcat", "-c")
    start(adb, package)
    time.sleep(SECONDS_TO_START)
    process = find_process(adb, package)
    if not process:
        sys.exit("The game didn't start, or ended by itself. python tools/android.py run shows its log.")
    for time_away in range(1, args.times + 1):
        # Never the sleep key, as that locks the device
        if cover:
            start(adb, cover)
        else:
            run(adb, "shell", "input", "keyevent", "KEYCODE_HOME")
        time.sleep(SECONDS_AWAY)
        if is_locked(adb):
            sys.exit("The device locked itself, so the test stopped. Unlock it, then run this again.")
        start(adb, package)
        time.sleep(SECONDS_TO_START)
        if find_process(adb, package) != process:
            print(f"The game ended when left or come back to, on try {time_away}. Android's reason for it, then the log:")
            ended = run(adb, "shell", "dumpsys", "activity", "exit-info", package)
            print(next((line.strip() for line in ended.splitlines() if "reason=" in line), "Android gives none"))
            log = run(adb, "logcat", "-d", "-v", "brief", "-b", "main,crash", "SDL:V", "SDL/APP:W", "SDL/GPU:W", "libc:F", "DEBUG:V", "AndroidRuntime:E", "*:S")
            print("\n".join(log.splitlines()[-LOG_LINES:]))
            sys.exit(1)
        log = run(adb, "logcat", "-d", "--pid", process, "SDL:V", "*:S")
        if min(log.count("surfaceDestroyed()"), log.count("surfaceCreated()") - 1) < time_away:
            sys.exit(f"The device never hid the game or never showed it again, on try {time_away}, so this tested nothing. "
                     "On a Quest, Home leaves windows showing: add --cover with another game built for VR.")
        print(f"Left and came back, {time_away} of {args.times}", flush=True)
    if cover:
        run(adb, "shell", "am", "force-stop", cover)
    print("No crash. Look at the device too, as this can't tell whether the picture is right.")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--get-tools", action="store_true", help="offer to download the missing Android tools")
    parser.add_argument("--check", action="store_true", help="only report which Android tools are missing")
    commands = parser.add_subparsers(dest="command")
    package = commands.add_parser("package", help="what the build runs to make an app")
    package.add_argument("--library", required=True)
    package.add_argument("--java", action="append", required=True)
    package.add_argument("--manifest", required=True)
    package.add_argument("--assets", required=True)
    package.add_argument("--package", required=True)
    package.add_argument("--label", required=True)
    package.add_argument("--version", default="1.0")
    package.add_argument("--icon")
    package.add_argument("--abi", required=True)
    package.add_argument("--strip", required=True)
    package.add_argument("--graphics", choices=tuple(NEEDS), default="opengl", help="the last two are for Vulkan")
    package.add_argument("--out", required=True)
    install = commands.add_parser("run", help="install an app on the connected device and start it")
    install.add_argument("apk")
    install.add_argument("--no-log", action="store_true", help="don't show its log afterwards")
    for name, what in (("link", "let a game on the device reach the editor, which runs this itself"), ("unlink", "take that back")):
        linking = commands.add_parser(name, help=what)
        linking.add_argument("--game", required=True, help="its target in the build, such as yard")
        linking.add_argument("--door", required=True, help="the file that says where the editor listens")
    resume = commands.add_parser("resume", help="install an app, then leave it and come back a few times to see if it crashes")
    resume.add_argument("apk")
    resume.add_argument("--times", type=int, default=3)
    resume.add_argument("--cover", metavar="APK", help="another game, built for VR, to hide this one with on a Quest, where Home doesn't")
    commands.add_parser("unlock", help="open a window to draw a Quest's unlock pattern in")
    args = parser.parse_args()
    if args.command == "package":
        make_package(args)
    elif args.command == "run":
        run_on_device(args)
    elif args.command == "resume":
        test_resuming(args)
    elif args.command == "link":
        link(args)
    elif args.command == "unlink":
        unlink(args)
    elif args.command == "unlock":
        unlock()
    elif args.check or args.get_tools:
        is_ready = offer_tools(args.check)
        sys.exit(0 if is_ready or args.get_tools else 1)
    else:
        parser.print_help()


if __name__ == "__main__":
    main()
