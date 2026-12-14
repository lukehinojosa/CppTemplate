#pragma once

#include <vector>

#include "Assert.h"
#include "Component.h"
#include "Trackable.h"

namespace core
{
    // Fixed-capacity pool of one component type, stored contiguously so updates walk memory in order
    template<class T>
    class ComponentPool : public Trackable
    {
    public:
        void init(unsigned int capacity)
        {
            // Sized once and never resized, so pointers into the array stay valid
            CORE_ASSERT(getNumInUse() == 0); // Anything still using a component would be left with a bad pointer
            mComponents.clear();
            mComponents.resize(capacity);
            mInUse.assign(capacity, false);
            mFreeIndices.clear();
            for (unsigned int i = capacity; i > 0; i--)
            {
                mFreeIndices.push_back(i - 1);
            }
            CORE_ASSERT(mFreeIndices.size() == capacity);
        }

        // Returns nullptr when the pool is full
        [[nodiscard]] T* acquire(Entity* pOwner)
        {
            if (mFreeIndices.empty())
            {
                return nullptr;
            }

            unsigned int index = mFreeIndices.back();
            if (!CORE_ASSERT(index < mComponents.size()) || !CORE_ASSERT(!mInUse[index]))
            {
                return nullptr;
            }
            mFreeIndices.pop_back();
            mInUse[index] = true;

            T* pComponent = &mComponents[index];
            static_cast<Component*>(pComponent)->mpOwner = pOwner;
            return pComponent;
        }

        void release(T* pComponent)
        {
            if (pComponent == nullptr)
            {
                return;
            }

            const std::size_t index = (std::size_t)(pComponent - mComponents.data());
            if (!CORE_ASSERT(index < mComponents.size()) || !CORE_ASSERT(mInUse[index]))
            {
                return; // From another pool, or released already
            }

            mComponents[index] = T(); // Reset to a clean slot
            mInUse[index] = false;
            mFreeIndices.push_back((unsigned int)index);
        }

        void updateAll(double dt)
        {
            if (!CORE_ASSERT(dt >= 0.0) || !CORE_ASSERT(mInUse.size() == mComponents.size()))
            {
                return;
            }
            for (unsigned int i = 0; i < mComponents.size(); i++)
            {
                if (mInUse[i])
                {
                    mComponents[i].update(dt);
                }
            }
        }

        void drawAll()
        {
            if (!CORE_ASSERT(mInUse.size() == mComponents.size()))
            {
                return;
            }
            for (unsigned int i = 0; i < mComponents.size(); i++)
            {
                if (mInUse[i])
                {
                    mComponents[i].draw();
                }
            }
        }

        unsigned int getCapacity() const { return (unsigned int)mComponents.size(); }
        unsigned int getNumInUse() const { return (unsigned int)(mComponents.size() - mFreeIndices.size()); }

    private:
        std::vector<T> mComponents;
        std::vector<bool> mInUse;
        std::vector<unsigned int> mFreeIndices;
    };
}
