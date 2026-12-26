#pragma once

#include <string>
#include <vector>

#include <core/Result.h>
#include <objects/Id.h>

namespace objects
{
    class GameObject;
}

// Changes one part of something at a time, given the outermost object of its prefab. What goes along with that is done as
// well, such as making what it bumps into as large as its new looks.
namespace editor
{
    // Looks like something grey, until there's art of it
    void putStandIn(objects::GameObject& root, const std::vector<std::string>& kinds, const std::string& view);

    // A picture or a model in place of how it looks now
    [[nodiscard]] core::Result<bool> putLooks(objects::GameObject& root, const std::string& file, const std::string& view);

    // When something is to be heard or seen, besides the name of a move or a mark
    constexpr const char* ALWAYS = "always";
    constexpr const char* AT_START = "start";
    constexpr const char* WHEN_TOLD = "told";

    // From its name, such as at each footstep for step.wav
    std::string guessWhen(objects::GameObject& root, const std::string& name, const std::vector<std::string>& kinds);
    // In place of one of its components, or of any other for the same moment. Another name goes for a sound in the settings.
    void putSound(objects::GameObject& root, const std::string& file, const std::string& when, objects::Id replaced);
    void putEffect(objects::GameObject& root, const std::string& effect, const std::string& when, objects::Id replaced);
    // For either of those that's there
    [[nodiscard]] core::Result<bool> setWhen(objects::GameObject& root, objects::Id component, const std::string& when);

    // Such as "still" or "walks", or "none" for nothing to bump into
    void putBody(objects::GameObject& root, const std::string& body, const std::string& view);
    [[nodiscard]] core::Result<bool> putBehaviour(objects::GameObject& root, const std::string& type, const std::string& view);
    // Whether the player moves it, which has it walk about if it doesn't yet
    void putControls(objects::GameObject& root, bool isOn, const std::string& view);

    [[nodiscard]] core::Result<bool> dropComponent(objects::GameObject& root, objects::Id component);
}
