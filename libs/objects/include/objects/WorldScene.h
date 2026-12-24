#pragma once

#include <string>

#include <engine/Scene.h>

#include "World.h"
#include "WorldView.h"

namespace objects
{
    // One of a game's scenes, made from a scene file: getScenes().add<objects::WorldScene>("yard", "assets/yard.scene");
    // Each time it's entered it starts as the file has it. Make a class from it to add things such as menus, calling these
    // as well in whatever it overrides.
    class WorldScene : public engine::Scene
    {
    public:
        explicit WorldScene(std::string file);

        World* getWorld() override { return &mWorld; }

    protected:
        void onPrepare(engine::Loader& loader) override;
        void onUnload() override;
        void onEnter() override;
        void onExit() override;
        void onFixedUpdate(double dt) override;
        void onUpdate(double frameDt, double alpha) override;
        void onRenderOffscreen() override;
        void onDraw3D() override;

        WorldView& getWorldView() { return mView; }

    private:
        void read();

        std::string mFile;
        World mWorld;
        WorldView mView;
        bool mIsFresh = false; // As the file has it
        bool mIsViewLoaded = false;
    };
}
