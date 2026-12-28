#include "engine/FrameCosts.h"

#include <algorithm>

#include <raylib.h>
#include <rlgl.h>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr double SUMMARY_SECONDS = 0.5;
        constexpr int FRAMES_IN_FLIGHT = 8; // More than the card is ever behind
        FrameCosts* pMeasuring = nullptr;
    }

    FrameCosts* FrameCosts::getCurrent()
    {
        return pMeasuring;
    }

    FrameCosts::~FrameCosts()
    {
        CORE_ASSERT(pMeasuring != this);
        pMeasuring = pMeasuring == this ? nullptr : pMeasuring;
    }

    void FrameCosts::forget()
    {
        CORE_ASSERT(mDepth == 0);
        CORE_ASSERT(pMeasuring != this);
        mParts.clear();
        mCounted.clear();
        mSlots = 1;
        mFrames = 0;
        mGraphicsFrames = 0;
        mStaleGraphics = FRAMES_IN_FLIGHT;
        mSummary = {};
        mProcessorHistory.clear();
        mGraphicsHistory.clear();
    }

    void FrameCosts::show(Summary summary, History processor, History graphics)
    {
        CORE_ASSERT(pMeasuring != this);
        CORE_ASSERT(summary.number > 0 && !summary.costs.empty());
        mSummary = std::move(summary);
        mProcessorHistory = std::move(processor);
        mGraphicsHistory = std::move(graphics);
    }

    void FrameCosts::beginFrame()
    {
        if (!CORE_ASSERT(pMeasuring == nullptr) || !CORE_ASSERT(mDepth == 0))
        {
            return;
        }
        if (mParts.empty())
        {
            mParts.push_back({ .name = "Frame", .slot = 0 });
            mSummaryStart = GetTime();
            mStaleGraphics = FRAMES_IN_FLIGHT;
        }
        pMeasuring = this;
        mTooDeep = 0;
        mOpen[0] = { 0, 0, GetTime() };
        mDepth = 1;
    }

    void FrameCosts::endFrame()
    {
        if (!CORE_ASSERT(pMeasuring == this) || !CORE_ASSERT(mDepth == 1))
        {
            return;
        }
        const double now = GetTime();
        const double seconds = now - mOpen[0].start;
        mParts[0].processor += seconds;
        mParts[0].uses++;
        mDepth = 0;
        mFrames++;
        pMeasuring = nullptr;
        keep(mProcessorHistory, seconds);
        if (now - mSummaryStart >= SUMMARY_SECONDS)
        {
            summarize(now);
        }
    }

    void FrameCosts::count(std::string_view name, double count)
    {
        CORE_ASSERT(pMeasuring == this);
        CORE_ASSERT(!name.empty() && count >= 0.0);
        std::vector<Counted>::iterator it = std::find_if(mCounted.begin(), mCounted.end(), [name](const Counted& each) { return each.all.name == name; });
        if (it == mCounted.end())
        {
            mCounted.push_back({ .all = { std::string(name), 0.0 } });
            it = mCounted.end() - 1;
        }
        it->all.count += count;
        it->frames++;
    }

    void FrameCosts::keep(History& history, double seconds)
    {
        CORE_ASSERT(seconds >= 0.0);
        if (history.size() >= MOST_KEPT)
        {
            history.erase(history.begin());
        }
        history.push_back((float)seconds);
        CORE_ASSERT(history.size() <= MOST_KEPT);
    }

    void FrameCosts::addGraphics(double seconds, std::span<const double> parts)
    {
        CORE_ASSERT(seconds >= 0.0);
        if (mStaleGraphics > 0 || mParts.empty())
        {
            mStaleGraphics = std::max(mStaleGraphics - 1, 0);
            return;
        }
        double told = 0.0;
        for (Part& part : mParts)
        {
            const double each = part.slot > 0 && (std::size_t)part.slot < parts.size() ? parts[(std::size_t)part.slot] : 0.0;
            part.graphics += each;
            told += each;
        }
        mParts[0].graphics += std::max(seconds - told, 0.0);
        mGraphicsFrames++;
        keep(mGraphicsHistory, seconds);
        CORE_ASSERT(mGraphicsFrames > 0);
    }

    int FrameCosts::findPart(std::string_view name, int inside, bool isDrawn)
    {
        CORE_ASSERT(!name.empty());
        CORE_ASSERT(inside >= 0 && inside < (int)mParts.size());
        const auto it = std::find_if(mParts.begin(), mParts.end(), [name, inside](const Part& part) { return part.inside == inside && part.name == name; });
        if (it != mParts.end())
        {
            return (int)(it - mParts.begin());
        }
        if (mParts.size() >= MOST_PARTS)
        {
            return NONE;
        }
        const bool hasSlot = isDrawn && mSlots < (int)graphics::MOST_TIMER_PARTS;
        mParts.push_back({ .name = std::string(name), .inside = inside, .slot = hasSlot ? mSlots : NONE });
        mSlots += hasSlot ? 1 : 0;
        return (int)mParts.size() - 1;
    }

    void FrameCosts::split(int slot) const
    {
        CORE_ASSERT(slot >= 0 && slot < mSlots);
        CORE_ASSERT(pMeasuring == this);
        if (IsWindowReady() && graphics::canSplitTimers())
        {
            rlDrawRenderBatchActive(); // What waits in there belongs to the part before
            graphics::splitTimer((std::size_t)slot);
        }
    }

    void FrameCosts::open(std::string_view name, bool isDrawn)
    {
        CORE_ASSERT(mDepth > 0);
        const Open outer = mOpen[mDepth - 1];
        const int part = mDepth < MOST_DEEP && mTooDeep == 0 ? findPart(name, outer.part, isDrawn) : NONE;
        if (part == NONE)
        {
            mTooDeep++; // Its time is only in what it's inside
            return;
        }
        const int own = mParts[(std::size_t)part].slot;
        const int slot = isDrawn && own != NONE ? own : outer.slot;
        if (slot != outer.slot)
        {
            split(slot);
        }
        mOpen[mDepth] = { part, slot, GetTime() };
        mDepth++;
        CORE_ASSERT(mDepth <= MOST_DEEP);
    }

    void FrameCosts::close()
    {
        if (mTooDeep > 0)
        {
            mTooDeep--;
            return;
        }
        if (!CORE_ASSERT(mDepth > 1))
        {
            return;
        }
        mDepth--;
        const Open& open = mOpen[mDepth];
        Part& part = mParts[(std::size_t)open.part];
        part.processor += GetTime() - open.start;
        part.uses++;
        const int outer = mOpen[mDepth - 1].slot;
        if (outer != open.slot)
        {
            split(outer);
        }
        CORE_ASSERT(part.processor >= 0.0);
    }

    std::vector<int> FrameCosts::listInOrder() const
    {
        std::vector<int> ordered;
        std::vector<int> waiting = { 0 };
        CORE_ASSERT(!mParts.empty());
        // Bounded: each part waits once
        while (!waiting.empty())
        {
            const int part = waiting.back();
            waiting.pop_back();
            ordered.push_back(part);
            for (int i = (int)mParts.size() - 1; i > part; i--) // What's inside one was always made after it
            {
                if (mParts[(std::size_t)i].inside == part && mParts[(std::size_t)i].uses > 0)
                {
                    waiting.push_back(i);
                }
            }
        }
        CORE_ASSERT(ordered.size() <= mParts.size());
        return ordered;
    }

    void FrameCosts::summarize(double now)
    {
        CORE_ASSERT(mFrames > 0);
        CORE_ASSERT(now >= mSummaryStart);
        for (std::size_t i = mParts.size() - 1; i > 0; i--)
        {
            mParts[(std::size_t)mParts[i].inside].graphics += mParts[i].graphics;
        }
        mSummary.costs.clear();
        std::vector<int> depths(mParts.size(), 0);
        for (const int which : listInOrder())
        {
            const Part& part = mParts[(std::size_t)which];
            depths[(std::size_t)which] = part.inside == NONE ? 0 : depths[(std::size_t)part.inside] + 1;
            mSummary.costs.push_back({ part.name, depths[(std::size_t)which], part.processor / mFrames, part.graphics / std::max(mGraphicsFrames, 1) });
        }
        mSummary.tallies.clear();
        for (const Counted& counted : mCounted)
        {
            mSummary.tallies.push_back({ counted.all.name, counted.all.count / counted.frames });
        }
        mCounted.clear();
        mSummary.hasGraphics = mGraphicsFrames > 0;
        mSummary.hasGraphicsParts = mSummary.hasGraphics && graphics::canSplitTimers();
        mSummary.number++;
        for (Part& part : mParts)
        {
            part.uses = 0;
            part.processor = 0.0;
            part.graphics = 0.0;
        }
        mSummaryStart = now;
        mFrames = 0;
        mGraphicsFrames = 0;
    }

    CostPart::CostPart(std::string_view name, Of of) : mpCosts(FrameCosts::getCurrent())
    {
        CORE_ASSERT(!name.empty());
        if (mpCosts != nullptr)
        {
            mpCosts->open(name, of == Of::ALL);
        }
    }

    CostPart::~CostPart()
    {
        CORE_ASSERT(mpCosts == FrameCosts::getCurrent());
        if (mpCosts != nullptr)
        {
            mpCosts->close();
        }
    }
}
