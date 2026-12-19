# A valley with wind, fog and a sky that lights it; see "Outdoors" in the README
template_add_game(outdoors
    src/main.cpp
    src/OutdoorsGame.cpp
    src/Plants.cpp
    src/Valley.cpp
)
target_link_libraries(outdoors PRIVATE engine ui)
template_set_warnings(outdoors)
template_add_data_dir(outdoors ${CMAKE_CURRENT_SOURCE_DIR}/assets assets)
template_add_data_dir(outdoors ${CMAKE_CURRENT_SOURCE_DIR}/config config)
template_make_web_page(outdoors outdoors)
