# Creatures with any number of limbs that move without animations: how they're described, when and where they step, how
# they carry their bodies, how they fall and get up, and a skin to draw them with
add_library(creatures STATIC
    src/Animals.cpp
    src/AnimalsFourLegged.cpp
    src/AnimalsSmall.cpp
    src/Creature.cpp
    src/CreatureActs.cpp
    src/CreatureBody.cpp
    src/CreatureFeet.cpp
    src/CreatureLimbs.cpp
    src/CreatureSolid.cpp
    src/CreatureTrail.cpp
    src/Crowd.cpp
    src/Design.cpp
    src/Frame.cpp
    src/LimbShape.cpp
    src/Mind.cpp
    src/Mover.cpp
    src/Moves.cpp
    src/Performance.cpp
    src/Ragdoll.cpp
    src/Reflexes.cpp
    src/Rig.cpp
    src/Skin.cpp
    src/BodyField.cpp
    src/DetailBones.cpp
    src/SkinBuilder.cpp
    src/SmoothSkin.cpp
    src/Wrap.cpp
    src/Solid.cpp
    src/Steps.cpp
    src/Style.cpp
)
target_include_directories(creatures PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(creatures PUBLIC core cyclone engine)
template_set_warnings(creatures)
template_precompile(creatures)
