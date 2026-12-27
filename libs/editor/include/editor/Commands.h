#pragma once

#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>

namespace editor
{
    struct Argument
    {
        enum class Kind
        {
            TEXT,
            WHOLE, // A whole number
            NUMBER,
            FLAG, // Yes or no
            PATH, // Of a file, counted from the folder of whoever asks
            PLACE // The same when there is such a file or folder, and anything else as it is
        };

        std::string name;
        std::string help;
        bool isNeeded = true;
        Kind kind = Kind::TEXT;
        std::vector<std::string> choices{}; // The only ones there are, or none for anything
    };

    // What its value has to be, such as "a whole number"
    std::string describe(const Argument& argument);

    // A line that's typed, as separate words. Those with spaces go in quotes.
    std::vector<std::string> splitWords(std::string_view line);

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
        // For what takes a while: asked each frame, with what run() gave, until it has the real answer. Nobody asks when it
        // was a menu or a button.
        std::function<std::optional<core::Result<core::Data>>(const core::Data& started)> finish{};
        std::function<bool()> canRun{}; // Always, without one
        std::function<bool()> isOn{}; // For a tick beside it
        bool worksWhileTyping = false; // Whether its shortcut does while something is being typed, as Delete mustn't
        bool losesChanges = false; // To the open scene, so it's refused while there are any unless it's given a "discard" flag
        bool losesGlobal = false; // The same for the Global scene and drawings, which stay open while other scenes are opened
    };

    // How it's typed, such as "play step [count]"
    std::string writeUse(const Command& command);

    // What someone typed, once it has been made sense of
    struct Order
    {
        std::string command;
        core::Data given = core::Data::makeGroup();
        std::string help; // Instead of a command, when that's all they asked for
        core::Data list; // The same for a program to read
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

        // Makes sense of words such as: layout save Mine, or console get --count 5. Values are given in order, by name, or
        // both. Paths are counted from that folder. A group by itself, "help" and --help ask for help.
        core::Result<Order> read(const std::vector<std::string>& words, const std::string& folder) const;

    private:
        // The words after a command's name
        static core::Result<Order> readValues(const Command& command, const std::vector<std::string>& words, const std::string& folder);
        Order explain(const std::string& start) const;
        // What there is instead of a command that isn't there
        std::string suggest(const std::vector<std::string>& tried) const;
        // What's wrong with what a command is given, or nothing
        static std::string findProblem(const Command& command, const core::Data& given);

        std::vector<Command> mCommands;
    };
}
