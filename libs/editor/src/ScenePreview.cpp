#include "ScenePreview.h"

#include <optional>
#include <utility>

#include <core/Assert.h>
#include <engine/Display.h>
#include <engine/Tools.h>
#include <objects/Camera.h>
#include <objects/World.h>

namespace editor
{
    namespace
    {
        engine::GameConfig quieten(engine::GameConfig config)
        {
            config.audio = false;
            config.vr = false;
            config.keepsSettings = false;
            return config;
        }
    }

    ScenePreview::ScenePreview(engine::GameConfig config, const objects::World& world) : engine::Game(quieten(std::move(config))), mWorld(world)
    {
    }

    void ScenePreview::onInit()
    {
        mView.load(getQuality());
    }

    void ScenePreview::onShutdown()
    {
        mView.unload();
    }

    void ScenePreview::onRenderOffscreen()
    {
        objects::Camera* pCamera = mWorld.findComponent<objects::Camera>();
        if (pCamera != nullptr)
        {
            pCamera->aim(getCamera());
            setBackground(pCamera->isFlat ? std::optional(pCamera->background) : std::nullopt);
        }
        CORE_ASSERT(!mWorld.isPlaying());
        mView.prepare(mWorld, { .quality = getQuality(), .main = getMainView(), .whole = getWholeView(), .drawn = getDrawnViews(), .pCamera = pCamera });
        getLook() = pCamera != nullptr ? pCamera->makeLook(&mView.getLighting().getNooks()) : engine::ScreenLook();
    }

    void ScenePreview::onDraw3D()
    {
        mView.draw(mWorld, getView());
    }

    void ScenePreview::onDraw2D()
    {
        const engine::Vector2 screen = { (float)engine::getWindowWidth(), (float)engine::getWindowHeight() };
        CORE_ASSERT(!mWorld.isPlaying());
        for (const objects::World* pWorld : { &mWorld, static_cast<const objects::World*>(mWorld.getGlobal()) }) // What's Global is over the rest
        {
            if (pWorld != nullptr && screen.x > 0.0f && screen.y > 0.0f)
            {
                pWorld->settleCanvases(screen, engine::uiScale());
                pWorld->drawCanvases();
            }
        }
    }
}
