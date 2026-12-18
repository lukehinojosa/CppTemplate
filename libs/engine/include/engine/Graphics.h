#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

// What the engine needs of the graphics card that raylib doesn't offer. Each graphics library answers all of it in a
// file of its own, and only one is built. Nothing else may call the library directly, and no raylib types belong here.
namespace engine::graphics
{
    enum class Colors
    {
        PLAIN,
        SRGB, // What headsets want. The colours themselves are the same.
        UNBOUNDED // They can be brighter than white
    };

    // Somewhere to draw with several samples for each pixel. Its framebuffer is 0 when there's none.
    struct SmoothTarget
    {
        unsigned int framebuffer = 0;
        unsigned int color = 0;
        unsigned int depth = 0;
    };

    // Part of a picture, in pixels
    struct Part
    {
        int width = 0;
        int height = 0;
    };

    // Uses fewer samples when the card can't do that many
    [[nodiscard]] bool makeSmoothTarget(SmoothTarget& target, Part size, int samples, Colors colors);
    void freeSmoothTarget(SmoothTarget& target);
    // Blends the samples of its bottom left corner into another framebuffer, at a place counted from the bottom left
    void copySmoothTarget(const SmoothTarget& from, unsigned int framebuffer, Part size, int x, int y);

    // Reading this depth texture gives how much of a spot is lit instead of a depth, smoothed between texels
    void compareDepthWhenRead(unsigned int depthTexture);

    // Makes smaller copies of what a texture now holds, and has it read from those when it's shrunk
    void smoothWhenShrunk(unsigned int texture);

    // Whether what's drawn changes how solid the picture it's drawn on is
    void allowOpacity(bool isAllowed);

    // Puts a framebuffer around a texture the headset made, and sets the texture up for drawing in the window too.
    // Gives 0 when the card won't draw into it.
    [[nodiscard]] unsigned int wrapHeadsetTexture(unsigned int texture);
    void freeFramebuffers(const unsigned int* pFramebuffers, std::size_t count);

    // Whether it can follow rays of light through everything solid, which takes a newer card and our own Vulkan renderer.
    // Without, the rest of these do nothing.
    [[nodiscard]] bool hasRays();

    // One thing for rays to meet
    struct RaySolid
    {
        std::array<float, 12> place{}; // Three rows, from its own space to the world
        unsigned int shape = 0;
        std::uint32_t marks = 0; // Whatever the shaders make of it
        std::uint8_t groups = 0xff; // Rays say which of the eight they can meet
        bool hasHoles = false; // Its picture says where
        std::array<unsigned int, 5> textures{}; // Its colour, roughness, metalness, glow and bumps, 0 being none
        std::array<float, 4> color{};
        std::array<float, 4> numbers{};
        std::array<float, 4> glow{};
    };
    // The triangles of a vertex array, freed along with it. Moving ones can be updated once their corners have moved.
    [[nodiscard]] unsigned int findRayShape(unsigned int vertexArray, int vertices, int indices, bool isMoving);
    void updateRayShape(unsigned int shape);
    void setRayScene(std::span<const RaySolid> solids);
    // Shaders that can follow rays do so in what's drawn from now on
    void followRays(bool areFollowed);

    // Reads a texture a few frames after it's drawn, without waiting for it. Gives 0 where there are no rays either.
    [[nodiscard]] unsigned int makeReader(std::size_t size);
    void freeReader(unsigned int reader);
    [[nodiscard]] bool startReading(unsigned int reader, unsigned int texture);
    // The first so many bytes, or false until they're there
    [[nodiscard]] bool finishReading(unsigned int reader, void* pPixels, std::size_t size);

    // Some browsers have no timers
    [[nodiscard]] bool hasTimers();
    [[nodiscard]] bool makeTimers(unsigned int* pTimers, std::size_t count);
    void freeTimers(const unsigned int* pTimers, std::size_t count);
    // Only one can run at a time
    void beginTimer(unsigned int timer);
    void endTimer();
    // False while the card hasn't finished what was timed
    [[nodiscard]] bool readTimer(unsigned int timer, double& seconds);
}
