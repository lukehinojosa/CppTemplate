#include "core/Config.h"

#include <cstdio>
#include <cstdlib>
#include <filesystem>

#include "core/Assert.h"

namespace core
{
    namespace
    {
        constexpr int MAX_PARENTS = 4; // Folders to look in, starting with the working directory
    }

    std::string Config::findFile(const std::string& fileName, const char* envVar)
    {
        if (!CORE_ASSERT(!fileName.empty()))
        {
            return "";
        }
        if (envVar != nullptr)
        {
            if (const char* fromEnv = std::getenv(envVar))
            {
                return fromEnv;
            }
        }

        // Parents too, so it works when run from a build folder or an IDE's working directory
        std::error_code error;
        std::filesystem::path dir = std::filesystem::current_path(error);
        for (int depth = 0; depth < MAX_PARENTS && CORE_ASSERT(!error); depth++)
        {
            std::filesystem::path candidate = dir / "config" / fileName;
            std::error_code missing;
            if (std::filesystem::exists(candidate, missing))
            {
                return candidate.string();
            }
            if (!dir.has_parent_path() || dir.parent_path() == dir)
            {
                break;
            }
            dir = dir.parent_path();
        }
        return "config/" + fileName;
    }

    bool Config::load(const std::string& path)
    {
        mEntries.clear();
        mLoadedPath.clear();
        if (!CORE_ASSERT(!path.empty()))
        {
            return false;
        }

        std::string error;
        if (!readFile(path, error))
        {
            mEntries.clear();
            std::fprintf(stderr, "[config] could not load '%s' (%s), using defaults\n", path.c_str(), error.c_str());
            return false;
        }
        mLoadedPath = path;
        CORE_ASSERT(isLoaded());
        return true;
    }

    std::vector<std::string> Config::getKeys(const std::string& section) const
    {
        std::vector<std::string> keys;
        if (!CORE_ASSERT(!section.empty()))
        {
            return keys;
        }
        const std::string prefix = section + ".";
        for (const Entry& entry : mEntries)
        {
            const bool isInside = entry.key.size() > prefix.size() && entry.key.compare(0, prefix.size(), prefix) == 0;
            if (isInside && entry.key.find('.', prefix.size()) == std::string::npos)
            {
                keys.push_back(entry.key.substr(prefix.size()));
            }
        }
        CORE_ASSERT(keys.size() <= mEntries.size());
        return keys;
    }

    std::vector<Config::Setting> Config::getAll(const std::string& section) const
    {
        std::vector<Setting> settings;
        CORE_ASSERT(!section.empty());
        const std::string prefix = section + ".";
        for (const Entry& entry : mEntries)
        {
            if (entry.hasValue && entry.key.size() > prefix.size() && entry.key.compare(0, prefix.size(), prefix) == 0)
            {
                settings.push_back({ entry.key.substr(prefix.size()), entry.text });
            }
        }
        CORE_ASSERT(settings.size() <= mEntries.size());
        return settings;
    }

    const std::string* Config::find(const std::string& key) const
    {
        if (!CORE_ASSERT(!key.empty()) || !CORE_ASSERT(key.front() != '.' && key.back() != '.'))
        {
            return nullptr;
        }
        for (const Entry& entry : mEntries)
        {
            if (entry.key == key)
            {
                return entry.hasValue ? &entry.text : nullptr;
            }
        }
        return nullptr;
    }
}
