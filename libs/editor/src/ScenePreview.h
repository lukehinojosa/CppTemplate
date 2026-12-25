#pragma once

#include <engine/Game.h>
#include <objects/WorldView.h>

namespace objects
{
    class World;
}

namespace editor
{
    // Shows the open scene as the game's own camera would see it, without anything in it moving
    class ScenePreview : public engine::Game
    {
    public:
        // Drawn as well as the game itself is, going by its settings
        ScenePreview(engine::GameConfig config, const objects::World& world);

    private:
        void onInit() override;
        void onShutdown() override;
        void onRenderOffscreen() override;
        void onDraw3D() override;
        void onDraw2D() override;

        const objects::World& mWorld;
        objects::WorldView mView;
    };
}
