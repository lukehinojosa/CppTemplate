#pragma once

#include <functional>
#include <string>
#include <string_view>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>

namespace editor
{
    struct Argument
    {
        std::string name;
        std::string help;
        bool isNeeded = true;
    };

    // Something the editor can do. Menus, shortcuts and buttons all run it by its name, so whatever one of them can do the
    // others can too.
    struct Command
    {
        std::string name; // A group, then what it does, such as "layout save"
        std::string help;
        std::function<core::Result<core::Data>(const core::Data& given)> run; // It's given a group of values, by argument
        std::vector<Argument> arguments{};
        std::string menu{}; // Where it is, such as "Play/Pause", or empty for nowhere
        bool startsSection = false; // With a line above it there
        int shortcut = 0; // Of ImGui's, such as ImGuiMod_Ctrl | ImGuiKey_P
        bool worksInGame = false; // Whether its shortcut does while the game has the keyboard
        std::function<bool()> canRun{}; // Always, without one
        std::function<bool()> isOn{}; // For a tick beside it
    };

    class Commands
    {
    public:
        // Names have to be new, and made of a group and at least one more word
        void add(Command command);

        const Command* find(std::string_view name) const;
        // In the order they were added
        const std::vector<Command>& getAll() const { return mCommands; }
        // Forgets every one added after the first so many, such as those of a game's windows
        void shorten(std::size_t count);
        [[nodiscard]] static bool canRun(const Command& command) { return command.canRun == nullptr || command.canRun(); }

        // Fails with the reason when there's no such command, it can't be used right now, or what it's given isn't right
        core::Result<core::Data> run(std::string_view name, const core::Data& given = core::Data::makeGroup()) const;

    private:
        std::vector<Command> mCommands;
    };
}
