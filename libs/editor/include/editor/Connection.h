#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include <core/Data.h>
#include <core/Result.h>
#include <net/TcpSocket.h>

// How the engine command reaches the editor that's open. The command is built from this without the rest of the editor.
namespace editor
{
    // Where the editor listens, and what proves that whoever asks could read it from the project's own folder
    struct Door
    {
        std::uint16_t port = 0;
        std::string key;
    };

    // Kept in a file in the editor's folder for as long as it's open
    core::Result<Door> readDoor(const std::string& folder);
    [[nodiscard]] bool writeDoor(const std::string& folder, const Door& door);
    // Unless another editor has put its own there since
    void removeDoor(const std::string& folder, const Door& door);
    std::string makeKey();

    [[nodiscard]] bool sendData(net::TcpConnection& connection, const core::Data& data);
    // Nothing when none has fully arrived
    std::optional<core::Data> receiveData(net::TcpConnection& connection);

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
