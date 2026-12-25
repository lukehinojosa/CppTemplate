#include "ui/Canvas.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <utility>

#include <core/Assert.h>

// Adding elements to a canvas, and changing them
namespace ui
{
    Element& Canvas::get(Id id)
    {
        const bool isThere = CORE_ASSERT(id >= 0 && (std::size_t)id < mElements.size());
        return mElements[isThere ? (std::size_t)id : 0];
    }

    const Element& Canvas::get(Id id) const
    {
        const bool isThere = CORE_ASSERT(id >= 0 && (std::size_t)id < mElements.size());
        return mElements[isThere ? (std::size_t)id : 0];
    }

    Id Canvas::add(Element::Kind kind, Id parent, const std::string& style, const std::string& text)
    {
        CORE_ASSERT(parent >= 0 && (std::size_t)parent < mElements.size());
        CORE_ASSERT(!style.empty());
        Element element;
        element.kind = kind;
        element.parent = parent;
        element.style = mTheme.findStyle(style);
        element.text = text;
        CORE_ASSERT(element.style >= 0);
        mElements.push_back(std::move(element));
        return (Id)mElements.size() - 1;
    }

    Id Canvas::addBox(Id parent, Flow flow, const std::string& style)
    {
        const Id id = add(Element::Kind::BOX, parent, style, "");
        get(id).flow = flow;
        return id;
    }

    Id Canvas::addText(Id parent, const std::string& text, const std::string& style)
    {
        return add(Element::Kind::TEXT, parent, style, text);
    }

    Id Canvas::addImage(Id parent, const engine::Texture& texture, Vector2 size, const std::string& style)
    {
        CORE_ASSERT(size.x >= 0.0f && size.y >= 0.0f);
        const Id id = add(Element::Kind::IMAGE, parent, style, "");
        get(id).size = size;
        setPicture(id, texture);
        return id;
    }

    Id Canvas::addButton(Id parent, const std::string& text, const std::string& style)
    {
        const Id id = add(Element::Kind::BUTTON, parent, style, text);
        get(id).flow = Flow::ROW;
        return id;
    }

    Id Canvas::addSlider(Id parent, const std::string& label, const Range& range, float value)
    {
        CORE_ASSERT(range.high > range.low);
        CORE_ASSERT(range.step >= 0.0f);
        const Id id = add(Element::Kind::SLIDER, parent, "slider", label);
        get(id).range = range;
        setValue(id, value);
        get(id).shownValue = get(id).value;
        CORE_ASSERT(range.decimals >= 0);
        return id;
    }

    Id Canvas::addSwitch(Id parent, const std::string& label, bool isOn)
    {
        const Id id = add(Element::Kind::SWITCH, parent, "switch", label);
        get(id).isOn = isOn;
        get(id).on = isOn ? 1.0f : 0.0f;
        return id;
    }

    Id Canvas::addPicker(Id parent, const std::string& label, std::vector<std::string> options, int choice)
    {
        CORE_ASSERT(!options.empty());
        const Id id = add(Element::Kind::PICKER, parent, "picker", label);
        get(id).options = std::move(options);
        setChoice(id, choice);
        CORE_ASSERT(!get(id).options.empty());
        return id;
    }

    Id Canvas::addTextBox(Id parent, const std::string& label, const std::string& text, std::size_t mostLetters, const std::string& hint)
    {
        CORE_ASSERT(mostLetters > 0);
        const Id id = add(Element::Kind::TEXT_BOX, parent, "text_box", label);
        get(id).mostLetters = mostLetters;
        get(id).hint = hint;
        setTyped(id, text);
        CORE_ASSERT(get(id).valueText.size() <= text.size());
        return id;
    }

    Id Canvas::addBar(Id parent, float value, const std::string& style)
    {
        const Id id = add(Element::Kind::BAR, parent, style, "");
        Element& bar = get(id);
        bar.range.step = 0.0f;
        setValue(id, value);
        bar.shownValue = bar.value;
        bar.trail = bar.value;
        CORE_ASSERT(bar.value >= 0.0f && bar.value <= 1.0f);
        return id;
    }

    Id Canvas::addSpace(Id parent, float size, float share)
    {
        CORE_ASSERT(size >= 0.0f && share >= 0.0f);
        const Id id = addBox(parent, Flow::COLUMN);
        get(id).size = { size, size };
        get(id).share = share;
        return id;
    }

    Id Canvas::addList(Id parent, float height)
    {
        CORE_ASSERT(height > 0.0f);
        const Id id = addBox(parent, Flow::COLUMN);
        get(id).size.y = height;
        get(id).isScrolling = true;
        setMoves(id, { Entrance::FADE }, { Entrance::FADE }); // For its scroll bar
        return id;
    }

    void Canvas::rearrange(std::span<const Spot> order)
    {
        std::vector<Id> numbers(mElements.size(), ROOT); // What each will be, or ROOT for those that go
        for (std::size_t i = 0; i < order.size(); i++)
        {
            const bool isNew = CORE_ASSERT(order[i].id > ROOT && (std::size_t)order[i].id < numbers.size()) && CORE_ASSERT(numbers[(std::size_t)order[i].id] == ROOT);
            if (!isNew)
            {
                return;
            }
            numbers[(std::size_t)order[i].id] = (Id)i + 1;
        }
        if (mTyped != ROOT && numbers[(std::size_t)mTyped] == ROOT)
        {
            stopTyping();
        }
        std::vector<Element> elements;
        elements.reserve(order.size() + 1);
        elements.push_back(std::move(mElements.front()));
        for (const Spot& spot : order)
        {
            const Id parent = spot.parent > ROOT && (std::size_t)spot.parent < numbers.size() ? numbers[(std::size_t)spot.parent] : ROOT;
            const bool isAfter = CORE_ASSERT((std::size_t)parent < elements.size());
            elements.push_back(std::move(mElements[(std::size_t)spot.id]));
            elements.back().parent = isAfter ? parent : ROOT;
        }
        mElements = std::move(elements);
        for (Id* pId : { &mGliding, &mHovered, &mPressed, &mDraggedList, &mClicked, &mChanged, &mTyped, &mFirst, &mFocus })
        {
            *pId = numbers[(std::size_t)*pId];
        }
        for (std::size_t i = mTweens.size(); i > 0; i--)
        {
            Tween& tween = mTweens[i - 1];
            tween.id = numbers[(std::size_t)tween.id];
            if (tween.id == ROOT)
            {
                tween = mTweens[mTweens.size() - 1];
                mTweens.pop();
            }
        }
    }

    void Canvas::setScrolling(Id id, bool isScrolling)
    {
        Element& element = get(id);
        CORE_ASSERT(element.kind == Element::Kind::BOX);
        element.isScrolling = isScrolling;
        if (!isScrolling)
        {
            element.scroll = 0.0f;
            element.wantedScroll = 0.0f;
        }
    }

    void Canvas::setRange(Id id, const Range& range)
    {
        if (CORE_ASSERT(range.high > range.low) && CORE_ASSERT(range.step >= 0.0f && range.decimals >= 0))
        {
            get(id).range = range;
            setValue(id, get(id).value);
        }
    }

    void Canvas::setHint(Id id, const std::string& hint, std::size_t mostLetters)
    {
        CORE_ASSERT(get(id).kind == Element::Kind::TEXT_BOX);
        CORE_ASSERT(mostLetters > 0);
        get(id).hint = hint;
        get(id).mostLetters = mostLetters;
    }

    void Canvas::setAnchor(Id id, Anchor anchor, Vector2 offset)
    {
        get(id).anchor = anchor;
        get(id).offset = offset;
    }

    void Canvas::setSize(Id id, Vector2 size)
    {
        CORE_ASSERT(size.x >= 0.0f && size.y >= 0.0f);
        get(id).size = size;
    }

    void Canvas::setShare(Id id, float share)
    {
        CORE_ASSERT(share >= 0.0f);
        get(id).share = share;
    }

    void Canvas::setGap(Id id, float gap)
    {
        get(id).gap = gap;
    }

    void Canvas::setStyle(Id id, const std::string& style)
    {
        get(id).style = mTheme.findStyle(style);
        get(id).measuredVersion = -1;
    }

    void Canvas::setPicture(Id id, const engine::Texture& texture, float slice, float sliceSize)
    {
        CORE_ASSERT(slice >= 0.0f && sliceSize >= 0.0f);
        Element& element = get(id);
        CORE_ASSERT(element.kind != Element::Kind::BAR);
        element.texture = texture.getHandle();
        element.slice = slice;
        element.sliceSize = sliceSize;
    }

    void Canvas::setFrames(Id id, const Frames& frames)
    {
        if (CORE_ASSERT(frames.columns > 0 && frames.rows > 0) && CORE_ASSERT(frames.count > 0 && frames.count <= frames.columns * frames.rows))
        {
            get(id).frames = frames;
        }
    }

    void Canvas::setShader(Id id, engine::Shader* pShader)
    {
        CORE_ASSERT(pShader == nullptr || pShader->isLoaded());
        get(id).pShader = pShader;
    }

    void Canvas::setIdle(Id id, const IdleMotion& idle)
    {
        CORE_ASSERT(idle.seconds > 0.0f);
        get(id).idle = idle;
        get(id).hasOwnIdle = true;
    }

    void Canvas::setMoves(Id id, const Move& enter, const Move& leave)
    {
        CORE_ASSERT(enter.seconds >= 0.0f && leave.seconds >= 0.0f);
        Element& element = get(id);
        element.enter = enter;
        element.leave = leave;
        element.hasOwnMoves = true;
    }

    void Canvas::setText(Id id, const char* pText)
    {
        Element& element = get(id);
        if (!CORE_ASSERT(pText != nullptr) || element.text == pText)
        {
            return;
        }
        element.text = pText;
        element.measuredVersion = -1;
    }

    void Canvas::setValue(Id id, float value)
    {
        Element& element = get(id);
        const Range& range = element.range;
        CORE_ASSERT(range.high > range.low);
        // To the nearest step
        const float stepped = range.step > 0.0f ? range.low + std::round((value - range.low) / range.step) * range.step : value;
        element.value = std::clamp(stepped, range.low, range.high);
        writeValue(element);
    }

    void Canvas::writeValue(Element& element)
    {
        if (element.kind != Element::Kind::SLIDER)
        {
            return;
        }
        std::array<char, 48> text{};
        const Range& range = element.range;
        const int length = std::snprintf(text.data(), text.size(), "%.*f%s", range.decimals, (double)element.value, range.unit.c_str());
        CORE_ASSERT(length > 0);
        element.valueText = text.data();
    }

    void Canvas::setOn(Id id, bool isOn)
    {
        get(id).isOn = isOn;
    }

    void Canvas::setChoice(Id id, int choice)
    {
        Element& element = get(id);
        if (CORE_ASSERT(choice >= 0 && (std::size_t)choice < element.options.size()))
        {
            element.value = (float)choice;
        }
    }

    void Canvas::setOptions(Id id, std::vector<std::string> options, int choice)
    {
        if (CORE_ASSERT(!options.empty()) && CORE_ASSERT(get(id).kind == Element::Kind::PICKER))
        {
            get(id).options = std::move(options);
            setChoice(id, choice);
        }
    }

    void Canvas::setTyped(Id id, const std::string& text)
    {
        Element& element = get(id);
        if (!CORE_ASSERT(element.kind == Element::Kind::TEXT_BOX) || element.valueText == text)
        {
            return;
        }
        TextEdit fitted;
        fitted.start(text, element.mostLetters);
        element.valueText = fitted.getText();
        if (id == mTyped)
        {
            mEdit = fitted;
        }
        CORE_ASSERT(TextEdit::countLetters(element.valueText) <= element.mostLetters);
    }

    void Canvas::setWaiting(bool isWaiting)
    {
        // Whatever is held when it ends isn't meant for it
        mIsNew = mIsNew || mIsWaiting;
        mIsWaiting = isWaiting;
    }

    void Canvas::setEnabled(Id id, bool isEnabled)
    {
        get(id).isEnabled = isEnabled;
    }

    void Canvas::setVisible(Id id, bool isVisible)
    {
        Element& element = get(id);
        if (isVisible && isGone(element))
        {
            startEntrances(id);
        }
        element.isVisible = isVisible;
    }
}
