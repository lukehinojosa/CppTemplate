# The same creatures in 2D, seen from the side: bodies of soft points that meet tilemaps, limbs that hold on and pull them
# along, soft blobs and cloth, and ways through a map for each kind of body
add_library(creatures2d STATIC
    src/Creature.cpp
    src/CreatureLimbs.cpp
    src/CreatureMove.cpp
    src/Look.cpp
    src/Points.cpp
    src/Soft.cpp
    src/Tiles.cpp
    src/Ways.cpp
)
target_include_directories(creatures2d PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(creatures2d PUBLIC ai core creatures engine)
template_set_warnings(creatures2d)
template_precompile(creatures2d)
