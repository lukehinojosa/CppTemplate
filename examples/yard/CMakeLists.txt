# A scene made of objects in the editor, with a few components of its own; see "Objects" in the README
template_add_game(yard
    src/main.cpp
    src/Components.cpp
    src/YardGame.cpp
)
target_link_libraries(yard PRIVATE engine objects)
template_set_warnings(yard)
template_add_data_dir(yard ${CMAKE_CURRENT_SOURCE_DIR}/assets assets)
template_add_data_dir(yard ${CMAKE_CURRENT_SOURCE_DIR}/config config)
template_make_web_page(yard yard)
