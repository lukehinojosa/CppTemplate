#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <core/Data.h>

#include "Color.h"
#include "Skeleton.h"

// What can be changed about a model without the program it was made in. It's kept in the FileChoices beside the file, by the
// names that surfaces and animations have in there, so it stays when the model is saved again.
namespace engine
{
    // Of one of its surfaces, also called materials. What isn't set is as the file has it.
    struct SurfaceChoices
    {
        std::string name{};
        std::optional<Color> color{}; // Over its picture when it has one
        std::optional<std::string> picture{}; // In place of its own, such as "assets/bark.png", or empty for none
        std::optional<std::string> bumps{}; // The same for its bump map, also called a normal map
        std::optional<float> roughness{};
        std::optional<float> metalness{};
        std::optional<Color> glow{};
        std::optional<float> glowStrength{};
        std::optional<bool> hasHoles{}; // Wherever its picture can be seen through
        std::optional<bool> isCrisp{}; // Its picture is pixel art

        [[nodiscard]] bool isUsual() const;
        static SurfaceChoices read(const core::Data& data);
        core::Data write() const;
    };

    // Of one of its animations
    struct MoveChoices
    {
        std::string from{}; // Its name in the file
        std::string name{}; // What it goes by, or empty for the same
        float speed = 1.0f; // 2 is twice as fast
        std::optional<bool> goesRound{}; // Over and over, or once and then it stays at its end
        std::optional<std::vector<AnimationEvent>> marks{}; // In place of those in the file, at the speed it has there

        [[nodiscard]] bool isUsual() const;
        static MoveChoices read(const core::Data& data);
        core::Data write() const;
    };

    // Whether a drawn one is done over and over, going by its name, until someone says so. Most of them are.
    [[nodiscard]] bool seemsToGoRound(std::string_view name);

    // Written as "footstep 0.2, footstep 0.7", and nothing when that can't be read
    std::optional<std::vector<AnimationEvent>> parseMarks(const std::string& text);
    std::string writeMarks(const std::vector<AnimationEvent>& marks);
}
