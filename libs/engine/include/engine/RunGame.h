#pragma once

#include <memory>
#include <type_traits>
#include <utility>

#include "GameHost.h"

namespace engine
{
    // Goes to the folder the program is in if its files are there and not here, so that it can be started from anywhere.
    // Call it before reading any files; Game does it as well.
    void enterGameFolder();

    // Makes a game and runs it until it quits, which is all main() needs to do once it has the settings
    template<typename T, typename... Args>
    void runGame(Args&&... args)
    {
        if (GameHost* pHost = getGameHost())
        {
            pHost->run([... kept = std::decay_t<Args>(args)]() -> std::unique_ptr<Game> { return std::make_unique<T>(kept...); });
            return;
        }
        // Not on main's stack, which goes away in the browser, where run() never returns
        static std::unique_ptr<T> pGame;
        pGame = std::make_unique<T>(std::forward<Args>(args)...);
        pGame->run();
        pGame.reset();
    }
}
