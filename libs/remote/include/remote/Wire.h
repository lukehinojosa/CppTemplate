#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include <core/Data.h>
#include <core/Result.h>
#include <net/TcpSocket.h>

// How programs of this project find one another and what they send, without the rest of the engine
namespace remote
{
    // Where one of them listens, and what proves that whoever asks could read it from a folder of theirs
    struct Door
    {
        std::uint16_t port = 0;
        std::string key;
    };

    // Kept in a file for as long as it's open
    core::Result<Door> readDoorFile(const std::string& path);
    [[nodiscard]] bool writeDoorFile(const std::string& path, const Door& door);
    // Unless another program has put its own there since
    void removeDoorFile(const std::string& path, const Door& door);
    std::string makeKey();

    [[nodiscard]] bool sendData(net::TcpConnection& connection, const core::Data& data);
    // Nothing when none has fully arrived
    std::optional<core::Data> receiveData(net::TcpConnection& connection);
}
