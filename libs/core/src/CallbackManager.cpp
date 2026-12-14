#include "core/CallbackManager.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"

namespace core
{
    CallbackID CallbackManager::addTimed(double delaySeconds, std::function<void()> func)
    {
        if (!CORE_ASSERT(func != nullptr) || !CORE_ASSERT(std::isfinite(delaySeconds) && delaySeconds >= 0.0))
        {
            return 0;
        }
        std::unique_ptr<Callback> pCallback = std::make_unique<Callback>();
        pCallback->id = mNextID++;
        pCallback->func = std::move(func);
        pCallback->delay = delaySeconds;
        pCallback->remaining = delaySeconds;

        CallbackID id = pCallback->id;
        mCallbacks.push_back(std::move(pCallback));
        return id;
    }

    CallbackID CallbackManager::addRepeating(double delaySeconds, std::function<void()> func)
    {
        const CallbackID id = addTimed(delaySeconds, std::move(func));
        if (id != 0)
        {
            CORE_ASSERT(mCallbacks.back()->id == id);
            mCallbacks.back()->repeat = true;
        }
        return id;
    }

    CallbackID CallbackManager::addConditional(std::function<bool()> condition, std::function<void()> func)
    {
        if (!CORE_ASSERT(condition != nullptr) || !CORE_ASSERT(func != nullptr))
        {
            return 0;
        }
        std::unique_ptr<Callback> pCallback = std::make_unique<Callback>();
        pCallback->id = mNextID++;
        pCallback->func = std::move(func);
        pCallback->condition = std::move(condition);

        CallbackID id = pCallback->id;
        mCallbacks.push_back(std::move(pCallback));
        return id;
    }

    bool CallbackManager::cancel(CallbackID id)
    {
        if (!CORE_ASSERT(id != 0)) // What a failed add gives back
        {
            return false;
        }
        for (std::unique_ptr<Callback>& pCallback : mCallbacks)
        {
            if (pCallback->id == id && !pCallback->cancelled)
            {
                // Flagged rather than erased so cancelling from inside a callback is safe
                pCallback->cancelled = true;
                return true;
            }
        }
        return false;
    }

    void CallbackManager::clear()
    {
        if (!mIsUpdating)
        {
            mCallbacks.clear();
            return;
        }
        // One of them is running right now, so flag them all and let update() remove them
        for (std::unique_ptr<Callback>& pCallback : mCallbacks)
        {
            if (CORE_ASSERT(pCallback != nullptr))
            {
                pCallback->cancelled = true;
            }
        }
    }

    void CallbackManager::update(double dtSeconds)
    {
        if (!CORE_ASSERT(std::isfinite(dtSeconds) && dtSeconds >= 0.0) || !CORE_ASSERT(!mIsUpdating))
        {
            return;
        }

        mIsUpdating = true;
        // Index loop, since a callback can add new callbacks and grow the vector
        const std::size_t count = mCallbacks.size();
        for (std::size_t i = 0; i < count; i++)
        {
            Callback& callback = *mCallbacks[i];
            if (callback.cancelled)
            {
                continue;
            }
            callback.remaining -= dtSeconds;
            const bool shouldFire = callback.condition ? callback.condition() : callback.remaining <= 0.0;
            if (!shouldFire)
            {
                continue;
            }
            callback.remaining += callback.delay;
            callback.cancelled = callback.cancelled || !callback.repeat;
            callback.func();
        }
        mIsUpdating = false;
        removeFinished();
        CORE_ASSERT(mCallbacks.size() <= mNextID);
    }

    void CallbackManager::removeFinished()
    {
        mCallbacks.erase(std::remove_if(mCallbacks.begin(), mCallbacks.end(), [](const std::unique_ptr<Callback>& pCallback)
        {
            return pCallback->cancelled;
        }), mCallbacks.end());
    }
}
