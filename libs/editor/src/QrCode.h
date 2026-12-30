#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>
#include <vector>

namespace editor
{
    // A square of dots that a phone's camera reads as text, such as an address. For short ones only.
    class QrCode
    {
    public:
        static constexpr int LARGEST = 37; // Dots along each side
        static constexpr std::size_t MOST_LETTERS = 106;

        // False when the text is too long
        [[nodiscard]] bool make(std::string_view text);
        int getSize() const { return mSize; }
        [[nodiscard]] bool isDark(int x, int y) const;

    private:
        void placePatterns(int version);
        // Rings of light and dark for a camera to find it by
        void placeSquare(int x, int y, int reach);
        void placeFormat();
        void placeBits(std::span<const std::uint8_t> bytes);
        // Which is never used for text
        void fix(int x, int y, bool isDark);

        std::array<bool, (std::size_t)LARGEST * LARGEST> mDots{};
        std::array<bool, (std::size_t)LARGEST * LARGEST> mIsFixed{};
        int mSize = 0;
    };
}
