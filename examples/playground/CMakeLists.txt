# A level made in Blender with a character to walk round it; see "A 3D world to walk around" in the README
template_add_game(playground
    src/main.cpp
    src/Bomb.cpp
    src/Hud.cpp
    src/Movers.cpp
    src/Player.cpp
    src/PlayerControls.cpp
    src/PlaygroundGame.cpp
    src/Rules.cpp
    src/Sounds.cpp
    src/Things.cpp
)
target_link_libraries(playground PRIVATE engine objects synth ui)
template_set_warnings(playground)
template_add_data_dir(playground ${CMAKE_CURRENT_SOURCE_DIR}/assets assets)
template_add_data_dir(playground ${CMAKE_CURRENT_SOURCE_DIR}/config config)
template_make_web_page(playground playground)
