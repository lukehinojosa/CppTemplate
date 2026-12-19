#include "HdrFile.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int MOST_PIXELS = 16384; // Each way
        constexpr int LEAST_PACKED = 8; // Narrower rows are never packed, and neither are wider ones than this
        constexpr int MOST_PACKED = 32767;
        constexpr std::size_t PARTS = 4; // Red, green, blue and how bright the pixel is
        constexpr std::size_t LONGEST_HEADER = 4096;

        // Up to the end of a line, moving on past it
        std::string readLine(std::span<const unsigned char> bytes, std::size_t& at)
        {
            std::string line;
            const std::size_t end = std::min(bytes.size(), at + LONGEST_HEADER);
            CORE_ASSERT(at <= bytes.size());
            for (; at < end && bytes[at] != '\n'; at++)
            {
                line.push_back((char)bytes[at]);
            }
            at++;
            CORE_ASSERT(line.size() <= LONGEST_HEADER);
            return line;
        }

        [[nodiscard]] bool readSize(std::span<const unsigned char> bytes, std::size_t& at, HdrPicture& picture)
        {
            CORE_ASSERT(at == 0);
            if (readLine(bytes, at).rfind("#?", 0) != 0)
            {
                return false;
            }
            for (int i = 0; i < 100 && at < bytes.size(); i++)
            {
                if (readLine(bytes, at).empty())
                {
                    break;
                }
            }
            if (at >= bytes.size())
            {
                return false;
            }
            const std::string size = readLine(bytes, at);
            const bool isRead = std::sscanf(size.c_str(), "-Y %d +X %d", &picture.height, &picture.width) == 2;
            CORE_ASSERT(at > 0);
            return isRead && picture.width > 0 && picture.height > 0 && picture.width <= MOST_PIXELS && picture.height <= MOST_PIXELS;
        }

        // One part of a row, as runs of the same number and stretches of different ones
        [[nodiscard]] bool unpack(std::span<const unsigned char> bytes, std::size_t& at, std::vector<unsigned char>& row, std::size_t part)
        {
            const std::size_t width = row.size() / PARTS;
            std::size_t x = 0;
            CORE_ASSERT(part < PARTS);
            while (x < width) // Bounded: each turn fills in at least one
            {
                if (at + 1 >= bytes.size() || bytes[at] == 0)
                {
                    return false;
                }
                const bool isRun = bytes[at] > 128;
                const std::size_t count = isRun ? bytes[at] - 128u : bytes[at];
                at++;
                if (x + count > width || at + (isRun ? 1 : count) > bytes.size())
                {
                    return false;
                }
                for (std::size_t i = 0; i < count; i++)
                {
                    row[(x + i) * PARTS + part] = bytes[isRun ? at : at + i];
                }
                at += isRun ? 1 : count;
                x += count;
            }
            CORE_ASSERT(x == width);
            return true;
        }

        [[nodiscard]] bool readRow(std::span<const unsigned char> bytes, std::size_t& at, std::vector<unsigned char>& row)
        {
            const std::size_t width = row.size() / PARTS;
            CORE_ASSERT(width > 0);
            const bool isPacked = width >= (std::size_t)LEAST_PACKED && width <= (std::size_t)MOST_PACKED && at + PARTS <= bytes.size() &&
                                  bytes[at] == 2 && bytes[at + 1] == 2 && (((std::size_t)bytes[at + 2] << 8) | bytes[at + 3]) == width;
            if (!isPacked)
            {
                if (at + row.size() > bytes.size())
                {
                    return false;
                }
                std::copy_n(bytes.begin() + (std::ptrdiff_t)at, row.size(), row.begin());
                at += row.size();
                return true;
            }
            at += PARTS;
            bool isGood = true;
            for (std::size_t part = 0; part < PARTS && isGood; part++)
            {
                isGood = unpack(bytes, at, row, part);
            }
            return isGood;
        }
    }

    bool readHdr(std::span<const unsigned char> bytes, HdrPicture& picture)
    {
        std::size_t at = 0;
        picture = {};
        if (!readSize(bytes, at, picture))
        {
            return false;
        }
        picture.pixels.reserve((std::size_t)picture.width * (std::size_t)picture.height);
        std::vector<unsigned char> row((std::size_t)picture.width * PARTS);
        for (int y = 0; y < picture.height; y++)
        {
            if (!readRow(bytes, at, row))
            {
                return false;
            }
            for (std::size_t x = 0; x < row.size(); x += PARTS)
            {
                const float scale = row[x + 3] == 0 ? 0.0f : std::ldexp(1.0f, (int)row[x + 3] - 136);
                picture.pixels.push_back(Vector3{ (float)row[x], (float)row[x + 1], (float)row[x + 2] } * scale);
            }
        }
        CORE_ASSERT(at <= bytes.size());
        CORE_ASSERT(picture.pixels.size() == (std::size_t)picture.width * (std::size_t)picture.height);
        return true;
    }
}
