# Changes to vendored code

Everything else in this folder is exactly as its authors released it. These changes have to be put back after updating
the library they're in; configuring stops with an error if raylib's are missing.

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
