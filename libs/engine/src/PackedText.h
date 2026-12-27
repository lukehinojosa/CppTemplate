#pragma once

#include <compare>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace engine
{
    // What a small square of something painted goes by, such as "-1,2"
    struct SquareName
    {
        int x = 0;
        int z = 0;

        std::string write() const { return std::to_string(x) + "," + std::to_string(z); }
        static std::optional<SquareName> read(std::string_view text);

        friend std::strong_ordering operator<=>(const SquareName&, const SquareName&) = default;
    };

    // Many whole numbers as short text that's safe in any file. Small ones take a letter each, and the same one again and
    // again takes next to nothing.
    class PackedText
    {
    public:
        // For filling
        PackedText() = default;
        // For taking back out of
        explicit PackedText(std::string_view text) : mLeft(text) {}

        void addStep(std::int32_t step);
        // Empty when all of them were 0
        const std::string& write() const { return mText; }

        // The next one, or 0 past the end
        std::int32_t takeStep();
        // Whether everything taken so far made sense, and nothing's left over
        [[nodiscard]] bool isGood() const { return mIsGood && mLeft.empty(); }

    private:
        void addNumber(std::uint32_t number);
        std::uint32_t takeNumber();

        std::string mText;
        std::string_view mLeft;
        std::uint32_t mZeros = 0; // In a row, just before, that haven't been written or taken yet
        bool mIsGood = true;
    };
}
