#include "editor/History.h"

#include <algorithm>
#include <utility>

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        objects::GameObject* findObject(const objects::World& world, objects::Id id)
        {
            objects::Object* pFound = world.find(id);
            return pFound != nullptr ? pFound->as<objects::GameObject>() : nullptr;
        }

        bool has(const History::States& states, objects::Id id)
        {
            return std::any_of(states.begin(), states.end(), [id](const History::State& state) { return state.id == id; });
        }

        std::vector<PlayChange> addTogether(std::vector<PlayChange> first, std::vector<PlayChange> then)
        {
            if (first.empty() || then.empty())
            {
                return first.empty() ? then : first;
            }
            PlayChanges all;
            for (std::vector<PlayChange>* pEach : { &first, &then })
            {
                for (PlayChange& change : *pEach)
                {
                    all.add(std::move(change));
                }
            }
            CORE_ASSERT(!all.getAll().empty());
            return all.getAll();
        }
    }

    History::States History::capture(const objects::World& world, const std::vector<objects::Id>& ids)
    {
        States states;
        if (ids.size() == 1) // So that dragging a value doesn't go through the whole scene each frame
        {
            objects::GameObject* pObject = findObject(world, ids.front());
            if (pObject != nullptr)
            {
                states.push_back({ ids.front(), objects::World::describe(*pObject), world.findPlace(*pObject) });
            }
            return states;
        }
        for (objects::GameObject* pObject : world.list())
        {
            CORE_ASSERT(pObject != nullptr);
            if (std::find(ids.begin(), ids.end(), pObject->getId()) != ids.end())
            {
                states.push_back({ pObject->getId(), objects::World::describe(*pObject), world.findPlace(*pObject) });
            }
        }
        CORE_ASSERT(states.size() <= ids.size());
        return states;
    }

    std::uint64_t History::nextNumber()
    {
        static std::uint64_t last = 0;
        last++;
        CORE_ASSERT(last != 0);
        return last;
    }

    void History::dropUndone()
    {
        mSaved = mSaved > (std::ptrdiff_t)mDone ? -1 : mSaved; // It was one of those
        mSteps.erase(mSteps.begin() + (std::ptrdiff_t)mDone, mSteps.end());
        CORE_ASSERT(getRedo() == nullptr);
    }

    void History::dropShared()
    {
        const auto isShared = [](const Step& step) { return step.isShared; };
        const std::ptrdiff_t done = (std::ptrdiff_t)mDone;
        if (std::any_of(mSteps.begin() + done, mSteps.end(), isShared))
        {
            dropUndone();
        }
        const auto last = std::find_if(mSteps.rbegin(), mSteps.rend(), isShared);
        const std::ptrdiff_t gone = mSteps.rend() - last;
        CORE_ASSERT(gone <= (std::ptrdiff_t)mSteps.size());
        mSteps.erase(mSteps.begin(), mSteps.begin() + gone);
        mDone -= (std::size_t)gone;
        mSaved = std::max<std::ptrdiff_t>(mSaved - gone, -1);
        CORE_ASSERT(mDone <= mSteps.size());
    }

    void History::add(Step step)
    {
        CORE_ASSERT(!step.name.empty());
        const bool isMore = mIsOpen && !step.key.empty() && mDone > 0 && mDone == mSteps.size() && mSteps.back().key == step.key;
        if (isMore)
        {
            mSteps.back().after = std::move(step.after);
            mSteps.back().changes = addTogether(std::move(mSteps.back().changes), std::move(step.changes));
            mSaved = mSaved == (std::ptrdiff_t)mDone ? -1 : mSaved;
            return;
        }
        dropUndone();
        mIsOpen = !step.key.empty();
        step.number = step.number != 0 ? step.number : nextNumber();
        mSteps.push_back(std::move(step));
        if (mSteps.size() > MOST)
        {
            mOldChanges = addTogether(std::move(mOldChanges), std::move(mSteps.front().changes));
            mSteps.erase(mSteps.begin());
            mSaved = std::max<std::ptrdiff_t>(mSaved - 1, -1);
        }
        mDone = mSteps.size();
        CORE_ASSERT(getRedo() == nullptr);
    }

    void History::clear()
    {
        mSteps.clear();
        mOldChanges.clear();
        mDone = 0;
        mSaved = 0;
        mIsOpen = false;
        CORE_ASSERT(isSaved());
    }

    void History::addChangesTo(PlayChanges& changes) const
    {
        CORE_ASSERT(mDone <= mSteps.size());
        for (const PlayChange& change : mOldChanges)
        {
            changes.add(change);
        }
        for (std::size_t i = 0; i < mDone; i++)
        {
            for (const PlayChange& change : mSteps[i].changes)
            {
                changes.add(change);
            }
        }
    }

    std::vector<PlayChange> History::listChangesSince(std::uint64_t moment) const
    {
        std::vector<PlayChange> changes;
        CORE_ASSERT(mDone <= mSteps.size());
        for (std::size_t i = 0; i < mDone; i++)
        {
            if (mSteps[i].moment >= moment)
            {
                changes.insert(changes.end(), mSteps[i].changes.begin(), mSteps[i].changes.end());
            }
        }
        CORE_ASSERT(changes.empty() || mDone > 0);
        return changes;
    }

    std::vector<core::Data*> History::listData(const std::vector<objects::Id>& except)
    {
        std::vector<core::Data*> list;
        for (Step& step : mSteps)
        {
            CORE_ASSERT(!step.name.empty());
            for (States* pStates : { &step.before, &step.after })
            {
                for (State& state : *pStates)
                {
                    if (std::find(except.begin(), except.end(), state.id) == except.end())
                    {
                        list.push_back(&state.data);
                    }
                }
            }
        }
        CORE_ASSERT(!list.empty() || mSteps.empty() || !except.empty());
        return list;
    }

    void History::change(objects::World& world, const States& from, const States& to)
    {
        for (const State& state : from)
        {
            objects::GameObject* pObject = findObject(world, state.id);
            if (pObject == nullptr) // It went with what it was inside
            {
                continue;
            }
            if (!has(to, state.id))
            {
                world.remove(*pObject);
            }
            else if (!world.move(*pObject, pObject->getParent(), objects::World::Keep::OWN_PLACE)) // Last, out of the way of those that are put back
            {
                CORE_ASSERT(false);
            }
        }
        for (const State& state : to)
        {
            const objects::GameObject* pObject = world.restore(state.data, state.place);
            CORE_ASSERT(pObject != nullptr);
        }
    }

    const History::Step* History::undo(objects::World& world)
    {
        if (mDone == 0)
        {
            return nullptr;
        }
        mDone--;
        mIsOpen = false;
        change(world, mSteps[mDone].after, mSteps[mDone].before);
        CORE_ASSERT(getRedo() == &mSteps[mDone]);
        return &mSteps[mDone];
    }

    const History::Step* History::redo(objects::World& world)
    {
        if (mDone == mSteps.size())
        {
            return nullptr;
        }
        change(world, mSteps[mDone].before, mSteps[mDone].after);
        mDone++;
        mIsOpen = false;
        CORE_ASSERT(getUndo() != nullptr);
        return getUndo();
    }
}
