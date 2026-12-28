add_library(cyclone STATIC
    src/broadPhase.cpp
    src/capsule.cpp
    src/character.cpp
    src/collision.cpp
    src/constraintRope.cpp
    src/contactGeneration.cpp
    src/convex.cpp
    src/core.cpp
    src/forceGenerator.cpp
    src/fracture.cpp
    src/hull.cpp
    src/joints.cpp
    src/jointTurning.cpp
    src/keyTable.cpp
    src/meshCollider.cpp
    src/meshContacts.cpp
    src/octree.cpp
    src/particle.cpp
    src/particleContacts.cpp
    src/particleWorld.cpp
    src/rigidBody.cpp
    src/rigidBodyForces.cpp
    src/rigidContactResolver.cpp
    src/shapeColumns.cpp
    src/shapeQueries.cpp
    src/simultaneousResolver.cpp
    src/threadPool.cpp
    src/uniformGrid.cpp
    src/verletRope.cpp
    src/world.cpp
    src/worldQueries.cpp
)

# Consumers write <cyclone/cyclone.h>; the sources include their siblings directly
target_include_directories(cyclone PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(cyclone PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include/cyclone)

find_package(Threads REQUIRED)
target_link_libraries(cyclone PUBLIC core_assert Threads::Threads)
template_set_warnings(cyclone)
template_precompile(cyclone)
template_add_license("Cyclone physics, with changes" ${CMAKE_CURRENT_SOURCE_DIR}/LICENSE)

if(CYCLONE_DOUBLE_PRECISION)
    target_compile_definitions(cyclone PUBLIC CYCLONE_DOUBLE_PRECISION)
endif()
