#pragma once

#include <memory>
#include <utility>

namespace engine
{
    // Makes a game and runs it until it quits, which is all main() needs to do once it has the settings
    template<typename T, typename... Args>
    void runGame(Args&&... args)
    {
        // Not on main's stack, which goes away in the browser, where run() never returns
        static std::unique_ptr<T> pGame;
        pGame = std::make_unique<T>(std::forward<Args>(args)...);
        pGame->run();
        pGame.reset();
    }
}
