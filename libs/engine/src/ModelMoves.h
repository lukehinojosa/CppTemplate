#pragma once

#include <span>
#include <string>
#include <string_view>

#include "engine/ModelChoices.h"
#include "engine/Skeleton.h"

// What a model's animations go through once they're read. Any thread can do this.
namespace engine
{
    // Whether one seems to be made to go round: by its name, or because it ends as it starts
    [[nodiscard]] bool seemsToGoRound(const Skeleton& skeleton, int animation);

    void changeMoves(std::span<const MoveChoices> choices, Skeleton& skeleton);

    // Gives a skeleton all that another can do, by the names of their bones, which can differ in capitals, order and what's in
    // front: "mixamorig:LeftArm" is "arm_left". It keeps its own size. False when too few of them are the same.
    [[nodiscard]] bool borrowMoves(const Skeleton& from, const std::string& source, Skeleton& to);
}
