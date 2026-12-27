#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include <core/Result.h>

#include "Color.h"
#include "Texture.h"

namespace engine
{
    // A drawing with everything that Aseprite keeps in its files: layers, frames, named moves and a palette. It can be changed
    // and written again, with what isn't used here just as it was. Copies are cheap, as they share their pixels.
    struct LayeredPicture
    {
        // As its kind has it: a colour, a grey with how solid it is, or a place in the palette
        using Pixel = std::uint32_t;

        enum class Kind // By how many bits a pixel takes in the file
        {
            NUMBERS = 8,
            GRAYS = 16,
            COLORS = 32
        };

        // A part of the file that's only kept, such as a note
        struct KeptPart
        {
            int kind = 0;
            std::vector<unsigned char> bytes{};
        };

        struct Pixels
        {
            int width = 0;
            int height = 0;
            std::vector<Pixel> values{}; // Row by row from the top left
            std::vector<unsigned char> tiles{}; // How the file has them if they're made of tiles, or empty

            Pixel get(int x, int y) const { return values[(std::size_t)y * (std::size_t)width + (std::size_t)x]; }
        };

        struct Layer
        {
            enum class Sort
            {
                PICTURE,
                GROUP, // Has those after it that are deeper
                TILES
            };

            std::string name{};
            Sort sort = Sort::PICTURE;
            int depth = 0; // How many groups it's in
            int mixing = 0; // How it goes over what's below, as Aseprite numbers the ways to
            int strength = 255;
            unsigned int flags = SHOWN | CHANGEABLE;
            std::uint32_t tiles = 0; // The number of its set, if it's made of them
            std::vector<unsigned char> id{};
            std::vector<KeptPart> kept{};

            static constexpr unsigned int SHOWN = 1;
            static constexpr unsigned int CHANGEABLE = 2;
            static constexpr unsigned int BACKGROUND = 8; // Nothing in it is see-through
            static constexpr unsigned int GUIDE = 64; // Only to draw over, so it's never in the game
            [[nodiscard]] bool has(unsigned int flag) const { return (flags & flag) != 0; }
        };

        // What some layers are made of. Each tile looks the same wherever it is, and the first is always empty.
        struct TileSet
        {
            int width = 0; // Of each, in pixels
            int height = 0;
            std::shared_ptr<const std::vector<Pixel>> pValues{}; // One tile after another
            bool isChanged = false; // Since the file was read

            int getCount() const { return pValues != nullptr && width > 0 && height > 0 ? (int)(pValues->size() / ((std::size_t)width * (std::size_t)height)) : 0; }
        };

        // One layer's part of one frame. Several frames of a layer with the same pixels, in memory, are linked.
        struct Cel
        {
            int layer = 0;
            int x = 0;
            int y = 0;
            int strength = 255;
            int order = 0; // Further up or down than its layer, by so many
            std::shared_ptr<const Pixels> pPixels{};
            std::vector<KeptPart> kept{};
        };

        struct PaletteColor
        {
            Color color = BLACK;
            std::string name{};
        };

        struct Frame
        {
            int milliseconds = 100;
            std::vector<Cel> cels{};
            std::vector<PaletteColor> palette{}; // From this one on, or empty for as before
            std::vector<KeptPart> kept{};
        };

        // Some of the frames as something with a name, such as "walk"
        struct Tag
        {
            enum class Direction
            {
                FORWARD,
                REVERSE,
                PINGPONG,
                PINGPONG_REVERSE
            };

            std::string name{};
            int from = 0;
            int to = 0;
            Direction direction = Direction::FORWARD;
            int repeats = 0; // Or 0 for on and on
            Color color = BLACK;
            std::vector<KeptPart> kept{};
        };

        // What to have in a flat picture of it
        struct Part
        {
            int x = 0;
            int y = 0;
            int width = 0;
            int height = 0;
        };

        LayeredPicture() = default;
        // One empty layer and frame, with a palette to begin with
        LayeredPicture(int width, int height);
        // The same with a picture in it
        explicit LayeredPicture(const Image& picture);

        static constexpr std::size_t ALL = std::numeric_limits<std::size_t>::max();
        // From any thread. Only the first few frames when that's all that's needed.
        static core::Result<LayeredPicture> read(std::span<const unsigned char> bytes, std::size_t most = ALL);
        static core::Result<LayeredPicture> read(const std::string& path, std::size_t most = ALL);
        // As one of Aseprite's files
        std::vector<unsigned char> write() const;
        [[nodiscard]] static bool isOne(std::string_view path);

        // A frame as it looks. Layers that are hidden aren't seen, and those to draw over only when they're asked for.
        Image mix(std::size_t frame, bool hasGuides = false) const;
        // The same for only a part of it, into a picture that's as large as the drawing
        void mixPart(Image& into, std::size_t frame, const Part& part, bool hasGuides = false) const;
        // Whether each layer is, with the groups it's in
        std::vector<bool> listShown(bool hasGuides) const;

        // In the order they're drawn, from the back
        std::vector<const Cel*> listCels(std::size_t frame) const;
        // Null when there's nothing
        const Cel* findCel(std::size_t frame, int layer) const;
        Cel* findCel(std::size_t frame, int layer);

        // Has a layer that's made of tiles look like this in a frame, with that corner of it there. That changes the tiles, and so
        // everywhere they are. Where there were none it makes new ones.
        void changeTiles(std::size_t frame, int layer, const Pixels& wanted, int x, int y);
        [[nodiscard]] bool canChangeTiles(int layer) const; // Their pixels may be in another file

        // The one a frame goes by
        const std::vector<PaletteColor>& getPalette(std::size_t frame) const;
        Color getColor(Pixel value, std::size_t frame, bool isBackground = false) const;
        // The nearest there is to a colour
        Pixel findPixel(Color color, std::size_t frame) const;
        // Where there's nothing
        Pixel getClear() const { return kind == Kind::NUMBERS ? clear : 0; }

        int width = 0;
        int height = 0;
        Kind kind = Kind::COLORS;
        Pixel clear = 0; // The place in the palette that stands for nothing
        std::vector<Layer> layers; // From the back
        std::vector<Frame> frames;
        std::vector<Tag> tags;
        std::map<std::uint32_t, TileSet> tileSets; // By number
        std::vector<KeptPart> kept; // About all of it
        static constexpr std::size_t START_SIZE = 128;
        std::array<unsigned char, START_SIZE> start{}; // Of the file, for what else is in it

    private:
        // In every frame that's linked to it
        void replaceCel(std::size_t frame, const Cel& cel, const std::shared_ptr<const Pixels>& pOld);
        // Everything that's made of a set, as it is now
        void drawTiles(std::uint32_t number);
    };
}
