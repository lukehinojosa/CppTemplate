#pragma once

#include <string>

#include <engine/Game.h>

namespace editor
{
    // Plays a stage with the project's own settings and controls, and nothing else of its game. Nothing it does is kept.
    class StageGame : public engine::Game
    {
    public:
        // The scene's data has to be there under that name; see objects::setOpenScene()
        StageGame(engine::GameConfig config, const std::string& scene);

    private:
        void onInit() override;

        std::string mScene;
    };
}
