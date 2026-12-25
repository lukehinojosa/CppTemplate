#pragma once

#include <functional>
#include <memory>

namespace engine
{
    class Game;

    // Makes the game that main() asked for, from the same settings each time
    using GameMaker = std::function<std::unique_ptr<Game>()>;

    enum class GameFlow
    {
        RUN,
        HOLD, // Drawn again just as it is
        STEP // One fixed step
    };

    // Something that runs games inside itself in place of the window they'd have, as the editor does. See HostedGame.
    class GameHost
    {
    public:
        virtual ~GameHost() = default;
        // Takes over from runGame(), and returns once it's closed
        virtual void run(const GameMaker& makeGame) = 0;
    };

    // Set before main() starts, so that no game's own code has to know
    void setGameHost(GameHost* pHost);
    GameHost* getGameHost();
}
