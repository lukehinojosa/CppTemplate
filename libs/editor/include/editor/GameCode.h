#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include <core/Result.h>
#include <engine/CodeLibrary.h>
#include <engine/GameHost.h>

#include "Window.h"

namespace editor
{
    // The code of the game that's open. A copy of its library is loaded, so that it can be built again meanwhile. What was
    // loaded before stays until the editor closes, so nothing can be left pointing at code that's gone.
    class GameCode : private engine::GameHost
    {
    public:
        // Where the copies go. Those of earlier runs are deleted. The engine's library mustn't change once it's in use.
        void open(const std::string& copies, const std::string& engine);

        // The newest build of a game. Fails with the reason, and then there's no game.
        [[nodiscard]] core::Result<bool> load(const std::string& library);
        void clear();
        [[nodiscard]] bool isLoaded() const { return mpUsed != nullptr; }
        // Whether that library is what's loaded, or it has been built again since
        [[nodiscard]] bool isNewest(const std::string& library) const;

        // Runs the game's main(), which reads its settings, and gives what makes the game it would have started. Null when
        // it doesn't start any.
        engine::GameMaker findGame();
        // Those that the game adds to the editor
        const std::vector<WindowMaker>& getWindowMakers() const;

    private:
        struct Loaded
        {
            std::string path; // Of the copy
            engine::CodeLibrary library;
            std::vector<WindowMaker> makers;
        };

        void run(const engine::GameMaker& makeGame) override;
        std::string findCopy(const std::string& library) const;

        std::string mCopies;
        std::string mEngine;
        std::int64_t mEngineTime = 0;
        std::vector<std::unique_ptr<Loaded>> mLoaded;
        const Loaded* mpUsed = nullptr;
        engine::GameMaker mFound;
    };
}
