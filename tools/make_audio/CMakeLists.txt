# Builds the app's sounds and music from code. Build the audio target to run it and refresh app/assets.
add_executable(make_audio
    src/main.cpp
    src/Music.cpp
    src/Pieces.cpp
    src/Sounds.cpp
)
target_link_libraries(make_audio PRIVATE synth engine raylib) # raylib reads and writes the sound files
target_compile_definitions(make_audio PRIVATE "TEMPLATE_ASSETS_DIR=\"${PROJECT_SOURCE_DIR}/app/assets\"")
template_set_warnings(make_audio)

add_custom_target(audio COMMAND make_audio COMMENT "Making the sounds and music" USES_TERMINAL)
