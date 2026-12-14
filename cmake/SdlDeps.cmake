# SDL, which opens the window and reads the keyboard, mouse and controllers. It's built in, so nothing has to sit next to
# the game. Browsers have their own in raylib.

# Only what raylib asks of it. Sound is raylib's, and so is drawing unless TEMPLATE_GRAPHICS is sdl3.
set(sdlDrawing OFF)
if(TEMPLATE_GRAPHICS STREQUAL "sdl3")
    set(sdlDrawing ON)
endif()
set(sdlOptions
    "SDL_STATIC ON" "SDL_SHARED OFF" "SDL_TEST_LIBRARY OFF" "SDL_INSTALL OFF"
    "SDL_AUDIO OFF" "SDL_CAMERA OFF" "SDL_DIALOG OFF" "SDL_GPU ${sdlDrawing}" "SDL_HAPTIC OFF" "SDL_POWER OFF" "SDL_RENDER OFF"
    "SDL_SENSOR OFF" "SDL_TRAY OFF" "SDL_VULKAN ${sdlDrawing}"
    # Each needs another package on Linux, and we use neither
    "SDL_X11_XSCRNSAVER OFF" "SDL_X11_XTEST OFF"
)
# SDL has no C++ modules, and looking for them crashes Ninja 1.12 when only part of a build is redone
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
CPMAddPackage(
    NAME sdl
    VERSION 3.4.22
    URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.22/SDL3-3.4.22.tar.gz
    URL_HASH SHA256=60311d7eb782ba4db8dcf29c01c25e04071973a464a31dd96016dcdbe3ec9427
    SYSTEM YES
    EXCLUDE_FROM_ALL YES
    OPTIONS ${sdlOptions}
)
