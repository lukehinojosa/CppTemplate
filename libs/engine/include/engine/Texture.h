#pragma once

#include <cstddef>
#include <span>
#include <string>
#include <vector>

#include "Color.h"
#include "Math.h"
#include "TextureHandle.h"

namespace engine
{
    // A picture in ordinary memory, for changing pixel by pixel before it becomes a Texture. Needs no window.
    class Image
    {
    public:
        Image() = default;
        Image(int width, int height, Color fill);
        // Empty when the file is missing or isn't a picture
        explicit Image(const std::string& path);

        [[nodiscard]] bool isEmpty() const { return mPixels.empty(); }
        int getWidth() const { return mWidth; }
        int getHeight() const { return mHeight; }
        // Row by row from the top left
        std::span<Color> getPixels() { return mPixels; }
        std::span<const Color> getPixels() const { return mPixels; }
        Color getPixel(int x, int y) const;
        // Does nothing outside the picture
        void setPixel(int x, int y, Color color);

        // These replace what's there, so a see-through colour cuts a hole
        void fillCircle(int x, int y, int radius, Color color);
        // The corners can go either way round
        void fillTriangle(Vector2 a, Vector2 b, Vector2 c, Color color);

        void resize(int width, int height);
        // Puts another picture in place of what's there, with its top left at a spot. What's past an edge is left off.
        void paste(const Image& other, int x, int y);
        // Only what's inside, which is less when some of it is past an edge
        Image getPart(int x, int y, int width, int height) const;
        // As the kind of file its name ends with, such as .png
        [[nodiscard]] bool save(const std::string& path) const;

    private:
        std::vector<Color> mPixels;
        int mWidth = 0;
        int mHeight = 0;
    };

    // What a picture on the graphics card shows, read back, which holds everything up for a moment. The rows of one that
    // was drawn to are from the bottom up. Empty if it can't be read.
    Image readPicture(const TextureHandle& picture, bool isBottomUp);

    enum class PixelKind
    {
        COLOR, // Four bytes: red, green, blue and how solid it is
        GRAY // One byte
    };

    enum class Smoothing
    {
        NONE, // Sharp squares when enlarged, for pixel art
        SMOOTH,
        MIPMAPS // Also clean when shrunk or far away, for a third more memory
    };

    // A picture on the graphics card, freed with this object. Load it after the window opens.
    class Texture
    {
    public:
        Texture() = default;
        explicit Texture(const std::string& path);
        explicit Texture(const Image& image);
        // Black until it's updated
        Texture(int width, int height, PixelKind kind);
        // Takes over one the graphics card already has, to free it
        explicit Texture(const TextureHandle& made) : mHandle(made) {}
        ~Texture();
        Texture(Texture&& other) noexcept;
        Texture& operator=(Texture&& other) noexcept;

        [[nodiscard]] bool isLoaded() const { return mHandle.id != 0; }
        int getWidth() const { return mHandle.width; }
        int getHeight() const { return mHandle.height; }
        // For drawing with. Don't keep it longer than the texture.
        const TextureHandle& getHandle() const { return mHandle; }

        // Replaces every pixel, row by row from the top left
        void update(std::span<const std::byte> pixels);
        // Only some of them, from there on
        void updatePart(int x, int y, int width, int height, std::span<const Color> pixels);
        void setSmoothing(Smoothing smoothing);
        // Past its edges, start again instead of stretching the last pixels
        void setRepeating(bool isRepeating);
        // Shows the file again when it's edited while the game runs, as one made from a path does anyway
        void reloadWhenEdited(const std::string& path);

    private:
        TextureHandle mHandle{};
    };
}
