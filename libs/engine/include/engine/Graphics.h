#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>
#include <vector>

#include "Math.h"

struct SDL_Window;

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

    // Everything drawn to the window goes here instead until this is called with nothing. False where it can't.
    [[nodiscard]] bool setWindowStandIn(unsigned int framebuffer);

    // Whether the program can have other windows beside the main one, which each show what was drawn to a framebuffer
    [[nodiscard]] bool canOpenWindows();
    [[nodiscard]] bool openWindow(SDL_Window* pWindow);
    void closeWindow(SDL_Window* pWindow); // Before SDL closes it
    void showInWindow(SDL_Window* pWindow, unsigned int framebuffer);
    void finishWindows(); // After the last of those in a frame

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
    // Up to two shared buffers that shaders following rays can read, even those that draw. rays.hlsli says where they are.
    void setRayBuffers(std::span<const unsigned int> buffers);
    // Shaders that can follow rays do so in what's drawn and computed from now on
    void followRays(bool areFollowed);

    // A part of one depth texture that goes somewhere in another, both in pixels
    struct DepthPart
    {
        int fromX = 0;
        int fromY = 0;
        int x = 0;
        int y = 0;
        int size = 0; // Each way
    };
    // False where it can't be done, which is where there are no readers either
    [[nodiscard]] bool copyDepth(unsigned int from, unsigned int to, std::span<const DepthPart> parts);

    // Reads a texture a few frames after it's drawn, without waiting for it. Gives 0 where there are no rays either.
    [[nodiscard]] unsigned int makeReader(std::size_t size);
    void freeReader(unsigned int reader);
    [[nodiscard]] bool startReading(unsigned int reader, unsigned int texture);
    // Waits until everything drawn so far is done, so what's being read is there. It holds up the game.
    void waitForReaders();
    // The first so many bytes, or false until they're there
    [[nodiscard]] bool finishReading(unsigned int reader, void* pPixels, std::size_t size);

    // Compute shaders work things out for many threads at once, away from drawing. ComputeShader.h is the easy way to use
    // them. Browsers and the oldest cards and phones have none, and there the rest of these do nothing.
    [[nodiscard]] bool hasCompute();
    [[nodiscard]] unsigned int makeComputeShader(const char* pText); // Gives 0 when there's a mistake in it
    void freeComputeShader(unsigned int shader);
    // By the names it has there, until they're given another. False when it has none by that name.
    [[nodiscard]] bool setComputeValue(unsigned int shader, const char* pName, const void* pItems, std::size_t itemSize, int count);
    [[nodiscard]] bool giveBuffer(unsigned int shader, const char* pName, unsigned int buffer);
    [[nodiscard]] bool giveTexture(unsigned int shader, const char* pName, unsigned int texture);
    [[nodiscard]] bool givePicture(unsigned int shader, const char* pName, unsigned int picture); // From makeComputePicture()
    // Enough groups for at least this many threads each way. What was drawn before is done first.
    void compute(unsigned int shader, const std::array<std::uint32_t, 3>& threads);
    // Shaders can write to these, and draws can take corners from them. All zeros when it isn't given anything.
    [[nodiscard]] unsigned int makeSharedBuffer(const void* pData, std::size_t size);
    void updateSharedBuffer(unsigned int buffer, const void* pData, std::size_t offset, std::size_t size);
    void freeSharedBuffer(unsigned int buffer);
    [[nodiscard]] unsigned int makeComputePicture(Part size, Colors colors);
    void freeComputePicture(unsigned int picture);
    // Reads part of a shared buffer a few frames later, or at once by holding up the game
    [[nodiscard]] unsigned int makeBufferReader(std::size_t size);
    void freeBufferReader(unsigned int reader);
    [[nodiscard]] bool startReadingBuffer(unsigned int reader, unsigned int buffer, std::size_t offset, std::size_t size);
    [[nodiscard]] bool finishReadingBuffer(unsigned int reader, std::size_t size, bool waits, const std::function<void(const void* pFound)>& take);
    // The triangles of a vertex array, with the shader in use. A shared buffer says how much: the corners, the copies, and
    // two zeros.
    void drawCounted(unsigned int vertexArray, unsigned int counts, std::size_t offset);

    // H.264 video, made by a part of the graphics card that does nothing else. Each picture only says what changed since the
    // one before, but for whole ones. Only our own Vulkan renderer has any, on cards that can, and without it these do nothing.
    struct VideoShape
    {
        int width = 0; // Even numbers
        int height = 0;
        int rate = 60; // Pictures a second, at about
        int bitsPerSecond = 0;
    };
    // Before the window opens, as a program that makes none has no use for that part of the card
    void setVideoWanted(bool isWanted);
    [[nodiscard]] bool hasVideo();
    // Gives 0 when the card can't make one like that
    [[nodiscard]] unsigned int makeVideo(const VideoShape& shape);
    void freeVideo(unsigned int video);
    // From a shared buffer, laid out as renderer/Video.h says: in rows of a whole number of 16 pixels each, and as many rows
    // as fill 16 as well. False while enough others are on their way.
    [[nodiscard]] bool addPicture(unsigned int video, unsigned int buffer, bool isWhole);
    // The next picture in line, or false when it isn't there yet. With no bytes it went wrong, and the next has to be whole.
    [[nodiscard]] bool takePicture(unsigned int video, std::vector<std::uint8_t>& bytes, bool& isWhole);

    // What makes a full-size picture out of a smaller one and those before it. Only our own Vulkan renderer on Windows has
    // any, and without them these do nothing.
    enum class UpscalerKind : std::uint8_t
    {
        DLSS, // NVIDIA's, for its RTX cards
        XESS, // Intel's, for most newer cards
        FSR // AMD's, for nearly any card
    };
    inline constexpr std::size_t UPSCALER_KINDS = 3;
    enum class Readiness : std::uint8_t
    {
        NEVER,
        SOON,
        READY
    };
    // Starts it in the background the first time, as some take seconds. Cheap after that, so ask every frame.
    [[nodiscard]] Readiness startUpscaler(UpscalerKind kind);
    // Whether the graphics card is of a sort it's for, without starting it
    [[nodiscard]] bool mayUpscale(UpscalerKind kind);
    // Whether it can also clean up the grain of rays, once it's ready
    [[nodiscard]] bool canCleanRays(UpscalerKind kind);
    // The one from whoever made the graphics card, though it may not work on it
    [[nodiscard]] UpscalerKind findOwnUpscaler();
    // With its version, once it's ready
    [[nodiscard]] const char* getUpscalerName(UpscalerKind kind);
    // For one view, whose finished picture is this large. Gives 0 when it can't, and it's not ready at once either.
    [[nodiscard]] unsigned int makeUpscaler(UpscalerKind kind, Part size, Colors colors);
    // One that cleans up rays as well, only ever from pictures of the size drawn
    [[nodiscard]] unsigned int makeRayCleaner(UpscalerKind kind, Part size, Part drawn);
    void freeUpscaler(unsigned int upscaler);
    [[nodiscard]] Readiness getUpscaler(unsigned int upscaler);
    // Somewhere for one to put its picture
    [[nodiscard]] unsigned int makeUpscaled(Part size, Colors colors);

    // What cleaning up rays takes to know of surfaces
    struct SurfacePictures
    {
        unsigned int diffuse = 0; // How much of each colour they scatter
        unsigned int mirror = 0; // And reflect, as seen from here
        unsigned int normals = 0; // In the world, with the roughness last
        unsigned int reflected = 0; // How many metres away what's in the mirror is, or 0 where it's not one
        Matrix toEye{};
        Matrix toPicture{}; // From the eye
    };

    struct Upscale
    {
        unsigned int color = 0;
        unsigned int depth = 0;
        unsigned int motion = 0; // From where each pixel is now to where it was, as a share of the picture
        unsigned int output = 0;
        Part size; // What was drawn, in the bottom left of each
        std::array<float, 2> shift{}; // See shiftDrawing()
        float seconds = 0.0f; // Since the last one
        float nearest = 0.0f; // What the camera sees between, and how much of it from bottom to top, in radians
        float farthest = 0.0f;
        float angle = 0.0f;
        bool isNew = false; // It looks nothing like the last one
        SurfacePictures surfaces; // For makeRayCleaner(), which wants colours as amounts of light too
    };
    [[nodiscard]] bool upscale(unsigned int upscaler, const Upscale& what);
    // Moves all that's drawn into one framebuffer by part of a pixel, and has its textures show finer detail, where 1 is
    // twice as fine. 0 for the framebuffer goes back to normal.
    void shiftDrawing(unsigned int framebuffer, float x, float y, float finer);

    // Some browsers have no timers
    [[nodiscard]] bool hasTimers();
    [[nodiscard]] bool makeTimers(unsigned int* pTimers, std::size_t count);
    void freeTimers(const unsigned int* pTimers, std::size_t count);
    // Only one can run at a time
    void beginTimer(unsigned int timer);
    // What the screen takes counts too, unless it's to stop right here
    void endTimer(bool isHere = false);
    // While one runs, what's drawn from here on counts as this part of it, from part 0 that it starts with. Only our own
    // Vulkan renderer can.
    constexpr std::size_t MOST_TIMER_PARTS = 48;
    [[nodiscard]] bool canSplitTimers();
    void splitTimer(std::size_t part);
    // False while the card hasn't finished what was timed. Fills in each part that there's room for.
    [[nodiscard]] bool readTimer(unsigned int timer, double& seconds, std::span<double> parts = {});
}
