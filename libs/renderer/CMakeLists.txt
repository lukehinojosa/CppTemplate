add_library(renderer STATIC
    src/PipelineKey.cpp
    src/ShaderText.cpp
    src/VideoLayout.cpp
    src/Warn.cpp
    src/rlgl/RlglBatch.cpp
    src/rlgl/RlglMatrices.cpp
    src/rlgl/RlglMeshes.cpp
    src/rlgl/RlglState.cpp
    src/rlgl/RlglTextures.cpp
)
# Two ways to do the same thing, of which a build has one
if(TEMPLATE_GRAPHICS STREQUAL "vulkan")
    target_sources(renderer PRIVATE
        src/vulkan/Buffers.cpp
        src/vulkan/Commands.cpp
        src/vulkan/Compute.cpp
        src/vulkan/Device.cpp
        src/vulkan/Draw.cpp
        src/vulkan/Features.cpp
        src/vulkan/Functions.cpp
        src/vulkan/Headset.cpp
        src/vulkan/Memory.cpp
        src/vulkan/Passes.cpp
        src/vulkan/Pipelines.cpp
        src/vulkan/Rays.cpp
        src/vulkan/Screen.cpp
        src/vulkan/Shaders.cpp
        src/vulkan/Start.cpp
        src/vulkan/Targets.cpp
        src/vulkan/Textures.cpp
        src/vulkan/Timers.cpp
        src/vulkan/Video.cpp
        src/vulkan/VideoStart.cpp
    )
    get_target_property(sdlDir SDL3::SDL3 SOURCE_DIR) # Which brings Vulkan's headers with it
    target_include_directories(renderer SYSTEM PUBLIC ${sdlDir}/src/video/khronos)
    target_compile_definitions(renderer PUBLIC VK_NO_PROTOTYPES)
    if(TEMPLATE_UPSCALERS AND MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 8)
        include(${CMAKE_SOURCE_DIR}/cmake/UpscalerDeps.cmake)
        target_sources(renderer PRIVATE
            src/vulkan/upscalers/Dlss.cpp
            src/vulkan/upscalers/Fsr.cpp
            src/vulkan/upscalers/Upscalers.cpp
            src/vulkan/upscalers/Xess.cpp
        )
        target_link_libraries(renderer PRIVATE upscalers)
    else()
        target_sources(renderer PRIVATE src/vulkan/upscalers/None.cpp)
    endif()
else()
    target_sources(renderer PRIVATE
        src/sdl/Buffers.cpp
        src/sdl/Compute.cpp
        src/sdl/Device.cpp
        src/sdl/Draw.cpp
        src/sdl/Pipelines.cpp
        src/sdl/Rays.cpp
        src/sdl/Shaders.cpp
        src/sdl/Targets.cpp
        src/sdl/Textures.cpp
        src/sdl/Timers.cpp
        src/sdl/Upscalers.cpp
        src/sdl/Video.cpp
    )
endif()
target_include_directories(renderer PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
# Only for what rlgl.h says its functions look like. raylib links to this library, not the other way round.
target_include_directories(renderer SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/libs/vendor/raylib/src)
target_compile_definitions(renderer PRIVATE RAYMATH_DISABLE_CPP_OPERATORS)
target_link_libraries(renderer PRIVATE core_assert SDL3::SDL3)
template_set_warnings(renderer)
template_precompile(renderer)
template_embed_shaders(renderer ${CMAKE_CURRENT_SOURCE_DIR}/shaders)
