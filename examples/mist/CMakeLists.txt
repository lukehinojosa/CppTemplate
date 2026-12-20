# Fog and mist that sunlight and lamps fall through; see "Mist" in the README
template_add_game(mist
    src/main.cpp
    src/Glade.cpp
    src/MistGame.cpp
)
target_link_libraries(mist PRIVATE engine ui)
template_set_warnings(mist)
template_add_data_dir(mist ${CMAKE_CURRENT_SOURCE_DIR}/config config)
template_make_web_page(mist mist)
