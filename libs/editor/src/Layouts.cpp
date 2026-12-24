#include "editor/Layouts.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <system_error>
#include <utility>

#include <core/Assert.h>
#include <engine/Storage.h>

namespace editor
{
    namespace
    {
        constexpr const char* ENDING = ".json";
        constexpr std::size_t LONGEST = 48;

        core::Result<core::Data> refuse(const std::string& name)
        {
            CORE_ASSERT(!Layouts::isNameFine(name));
            return core::Result<core::Data>::failure("a layout can't be called \"" + name + "\"; use letters, numbers, spaces, - and _");
        }
    }

    Layouts::Layouts(std::string folder) : mFolder(std::move(folder))
    {
        CORE_ASSERT(!mFolder.empty());
        CORE_ASSERT(mFolder.back() != '/');
    }

    bool Layouts::isNameFine(const std::string& name)
    {
        const bool isPlain = std::all_of(name.begin(), name.end(), [](char letter)
        {
            return std::isalnum((unsigned char)letter) != 0 || letter == ' ' || letter == '-' || letter == '_';
        });
        return isPlain && !name.empty() && name.size() <= LONGEST && name.front() != ' ' && name.back() != ' ';
    }

    std::string Layouts::getPath(const std::string& name) const
    {
        CORE_ASSERT(isNameFine(name));
        return mFolder + "/" + name + ENDING;
    }

    std::vector<std::string> Layouts::getNames() const
    {
        std::vector<std::string> names;
        std::error_code error;
        std::filesystem::directory_iterator it(mFolder, error);
        // Bounded: by how many files there are
        while (!error && it != std::filesystem::directory_iterator())
        {
            const std::string name = it->path().stem().string();
            if (it->path().extension() == ENDING && isNameFine(name))
            {
                names.push_back(name);
            }
            it.increment(error);
        }
        std::sort(names.begin(), names.end());
        CORE_ASSERT(std::is_sorted(names.begin(), names.end()));
        CORE_ASSERT(std::adjacent_find(names.begin(), names.end()) == names.end());
        return names;
    }

    core::Result<core::Data> Layouts::save(const std::string& name, const core::Data& layout) const
    {
        CORE_ASSERT(layout.isGroup());
        if (!isNameFine(name))
        {
            return refuse(name);
        }
        if (!engine::writeText(getPath(name), layout.write()))
        {
            return core::Result<core::Data>::failure("couldn't write " + getPath(name));
        }
        return core::Data(name);
    }

    core::Result<core::Data> Layouts::load(const std::string& name) const
    {
        if (!isNameFine(name))
        {
            return refuse(name);
        }
        core::Result<core::Data> read = engine::readData(getPath(name));
        CORE_ASSERT(read.isOk() || !read.getError().empty());
        if (!read.isOk() || !read.getValue().isGroup())
        {
            return core::Result<core::Data>::failure("there's no layout called " + name + " that can be read");
        }
        return read;
    }

    core::Result<core::Data> Layouts::remove(const std::string& name) const
    {
        if (!isNameFine(name))
        {
            return refuse(name);
        }
        std::error_code error;
        if (!std::filesystem::remove(getPath(name), error) || error)
        {
            return core::Result<core::Data>::failure("there's no layout called " + name);
        }
        CORE_ASSERT(!std::filesystem::exists(getPath(name), error));
        return core::Data(name);
    }
}
