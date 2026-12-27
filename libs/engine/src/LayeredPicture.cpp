#include "engine/LayeredPicture.h"

#include <algorithm>
#include <iterator>
#include <limits>
#include <utility>

#include "AsepriteMixing.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int PIXEL_ACROSS = 34; // Where a file's start has how wide its pixels are
        constexpr int GRID = 40;

        // Enough of each kind to draw most things with, from dark to light
        constexpr std::array<std::uint32_t, 32> FIRST_COLORS = {
            0x14141b, 0x34343f, 0x5c5d6b, 0x8c8f9c, 0xc3c7cf, 0xffffff, 0x2f1b1a, 0x543029,
            0x7d4b34, 0xa87048, 0xd19a66, 0xf0c496, 0xffe4c4, 0x4a1d3f, 0x86336a, 0xc4569a,
            0xf295bd, 0x661420, 0xa8242f, 0xdb4238, 0xf07a35, 0xf9ae3d, 0xfed95c, 0xfff4b0,
            0x123c2e, 0x1f6b3f, 0x46a045, 0x9bd15a, 0x1c2a5e, 0x2d55b0, 0x3f94e6, 0x86dcf5
        };

        std::vector<LayeredPicture::PaletteColor> makePalette()
        {
            std::vector<LayeredPicture::PaletteColor> palette;
            palette.reserve(FIRST_COLORS.size());
            for (const std::uint32_t each : FIRST_COLORS)
            {
                palette.push_back({ { (unsigned char)(each >> 16u), (unsigned char)((each >> 8u) & 255u), (unsigned char)(each & 255u), 255 } });
            }
            CORE_ASSERT(palette.size() == FIRST_COLORS.size());
            return palette;
        }

        int measure(Color one, Color other)
        {
            const int r = one.r - other.r;
            const int g = one.g - other.g;
            const int b = one.b - other.b;
            const int a = one.a - other.a;
            return r * r * 3 + g * g * 4 + b * b * 2 + a * a * 4; // As green is seen best
        }

        Color convert(const LayeredPicture& picture, LayeredPicture::Pixel value, const std::vector<LayeredPicture::PaletteColor>& palette, bool isBackground)
        {
            const unsigned char low = (unsigned char)(value & 255u);
            const unsigned char next = (unsigned char)((value >> 8u) & 255u);
            if (picture.kind == LayeredPicture::Kind::COLORS)
            {
                return { low, next, (unsigned char)((value >> 16u) & 255u), (unsigned char)(value >> 24u) };
            }
            if (picture.kind == LayeredPicture::Kind::GRAYS)
            {
                return { low, low, low, next };
            }
            return value == picture.clear && !isBackground ? BLANK : value < palette.size() ? palette[value].color : BLACK;
        }
    }

    LayeredPicture::LayeredPicture(int across, int down) : width(across), height(down)
    {
        constexpr unsigned char GRID_SIZE = 16;
        CORE_ASSERT(across > 0 && down > 0);
        start[PIXEL_ACROSS] = 1;
        start[PIXEL_ACROSS + 1] = 1;
        start[GRID] = GRID_SIZE;
        start[GRID + 2] = GRID_SIZE;
        layers.push_back({ .name = "Layer 1" });
        frames.push_back({ .palette = makePalette() });
        CORE_ASSERT(layers.size() == 1 && frames.size() == 1);
    }

    LayeredPicture::LayeredPicture(const Image& picture) : LayeredPicture(picture.getWidth(), picture.getHeight())
    {
        const std::span<const Color> from = picture.getPixels();
        const std::shared_ptr<Pixels> pPixels = std::make_shared<Pixels>(Pixels{ .width = width, .height = height });
        pPixels->values.reserve(from.size());
        std::transform(from.begin(), from.end(), std::back_inserter(pPixels->values), [this](const Color& pixel) { return findPixel(pixel, 0); });
        CORE_ASSERT(pPixels->values.size() == (std::size_t)width * (std::size_t)height);
        frames.front().cels.push_back({ .pPixels = pPixels });
    }

    bool LayeredPicture::isOne(std::string_view path)
    {
        return path.ends_with(".aseprite") || path.ends_with(".ase");
    }

    std::vector<bool> LayeredPicture::listShown(bool hasGuides) const
    {
        std::vector<bool> shown;
        std::vector<bool> groups; // Whether each that the last one was inside is shown, outermost first
        for (const Layer& layer : layers)
        {
            groups.resize(std::min((std::size_t)std::max(layer.depth, 0), groups.size()));
            const bool isInShown = std::find(groups.begin(), groups.end(), false) == groups.end();
            const bool isShown = layer.has(Layer::SHOWN) && (hasGuides || !layer.has(Layer::GUIDE));
            shown.push_back(isShown && isInShown);
            if (layer.sort == Layer::Sort::GROUP)
            {
                groups.push_back(isShown);
            }
        }
        CORE_ASSERT(shown.size() == layers.size());
        return shown;
    }

    std::vector<const LayeredPicture::Cel*> LayeredPicture::listCels(std::size_t frame) const
    {
        std::vector<const Cel*> cels;
        CORE_ASSERT(frame < frames.size());
        for (const Cel& cel : frames[frame].cels)
        {
            cels.push_back(&cel);
        }
        std::stable_sort(cels.begin(), cels.end(), [](const Cel* pOne, const Cel* pOther) { return std::pair(pOne->layer + pOne->order, pOne->order) < std::pair(pOther->layer + pOther->order, pOther->order); });
        CORE_ASSERT(cels.size() == frames[frame].cels.size());
        return cels;
    }

    const LayeredPicture::Cel* LayeredPicture::findCel(std::size_t frame, int layer) const
    {
        CORE_ASSERT(frame < frames.size());
        const std::vector<Cel>& cels = frames[frame].cels;
        const std::vector<Cel>::const_iterator it = std::find_if(cels.begin(), cels.end(), [layer](const Cel& cel) { return cel.layer == layer; });
        return it != cels.end() ? &*it : nullptr;
    }

    LayeredPicture::Cel* LayeredPicture::findCel(std::size_t frame, int layer)
    {
        return const_cast<Cel*>(std::as_const(*this).findCel(frame, layer));
    }

    const std::vector<LayeredPicture::PaletteColor>& LayeredPicture::getPalette(std::size_t frame) const
    {
        static const std::vector<PaletteColor> NONE;
        CORE_ASSERT(frame < frames.size());
        for (std::size_t i = frame + 1; i > 0; i--)
        {
            if (!frames[i - 1].palette.empty())
            {
                return frames[i - 1].palette;
            }
        }
        return NONE;
    }

    Color LayeredPicture::getColor(Pixel value, std::size_t frame, bool isBackground) const
    {
        CORE_ASSERT(frame < frames.size());
        return convert(*this, value, getPalette(frame), isBackground);
    }

    LayeredPicture::Pixel LayeredPicture::findPixel(Color color, std::size_t frame) const
    {
        constexpr int HALF = 128;
        CORE_ASSERT(frame < frames.size());
        if (color.a == 0 || (kind == Kind::NUMBERS && color.a < HALF))
        {
            return getClear();
        }
        if (kind == Kind::COLORS)
        {
            return (Pixel)color.r | ((Pixel)color.g << 8u) | ((Pixel)color.b << 16u) | ((Pixel)color.a << 24u);
        }
        if (kind == Kind::GRAYS)
        {
            const int gray = (color.r * 299 + color.g * 587 + color.b * 114 + 500) / 1000;
            return (Pixel)gray | ((Pixel)color.a << 8u);
        }
        const std::vector<PaletteColor>& palette = getPalette(frame);
        Pixel nearest = clear;
        int least = std::numeric_limits<int>::max();
        for (std::size_t i = 0; i < std::min<std::size_t>(palette.size(), 256); i++)
        {
            const int away = measure(palette[i].color, color);
            if (i != clear && away < least)
            {
                nearest = (Pixel)i;
                least = away;
            }
        }
        return nearest;
    }

    void LayeredPicture::mixPart(Image& into, std::size_t frame, const Part& part, bool hasGuides) const
    {
        if (!CORE_ASSERT(into.getWidth() == width && into.getHeight() == height) || !CORE_ASSERT(frame < frames.size()))
        {
            return;
        }
        const int left = std::max(part.x, 0);
        const int right = std::min(part.x + part.width, width);
        const int top = std::max(part.y, 0);
        const int bottom = std::min(part.y + part.height, height);
        const std::span<Color> places = into.getPixels();
        for (int y = top; y < bottom && left < right; y++)
        {
            std::fill_n(places.begin() + (std::ptrdiff_t)y * width + left, right - left, BLANK);
        }
        const std::vector<bool> shown = listShown(hasGuides);
        const std::vector<PaletteColor>& palette = getPalette(frame);
        for (const Cel* pCel : listCels(frame))
        {
            const Layer& layer = layers[(std::size_t)pCel->layer];
            if (!shown[(std::size_t)pCel->layer] || pCel->pPixels == nullptr)
            {
                continue;
            }
            const Pixels& pixels = *pCel->pPixels;
            const int strength = pCel->strength * layer.strength / 255;
            for (int y = std::max(top, pCel->y); y < std::min(bottom, pCel->y + pixels.height); y++)
            {
                for (int x = std::max(left, pCel->x); x < std::min(right, pCel->x + pixels.width); x++)
                {
                    Color& place = places[(std::size_t)y * (std::size_t)width + (std::size_t)x];
                    place = mixOver(place, convert(*this, pixels.get(x - pCel->x, y - pCel->y), palette, layer.has(Layer::BACKGROUND)), layer.mixing, strength);
                }
            }
        }
    }

    Image LayeredPicture::mix(std::size_t frame, bool hasGuides) const
    {
        Image mixed(width, height, BLANK);
        mixPart(mixed, frame, { 0, 0, width, height }, hasGuides);
        CORE_ASSERT(!mixed.isEmpty());
        return mixed;
    }
}
