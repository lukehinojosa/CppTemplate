# A 2D game with everything round it: levels, saves, languages and a loading screen; see "2D games" in the README
template_add_game(platformer
    src/main.cpp
    src/Hero.cpp
    src/MenuScenes.cpp
    src/PlatformerGame.cpp
    src/PlayScene.cpp
    src/Progress.cpp
    src/Sounds.cpp
    src/Stage.cpp
)
target_link_libraries(platformer PRIVATE engine synth ui)
template_set_warnings(platformer)
template_add_data_dir(platformer ${CMAKE_CURRENT_SOURCE_DIR}/assets assets)
template_add_data_dir(platformer ${CMAKE_CURRENT_SOURCE_DIR}/config config)
template_make_web_page(platformer platformer)
