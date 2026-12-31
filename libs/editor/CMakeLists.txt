# What the editor and the engine command say to each other with, which is all that the command needs of it
add_library(editor_connection STATIC src/Connection.cpp src/Git.cpp src/PersonalFolder.cpp src/PlainText.cpp)
target_sources(editor_connection PRIVATE $<IF:$<BOOL:${WIN32}>,src/LaunchWindows.cpp,src/LaunchSdl.cpp>)
target_include_directories(editor_connection PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(editor_connection PUBLIC core remote_wire PRIVATE SDL3::SDL3)
template_set_warnings(editor_connection)

# The editor that games can be run and looked into with. The games' own programs have none of it.
add_library(editor_parts STATIC
    src/ActionPicker.cpp
    src/Address.cpp
    src/AroundCaptures.cpp
    src/AroundShots.cpp
    src/Artwork.cpp
    src/ArtworkLayers.cpp
    src/ArtworkSelecting.cpp
    src/AssetCommands.cpp
    src/AssetDrag.cpp
    src/Builder.cpp
    src/ChartCounts.cpp
    src/ChartPlaces.cpp
    src/CodePlace.cpp
    src/CodeSearch.cpp
    src/Commands.cpp
    src/CommandWords.cpp
    src/ConflictCommands.cpp
    src/ConflictsWindow.cpp
    src/ConnectCommands.cpp
    src/MusicCommands.cpp
    src/MusicPanel.cpp
    src/MusicPattern.cpp
    src/MusicStart.cpp
    src/MusicTapping.cpp
    src/MusicTimeline.cpp
    src/MusicWindow.cpp
    src/SongDraft.cpp
    src/SongFiles.cpp
    src/SongPlayer.cpp
    src/StarterSongs.cpp
    src/VrCommands.cpp
    src/ConsoleWindow.cpp
    src/CostsWindow.cpp
    src/DefaultLayout.cpp
    src/DrawingCommands.cpp
    src/DrawingEdits.cpp
    src/Drawings.cpp
    src/Edits.cpp
    src/EffectCommands.cpp
    src/EffectDraft.cpp
    src/EffectFiles.cpp
    src/EffectLayers.cpp
    src/EffectPanel.cpp
    src/EffectPreview.cpp
    src/EffectWindow.cpp
    src/Microphone.cpp
    src/SoundCommands.cpp
    src/SoundDraft.cpp
    src/SoundFile.cpp
    src/SoundFiles.cpp
    src/ShaderCommands.cpp
    src/SoundGallery.cpp
    src/SoundMix.cpp
    src/SoundPanel.cpp
    src/SoundPlayer.cpp
    src/SoundTracks.cpp
    src/SoundWindow.cpp
    src/StarterEffects.cpp
    src/StarterShaders.cpp
    src/StarterSounds.cpp
    src/Editor.cpp
    src/EditorBuilds.cpp
    src/EditorCaptures.cpp
    src/EditorCommands.cpp
    src/EditorProjects.cpp
    src/EditorQuestions.cpp
    src/EditorRequests.cpp
    src/FileFacts.cpp
    src/FileGuess.cpp
    src/Files.cpp
    src/GameCode.cpp
    src/GameLink.cpp
    src/GameWindow.cpp
    src/Handles.cpp
    src/GlobalCommands.cpp
    src/HierarchyWindow.cpp
    src/History.cpp
    src/ImportCommands.cpp
    src/ImportModel.cpp
    src/ModelCommands.cpp
    src/Importer.cpp
    src/GroundBrushes.cpp
    src/HandedInput.cpp
    src/ImportWindow.cpp
    src/ImportPreview.cpp
    src/Icons.cpp
    src/InspectorEvents.cpp
    src/InspectorWindow.cpp
    src/Layouts.cpp
    src/LinkCommands.cpp
    src/Listener.cpp
    src/LogKeeper.cpp
    src/Look.cpp
    src/Menu.cpp
    src/NewComponent.cpp
    src/OpenScene.cpp
    src/Originals.cpp
    src/Overlay.cpp
    src/AddedPackages.cpp
    src/PackageAddress.cpp
    src/PackageCommands.cpp
    src/PackageFetcher.cpp
    src/PackageInfo.cpp
    src/PackageMaker.cpp
    src/PackageMaking.cpp
    src/PackagesMaking.cpp
    src/PackagesMine.cpp
    src/PackagesWindow.cpp
    src/MoonlightInput.cpp
    src/MoonlightPanel.cpp
    src/MoonlightSound.cpp
    src/MoonlightStream.cpp
    src/PhoneLink.cpp
    src/PhoneWindow.cpp
    src/PictureSqueezer.cpp
    src/PictureTaker.cpp
    src/SystemVideo.cpp
    src/VideoMaker.cpp
    src/QrCode.cpp
    src/PackageShelf.cpp
    src/Packages.cpp
    src/ReleaseCommands.cpp
    src/ReleaseWindow.cpp
    src/ReleaseMaker.cpp
    src/Preparer.cpp
    src/Pictures.cpp
    src/PixelCanvas.cpp
    src/PixelColors.cpp
    src/PixelTiles.cpp
    src/PixelTimeline.cpp
    src/PixelWindow.cpp
    src/PlayChangeCommands.cpp
    src/PlayChanges.cpp
    src/PlayChangesWindow.cpp
    src/Player.cpp
    src/EventChart.cpp
    src/EventsHistory.cpp
    src/HistoryCommands.cpp
    src/HistoryRows.cpp
    src/EventCommands.cpp
    src/EventsDrawing.cpp
    src/EventsMouse.cpp
    src/EventsWindow.cpp
    src/PrefabCommands.cpp
    src/ProjectActions.cpp
    src/ProjectFiles.cpp
    src/ProjectSettings.cpp
    src/ProjectWindow.cpp
    src/RewindCommands.cpp
    src/RewindStrip.cpp
    src/Search.cpp
    src/SearchBox.cpp
    src/CardSettings.cpp
    src/CardWindow.cpp
    src/Library.cpp
    src/LibraryCommands.cpp
    src/LibraryEdits.cpp
    src/LibraryWindow.cpp
    src/ReadyMades.cpp
    src/Requests.cpp
    src/SearchCommands.cpp
    src/Projects.cpp
    src/SceneCamera.cpp
    src/SceneCheck.cpp
    src/SceneCommands.cpp
    src/SceneMarks.cpp
    src/SceneMouse.cpp
    src/ScenePreview.cpp
    src/SceneEffects.cpp
    src/SceneRenderer.cpp
    src/SceneSight.cpp
    src/SceneWindow.cpp
    src/SettingsCommands.cpp
    src/SettingsFile.cpp
    src/SettingsWindow.cpp
    src/Settling.cpp
    src/Stage.cpp
    src/StageCommands.cpp
    src/StageGame.cpp
    src/StageWindow.cpp
    src/StartWindow.cpp
    src/Stages.cpp
    src/Strokes.cpp
    src/Suit.cpp
    src/SurfaceParts.cpp
    src/ThingEdits.cpp
    src/TileCommands.cpp
    src/TileMarks.cpp
    src/TilePainter.cpp
    src/TileWindow.cpp
    src/Things.cpp
    src/StarterTiles.cpp
    src/Tasks.cpp
    src/Text.cpp
    src/Thumbnails.cpp
    src/ValueCommands.cpp
    src/ValueEditor.cpp
    src/ValuesWindow.cpp
    src/ViewCommands.cpp
    src/Window.cpp
    src/WorldCommands.cpp
    src/WorldMarks.cpp
    src/PathCommands.cpp
    src/PathPainter.cpp
    src/WorldPainter.cpp
    src/WorldWindow.cpp
    src/WorkspaceCommands.cpp
    ${CMAKE_SOURCE_DIR}/libs/vendor/imgui/misc/cpp/imgui_stdlib.cpp
)
target_include_directories(editor_parts PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(editor_parts SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/libs/vendor/rlImGui/extras) # The names of icons
target_include_directories(editor_parts SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/libs/vendor/raylib/src/external) # miniaudio, for the microphone
target_link_libraries(editor_parts PUBLIC engine objects remote music synth moonlight editor_connection)
template_embed_file(editor_parts ${CMAKE_CURRENT_SOURCE_DIR}/page/phone.html phone_page)
template_embed_shaders(editor_parts ${CMAKE_CURRENT_SOURCE_DIR}/page/shaders)
# What the system has for making video
if(WIN32)
    target_sources(editor_parts PRIVATE src/SystemCoderWindows.cpp)
    target_link_libraries(editor_parts PRIVATE mfuuid ole32)
else()
    target_sources(editor_parts PRIVATE src/SystemCoderNone.cpp)
endif()
# Shaders to begin new ones with, as written and as converted
foreach(shader blank comic mist monitor night_vision waves)
    set(shaders ${CMAKE_CURRENT_SOURCE_DIR}/shaders)
    template_embed_file(editor_parts ${shaders}/${shader}.frag.hlsl ${shader}_source)
    template_embed_file(editor_parts ${shaders}/generated/${shader}.frag ${shader}_opengl)
    template_embed_file(editor_parts ${shaders}/generated/${shader}.frag.gpu ${shader}_gpu)
endforeach()
foreach(shader flock galaxy life picture points ripples)
    set(shaders ${CMAKE_CURRENT_SOURCE_DIR}/shaders)
    template_embed_file(editor_parts ${shaders}/${shader}.comp.hlsl ${shader}_source)
    template_embed_file(editor_parts ${shaders}/generated/${shader}.comp ${shader}_opengl)
    template_embed_file(editor_parts ${shaders}/generated/${shader}.comp.gpu ${shader}_gpu)
endforeach()
template_set_warnings(editor_parts)
template_precompile(editor_parts)

# Every library in one that's loaded once, so the editor and the game it has open share the same engine, window and log.
# It's put together from what was compiled for the games' own programs, so nothing is compiled twice.
set(shared core_assert core ai acoustics cyclone cyclone2d synth music ui creatures creatures2d renderer raylib imgui rlImGui engine scene_files objects remote_wire remote editor_connection editor_parts)
foreach(library net_sockets net_relay moonlight gpu video)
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
add_executable(engine_command command/Main.cpp command/Rebuild.cpp command/SceneFiles.cpp)
set_target_properties(engine_command PROPERTIES OUTPUT_NAME engine)
target_link_libraries(engine_command PRIVATE editor_connection scene_files SDL3::SDL3)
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
# What opens code at a line that a compiler complains about. CLion runs a CMake of its own, so it's found from that.
cmake_path(GET CMAKE_COMMAND PARENT_PATH clion)
foreach(level RANGE 4)
    list(APPEND clion_folders "${clion}")
    cmake_path(GET clion PARENT_PATH clion)
endforeach()
find_program(TEMPLATE_CODE_PROGRAM NAMES clion64.exe clion.sh clion Code.exe code codium
    HINTS ${clion_folders} "$ENV{LOCALAPPDATA}/Programs/Microsoft VS Code" "$ENV{PROGRAMFILES}/Microsoft VS Code"
    DOC "The program that the editor opens code with, such as CLion or Visual Studio Code")
set(code_program "${TEMPLATE_CODE_PROGRAM}")
if(NOT code_program)
    set(code_program "")
endif()
find_package(Python3 3.9 QUIET COMPONENTS Interpreter)
set(python "")
if(Python3_Interpreter_FOUND)
    set(python "${Python3_EXECUTABLE}")
endif()
file(GENERATE OUTPUT "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/editor.json" CONTENT "{
  \"folder\": \"${CMAKE_SOURCE_DIR}\",
  \"build\": \"${CMAKE_BINARY_DIR}\",
  \"games\": \"${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/games\",
  \"ending\": \"${CMAKE_SHARED_LIBRARY_SUFFIX}\",
  \"engine\": \"$<TARGET_FILE:editor_engine>\",
  \"editor\": \"$<TARGET_FILE:editor>\",
  \"command\": \"$<TARGET_FILE:engine_command>\",
  \"code\": \"${code_program}\",
  \"cmake\": \"${CMAKE_COMMAND}\",
  \"ninja\": \"${CMAKE_MAKE_PROGRAM}\",
  \"python\": \"${python}\",
  \"variables\": {
${variables}  }
}
")
