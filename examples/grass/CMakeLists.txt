# A field of grass, two triangles to a blade; see "Grass" in the README
template_add_game(grass
    src/main.cpp
    src/Field.cpp
    src/GrassGame.cpp
)
target_link_libraries(grass PRIVATE engine ui)
template_set_warnings(grass)
template_add_data_dir(grass ${CMAKE_CURRENT_SOURCE_DIR}/config config)
template_make_web_page(grass grass)
