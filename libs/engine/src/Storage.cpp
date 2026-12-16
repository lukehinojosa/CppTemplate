#include "engine/Storage.h"

#include <filesystem>

#include <raylib.h>

#include "Platform.h"
#include "core/Assert.h"

namespace engine
{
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

    core::Result<core::Data> readData(const std::string& path)
    {
        const std::string text = readText(path);
        return text.empty() ? core::Result<core::Data>::failure("it's missing or empty") : core::Data::read(text);
    }

    std::string findBeside(const std::string& path, const std::string& name)
    {
        return (std::filesystem::path(path).parent_path() / name).lexically_normal().generic_string();
    }
}
