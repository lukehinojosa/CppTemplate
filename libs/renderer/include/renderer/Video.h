#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

// H.264 video, made by a part of the graphics card that does nothing else, so drawing hardly slows down for it. Each
// picture only says what changed since the one before, but for whole ones. Only our own Vulkan renderer has any, on cards
// that can, and without it these do nothing.
namespace renderer
{
    struct VideoShape
    {
        int width = 0; // Even numbers
        int height = 0;
        int rate = 60; // Pictures a second, at about
        int bitsPerSecond = 0;
    };

    // Before open(), as a program that makes none has no use for that part of the card
    void setVideoWanted(bool isWanted);
    [[nodiscard]] bool hasVideo();

    // How a picture is laid out for it in a shared buffer. First come rows of how bright each pixel is, from the top, with a
    // byte each. Then half as many rows of a blue and a red byte for every two pixels.
    struct VideoLayout
    {
        int rowBytes = 0;
        int rows = 0; // Of brightness. Those past the picture's own are never seen.

        [[nodiscard]] std::size_t getSize() const { return (std::size_t)rowBytes * (std::size_t)rows * 3 / 2; }
    };
    [[nodiscard]] VideoLayout getVideoLayout(int width, int height);

    // Gives 0 when the card can't make one like that
    [[nodiscard]] unsigned int makeVideo(const VideoShape& shape);
    void freeVideo(unsigned int video);
    // The buffer can be written to again afterwards. False while enough others are on their way.
    [[nodiscard]] bool addPicture(unsigned int video, unsigned int buffer, bool isWhole);

    struct VideoPiece
    {
        std::vector<std::uint8_t> bytes; // None when it went wrong, and then the next has to be whole
        bool isWhole = false; // Can be shown without those before it
    };
    // The next picture in line, or false when it isn't there yet
    [[nodiscard]] bool takePiece(unsigned int video, VideoPiece& piece);
}
