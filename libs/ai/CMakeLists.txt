# Engine-agnostic game AI: steering and flocking, grid pathfinding, maze generation, cellular automata
add_library(ai STATIC
    src/AirMap.cpp
    src/Flocking.cpp
    src/GridPath.cpp
    src/Maze.cpp
    src/NavMap.cpp
    src/PathFinder.cpp
    src/PathFollower.cpp
    src/PlaceGrid.cpp
    src/SurfaceMap.cpp
    src/TriangleTree.cpp
)
target_include_directories(ai PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(ai PUBLIC core_assert)
template_set_warnings(ai)
