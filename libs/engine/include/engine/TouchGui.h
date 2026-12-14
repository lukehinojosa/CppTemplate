#pragma once

namespace engine
{
    // Whether to explain the last ImGui item: pointing at it with a mouse, or holding a finger on it
    [[nodiscard]] bool wantsHint();

    // Spaces ImGui's widgets out for fingers on a phone, until it goes out of scope
    class TouchStyle
    {
    public:
        TouchStyle();
        ~TouchStyle();
        TouchStyle(const TouchStyle&) = delete;
        TouchStyle& operator=(const TouchStyle&) = delete;

    private:
        int mPushed = 0;
    };

    enum class ScrollFrom
    {
        EMPTY_SPACE,
        ANYWHERE
    };

    // Scrolls the current ImGui window with a finger dragged over it. Over a button or row the drag belongs to that
    // item, unless ANYWHERE lets an up or down drag scroll there too.
    void scrollByTouch(ScrollFrom from);
}
