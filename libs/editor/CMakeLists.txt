# What the editor and the engine command say to each other with, which is all that the command needs of it
add_library(editor_connection STATIC src/Connection.cpp src/PlainText.cpp)
target_include_directories(editor_connection PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(editor_connection PUBLIC core net_sockets)
template_set_warnings(editor_connection)

# The editor that games can be run and looked into with. The games' own programs have none of it.
add_library(editor_parts STATIC
    src/Address.cpp
    src/AssetCommands.cpp
    src/AssetDrag.cpp
    src/Builder.cpp
    src/Commands.cpp
    src/CommandWords.cpp
    src/ConsoleWindow.cpp
    src/DefaultLayout.cpp
    src/Edits.cpp
    src/Editor.cpp
    src/EditorCaptures.cpp
    src/EditorCommands.cpp
    src/EditorProjects.cpp
    src/EditorQuestions.cpp
    src/EditorRequests.cpp
    src/EmptyWindow.cpp
    src/Files.cpp
    src/GameCode.cpp
    src/GameWindow.cpp
    src/Handles.cpp
    src/HierarchyWindow.cpp
    src/History.cpp
    src/InspectorWindow.cpp
    src/Layouts.cpp
    src/Listener.cpp
    src/LogKeeper.cpp
    src/Look.cpp
    src/Menu.cpp
    src/OpenScene.cpp
    src/Overlay.cpp
    src/Player.cpp
    src/PrefabCommands.cpp
    src/ProjectActions.cpp
    src/ProjectFiles.cpp
    src/ProjectWindow.cpp
    src/Projects.cpp
    src/SceneCamera.cpp
    src/SceneCommands.cpp
    src/SceneMarks.cpp
    src/SceneMouse.cpp
    src/ScenePreview.cpp
    src/SceneRenderer.cpp
    src/SceneSight.cpp
    src/SceneWindow.cpp
    src/Text.cpp
    src/Thumbnails.cpp
    src/ValueEditor.cpp
    src/ViewCommands.cpp
    src/Window.cpp
    ${CMAKE_SOURCE_DIR}/libs/vendor/imgui/misc/cpp/imgui_stdlib.cpp
)
target_include_directories(editor_parts PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(editor_parts SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/libs/vendor/rlImGui/extras) # The names of icons
target_link_libraries(editor_parts PUBLIC engine objects editor_connection)
template_set_warnings(editor_parts)
template_precompile(editor_parts)

# Every library in one that's loaded once, so the editor and the game it has open share the same engine, window and log.
# It's put together from what was compiled for the games' own programs, so nothing is compiled twice.
set(shared core_assert core ai acoustics cyclone cyclone2d synth ui creatures creatures2d renderer raylib imgui rlImGui engine objects editor_connection editor_parts)
foreach(library net_sockets net_relay gpu video)
    if(TARGET ${library})
        list(APPEND shared ${library})
    endif()
endforeach()
set_property(GLOBAL PROPERTY TEMPLATE_SHARED_LIBRARIES "${shared}")
find_package(Threads REQUIRED) # Which some of them use
add_library(editor_engine SHARED)
foreach(library ${shared})
    target_sources(editor_engine PRIVATE $<TARGET_OBJECTS:${library}>)
endforeach()
template_list_outside_libraries(outside ${shared})
target_link_libraries(editor_engine PRIVATE ${outside})
foreach(library ${shared})
    if(NOT library MATCHES "^(raylib|rlImGui|renderer)$") # Which only the engine uses
        target_include_directories(editor_engine INTERFACE $<TARGET_PROPERTY:${library},INTERFACE_INCLUDE_DIRECTORIES>)
        target_compile_definitions(editor_engine INTERFACE $<TARGET_PROPERTY:${library},INTERFACE_COMPILE_DEFINITIONS>)
    endif()
endforeach()
target_compile_features(editor_engine INTERFACE cxx_std_20)
set_target_properties(editor_engine PROPERTIES LINKER_LANGUAGE CXX)
if(MSVC)
    set(objects)
    foreach(library ${shared})
        list(APPEND objects $<TARGET_OBJECTS:${library}>)
    endforeach()
    set(names "${CMAKE_CURRENT_BINARY_DIR}/editor_engine.def")
    file(GENERATE OUTPUT "${names}.objects" CONTENT "$<JOIN:${objects},\n>\n")
    add_custom_command(OUTPUT "${names}"
        COMMAND ${CMAKE_COMMAND} "-DOBJECTS=${names}.objects" "-DOUT=${names}" -P "${CMAKE_SOURCE_DIR}/cmake/ListExports.cmake"
        DEPENDS ${objects} "${CMAKE_SOURCE_DIR}/cmake/ListExports.cmake"
        COMMENT "Listing what the editor's engine offers games"
        VERBATIM
    )
    target_sources(editor_engine PRIVATE "${names}")
endif()

add_executable(editor start/Main.cpp)
target_link_libraries(editor PRIVATE editor_engine)
template_set_warnings(editor)
template_name_functions(editor)

# Tells an open editor what to do, from a terminal. It's small, so it starts at once.
add_executable(engine_command command/Main.cpp)
if(WIN32)
    target_sources(engine_command PRIVATE command/LaunchWindows.cpp)
else()
    target_sources(engine_command PRIVATE command/LaunchSdl.cpp)
endif()
set_target_properties(engine_command PROPERTIES OUTPUT_NAME engine)
target_link_libraries(engine_command PRIVATE editor_connection SDL3::SDL3)
template_set_warnings(engine_command)

# Tells the editor where everything is. The compiler is told where its own files are by variables that only a terminal set
# up for it has, so they're kept from now, for when the editor is started from anywhere else.
function(template_quote_json result text)
    string(REPLACE "\\" "\\\\" text "${text}")
    string(REPLACE "\"" "\\\"" text "${text}")
    set(${result} "\"${text}\"" PARENT_SCOPE)
endfunction()
set(variables)
foreach(name INCLUDE LIB LIBPATH PATH)
    if(MSVC AND NOT "$ENV{${name}}" STREQUAL "")
        template_quote_json(value "$ENV{${name}}")
        string(APPEND variables "    \"${name}\": ${value},\n")
    endif()
endforeach()
string(REGEX REPLACE ",\n$" "\n" variables "${variables}")
file(GENERATE OUTPUT "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/editor.json" CONTENT "{
  \"folder\": \"${CMAKE_SOURCE_DIR}\",
  \"build\": \"${CMAKE_BINARY_DIR}\",
  \"games\": \"${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/games\",
  \"ending\": \"${CMAKE_SHARED_LIBRARY_SUFFIX}\",
  \"engine\": \"$<TARGET_FILE:editor_engine>\",
  \"editor\": \"$<TARGET_FILE:editor>\",
  \"cmake\": \"${CMAKE_COMMAND}\",
  \"variables\": {
${variables}  }
}
")
