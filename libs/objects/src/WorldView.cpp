#include "objects/WorldView.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <engine/DrawSettings.h>
#include <engine/Effects.h>
#include <engine/FrameCosts.h>
#include <engine/Frustum.h>
#include <engine/Tools.h>

#include "objects/Camera.h"
#include "objects/Wind.h"
#include "objects/World.h"

namespace objects
{
    namespace
    {
        constexpr float SHADOWS_NEAR = 22.0f; // Metres, for shadows that aren't cut into pages
        constexpr float SHADOWS_FAR = 150.0f;
        constexpr int MOST_REFLECTION = 512;

        // What white smoke looks like in it
        engine::Color findAround(const engine::Lighting& lighting)
        {
            const engine::SunLight& sun = lighting.sun;
            const float height = std::clamp(normalize(sun.direction).y * 4.0f, 0.0f, 1.0f);
            const engine::Vector3 shine = { (float)sun.color.r / 255.0f, (float)sun.color.g / 255.0f, (float)sun.color.b / 255.0f };
            const engine::Vector3 light = lighting.surroundings.level * lighting.ambient + shine * (sun.intensity * height * 0.4f);
            const auto show = [](float amount) { return (unsigned char)std::lround(std::sqrt(std::clamp(amount, 0.0f, 1.0f)) * 255.0f); };
            CORE_ASSERT(std::isfinite(light.x + light.y + light.z));
            return { show(light.x), show(light.y), show(light.z), 255 };
        }

        void suit(engine::Lighting& lighting, const engine::Quality& quality)
        {
            CORE_ASSERT(quality.shadowMapSize > 0);
            lighting.setPlain(quality.hasPlainLight);
            lighting.setShadowMapSize(quality.shadowMapSize);
            lighting.setLightShadowMapSize(quality.lightShadowMapSize);
            lighting.setReflectionSize(std::min(quality.reflectionSize, MOST_REFLECTION));
            lighting.shadowPages = quality.shadowPages;
            lighting.shadowCascades = quality.shadowCascades;
            lighting.softShadows = quality.softShadows;
            lighting.lightsAtOnce = quality.lightsAtOnce;
            lighting.rays = quality.getRays();
            lighting.mist.detail = quality.mist;
            lighting.water = quality.water;
        }
    }

    void WorldView::load(const engine::Quality& quality)
    {
        CORE_ASSERT(!mIsLoaded);
        if (!mLighting.init(quality.shadowMapSize))
        {
            engine::logWarning("OBJECTS: couldn't set up the lighting, so the scene will look plain");
        }
        mLighting.shadowExtent = SHADOWS_NEAR;
        mLighting.shadowReach = SHADOWS_FAR;
        mIsLoaded = true;
        CORE_ASSERT(!mLighting.isCasting());
    }

    void WorldView::unload()
    {
        CORE_ASSERT(!mLighting.isCasting());
        if (mIsLoaded)
        {
            mLighting.unload();
            mLighting.blockers.clear();
        }
        mBlocking = 0;
        mIsLoaded = false;
    }

    void WorldView::drawSolids(const World& world, const LeftOut* pLeftOut) const
    {
        CORE_ASSERT(mIsLoaded);
        world.draw({ .lighting = mLighting, .pSeen = &mLighting.getCasterFrustum(), .pLeftOut = pLeftOut });
    }

    void WorldView::lookAround(const Frame& frame, bool isFlat)
    {
        engine::Nooks& nooks = mLighting.getNooks();
        const Camera* pCamera = frame.pCamera;
        CORE_ASSERT(!mLighting.isCasting());
        nooks.isLookingFor = frame.quality.hasNooks && !isFlat && (pCamera == nullptr || pCamera->hasDarkCorners);
        const bool isForCamera = frame.quality.hasScreenEffects && pCamera != nullptr && pCamera->needsDistances();
        nooks.isFine = !isFlat && (isForCamera || mLighting.isEyeNearWater);
        nooks.radius = pCamera != nullptr ? pCamera->darkCornersReach : engine::Nooks().radius;
        CORE_ASSERT(nooks.radius > 0.0f);
    }

    void WorldView::prepare(const World& world, const Frame& frame)
    {
        const engine::Quality& quality = frame.quality;
        if (!CORE_ASSERT(mIsLoaded) || !CORE_ASSERT(!mLighting.isCasting()))
        {
            return;
        }
        world.followSheets();
        suit(mLighting, quality);

        const std::uint64_t blocking = frame.pLeftOut == nullptr ? world.findBlocking() : 0; // What isn't drawn hides nothing
        if (blocking != mBlocking)
        {
            mBlocking = blocking;
            mLighting.blockers.clear();
            if (blocking != 0)
            {
                world.addBlockers(mLighting.blockers);
            }
        }

        // Objects put in whatever there is
        mLighting.pBakedLight = nullptr;
        mLighting.lights.clear();
        mLighting.sun = {};
        mLighting.sun.intensity = 0.0f;
        mLighting.surroundings = {};
        mLighting.ambient = 1.0f;
        mLighting.fog = {};
        mLighting.eyeFog.reset();
        mLighting.isEyeNearWater = false;
        mLighting.waterShade = {};
        const Wind* pWind = world.findComponent<Wind>();
        mLighting.pWind = pWind != nullptr && pWind->isInUse() ? &pWind->get() : nullptr;
        const engine::Vector3 eye = frame.whole.position;
        if (frame.pStudio != nullptr)
        {
            frame.pStudio->light(mLighting, eye);
        }
        const LeftOut* pGone = frame.isGone ? frame.pLeftOut : nullptr;
        world.light(mLighting, eye, pGone);
        if (frame.pEffects != nullptr)
        {
            frame.pEffects->addLights(mLighting.lights);
        }
        world.drawSoon({ mLighting, quality, frame.main, frame.whole, frame.isAside }, frame.pLeftOut);
        const bool isFlat = engine::isFlat(frame.whole);
        mLighting.fog = isFlat ? engine::Fog{} : mLighting.fog; // As how far off things are says nothing then

        const auto drawCasters = [this, &world, pGone]() { drawSolids(world, pGone); };
        const auto drawSeen = [this, &world, &frame]() { drawSolids(world, frame.pLeftOut); };
        mLighting.renderShadows(frame.whole, eye, drawCasters);
        mLighting.renderMist(frame.whole);
        lookAround(frame, isFlat);
        mLighting.renderNooks(mLighting.getNooks().isLookingFor || mLighting.getNooks().isFine ? frame.main : engine::View{}, drawSeen);
        mLighting.renderRays(frame.drawn, drawSeen);
    }

    void WorldView::draw(const World& world, const engine::View& view, const LeftOut* pLeftOut)
    {
        if (!CORE_ASSERT(mIsLoaded))
        {
            return;
        }
        mLighting.apply(view);
        const engine::Frustum seen(view.view * view.projection);
        const Drawing drawing = { .lighting = mLighting, .pSeen = &seen, .pView = &view, .pLeftOut = pLeftOut };
        engine::setBlend(engine::Blend::NONE);
        {
            const engine::CostPart part("Solid things");
            world.draw(drawing);
        }
        engine::setBlend(engine::Blend::NORMAL);
        const engine::CostPart part("See-through things");
        world.drawLast(drawing);
        CORE_ASSERT(!mLighting.isCasting());
    }

    void WorldView::draw(engine::Effects& effects, const engine::View& view) const
    {
        if (!CORE_ASSERT(mIsLoaded) || mLighting.isShowingPart())
        {
            return;
        }
        effects.setSurroundings(engine::isFlat(view) ? engine::WHITE : findAround(mLighting)); // As colours are just as they were painted then
        effects.setFog(mLighting.eyeFog.value_or(mLighting.fog), mLighting.sun.direction);
        effects.draw(view);
        CORE_ASSERT(!mLighting.isCasting());
    }
}
