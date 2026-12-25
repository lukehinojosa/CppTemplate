#pragma once

struct SDL_Window;

// Our additions to raylib, in libs/vendor/raylib/src/platforms/rcore_desktop_sdl.c, for programs with several windows
extern "C"
{
    SDL_Window* GetMainSdlWindow(); // Null while it isn't open
    SDL_Window* GetSdlWindowInUse();
}
