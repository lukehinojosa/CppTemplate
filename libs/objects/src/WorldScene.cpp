#include "objects/WorldScene.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <core/Assert.h>
#include <engine/Conversions.h>
#include <engine/Game.h>
#include <engine/Loader.h>
#include <engine/SceneManager.h>
#include <engine/Tools.h>

#include "objects/Camera.h"
#include "objects/Character.h"
#include "objects/GlobalScene.h"

namespace objects
{
    namespace
    {
        constexpr float ABOVE = 0.2f; // Metres over a place that its ground is looked for from
        constexpr float DEEPEST = 30.0f;
        constexpr float NOWHERE = -1.0e9f;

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
    }

    WorldScene::WorldScene(std::string file, const core::Config& settings) : mFile(std::move(file)), mSettings(settings)
    {
        CORE_ASSERT(!mFile.empty());
    }

    void WorldScene::setFile(const std::string& file)
    {
        CORE_ASSERT(!file.empty());
        CORE_ASSERT(!isLoaded());
        mFile = file;
        mIsFresh = false;
    }

    void WorldScene::read()
    {
        if (mpSounds == nullptr && mSettings.isLoaded())
        {
            mpSounds = std::make_unique<engine::SoundBank>(getAudio());
            mpSounds->readSettings(mSettings);
        }
        mWorld.setServices({ &getAudio(), &getInput(), &getHeadset(), &getScenes(), &getCamera(), &getGizmos(), &mEffects, mpSounds.get(), &getSavedValues(), &getBindings() });
        const core::Result<bool> result = mWorld.loadFile(mFile);
        if (!result.isOk())
        {
            engine::logWarning("OBJECTS: couldn't open %s, as %s", mFile.c_str(), result.getError().c_str());
        }
        mIsFresh = true;
        CORE_ASSERT(!mWorld.isPlaying());
    }

    void WorldScene::onPrepare(engine::Loader& loader)
    {
        GlobalScene::bring(getScenes(), getConfig().globalScene, mSettings);
        read();
        if (mpSounds != nullptr)
        {
            mpSounds->load(mSettings, "assets", loader);
        }
        mWorld.prepare(loader);
    }

    void WorldScene::onUnload()
    {
        mWorld.unload();
        mView.unload();
        mEffects.unload();
        mIsViewLoaded = false;
        CORE_ASSERT(mWorld.getCount() == 0);
    }

    void WorldScene::onEnter()
    {
        if (!mIsViewLoaded)
        {
            mView.load(getQuality());
            mEffects.load(mSettings);
            mEffects.setFloor([this](engine::Vector3 place) { return findFloor(place); });
            mIsViewLoaded = true;
        }
        if (!mIsFresh)
        {
            read();
        }
        mIsFresh = false;
        const engine::Scene* pGlobal = getScenes().getGlobal();
        mWorld.setGlobal(pGlobal != nullptr ? getScenes().getGlobal()->getWorld() : nullptr);
        mWorld.start();
        CORE_ASSERT(mWorld.isPlaying());
    }

    void WorldScene::onExit()
    {
        mWorld.stop();
        mEffects.clear();
        showFlat({});
        CORE_ASSERT(!mWorld.isPlaying());
    }

    void WorldScene::onFixedUpdate(double dt)
    {
        CORE_ASSERT(dt > 0.0);
        mWorld.fixedUpdate((float)dt);
    }

    void WorldScene::onUpdate(double frameDt, double alpha)
    {
        CORE_ASSERT(frameDt >= 0.0);
        mWorld.update((float)frameDt, (float)alpha);
        if (const Camera* pCamera = mWorld.findComponent<Camera>())
        {
            pCamera->aim(getCamera());
            showFlat(pCamera->isFlat ? std::optional(pCamera->background) : std::nullopt);
        }
        if (!mWorld.isPaused())
        {
            mEffects.update((float)frameDt);
        }
        if (mpSounds != nullptr)
        {
            mpSounds->update((float)frameDt);
        }
    }

    float WorldScene::findFloor(engine::Vector3 place) const
    {
        const auto look = [this, place](const cyclone::RigidBody* pIgnore) { return mWorld.getPhysics().castRay(engine::toCyclone(place + engine::Vector3{ 0.0f, ABOVE, 0.0f }), { 0, -1, 0 }, (cyclone::real)DEEPEST, { .pIgnore = pIgnore }); };
        cyclone::WorldHit hit = look(nullptr);
        const GameObject* pOwner = hit.isHit() ? mWorld.findOwner(*hit.pCollider) : nullptr;
        if (pOwner != nullptr && pOwner->get<Character>() != nullptr)
        {
            hit = look(hit.pCollider->pBody); // Under whoever is standing there
        }
        CORE_ASSERT(hit.distance >= 0);
        return hit.isHit() ? (float)hit.point.y : NOWHERE;
    }

    void WorldScene::drawEffects()
    {
        const engine::Lighting& lighting = mView.getLighting();
        CORE_ASSERT(!lighting.isCasting());
        mEffects.setSurroundings(findAround(lighting));
        mEffects.setFog(lighting.fog, lighting.sun.direction);
        mEffects.draw(getView());
    }

    void WorldScene::onRenderOffscreen()
    {
        if (const Camera* pCamera = mWorld.findComponent<Camera>())
        {
            pCamera->aim(getCamera()); // Again, as the game has set how wide it sees since
        }
        mView.prepare(mWorld, { getQuality(), getMainView(), getWholeView(), getDrawnViews() });
    }

    void WorldScene::onDraw3D()
    {
        mView.draw(mWorld, getView());
        drawEffects();
    }

    void WorldScene::onDraw2D()
    {
        mWorld.draw2D();
    }
}
