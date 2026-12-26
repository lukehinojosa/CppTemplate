#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "GameObject.h"

namespace objects
{
    // Something an object can be told to do, by itself or by one of its components
    struct Action
    {
        std::string name; // Such as "Sound.play", or "turnOff" for the object itself
        std::string help{};
        std::optional<Property> takes{}; // A value it has to be given, without a way to read or change it
        bool isUsual = false; // Whether everything can do it
    };

    // What every object can do with the name of an event: tell of it, for anyone who hears it
    constexpr std::string_view ANNOUNCE = "announce";

    // What its components list in connect() comes first; see World::act()
    std::vector<Action> listActions(GameObject& object);
    // The events its components tell of
    std::vector<Connection> listTold(const GameObject& object);
    // The same for all there are: those of every kind of component, whether there's one of it or not, and of the player
    std::vector<Connection> listAllTold();
    // What an event by that name carries. Empty as well when nothing that's known tells of it.
    std::vector<Property> listCarried(std::string_view event);
    // Events that a Link in there or in the Global scene has an object announce, by the object. None is for any of them.
    std::vector<std::string> listAnnounced(const World& world, Id object = {});

    // By a name such as "Light", or "Light:2" for the second one it has, or null
    Component* findComponent(const GameObject& object, std::string_view name);
    // The other way round
    std::string nameComponent(const Component& component);
}
