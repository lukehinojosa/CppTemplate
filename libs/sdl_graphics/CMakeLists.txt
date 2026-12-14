add_library(sdl_graphics STATIC
    src/Buffers.cpp
    src/Device.cpp
    src/Draw.cpp
    src/Pipelines.cpp
    src/RlglBatch.cpp
    src/RlglMatrices.cpp
    src/RlglMeshes.cpp
    src/RlglState.cpp
    src/RlglTextures.cpp
    src/Shaders.cpp
    src/Targets.cpp
    src/Textures.cpp
)
target_include_directories(sdl_graphics PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
# Only for what rlgl.h says its functions look like. raylib links to this library, not the other way round.
target_include_directories(sdl_graphics SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/libs/vendor/raylib/src)
target_compile_definitions(sdl_graphics PRIVATE RAYMATH_DISABLE_CPP_OPERATORS)
target_link_libraries(sdl_graphics PRIVATE core_assert SDL3::SDL3)
template_set_warnings(sdl_graphics)
template_embed_shaders(sdl_graphics ${CMAKE_CURRENT_SOURCE_DIR}/shaders)
