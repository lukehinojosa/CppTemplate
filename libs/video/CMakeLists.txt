# MPEG-1 clips played as textures, on desktop and the web. Only games that link it carry the decoder.
# Single-header MPEG-1 decoder (MIT, Dominic Szablewski)
CPMAddPackage(
    NAME pl_mpeg
    GITHUB_REPOSITORY phoboslab/pl_mpeg
    GIT_TAG c871f2be022ece7ef4f64230b4fb8e1fb9eb6023
    DOWNLOAD_ONLY YES
)
add_library(pl_mpeg STATIC ${CMAKE_SOURCE_DIR}/libs/vendor/pl_mpeg/pl_mpeg.c)
target_include_directories(pl_mpeg SYSTEM PUBLIC ${pl_mpeg_SOURCE_DIR})

add_library(video STATIC src/VideoLoop.cpp)
target_include_directories(video PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(video PUBLIC raylib PRIVATE engine pl_mpeg)
template_set_warnings(video)
template_embed_shaders(video ${CMAKE_CURRENT_SOURCE_DIR}/shaders)
