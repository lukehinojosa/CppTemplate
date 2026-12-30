#include "editor/HandedInput.h"

#include <algorithm>

#include <core/Assert.h>
#include <engine/Display.h>
#include <engine/Input.h>

namespace editor
{
    namespace
    {
        [[nodiscard]] bool hasFinger(const FarFingers& fingers, int id)
        {
            return std::any_of(fingers.begin(), fingers.end(), [id](const FarFinger& finger) { return finger.id == id; });
        }
    }

    void FingerKeeper::hear(const FarFingers& now)
    {
        for (const FarFinger& finger : mNow)
        {
            if (!hasFinger(now, finger.id) && !hasFinger(mTaken, finger.id) && !hasFinger(mMissed, finger.id) && !mMissed.isFull())
            {
                const bool isKept = mMissed.push(finger);
                CORE_ASSERT(isKept);
            }
        }
        mNow = now;
        CORE_ASSERT(mNow.size() == now.size());
        CORE_ASSERT(mMissed.size() <= FarFingers::capacity());
    }

    FarFingers FingerKeeper::take()
    {
        FarFingers all = mNow;
        for (const FarFinger& finger : mMissed)
        {
            if (all.isFull() || !all.push(finger))
            {
                break;
            }
        }
        mMissed.clear();
        mTaken = all;
        CORE_ASSERT(all.size() >= mNow.size());
        CORE_ASSERT(mMissed.empty());
        return all;
    }

    void FingerKeeper::clear()
    {
        mNow.clear();
        mMissed.clear();
        mTaken.clear();
    }

    void HandedInput::use(InputSource& source)
    {
        if (!hasSource())
        {
            mWasPrimary = engine::touch().isPrimary();
        }
        mpSource = &source;
        CORE_ASSERT(hasSource());
    }

    void HandedInput::letGo(const InputSource& source)
    {
        if (mpSource != &source)
        {
            return;
        }
        mpSource = nullptr;
        mHanded = {};
        mContacts.clear();
        engine::touch().setPrimary(mWasPrimary);
        engine::touch().update(mContacts, 0.0);
        CORE_ASSERT(!hasSource());
        CORE_ASSERT(mContacts.empty());
    }

    void HandedInput::update(engine::GameArea& area, bool isPlaying, float dt)
    {
        area.pFar = nullptr;
        if (!hasSource())
        {
            return;
        }
        CORE_ASSERT(area.width > 0 && area.height > 0);
        CORE_ASSERT(dt >= 0.0f);
        const engine::Vector2 moved = engine::getMouseMovement();
        const bool isUsedHere = area.hasMouse && (moved.x != 0.0f || moved.y != 0.0f || engine::isMouseDown(engine::MouseButton::LEFT) || engine::isMouseDown(engine::MouseButton::RIGHT));
        mHanded = {};
        mpSource->give(mHanded, { isPlaying, isUsedHere, dt });
        updateFingers(area, isPlaying, dt);
        area.pFar = isPlaying ? &mHanded.input : nullptr;
    }

    void HandedInput::updateFingers(const engine::GameArea& area, bool isPlaying, float dt)
    {
        const float scale = engine::uiScaleFor(area.width, area.height, engine::Pointer::FINGER);
        const float width = (float)area.width / scale; // As its menus count
        const float height = (float)area.height / scale;
        CORE_ASSERT(width > 0.0f && height > 0.0f);
        mContacts.clear();
        for (const FarFinger& finger : mHanded.fingers)
        {
            if (isPlaying)
            {
                mContacts.push_back({ finger.id, { finger.x * width, finger.y * height } });
            }
        }
        engine::Touch& touch = engine::touch();
        touch.setPrimary(mHanded.isForFingers);
        touch.update(mContacts, dt);
        const engine::Touch::Pointer& pointer = touch.pointer();
        if (pointer.visible && !mHanded.input.mouse.has_value())
        {
            engine::FarMouse mouse;
            mouse.at = { pointer.position.x / width, pointer.position.y / height };
            mouse.buttons[(std::size_t)engine::MouseButton::LEFT] = pointer.down;
            mouse.isFinger = true;
            mHanded.input.mouse = mouse;
        }
        CORE_ASSERT(mContacts.size() <= mHanded.fingers.size());
    }
}
