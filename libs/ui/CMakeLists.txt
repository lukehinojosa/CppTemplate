# Menus and on-screen displays that a theme file restyles, drawn by the engine. Dear ImGui stays for tools.
add_library(ui STATIC
    src/BaseThemes.cpp
    src/Canvas.cpp
    src/CanvasBuild.cpp
    src/CanvasDraw.cpp
    src/CanvasInput.cpp
    src/CanvasLayout.cpp
    src/CanvasTyping.cpp
    src/ControlsLink.cpp
    src/Input.cpp
    src/LoadingScreen.cpp
    src/Look.cpp
    src/Motion.cpp
    src/Painter.cpp
    src/SettingsLink.cpp
    src/Space.cpp
    src/Text.cpp
    src/TextEdit.cpp
    src/Theme.cpp
    src/ThemeFile.cpp
)
target_include_directories(ui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(ui PUBLIC engine)
template_set_warnings(ui)
template_precompile(ui)
template_embed_shaders(ui ${CMAKE_CURRENT_SOURCE_DIR}/shaders)
