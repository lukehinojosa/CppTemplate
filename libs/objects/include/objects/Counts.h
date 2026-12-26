#pragma once

#include <string>

#include "Component.h"

// What the player has of something by its name, such as coins or keys: a named value, which anything can show or change
namespace objects
{
    // Has there be one, unless there is already: in the scene, or in the Global one to keep it from one level to the next. It's
    // full once all that there is of it here has been picked up.
    void makeCount(World& world, const std::string& name);
    double getCount(const World& world, const std::string& name);
    void addToCount(const World& world, const std::string& name, double by);
    // Such as "Gold coins" for gold_coins
    std::string labelCount(const std::string& name);
    // In a corner of the screen, unless something of the game's own shows it
    void showCount(World& world, const std::string& name);
    // Those there are or could be, to choose from in the editor
    std::vector<std::string> suggestCounts(const World& world);

    // What something wants before it does what it does, such as a key
    struct Need
    {
        std::string name{}; // None for nothing
        int amount = 1;
        bool isTaken = true;

        void visit(Properties& values, std::string_view as, std::string_view help, const Component& owner);
        [[nodiscard]] bool isMet(const World& world) const;
        void take(const World& world) const;
        // Such as "1 / 3 mushrooms"
        std::string describe(const World& world) const;
    };
}
