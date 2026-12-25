#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include <objects/World.h>

namespace editor
{
    // An object as it was at some moment, without what's inside it
    struct ObjectState
    {
        objects::Id id;
        core::Data data;
        std::size_t place = 0; // Among its parent's children
    };
    // In the order a world lists them, so each comes after what it's inside
    using ObjectStates = std::vector<ObjectState>;

    // Something that was changed by hand in a game while it played, which can be kept in the scene it was made from
    struct PlayChange
    {
        enum class Kind
        {
            VALUE,
            ADDED, // An object, with what's inside it
            REMOVED,
            MOVED, // Inside another, out of it, or among those beside it
            COMPONENT_ADDED,
            COMPONENT_REMOVED
        };

        Kind kind = Kind::VALUE;
        std::string scene{}; // The file its world was read from, or empty
        objects::Id object{};
        std::string path{}; // As that was called then
        objects::Id component{}; // None when it's about the object itself
        std::string type{}; // Of that, such as "Light", or "Light:2" for the second
        std::string value{}; // Such as "intensity"
        core::Data was{}; // Before that
        core::Data data{}; // What that was set to, or the whole component, or the place of what was moved
        std::vector<bool> parts{}; // Of a vector, those that were set, as the game can move an object along the others
        objects::Id parent{}; // What it's inside, for where it is
        std::size_t place = 0; // Among those inside that
        bool isElsewhere = false; // It's inside something else, rather than only in another order
        bool isPlaced = false; // Where it is there was set by hand as well
        ObjectStates states{}; // Those that were added or removed, the outermost first
    };

    // What's different between an object before and after someone changed it. The game had no part in that, as it was held
    // meanwhile.
    std::vector<PlayChange> findPlayChanges(const objects::World& world, const ObjectStates& before, const ObjectStates& after);

    // Whether what it did is there already
    [[nodiscard]] bool isKept(const objects::World& world, const PlayChange& change);
    // Why it can't be made there, or empty
    std::string findKeepProblem(const objects::World& world, const PlayChange& change);
    // Whether a value is still what it was before it was changed, or anything else hasn't been done there
    [[nodiscard]] bool isStillBefore(const objects::World& world, const PlayChange& change);
    // What a value would be there once it's kept
    core::Data findKeptValue(const objects::World& world, const PlayChange& change);
    core::Data readKeptValue(const objects::World& world, const PlayChange& change);
    // Only when there's no problem
    void keepChange(objects::World& world, const PlayChange& change);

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
