#include "engine/TouchControls.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include "engine/Display.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        // High, to stay clear of zones a game adds itself
        constexpr int BUTTON_ZONE = 1000001;
        constexpr int STICK_ZONE = 1000002;

        constexpr float STICK_SIZE = 0.17f; // Of the screen's shorter side
        constexpr float BUTTON_SIZE = 0.08f;
        constexpr float BUTTON_GAP = 2.5f; // Of a button's radius
        constexpr float REACH = 1.3f; // How far past a button's edge a touch still presses it
        constexpr float DEAD_ZONE = 0.2f; // Of the stick's radius

        constexpr Color RIM = { 230, 240, 255, 255 };
        constexpr Color FILL = { 20, 30, 50, 255 };
    }

    int TouchControls::addButton(Button button)
    {
        CORE_ASSERT(button.size > 0.0f);
        CORE_ASSERT(button.place.x >= 0.0f && button.place.y >= 0.0f);
        mButtons.push_back(std::move(button));
        return (int)mButtons.size() - 1;
    }

    void TouchControls::arrange(float width, float height)
    {
        if (!CORE_ASSERT(width > 0.0f) || !CORE_ASSERT(height > 0.0f))
        {
            return;
        }

        const bool upright = height > width;
        const float unit = std::min(width, height);
        const float shrink = upright ? 0.88f : 1.0f; // Held upright, the stick and buttons share the width
        const float margin = unit * 0.05f;
        mStickRadius = unit * STICK_SIZE * shrink;
        mRest = { margin + mStickRadius * 1.15f, height - margin - mStickRadius * 1.15f };

        const float radius = unit * BUTTON_SIZE * shrink;
        const float gap = radius * BUTTON_GAP;
        const float notch = upright ? 0.0f : gap * 0.5f; // Held sideways, a phone's notch can sit over an edge
        for (Button& button : mButtons)
        {
            button.radius = radius * button.size;
            const float across = margin + notch + radius + button.place.x * gap;
            const float along = margin + radius + button.place.y * gap;
            const bool left = button.corner == Corner::BOTTOM_LEFT || button.corner == Corner::TOP_LEFT;
            const bool top = button.corner == Corner::TOP_RIGHT || button.corner == Corner::TOP_LEFT;
            button.centre = { left ? across : width - across, top ? along : height - along };
        }
    }

    int TouchControls::buttonAt(Vector2 position) const
    {
        if (!CORE_ASSERT(std::isfinite(position.x)) || !CORE_ASSERT(std::isfinite(position.y)))
        {
            return -1;
        }

        int nearest = -1;
        float nearestDistance = 0.0f;
        for (int i = 0; i < (int)mButtons.size(); i++)
        {
            const Button& button = mButtons[(std::size_t)i];
            const float distance = Vector2Distance(position, button.centre);
            if (distance < button.radius * REACH && (nearest < 0 || distance < nearestDistance))
            {
                nearest = i;
                nearestDistance = distance;
            }
        }
        return nearest;
    }

    const TouchControls::Button& TouchControls::getButton(int button) const
    {
        static const Button NONE;
        return CORE_ASSERT(button >= 0 && button < (int)mButtons.size()) ? mButtons[(std::size_t)button] : NONE;
    }

    void TouchControls::updateButtons(const Touch& touch)
    {
        mHeld.assign(mButtons.size(), 0);
        for (const Touch::Finger& finger : touch.getFingers())
        {
            // Sliding a thumb from one button onto the next presses the next
            const int button = finger.zone == BUTTON_ZONE ? buttonAt(finger.position) : -1;
            if (button >= 0)
            {
                mHeld[(std::size_t)button] = 1;
            }
        }
        for (std::size_t i = 0; i < mButtons.size(); i++)
        {
            const bool held = mHeld[i] != 0;
            mButtons[i].pressed = held && !mButtons[i].down;
            mButtons[i].released = !held && mButtons[i].down;
            mButtons[i].down = held;
            CORE_ASSERT(!mButtons[i].pressed || !mButtons[i].released);
        }
    }

    void TouchControls::addZones(Touch& touch, float width, float height) const
    {
        if (!CORE_ASSERT(width > 0.0f) || !CORE_ASSERT(height > 0.0f))
        {
            return;
        }

        // Buttons come first, so one that overlaps the stick's side of the screen still works
        for (const Button& button : mButtons)
        {
            const float reach = button.radius * REACH;
            touch.addZone(BUTTON_ZONE, { button.centre.x - reach, button.centre.y - reach, reach * 2.0f, reach * 2.0f });
        }
        if (mStick == Stick::FLOATING)
        {
            touch.addZone(STICK_ZONE, { 0.0f, height * 0.2f, width * 0.45f, height * 0.8f });
        }
        else if (mStick == Stick::FIXED)
        {
            const float reach = mStickRadius * 1.5f;
            touch.addZone(STICK_ZONE, { mRest.x - reach, mRest.y - reach, reach * 2.0f, reach * 2.0f });
        }
    }

    void TouchControls::update(Touch& touch, float width, float height)
    {
        if (!CORE_ASSERT(width > 0.0f) || !CORE_ASSERT(height > 0.0f))
        {
            return;
        }
        arrange(width, height);
        mVisible = mVisible || !touch.getFingers().empty();
        updateButtons(touch);
        updateStick(touch);
        addZones(touch, width, height);
    }

    void TouchControls::update()
    {
        const float scale = uiScale();
        update(touch(), (float)GetScreenWidth() / scale, (float)GetScreenHeight() / scale);
    }

    void TouchControls::updateStick(const Touch& touch)
    {
        if (!CORE_ASSERT(mStickRadius > 0.0f))
        {
            return;
        }

        mPush = {};
        const Touch::Finger* pFinger = touch.inZone(STICK_ZONE);
        if (pFinger == nullptr)
        {
            mStickFinger = -1;
            mBase = mRest;
            mKnob = mRest;
            return;
        }
        if (pFinger->id != mStickFinger)
        {
            mStickFinger = pFinger->id;
            mBase = mStick == Stick::FLOATING ? pFinger->start : mRest;
        }

        Vector2 away = Vector2Subtract(pFinger->position, mBase);
        const float distance = Vector2Length(away);
        if (distance > mStickRadius)
        {
            const Vector2 edge = Vector2Scale(away, mStickRadius / distance);
            if (mStick == Stick::FLOATING)
            {
                // Dragging past the rim pulls the stick along, so turning back the other way is quick
                mBase = Vector2Add(mBase, Vector2Subtract(away, edge));
            }
            away = edge;
        }
        mKnob = Vector2Add(mBase, away);
        const float share = std::min(Vector2Length(away) / mStickRadius, 1.0f);
        if (share > DEAD_ZONE)
        {
            mPush = Vector2Scale(Vector2Normalize(away), (share - DEAD_ZONE) / (1.0f - DEAD_ZONE));
        }
    }

    void TouchControls::drawButton(const Button& button) const
    {
        if (!CORE_ASSERT(button.size > 0.0f))
        {
            return;
        }
        CORE_ASSERT(button.radius > 0.0f);
        DrawCircleV(button.centre, button.radius, Fade(button.down ? button.color : FILL, button.down ? 0.55f : 0.3f));
        DrawRing(button.centre, button.radius - 2.0f, button.radius, 0.0f, 360.0f, 32, Fade(button.color, button.down ? 0.95f : 0.6f));
        // As large as fits across the button
        const float widthPerSize = (float)std::max(MeasureText(button.label.c_str(), 20), 1) / 20.0f;
        const int size = (int)(button.radius * std::min(0.8f, 1.5f / widthPerSize));
        const int width = MeasureText(button.label.c_str(), size);
        DrawText(button.label.c_str(), (int)button.centre.x - width / 2, (int)button.centre.y - size / 2, size,
                 Fade(RIM, button.down ? 1.0f : 0.75f));
    }

    void TouchControls::draw() const
    {
        if (!CORE_ASSERT(IsWindowReady()))
        {
            return;
        }
        if (!mVisible)
        {
            return;
        }
        rlPushMatrix();
        rlScalef(uiScale(), uiScale(), 1.0f);
        if (mStick != Stick::NONE)
        {
            const bool held = mStickFinger >= 0;
            CORE_ASSERT(mStickRadius > 0.0f);
            DrawCircleV(mBase, mStickRadius, Fade(FILL, held ? 0.35f : 0.25f));
            DrawRing(mBase, mStickRadius - 2.0f, mStickRadius, 0.0f, 360.0f, 48, Fade(RIM, held ? 0.7f : 0.45f));
            DrawCircleV(mKnob, mStickRadius * 0.45f, Fade(RIM, held ? 0.6f : 0.35f));
        }
        for (const Button& button : mButtons)
        {
            drawButton(button);
        }
        rlPopMatrix();
    }
}
