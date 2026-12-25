#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include <core/Data.h>
#include <objects/SceneConflicts.h>
#include <objects/World.h>

namespace editor
{
    // What's still to be settled in the open scene since Git merged it, and what was decided about each so far. The file
    // keeps those that aren't, so that some can be left for later or for someone else.
    class Settling
    {
    public:
        struct Standing
        {
            std::optional<objects::Side> side{}; // Which the scene has, or neither when it was changed to something else
            bool isSettled = false; // Undoing takes that back
        };

        void open(const core::Data& scene);
        void clear() { open({}); }
        // Puts those that aren't settled in what's about to be saved, as the scene is now
        void write(core::Data& scene) const;
        // Once that has been, the rest are done with. Whether those were the last.
        [[nodiscard]] bool finish(const core::Data& saved);

        // For when the scene has that side already, or something else that's to stay
        void decide(std::size_t which, std::optional<objects::Side> side);
        // Whether anything was decided since it was opened or saved
        [[nodiscard]] bool isChanged() const { return mIsChanged; }
        // Whether there are any that nobody has been shown yet
        [[nodiscard]] bool takeNew();
        void rename(const std::string& from, const std::string& to);

        const objects::Conflicts& getConflicts() const { return mConflicts; }
        [[nodiscard]] bool isEmpty() const { return mConflicts.list.empty(); }
        std::vector<Standing> findStandings(const core::Data& scene) const;
        // For telling people about what's in a scene
        static objects::SceneNames findNames(const core::Data& scene, const objects::World* pGlobal);

    private:
        struct Decision
        {
            bool isMade = false;
            std::optional<objects::Side> side{};
        };

        objects::Conflicts mConflicts;
        std::vector<Decision> mDecisions; // One for each
        bool mIsChanged = false;
        bool mIsNew = false;
    };
}
