#include "engine/Touch.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <raymath.h>

#include "Platform.h"
#include "engine/Display.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr double PRESS_DELAY = 0.08; // seconds a finger waits for a second one before it presses
        constexpr float MOVE_SLOP = 6.0f; // GUI units a finger moves before it's a drag

        bool sameState(const Touch::Pointer& a, const Touch::Pointer& b)
        {
            return a.visible == b.visible && a.down == b.down && a.position.x == b.position.x && a.position.y == b.position.y;
        }
    }

    void Touch::addZone(int zone, Rectangle area)
    {
        CORE_ASSERT(zone >= 0);
        mZones.push_back({ zone, area });
    }

    const Touch::Finger* Touch::inZone(int zone) const
    {
        const auto it = std::find_if(mFingers.begin(), mFingers.end(), [zone](const Finger& finger) { return finger.zone == zone; });
        return it != mFingers.end() ? &*it : nullptr;
    }

    void Touch::update(const std::vector<Contact>& contacts, double dt)
    {
        if (!CORE_ASSERT(std::isfinite(dt)))
        {
            return;
        }

        CORE_ASSERT(dt >= 0.0);
        updateFingers(contacts, dt);
        mZones.clear();

        LooseFingers loose;
        for (Finger& finger : mFingers)
        {
            if (finger.zone < 0 && !loose.push(&finger))
            {
                break;
            }
        }

        mDrag = {};
        mSlide = {};
        mPinch = 1.0f;
        updatePointer(loose);
        if (loose.size() < 2)
        {
            return;
        }

        const Finger& a = *loose[0];
        const Finger& b = *loose[1];
        mSlide = Vector2Scale(Vector2Add(a.delta, b.delta), 0.5f);
        const float before = Vector2Distance(Vector2Subtract(a.position, a.delta), Vector2Subtract(b.position, b.delta));
        const float now = Vector2Distance(a.position, b.position);
        if (before > 1.0f && now > 1.0f)
        {
            mPinch = now / before;
        }
    }

    void Touch::updateFingers(const std::vector<Contact>& contacts, double dt)
    {
        if (!CORE_ASSERT(dt >= 0.0))
        {
            return;
        }

        for (Finger& finger : mFingers)
        {
            finger.present = false;
        }

        for (const Contact& contact : contacts)
        {
            const auto it =
                std::find_if(mFingers.begin(), mFingers.end(), [&contact](const Finger& finger) { return finger.id == contact.id; });
            if (it == mFingers.end())
            {
                addFinger(contact);
                continue;
            }
            it->delta = Vector2Subtract(contact.position, it->position);
            it->position = contact.position;
            it->age += dt;
            it->present = true;
        }
        std::erase_if(mFingers, [](const Finger& finger) { return !finger.present; });
        CORE_ASSERT(mFingers.size() <= (std::size_t)MAX_FINGERS);
    }

    void Touch::addFinger(const Contact& contact)
    {
        if (!CORE_ASSERT(std::isfinite(contact.position.x)) || !CORE_ASSERT(std::isfinite(contact.position.y)))
        {
            return;
        }

        // More fingers than anyone has are left out
        if (std::count_if(mFingers.begin(), mFingers.end(), [](const Finger& finger) { return finger.present; }) >= MAX_FINGERS)
        {
            return;
        }
        Finger finger;
        finger.id = contact.id;
        finger.start = contact.position;
        finger.position = contact.position;
        for (const Zone& zone : mZones)
        {
            if (CheckCollisionPointRec(contact.position, zone.area))
            {
                finger.zone = zone.id;
                break;
            }
        }
        mFingers.push_back(finger);
    }

    void Touch::updatePointer(const LooseFingers& loose)
    {
        CORE_ASSERT(loose.size() <= mFingers.size());
        const auto itHeld = std::find_if(loose.begin(), loose.end(), [this](const Finger* pFinger) { return pFinger->id == mPointerId; });
        const Finger* pHeld = itHeld != loose.end() ? *itHeld : nullptr;
        switch (mState)
        {
        case State::Idle:
            startPointer(loose);
            break;
        case State::Waiting:
            decidePress(loose, pHeld);
            break;
        case State::Tapping:
            mPointer.down = false;
            mState = State::Idle;
            break;
        case State::Pressed:
            dragPointer(loose, pHeld);
            break;
        case State::Gesture:
            if (loose.empty())
            {
                mState = State::Idle;
                mPointer.visible = false;
            }
            break;
        }

        if (mState == State::Pressed || mState == State::Gesture)
        {
            for (Finger* pSpent : loose)
            {
                pSpent->spent = true;
            }
        }
        CORE_ASSERT(mPointer.visible || !mPointer.down);
    }

    void Touch::startPointer(const LooseFingers& loose)
    {
        CORE_ASSERT(loose.size() <= mFingers.size());
        CORE_ASSERT(mState == State::Idle);
        mPointer.visible = false;
        mPointer.down = false;
        const auto itFresh = std::find_if(loose.begin(), loose.end(), [](const Finger* pCandidate) { return !pCandidate->spent; });
        if (itFresh == loose.end())
        {
            return;
        }

        // It only points for now, so the GUI knows what's under it before it presses
        mPointerId = (*itFresh)->id;
        mPointer.position = (*itFresh)->position;
        mPointer.visible = true;
        mState = loose.size() > 1 ? State::Gesture : State::Waiting;
    }

    void Touch::decidePress(const LooseFingers& loose, const Finger* pFinger)
    {
        CORE_ASSERT(mState == State::Waiting);
        CORE_ASSERT(!mPointer.down);
        if (pFinger == nullptr)
        {
            mPointer.down = true;
            mState = State::Tapping;
        }
        else if (loose.size() > 1)
        {
            mState = State::Gesture;
        }
        else if (pFinger->age >= PRESS_DELAY || Vector2Distance(pFinger->position, pFinger->start) > MOVE_SLOP)
        {
            // Pressed where it landed, so a drag picks up what was under the finger rather than where it got to
            mPointer.down = true;
            mState = State::Pressed;
        }
    }

    void Touch::dragPointer(const LooseFingers& loose, const Finger* pFinger)
    {
        CORE_ASSERT(mState == State::Pressed);
        CORE_ASSERT(mPointer.down);
        if (pFinger == nullptr)
        {
            mPointer.down = false;
            mState = State::Idle;
            return;
        }
        if (loose.size() == 1)
        {
            mDrag = Vector2Subtract(pFinger->position, mPointer.position);
        }
        mPointer.position = pFinger->position;
    }

    Touch& touch()
    {
        static Touch instance;
        return instance;
    }

    void listenForTouch()
    {
        platform::listenForFingers();
        touch().setPrimary(platform::isTouchPrimary());
    }

    void pollTouch(double dt)
    {
        if (!CORE_ASSERT(IsWindowReady()))
        {
            return;
        }

        const float width = (float)GetScreenWidth() / uiScale();
        const float height = (float)GetScreenHeight() / uiScale();
        CORE_ASSERT(dt >= 0.0);
        if (width <= 0.0f || height <= 0.0f)
        {
            return;
        }

        static std::vector<Touch::Contact> contacts; // Kept so reading the fingers doesn't allocate
        contacts.clear();
        for (const Touch::Contact& finger : platform::readFingers())
        {
            contacts.push_back({ finger.id, { finger.position.x * width, finger.position.y * height } });
        }

        const Touch::Pointer before = touch().pointer();
        touch().update(contacts, dt);
        const Touch::Pointer& now = touch().pointer();
        if (sameState(before, now))
        {
            return;
        }
        // Nothing is pointed at between touches, so the mouse waits well off the screen
        const Vector2 at = now.visible ? Vector2{ now.position.x / width, now.position.y / height } : Vector2{ -10.0f, -10.0f };
        platform::sendMouse("mousemove", at);
        if (now.down != before.down)
        {
            platform::sendMouse(now.down ? "mousedown" : "mouseup", at);
        }
    }

    bool askForText(const char* prompt, std::string& text)
    {
        return platform::askForText(prompt, text);
    }
}
