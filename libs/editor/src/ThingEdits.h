#pragma once

#include <string>
#include <vector>

#include <core/Result.h>
#include <objects/Id.h>
#include <objects/Shape.h>

namespace objects
{
    class Door;
    class GameObject;
}

// Changes one part of something at a time, given the outermost object of its prefab. What goes along with that is done as
// well, such as making what it bumps into as large as its new looks.
namespace editor
{
    // Looks like something grey, until there's art of it
    void putStandIn(objects::GameObject& root, const std::vector<std::string>& kinds, const std::string& view);

    // An object for its shapes, which goes once there's something better to see
    objects::GameObject& addStandIn(objects::GameObject& root);
    objects::GameObject& addShape(objects::GameObject& parent, const char* pName, objects::Shape::Form form, engine::Vector3 position, engine::Vector3 scale, engine::Color color);
    // Someone plain
    void addPerson(objects::GameObject& root);

    // A picture or a model in place of how it looks now
    [[nodiscard]] core::Result<bool> putLooks(objects::GameObject& root, const std::string& file, const std::string& view);

    // From its name, such as at each footstep for step.wav
    std::string guessWhen(objects::GameObject& root, const std::string& name, const std::vector<std::string>& kinds);
    // In place of one of its components, or of any other for the same moment. Another name goes for a sound in the settings.
    void putSound(objects::GameObject& root, const std::string& file, const std::string& when, objects::Id replaced);
    void putEffect(objects::GameObject& root, const std::string& effect, const std::string& when, objects::Id replaced);
    // For either of those that's there
    [[nodiscard]] core::Result<bool> setWhen(objects::GameObject& root, objects::Id component, const std::string& when);

    // Such as "still" or "walks", or "none" for nothing to bump into
    void putBody(objects::GameObject& root, const std::string& body, const std::string& view);
    // With all that it takes to do it, such as legs for a character on patrol
    [[nodiscard]] core::Result<bool> putBehaviour(objects::GameObject& root, const std::string& type, const std::string& view, const std::vector<std::string>& kinds);
    // Has it open the way that suits how large it is, and how it's seen
    void suitDoor(objects::Door& door, const std::string& view);
    // Whether the player moves it, which has it walk about if it doesn't yet
    void putControls(objects::GameObject& root, bool isOn, const std::string& view);

    [[nodiscard]] core::Result<bool> dropComponent(objects::GameObject& root, objects::Id component);
}
