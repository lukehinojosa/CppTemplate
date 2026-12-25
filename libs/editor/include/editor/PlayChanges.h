#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include <objects/HandChange.h>
#include <objects/World.h>

namespace editor
{
    using objects::ObjectState;
    using objects::ObjectStates;
    // Which can be kept in the scene that the game's was made from
    using PlayChange = objects::HandChange;

    // What's different between an object before and after someone changed it. The game had no part in that, as it was held
    // meanwhile.
    std::vector<PlayChange> findPlayChanges(const objects::World& world, const ObjectStates& before, const ObjectStates& after);

    // All of those, with later ones in place of what they changed again
    class PlayChanges
    {
    public:
        void add(PlayChange change);
        void remove(std::size_t which);
        void clear();
        const std::vector<PlayChange>& getAll() const { return mList; }
        // Another number each time it changes
        int getVersion() const { return mVersion; }

    private:
        void addValue(PlayChange change);
        void addMove(PlayChange change);
        void addComponent(PlayChange change);
        void addRemoved(PlayChange change);
        // What was done to something that was itself added belongs to that. Whether it was.
        [[nodiscard]] bool isPartOfAdded(const PlayChange& change);
        PlayChange* findSame(const PlayChange& change);

        std::vector<PlayChange> mList;
        int mVersion = 0;
    };
}
