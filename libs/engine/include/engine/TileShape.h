#pragma once

#include <optional>
#include <string>
#include <string_view>

namespace engine
{
    // A thin bar through the middle of a tile that can be held on to but not stood on, such as a pole or a vine
    enum class Pole
    {
        NONE,
        UP,
        ACROSS
    };

    // What can be stood on, which a tile in Tiled says with its properties: "solid" or "platform" ticked, or "slope" with
    // the heights of its left and right sides such as "0 1", from 0 at the bottom to 1 at the top. "pole" is "up" or "across".
    struct TileShape
    {
        bool isSolid = false;
        bool isPlatform = false; // Only from above, so it can be jumped up through
        float left = 1.0f;
        float right = 1.0f;
        Pole pole = Pole::NONE;

        [[nodiscard]] bool isSlope() const { return isSolid && (left != 1.0f || right != 1.0f); }
        [[nodiscard]] bool isBlock() const { return isSolid && !isSlope(); }

        // As text: "wall", "platform", "none", or a slope's two heights such as "0 1"
        std::string write() const;
        static std::optional<TileShape> read(std::string_view text);

        friend bool operator==(const TileShape&, const TileShape&) = default;
    };
}
