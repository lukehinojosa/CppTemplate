# Everything the ui library can do; see "Menus" in the README
template_add_game(menus
    src/main.cpp
    src/MenusGame.cpp
    src/SettingsPage.cpp
)
target_link_libraries(menus PRIVATE engine ui)
template_set_warnings(menus)
template_embed_shaders(menus ${CMAKE_CURRENT_SOURCE_DIR}/shaders)
template_add_data_dir(menus ${CMAKE_CURRENT_SOURCE_DIR}/assets assets)
template_make_web_page(menus menus)
