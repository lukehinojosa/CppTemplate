#include "editor/Layouts.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <string_view>
#include <system_error>
#include <vector>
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

    std::string moveOutside(const std::string& places, int right, int down)
    {
        constexpr std::string_view OUTSIDE = "ViewportPos=";
        std::vector<std::string> corners; // Of those outside, which any docked together there have on a line of their own too
        std::string moved;
        std::size_t start = 0;
        // Bounded: each round takes a line
        while (start < places.size())
        {
            const std::size_t end = std::min(places.find('\n', start), places.size());
            std::string line = places.substr(start, end - start);
            const bool isDock = line.find("DockNode") != std::string::npos || line.find("DockSpace") != std::string::npos;
            const std::size_t at = isDock ? line.find(" Pos=") : line.find(OUTSIDE);
            const std::size_t from = at == std::string::npos ? at : line.find('=', at) + 1;
            const std::size_t to = std::min(line.find(' ', from), line.size());
            const std::string corner = from == std::string::npos ? std::string() : line.substr(from, to - from);
            const std::size_t comma = corner.find(',');
            const bool isKnown = std::find(corners.begin(), corners.end(), corner) != corners.end();
            if (comma != std::string::npos && (!isDock || isKnown))
            {
                const long x = std::strtol(corner.c_str(), nullptr, 10) + right;
                const long y = std::strtol(corner.c_str() + comma + 1, nullptr, 10) + down;
                corners.push_back(corner);
                line.replace(from, to - from, std::to_string(x) + "," + std::to_string(y));
            }
            moved += line + (end < places.size() ? "\n" : "");
            start = end + 1;
        }
        CORE_ASSERT(moved.empty() == places.empty());
        CORE_ASSERT(std::count(moved.begin(), moved.end(), '\n') == std::count(places.begin(), places.end(), '\n'));
        return moved;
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
