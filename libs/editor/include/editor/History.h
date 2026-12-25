#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include <objects/World.h>

namespace editor
{
    // The changes made to a world, to go back and forth through. Each keeps the objects it changed as they were before and
    // after, by their Ids, so it still works once they've been made again.
    class History
    {
    public:
        struct State
        {
            objects::Id id;
            core::Data data;
            std::size_t place = 0; // Among its parent's children
        };
        // In the order a world lists them, so each comes after what it's inside
        using States = std::vector<State>;

        struct Step
        {
            std::string name; // Such as "Rename Lamp"
            States before; // Without those that weren't there yet
            States after; // Without those that no longer are
            std::vector<objects::Id> chosenBefore;
            std::vector<objects::Id> chosenAfter;
            std::string key{}; // Steps with the same one, in a row, are one until close(), such as while a slider is dragged
            std::uint64_t number = 0; // Each later step of any history has a higher one. Given unless it has one already.
            bool isShared = false; // Another history has the other half of it, by the same number
        };

        static States capture(const objects::World& world, const std::vector<objects::Id>& ids);

        void add(Step step);
        static std::uint64_t nextNumber();
        // Those that could be done again
        void dropUndone();
        // Those with another half that has gone, along with all before them, as they can't be gone back through any more
        void dropShared();
        void close() { mIsOpen = false; }
        void clear();

        // The step that was undone or done again, or null when there are none
        const Step* undo(objects::World& world);
        const Step* redo(objects::World& world);
        // Null when there's nothing to undo or redo
        const Step* getUndo() const { return mDone > 0 ? &mSteps[mDone - 1] : nullptr; }
        const Step* getRedo() const { return mDone < mSteps.size() ? &mSteps[mDone] : nullptr; }

        // Every description there is, of all but some objects, to be changed along with something outside the world
        std::vector<core::Data*> listData(const std::vector<objects::Id>& except = {});

        // Whether the world is as it was when that was last said
        [[nodiscard]] bool isSaved() const { return mSaved == (std::ptrdiff_t)mDone; }
        void setSaved() { mSaved = (std::ptrdiff_t)mDone; close(); }
        // Such as when what was opened hadn't been saved
        void setUnsaved() { mSaved = -1; }

        static constexpr std::size_t MOST = 500; // The oldest go

    private:
        static void change(objects::World& world, const States& from, const States& to);

        std::vector<Step> mSteps;
        std::size_t mDone = 0; // How many of those are in the world. Those after can be done again.
        std::ptrdiff_t mSaved = 0; // How many were when it was saved, or -1 when there's no going back to that
        bool mIsOpen = false;
    };
}
