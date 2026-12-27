#include <algorithm>
#include <utility>

#include <core/Assert.h>

#include "editor/Artwork.h"

// Choosing some of a drawing's pixels, and what's done with them
namespace editor
{
    using Done = Artwork::Done;

    void Artwork::select(const Mask& mask, Selecting how)
    {
        CORE_ASSERT(mask.width == mPicture.width && mask.height == mPicture.height);
        drop();
        mLifted.reset();
        if (how == Selecting::ONLY || mSelected.isIn.empty())
        {
            mSelected = how == Selecting::LESS ? Mask{ .width = mask.width, .height = mask.height } : mask;
        }
        else
        {
            for (std::size_t i = 0; i < mSelected.isIn.size() && i < mask.isIn.size(); i++)
            {
                mSelected.isIn[i] = how == Selecting::MORE ? mSelected.isIn[i] || mask.isIn[i] : mSelected.isIn[i] && !mask.isIn[i];
            }
        }
        mKept.selected = mSelected;
        look();
        CORE_ASSERT(mSelected.width == mPicture.width);
    }

    void Artwork::selectAll()
    {
        Mask all = { .width = mPicture.width, .height = mPicture.height };
        all.isIn.assign((std::size_t)all.width * (std::size_t)all.height, true);
        CORE_ASSERT(!all.isEmpty());
        select(all);
    }

    void Artwork::selectOthers()
    {
        Mask others = mSelected;
        others.isIn.resize((std::size_t)others.width * (std::size_t)others.height);
        others.isIn.flip();
        CORE_ASSERT(others.width == mPicture.width);
        select(others);
    }

    engine::Image Artwork::copySelected(Dot& corner) const
    {
        Mask wanted = mSelected;
        if (!hasSelected())
        {
            const Picture::Cel* pCel = mPicture.findCel((std::size_t)mFrame, mLayer);
            if (pCel == nullptr || pCel->pPixels->width == 0)
            {
                return {};
            }
            wanted = { .width = mPicture.width, .height = mPicture.height };
            const std::vector<Dot> all = drawBox({ pCel->x, pCel->y }, { pCel->x + pCel->pPixels->width - 1, pCel->y + pCel->pPixels->height - 1 }, true);
            std::for_each(all.begin(), all.end(), [&wanted](const Dot& dot) { wanted.add(dot.x, dot.y); });
            if (wanted.isEmpty())
            {
                return {}; // All of it is outside
            }
        }
        const Mask::Edges edges = wanted.findEdges();
        engine::Image copy(edges.high.x - edges.low.x + 1, edges.high.y - edges.low.y + 1, engine::BLANK);
        for (int y = edges.low.y; y <= edges.high.y; y++)
        {
            for (int x = edges.low.x; x <= edges.high.x; x++)
            {
                copy.setPixel(x - edges.low.x, y - edges.low.y, wanted.has(x, y) ? getLayerColor({ x, y }) : engine::BLANK);
            }
        }
        corner = edges.low;
        CORE_ASSERT(!copy.isEmpty());
        CORE_ASSERT(copy.getWidth() <= mPicture.width);
        return copy;
    }

    Done Artwork::clearSelected()
    {
        Mask all = { .width = mPicture.width, .height = mPicture.height };
        all.isIn.assign((std::size_t)all.width * (std::size_t)all.height, true);
        const Done shown = showFill(all, engine::BLANK);
        CORE_ASSERT(shown.isOk() || !shown.getError().empty());
        shown.isOk() ? keep("Clear") : void();
        return shown;
    }

    Done Artwork::lift()
    {
        const bool isTiled = getChosenLayer().sort == Picture::Layer::Sort::TILES; // Taking it out would do so everywhere those tiles are
        const std::string problem = isTiled ? getChosenLayer().name + " is made of tiles. They can be drawn on, but for this copy it to a layer that isn't." : findProblem();
        Dot corner;
        const engine::Image pixels = copySelected(corner);
        if (!problem.empty() || pixels.isEmpty())
        {
            return Done::failure(problem.empty() ? "there's nothing in this layer here" : problem);
        }
        const Mask mask = mSelected;
        startOver();
        Mask all = { .width = mPicture.width, .height = mPicture.height };
        all.isIn.assign((std::size_t)all.width * (std::size_t)all.height, true);
        paint(all, { 0, 0, mPicture.width, mPicture.height }, engine::BLANK);
        CORE_ASSERT(mask.width == mPicture.width);
        mLifted = Lifted{ .under = mPicture, .pixels = pixels, .mask = mask, .corner = corner };
        CORE_ASSERT(mLifted.has_value());
        return true;
    }

    void Artwork::putDown()
    {
        if (!CORE_ASSERT(mLifted.has_value()))
        {
            return;
        }
        const Lifted& lifted = *mLifted;
        const Dot by = { lifted.moved.x + lifted.shown.x, lifted.moved.y + lifted.shown.y };
        const engine::Image& pixels = lifted.pixels;
        mPicture = lifted.under;
        mIsShowing = true;
        const auto act = [this, &pixels, &lifted, by](Picture::Pixels& onto, Dot corner)
        {
            for (int y = 0; y < pixels.getHeight(); y++)
            {
                for (int x = 0; x < pixels.getWidth(); x++)
                {
                    const Dot at = { lifted.corner.x + by.x + x - corner.x, lifted.corner.y + by.y + y - corner.y };
                    const engine::Color color = pixels.getPixel(x, y);
                    if (color.a > 0 && at.x >= 0 && at.y >= 0 && at.x < onto.width && at.y < onto.height)
                    {
                        onto.values[(std::size_t)at.y * (std::size_t)onto.width + (std::size_t)at.x] = mPicture.findPixel(color, (std::size_t)mFrame);
                    }
                }
            }
        };
        change(act);
        mSelected = lifted.mask.isIn.empty() ? lifted.mask : lifted.mask.move(by.x, by.y);
        CORE_ASSERT(mSelected.width == mPicture.width);
    }

    Done Artwork::paste(const engine::Image& picture, Dot corner)
    {
        const std::string problem = findProblem();
        if (!problem.empty() || picture.isEmpty())
        {
            return Done::failure(problem.empty() ? "nothing was copied" : problem);
        }
        drop();
        Mask mask = { .width = mPicture.width, .height = mPicture.height };
        for (int i = 0; i < picture.getWidth() * picture.getHeight(); i++)
        {
            const Dot at = { i % picture.getWidth(), i / picture.getWidth() };
            picture.getPixel(at.x, at.y).a > 0 ? mask.add(corner.x + at.x, corner.y + at.y) : void();
        }
        if (mask.isEmpty())
        {
            return Done::failure("it would be outside the drawing");
        }
        startOver();
        mLifted = Lifted{ .under = mPicture, .pixels = picture, .mask = mask, .corner = corner };
        putDown();
        keep("Paste");
        CORE_ASSERT(hasSelected());
        return true;
    }

    Done Artwork::showMoved(int x, int y)
    {
        if (!mLifted.has_value() && hasSelected())
        {
            const Done lifted = lift();
            if (!lifted.isOk())
            {
                return lifted;
            }
        }
        if (mLifted.has_value())
        {
            mLifted->shown = { x, y };
            putDown();
            return true;
        }
        const Picture::Cel* pCel = std::as_const(mKept.picture).findCel((std::size_t)mFrame, mLayer);
        const Picture::Layer& layer = getChosenLayer();
        const bool isFixed = layer.has(Picture::Layer::BACKGROUND) || !layer.has(Picture::Layer::CHANGEABLE);
        if (pCel == nullptr || isFixed)
        {
            return Done::failure(isFixed ? layer.name + " stays where it is" : "there's nothing in this layer here");
        }
        const std::shared_ptr<const Picture::Pixels> pMoved = pCel->pPixels;
        const Dot from = { pCel->x, pCel->y };
        startOver();
        for (Picture::Frame& frame : mPicture.frames)
        {
            for (Picture::Cel& cel : frame.cels)
            {
                const bool isIt = cel.layer == mLayer && cel.pPixels == pMoved; // With those that are linked
                cel.x = isIt ? from.x + x : cel.x;
                cel.y = isIt ? from.y + y : cel.y;
            }
        }
        CORE_ASSERT(mIsShowing);
        return true;
    }

    Done Artwork::turn(Turn how)
    {
        drop();
        if (!mLifted.has_value())
        {
            const Done lifted = lift();
            if (!lifted.isOk())
            {
                return lifted;
            }
        }
        Lifted& lifted = *mLifted;
        const engine::Image old = lifted.pixels;
        const Mask mask = lifted.mask;
        const int width = isQuarter(how) ? old.getHeight() : old.getWidth();
        const int height = isQuarter(how) ? old.getWidth() : old.getHeight();
        // About its middle
        const Dot corner = { lifted.corner.x + (old.getWidth() - width) / 2, lifted.corner.y + (old.getHeight() - height) / 2 };
        lifted.pixels = engine::Image(width, height, engine::BLANK);
        lifted.mask = { .width = mask.width, .height = mask.height };
        for (int i = 0; i < width * height; i++)
        {
            const Dot to = { i % width, i / width };
            const Dot from = findTurned(to, old.getWidth(), old.getHeight(), how);
            lifted.pixels.setPixel(to.x, to.y, old.getPixel(from.x, from.y));
            mask.has(lifted.corner.x + from.x, lifted.corner.y + from.y) ? lifted.mask.add(corner.x + to.x, corner.y + to.y) : void();
        }
        lifted.corner = corner;
        putDown();
        const bool hadSelected = !mask.isIn.empty();
        keep(isQuarter(how) ? "Turn" : "Flip");
        hadSelected ? void() : mLifted.reset();
        CORE_ASSERT(width > 0 && height > 0);
        return true;
    }
}
