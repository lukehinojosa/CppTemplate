#include "objects/WorldScene.h"

#include <utility>

#include <core/Assert.h>
#include <engine/Loader.h>
#include <engine/SceneManager.h>
#include <engine/Tools.h>

#include "objects/Camera.h"

namespace objects
{
    WorldScene::WorldScene(std::string file) : mFile(std::move(file))
    {
        CORE_ASSERT(!mFile.empty());
    }

    void WorldScene::read()
    {
        mWorld.setServices({ &getAudio(), &getInput(), &getHeadset(), &getScenes(), &getCamera(), &getGizmos() });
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
        read();
        mWorld.prepare(loader);
    }

    void WorldScene::onUnload()
    {
        mWorld.unload();
        mView.unload();
        mIsViewLoaded = false;
        CORE_ASSERT(mWorld.getCount() == 0);
    }

    void WorldScene::onEnter()
    {
        if (!mIsViewLoaded)
        {
            mView.load(getQuality());
            mIsViewLoaded = true;
        }
        if (!mIsFresh)
        {
            read();
        }
        mIsFresh = false;
        mWorld.start();
        CORE_ASSERT(mWorld.isPlaying());
    }

    void WorldScene::onExit()
    {
        mWorld.stop();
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
        }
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
    }
}
