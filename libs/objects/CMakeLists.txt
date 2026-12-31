# Scene files as text, without any engine, so that Git can have them merged by a small program.
add_library(scene_files STATIC src/Id.cpp src/SceneChanges.cpp src/SceneConflicts.cpp src/SceneData.cpp src/SceneMerge.cpp src/SceneNames.cpp src/SceneOrder.cpp src/SceneValues.cpp src/ValueMerge.cpp)
target_include_directories(scene_files PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(scene_files PUBLIC core)
template_set_warnings(scene_files)

# Objects made of components, the worlds they're in, and the scene files those are kept in; see "Objects" in the README
add_library(objects STATIC
    src/Actions.cpp
    src/Body.cpp
    src/BodySound.cpp
    src/Bubble.cpp
    src/Camera.cpp
    src/CameraShader.cpp
    src/ShaderValues.cpp
    src/ComputeShader.cpp
    src/Canvas.cpp
    src/Character.cpp
    src/Checkpoint.cpp
    src/Clouds.cpp
    src/Component.cpp
    src/Control.cpp
    src/Counts.cpp
    src/Cue.cpp
    src/Door.cpp
    src/Element.cpp
    src/EventHistory.cpp
    src/Events.cpp
    src/GameObject.cpp
    src/GlobalScene.cpp
    src/Goal.cpp
    src/Ground.cpp
    src/GroundMoments.cpp
    src/GroundSand.cpp
    src/HandAct.cpp
    src/HandChange.cpp
    src/Health.cpp
    src/Language.cpp
    src/Level.cpp
    src/Lifter.cpp
    src/Link.cpp
    src/Music.cpp
    src/MoveNames.cpp
    src/Movers.cpp
    src/Object.cpp
    src/Path.cpp
    src/Patrol.cpp
    src/People.cpp
    src/Pickup.cpp
    src/Plants.cpp
    src/Prefab.cpp
    src/Property.cpp
    src/Rewinder.cpp
    src/SceneWriter.cpp
    src/Theme.cpp
    src/Model.cpp
    src/Spring.cpp
    src/Sprite.cpp
    src/SandTreads.cpp
    src/StandIn.cpp
    src/Talker.cpp
    src/Usable.cpp
    src/UsualComponents.cpp
    src/UsualSounds.cpp
    src/Walker.cpp
    src/WalkerControls.cpp
    src/Soak.cpp
    src/Solid.cpp
    src/Water.cpp
    src/WaterBed.cpp
    src/WaterCascade.cpp
    src/WaterRiver.cpp
    src/WaterSand.cpp
    src/WaterSoil.cpp
    src/WaterSounds.cpp
    src/WaterStir.cpp
    src/WaterThings.cpp
    src/Wind.cpp
    src/Tiles.cpp
    src/World.cpp
    src/WorldCanvases.cpp
    src/InputEvents.cpp
    src/WorldEvents.cpp
    src/WorldFile.cpp
    src/WorldMoments.cpp
    src/WorldPrefabs.cpp
    src/WorldRun.cpp
    src/WorldScene.cpp
    src/WorldSolids.cpp
    src/WorldSprites.cpp
    src/WorldValues.cpp
    src/WorldView.cpp
)
target_include_directories(objects PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(objects PUBLIC core cyclone engine scene_files ui)
template_set_warnings(objects)
template_precompile(objects)
