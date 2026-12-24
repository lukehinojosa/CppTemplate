#include "SceneRenderer.h"

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/Light.h>
#include <objects/Sky.h>
#include <objects/World.h>

namespace editor
{
    namespace
    {
        constexpr engine::Color CHOSEN_COLOR = { 255, 150, 40, 255 };
        constexpr engine::Color BACKDROP = { 52, 56, 62, 255 };

        // As good as games start with, but without what only makes up for a slow graphics card, or expects one view
        engine::Quality makeSceneQuality(bool isSmall)
        {
            engine::Quality quality = engine::makeQuality(isSmall ? engine::QualityLevel::MEDIUM : engine::QualityLevel::HIGH);
            quality.resolution = 1.0f;
            quality.autoResolution = false;
            quality.upscaler = engine::Upscaler::NONE;
            quality.rays = {};
            quality.reflectionSize = 0;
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
        const engine::Quality quality = makeSceneQuality(shot.isSmall);
        if (!mIsLoaded)
        {
            mView.load(quality);
            mIsLoaded = true;
        }
        if (shot.isInStudio && mStudio.getCount() == 0)
        {
            lightStudio();
        }
        const objects::World* pStudio = shot.isInStudio ? &mStudio : nullptr;
        engine::ScenePicture::Steps steps;
        steps.prepare = [this, &world, &quality, pStudio](const engine::View& view)
        {
            engine::ViewList views;
            const bool isKept = views.push(view);
            CORE_ASSERT(isKept);
            mView.prepare(world, { quality, view, view, views, pStudio });
        };
        steps.draw = [this, &world, &shot](const engine::View& view)
        {
            mView.draw(world, view);
            if (shot.hasGrid)
            {
                mGrid.draw(view);
            }
        };
        steps.finish = [this, &shot](const engine::View& view) { drawOutline(view, shot); };
        engine::ScenePicture::Job job;
        job.camera = shot.camera;
        job.width = shot.width;
        job.height = shot.height;
        job.background = BACKDROP;
        job.furthest = (double)quality.drawDistance;
        return mPicture.draw(job, steps);
    }

    void SceneRenderer::lightStudio()
    {
        CORE_ASSERT(mStudio.getCount() == 0);
        objects::GameObject& sun = mStudio.add("Sun");
        sun.setAngles({ -42.0f, -35.0f, 0.0f });
        objects::Light& light = sun.add<objects::Light>();
        light.kind = objects::Light::Kind::SUN;
        light.color = { 255, 248, 238, 255 };
        light.intensity = 3.0f;
        light.castsShadows = true;
        objects::Sky& sky = mStudio.add("Sky").add<objects::Sky>();
        sky.look = objects::Sky::Look::PAINTED;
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
