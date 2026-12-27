#include <algorithm>
#include <array>
#include <iterator>
#include <map>
#include <numeric>
#include <utility>

#include <core/Assert.h>

#include "editor/Artwork.h"

// A drawing's layers, frames, moves and palette
namespace editor
{
    using Done = Artwork::Done;
    using Layer = Artwork::Picture::Layer;
    using Cel = Artwork::Picture::Cel;
    using Pixels = Artwork::Picture::Pixels;
    using Tag = Artwork::Picture::Tag;

    namespace
    {
        constexpr int MOST_FRAMES = 4096;

        // For the moves in the timeline, one after another
        constexpr std::array<engine::Color, 6> MOVE_COLORS = { { { 76, 153, 92, 255 }, { 196, 120, 52, 255 }, { 126, 92, 184, 255 }, { 64, 128, 196, 255 }, { 190, 76, 92, 255 }, { 84, 160, 160, 255 } } };
    }

    int Artwork::countBlock(int layer) const
    {
        CORE_ASSERT(layer >= 0 && layer < (int)mPicture.layers.size());
        const int depth = mPicture.layers[(std::size_t)layer].depth;
        int end = layer + 1;
        // Bounded: by the number of layers
        while (end < (int)mPicture.layers.size() && mPicture.layers[(std::size_t)end].depth > depth)
        {
            end++;
        }
        CORE_ASSERT(end > layer);
        return end - layer;
    }

    void Artwork::arrangeLayers(const std::vector<int>& order)
    {
        std::vector<Layer> layers;
        std::vector<int> places(mPicture.layers.size(), -1); // Where each one is now
        CORE_ASSERT(!order.empty());
        for (const int layer : order)
        {
            places[(std::size_t)layer] = (int)layers.size();
            layers.push_back(mPicture.layers[(std::size_t)layer]);
        }
        mPicture.layers = std::move(layers);
        for (Picture::Frame& frame : mPicture.frames)
        {
            std::for_each(frame.cels.begin(), frame.cels.end(), [&places](Cel& cel) { cel.layer = places[(std::size_t)cel.layer]; });
            std::erase_if(frame.cels, [](const Cel& cel) { return cel.layer < 0; });
        }
        mLifted.reset();
        CORE_ASSERT(mPicture.layers.size() == order.size());
    }

    void Artwork::addLayer(const std::string& name)
    {
        drop();
        const int place = mLayer + countBlock(mLayer);
        const Layer made = { .name = name.empty() ? "Layer " + std::to_string(mPicture.layers.size() + 1) : name, .depth = getChosenLayer().depth };
        mPicture.layers.insert(mPicture.layers.begin() + place, made);
        for (Picture::Frame& frame : mPicture.frames)
        {
            std::for_each(frame.cels.begin(), frame.cels.end(), [place](Cel& cel) { cel.layer += cel.layer >= place ? 1 : 0; });
        }
        mLifted.reset();
        mLayer = place;
        keep("Add a Layer");
        CORE_ASSERT(mLayer == place);
        CORE_ASSERT(!getChosenLayer().name.empty());
    }

    void Artwork::copyLayer()
    {
        const Layer old = getChosenLayer();
        if (old.sort == Layer::Sort::GROUP)
        {
            return;
        }
        const int from = mLayer;
        addLayer(old.name + " copy");
        Layer& made = mPicture.layers[(std::size_t)mLayer];
        const std::string name = made.name;
        made = old;
        made.name = name;
        made.id.clear();
        made.flags &= ~Layer::BACKGROUND;
        for (Picture::Frame& frame : mPicture.frames)
        {
            const std::vector<Cel>::const_iterator it = std::find_if(frame.cels.begin(), frame.cels.end(), [from](const Cel& cel) { return cel.layer == from; });
            if (it != frame.cels.end())
            {
                Cel copy = *it;
                copy.layer = mLayer;
                frame.cels.push_back(std::move(copy));
            }
        }
        mKept = std::move(mUndo.back()); // One step with the layer itself
        mUndo.pop_back();
        keep("Copy a Layer");
        CORE_ASSERT(mLayer != from);
    }

    Done Artwork::removeLayer()
    {
        const int count = countBlock(mLayer);
        if (count == (int)mPicture.layers.size())
        {
            return Done::failure("a drawing has at least one layer");
        }
        drop();
        std::vector<int> order(mPicture.layers.size());
        std::iota(order.begin(), order.end(), 0);
        order.erase(order.begin() + mLayer, order.begin() + mLayer + count);
        arrangeLayers(order);
        mLayer = std::max(mLayer - 1, 0);
        keep("Remove a Layer");
        CORE_ASSERT(!mPicture.layers.empty());
        return true;
    }

    Done Artwork::moveLayer(bool isUp)
    {
        const int depth = getChosenLayer().depth;
        const int count = countBlock(mLayer);
        int other = isUp ? mLayer + count : mLayer - 1;
        // Bounded: by the number of layers
        while (!isUp && other >= 0 && mPicture.layers[(std::size_t)other].depth > depth)
        {
            other--;
        }
        const bool isThere = other >= 0 && other < (int)mPicture.layers.size() && mPicture.layers[(std::size_t)other].depth == depth;
        if (!isThere || getChosenLayer().has(Layer::BACKGROUND) || mPicture.layers[(std::size_t)other].has(Layer::BACKGROUND))
        {
            return Done::failure(getChosenLayer().name + (isUp ? " can't go any higher" : " can't go any lower"));
        }
        drop();
        const int first = std::min(mLayer, other);
        const int middle = std::max(mLayer, other);
        const int end = middle + countBlock(middle);
        std::vector<int> order(mPicture.layers.size());
        std::iota(order.begin(), order.end(), 0);
        std::rotate(order.begin() + first, order.begin() + middle, order.begin() + end);
        arrangeLayers(order);
        mLayer = isUp ? first + (end - middle) : first;
        keep(isUp ? "Raise a Layer" : "Lower a Layer");
        CORE_ASSERT(getChosenLayer().depth == depth);
        return true;
    }

    Done Artwork::joinLayer()
    {
        const int below = mLayer - 1;
        const Layer above = getChosenLayer();
        if (below < 0 || above.sort != Layer::Sort::PICTURE || mPicture.layers[(std::size_t)below].sort != Layer::Sort::PICTURE || mPicture.layers[(std::size_t)below].depth != above.depth)
        {
            return Done::failure("there's no layer right below " + above.name + " that it can be joined to");
        }
        drop();
        // The two by themselves, as they look together
        Picture both = mPicture;
        both.tags.clear();
        both.layers = { mPicture.layers[(std::size_t)below], above };
        both.layers[0].strength = 255;
        both.layers[0].mixing = 0;
        std::map<std::pair<const Pixels*, const Pixels*>, std::shared_ptr<const Pixels>> made;
        for (std::size_t i = 0; i < mPicture.frames.size(); i++)
        {
            std::vector<Cel>& cels = both.frames[i].cels;
            std::erase_if(cels, [this, below](const Cel& cel) { return cel.layer != below && cel.layer != mLayer; });
            std::for_each(cels.begin(), cels.end(), [below](Cel& cel) { cel.layer -= below; });
            std::for_each(both.layers.begin(), both.layers.end(), [](Layer& layer) { layer.flags |= Layer::SHOWN; layer.depth = 0; });
            const Cel* pAbove = std::as_const(both).findCel(i, 1);
            const Cel* pBelow = std::as_const(both).findCel(i, 0);
            if (pAbove == nullptr)
            {
                continue;
            }
            std::shared_ptr<const Pixels>& pJoined = made[{ pBelow != nullptr ? pBelow->pPixels.get() : nullptr, pAbove->pPixels.get() }];
            if (pJoined == nullptr)
            {
                const engine::Image mixed = both.mix(i, true);
                Pixels pixels = { .width = mPicture.width, .height = mPicture.height };
                std::transform(mixed.getPixels().begin(), mixed.getPixels().end(), std::back_inserter(pixels.values), [this, i](const engine::Color& color) { return mPicture.findPixel(color, i); });
                pJoined = std::make_shared<const Pixels>(std::move(pixels));
            }
            Cel* pInto = mPicture.findCel(i, below);
            if (pInto == nullptr)
            {
                mPicture.frames[i].cels.push_back({ .layer = below });
                pInto = &mPicture.frames[i].cels.back();
            }
            *pInto = { .layer = below, .order = pInto->order, .pPixels = pJoined, .kept = pInto->kept };
        }
        std::vector<int> order(mPicture.layers.size());
        std::iota(order.begin(), order.end(), 0);
        order.erase(order.begin() + mLayer);
        arrangeLayers(order);
        mLayer = below;
        keep("Join Layers");
        return true;
    }

    void Artwork::renameLayer(int layer, const std::string& name)
    {
        CORE_ASSERT(layer >= 0 && layer < (int)mPicture.layers.size());
        drop();
        mPicture.layers[(std::size_t)layer].name = name;
        keep("Name a Layer");
        CORE_ASSERT(mPicture.layers[(std::size_t)layer].name == name);
    }

    void Artwork::setLayerFlag(int layer, unsigned int flag, bool isOn)
    {
        CORE_ASSERT(layer >= 0 && layer < (int)mPicture.layers.size());
        drop();
        unsigned int& flags = mPicture.layers[(std::size_t)layer].flags;
        flags = isOn ? flags | flag : flags & ~flag;
        keep(flag == Layer::SHOWN ? (isOn ? "Show a Layer" : "Hide a Layer") : (isOn ? "Unlock a Layer" : "Lock a Layer"));
        CORE_ASSERT(mPicture.layers[(std::size_t)layer].has(flag) == isOn);
    }

    void Artwork::setLayerLook(int layer, int strength, int mixing)
    {
        constexpr int LAST_WAY = 18;
        CORE_ASSERT(layer >= 0 && layer < (int)mPicture.layers.size());
        drop();
        mPicture.layers[(std::size_t)layer].strength = std::clamp(strength, 0, 255);
        mPicture.layers[(std::size_t)layer].mixing = std::clamp(mixing, 0, LAST_WAY);
        keep("Change a Layer");
        CORE_ASSERT(canUndo());
    }

    Done Artwork::addFrame(bool isCopy)
    {
        if ((int)mPicture.frames.size() >= MOST_FRAMES)
        {
            return Done::failure("it has as many frames as there can be");
        }
        drop();
        const Picture::Frame& old = mPicture.frames[(std::size_t)mFrame];
        Picture::Frame made = { .milliseconds = old.milliseconds };
        for (const Cel& cel : isCopy ? old.cels : std::vector<Cel>())
        {
            made.cels.push_back(cel);
            made.cels.back().pPixels = std::make_shared<const Pixels>(*cel.pPixels); // Its own, so it isn't linked
        }
        mPicture.frames.insert(mPicture.frames.begin() + mFrame + 1, std::move(made));
        for (Tag& tag : mPicture.tags)
        {
            tag.from += tag.from > mFrame ? 1 : 0;
            tag.to += tag.to >= mFrame ? 1 : 0;
        }
        mLifted.reset();
        mFrame++;
        keep(isCopy ? "Copy a Frame" : "Add a Frame");
        CORE_ASSERT(mFrame < (int)mPicture.frames.size());
        return true;
    }

    Done Artwork::linkCel(int from, int to)
    {
        CORE_ASSERT(from >= 0 && from <= to && to < (int)mPicture.frames.size());
        const Cel* pFirst = std::as_const(mPicture).findCel((std::size_t)from, mLayer);
        if (pFirst == nullptr)
        {
            return Done::failure("there's nothing in " + getChosenLayer().name + " on frame " + std::to_string(from + 1));
        }
        drop();
        const Cel first = *std::as_const(mPicture).findCel((std::size_t)from, mLayer);
        for (int i = from + 1; i <= to; i++)
        {
            std::vector<Cel>& cels = mPicture.frames[(std::size_t)i].cels;
            std::erase_if(cels, [this](const Cel& cel) { return cel.layer == mLayer; });
            cels.push_back(first);
        }
        mLifted.reset();
        keep("Link Frames");
        CORE_ASSERT(canUndo());
        return true;
    }

    Done Artwork::unlinkCel()
    {
        drop();
        Cel* pCel = mPicture.findCel((std::size_t)mFrame, mLayer);
        if (pCel == nullptr)
        {
            return Done::failure("there's nothing in this layer here");
        }
        pCel->pPixels = std::make_shared<const Pixels>(*pCel->pPixels);
        mLifted.reset();
        keep("Unlink a Frame");
        CORE_ASSERT(canUndo());
        return true;
    }

    void Artwork::arrangeFrames(const std::vector<int>& order)
    {
        CORE_ASSERT(!order.empty());
        const std::vector<Picture::KeptPart> kept = mPicture.frames.front().kept; // About the whole file, so it stays in front
        const std::vector<Picture::PaletteColor> palette = mPicture.getPalette((std::size_t)order.front());
        mPicture.frames.front().kept.clear();
        std::vector<Picture::Frame> frames;
        std::transform(order.begin(), order.end(), std::back_inserter(frames), [this](int frame) { return mPicture.frames[(std::size_t)frame]; });
        frames.front().kept.insert(frames.front().kept.begin(), kept.begin(), kept.end());
        frames.front().palette = palette;
        mPicture.frames = std::move(frames);
        mLifted.reset();
        CORE_ASSERT(mPicture.frames.size() == order.size());
    }

    Done Artwork::removeFrames(int from, int to)
    {
        const int count = (int)mPicture.frames.size();
        if (from < 0 || to < from || to >= count || to - from + 1 == count)
        {
            return Done::failure(to - from + 1 == count ? "a drawing has at least one frame" : "it has frames 1 to " + std::to_string(count));
        }
        drop();
        std::vector<int> order(mPicture.frames.size());
        std::iota(order.begin(), order.end(), 0);
        order.erase(order.begin() + from, order.begin() + to + 1);
        arrangeFrames(order);
        const auto countLeft = [from, to](int before) { return before <= from ? before : std::max(before - (to - from + 1), from); }; // Of so many first ones
        for (Tag& tag : mPicture.tags)
        {
            tag.from = countLeft(tag.from);
            tag.to = countLeft(tag.to + 1) - 1;
        }
        std::erase_if(mPicture.tags, [](const Tag& tag) { return tag.to < tag.from; });
        mFrame = mFrame > to ? mFrame - (to - from + 1) : std::min(mFrame, from);
        keep(from == to ? "Remove a Frame" : "Remove Frames");
        CORE_ASSERT(!mPicture.frames.empty());
        return true;
    }

    Done Artwork::moveFrame(int from, int to)
    {
        const int count = (int)mPicture.frames.size();
        if (from < 0 || to < 0 || from >= count || to >= count)
        {
            return Done::failure("it has frames 1 to " + std::to_string(count));
        }
        drop();
        std::vector<int> order(mPicture.frames.size());
        std::iota(order.begin(), order.end(), 0);
        order.erase(order.begin() + from);
        order.insert(order.begin() + to, from);
        arrangeFrames(order);
        mFrame = to;
        keep("Move a Frame");
        CORE_ASSERT((int)mPicture.frames.size() == count);
        return true;
    }

    void Artwork::setMilliseconds(int from, int to, int milliseconds)
    {
        constexpr int MOST = 65535;
        CORE_ASSERT(from >= 0 && from <= to && to < (int)mPicture.frames.size());
        drop();
        for (int i = from; i <= to; i++)
        {
            mPicture.frames[(std::size_t)i].milliseconds = std::clamp(milliseconds, 1, MOST);
        }
        keep("Change How Long");
        CORE_ASSERT(canUndo());
    }

    int Artwork::findMove(const std::string& name) const
    {
        const auto it = std::find_if(mPicture.tags.begin(), mPicture.tags.end(), [&name](const Tag& tag) { return tag.name == name; });
        return it != mPicture.tags.end() ? (int)(it - mPicture.tags.begin()) : -1;
    }

    Done Artwork::addMove(const std::string& name, int from, int to, Tag::Direction direction, int repeats)
    {
        const int count = (int)mPicture.frames.size();
        if (name.empty() || findMove(name) >= 0)
        {
            return Done::failure(name.empty() ? "it needs a name, such as walk" : "there's a move called " + name + " already");
        }
        if (from < 0 || to < from || to >= count)
        {
            return Done::failure("it has frames 1 to " + std::to_string(count));
        }
        drop();
        mPicture.tags.push_back({ .name = name, .from = from, .to = to, .direction = direction, .repeats = repeats, .color = MOVE_COLORS[mPicture.tags.size() % MOVE_COLORS.size()] });
        keep("Name a Move");
        CORE_ASSERT(findMove(name) >= 0);
        return true;
    }

    Done Artwork::changeMove(std::size_t move, const Tag& to)
    {
        CORE_ASSERT(move < mPicture.tags.size());
        const int other = findMove(to.name);
        if (to.name.empty() || (other >= 0 && (std::size_t)other != move))
        {
            return Done::failure(to.name.empty() ? "it needs a name, such as walk" : "there's a move called " + to.name + " already");
        }
        if (to.from < 0 || to.to < to.from || to.to >= (int)mPicture.frames.size())
        {
            return Done::failure("it has frames 1 to " + std::to_string(mPicture.frames.size()));
        }
        drop();
        mPicture.tags[move] = to;
        keep("Change a Move");
        CORE_ASSERT(canUndo());
        return true;
    }

    void Artwork::removeMove(std::size_t move)
    {
        CORE_ASSERT(move < mPicture.tags.size());
        drop();
        mPicture.tags.erase(mPicture.tags.begin() + (std::ptrdiff_t)move);
        keep("Take a Move's Name Away");
        CORE_ASSERT(canUndo());
    }

    void Artwork::setPalette(std::vector<Picture::PaletteColor> palette)
    {
        drop();
        const std::vector<Picture::PaletteColor> old = getPalette();
        if (mPicture.kind == Picture::Kind::NUMBERS && palette.size() < old.size()) // Pixels go by those places
        {
            palette.insert(palette.end(), old.begin() + (std::ptrdiff_t)palette.size(), old.end());
        }
        mPicture.frames.front().palette = std::move(palette);
        keep("Change the Palette");
        CORE_ASSERT(canUndo());
    }

    void Artwork::setPaletteColor(std::size_t place, engine::Color color)
    {
        std::vector<Picture::PaletteColor> palette = getPalette();
        CORE_ASSERT(place <= palette.size());
        palette.resize(std::max(palette.size(), place + 1));
        palette[place].color = color;
        CORE_ASSERT(!palette.empty());
        setPalette(std::move(palette));
    }

    std::size_t Artwork::recolor(engine::Color from, engine::Color to)
    {
        const auto isFrom = [from](const engine::Color& color) { return color.r == from.r && color.g == from.g && color.b == from.b && color.a == from.a; };
        std::size_t count = 0;
        drop();
        const Picture before = mPicture;
        const auto act = [&before, &isFrom, &count, to](Cel&, Pixels& pixels)
        {
            for (Picture::Pixel& value : pixels.values)
            {
                if (pixels.tiles.empty() && isFrom(before.getColor(value, 0)))
                {
                    value = before.kind == Picture::Kind::NUMBERS ? value : before.findPixel(to, 0); // Those go by the palette
                    count++;
                }
            }
        };
        changeAll(act);
        for (Picture::Frame& frame : mPicture.frames)
        {
            std::for_each(frame.palette.begin(), frame.palette.end(), [&isFrom, to](Picture::PaletteColor& each) { each.color = isFrom(each.color) ? to : each.color; });
        }
        if (count == 0)
        {
            mPicture = before;
            return 0;
        }
        keep("Change a Colour");
        CORE_ASSERT(canUndo());
        return count;
    }
}
