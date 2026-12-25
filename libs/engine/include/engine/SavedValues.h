#pragma once

#include <optional>
#include <string>
#include <string_view>

#include <core/Data.h>

#include "Saves.h"

namespace engine
{
    // Small things a game remembers between runs by name, such as the best score, all in one file. Components do it by marking
    // a value they publish as saved, with nothing to call here; see "Named values" in the README. For progress that players keep
    // in slots, see Saves.
    class SavedValues
    {
    public:
        // Reads what was saved for the game with that title. Without one nothing outlasts the game.
        void open(const std::string& title);

        // Nothing when there's none by that name
        const core::Data& get(std::string_view name) const { return mValues.get(name); }
        // A group with every one
        const core::Data& getAll() const { return mValues; }
        // Goes in the file soon after
        void set(std::string_view name, const core::Data& value);
        void remove(std::string_view name);
        void clear();

        // Once a frame, which writes the file when it's time to
        void update(float dt);
        // Now, if anything has changed. False when it couldn't be.
        [[nodiscard]] bool save();

    private:
        void noteChange();

        std::optional<Saves> mFile;
        core::Data mValues = core::Data::makeGroup();
        bool mIsUnsaved = false;
        float mSinceChange = 0.0f; // Seconds, since the last one
        float mSinceUnsaved = 0.0f; // And since the first that isn't in the file
    };
}
