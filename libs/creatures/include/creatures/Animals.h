#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "Design.h"

namespace creatures
{
    // Ready made, each about as big as a real one: "person", "dog", "cat", "horse", "bird", "lizard", "spider", "ant", "crab",
    // "centipede" and, from stories, "centaur" and "oddity". Any other name is a dog.
    Design makeAnimal(std::string_view name);
    std::vector<std::string> getAnimalNames();

    // Times as big, with everything in proportion. How it moves follows from its size, so a giant is slow and a mouse is quick.
    Design scaleDesign(const Design& design, float times);
    // With a leg less on one side, or a pair more of them: what's left still knows how to walk
    Design removeLeg(const Design& design, std::string_view name, int side);
    Design addLegs(const Design& design, int pairs);
}
