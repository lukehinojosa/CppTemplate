# Finding ways over stairs, round planets, along ceilings and through the air; see "Finding a way" in the README
template_add_game(paths
    src/main.cpp
    src/Bodies.cpp
    src/PathsGame.cpp
    src/Shape.cpp
    src/Travellers.cpp
    src/Worlds.cpp
)
target_link_libraries(paths PRIVATE ai engine ui)
template_set_warnings(paths)
template_add_data_dir(paths ${CMAKE_CURRENT_SOURCE_DIR}/assets assets)
template_make_web_page(paths paths)
