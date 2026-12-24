# The editor that games can be run and looked into with. Only the <name>_editor programs have it, never the games.
add_library(editor STATIC
    src/Commands.cpp
    src/ConsoleWindow.cpp
    src/DefaultLayout.cpp
    src/Editor.cpp
    src/EditorCommands.cpp
    src/EmptyWindow.cpp
    src/GameWindow.cpp
    src/Layouts.cpp
    src/LogKeeper.cpp
    src/Look.cpp
    src/Menu.cpp
    src/Player.cpp
    src/Window.cpp
    ${CMAKE_SOURCE_DIR}/libs/vendor/imgui/misc/cpp/imgui_stdlib.cpp
)
target_include_directories(editor PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(editor SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/libs/vendor/rlImGui/extras) # The names of icons
target_link_libraries(editor PUBLIC engine)
template_set_warnings(editor)
template_precompile(editor)
