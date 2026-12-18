# The first step of the creature creator: a seamless skin over any creature, to look at from every side while it moves
template_add_game(creature_studio
    src/main.cpp
    src/StudioGame.cpp
    src/Poses.cpp
)
target_link_libraries(creature_studio PRIVATE creatures engine ui)
template_set_warnings(creature_studio)
template_add_data_dir(creature_studio ${CMAKE_SOURCE_DIR}/examples/creatures/assets assets)
template_make_web_page(creature_studio creature_studio)
