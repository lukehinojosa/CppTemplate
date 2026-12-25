#pragma once

#include <string>

#include <core/Data.h>
#include <core/Result.h>
#include <remote/Wire.h>

// How the engine command reaches the editor that's open. The command is built from this without the rest of the editor.
namespace editor
{
    // Where the editor listens. Only someone who can read the project's own folder has the key.
    using remote::Door;
    using remote::makeKey;
    using remote::receiveData;
    using remote::sendData;

    // Kept in a file in the editor's folder for as long as it's open
    core::Result<Door> readDoor(const std::string& folder);
    [[nodiscard]] bool writeDoor(const std::string& folder, const Door& door);
    // Unless another editor has put its own there since
    void removeDoor(const std::string& folder, const Door& door);

    enum class Trouble
    {
        NONE,
        NOBODY, // No editor is there
        LEFT, // It closed before it had answered
        LATE // It hasn't answered in time
    };

    struct Answer
    {
        Trouble trouble = Trouble::NONE;
        core::Data data; // {"code", and "value" or "error"}
    };

    // Asks and waits. The question is a group with the words of a command, to which the key is added.
    Answer ask(const Door& door, core::Data question, double seconds);
}
