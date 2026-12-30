# Changes to vendored code

Everything else in this folder is exactly as its authors released it. These changes have to be put back after updating
the library they're in; configuring stops with an error if any of raylib's are missing.

## raylib: `raylib/src/raylib.h`

**Why:** the engine has its own `Vector3`, `Color` and similar types, in `engine/Math.h`, `Color.h`, `Camera.h` and
`TextureHandle.h`, so games don't depend on raylib. Sharing them with raylib saves converting between two sets
everywhere. Only C++ code sees the change: raylib itself is C and is built as always. The types must keep raylib's
fields, in the same order, with no constructors or default values.

**What:** each place is marked `// CppTemplate`.

1. Above `// Some Basic Colors`, include ours instead:

   ```cpp
   // CppTemplate: C++ code shares the engine's types instead of the ones below. See libs/vendor/CHANGES.md
   #if defined(__cplusplus) && defined(RAYLIB_SHARED_TYPES)
       #include <engine/RaylibTypes.h>
   #endif
   ```

2. Put `#if !(defined(__cplusplus) && defined(RAYLIB_SHARED_TYPES)) // CppTemplate` and `#endif // CppTemplate` around
   each of these:
   - the colours, from `LIGHTGRAY` to `RAYWHITE`
   - `Vector2` to `Rectangle`
   - `Texture` to `RenderTexture2D`
   - `Camera3D` to `Camera2D`

To see them as a diff, compare with the same release of raylib. If a new release changes one of these types, change the
engine's to match.

## raylib: `raylib/src/platforms/rcore_desktop_sdl.c`

**Why:** this is raylib's window and input code for SDL, which every desktop build uses. It has a few bugs, and leaves
out some things our input code needs.

**What:** each place is marked `// CppTemplate`. If a new release of raylib has fixed one, leave ours out and lower the
number of markers `libs/vendor/CMakeLists.txt` expects.

1. `OpenGamepadSlot` is the one place controllers are opened, used at startup and when one is plugged in. A controller
   SDL has no button layout for is still listed, so the game can ask the player for one, and every controller starts
   with nothing pressed.
2. `GetGamepadSdlId` tells the engine which of SDL's controllers is in a slot.
3. Plugging in a controller that's already open no longer throws away the rest of that frame's input.
4. Buttons in every slot are updated each frame, not only in as many slots as there are controllers.
5. Mouse wheel movement is added up over a frame, instead of keeping only the last of it.
6. Every character of typed text is kept, where only the first of each event was.
7. The Menu key and the keypad's equals key work.
8. Letting go of a locked cursor reports where the cursor is, where it used to be the corner until the mouse moved.
9. Changing the cursor frees the one before.
10. Restoring a maximized window clears raylib's flag for it, where it cleared an unrelated one.
11. With `TEMPLATE_RENDERER`, which `-DTEMPLATE_GRAPHICS=sdl3` and `vulkan` set, OpenGL's header is left out, and
    `libs/renderer` is opened with the window, shows each frame and waits for the screen.
12. A program can have other windows beside raylib's, as the editor does. `SkipSdlEvent` keeps their being moved, resized
    or closed from passing for the main window's, and counts the mouse from the main window's corner wherever it is. The
    mouse is locked in the window that has the keyboard. `GetMainSdlWindow` and `GetSdlWindowInUse` tell the engine which
    is which.

## raylib: `raylib/src/rcore.c`

**Why:** `libs/renderer` has its own version of everything in `rlgl.h`, for drawing with Direct3D 12 and Vulkan.

**What:** with `TEMPLATE_RENDERER`, `renderer/Raylib.h` is included where `RLGL_IMPLEMENTATION` is defined
otherwise. It's marked `// CppTemplate`. If a new release of raylib adds functions to `rlgl.h` and uses them, building
with either of those fails to link until they're added to `libs/renderer/src`.

**Why:** the editor runs a whole game inside part of its window, and the game asks raylib for the window's size, the
mouse and the keyboard.

**What:** the last line includes `rcore_standin.c`, a file of ours beside it. Between `BeginWindowStandIn` and
`EndWindowStandIn`, raylib's own state says the window is only that part, and holds back keys, buttons and touches that
aren't for the game. The functions from `FocusWindowStandIn` to `TypeIntoWindowStandIn` give it a mouse and keys from
elsewhere, such as from a phone that shows the game. `KeepWindowOpen` forgets that the player asked to close the window, so
the editor can ask about unsaved changes first. It uses the fields of `CORE` directly, so check it against a new release's. The include is marked
`// CppTemplate`.

## raylib: `raylib/src/rmodels.c`

**Why:** in a glTF file, only the bones place a mesh that has them. raylib also moved it by the node the mesh is in, so
models whose armature is scaled or turned, as Blender makes from Mixamo's, came out the wrong size once animated.

**What:** `GetSkinTransformGLTF`, above `LoadGLTF`, works out where the bones really put such a mesh before anything moves.
`LoadGLTF` uses it for the `worldMatrix` of nodes with a `skin`, and puts it after each bone's `bindMatrix`. Each place is
marked `// CppTemplate`. If a new release of raylib has fixed this, leave ours out and lower the number of markers
`libs/vendor/CMakeLists.txt` expects.

**Why:** raylib gives a model to the graphics card as it reads it, which only the main thread may do, so a large one
stops the game while it loads.

**What:** `LoadModelParts` is all of `LoadModel` but giving the meshes to the graphics card, which is left in there.
`libs/engine/src/ModelFile.cpp` calls it. `LoadGLTF` takes a list to keep the pictures in, where `LoadOrKeepTexture` puts
them instead of calling `LoadTextureFromImage`.

## rlImGui: `rlImGui/rlImGui.h`, `rlImGui.cpp`

**Why:** the GUI is sized by the engine instead of the monitor's setting, can be pointed at by a hand in VR, and shares
what's pointing at it with `libs/ui`.

The editor's GUI and that of the game inside it are apart, which `rlImGuiUseGui` switches between.

ImGui's windows can leave the main one, as the engine's `GuiWindows` does, so what's drawn can start somewhere else than
at 0, 0.

**What:** `rlImGuiUseGui`, `rlImGuiSetScale`, `rlImGuiSetPointer`, `rlImGuiUseMouse`, `rlImGuiGetPointer` and `rlImGuiAddIcons`, and how
the scale and place are used when drawing. The larger ones are marked `CppTemplate`.

## Dear ImGui: `imgui/`

Nothing is changed, but it's the docking version, `v1.92.2b-docking`, which the editor's windows need. Take the tag that
ends in `-docking` when updating.
