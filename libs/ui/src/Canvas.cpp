#include "ui/Canvas.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <engine/Display.h>
#include <engine/Input.h>
#include <engine/Tools.h>

namespace ui
{
    namespace
    {
        constexpr std::size_t USUAL_ELEMENTS = 64;
        constexpr float MOST_DELAY = 0.5f; // However many elements arrive one after another
        constexpr float VALUE_SPEED = 16.0f;
        constexpr float TRAIL_SPEED = 3.0f;
        constexpr float SCROLL_SPEED = 18.0f;
        constexpr float FOCUS_SPEED = 22.0f;

        // Towards the other by this much at most
        float approach(float from, float to, float step)
        {
            CORE_ASSERT(step >= 0.0f);
            return from < to ? std::min(from + step, to) : std::max(from - step, to);
        }
    }

    Canvas::Canvas(Theme& theme) : mTheme(theme)
    {
        mElements.reserve(USUAL_ELEMENTS);
        Element root;
        root.flow = Flow::STACK;
        root.presence = 1.0f;
        mElements.push_back(root);
        CORE_ASSERT(mElements.size() == 1);
    }

    void Canvas::startEntrances(Id id)
    {
        CORE_ASSERT(id >= 0 && (std::size_t)id < mElements.size());
        int before = 0;
        for (Id each = std::max(id, 1); (std::size_t)each < mElements.size(); each++)
        {
            Id above = each;
            // Bounded: parents come before what's in them, so it ends at the root
            while (above > id)
            {
                above = get(above).parent;
            }
            if (above != id)
            {
                continue;
            }
            Element& element = get(each);
            const Move& enter = element.hasOwnMoves ? element.enter : mTheme.getStyle(element.style).enter;
            element.presence = 0.0f;
            element.delay = std::min((float)before * mTheme.getStagger(), MOST_DELAY) * mTheme.getMotion();
            before += enter.kind != Entrance::NONE && element.isVisible ? 1 : 0;
        }
        CORE_ASSERT(before >= 0);
    }

    void Canvas::show()
    {
        if (isGone())
        {
            startEntrances(ROOT);
        }
        mIsShown = true;
        mWasDown = true;
        mIsNew = true;
        mPressed = ROOT;
    }

    void Canvas::hide()
    {
        mIsShown = false;
        mPressed = ROOT;
        mHovered = ROOT;
        stopTyping();
    }

    bool Canvas::isGone() const
    {
        if (mIsShown)
        {
            return false;
        }
        for (std::size_t i = 1; i < mElements.size(); i++)
        {
            if (mElements[i].parent == ROOT && mElements[i].presence > 0.0f)
            {
                return false;
            }
        }
        CORE_ASSERT(!mElements.empty());
        return true;
    }

    void Canvas::update(const engine::InputSystem& input, float dt)
    {
        const Vector2 screen = { (float)engine::getWindowWidth(), (float)engine::getWindowHeight() };
        Input read = readInput(input);
        if (isTyping())
        {
            read.typing = readTyping(input);
        }
        update(read, dt, screen, engine::uiScale());
        claimInput();
    }

    void Canvas::claimInput()
    {
        if (isTyping())
        {
            engine::claimTyping();
            typeWithFingers();
        }
        if (mIsUsingPointer)
        {
            engine::claimMenuPointer();
        }
        if (mIsShown && mHovered != ROOT)
        {
            engine::showHand();
        }
    }

    void Canvas::update(const Input& input, float dt, Vector2 screen, float scale)
    {
        mClicked = ROOT;
        mChanged = ROOT;
        mIsGoingBack = false;
        if (!CORE_ASSERT(dt >= 0.0f) || !CORE_ASSERT(scale > 0.0f) || screen.x <= 0.0f || screen.y <= 0.0f)
        {
            return;
        }
        mTheme.matchLanguage();
        if (mTime <= 0.0f)
        {
            startEntrances(ROOT);
        }
        mTime += dt;
        mScale = scale;
        mScreen = screen / scale;
        runTweens(dt);
        animateElements(dt);
        measure();
        arrange(mScreen);
        placeSpaces();
        mIsUsingPointer = false;
        if (mIsShown && !mIsWaiting)
        {
            usePointer(input, dt);
            if (isTyping())
            {
                useTyping(input.typing, dt);
            }
            else if (mUsesKeys)
            {
                useWay(input, dt);
                mIsGoingBack = input.isGoingBack && !mIsNew;
            }
            mIsNew = false;
        }
        animateFocus(dt);
    }

    void Canvas::animateFocus(float dt)
    {
        constexpr float FADE_SPEED = 8.0f;
        const Element& element = get(mFocus);
        const bool hasFocus = mIsFocusShown && canUse(element);
        mFocusFade = approach(mFocusFade, hasFocus ? 1.0f : 0.0f, dt * FADE_SPEED);
        if (!hasFocus)
        {
            return;
        }
        const Vector2 middle = toScreen(element.space, getCenter(element.area));
        const Vector2 size = Vector2{ element.area.width, element.area.height } * getScale(element.space);
        const bool isGliding = mFocusArea.width > 0.0f && mTheme.getMotion() > 0.0f;
        const float part = isGliding ? getFollowAmount(FOCUS_SPEED, dt) : 1.0f;
        const Rectangle to = { middle.x - size.x / 2.0f, middle.y - size.y / 2.0f, size.x, size.y };
        mFocusArea = { engine::lerp(mFocusArea.x, to.x, part), engine::lerp(mFocusArea.y, to.y, part),
                       engine::lerp(mFocusArea.width, to.width, part), engine::lerp(mFocusArea.height, to.height, part) };
        CORE_ASSERT(std::isfinite(mFocusArea.x) && std::isfinite(mFocusArea.y));
        CORE_ASSERT(mFocusFade >= 0.0f && mFocusFade <= 1.0f);
    }

    void Canvas::animateElements(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        CORE_ASSERT(!mElements.empty());
        for (std::size_t i = 1; i < mElements.size(); i++)
        {
            Element& element = mElements[i];
            const Id id = (Id)i;
            const float seconds = mTheme.getStyle(element.style).seconds * mTheme.getMotion();
            const float step = seconds > 0.0f ? dt / seconds : 1.0f;
            const bool isChosen = id == mHovered || id == mPressed || (mIsFocusShown && id == mFocus);
            element.hover = approach(element.hover, isChosen ? 1.0f : 0.0f, step);
            element.press = approach(element.press, id == mPressed ? 1.0f : 0.0f, step);
            element.on = approach(element.on, element.isOn ? 1.0f : 0.0f, step);
            element.off = approach(element.off, element.isEnabled ? 0.0f : 1.0f, step);
            animateElement(element, dt);
        }
    }

    void Canvas::animateElement(Element& element, float dt) const
    {
        const bool isArriving = isWanted(element);
        const Move& move = getMove(element);
        const float motion = mTheme.getMotion();
        const float seconds = move.kind == Entrance::NONE ? 0.0f : move.seconds * motion;
        CORE_ASSERT(seconds >= 0.0f);
        if (isArriving && element.delay > 0.0f)
        {
            element.delay -= dt;
        }
        else
        {
            element.presence = approach(element.presence, isArriving ? 1.0f : 0.0f, seconds > 0.0f ? dt / seconds : 1.0f);
        }
        element.shownValue += (element.value - element.shownValue) * (motion > 0.0f ? getFollowAmount(VALUE_SPEED, dt) : 1.0f);
        element.trail += (element.shownValue - element.trail) * getFollowAmount(TRAIL_SPEED, dt);
        element.trail = std::max(element.trail, element.shownValue);
        element.scroll += (element.wantedScroll - element.scroll) * getFollowAmount(SCROLL_SPEED, dt);
        element.effectTime += dt;
        if (element.effectTime >= EFFECT_SECONDS)
        {
            element.effect = Effect::NONE;
        }
        CORE_ASSERT(element.presence >= 0.0f && element.presence <= 1.0f);
    }

    const Move& Canvas::getMove(const Element& element) const
    {
        const Style& style = mTheme.getStyle(element.style);
        if (isWanted(element))
        {
            return element.hasOwnMoves ? element.enter : style.enter;
        }
        return element.hasOwnMoves ? element.leave : style.leave;
    }

    float& Canvas::getProperty(Id id, Property property)
    {
        Element& element = get(id);
        CORE_ASSERT(id != ROOT);
        switch (property)
        {
        case Property::SHIFT_X:
            return element.pose.shift.x;
        case Property::SHIFT_Y:
            return element.pose.shift.y;
        case Property::SCALE:
            return element.pose.scale;
        case Property::TURN:
            return element.pose.turn;
        case Property::OPACITY:
            return element.pose.opacity;
        case Property::VALUE:
            break;
        }
        return element.value;
    }

    void Canvas::animate(Id id, Property property, float to, float seconds, Ease kind)
    {
        CORE_ASSERT(seconds >= 0.0f);
        CORE_ASSERT(std::isfinite(to));
        const Tween tween = { id, property, getProperty(id, property), to, seconds * mTheme.getMotion(), 0.0f, kind };
        for (Tween& other : mTweens)
        {
            if (other.id == id && other.property == property)
            {
                other = tween; // Carries on from wherever that had got to
                return;
            }
        }
        if (tween.seconds <= 0.0f || mTweens.isFull())
        {
            getProperty(id, property) = to;
            return;
        }
        (void)mTweens.push(tween); // Just checked for room
    }

    void Canvas::runTweens(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        for (std::size_t i = mTweens.size(); i > 0; i--)
        {
            Tween& tween = mTweens[i - 1];
            tween.time += dt;
            const float part = tween.seconds > 0.0f ? tween.time / tween.seconds : 1.0f;
            getProperty(tween.id, tween.property) = part >= 1.0f ? tween.to : engine::lerp(tween.from, tween.to, ease(tween.kind, part));
            if (tween.property == Property::VALUE)
            {
                writeValue(get(tween.id));
            }
            if (part >= 1.0f)
            {
                tween = mTweens[mTweens.size() - 1];
                mTweens.pop();
            }
        }
        CORE_ASSERT(mTweens.size() <= MAX_TWEENS);
    }

    void Canvas::play(Id id, Effect effect)
    {
        Element& element = get(id);
        CORE_ASSERT(id != ROOT);
        element.effect = mTheme.getMotion() > 0.0f ? effect : Effect::NONE;
        element.effectTime = 0.0f;
    }
}
