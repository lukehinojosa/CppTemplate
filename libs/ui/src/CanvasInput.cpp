#include "ui/Canvas.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <engine/SoundBank.h>

// What the player does to a canvas
namespace ui
{
    namespace
    {
        constexpr float DRAG_DISTANCE = 8.0f; // Before a press on a list scrolls it instead
        constexpr float GLIDE_SLOWS = 4.0f; // Times a second
        constexpr float WHEEL_STEP = 60.0f;
        constexpr float FIRST_REPEAT = 0.4f; // Seconds
        constexpr float NEXT_REPEAT = 0.11f;
    }

    bool Canvas::canUse(const Element& element)
    {
        const bool isControl = element.kind == Element::Kind::BUTTON || element.kind == Element::Kind::SLIDER ||
                               element.kind == Element::Kind::SWITCH || element.kind == Element::Kind::PICKER ||
                               element.kind == Element::Kind::TEXT_BOX;
        return element.isLive && isControl;
    }

    Id Canvas::findAt(Vector2 point) const
    {
        CORE_ASSERT(std::isfinite(point.x) && std::isfinite(point.y));
        for (std::size_t i = mElements.size() - 1; i > 0; i--)
        {
            const Element& element = mElements[i];
            if (canUse(element) && engine::contains(element.clip, point) && engine::contains(element.area, fromScreen(element.space, point)))
            {
                return (Id)i;
            }
        }
        return ROOT;
    }

    Rectangle Canvas::getSeenArea(Id id) const
    {
        const Element& element = get(id);
        if (!element.isThere || id == ROOT)
        {
            return {};
        }
        CORE_ASSERT(mScale > 0.0f);
        const Vector2 middle = toScreen(element.space, getCenter(element.area));
        const Vector2 size = Vector2{ element.area.width, element.area.height } * getScale(element.space);
        const Rectangle seen = overlap(element.clip, { middle.x - size.x / 2.0f, middle.y - size.y / 2.0f, size.x, size.y });
        CORE_ASSERT(std::isfinite(seen.x) && std::isfinite(seen.y));
        return { seen.x * mScale, seen.y * mScale, seen.width * mScale, seen.height * mScale };
    }

    Id Canvas::findSeen(Vector2 pixel) const
    {
        const Vector2 point = pixel / mScale;
        CORE_ASSERT(std::isfinite(point.x) && std::isfinite(point.y));
        CORE_ASSERT(!mElements.empty());
        for (std::size_t i = mElements.size() - 1; i > 0; i--)
        {
            const Element& element = mElements[i];
            const bool isSeen = element.isThere && element.space.opacity > 0.0f;
            if (isSeen && engine::contains(element.clip, point) && engine::contains(element.area, fromScreen(element.space, point)))
            {
                return (Id)i;
            }
        }
        return ROOT;
    }

    Id Canvas::findBoxAt(Vector2 point) const
    {
        CORE_ASSERT(std::isfinite(point.x) && std::isfinite(point.y));
        Id found = ROOT;
        for (std::size_t i = 1; i < mElements.size(); i++)
        {
            const Element& element = mElements[i];
            const bool isSolid = element.isScrolling || (element.kind == Element::Kind::BOX && element.style == (int)Part::PANEL);
            // A list comes before the panel it's on, so that's the one to scroll
            if (element.isLive && isSolid && engine::contains(element.area, fromScreen(element.space, point)))
            {
                found = (Id)i;
            }
        }
        return found;
    }

    Id Canvas::findList(Id id) const
    {
        Id list = id;
        // Bounded: parents come before what's in them, so it ends at the root
        while (list != ROOT && !get(list).isScrolling)
        {
            list = get(list).parent;
        }
        CORE_ASSERT(list >= ROOT && list <= id);
        return list;
    }

    void Canvas::usePointer(const Input& input, float dt)
    {
        const bool isBusy = mPressed != ROOT || mDraggedList != ROOT;
        const bool isDown = input.isPointerDown && (input.isPointing || isBusy || mIsNew);
        // A press from before the menu came up isn't meant for it
        mWasDown = mIsNew ? isDown : mWasDown;
        if (mWasDown && !isDown)
        {
            endPress(mPointer); // A finger is gone by now, so it's where that last was
        }
        CORE_ASSERT(mScale > 0.0f);
        const Vector2 point = input.isPointing ? input.pointer / mScale : Vector2{ -1.0f, -1.0f };
        const bool hasMoved = engine::distance(point, mPointer) > 1.0f && !mIsNew;
        mIsFocusShown = mIsFocusShown && !hasMoved && !isDown;
        mPointer = point;
        mHovered = mIsFocusShown || mIsDragging ? ROOT : findAt(point);

        const Id box = findBoxAt(point);
        const Id list = get(box).isScrolling ? box : ROOT;
        mIsUsingPointer = mHovered != ROOT || mPressed != ROOT || mIsDragging || box != ROOT;
        if (list != ROOT && input.scroll != 0.0f)
        {
            get(list).wantedScroll -= input.scroll * WHEEL_STEP;
            mGlide = 0.0f;
        }
        if (isDown && !mWasDown)
        {
            mGlide = 0.0f;
            mDraggedList = list;
            mScrollStart = get(list).scroll;
            startPress(point);
        }
        else if (isDown)
        {
            const float before = get(mDraggedList).scroll;
            dragPress(point);
            mGliding = mIsDragging ? mDraggedList : ROOT;
            mGlide = dt > 0.0f ? engine::lerp(mGlide, (get(mDraggedList).scroll - before) / dt, 0.3f) : mGlide;
        }
        else
        {
            glide(dt);
        }
        mWasDown = isDown;
        CORE_ASSERT(mHovered >= ROOT);
    }

    void Canvas::glide(float dt)
    {
        constexpr float SLOWEST = 5.0f;
        if (mGliding == ROOT || std::abs(mGlide) < SLOWEST || mTheme.getMotion() <= 0.0f)
        {
            return;
        }
        Element& list = get(mGliding);
        list.wantedScroll += mGlide * dt;
        list.scroll = list.wantedScroll;
        mGlide *= std::exp(-GLIDE_SLOWS * dt);
        CORE_ASSERT(std::isfinite(list.scroll));
        CORE_ASSERT(std::isfinite(mGlide));
    }

    void Canvas::slideTo(Id slider, Vector2 point)
    {
        const Element& element = get(slider);
        CORE_ASSERT(element.kind == Element::Kind::SLIDER);
        const Rectangle track = getSliderTrack(element);
        CORE_ASSERT(track.width > 0.0f);
        const float part = (fromScreen(element.space, point).x - track.x) / track.width;
        changeTo(slider, engine::lerp(element.range.low, element.range.high, std::clamp(part, 0.0f, 1.0f)));
    }

    void Canvas::startPress(Vector2 point)
    {
        mPressed = mHovered;
        mIsUndecided = false;
        mPressStart = point;
        mIsDragging = false;
        if (mTyped != ROOT && mPressed != mTyped)
        {
            stopTyping();
        }
        if (mPressed == ROOT)
        {
            return;
        }
        mFocus = mPressed;
        CORE_ASSERT(canUse(get(mPressed)));
        if (get(mPressed).kind == Element::Kind::SLIDER)
        {
            mIsUndecided = canScroll(get(mDraggedList));
            dragPress(point);
        }
        else if (mPressed == mTyped)
        {
            mEdit.moveTo(findPlace(get(mPressed), point), false);
            mCaretTime = 0.0f;
        }
    }

    void Canvas::dragPress(Vector2 point)
    {
        CORE_ASSERT(std::isfinite(point.x));
        const Element& pressed = get(mPressed);
        const Vector2 moved = point - mPressStart;
        if (mIsUndecided && std::max(std::abs(moved.x), std::abs(moved.y)) <= DRAG_DISTANCE)
        {
            return;
        }
        const bool isScrolling = mIsUndecided && std::abs(moved.y) > std::abs(moved.x);
        mIsUndecided = false;
        if (mPressed != ROOT && pressed.kind == Element::Kind::SLIDER && !isScrolling)
        {
            slideTo(mPressed, point);
            return;
        }
        if (mPressed != ROOT && mPressed == mTyped)
        {
            mEdit.moveTo(findPlace(pressed, point), true);
            return;
        }
        if (mDraggedList == ROOT)
        {
            return;
        }
        if (std::abs(moved.y) > DRAG_DISTANCE)
        {
            mIsDragging = true;
            mPressed = ROOT;
        }
        if (mIsDragging)
        {
            Element& list = get(mDraggedList);
            CORE_ASSERT(list.isScrolling);
            list.wantedScroll = mScrollStart - moved.y;
            list.scroll = list.wantedScroll;
        }
    }

    void Canvas::endPress(Vector2 point)
    {
        const Id pressed = mPressed;
        mPressed = ROOT;
        mDraggedList = ROOT;
        mIsDragging = false;
        CORE_ASSERT(pressed >= ROOT);
        if (pressed == ROOT || findAt(point) != pressed)
        {
            return;
        }
        const Element& element = get(pressed);
        if (element.kind == Element::Kind::SLIDER && mIsUndecided)
        {
            mIsUndecided = false;
            slideTo(pressed, point);
            return;
        }
        if (element.kind == Element::Kind::PICKER)
        {
            const Rectangle picker = getPickerArea(element, mTheme.getStyle(element.style));
            const bool isBack = fromScreen(element.space, point).x < picker.x + picker.width / 3.0f;
            changeBy(pressed, isBack ? -1 : 1);
            return;
        }
        const bool isStarting = element.kind == Element::Kind::TEXT_BOX && mTyped != pressed;
        click(pressed);
        if (isStarting)
        {
            mEdit.moveTo(findPlace(element, point), false);
        }
    }

    void Canvas::changeTo(Id id, float value)
    {
        const float before = get(id).value;
        CORE_ASSERT(std::isfinite(value));
        setValue(id, value);
        if (get(id).value != before)
        {
            mChanged = id;
        }
    }

    void Canvas::changeBy(Id id, int steps)
    {
        Element& element = get(id);
        CORE_ASSERT(steps != 0);
        if (element.kind == Element::Kind::SLIDER)
        {
            const float step = element.range.step > 0.0f ? element.range.step : (element.range.high - element.range.low) / 20.0f;
            changeTo(id, element.value + (float)steps * step);
        }
        else if (element.kind == Element::Kind::PICKER && CORE_ASSERT(!element.options.empty()))
        {
            // Round to the other end
            const int count = (int)element.options.size();
            element.value = (float)(((int)element.value + steps + count) % count);
            mChanged = id;
        }
        else if (element.kind == Element::Kind::SWITCH && element.isOn != (steps > 0))
        {
            element.isOn = !element.isOn;
            mChanged = id;
        }
        if (mChanged == id)
        {
            playSound(mTheme.getSounds().move);
        }
    }

    void Canvas::click(Id id)
    {
        Element& element = get(id);
        if (!CORE_ASSERT(canUse(element)))
        {
            return;
        }
        element.press = 1.0f; // So it's seen even when the press was too short to be
        if (element.kind == Element::Kind::BUTTON)
        {
            mClicked = id;
            playSound(element.sound.empty() ? mTheme.getSounds().click : element.sound);
        }
        else if (element.kind == Element::Kind::SWITCH)
        {
            changeBy(id, element.isOn ? -1 : 1);
        }
        else if (element.kind == Element::Kind::PICKER)
        {
            changeBy(id, 1);
        }
        else if (element.kind == Element::Kind::TEXT_BOX)
        {
            startTyping(id);
        }
        CORE_ASSERT(id != ROOT);
    }

    void Canvas::useWay(const Input& input, float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        const bool isOther = input.way.x != mWay.x || input.way.y != mWay.y;
        const bool isHeld = input.way.x != 0.0f || input.way.y != 0.0f;
        mWay = input.way;
        mUntilRepeat = isOther || mIsNew ? FIRST_REPEAT : mUntilRepeat - dt;
        // Whatever was held when the menu came up isn't meant for it
        if (isHeld && !mIsNew && (isOther || mUntilRepeat <= 0.0f))
        {
            mUntilRepeat = isOther ? FIRST_REPEAT : NEXT_REPEAT;
            moveFocus(mWay);
        }
        const Id chosen = mIsFocusShown ? mFocus : mFirst;
        if (input.isAccepting && !mIsNew && canUse(get(chosen)))
        {
            click(chosen);
        }
        CORE_ASSERT(mUntilRepeat <= FIRST_REPEAT);
    }

    void Canvas::moveFocus(Vector2 way)
    {
        CORE_ASSERT(way.x != 0.0f || way.y != 0.0f);
        if (!mIsFocusShown || !canUse(get(mFocus)))
        {
            // The first push only shows where it is
            mFocus = canUse(get(mFocus)) ? mFocus : canUse(get(mFirst)) ? mFirst : findNext(ROOT, { 0.0f, 1.0f });
            mIsFocusShown = mFocus != ROOT;
            mFocusArea = {};
            scrollTo(mFocus);
            return;
        }
        if (way.x != 0.0f && get(mFocus).kind != Element::Kind::BUTTON)
        {
            changeBy(mFocus, way.x > 0.0f ? 1 : -1);
            return;
        }
        const Id next = findNext(mFocus, way);
        if (next != ROOT)
        {
            mFocus = next;
            scrollTo(next);
            playSound(mTheme.getSounds().move);
        }
        CORE_ASSERT(mFocus != ROOT);
    }

    Id Canvas::findNext(Id from, Vector2 way) const
    {
        constexpr float SIDEWAYS = 3.0f; // How much worse it is to be off to one side than further on
        constexpr float ROUND = 1.0e5f; // Past the last one, the one furthest back is next
        const Vector2 start = from != ROOT ? getCenter(get(from).area) : Vector2{ mScreen.x / 2.0f, -1.0f };
        Id best = ROOT;
        float bestScore = 1.0e9f;
        CORE_ASSERT(engine::length(way) > 0.0f);
        for (std::size_t i = 1; i < mElements.size(); i++)
        {
            const Element& element = mElements[i];
            if (!canUse(element) || (Id)i == from)
            {
                continue;
            }
            const Vector2 to = getCenter(element.area) - start;
            const float along = engine::dot(to, way);
            const float across = std::abs(to.x * way.y - to.y * way.x);
            const float score = (along > 1.0f ? along : ROUND + along) + across * SIDEWAYS;
            // Sideways there has to be something there, or left and right would go up and down a list
            const bool isSideways = way.x != 0.0f && std::abs(to.x) <= 1.0f;
            if (score < bestScore && !isSideways)
            {
                bestScore = score;
                best = (Id)i;
            }
        }
        CORE_ASSERT(best != from || best == ROOT);
        return best;
    }

    void Canvas::scrollTo(Id id)
    {
        const Id listId = findList(id);
        if (listId == ROOT)
        {
            return;
        }
        constexpr float ROOM = 12.0f; // So part of the next one shows
        Element& list = get(listId);
        const Rectangle& area = get(id).area;
        const Rectangle window = getWindow(list);
        const float above = window.y + ROOM - area.y;
        const float below = area.y + area.height + ROOM - window.y - window.height;
        CORE_ASSERT(list.isScrolling);
        if (above > 0.0f)
        {
            list.wantedScroll = list.scroll - above;
        }
        else if (below > 0.0f)
        {
            list.wantedScroll = list.scroll + below;
        }
        CORE_ASSERT(std::isfinite(list.wantedScroll));
    }

    void Canvas::playSound(const std::string& name) const
    {
        if (mpSounds != nullptr && !name.empty() && name != "none")
        {
            mpSounds->play(name);
        }
    }
}
