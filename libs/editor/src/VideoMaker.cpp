#include "VideoMaker.h"

#include <algorithm>
#include <span>
#include <utility>

#include <core/Assert.h>

#include "shaders/picture_planes.comp.h"

namespace editor
{
    namespace
    {
        constexpr int BLOCK = 16; // Video is made of squares this large
        constexpr int MOST_MISTAKES = 5; // Then it's taken not to work here

        int roundUp(int size)
        {
            CORE_ASSERT(size > 0);
            return (size + BLOCK - 1) / BLOCK * BLOCK;
        }
    }

    VideoMaker::~VideoMaker()
    {
        CORE_ASSERT(mWay == Way::NONE);
        CORE_ASSERT(mVideo == 0);
    }

    bool VideoMaker::canUse(Way way) const
    {
        CORE_ASSERT((std::size_t)way < mHasFailed.size());
        if (way == Way::NONE || mHasFailed[(std::size_t)way] || !engine::ComputeShader::isPossible())
        {
            return false;
        }
        return way == Way::CARD ? engine::graphics::hasVideo() : SystemVideo::isPossible();
    }

    VideoMaker::Way VideoMaker::findWay(Way wanted) const
    {
        for (const Way way : { wanted, Way::CARD, Way::SYSTEM })
        {
            if (canUse(way))
            {
                return way;
            }
        }
        CORE_ASSERT(!canUse(Way::CARD));
        CORE_ASSERT(!canUse(Way::SYSTEM));
        return Way::NONE;
    }

    bool VideoMaker::start(const engine::graphics::VideoShape& shape, Way way)
    {
        letGo();
        CORE_ASSERT(way != Way::NONE);
        CORE_ASSERT(shape.width > 0 && shape.height > 0);
        if (!mSplitter.isLoaded())
        {
            mSplitter = engine::ComputeShader(shaders::PICTURE_PLANES_COMP);
        }
        const std::size_t size = (std::size_t)roundUp(shape.width) * (std::size_t)roundUp(shape.height) * 3 / 2;
        const std::size_t count = way == Way::CARD ? 1 : mSteps.size(); // The card copies it at once
        bool isMade = mSplitter.isLoaded();
        for (std::size_t i = 0; i < count && isMade; i++)
        {
            mSteps[i].planes = engine::ComputeBuffer(size / sizeof(std::uint32_t), sizeof(std::uint32_t));
            isMade = mSteps[i].planes.isLoaded();
        }
        if (isMade && way == Way::CARD)
        {
            mVideo = engine::graphics::makeVideo(shape);
            isMade = mVideo != 0;
        }
        if (isMade && way == Way::SYSTEM)
        {
            mpSystem = std::make_unique<SystemVideo>(shape, SystemVideo::Maker::BEST);
        }
        mWay = way;
        mShape = shape;
        mIsWholeWanted = true;
        return isMade;
    }

    bool VideoMaker::split(const engine::TextureHandle& picture, const engine::ComputeBuffer& planes)
    {
        constexpr int ACROSS = 4; // What each thread of the shader does
        constexpr int DOWN = 2;
        if (!CORE_ASSERT(mSplitter.isLoaded()) || !CORE_ASSERT(planes.isLoaded()))
        {
            return false;
        }
        mSplitter.set("picture", picture);
        mSplitter.set("planes", planes);
        mSplitter.set("width", picture.width);
        mSplitter.set("height", picture.height);
        mSplitter.set("rowBytes", roundUp(mShape.width));
        mSplitter.set("rows", roundUp(mShape.height));
        mSplitter.run(roundUp(mShape.width) / ACROSS, roundUp(mShape.height) / DOWN);
        return true;
    }

    bool VideoMaker::ask(const engine::TextureHandle& picture, Way way, std::uint32_t mark, int rate, int bitsPerSecond)
    {
        const engine::graphics::VideoShape shape{ picture.width / 2 * 2, picture.height / 2 * 2, rate, bitsPerSecond };
        CORE_ASSERT(rate > 0 && bitsPerSecond > 0);
        if (picture.id == 0 || shape.width <= 0 || shape.height <= 0 || way == Way::NONE)
        {
            return false;
        }
        const bool isSame = way == mWay && shape.width == mShape.width && shape.height == mShape.height && shape.rate == mShape.rate && shape.bitsPerSecond == mShape.bitsPerSecond;
        if (!isSame && !start(shape, way))
        {
            giveUp();
            return false;
        }
        Step& step = mSteps[mWay == Way::CARD ? 0 : mAsked % mSteps.size()];
        if (mMarks.size() >= mSteps.size() || step.isRead || !split(picture, step.planes))
        {
            return false;
        }
        if (mWay == Way::CARD && !engine::graphics::addPicture(mVideo, step.planes.getId(), mIsWholeWanted))
        {
            return false;
        }
        if (mWay == Way::SYSTEM)
        {
            step.planes.ask(0, step.planes.getCount());
            step.isRead = true;
            step.isWhole = mIsWholeWanted;
        }
        mIsWholeWanted = false;
        mMarks.push_back(mark);
        mAsked++;
        CORE_ASSERT(mMarks.size() <= mSteps.size());
        return true;
    }

    // What has been read back goes on to the system, one after the other
    void VideoMaker::handOver()
    {
        CORE_ASSERT(mpSystem != nullptr);
        CORE_ASSERT(mHanded <= mAsked);
        Step& step = mSteps[mHanded % mSteps.size()];
        if (mHanded == mAsked || mpSystem->isFull())
        {
            return;
        }
        mPlanes.resize(step.planes.getCount() * sizeof(std::uint32_t));
        if (step.planes.take(std::span<std::uint32_t>((std::uint32_t*)mPlanes.data(), step.planes.getCount())))
        {
            mpSystem->give(mPlanes, step.isWhole);
            step.isRead = false;
            mHanded++;
        }
    }

    bool VideoMaker::take(Piece& piece)
    {
        if (mWay == Way::NONE || mMarks.empty())
        {
            return false;
        }
        if (mWay == Way::SYSTEM)
        {
            handOver();
        }
        const bool isThere = mWay == Way::CARD ? engine::graphics::takePicture(mVideo, piece.bytes, piece.isWhole) : mpSystem->take(piece.bytes, piece.isWhole);
        if (mWay == Way::SYSTEM && mpSystem->hasFailed())
        {
            giveUp();
            return false;
        }
        if (!isThere)
        {
            return false;
        }
        piece.width = mShape.width;
        piece.height = mShape.height;
        piece.mark = mMarks.front();
        mMarks.erase(mMarks.begin());
        CORE_ASSERT(piece.width > 0 && piece.height > 0);
        CORE_ASSERT(mMarks.size() < mSteps.size());
        if (!piece.bytes.empty())
        {
            mMistakes = 0;
            return true;
        }
        mIsWholeWanted = true;
        mMistakes++;
        if (mMistakes >= MOST_MISTAKES)
        {
            giveUp();
        }
        return false;
    }

    void VideoMaker::giveUp()
    {
        CORE_ASSERT(mWay != Way::NONE);
        mHasFailed[(std::size_t)mWay] = true;
        letGo();
        CORE_ASSERT(mWay == Way::NONE);
    }

    void VideoMaker::letGo()
    {
        engine::graphics::freeVideo(std::exchange(mVideo, 0));
        mpSystem.reset();
        mSteps = {};
        mMarks.clear();
        mAsked = 0;
        mHanded = 0;
        mMistakes = 0;
        mWay = Way::NONE;
        CORE_ASSERT(mVideo == 0);
        CORE_ASSERT(mpSystem == nullptr);
    }
}
