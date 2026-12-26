set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
if(NOT EMSCRIPTEN)
    include(${CMAKE_SOURCE_DIR}/cmake/SdlDeps.cmake)
    set(PLATFORM "SDL" CACHE STRING "raylib platform" FORCE)
endif()
add_subdirectory(raylib)
# Kinds of picture that it leaves out unless it's asked for them
target_compile_definitions(raylib PRIVATE SUPPORT_FILEFORMAT_JPG=1 SUPPORT_FILEFORMAT_PSD=1 SUPPORT_FILEFORMAT_TGA=1)

# C++ code shares the engine's types with raylib, through a small change to its header; see CHANGES.md
file(STRINGS raylib/src/raylib.h sharedTypes REGEX "RAYLIB_SHARED_TYPES")
list(LENGTH sharedTypes sharedTypesCount)
if(NOT sharedTypesCount EQUAL 5)
    message(FATAL_ERROR "raylib.h has lost CppTemplate's changes, probably in an update. libs/vendor/CHANGES.md says how to put them back.")
endif()
target_compile_definitions(raylib INTERFACE RAYLIB_SHARED_TYPES RAYMATH_DISABLE_CPP_OPERATORS)
file(STRINGS raylib/src/rmodels.c modelChanges REGEX "CppTemplate")
list(LENGTH modelChanges modelChangesCount)
if(NOT modelChangesCount EQUAL 9)
    message(FATAL_ERROR "rmodels.c has lost CppTemplate's changes, probably in an update. libs/vendor/CHANGES.md says how to put them back.")
endif()
if(NOT EMSCRIPTEN)
    file(STRINGS raylib/src/platforms/rcore_desktop_sdl.c sdlChanges REGEX "CppTemplate")
    list(LENGTH sdlChanges sdlChangesCount)
    if(NOT sdlChangesCount EQUAL 27)
        message(FATAL_ERROR "rcore_desktop_sdl.c has lost CppTemplate's changes, probably in an update. libs/vendor/CHANGES.md says how to put them back.")
    endif()
    file(STRINGS raylib/src/rcore.c coreChanges REGEX "CppTemplate")
    list(LENGTH coreChanges coreChangesCount)
    if(NOT coreChangesCount EQUAL 2)
        message(FATAL_ERROR "rcore.c has lost CppTemplate's changes, probably in an update. libs/vendor/CHANGES.md says how to put them back.")
    endif()
    if(NOT TEMPLATE_GRAPHICS STREQUAL "opengl")
        target_compile_definitions(raylib PRIVATE TEMPLATE_RENDERER)
        target_link_libraries(raylib PRIVATE $<BUILD_INTERFACE:renderer>) # Not for installing, which we never do
    endif()
    if(ANDROID AND TEMPLATE_GRAPHICS STREQUAL "opengl")
        target_link_libraries(raylib PRIVATE GLESv3 EGL)
    endif()
    # Pasting more than this is cut short; raylib's own limit is 1024
    target_compile_definitions(raylib PRIVATE MAX_CLIPBOARD_BUFFER_LENGTH=65536)
endif()
target_include_directories(raylib INTERFACE $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/libs/engine/include>)

if(EMSCRIPTEN)
    # raylib exports only ccall, which would replace the longer list in the top CMakeLists.txt
    get_target_property(raylibLinkOptions raylib INTERFACE_LINK_OPTIONS)
    list(FILTER raylibLinkOptions EXCLUDE REGEX "EXPORTED_RUNTIME_METHODS")
    set_target_properties(raylib PROPERTIES INTERFACE_LINK_OPTIONS "${raylibLinkOptions}")
endif()

add_library(imgui STATIC
    imgui/imgui.cpp
    imgui/imgui_draw.cpp
    imgui/imgui_tables.cpp
    imgui/imgui_widgets.cpp
    imgui/imgui_demo.cpp
)
target_include_directories(imgui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/imgui)

add_library(rlImGui STATIC rlImGui/rlImGui.cpp)
target_include_directories(rlImGui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/rlImGui)
target_link_libraries(rlImGui PUBLIC raylib imgui)

template_add_license("raylib" ${CMAKE_CURRENT_SOURCE_DIR}/raylib/LICENSE)
template_add_license("Dear ImGui" ${CMAKE_CURRENT_SOURCE_DIR}/imgui/LICENSE.txt)
template_add_license("rlImGui" ${CMAKE_CURRENT_SOURCE_DIR}/rlImGui/LICENSE)

# Their headers are included as system ones, so our own warning flags skip them
set_target_properties(raylib imgui rlImGui PROPERTIES SYSTEM ON)

# Single-header noise library (MIT, Jordan Peck)
add_library(FastNoiseLite INTERFACE)
target_include_directories(FastNoiseLite SYSTEM INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/FastNoiseLite)
