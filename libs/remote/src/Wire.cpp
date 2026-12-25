#include "remote/Wire.h"

#include <array>
#include <cstdio>
#include <filesystem>
#include <memory>
#include <random>
#include <string_view>

#include <core/Assert.h>

namespace remote
{
    namespace
    {
        constexpr std::size_t LARGEST_FILE = 1024;

        struct Closer
        {
            void operator()(std::FILE* pFile) const { (void)std::fclose(pFile); }
        };
        using File = std::unique_ptr<std::FILE, Closer>;
    }

    core::Result<Door> readDoorFile(const std::string& path)
    {
        using Outcome = core::Result<Door>;
        CORE_ASSERT(!path.empty());
        const File pFile(std::fopen(path.c_str(), "rb"));
        if (pFile == nullptr)
        {
            return Outcome::failure("there's no " + path);
        }
        std::array<char, LARGEST_FILE> text{};
        const std::size_t size = std::fread(text.data(), 1, text.size(), pFile.get());
        const core::Result<core::Data> read = core::Data::read({ text.data(), size });
        const std::int64_t port = read.isOk() ? read.getValue().get("port").getWhole() : 0;
        if (port <= 0 || port > 0xffff)
        {
            return Outcome::failure(path + " makes no sense");
        }
        CORE_ASSERT(size <= text.size());
        return Door{ (std::uint16_t)port, read.getValue().get("key").getText() };
    }

    bool writeDoorFile(const std::string& path, const Door& door)
    {
        CORE_ASSERT(door.port != 0);
        CORE_ASSERT(!door.key.empty());
        core::Data data = core::Data::makeGroup();
        data.set("port", (int)door.port);
        data.set("key", door.key);
        const std::string text = data.write();
        std::error_code error;
        std::filesystem::create_directories(std::filesystem::path(path).parent_path(), error);
        const File pFile(std::fopen(path.c_str(), "wb"));
        if (pFile == nullptr)
        {
            return false;
        }
        using Rights = std::filesystem::perms;
        std::filesystem::permissions(path, Rights::owner_read | Rights::owner_write, error); // Before there's a key in it
        return std::fwrite(text.data(), 1, text.size(), pFile.get()) == text.size();
    }

    void removeDoorFile(const std::string& path, const Door& door)
    {
        const core::Result<Door> read = readDoorFile(path);
        CORE_ASSERT(!path.empty());
        CORE_ASSERT(!door.key.empty());
        if (read.isOk() && read.getValue().key == door.key)
        {
            std::error_code error;
            std::filesystem::remove(path, error);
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
}
