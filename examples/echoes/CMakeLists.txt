# Walls and echoes to listen to, worked out two ways; see "Walls and echoes" in the README
template_add_game(echoes
    src/main.cpp
    src/Comparison.cpp
    src/EchoesGame.cpp
    src/Place.cpp
    src/Sounds.cpp
)
target_link_libraries(echoes PRIVATE acoustics engine synth ui)
template_set_warnings(echoes)
template_add_data_dir(echoes ${CMAKE_CURRENT_SOURCE_DIR}/config config)
template_make_web_page(echoes echoes)
