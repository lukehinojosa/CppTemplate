#include "engine/Storage.h"

#include <cctype>
#include <chrono>
#include <climits>
#include <filesystem>
#include <system_error>
#include <thread>

#include <raylib.h>

#include "Platform.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int MOST_TRIES = 20; // At replacing a file
        constexpr std::chrono::milliseconds BETWEEN_TRIES(10);
    }

    bool saveText(const std::string& name, const std::string& text)
    {
        return platform::saveText(name, text);
    }

    std::string loadText(const std::string& name)
    {
        return platform::loadText(name);
    }

    void removeText(const std::string& name)
    {
        platform::removeText(name);
    }

    std::string makeFileName(const std::string& title)
    {
        std::string name;
        for (const char letter : title)
        {
            name += std::isalnum((unsigned char)letter) != 0 ? (char)std::tolower((unsigned char)letter) : '_';
        }
        CORE_ASSERT(name.size() == title.size());
        return name;
    }

    std::string readText(const std::string& path)
    {
        int size = 0;
        unsigned char* pBytes = FileExists(path.c_str()) ? LoadFileData(path.c_str(), &size) : nullptr;
        if (pBytes == nullptr)
        {
            return {};
        }
        CORE_ASSERT(size >= 0);
        std::string text((const char*)pBytes, (std::size_t)size);
        UnloadFileData(pBytes);
        CORE_ASSERT(text.size() == (std::size_t)size);
        return text;
    }

    bool writeText(const std::string& path, const std::string& text)
    {
        if (!CORE_ASSERT(!path.empty()) || !CORE_ASSERT(text.size() <= (std::size_t)INT_MAX))
        {
            return false;
        }
        std::error_code error;
        const std::filesystem::path folder = std::filesystem::path(path).parent_path();
        if (!folder.empty())
        {
            std::filesystem::create_directories(folder, error);
        }
        // Written next to the old one, which it then replaces whole, so being cut off halfway can't lose both
        const std::string unfinished = path + ".new";
        std::string copy = text; // SaveFileData asks for data it could change, though it doesn't
        if (error || !SaveFileData(unfinished.c_str(), copy.data(), (int)copy.size()))
        {
            return false;
        }
        std::filesystem::rename(unfinished, path, error);
        for (int i = 0; error && i < MOST_TRIES; i++) // As a virus scanner can be reading what was just written
        {
            std::this_thread::sleep_for(BETWEEN_TRIES);
            std::filesystem::rename(unfinished, path, error);
        }
        if (error)
        {
            TraceLog(LOG_WARNING, "STORAGE: couldn't replace %s", path.c_str());
        }
        return !error;
    }

    core::Result<core::Data> readData(const std::string& path)
    {
        const std::string text = readText(path);
        return text.empty() ? core::Result<core::Data>::failure("it's missing or empty") : core::Data::read(text);
    }

    std::string getProgramFolder()
    {
        return GetApplicationDirectory();
    }

    std::string getSharedFolder()
    {
        return platform::sharedFolder();
    }

    std::string findBeside(const std::string& path, const std::string& name)
    {
        return (std::filesystem::path(path).parent_path() / name).lexically_normal().generic_string();
    }
}
