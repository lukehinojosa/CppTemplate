#pragma once

#include <engine/Math.h>
#include <objects/World.h>

// Just out of whatever makes a sound, towards whoever is listening, so it isn't muffled by that
engine::Vector3 findNearSide(const objects::World& world, engine::Vector3 place);
