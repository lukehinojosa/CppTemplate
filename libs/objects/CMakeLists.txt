# Objects made of components, the worlds they're in, and the scene files those are kept in; see "Objects" in the README
add_library(objects STATIC
    src/Body.cpp
    src/BodySound.cpp
    src/Character.cpp
    src/Component.cpp
    src/GameObject.cpp
    src/Level.cpp
    src/Object.cpp
    src/Prefab.cpp
    src/Property.cpp
    src/SceneWriter.cpp
    src/UsualComponents.cpp
    src/UsualSounds.cpp
    src/World.cpp
    src/WorldFile.cpp
    src/WorldPrefabs.cpp
    src/WorldRun.cpp
    src/WorldScene.cpp
    src/WorldSolids.cpp
    src/WorldView.cpp
)
target_include_directories(objects PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(objects PUBLIC core cyclone engine)
template_set_warnings(objects)
template_precompile(objects)
