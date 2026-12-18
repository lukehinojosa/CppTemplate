#pragma once

#include <span>
#include <vector>

#include <creatures/Creature.h>
#include <engine/Skeleton.h>

// Bends a creature further than it would go by itself, to see how its skin holds up. Both write the whole pose, in the
// model, into places, and use local to work in.

// Curls the spine sideways and arches it, from -1 to 1 each way
void coil(const creatures::Creature& creature, float sideways, float arching, std::span<engine::BonePlace> local, std::span<engine::BonePlace> places);
// Every joint of every limb as far as it goes, from -1 for the wrong way to 1. The limbs are its design's getAllLimbs().
void bendLimbs(const creatures::Creature& creature, const std::vector<creatures::LimbDesign>& limbs, float amount, std::span<engine::BonePlace> local, std::span<engine::BonePlace> places);
