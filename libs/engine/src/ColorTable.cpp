#include "engine/ColorTable.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

#include "core/Assert.h"
#include "core/Numbers.h"
#include "engine/Storage.h"
#include "engine/Tools.h"

namespace engine
{
    namespace
    {
        constexpr int LEAST = 2;
        constexpr int MOST = 64; // Shades each way, which is a picture of 4096 by 64

        unsigned char toByte(float amount)
        {
            const float held = std::isfinite(amount) ? std::clamp(amount, 0.0f, 1.0f) : 0.0f;
            CORE_ASSERT(held >= 0.0f);
            return (unsigned char)std::lround(held * 255.0f);
        }

        // Up to the next of these, moving past it
        std::string_view take(std::string_view& text, std::string_view marks)
        {
            const std::size_t start = std::min(text.find_first_not_of(marks), text.size());
            const std::size_t end = std::min(text.find_first_of(marks, start), text.size());
            const std::string_view found = text.substr(start, end - start);
            CORE_ASSERT(end >= start);
            text.remove_prefix(end);
            return found;
        }

        // Red goes round quickest in those, and then green
        Image layOut(const std::vector<Color>& colors, int size)
        {
            Image table(size * size, size, BLACK);
            CORE_ASSERT(size >= LEAST && size <= MOST);
            CORE_ASSERT(colors.size() == (std::size_t)size * (std::size_t)size * (std::size_t)size);
            for (std::size_t i = 0; i < colors.size(); i++)
            {
                const int at = (int)i;
                table.setPixel(at / (size * size) * size + at % size, at / size % size, colors[i]);
            }
            return table;
        }

        Image readCube(std::string_view text)
        {
            std::vector<Color> colors;
            int size = 0;
            // Bounded: each time takes another line
            while (!text.empty())
            {
                std::string_view line = take(text, "\r\n");
                const std::string_view first = take(line, " \t");
                const std::string_view second = take(line, " \t");
                const std::optional<float> red = core::readFraction(first);
                if (first == "LUT_3D_SIZE")
                {
                    size = core::readWhole(second).value_or(0);
                }
                else if (red.has_value())
                {
                    const std::optional<float> green = core::readFraction(second);
                    const std::optional<float> blue = core::readFraction(take(line, " \t"));
                    colors.push_back({ toByte(*red), toByte(green.value_or(0.0f)), toByte(blue.value_or(0.0f)), 255 });
                }
            }
            CORE_ASSERT(size >= 0 || colors.empty());
            const bool isWhole = size >= LEAST && size <= MOST && colors.size() == (std::size_t)size * (std::size_t)size * (std::size_t)size;
            return isWhole ? layOut(colors, size) : Image();
        }
    }

    Image makeColorTable(int size)
    {
        const int held = std::clamp(size, LEAST, MOST);
        std::vector<Color> colors;
        CORE_ASSERT(held == size);
        const std::size_t count = (std::size_t)held * (std::size_t)held * (std::size_t)held;
        const float most = (float)(held - 1);
        colors.reserve(count);
        for (std::size_t i = 0; i < count; i++)
        {
            const int at = (int)i;
            const int down = at / held;
            const int across = down / held;
            colors.push_back({ toByte((float)(at % held) / most), toByte((float)(down % held) / most), toByte((float)across / most), 255 });
        }
        CORE_ASSERT(colors.size() == count);
        return layOut(colors, held);
    }

    Image readColorTable(const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        if (path.ends_with(".cube"))
        {
            Image table = readCube(readText(path));
            if (table.isEmpty())
            {
                logWarning("SCREEN EFFECTS: %s has no table of colours of up to 64 shades each way in it", path.c_str());
            }
            return table;
        }
        Image table(path);
        const int size = table.getHeight();
        const bool isOne = size >= LEAST && size <= MOST && table.getWidth() == size * size;
        if (!isOne && !table.isEmpty())
        {
            logWarning("SCREEN EFFECTS: %s has to be as many squares side by side as it's high, such as 1024 by 32, to be a table of colours", path.c_str());
        }
        CORE_ASSERT(!isOne || !table.isEmpty());
        return isOne ? table : Image();
    }
}
