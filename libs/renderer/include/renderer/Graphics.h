#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>

struct SDL_Window;

// Draws with the graphics card, through SDL3 with Direct3D 12 or Vulkan, or straight through Vulkan. Each way has a folder
// of its own in src, and only one is built. It knows nothing of raylib or the engine.
//
// Things are named by numbers, 0 being none. Pictures keep OpenGL's layout: row 0 is the bottom one, and places in a
// target count from its bottom left. Shaders are the text that tools/build_shaders.py writes to .gpu files.
namespace renderer
{
    inline constexpr std::size_t MAX_INPUTS = 16; // To a vertex shader
    inline constexpr std::size_t MAX_TEXTURES = 20; // At once
    inline constexpr unsigned int WINDOW = 0; // The target that ends up on the screen

    enum class ScreenSync
    {
        WAIT, // Never faster than the screen, and never torn
        IGNORE
    };

    // Takes over the window's picture until close(). Uses fewer samples for each pixel when the card can't do that many.
    [[nodiscard]] bool open(SDL_Window* pWindow, int samples);
    void close();
    [[nodiscard]] bool isOpen();
    // Can be set before open()
    void setScreenSync(ScreenSync sync);
    // Puts the window's target on the screen
    void present();
    // Other windows of the same program, which only ever show the picture of a target. False when the card can't draw on
    // one. Close each before SDL does.
    [[nodiscard]] bool openWindow(SDL_Window* pWindow);
    void closeWindow(SDL_Window* pWindow);
    // Straight away, and without waiting for the screen, as present() has already done that
    void showInWindow(SDL_Window* pWindow, unsigned int target);
    // After the last of them in a frame, or some graphics drivers can leave them all standing still for half a second
    void finishWindows();

    enum class Format
    {
        RGBA8,
        SRGB8, // RGBA8, but the card takes the colours for sRGB
        R16F,
        RGBA16F,
        R32F,
        RGBA32F,
        BC1,
        BC2,
        BC3,
        DEPTH
    };

    struct TextureShape
    {
        int width = 0;
        int height = 0;
        Format format = Format::RGBA8;
        int levels = 1; // Smaller copies of it, counting itself
        int samples = 1;
        bool isCube = false; // Six square pictures
        bool isWritten = false; // Shaders can write to it, for Upscaler.h and compute shaders
    };

    // Where in a texture, in pixels
    struct Region
    {
        int x = 0;
        int y = 0;
        int width = 0;
        int height = 0;
        int level = 0;
        int face = 0;
    };

    enum class Filter
    {
        NEAREST,
        LINEAR
    };

    enum class Wrap
    {
        REPEAT,
        MIRROR,
        CLAMP
    };

    // How shaders read a texture
    struct Sampling
    {
        Filter shrink = Filter::NEAREST;
        Filter grow = Filter::NEAREST;
        Filter betweenLevels = Filter::NEAREST;
        bool usesLevels = false;
        Wrap wrapX = Wrap::REPEAT;
        Wrap wrapY = Wrap::REPEAT;
        int sharpness = 1; // Samples taken for surfaces seen at a slant
        float levelOffset = 0.0f;
        bool comparesDepth = false; // Gives how much of a spot is nearer than the stored depth

        bool operator==(const Sampling&) const = default;
    };

    [[nodiscard]] unsigned int makeTexture(const TextureShape& shape);
    void freeTexture(unsigned int texture);
    [[nodiscard]] TextureShape getShape(unsigned int texture);
    [[nodiscard]] std::size_t getNumBytes(Format format, int width, int height);
    void updateTexture(unsigned int texture, const Region& region, const void* pPixels);
    // Fills in the smaller copies from the full size, after adding them all when there are none
    [[nodiscard]] bool makeLevels(unsigned int texture);
    [[nodiscard]] Sampling getSampling(unsigned int texture);
    void setSampling(unsigned int texture, const Sampling& sampling);
    // Waits for the card, so it's for screenshots and the like. pPixels needs room for the full size.
    [[nodiscard]] bool readTexture(unsigned int texture, void* pPixels);

    // Reads a texture without waiting, a few frames after it's drawn. Makes room for one this large, or gives 0 when it
    // can't, as with SDL3.
    [[nodiscard]] unsigned int makeReader(std::size_t size);
    void freeReader(unsigned int reader);
    // The texture has to fit the reader
    [[nodiscard]] bool startReading(unsigned int reader, unsigned int texture);
    // Waits until everything drawn so far is done, so what's being read is there. It holds up the game.
    void waitForReaders();
    // The first so many bytes, or false until they're there
    [[nodiscard]] bool finishReading(unsigned int reader, void* pPixels, std::size_t size);

    enum class BufferUse
    {
        VERTICES,
        INDICES,
        SHARED // Compute shaders read and write it, and draws can take vertices or how much to draw from it
    };

    [[nodiscard]] unsigned int makeBuffer(BufferUse use, const void* pData, std::size_t size);
    void freeBuffer(unsigned int buffer);
    void updateBuffer(unsigned int buffer, const void* pData, std::size_t size, std::size_t offset);

    // Room for vertices that are only drawn in this frame
    struct Stream
    {
        unsigned char* pData = nullptr;
        unsigned int buffer = 0;
        std::size_t offset = 0;
    };
    [[nodiscard]] Stream streamVertices(std::size_t size);

    [[nodiscard]] unsigned int makeTarget();
    void freeTarget(unsigned int target);
    void attachColor(unsigned int target, unsigned int texture);
    void attachDepth(unsigned int target, unsigned int texture);
    [[nodiscard]] unsigned int getDepth(unsigned int target);
    [[nodiscard]] bool isComplete(unsigned int target);
    // Draws go here from now on
    void useTarget(unsigned int target);
    // What WINDOW means from now on, so that everything drawn to the window goes there instead. WINDOW puts it back.
    void setWindowStandIn(unsigned int target);
    [[nodiscard]] unsigned int getTarget();
    // Copies the bottom left of one target to a place in another, blending its samples
    void copyTarget(unsigned int from, unsigned int to, const Region& place);
    // A part of one depth texture that goes somewhere in another
    struct DepthPart
    {
        Region from;
        int x = 0;
        int y = 0;
    };
    // Between textures of the same format. False when it can't, as with SDL3.
    [[nodiscard]] bool copyDepth(unsigned int from, unsigned int to, std::span<const DepthPart> parts);
    // The colours of the target in use, as RGBA8. Waits for the card.
    [[nodiscard]] bool readTarget(int width, int height, unsigned char* pPixels);

    using Color = std::array<float, 4>;
    // All of the target in use, even outside the scissor
    void clear(const Color& color);

    [[nodiscard]] unsigned int makeShader(const char* pVertex, const char* pFragment);
    void freeShader(unsigned int shader);
    // -1 when the shader has no such thing
    [[nodiscard]] int findUniform(unsigned int shader, const char* pName);
    [[nodiscard]] int findInput(unsigned int shader, const char* pName);
    // Items of itemSize bytes, one after another. A texture's uniform takes the number of the place it's bound to.
    void setUniform(unsigned int shader, int uniform, const void* pItems, std::size_t itemSize, int count);

    // A texture for the shaders that read from this place
    void bindTexture(std::size_t place, unsigned int texture);

    enum class Primitive
    {
        LINES,
        TRIANGLES
    };

    enum class Cull
    {
        NONE,
        FRONT,
        BACK
    };

    enum class Factor : std::uint8_t
    {
        ZERO,
        ONE,
        SOURCE_COLOR,
        ONE_MINUS_SOURCE_COLOR,
        SOURCE_ALPHA,
        ONE_MINUS_SOURCE_ALPHA,
        TARGET_COLOR,
        ONE_MINUS_TARGET_COLOR,
        TARGET_ALPHA,
        ONE_MINUS_TARGET_ALPHA,
        SOURCE_ALPHA_SATURATED
    };

    enum class BlendOperation : std::uint8_t
    {
        ADD,
        SUBTRACT,
        REVERSE_SUBTRACT,
        LOWEST,
        HIGHEST
    };

    struct Blend
    {
        Factor sourceColor = Factor::SOURCE_ALPHA;
        Factor targetColor = Factor::ONE_MINUS_SOURCE_ALPHA;
        Factor sourceAlpha = Factor::SOURCE_ALPHA;
        Factor targetAlpha = Factor::ONE_MINUS_SOURCE_ALPHA;
        BlendOperation color = BlendOperation::ADD;
        BlendOperation alpha = BlendOperation::ADD;
    };

    // Compute shaders work things out for many threads at once, away from any drawing. They run in order with the draws, so
    // each sees what came before it. Running one ends the pass being drawn, which is slow on phones.
    [[nodiscard]] unsigned int makeComputeShader(const char* pText);
    void freeComputeShader(unsigned int shader);
    // By the names it has there, until they're given another. False when it has none by that name.
    [[nodiscard]] bool setComputeValue(unsigned int shader, const char* pName, const void* pItems, std::size_t itemSize, int count);
    [[nodiscard]] bool giveBuffer(unsigned int shader, const char* pName, unsigned int buffer);
    [[nodiscard]] bool giveTexture(unsigned int shader, const char* pName, unsigned int texture); // To read
    [[nodiscard]] bool givePicture(unsigned int shader, const char* pName, unsigned int texture); // To write, with TextureShape::isWritten
    // Enough groups for at least this many threads each way
    void compute(unsigned int shader, const std::array<std::uint32_t, 3>& threads);

    // Reads part of a shared buffer without waiting, as readers do for textures
    [[nodiscard]] unsigned int makeBufferReader(std::size_t size);
    void freeBufferReader(unsigned int reader);
    [[nodiscard]] bool startReadingBuffer(unsigned int reader, unsigned int buffer, std::size_t offset, std::size_t size);
    // False until it's there, and lends it to whatever takes it when it is. With a wait, that holds up the game until the card has done all it was told.
    [[nodiscard]] bool finishReadingBuffer(unsigned int reader, std::size_t size, bool waits, const std::function<void(const void* pFound)>& take);

    // For Upscaler.h: moves all that's drawn into one target by part of a pixel, and has its textures show finer detail than
    // its size calls for. SDL's kind only does the first.
    struct Shift
    {
        unsigned int target = 0;
        float x = 0.0f; // Pixels, from the bottom left
        float y = 0.0f;
        float levelOffset = 0.0f; // Of the textures that have smaller copies of themselves
    };

    // Everything about how to draw that stays set until it's changed
    struct DrawState
    {
        unsigned int shader = 0;
        Blend blend;
        bool isBlending = true;
        bool testsDepth = false;
        bool writesDepth = true;
        bool writesAlpha = true;
        bool isAlwaysInFront = false; // Whatever the depth says, though its own is still written
        bool isWireframe = false;
        bool followsRays = false; // See Rays.h
        Cull cull = Cull::BACK; // Fronts are counterclockwise
        bool hasScissor = false;
        Region scissor;
        Region viewport;
        Shift shift;
    };
    [[nodiscard]] DrawState& getState();

    enum class Element : std::uint8_t
    {
        NONE, // The same value for every vertex
        FLOAT,
        UBYTE,
        UBYTE_NORMALIZED
    };

    struct Input
    {
        Element element = Element::NONE;
        std::uint8_t count = 4;
        bool isPerCopy = false; // Moves on with each copy drawn rather than each vertex
        std::uint16_t stride = 0;
        unsigned int buffer = 0;
        std::size_t offset = 0;
    };

    struct Geometry
    {
        std::array<Input, MAX_INPUTS> inputs;
        unsigned int indices = 0;
    };

    enum class IndexSize
    {
        NONE, // Vertices are drawn in order
        TWO_BYTES,
        FOUR_BYTES
    };

    struct Draw
    {
        Primitive primitive = Primitive::TRIANGLES;
        IndexSize indexSize = IndexSize::NONE;
        std::uint32_t first = 0;
        std::uint32_t count = 0;
        std::uint32_t copies = 1;
        std::int32_t firstVertex = 0; // Added to every index
        // A shared buffer that says how much to draw instead: the count, the copies, and two zeros, each of 4 bytes
        unsigned int counts = 0;
        std::size_t countsOffset = 0;
    };

    // Values for the inputs a geometry leaves out, until they're changed
    void setConstantInput(std::size_t input, const Color& value);
    void draw(const Geometry& geometry, const Draw& what);
    // The corners of a vertex array made through rlgl, as many as a shared buffer says; see Draw::counts
    void drawCounted(unsigned int vertexArray, unsigned int counts, std::size_t offset);

    // How long the card takes, which SDL3 can't say
    [[nodiscard]] bool hasTimers();
    [[nodiscard]] unsigned int makeTimer();
    void freeTimer(unsigned int timer);
    // Only one can run at a time
    void beginTimer(unsigned int timer);
    // What the screen takes counts too, unless it's to stop right here
    void endTimer(bool isHere = false);
    // While one runs, what's drawn from here on counts as this part of it. It starts with part 0. The same part can come
    // again, and past a few dozen of these in a frame the rest count as the last.
    constexpr std::size_t MOST_TIMER_PARTS = 48;
    void splitTimer(std::size_t part);
    // False while the card hasn't finished what was timed. Fills in each part that there's room for.
    [[nodiscard]] bool readTimer(unsigned int timer, double& seconds, std::span<double> parts = {});
}
