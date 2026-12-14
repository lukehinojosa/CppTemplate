add_library(engine STATIC
    src/Audio.cpp
    src/Bindings.cpp
    src/Display.cpp
    src/DrawUtils.cpp
    src/Game.cpp
    src/FrameProfiler.cpp
    src/Scene.cpp
    src/SceneManager.cpp
    src/InputSystem.cpp
    src/SwitchProController.cpp
    src/FlyCamera.cpp
    src/OrbitCamera.cpp
    src/Parallel.cpp
    src/PixelCanvas.cpp
    src/Storage.cpp
    src/ShaderUtils.cpp
    src/SoundBank.cpp
    src/InstancedMesh.cpp
    src/Lighting.cpp
    src/LiveSound.cpp
    src/Sky.cpp
    src/Terrain.cpp
    src/Touch.cpp
    src/TouchControls.cpp
    src/TouchGui.cpp
    src/GraphicsBuffer.cpp
    src/GraphicsBufferManager.cpp
    src/Animation.cpp
    src/Unit.cpp
    src/View.cpp
)
target_include_directories(engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(engine PUBLIC core cyclone cyclone2d raylib imgui rlImGui PRIVATE FastNoiseLite)
# One file per platform, so the rest of the engine doesn't have to check which it's on
if(EMSCRIPTEN)
    target_sources(engine PRIVATE src/PlatformWeb.cpp)
else()
    target_sources(engine PRIVATE src/PlatformDesktop.cpp)
    # GLFW's header, for controller details raylib doesn't pass on; GLFW itself is built into raylib
    target_include_directories(engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../vendor/raylib/src/external/glfw/include)
endif()
if(WIN32)
    target_sources(engine PRIVATE src/SwitchProWindows.cpp)
    target_link_libraries(engine PRIVATE setupapi hid) # Windows' HID access, for SwitchProWindows.cpp
else()
    target_sources(engine PRIVATE src/SwitchProNone.cpp)
endif()
template_set_warnings(engine)
template_embed_shaders(engine ${CMAKE_CURRENT_SOURCE_DIR}/shaders)
