#include "engine/ComputedPoints.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include "CardSprites.h"
#include "EffectPictures.h"
#include "core/Assert.h"
#include "core/Platform.h"
#include "engine/DrawSettings.h"
#include "engine/EffectDesign.h"
#include "engine/FrameCosts.h"

namespace engine
{
    namespace
    {
        constexpr std::size_t POINT_SIZE = 12 * sizeof(float); // The same as in scene_point.hlsli

        // Phones would have to start their picture again to do it while they draw
        bool mustArrangeAhead()
        {
            return core::IS_ANDROID;
        }

        float findScale(const Matrix& place)
        {
            const float across = length(Vector3{ place.m0, place.m1, place.m2 });
            const float up = length(Vector3{ place.m4, place.m5, place.m6 });
            CORE_ASSERT(std::isfinite(across) && std::isfinite(up));
            return std::max({ across, up, length(Vector3{ place.m8, place.m9, place.m10 }) });
        }
    }

    ComputedPoints::ComputedPoints() = default;
    ComputedPoints::~ComputedPoints() = default;

    int ComputedPoints::getMost()
    {
        return core::IS_ANDROID ? 16384 : 262144;
    }

    void ComputedPoints::clear()
    {
        mSteps = 0;
        mTime = 0.0f;
        mIsArranged = false;
        CORE_ASSERT(isEmpty());
    }

    bool ComputedPoints::fit(int count)
    {
        CORE_ASSERT(count > 0);
        if (mpTools == nullptr)
        {
            mpTools = CardTools::share();
            Image pictures = drawUsualPictures();
            multiplyBySolidity(pictures);
            mPictures = Texture(pictures);
            mPictures.setSmoothing(Smoothing::MIPMAPS);
            mpSprites = std::make_unique<CardSprites>();
        }
        if (mPoints[0].getCount() < (std::size_t)count)
        {
            std::generate(mPoints.begin(), mPoints.end(), [count]() { return ComputeBuffer((std::size_t)count, POINT_SIZE); });
        }
        const bool isWhole = mpTools != nullptr && mpTools->areLoaded() && mPictures.isLoaded();
        return isWhole && mPoints[0].isLoaded() && mPoints[1].isLoaded() && mpSprites->fit((std::size_t)count);
    }

    void ComputedPoints::step(ComputeShader& shader, int count, const SceneStep& step)
    {
        CORE_ASSERT(shader.isLoaded());
        const int wanted = std::clamp(count, 1, getMost());
        if (wanted != mCount)
        {
            clear();
        }
        mCount = wanted;
        if (!CORE_ASSERT(step.seconds >= 0.0f) || !fit(wanted))
        {
            return;
        }
        mTime += mSteps > 0 ? step.seconds : 0.0f;
        std::swap(mPoints[0], mPoints[1]);
        shader.set("time", mTime);
        shader.set("seconds", mSteps > 0 ? step.seconds : 0.0f);
        shader.set("turn", mSteps);
        shader.set("count", wanted);
        shader.set("hasOther", step.other.has_value() ? 1 : 0);
        shader.set("other", step.other.value_or(Vector3{}));
        shader.set("before", mPoints[1]);
        shader.set("points", mPoints[0]);
        shader.run(wanted);
        mSteps++;
        mIsArranged = false;
    }

    void ComputedPoints::arrange(const View& view, const Matrix& place, const Look& look, const Fog& fog, Vector3 sunDirection)
    {
        const float scale = findScale(place);
        const EyeAxes axes = getEyeAxes(view);
        const Rectangle part = findUsualPicture(look.picture, 0.5f);
        ComputeShader& find = mpTools->arrangePoints;
        mpSprites->beginFinding(find);
        find.set("toWorld", place);
        find.set("toPicture", view.view * view.projection);
        find.set("eye", view.head);
        find.set("scale", scale);
        find.set("margin", Vector2{ std::abs(view.projection.m0), std::abs(view.projection.m5) });
        find.set("count", mCount);
        find.set("isFlat", isFlat(view) ? 1 : 0);
        find.set("isCut", mustArrangeAhead() || view.isBothEyes ? 0 : 1); // The head may have turned by the time it's drawn
        find.set("isSorted", look.isGlowing ? 0 : 1);
        find.set("points", mPoints[0]);
        find.run((int)mpSprites->getRoom());
        if (!look.isGlowing)
        {
            mpSprites->sort(*mpTools);
        }
        ComputeShader& show = mpTools->showPoints;
        mpSprites->beginShowing(show);
        show.set("toWorld", place);
        show.set("eye", view.head);
        show.set("scale", scale);
        show.set("flatForward", axes.back);
        show.set("isFlat", isFlat(view) ? 1 : 0);
        show.set("flatRight", axes.right);
        show.set("isGlowing", look.isGlowing ? 1 : 0);
        show.set("part", Vector4{ part.x, part.y, part.width, part.height });
        show.set("sunDirection", length(sunDirection) > 0.0f ? normalize(sunDirection) : Vector3{ 0.0f, 1.0f, 0.0f });
        fog.upload(show);
        show.set("points", mPoints[0]);
        show.run(mCount);
        CORE_ASSERT(mCount > 0);
        CORE_ASSERT(scale >= 0.0f);
    }

    void ComputedPoints::prepare(const View& view, const Matrix& place, const Look& look, const Fog& fog, Vector3 sunDirection)
    {
        if (isEmpty() || !mustArrangeAhead())
        {
            return;
        }
        CORE_ASSERT(mpTools != nullptr);
        arrange(view, place, look, fog, sunDirection);
        mIsArranged = true;
    }

    void ComputedPoints::draw(const View& view, const Matrix& place, const Look& look, const Fog& fog, Vector3 sunDirection)
    {
        if (isEmpty())
        {
            return;
        }
        const CostPart part("Computed points");
        CORE_ASSERT(mpTools != nullptr && mpSprites != nullptr);
        if (!mIsArranged)
        {
            arrange(view, place, look, fog, sunDirection);
        }
        setBlend(Blend::PREMULTIPLIED);
        setDepthWrite(false);
        setBothSides(true);
        mpSprites->draw(*mpTools, view, mPictures.getHandle());
        setBothSides(false);
        setDepthWrite(true);
        setBlend(Blend::NORMAL);
        CORE_ASSERT(mCount > 0);
    }
}
