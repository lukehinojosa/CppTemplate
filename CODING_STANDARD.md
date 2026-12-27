# Coding standard

Ten rules for all of our own code, based on NASA's [The Power of 10](https://en.wikipedia.org/wiki/The_Power_of_10:_Rules_for_Developing_Safety-Critical_Code), with parts from EA's EASTL, Orthodox C++ and the Unreal Engine coding standard where the original, written for C, doesn't fit a C++ game. `libs/vendor/` is other people's code and is exempt. `tests/` only has to build without warnings and pass clang-tidy, with a few checks off in `tests/.clang-tidy`.

| Run this | To check |
| --- | --- |
| `python tools/check_rules.py` | The rules below, in seconds |
| `python tools/run_clang_tidy.py build/windows-release-vulkan` | Deeper analysis, in minutes, of all that build is made of. Add folders, such as `libs/net`, for only those. Configure the build first; `--clang-tidy` gives the program's path if it isn't found. |

CI runs both, and a broken rule fails it. Its clang-tidy covers the editor, the tests and every platform's own files, and fails when a new file isn't in any build it looks at. When a rule can't be followed in a file, add a line with the reason to `tools/rule_exceptions.txt`.

## The rules

**1. Simple control flow.** No `goto` and no recursion, including functions that call each other in a circle. Every loop has a limit you can see. A `while` needs a comment starting with `Bounded:` that says what ends it. Trees are walked with a list of what's left to visit.

**2. Allocate while loading.** Make things while loading or changing scenes. A normal frame or physics step allocates nothing: use `core::FixedVector` for short lists, and reserve or keep a member for longer ones. `tests/RulesTests.cpp` checks this for the physics steps.

Two things may allocate when they happen, as they don't happen every step: adding something new to the world, such as a dropped box or a broken piece, and sending or receiving a network message. The GUI also makes small bits of text.

**3. Short functions.** 60 lines at most, so each fits on a screen.

**4. Assertions.** Check what must be true with `CORE_ASSERT`, on average twice for each function. It's on in every build, so conditions must be cheap and change nothing that the game needs. A failed one is logged, gives false, and lets the function back out:

```cpp
if (!CORE_ASSERT(pBody != nullptr) || !CORE_ASSERT(mass > 0))
{
    return;
}
```

An assertion is for mistakes in our own code. Anything from outside, such as files, the network or what a player types, can be wrong without it being our mistake, so check it with a plain `if`.

The average is per folder and counts functions of 10 lines or more. Write checks that could really fail, not filler.

**5. Check results.** A function that can fail gives back a `bool`, a pointer or a `core::Result`, and it's marked `[[nodiscard]]`. Callers check it. To ignore one on purpose, write `(void)` in front and say why in a comment. A function that only fails when it's misused can report that with `CORE_ASSERT` instead.

**6. No exceptions.** Our code never throws. Where a library does, catch it right at that call and turn it into a result. No RTTI and no streams.

**7. Clear callbacks.** Virtual functions and short lambdas are fine. Name what a lambda captures, never `[&]` or `[=]`. Raw function pointers are only for C libraries.

**8. Visible types.** Write the type instead of `auto`, except for lambdas, iterators and templates. Use an `enum class` instead of a bare true or false argument, unless the function only sets that one thing: `playMusic("theme", Playback::ONCE)`, but `setActive(true)`. Mark overrides `override`, and don't shadow variables.

**9. Few macros.** Only simple ones. What differs between platforms goes in a source file for each, picked by CMake, such as `PlatformWeb.cpp` and `PlatformDesktop.cpp`. For small differences use the constants in `core/Platform.h`.

**10. No warnings.** The strictest settings, with warnings as errors, and clang-tidy with no findings.

**Games don't use raylib.** Only the engine's own source files include it, so raylib can be replaced one day without changing the games. Use the engine's calls listed under Helpers. If one is missing, add it to the engine rather than calling raylib. A game that includes raylib doesn't compile, and the checker also keeps it out of the engine's headers.

## Style

- Braces always go on their own lines, even around a single line.
- Comments are one or two lines, saying what isn't obvious. No maths, and no headings made of comments.
- A comment after code sits one space after it, never lined up in columns.
- Members start with `m`, pointers with `p`. A member that points is `mp`. Cyclone keeps its book's names.

## Helpers

| Header | What it's for |
| --- | --- |
| `core/Assert.h` | `CORE_ASSERT` |
| `core/FixedVector.h` | A list of fixed size that never allocates |
| `core/Result.h` | A value, or the reason there isn't one |
| `core/Platform.h` | `IS_WEB`, `IS_WINDOWS` and `HAS_THREADS` |
| `engine/Math.h`, `Color.h`, `Camera.h` | Vectors, rotations, matrices, colours and cameras |
| `engine/Draw2D.h`, `Draw3D.h`, `Transform.h` | Shapes and text, and moving them about |
| `engine/Mesh.h`, `Model.h`, `Shader.h`, `Texture.h` | Shapes, models from files, shaders and pictures, which free themselves |
| `engine/DrawSettings.h` | Glowing and see-through things, and drawing over everything |
| `engine/Picking.h` | What's under the mouse |
| `engine/ScenePicture.h` | A picture of the scene from any camera, apart from the game's own view |
| `engine/Input.h`, `Keys.h` | Keyboard, mouse and clipboard |
| `engine/Tools.h` | Random numbers, text with numbers in it, logging, the window's size and the time |
| `engine/RunGame.h` | Runs a game from `main()`, the same on every platform |
| `ui/Canvas.h`, `Theme.h` | Menus and on-screen displays, and how they look |
| `net/Json.h` | Reads messages from outside without exceptions |
