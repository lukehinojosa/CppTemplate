# SDL, which opens the window and reads the keyboard, mouse and controllers. It's built in, so nothing has to sit next to
# the game. Browsers have their own in raylib.

# Only what raylib asks of it. Sound is raylib's, and so is drawing unless TEMPLATE_GRAPHICS says otherwise.
set(sdlDrawing OFF)
set(sdlVulkan OFF)
if(TEMPLATE_GRAPHICS STREQUAL "sdl3")
    set(sdlDrawing ON)
endif()
if(NOT TEMPLATE_GRAPHICS STREQUAL "opengl")
    set(sdlVulkan ON)
endif()
# The computer's own window for choosing files, which the editor uses
set(sdlDialog ON)
if(ANDROID)
    set(sdlDialog OFF)
endif()
set(sdlOptions
    "SDL_STATIC ON" "SDL_SHARED OFF" "SDL_TEST_LIBRARY OFF" "SDL_INSTALL OFF"
    "SDL_AUDIO OFF" "SDL_CAMERA OFF" "SDL_DIALOG ${sdlDialog}" "SDL_GPU ${sdlDrawing}" "SDL_HAPTIC OFF" "SDL_POWER OFF" "SDL_RENDER OFF"
    "SDL_SENSOR OFF" "SDL_TRAY OFF" "SDL_VULKAN ${sdlVulkan}"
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
template_add_license("SDL" ${sdl_SOURCE_DIR}/LICENSE.txt)

# Coming back to an Android game crashed it: SDL 3.4.22 can destroy the window's Vulkan surface twice, and before what was
# made from it (SDL's issue 16878). When an SDL update brings its own fix, this stops the build, and can go.
if(sdlDrawing)
    set(sdlVulkanFile "${sdl_SOURCE_DIR}/src/gpu/vulkan/SDL_gpu_vulkan.c")
    set(sdlBefore "        SDL_assert(videoDevice->Vulkan_CreateSurface);
        renderer->vkDestroySurfaceKHR(
                renderer->instance,
                windowData->surface,
                NULL);
")
    set(sdlAfter "        SDL_assert(videoDevice->Vulkan_CreateSurface);
        // CppTemplate
        if (!VULKAN_Wait((SDL_GPURenderer *)renderer)) {
            return false;
        }
        VULKAN_INTERNAL_DestroySwapchain(renderer, windowData);
        renderer->vkDestroySurfaceKHR(
                renderer->instance,
                windowData->surface,
                NULL);
        windowData->surface = VK_NULL_HANDLE;
")
    file(READ "${sdlVulkanFile}" sdlCode)
    string(FIND "${sdlCode}" "${sdlAfter}" sdlFixed)
    if(sdlFixed EQUAL -1)
        string(FIND "${sdlCode}" "${sdlBefore}" sdlBroken)
        if(sdlBroken EQUAL -1)
            message(FATAL_ERROR "SDL's Vulkan code has changed. See whether it still needs the fix in cmake/SdlDeps.cmake.")
        endif()
        string(REPLACE "${sdlBefore}" "${sdlAfter}" sdlCode "${sdlCode}")
        file(CONFIGURE OUTPUT "${sdlVulkanFile}" CONTENT "${sdlCode}" @ONLY NEWLINE_STYLE UNIX)
    endif()
endif()
