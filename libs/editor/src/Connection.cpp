#include "editor/Connection.h"

#include <chrono>
#include <filesystem>
#include <optional>
#include <system_error>
#include <thread>

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        constexpr const char* FILE_NAME = "/connection.json";
        constexpr const char* THIS_COMPUTER = "127.0.0.1";
        constexpr std::chrono::milliseconds NAP(2);
        constexpr double SECONDS_TO_CONNECT = 0.3; // On one computer it takes no time, unless nobody is there
    }

    core::Result<Door> readDoor(const std::string& folder)
    {
        std::error_code error;
        CORE_ASSERT(!folder.empty());
        if (!std::filesystem::exists(folder + FILE_NAME, error))
        {
            return core::Result<Door>::failure("no editor is open");
        }
        return remote::readDoorFile(folder + FILE_NAME);
    }

    bool writeDoor(const std::string& folder, const Door& door)
    {
        CORE_ASSERT(!folder.empty());
        return remote::writeDoorFile(folder + FILE_NAME, door);
    }

    void removeDoor(const std::string& folder, const Door& door)
    {
        CORE_ASSERT(!folder.empty());
        remote::removeDoorFile(folder + FILE_NAME, door);
    }

    Answer ask(const Door& door, core::Data question, double seconds)
    {
        using Clock = std::chrono::steady_clock;
        CORE_ASSERT(question.isGroup());
        CORE_ASSERT(seconds > 0.0);
        net::TcpConnection connection;
        question.set("key", door.key);
        if (!connection.connect({ THIS_COMPUTER, door.port }, SECONDS_TO_CONNECT) || !sendData(connection, question))
        {
            return { Trouble::NOBODY, {} };
        }
        const Clock::time_point end = Clock::now() + std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(seconds));
        // Bounded: by the time given
        while (Clock::now() < end)
        {
            const bool isConnected = connection.isConnected(); // Asked first, so an answer just before it closed is still read
            if (std::optional<core::Data> answer = receiveData(connection))
            {
                return { Trouble::NONE, std::move(*answer) };
            }
            if (!isConnected)
            {
                return { Trouble::LEFT, {} };
            }
            std::this_thread::sleep_for(NAP);
        }
        return { Trouble::LATE, {} };
    }
}
