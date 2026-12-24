#include "editor/Connection.h"

#include <array>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <memory>
#include <random>
#include <thread>

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        constexpr const char* FILE_NAME = "/connection.json";
        constexpr const char* THIS_COMPUTER = "127.0.0.1";
        constexpr std::size_t LARGEST_FILE = 1024;
        constexpr std::chrono::milliseconds NAP(2);
        constexpr double SECONDS_TO_CONNECT = 0.3; // On one computer it takes no time, unless nobody is there

        struct Closer
        {
            void operator()(std::FILE* pFile) const { (void)std::fclose(pFile); }
        };
        using File = std::unique_ptr<std::FILE, Closer>;
    }

    core::Result<Door> readDoor(const std::string& folder)
    {
        using Outcome = core::Result<Door>;
        CORE_ASSERT(!folder.empty());
        const File pFile(std::fopen((folder + FILE_NAME).c_str(), "rb"));
        if (pFile == nullptr)
        {
            return Outcome::failure("no editor is open");
        }
        std::array<char, LARGEST_FILE> text{};
        const std::size_t size = std::fread(text.data(), 1, text.size(), pFile.get());
        const core::Result<core::Data> read = core::Data::read({ text.data(), size });
        const std::int64_t port = read.isOk() ? read.getValue().get("port").getWhole() : 0;
        if (port <= 0 || port > 0xffff)
        {
            return Outcome::failure(folder + FILE_NAME + " makes no sense");
        }
        CORE_ASSERT(size <= text.size());
        return Door{ (std::uint16_t)port, read.getValue().get("key").getText() };
    }

    bool writeDoor(const std::string& folder, const Door& door)
    {
        CORE_ASSERT(door.port != 0);
        CORE_ASSERT(!door.key.empty());
        core::Data data = core::Data::makeGroup();
        data.set("port", (int)door.port);
        data.set("key", door.key);
        const std::string text = data.write();
        std::error_code error;
        std::filesystem::create_directories(folder, error);
        const std::string path = folder + FILE_NAME;
        const File pFile(std::fopen(path.c_str(), "wb"));
        if (pFile == nullptr)
        {
            return false;
        }
        using Rights = std::filesystem::perms;
        std::filesystem::permissions(path, Rights::owner_read | Rights::owner_write, error); // Before there's a key in it
        return std::fwrite(text.data(), 1, text.size(), pFile.get()) == text.size();
    }

    void removeDoor(const std::string& folder, const Door& door)
    {
        const core::Result<Door> read = readDoor(folder);
        CORE_ASSERT(!folder.empty());
        CORE_ASSERT(!door.key.empty());
        if (read.isOk() && read.getValue().key == door.key)
        {
            std::error_code error;
            std::filesystem::remove(folder + FILE_NAME, error);
        }
    }

    std::string makeKey()
    {
        constexpr std::string_view DIGITS = "0123456789abcdef";
        constexpr std::size_t LENGTH = 32;
        std::random_device random;
        std::uniform_int_distribution<std::size_t> pick(0, DIGITS.size() - 1);
        std::string key;
        for (std::size_t i = 0; i < LENGTH; i++)
        {
            key += DIGITS[pick(random)];
        }
        CORE_ASSERT(key.size() == LENGTH);
        return key;
    }

    bool sendData(net::TcpConnection& connection, const core::Data& data)
    {
        const std::string text = data.write(false);
        CORE_ASSERT(!text.empty());
        return text.size() <= net::TcpConnection::kMaxMessageSize && connection.send((const std::uint8_t*)text.data(), text.size());
    }

    std::optional<core::Data> receiveData(net::TcpConnection& connection)
    {
        const std::optional<std::vector<std::uint8_t>> message = connection.receive();
        if (!message.has_value())
        {
            return std::nullopt;
        }
        core::Result<core::Data> read = core::Data::read({ (const char*)message->data(), message->size() });
        CORE_ASSERT(read.isOk() || !read.getError().empty());
        return read.isOk() ? read.takeValue() : core::Data();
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
