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

    void History::add(Step step)
    {
        CORE_ASSERT(!step.name.empty());
        const bool isMore = mIsOpen && !step.key.empty() && mDone > 0 && mDone == mSteps.size() && mSteps.back().key == step.key;
        if (isMore)
        {
            mSteps.back().after = std::move(step.after);
            mSaved = mSaved == (std::ptrdiff_t)mDone ? -1 : mSaved;
            return;
        }
        if (mSaved > (std::ptrdiff_t)mDone)
        {
            mSaved = -1; // It was one of those that are given up now
        }
        mSteps.erase(mSteps.begin() + (std::ptrdiff_t)mDone, mSteps.end());
        mIsOpen = !step.key.empty();
        mSteps.push_back(std::move(step));
        if (mSteps.size() > MOST)
        {
            mSteps.erase(mSteps.begin());
            mSaved = std::max<std::ptrdiff_t>(mSaved - 1, -1);
        }
        mDone = mSteps.size();
        CORE_ASSERT(getRedo() == nullptr);
    }

    void History::clear()
    {
        mSteps.clear();
        mDone = 0;
        mSaved = 0;
        mIsOpen = false;
        CORE_ASSERT(isSaved());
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
