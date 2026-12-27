#pragma once

#include <memory>
#include <string>

#include <core/Config.h>
#include <engine/Effects.h>
#include <engine/Scene.h>
#include <engine/SoundBank.h>
#include <engine/Wind.h>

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
        // The settings can have sounds and effects for its components to go by; see engine::SoundBank and engine::Effects
        explicit WorldScene(std::string file, const core::Config& settings = {});

        World* getWorld() override { return &mWorld; }
        std::string getFile() const override { return mFile; }
        void setFile(const std::string& file) override;

    protected:
        void onPrepare(engine::Loader& loader) override;
        void onUnload() override;
        void onEnter() override;
        void onExit() override;
        void onFixedUpdate(double dt) override;
        void onUpdate(double frameDt, double alpha) override;
        void onRenderOffscreen() override;
        void onDraw3D() override;
        void onDraw2D() override;

        WorldView& getWorldView() { return mView; }

    private:
        void read();
        // How high the ground is under a place, for what falls onto it
        float findFloor(engine::Vector3 place) const;
        void followWind();

        std::string mFile;
        core::Config mSettings;
        std::unique_ptr<engine::SoundBank> mpSounds; // Null without any settings
        engine::Effects mEffects;
        engine::Wind mWind; // As the scene has it, for those
        World mWorld;
        WorldView mView;
        bool mIsFresh = false; // As the file has it
        bool mIsViewLoaded = false;
    };
}
