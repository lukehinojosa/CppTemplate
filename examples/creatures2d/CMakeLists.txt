# The animals of the creature garden in 2D, seen from the side in a cave of tiles; see "Creatures in 2D" in the README
template_add_game(creature_caves
    src/main.cpp
    src/Cave.cpp
    src/CavesGame.cpp
    src/Pack.cpp
)
target_link_libraries(creature_caves PRIVATE creatures2d engine ui)
template_set_warnings(creature_caves)
template_make_web_page(creature_caves creature_caves)
