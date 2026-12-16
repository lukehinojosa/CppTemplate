# A level made in Blender with a character to walk round it; see "A 3D world to walk around" in the README
template_add_game(playground
    src/main.cpp
    src/Player.cpp
    src/PlaygroundGame.cpp
    src/PlaygroundView.cpp
    src/Sounds.cpp
)
target_link_libraries(playground PRIVATE engine synth ui)
template_set_warnings(playground)
template_add_data_dir(playground ${CMAKE_CURRENT_SOURCE_DIR}/assets assets)
template_add_data_dir(playground ${CMAKE_CURRENT_SOURCE_DIR}/config config)
template_make_web_page(playground playground)
