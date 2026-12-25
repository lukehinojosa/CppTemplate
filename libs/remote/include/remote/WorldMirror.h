#pragma once

#include <functional>
#include <memory>

#include <core/Data.h>
#include <objects/World.h>

namespace remote
{
    // In the editor: a world that's as the one a WorldTeller tells of. It doesn't play, so nothing in it happens by itself.
    class WorldMirror
    {
    public:
        WorldMirror() = default;
        ~WorldMirror();
        WorldMirror(const WorldMirror&) = delete;
        WorldMirror& operator=(const WorldMirror&) = delete;

        // Leaves out what's said of those that were changed here since, as the game hadn't heard of that yet
        void read(const core::Data& message, const std::function<bool(objects::Id)>& isChanged);
        void clear();
        // Null when the game has none. Another one when the game goes to another scene.
        objects::World* getWorld() const { return mpWorld.get(); }

    private:
        void replace(std::unique_ptr<objects::World> pWorld);

        std::unique_ptr<objects::World> mpWorld;
        std::unique_ptr<objects::World> mpLast; // Empty. Until there's yet another, so nobody takes a new one for it.
    };
}
