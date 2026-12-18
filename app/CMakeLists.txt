template_add_game(app
    src/main.cpp
    src/Game.cpp
    src/scenes/MenuScenes.cpp
    src/scenes/PlayScene.cpp
    src/scenes/SettingsMenu.cpp
)
template_describe_game(app NAME "Game" VERSION "1.0" MAKER "")
target_link_libraries(app PRIVATE engine ui)
template_set_warnings(app)
template_embed_shaders(app ${CMAKE_CURRENT_SOURCE_DIR}/shaders)
template_add_data_dir(app ${CMAKE_CURRENT_SOURCE_DIR}/assets assets)
template_add_data_dir(app ${CMAKE_CURRENT_SOURCE_DIR}/config config)
template_make_web_page(app index)
