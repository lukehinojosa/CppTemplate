# A beach whose sand can be dug, pushed and sunk into; see "Loose sand" in the README
template_add_game(beach
    src/main.cpp
    src/BeachGame.cpp
)
target_link_libraries(beach PRIVATE engine objects)
template_set_warnings(beach)
template_add_data_dir(beach ${CMAKE_CURRENT_SOURCE_DIR}/assets assets)
template_add_data_dir(beach ${CMAKE_CURRENT_SOURCE_DIR}/config config)
template_make_web_page(beach beach)
