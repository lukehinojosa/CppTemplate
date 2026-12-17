# Creatures with any number of legs that work out how to move for themselves; see "Creatures" in the README
template_add_game(creature_garden
    src/main.cpp
    src/CreaturesGame.cpp
    src/Ground.cpp
    src/Herd.cpp
)
target_link_libraries(creature_garden PRIVATE ai creatures engine ui)
template_set_warnings(creature_garden)
template_add_data_dir(creature_garden ${CMAKE_CURRENT_SOURCE_DIR}/assets assets)
template_make_web_page(creature_garden creature_garden)
