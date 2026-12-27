#include "engine/TileChoices.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <utility>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int LETTERS = 26;
        constexpr int MOST = 4096; // Tiles across or down

        std::optional<float> readHeight(std::string_view text)
        {
            const std::string copy(text);
            float height = 0.0f;
            int used = 0;
            const bool isRead = std::sscanf(copy.c_str(), "%f%n", &height, &used) == 1 && used == (int)copy.size();
            CORE_ASSERT(!isRead || used > 0);
            return isRead && height >= 0.0f && height <= 1.0f ? std::optional<float>(height) : std::nullopt;
        }

        std::string writeHeight(float height)
        {
            std::array<char, 16> text{};
            const int length = std::snprintf(text.data(), text.size(), "%.4g", (double)height);
            CORE_ASSERT(length > 0 && length < (int)text.size());
            return text.data();
        }
    }

    std::string TileShape::write() const
    {
        if (isPlatform)
        {
            return "platform";
        }
        CORE_ASSERT(left >= 0.0f && right >= 0.0f);
        return !isSolid ? "none" : isBlock() ? "wall" : writeHeight(left) + " " + writeHeight(right);
    }

    std::optional<TileShape> TileShape::read(std::string_view text)
    {
        if (text == "none")
        {
            return TileShape();
        }
        if (text == "platform")
        {
            return TileShape{ .isPlatform = true };
        }
        if (text == "wall")
        {
            return TileShape{ .isSolid = true };
        }
        const std::size_t gap = text.find(' ');
        const std::optional<float> left = readHeight(text.substr(0, gap));
        const std::optional<float> right = gap != std::string_view::npos ? readHeight(text.substr(gap + 1)) : std::nullopt;
        CORE_ASSERT(!right.has_value() || gap > 0);
        if (!left.has_value() || !right.has_value() || *left + *right <= 0.0f)
        {
            return std::nullopt;
        }
        return TileShape{ .isSolid = true, .left = *left, .right = *right };
    }

    std::string TilePlace::write() const
    {
        CORE_ASSERT(column >= 0 && column < MOST);
        CORE_ASSERT(row >= 0);
        std::string letters;
        // Bounded: each letter leaves a 26th of it
        for (int left = column; left >= 0; left = left / LETTERS - 1)
        {
            letters.insert(letters.begin(), (char)('A' + left % LETTERS));
        }
        return letters + std::to_string(row + 1);
    }

    std::optional<TilePlace> TilePlace::read(std::string_view text)
    {
        TilePlace place = { -1, 0 };
        std::size_t next = 0;
        for (; next < text.size() && text[next] >= 'A' && text[next] <= 'Z' && place.column < MOST; next++)
        {
            place.column = (place.column + 1) * LETTERS + (text[next] - 'A');
        }
        const std::size_t digits = text.size() - next;
        const bool isNumber = digits > 0 && digits < 5 && std::all_of(text.begin() + (std::ptrdiff_t)next, text.end(), [](char letter) { return letter >= '0' && letter <= '9'; });
        if (next == 0 || !isNumber || place.column >= MOST)
        {
            return std::nullopt;
        }
        for (; next < text.size(); next++)
        {
            place.row = place.row * 10 + (text[next] - '0');
        }
        place.row--;
        CORE_ASSERT(place.column >= 0);
        return place.row >= 0 && place.row < MOST ? std::optional<TilePlace>(place) : std::nullopt;
    }

    std::string TileName::write() const
    {
        if (isJoin())
        {
            return join;
        }
        CORE_ASSERT(place.column >= 0 && place.row >= 0);
        return place.write() + (isTurned ? "t" : "") + (isFlippedX ? "x" : "") + (isFlippedY ? "y" : "");
    }

    std::string TileName::tidy(std::string_view name)
    {
        std::string tidied;
        for (const char letter : name)
        {
            const bool isPlain = std::isalnum((unsigned char)letter) != 0;
            const bool isDash = !isPlain && !tidied.empty() && tidied.back() != '-';
            tidied += isPlain ? std::string(1, (char)std::tolower((unsigned char)letter)) : isDash ? "-" : "";
        }
        while (!tidied.empty() && (tidied.back() == '-' || !std::isalpha((unsigned char)tidied.front()))) // Bounded: one goes each time
        {
            tidied.back() == '-' ? tidied.pop_back() : (void)tidied.erase(tidied.begin());
        }
        CORE_ASSERT(tidied.size() <= name.size());
        return tidied;
    }

    std::optional<TileName> TileName::read(std::string_view text)
    {
        TileName name;
        if (text.empty())
        {
            return std::nullopt;
        }
        if (text.front() >= 'a' && text.front() <= 'z')
        {
            name.join = std::string(text);
            return tidy(text) == text ? std::optional<TileName>(name) : std::nullopt;
        }
        const std::size_t end = text.find_last_of("0123456789");
        const std::string_view flags = end != std::string_view::npos ? text.substr(end + 1) : text;
        const std::optional<TilePlace> place = end != std::string_view::npos ? TilePlace::read(text.substr(0, end + 1)) : std::nullopt;
        if (!place.has_value() || flags.size() > 3 || flags.find_first_not_of("txy") != std::string_view::npos)
        {
            return std::nullopt;
        }
        name.place = *place;
        name.isTurned = flags.find('t') != std::string_view::npos;
        name.isFlippedX = flags.find('x') != std::string_view::npos;
        name.isFlippedY = flags.find('y') != std::string_view::npos;
        CORE_ASSERT(!name.isJoin());
        return name;
    }

    const TileJoin* TileChoices::findJoin(std::string_view name) const
    {
        const auto it = std::find_if(joins.begin(), joins.end(), [name](const TileJoin& join) { return join.name == name; });
        CORE_ASSERT(it == joins.end() || !it->name.empty());
        return it != joins.end() ? &*it : nullptr;
    }

    TileChoices TileChoices::read(const core::Data& data)
    {
        static constexpr std::int64_t LARGEST = 1024;
        TileChoices choices;
        const auto readSize = [&data](const char* pName, std::int64_t least) { return (int)std::clamp(data.get(pName).getWhole(), least, LARGEST); };
        choices.width = readSize("width", 0);
        choices.height = readSize("height", 0);
        choices.margin = readSize("margin", 0);
        choices.spacing = readSize("spacing", 0);
        const core::Data& shapes = data.get("shapes");
        for (std::size_t i = 0; shapes.isGroup() && i < shapes.getCount(); i++)
        {
            const std::optional<TileShape> shape = TileShape::read(shapes.at(i).getText());
            if (shape.has_value() && TileName::read(shapes.getName(i)).has_value())
            {
                choices.shapes[shapes.getName(i)] = *shape;
            }
        }
        const core::Data& joins = data.get("joins");
        for (std::size_t i = 0; i < joins.getCount(); i++)
        {
            const core::Data& each = joins.at(i);
            const std::optional<TilePlace> first = TilePlace::read(each.get("at").getText());
            const std::string name = TileName::tidy(each.get("name").getText());
            if (first.has_value() && !name.empty() && choices.findJoin(name) == nullptr)
            {
                choices.joins.push_back({ .name = name, .first = *first, .wide = each.get("wide").getWhole(3) == 1 ? 1 : 3, .high = each.get("high").getWhole(3) == 1 ? 1 : 3, .corners = TilePlace::read(each.get("corners").getText()) });
            }
        }
        CORE_ASSERT(choices.width >= 0 && choices.height >= 0);
        CORE_ASSERT(choices.joins.size() <= joins.getCount());
        return choices;
    }

    core::Data TileChoices::write() const
    {
        core::Data data = core::Data::makeGroup();
        CORE_ASSERT(isAny());
        for (const std::pair<const char*, int>& size : { std::pair("width", width), std::pair("height", height), std::pair("margin", margin), std::pair("spacing", spacing) })
        {
            if (size.second > 0)
            {
                data.set(size.first, size.second);
            }
        }
        core::Data shapeList = core::Data::makeGroup();
        for (const std::pair<const std::string, TileShape>& each : shapes)
        {
            shapeList.set(each.first, each.second.write());
        }
        core::Data joinList = core::Data::makeList();
        for (const TileJoin& join : joins)
        {
            core::Data each = core::Data::makeGroup();
            each.set("name", join.name);
            each.set("at", join.first.write());
            join.wide != 3 ? each.set("wide", join.wide) : (void)0;
            join.high != 3 ? each.set("high", join.high) : (void)0;
            join.corners.has_value() ? each.set("corners", join.corners->write()) : (void)0;
            joinList.add(std::move(each));
        }
        shapeList.getCount() > 0 ? data.set("shapes", std::move(shapeList)) : (void)0;
        joinList.getCount() > 0 ? data.set("joins", std::move(joinList)) : (void)0;
        CORE_ASSERT(data.getCount() >= 2);
        return data;
    }
}
