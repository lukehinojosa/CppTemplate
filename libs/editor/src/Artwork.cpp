#include "editor/Artwork.h"

#include <algorithm>
#include <map>
#include <tuple>
#include <utility>

#include <core/Assert.h>

namespace editor
{
    using Pixels = Artwork::Picture::Pixels;
    using Cel = Artwork::Picture::Cel;
    using Layer = Artwork::Picture::Layer;
    using Done = Artwork::Done;

    namespace
    {
        constexpr std::size_t MOST_STEPS = 200; // That can be undone
        constexpr int MOST_ACROSS = 4096;

        // How a colour looks over another, with neither all solid
        engine::Color layOver(engine::Color below, engine::Color above)
        {
            const int solid = above.a * 255 + below.a * (255 - above.a);
            if (solid == 0)
            {
                return engine::BLANK;
            }
            const auto join = [&below, &above, solid](int low, int high) { return (unsigned char)((high * above.a * 255 + low * below.a * (255 - above.a) + solid / 2) / solid); };
            CORE_ASSERT(solid > 0);
            return { join(below.r, above.r), join(below.g, above.g), join(below.b, above.b), (unsigned char)((solid + 127) / 255) };
        }

        // Only as large as what's in them needs. Nothing at all when there's nothing.
        void trim(Pixels& pixels, Cel& cel, Artwork::Picture::Pixel clear)
        {
            const auto isThere = [&pixels, clear](int x, int y) { return pixels.values[(std::size_t)y * (std::size_t)pixels.width + (std::size_t)x] != clear; };
            Mask::Edges edges = { { pixels.width, pixels.height }, { -1, -1 } };
            for (int y = 0; y < pixels.height; y++)
            {
                const std::vector<Artwork::Picture::Pixel>::const_iterator row = pixels.values.begin() + (std::ptrdiff_t)y * pixels.width;
                const int first = (int)(std::find_if(row, row + pixels.width, [clear](const Artwork::Picture::Pixel& pixel) { return pixel != clear; }) - row);
                int last = pixels.width - 1;
                // Bounded: by how wide it is
                while (last > std::max(first, edges.high.x) && !isThere(last, y))
                {
                    last--;
                }
                if (first < pixels.width)
                {
                    edges = { { std::min(edges.low.x, first), std::min(edges.low.y, y) }, { std::max(edges.high.x, last), y } };
                }
            }
            if (edges.high.y < 0)
            {
                pixels = {};
                return;
            }
            if (edges.low == Dot{ 0, 0 } && edges.high == Dot{ pixels.width - 1, pixels.height - 1 })
            {
                return;
            }
            Pixels trimmed = { .width = edges.high.x - edges.low.x + 1, .height = edges.high.y - edges.low.y + 1 };
            for (int y = edges.low.y; y <= edges.high.y; y++)
            {
                const std::vector<Artwork::Picture::Pixel>::const_iterator row = pixels.values.begin() + (std::ptrdiff_t)y * pixels.width;
                trimmed.values.insert(trimmed.values.end(), row + edges.low.x, row + edges.high.x + 1);
            }
            CORE_ASSERT(trimmed.values.size() == (std::size_t)trimmed.width * (std::size_t)trimmed.height);
            cel.x += edges.low.x;
            cel.y += edges.low.y;
            pixels = std::move(trimmed);
        }

        // The same pixels with that part of the drawing as their edges
        void fit(Pixels& pixels, Cel& cel, Dot low, Dot high, Artwork::Picture::Pixel clear)
        {
            if (cel.x == low.x && cel.y == low.y && pixels.width == high.x - low.x && pixels.height == high.y - low.y)
            {
                return;
            }
            Pixels fitted = { .width = high.x - low.x, .height = high.y - low.y };
            CORE_ASSERT(fitted.width > 0 && fitted.height > 0);
            fitted.values.assign((std::size_t)fitted.width * (std::size_t)fitted.height, clear);
            for (int y = std::max(low.y, cel.y); y < std::min(high.y, cel.y + pixels.height); y++)
            {
                for (int x = std::max(low.x, cel.x); x < std::min(high.x, cel.x + pixels.width); x++)
                {
                    fitted.values[(std::size_t)(y - low.y) * (std::size_t)fitted.width + (std::size_t)(x - low.x)] = pixels.get(x - cel.x, y - cel.y);
                }
            }
            CORE_ASSERT(!fitted.values.empty());
            pixels = std::move(fitted);
            cel.x = low.x;
            cel.y = low.y;
        }

        // What of the drawing is between two corners, both of which are in it
        Artwork::Picture::Part makePart(Dot low, Dot high, const Artwork::Picture& picture)
        {
            const Dot from = { std::clamp(low.x, 0, picture.width), std::clamp(low.y, 0, picture.height) };
            const Dot to = { std::clamp(high.x + 1, from.x, picture.width), std::clamp(high.y + 1, from.y, picture.height) };
            CORE_ASSERT(from.x <= to.x && from.y <= to.y);
            return { from.x, from.y, to.x - from.x, to.y - from.y };
        }

        // One that has both
        Artwork::Picture::Part join(const Artwork::Picture::Part& a, const Artwork::Picture::Part& b)
        {
            if (a.width == 0 || a.height == 0 || b.width == 0 || b.height == 0)
            {
                return a.width == 0 || a.height == 0 ? b : a;
            }
            const Dot low = { std::min(a.x, b.x), std::min(a.y, b.y) };
            CORE_ASSERT(a.width > 0 && b.width > 0);
            return { low.x, low.y, std::max(a.x + a.width, b.x + b.width) - low.x, std::max(a.y + a.height, b.y + b.height) - low.y };
        }

        [[nodiscard]] bool isFineSize(int width, int height)
        {
            return width > 0 && height > 0 && width <= MOST_ACROSS && height <= MOST_ACROSS;
        }
    }

    Artwork::Artwork(Picture picture) : mPicture(std::move(picture))
    {
        CORE_ASSERT(!mPicture.layers.empty() && !mPicture.frames.empty());
        mLayer = (int)mPicture.layers.size() - 1;
        // Bounded: by the number of layers
        while (mLayer > 0 && mPicture.layers[(std::size_t)mLayer].sort == Layer::Sort::GROUP)
        {
            mLayer--;
        }
        settle();
        mKept = note({});
        CORE_ASSERT(isSaved());
    }

    void Artwork::choose(int layer, int frame)
    {
        CORE_ASSERT(!mPicture.layers.empty());
        drop();
        const bool isSame = layer == mLayer && frame == mFrame;
        if (!isSame)
        {
            mLifted.reset();
            mLayer = layer;
            mFrame = frame;
            settle();
            mKept.layer = mLayer;
            mKept.frame = mFrame;
            look();
        }
        CORE_ASSERT(mFrame >= 0);
    }

    std::string Artwork::findProblem() const
    {
        const Layer& layer = getChosenLayer();
        const std::vector<bool> shown = mPicture.listShown(true);
        CORE_ASSERT(shown.size() == mPicture.layers.size());
        if (layer.sort == Layer::Sort::GROUP || (layer.sort == Layer::Sort::TILES && !mPicture.canChangeTiles(mLayer)))
        {
            return layer.name + (layer.sort == Layer::Sort::GROUP ? " is a group. Choose one of the layers in it to draw on." : " is made of tiles from another file, which can't be drawn on here. Choose another layer.");
        }
        if (!shown[(std::size_t)mLayer])
        {
            return layer.name + " is hidden. Click its eye to draw on it.";
        }
        return layer.has(Layer::CHANGEABLE) ? std::string() : layer.name + " is locked. Click its lock to draw on it.";
    }

    const std::string& Artwork::getUndoName() const
    {
        static const std::string NONE;
        return mUndo.empty() ? NONE : mUndo.back().name;
    }

    const std::string& Artwork::getRedoName() const
    {
        static const std::string NONE;
        return mRedo.empty() ? NONE : mRedo.back().name;
    }

    void Artwork::settle()
    {
        CORE_ASSERT(!mPicture.layers.empty());
        CORE_ASSERT(!mPicture.frames.empty());
        mLayer = std::clamp(mLayer, 0, (int)mPicture.layers.size() - 1);
        mFrame = std::clamp(mFrame, 0, (int)mPicture.frames.size() - 1);
        if (mSelected.width != mPicture.width || mSelected.height != mPicture.height)
        {
            mSelected = { .width = mPicture.width, .height = mPicture.height };
        }
    }

    Artwork::Step Artwork::note(const std::string& name) const
    {
        CORE_ASSERT(mLayer >= 0 && mFrame >= 0);
        return { name, mPicture, mSelected, mLayer, mFrame, mState };
    }

    void Artwork::restore(Step step)
    {
        CORE_ASSERT(!step.picture.frames.empty());
        mPicture = std::move(step.picture);
        mSelected = std::move(step.selected);
        mLayer = step.layer;
        mFrame = step.frame;
        mState = step.state;
        mIsShowing = false;
        mLifted.reset();
        settle();
        mKept = note({});
        look();
        CORE_ASSERT(mKept.state == mState);
    }

    bool Artwork::undo()
    {
        drop();
        if (mUndo.empty())
        {
            return false;
        }
        Step step = std::move(mUndo.back());
        mUndo.pop_back();
        mRedo.push_back(note(step.name));
        restore(std::move(step));
        CORE_ASSERT(!mRedo.empty());
        return true;
    }

    bool Artwork::redo()
    {
        drop();
        if (mRedo.empty())
        {
            return false;
        }
        Step step = std::move(mRedo.back());
        mRedo.pop_back();
        mUndo.push_back(note(step.name));
        restore(std::move(step));
        CORE_ASSERT(!mUndo.empty());
        return true;
    }

    void Artwork::keep(const std::string& name)
    {
        CORE_ASSERT(!name.empty());
        const bool isSeen = mIsShowing; // Already, as it was shown
        settle();
        mKept.name = name;
        mUndo.push_back(std::move(mKept));
        if (mUndo.size() > MOST_STEPS)
        {
            mUndo.erase(mUndo.begin());
        }
        mRedo.clear();
        mState = ++mLastState;
        mIsShowing = false;
        if (mLifted.has_value())
        {
            mLifted->moved = { mLifted->moved.x + mLifted->shown.x, mLifted->moved.y + mLifted->shown.y };
            mLifted->shown = {};
        }
        mKept = note({});
        mStroke = {};
        isSeen ? void() : look();
        CORE_ASSERT(!mUndo.empty());
    }

    void Artwork::replace(Picture picture, const std::string& name)
    {
        CORE_ASSERT(!picture.layers.empty() && !picture.frames.empty());
        drop();
        mPicture = std::move(picture);
        mLifted.reset();
        keep(name);
        CORE_ASSERT(mSelected.width == mPicture.width);
    }

    void Artwork::drop()
    {
        if (!mIsShowing)
        {
            return;
        }
        startOver();
        mIsShowing = false;
        mStroke = {};
        if (mLifted.has_value())
        {
            mLifted->shown = {};
        }
        CORE_ASSERT(mState == mKept.state);
    }

    void Artwork::startOver()
    {
        CORE_ASSERT(!mKept.picture.frames.empty());
        mPicture = mKept.picture;
        mSelected = mKept.selected;
        mLayer = mKept.layer;
        mFrame = mKept.frame;
        mIsShowing = true;
        look();
        CORE_ASSERT(mSelected.width == mPicture.width);
    }

    void Artwork::change(const std::function<void(Pixels&, Dot)>& act)
    {
        CORE_ASSERT(getChosenLayer().sort != Layer::Sort::GROUP);
        const Cel* pBefore = std::as_const(mPicture).findCel((std::size_t)mFrame, mLayer);
        Cel cel = pBefore != nullptr ? *pBefore : Cel{ .layer = mLayer };
        const std::shared_ptr<const Pixels> pOld = cel.pPixels;
        const std::shared_ptr<Pixels> pNew = std::make_shared<Pixels>(pOld != nullptr ? *pOld : Pixels{});
        // What's outside the drawing stays there
        const Dot low = { std::min(cel.x, 0), std::min(cel.y, 0) };
        const Dot high = { std::max(cel.x + pNew->width, mPicture.width), std::max(cel.y + pNew->height, mPicture.height) };
        fit(*pNew, cel, low, high, mPicture.getClear());
        act(*pNew, low);
        if (getChosenLayer().sort == Layer::Sort::TILES)
        {
            mPicture.changeTiles((std::size_t)mFrame, mLayer, *pNew, low.x, low.y);
            look();
            return;
        }
        if (!getChosenLayer().has(Layer::BACKGROUND))
        {
            trim(*pNew, cel, mPicture.getClear());
        }
        cel.pPixels = pNew;
        if (pBefore == nullptr)
        {
            mPicture.frames[(std::size_t)mFrame].cels.push_back(cel);
        }
        for (Picture::Frame& frame : mPicture.frames)
        {
            for (Cel& each : frame.cels)
            {
                if (each.layer == mLayer && pOld != nullptr && each.pPixels == pOld)
                {
                    each.x = cel.x;
                    each.y = cel.y;
                    each.pPixels = pNew;
                }
            }
            std::erase_if(frame.cels, [](const Cel& each) { return each.pPixels == nullptr || (each.pPixels->width == 0 && each.pPixels->tiles.empty()); });
        }
        look();
        CORE_ASSERT(mPicture.width > 0);
    }

    void Artwork::paint(const Mask& where, const Picture::Part& part, engine::Color color)
    {
        CORE_ASSERT(where.width == mPicture.width && where.height == mPicture.height);
        const std::vector<Picture::PaletteColor>& palette = getPalette();
        const bool isFilled = getChosenLayer().has(Layer::BACKGROUND) && color.a == 0; // As it can't have holes
        const engine::Color drawn = isFilled ? (palette.empty() ? engine::BLACK : palette.front().color) : color;
        const Picture::Pixel value = mPicture.findPixel(drawn, (std::size_t)mFrame);
        const bool isBlended = drawn.a > 0 && drawn.a < 255 && mPicture.kind != Picture::Kind::NUMBERS;
        const bool isLimited = hasSelected();
        const auto act = [this, &where, &part, drawn, value, isBlended, isLimited](Pixels& pixels, Dot corner)
        {
            for (int y = part.y; y < part.y + part.height; y++)
            {
                for (int x = part.x; x < part.x + part.width; x++)
                {
                    if (where.has(x, y) && (!isLimited || mSelected.has(x, y)))
                    {
                        Picture::Pixel& place = pixels.values[(std::size_t)(y - corner.y) * (std::size_t)pixels.width + (std::size_t)(x - corner.x)];
                        place = isBlended ? mPicture.findPixel(layOver(mPicture.getColor(place, (std::size_t)mFrame), drawn), (std::size_t)mFrame) : value;
                    }
                }
            }
        };
        change(act);
        CORE_ASSERT(mIsShowing);
    }

    Done Artwork::showStroke(const std::vector<Dot>& dots, const Brush& brush)
    {
        CORE_ASSERT(brush.size > 0);
        Mask where = { .width = mPicture.width, .height = mPicture.height };
        const std::vector<Dot> tip = brush.isRound && brush.size > 2 ? drawOval({ 0, 0 }, { brush.size - 1, brush.size - 1 }, true) : drawBox({ 0, 0 }, { brush.size - 1, brush.size - 1 }, true);
        const int back = (brush.size - 1) / 2;
        Dot low = { mPicture.width, mPicture.height };
        Dot high = { -1, -1 };
        for (const Dot& dot : dots)
        {
            low = { std::min(low.x, dot.x - back), std::min(low.y, dot.y - back) };
            high = { std::max(high.x, dot.x - back + brush.size - 1), std::max(high.y, dot.y - back + brush.size - 1) };
            for (const Dot& part : tip)
            {
                const Dot at = { dot.x + part.x - back, dot.y + part.y - back };
                const Dot other = { mPicture.width - 1 - at.x, mPicture.height - 1 - at.y };
                where.add(at.x, at.y);
                brush.isMirroredAcross ? where.add(other.x, at.y) : void();
                brush.isMirroredDown ? where.add(at.x, other.y) : void();
                brush.isMirroredAcross && brush.isMirroredDown ? where.add(other.x, other.y) : void();
            }
        }
        low = { brush.isMirroredAcross ? std::min(low.x, mPicture.width - 1 - high.x) : low.x, brush.isMirroredDown ? std::min(low.y, mPicture.height - 1 - high.y) : low.y };
        high = { brush.isMirroredAcross ? mPicture.width - 1 - std::min(low.x, mPicture.width - 1 - high.x) : high.x, brush.isMirroredDown ? mPicture.height - 1 - std::min(low.y, mPicture.height - 1 - high.y) : high.y };
        CORE_ASSERT(!tip.empty());
        return showPart(where, makePart(low, high, mPicture), brush.color);
    }

    Done Artwork::showFill(const Mask& where, engine::Color color)
    {
        return showPart(where, { 0, 0, mPicture.width, mPicture.height }, color);
    }

    Artwork::Picture::Part Artwork::findChanged(int version) const
    {
        CORE_ASSERT(version <= mVersion);
        const Picture::Part whole = { 0, 0, mPicture.width, mPicture.height };
        return version == mVersion ? Picture::Part{} : version == mPartFrom && mVersion == mPartTo ? mPart : whole;
    }

    Done Artwork::showPart(const Mask& where, const Picture::Part& part, engine::Color color)
    {
        const std::string problem = findProblem();
        CORE_ASSERT(where.width == mPicture.width);
        if (!problem.empty())
        {
            return Done::failure(problem);
        }
        const int from = mVersion;
        const bool isPart = !mLifted.has_value() && getChosenLayer().sort == Layer::Sort::PICTURE; // What was picked up goes back, and tiles are in many places
        mLifted.reset();
        startOver();
        paint(where, part, color);
        mPart = join(part, mStroke); // As the last one is gone
        mStroke = part;
        mPartFrom = isPart ? from : -1;
        mPartTo = mVersion;
        CORE_ASSERT(mVersion > from);
        return true;
    }

    engine::Color Artwork::getLayerColor(Dot dot) const
    {
        const Cel* pCel = mPicture.findCel((std::size_t)mFrame, mLayer);
        const bool isThere = pCel != nullptr && dot.x >= pCel->x && dot.y >= pCel->y && dot.x < pCel->x + pCel->pPixels->width && dot.y < pCel->y + pCel->pPixels->height;
        CORE_ASSERT(pCel == nullptr || pCel->pPixels != nullptr);
        return isThere ? mPicture.getColor(pCel->pPixels->get(dot.x - pCel->x, dot.y - pCel->y), (std::size_t)mFrame, getChosenLayer().has(Layer::BACKGROUND)) : engine::BLANK;
    }

    Mask Artwork::findAlike(Dot start, bool isJoined) const
    {
        const engine::Color wanted = getLayerColor(start);
        const auto isAlike = [this, wanted](Dot dot)
        {
            const engine::Color color = getLayerColor(dot);
            return color.a == wanted.a && (color.a == 0 || (color.r == wanted.r && color.g == wanted.g && color.b == wanted.b));
        };
        CORE_ASSERT(mPicture.width > 0);
        return editor::findAlike(mPicture.width, mPicture.height, start, isJoined, isAlike);
    }

    engine::Color Artwork::getColor(Dot dot) const
    {
        const bool isInside = dot.x >= 0 && dot.y >= 0 && dot.x < mPicture.width && dot.y < mPicture.height;
        return isInside ? mPicture.mix((std::size_t)mFrame, true).getPixel(dot.x, dot.y) : engine::BLANK;
    }

    void Artwork::changeAll(const Changing& change)
    {
        std::map<std::tuple<const Pixels*, int, int>, Cel> changed;
        CORE_ASSERT(change != nullptr);
        for (Picture::Frame& frame : mPicture.frames)
        {
            for (Cel& cel : frame.cels)
            {
                const std::tuple<const Pixels*, int, int> key = { cel.pPixels.get(), cel.x, cel.y };
                if (!changed.contains(key))
                {
                    Cel made = cel;
                    const std::shared_ptr<Pixels> pPixels = std::make_shared<Pixels>(*cel.pPixels);
                    change(made, *pPixels);
                    made.pPixels = pPixels;
                    changed.emplace(key, std::move(made));
                }
                const Cel& made = changed.at(key);
                cel.x = made.x;
                cel.y = made.y;
                cel.pPixels = made.pPixels;
            }
            std::erase_if(frame.cels, [](const Cel& cel) { return cel.pPixels->width == 0 && cel.pPixels->tiles.empty(); });
        }
        mLifted.reset();
        CORE_ASSERT(!mPicture.frames.empty());
    }

    bool Artwork::hasTiles() const
    {
        return std::any_of(mPicture.layers.begin(), mPicture.layers.end(), [](const Layer& layer) { return layer.sort == Layer::Sort::TILES; });
    }

    Done Artwork::turnAll(Turn how)
    {
        if (hasTiles())
        {
            return Done::failure("it has a layer made of tiles, which can't be turned here");
        }
        drop();
        const int width = mPicture.width;
        const int height = mPicture.height;
        const auto act = [how, width, height](Cel& cel, Pixels& pixels)
        {
            const Pixels old = pixels;
            const Dot first = findTurned({ 0, 0 }, width, height, how); // Which goes to the corner
            pixels.width = isQuarter(how) ? old.height : old.width;
            pixels.height = isQuarter(how) ? old.width : old.height;
            for (int i = 0; i < pixels.width * pixels.height; i++)
            {
                const Dot from = findTurned({ i % pixels.width, i / pixels.width }, old.width, old.height, how);
                pixels.values[(std::size_t)i] = old.get(from.x, from.y);
            }
            const int across = first.x == 0 ? cel.x : width - cel.x - old.width;
            const int down = first.y == 0 ? cel.y : height - cel.y - old.height;
            cel.x = isQuarter(how) ? down : across;
            cel.y = isQuarter(how) ? across : down;
        };
        changeAll(act);
        mPicture.width = isQuarter(how) ? height : width;
        mPicture.height = isQuarter(how) ? width : height;
        mSelected = {};
        keep(isQuarter(how) ? "Turn" : "Flip");
        CORE_ASSERT(mPicture.width > 0 && mPicture.height > 0);
        return true;
    }

    Done Artwork::setSize(int width, int height, Anchor anchor)
    {
        if (!isFineSize(width, height))
        {
            return Done::failure("it can be from 1 to " + std::to_string(MOST_ACROSS) + " pixels across and down");
        }
        CORE_ASSERT(anchor.x >= 0 && anchor.x <= 2 && anchor.y >= 0 && anchor.y <= 2);
        drop();
        const Dot by = { (width - mPicture.width) * anchor.x / 2, (height - mPicture.height) * anchor.y / 2 };
        const std::vector<Picture::PaletteColor>& palette = getPalette();
        const Picture::Pixel filling = mPicture.findPixel(palette.empty() ? engine::BLACK : palette.front().color, (std::size_t)mFrame);
        const auto act = [this, by, width, height, filling](Cel& cel, Pixels& pixels)
        {
            cel.x += by.x;
            cel.y += by.y;
            if (!pixels.tiles.empty())
            {
                return;
            }
            const bool isBackground = mPicture.layers[(std::size_t)cel.layer].has(Layer::BACKGROUND);
            fit(pixels, cel, { 0, 0 }, { width, height }, isBackground ? filling : mPicture.getClear());
            isBackground ? void() : trim(pixels, cel, mPicture.getClear());
        };
        changeAll(act);
        mPicture.width = width;
        mPicture.height = height;
        keep("Change the Size");
        return true;
    }

    Done Artwork::stretch(int width, int height)
    {
        if (!isFineSize(width, height))
        {
            return Done::failure("it can be from 1 to " + std::to_string(MOST_ACROSS) + " pixels across and down");
        }
        if (hasTiles())
        {
            return Done::failure("it has a layer made of tiles, which can't be stretched here");
        }
        drop();
        const auto act = [this, width, height](Cel& cel, Pixels& pixels)
        {
            fit(pixels, cel, { 0, 0 }, { mPicture.width, mPicture.height }, mPicture.getClear());
            Pixels stretched = { .width = width, .height = height };
            stretched.values.reserve((std::size_t)width * (std::size_t)height);
            for (int i = 0; i < width * height; i++)
            {
                const int x = (i % width * 2 + 1) * mPicture.width / (width * 2);
                const int y = (i / width * 2 + 1) * mPicture.height / (height * 2);
                stretched.values.push_back(pixels.get(x, y));
            }
            pixels = std::move(stretched);
            mPicture.layers[(std::size_t)cel.layer].has(Layer::BACKGROUND) ? void() : trim(pixels, cel, mPicture.getClear());
        };
        changeAll(act);
        mPicture.width = width;
        mPicture.height = height;
        keep("Stretch");
        CORE_ASSERT(mSelected.width == width);
        return true;
    }
}
