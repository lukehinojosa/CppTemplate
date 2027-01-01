add_library(engine STATIC
    src/AsepriteBytes.cpp
    src/AsepriteMixing.cpp
    src/AsepriteReader.cpp
    src/AsepriteTiles.cpp
    src/AsepriteWriting.cpp
    src/LayeredPicture.cpp
    src/Audio.cpp
    src/BakedLight.cpp
    src/Blockers.cpp
    src/BlockShapes.cpp
    src/Bindings.cpp
    src/CrashNotes.cpp
    src/CrashReports.cpp
    src/Display.cpp
    src/FieldOfView.cpp
    src/FileChoices.cpp
    src/ModelChoices.cpp
    src/ModelLooks.cpp
    src/ModelMoves.cpp
    src/FileWatcher.cpp
    src/LiveReload.cpp
    src/DrawTarget.cpp
    src/DrawSettings.cpp
    src/Game.cpp
    src/GameSettings.cpp
    src/AirSky.cpp
    src/AirTables.cpp
    src/Atmosphere.cpp
    src/Capsules.cpp
    src/FlatGrass.cpp
    src/GrainShapes.cpp
    src/Grass.cpp
    src/CasterScene.cpp
    src/Cascades.cpp
    src/Gathering.cpp
    src/ShadowLamp.cpp
    src/ShadowPages.cpp
    src/VirtualShadows.cpp
    src/Clouds.cpp
    src/CloudFronts.cpp
    src/CloudGrid.cpp
    src/CloudMap.cpp
    src/CloudNoise.cpp
    src/CloudDome.cpp
    src/CloudPuffs.cpp
    src/CloudShapes.cpp
    src/CloudSky.cpp
    src/Fog.cpp
    src/Font.cpp
    src/HdrFile.cpp
    src/FrameProfiler.cpp
    src/Reflections.cpp
    src/SavedValues.cpp
    src/Saves.cpp
    src/Settings.cpp
    src/Scene.cpp
    src/SceneManager.cpp
    src/InputSystem.cpp
    src/SwitchProController.cpp
    src/CardSprites.cpp
    src/Crowds.cpp
    src/EffectDrawing.cpp
    src/EffectPictures.cpp
    src/EffectSettings.cpp
    src/EffectValues.cpp
    src/Effects.cpp
    src/UsualEffects.cpp
    src/Feet.cpp
    src/FlyCamera.cpp
    src/FollowCamera.cpp
    src/FollowCamera2D.cpp
    src/Gizmos.cpp
    src/OrbitCamera.cpp
    src/Parallel.cpp
    src/PixelCanvas.cpp
    src/Storage.cpp
    src/Shader.cpp
    src/SoundBank.cpp
    src/SoundField.cpp
    src/SoundRays.cpp
    src/StartSettings.cpp
    src/SoundVoice.cpp
    src/FrameFilling.cpp
    src/FrameRatePicker.cpp
    src/Frustum.cpp
    src/InstancedMesh.cpp
    src/GltfFile.cpp
    src/Headset.cpp
    src/HeadsetPanel.cpp
    src/GroundGrid.cpp
    src/HostedGame.cpp
    src/HostWindow.cpp
    src/Color.cpp
    src/Draw2D.cpp
    src/Draw3D.cpp
    src/Input.cpp
    src/Level.cpp
    src/LevelHull.cpp
    src/LevelReader.cpp
    src/LevelSound.cpp
    src/Lighting.cpp
    src/LightShadows.cpp
    src/Mist.cpp
    src/Nooks.cpp
    src/PictureTarget.cpp
    src/ScenePicture.cpp
    src/ScreenEffects.cpp
    src/ScreenShader.cpp
    src/ShaderFile.cpp
    src/SceneShader.cpp
    src/ComputedPoints.cpp
    src/ComputedPicture.cpp
    src/LensBlur.cpp
    src/ColorTable.cpp
    src/SurfaceValues.cpp
    src/LiveSound.cpp
    src/SoundTap.cpp
    src/SongMusic.cpp
    src/Math.cpp
    src/Mesh.cpp
    src/MeshShapes.cpp
    src/Loader.cpp
    src/Model.cpp
    src/ModelFile.cpp
    src/PathGizmos.cpp
    src/PhysicsGizmos.cpp
    src/Picking.cpp
    src/Quality.cpp
    src/RaisedSteps.cpp
    src/PoseSwitch.cpp
    src/BoneMap.cpp
    src/Skeleton.cpp
    src/SixFaces.cpp
    src/SpritePainter.cpp
    src/SpriteSheet.cpp
    src/Sky.cpp
    src/SkyPicture.cpp
    src/Terrain.cpp
    src/Outline.cpp
    src/Paths.cpp
    src/Rays.cpp
    src/RayScene.cpp
    src/Changes.cpp
    src/LightPatches.cpp
    src/PatchScreen.cpp
    src/TerrainPatches.cpp
    src/Texture.cpp
    src/Touch.cpp
    src/TouchControls.cpp
    src/ToolLook.cpp
    src/Tools.cpp
    src/Version.cpp
    src/TouchGui.cpp
    src/Plurals.cpp
    src/PaintedGround.cpp
    src/PaintedSpots.cpp
    src/PaintedTiles.cpp
    src/PlantShapes.cpp
    src/PackedText.cpp
    src/GroundMesh.cpp
    src/GroundHollow.cpp
    src/GroundPath.cpp
    src/RiverCourse.cpp
    src/LooseGrains.cpp
    src/LooseGrainsTouch.cpp
    src/LooseSand.cpp
    src/LooseSandSlides.cpp
    src/LooseSandWater.cpp
    src/RockShapes.cpp
    src/SandBodies.cpp
    src/SandFeet.cpp
    src/SandMap.cpp
    src/SceneCopy.cpp
    src/SandMesh.cpp
    src/FoamPicture.cpp
    src/Floating.cpp
    src/WaterDrops.cpp
    src/WaterFall.cpp
    src/WaterInside.cpp
    src/WaterLight.cpp
    src/WaterShade.cpp
    src/WaterNoise.cpp
    src/Whitecaps.cpp
    src/WaterShape.cpp
    src/WaterSheet.cpp
    src/WaterGrid.cpp
    src/WaterSurface.cpp
    src/WaterSurfaceGrid.cpp
    src/WaterTurns.cpp
    src/WetSand.cpp
    src/GroundPictures.cpp
    src/TileChoices.cpp
    src/TileLayer.cpp
    src/TileSheet.cpp
    src/Tilemap.cpp
    src/TilemapReader.cpp
    src/Translations.cpp
    src/TileMover.cpp
    src/Transform.cpp
    src/GameWatcher.cpp
    src/GpuTimer.cpp
    src/FrameCosts.cpp
    src/ComputeBuffer.cpp
    src/ComputeShader.cpp
    src/GraphicsBuffer.cpp
    src/GraphicsBufferManager.cpp
    src/Animation.cpp
    src/AnimationLayer.cpp
    src/Animator.cpp
    src/Unit.cpp
    src/Upscaling.cpp
    src/MovedMeshes.cpp
    src/View.cpp
    src/Wind.cpp
    src/WorldPlace.cpp
    src/AirNoise.cpp
    src/NoiseMaker.cpp
    src/WindNoise.cpp
)
set_source_files_properties(src/Version.cpp PROPERTIES COMPILE_DEFINITIONS "ENGINE_VERSION=\"${PROJECT_VERSION}\"")
target_include_directories(engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
# raylib stays private, so nothing outside the engine can come to depend on it
target_link_libraries(engine PUBLIC acoustics core music ai cyclone cyclone2d imgui PRIVATE raylib rlImGui FastNoiseLite)
# One file per platform, so the rest of the engine doesn't have to check which it's on
if(EMSCRIPTEN)
    target_sources(engine PRIVATE src/PlatformWeb.cpp src/CrashWeb.cpp)
    set(openGlHeaderDir ${CMAKE_CURRENT_SOURCE_DIR}/src/opengl/es)
else()
    target_sources(engine PRIVATE src/PlatformSdl.cpp)
    set(openGlHeaderDir ${CMAKE_CURRENT_SOURCE_DIR}/src/opengl/desktop)
    target_link_libraries(engine PRIVATE SDL3::SDL3) # For window settings and controller details raylib doesn't pass on
endif()
if(NOT EMSCRIPTEN AND NOT ANDROID)
    target_sources(engine PRIVATE src/ChildProgram.cpp src/CodeLibrary.cpp src/GuiWindowsSdl.cpp)
    if(WIN32)
        target_sources(engine PRIVATE src/ProgramJobWindows.cpp)
    else()
        target_sources(engine PRIVATE src/ProgramJob.cpp)
    endif()
else()
    target_sources(engine PRIVATE src/GuiWindowsNone.cpp)
endif()
if(NOT WIN32 AND NOT EMSCRIPTEN)
    target_sources(engine PRIVATE src/CrashPosix.cpp)
    target_link_libraries(engine PRIVATE ${CMAKE_DL_LIBS})
    target_link_options(engine INTERFACE -rdynamic) # Keeps the names of functions, for crash reports
endif()
if(ANDROID)
    target_sources(engine PRIVATE src/AndroidStart.cpp)
    set(openGlHeaderDir ${CMAKE_CURRENT_SOURCE_DIR}/src/opengl/es)
    if(TEMPLATE_GRAPHICS STREQUAL "opengl")
        target_link_libraries(engine PRIVATE GLESv3)
    endif()
    # The app's Java side calls these by name, so they're kept although nothing in the game uses them
    target_link_options(engine INTERFACE "-Wl,--undefined=JNI_OnLoad" "-Wl,--undefined=Java_org_cpptemplate_GameActivity_nativeEnterFolder")
endif()
# One file per graphics library, the only one that gets to see its header, so nothing else can come to depend on it
if(NOT TEMPLATE_GRAPHICS STREQUAL "opengl")
    target_sources(engine PRIVATE src/renderer/GraphicsRenderer.cpp src/renderer/ComputeRenderer.cpp)
    target_link_libraries(engine PRIVATE renderer)
else()
    set(openGlCompute src/opengl/ComputeOpenGl.cpp)
    if(EMSCRIPTEN)
        set(openGlCompute src/opengl/ComputeNone.cpp)
    endif()
    target_sources(engine PRIVATE src/opengl/GraphicsOpenGl.cpp ${openGlCompute})
    set_source_files_properties(src/opengl/GraphicsOpenGl.cpp src/opengl/ComputeOpenGl.cpp PROPERTIES INCLUDE_DIRECTORIES ${openGlHeaderDir})
endif()
if(WIN32)
    target_sources(engine PRIVATE src/SwitchProWindows.cpp src/CrashWindows.cpp)
    # Windows' HID access, for SwitchProWindows.cpp, and what finds the names of functions, for CrashWindows.cpp
    target_link_libraries(engine PRIVATE setupapi hid dbghelp)
else()
    target_sources(engine PRIVATE src/SwitchProNone.cpp)
endif()
# VR comes from the browser on the web. Elsewhere it needs OpenXR and the window's own graphics handles, which Windows
# and Android have a file each for.
if(TEMPLATE_GRAPHICS STREQUAL "sdl3")
    message(STATUS "Headsets aren't supported here with TEMPLATE_GRAPHICS=${TEMPLATE_GRAPHICS}, so VR is left out")
    target_sources(engine PRIVATE src/HeadsetNone.cpp)
elseif(TEMPLATE_VR AND WIN32)
    include(${CMAKE_SOURCE_DIR}/cmake/VrDeps.cmake)
    target_sources(engine PRIVATE
        src/openxr/EyeImages.cpp
        src/openxr/HeadsetOpenXr.cpp
        src/openxr/MotionImages.cpp
        src/openxr/OpenXrFoveation.cpp
        src/openxr/OpenXrGpuTime.cpp
        src/openxr/OpenXrInput.cpp
        src/openxr/OpenXrRates.cpp
        src/openxr/OpenXrSession.cpp
        src/openxr/OpenXrTools.cpp
        src/openxr/OpenXrWindows.cpp
        src/openxr/PanelImage.cpp
        src/openxr/Swapchain.cpp
    )
    target_link_libraries(engine PRIVATE openxr_loader)
    # The session is given the window's graphics
    if(TEMPLATE_GRAPHICS STREQUAL "vulkan")
        target_sources(engine PRIVATE src/openxr/OpenXrBindingVulkan.cpp)
    else()
        target_sources(engine PRIVATE src/openxr/OpenXrBindingOpenGlWindows.cpp)
        target_link_libraries(engine PRIVATE opengl32)
    endif()
elseif(TEMPLATE_VR AND ANDROID)
    include(${CMAKE_SOURCE_DIR}/cmake/VrDeps.cmake)
    target_sources(engine PRIVATE
        src/openxr/EyeImages.cpp
        src/openxr/HeadsetOpenXr.cpp
        src/openxr/MotionImages.cpp
        src/openxr/OpenXrAndroid.cpp
        src/openxr/OpenXrFoveation.cpp
        src/openxr/OpenXrGpuTime.cpp
        src/openxr/OpenXrInput.cpp
        src/openxr/OpenXrRates.cpp
        src/openxr/OpenXrSession.cpp
        src/openxr/OpenXrTools.cpp
        src/openxr/PanelImage.cpp
        src/openxr/Swapchain.cpp
    )
    target_link_libraries(engine PRIVATE openxr_loader)
    # The session is given the window's graphics
    if(TEMPLATE_GRAPHICS STREQUAL "vulkan")
        target_sources(engine PRIVATE src/openxr/OpenXrBindingVulkan.cpp)
    else()
        target_sources(engine PRIVATE src/openxr/OpenXrBindingOpenGlesAndroid.cpp)
        target_link_libraries(engine PRIVATE EGL)
    endif()
elseif(TEMPLATE_VR AND EMSCRIPTEN)
    set(webXrLibrary ${CMAKE_CURRENT_SOURCE_DIR}/src/webxr/WebXr.js)
    target_sources(engine PRIVATE src/webxr/HeadsetWebXr.cpp)
    target_link_options(engine INTERFACE "SHELL:--js-library ${webXrLibrary}")
    set_property(TARGET engine APPEND PROPERTY INTERFACE_LINK_DEPENDS ${webXrLibrary})
else()
    target_sources(engine PRIVATE src/HeadsetNone.cpp)
endif()
if(TEMPLATE_VR AND ANDROID AND NOT TEMPLATE_GRAPHICS STREQUAL "sdl3")
    if(TEMPLATE_GRAPHICS STREQUAL "vulkan")
        target_sources(engine PRIVATE src/BothEyesVulkan.cpp)
        template_embed_shaders(engine ${CMAKE_CURRENT_SOURCE_DIR}/headset/vulkan/shaders)
    else()
        target_sources(engine PRIVATE src/BothEyesEs.cpp)
    endif()
    template_embed_shaders(engine ${CMAKE_CURRENT_SOURCE_DIR}/headset/shaders)
    template_embed_shaders(engine ${CMAKE_SOURCE_DIR}/libs/renderer/shaders) # raylib's plain shader is among them
else()
    target_sources(engine PRIVATE src/BothEyesNone.cpp)
endif()
template_set_warnings(engine)
template_precompile(engine)
template_embed_shaders(engine ${CMAKE_CURRENT_SOURCE_DIR}/shaders)
template_embed_file(engine ${CMAKE_SOURCE_DIR}/libs/vendor/imgui/misc/fonts/Roboto-Medium.ttf Roboto)
