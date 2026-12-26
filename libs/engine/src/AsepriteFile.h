#pragma once

#include <cstddef>
#include <limits>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "core/Result.h"
#include "engine/Texture.h"

namespace engine
{
    // A drawing saved by Aseprite, as it looks there. Layers that are hidden aren't seen here either.
    struct AsepriteFile
    {
        struct Frame
        {
            Image picture;
            float seconds = 0.1f;
        };

        struct Tag
        {
            std::string name;
            int from = 0;
            int to = 0;
            std::string direction; // As its .json files have it, such as "pingpong"
        };

        std::vector<Frame> frames;
        std::vector<Tag> tags;

        static constexpr std::size_t ALL = std::numeric_limits<std::size_t>::max();
        // From any thread. Only the first few frames when that's all that's needed.
        static core::Result<AsepriteFile> read(std::span<const unsigned char> bytes, std::size_t most = ALL);
        static core::Result<AsepriteFile> read(const std::string& path, std::size_t most = ALL);
        [[nodiscard]] static bool isOne(std::string_view path);
    };
}
