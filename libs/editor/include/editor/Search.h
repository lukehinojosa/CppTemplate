#pragma once

#include <string>
#include <string_view>
#include <vector>

#include <core/Data.h>

namespace editor
{
    // Something that Editor::search() has found
    struct Found
    {
        enum class Kind
        {
            COMMAND,
            OBJECT,
            FILE
        };

        Kind kind = Kind::COMMAND;
        std::string name{}; // Such as "Step Back", "Lamp" or "crate.prefab"
        std::string where{}; // The menu, what it's inside, or the folder it's in
        std::string target{}; // A command's name, an object as "#" and its id, or a file's path
        core::Data given{}; // What the command is given, if anything
        std::string help{};
        std::string shortcut{};
        const char* pIcon = nullptr;
        unsigned int color = 0; // Of that, or 0 for the usual
        int score = 0; // How well it fits
        bool isTyped = false; // A command that's used by typing it, and that answers

        // The same for the same thing the next time
        std::string getKey() const;
    };

    // How well something fits what was typed, or 0 when any of the words is nowhere in it. Its name counts for the most, then
    // what else it's known by, and then its description. Capitals don't matter.
    int rateMatch(std::string_view name, std::string_view other, std::string_view help, const std::vector<std::string>& words);
    // The best first, without those that don't fit
    void sortFound(std::vector<Found>& found);
}
