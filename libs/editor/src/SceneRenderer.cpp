#include "SceneRenderer.h"

#include <cmath>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/Camera.h>
#include <objects/Light.h>
#include <objects/Sky.h>
#include <objects/World.h>

namespace editor
{
    namespace
    {
        constexpr engine::Color CHOSEN_COLOR = { 255, 150, 40, 255 };
        constexpr const char* STUDIO_SUN = "Sun";

        // As good as games start with, but without what only makes up for a slow graphics card, or expects one view
        engine::Quality makeSceneQuality(const SceneRenderer::Shot& shot)
        {
            const bool isSmall = shot.isSmall;
            engine::Quality quality = engine::makeQuality(isSmall ? engine::QualityLevel::MEDIUM : engine::QualityLevel::HIGH);
            quality.resolution = 1.0f;
            quality.autoResolution = false;
            quality.upscaler = engine::Upscaler::NONE;
            quality.rays = {};
            if (!shot.isInStudio && !isSmall)
            {
                quality.rays.bounces = shot.bounces == engine::Bounces::FINE ? engine::Bounces::QUICK : shot.bounces; // Which looks nearly the same
            }
            quality.reflectionSize = isSmall || shot.isInStudio ? 0 : quality.reflectionSize; // Water shows whether the sky is in it
            quality.clouds = isSmall ? engine::CloudDetail::FLAT : engine::CloudDetail::SHARP;
            quality.shadowPages = isSmall ? 0 : quality.shadowPages; // They take a while to fill
            CORE_ASSERT(quality.resolution == 1.0f);
            return quality;
        }
    }

    bool SceneRenderer::draw(const objects::World& world, const Shot& shot)
    {
        if (!CORE_ASSERT(engine::isWindowOpen()) || !CORE_ASSERT(shot.width > 0 && shot.height > 0))
        {
            return false;
        }
        engine::Quality quality = makeSceneQuality(shot);
        const objects::LeftOut* pLeftOut = shot.leftOut != nullptr ? &shot.leftOut : nullptr;
        quality.shadowPages = pLeftOut == nullptr || shot.isAlone ? quality.shadowPages : 0; // They'd be put where what's left out is
        if (!mIsLoaded)
        {
            mView.load(quality);
            mIsLoaded = true;
        }
        if (shot.isInStudio && mStudio.getCount() == 0)
        {
            lightStudio();
        }
        aimStudio(shot);
        mView.getLighting().shown = shot.part;
        mView.getLighting().viewer = 1; // The Game window is the first
        const objects::World* pStudio = shot.isInStudio ? &mStudio : nullptr;
        engine::ScenePicture::Steps steps;
        steps.prepare = [this, &world, &quality, &shot, pStudio, pLeftOut](const engine::View& view)
        {
            engine::ViewList views;
            const bool isKept = views.push(view);
            CORE_ASSERT(isKept);
            mView.prepare(world, { quality, view, view, views, pStudio, pLeftOut, shot.pEffects, shot.isAlone, world.isPlaying() });
        };
        steps.draw = [this, &world, &shot, pLeftOut](const engine::View& view)
        {
            mGrid.isUpright = shot.is2D;
            if (shot.hasGrid && shot.is2D)
            {
                mGrid.draw(view);
            }
            mView.draw(world, view, pLeftOut);
            if (shot.hasGrid && !shot.is2D)
            {
                mGrid.draw(view);
            }
            shot.pEffects != nullptr ? mView.draw(*shot.pEffects, view) : void();
        };
        steps.finish = [this, &shot](const engine::View& view) { drawOutline(view, shot); };
        const objects::Camera* pCamera = shot.is2D ? world.findComponent<objects::Camera>() : nullptr;
        engine::ScenePicture::Job job;
        job.camera = shot.camera;
        job.width = shot.width;
        job.height = shot.height;
        job.background = pCamera != nullptr && pCamera->isFlat ? pCamera->background : shot.background;
        job.look.isExact = shot.is2D;
        job.furthest = (double)quality.drawDistance;
        job.isExact = shot.part != engine::SurfaceView::LIT;
        return mPicture.draw(job, steps);
    }

    void SceneRenderer::lightStudio()
    {
        CORE_ASSERT(mStudio.getCount() == 0);
        objects::GameObject& sun = mStudio.add(STUDIO_SUN);
        objects::Light& light = sun.add<objects::Light>();
        light.kind = objects::Light::Kind::SUN;
        light.color = { 255, 248, 238, 255 };
        light.intensity = 3.0f;
        light.castsShadows = true;
        objects::Sky& sky = mStudio.add("Sky").add<objects::Sky>();
        sky.look = objects::Sky::Look::PAINTED;
        CORE_ASSERT(mStudio.getCount() == 2);
    }

    void SceneRenderer::aimStudio(const Shot& shot)
    {
        objects::GameObject* pSun = shot.isInStudio ? mStudio.find(STUDIO_SUN) : nullptr;
        if (pSun == nullptr)
        {
            return;
        }
        engine::Vector3 angles = { shot.isDark ? -6.0f : -42.0f, -35.0f, 0.0f }; // Low in the sky and faint at night
        if (shot.isAlone)
        {
            const engine::Vector3 forward = normalize(shot.camera.target - shot.camera.position);
            const engine::Vector3 right = normalize(cross(forward, shot.camera.up));
            const float up = forward.y > 0.1f ? 0.6f : -0.6f; // From lower down when it's seen from below, so that side isn't dark
            const engine::Vector3 way = normalize(forward + right * 0.45f + cross(right, forward) * up);
            angles = { engine::toDegrees(std::asin(way.y)), engine::toDegrees(std::atan2(-way.x, -way.z)), 0.0f };
        }
        CORE_ASSERT(std::isfinite(angles.x) && std::isfinite(angles.y));
        pSun->setAngles(angles);
        pSun->get<objects::Light>()->intensity = shot.isDark ? 0.12f : 3.0f;
        CORE_ASSERT(mStudio.getCount() == 2);
    }

    void SceneRenderer::drawOutline(const engine::View& view, const Shot& shot)
    {
        CORE_ASSERT(mIsLoaded);
        if (shot.outlined.empty())
        {
            return;
        }
        engine::Lighting& lighting = mView.getLighting();
        const auto drawChosen = [&lighting, &shot]()
        {
            for (const objects::GameObject* pObject : shot.outlined)
            {
                CORE_ASSERT(pObject != nullptr);
                objects::World::draw(*pObject, { .lighting = lighting, .pSeen = &lighting.getCasterFrustum(), .isOutline = true });
            }
        };
        mOutline.draw(lighting, view, CHOSEN_COLOR, shot.lineWidth, drawChosen);
    }

    void SceneRenderer::unload()
    {
        if (!engine::isWindowOpen())
        {
            CORE_ASSERT(!mIsLoaded);
            return;
        }
        mStudio.unload();
        mView.unload();
        mGrid.unload();
        mOutline.unload();
        mPicture.unload();
        mIsLoaded = false;
        CORE_ASSERT(mPicture.get().id == 0);
    }
}
