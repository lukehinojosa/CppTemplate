#pragma once

#include <string>
#include <vector>

#include <objects/World.h>

namespace editor
{
    // Every value that points at something that isn't there any more, such as "Pads/Post1 Follow.target". Two people's
    // changes can leave one even when there was no conflict.
    std::vector<std::string> findLost(const objects::World& world);
}
