#include "ui/Canvas.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <core/Platform.h>
#include <engine/Input.h>
#include <engine/Touch.h>

// Text boxes: typing in them, and drawing them
namespace ui
{
    namespace
    {
        constexpr float BLINK_SECONDS = 1.1f;
        constexpr float BLINK_PART = 0.6f; // Of which the caret is there
    }

    void Canvas::startTyping(Id id)
    {
        Element& element = get(id);
        if (!CORE_ASSERT(element.kind == Element::Kind::TEXT_BOX) || id == mTyped)
        {
            return;
        }
        stopTyping();
        mTyped = id;
        mEdit.start(element.valueText, element.mostLetters);
        element.isOn = true;
        mTypedShift = 0.0f;
        mCaretTime = 0.0f;
        playSound(mTheme.getSounds().click);
        CORE_ASSERT(isTyping());
    }

    void Canvas::stopTyping()
    {
        if (mTyped == ROOT)
        {
            return;
        }
        get(mTyped).isOn = false;
        mTyped = ROOT;
        mHasKeyboard = false;
        engine::showKeyboard(false);
        CORE_ASSERT(!isTyping());
    }

    void Canvas::typeWithFingers()
    {
        if (mHasKeyboard || !engine::touch().isPrimary())
        {
            return;
        }
        mHasKeyboard = true;
        if (!core::IS_WEB)
        {
            engine::showKeyboard(true);
            return;
        }
        // Pages can't bring up the keyboard for a canvas, so the browser asks instead
        const Id id = mTyped;
        std::string text = get(id).valueText;
        if (engine::askForText(mTheme.translate(get(id).text), text))
        {
            setTyped(id, text);
            mChanged = id;
        }
        stopTyping();
        CORE_ASSERT(id != ROOT);
    }

    bool Canvas::useClipboard(const Typing& typing, bool isSecret)
    {
        bool hasChanged = false;
        if ((typing.isCopying || typing.isCutting) && mEdit.hasSelection() && !isSecret)
        {
            engine::setClipboard(mEdit.getSelected());
            hasChanged = typing.isCutting && mEdit.erase(1);
        }
        if (typing.isPasting)
        {
            hasChanged = mEdit.insert(engine::getClipboard()) || hasChanged;
        }
        return hasChanged;
    }

    void Canvas::useTyping(const Typing& typing, float dt)
    {
        const Id id = mTyped;
        Element& element = get(id);
        CORE_ASSERT(id != ROOT);
        mCaretTime += dt;
        if (!canUse(element) || typing.isLeaving)
        {
            stopTyping();
            return;
        }
        const std::size_t before = mEdit.getCaret();
        const bool hasPasted = useClipboard(typing, element.isSecret);
        if (mEdit.use(typing) || hasPasted)
        {
            element.valueText = mEdit.getText();
            mChanged = id;
        }
        mCaretTime = before != mEdit.getCaret() || mChanged == id ? 0.0f : mCaretTime;
        followCaret(element);
        if (typing.isDone)
        {
            mClicked = id;
            stopTyping();
        }
        CORE_ASSERT(element.kind == Element::Kind::TEXT_BOX);
    }

    Rectangle Canvas::getField(const Element& element) const
    {
        const Rectangle area = getPickerArea(element, mTheme.getStyle(element.style));
        CORE_ASSERT(area.width >= 0.0f);
        return area;
    }

    std::string Canvas::getShown(const Element& element)
    {
        return element.isSecret ? std::string(TextEdit::countLetters(element.valueText), '*') : element.valueText;
    }

    float Canvas::findAcross(const Element& element, std::size_t place) const
    {
        const Style& style = mTheme.getStyle(element.style);
        CORE_ASSERT(place <= element.valueText.size());
        const std::size_t end = element.isSecret ? TextEdit::countLetters(std::string_view(element.valueText).substr(0, place)) : place;
        return measureText(mTheme.getFont(style), style.text, getShown(element).substr(0, end).c_str()).x;
    }

    std::size_t Canvas::findPlace(const Element& element, Vector2 point) const
    {
        const float wanted = fromScreen(element.space, point).x - getField(element).x - mTheme.getStyle(Part::FIELD).padding.x + mTypedShift;
        std::size_t best = 0;
        float bestAway = std::abs(wanted);
        CORE_ASSERT(std::isfinite(wanted));
        for (std::size_t place = 0; place < element.valueText.size();)
        {
            place = TextEdit::findNext(element.valueText, place, 1);
            const float away = std::abs(findAcross(element, place) - wanted);
            if (away >= bestAway)
            {
                break; // They only get further from here
            }
            best = place;
            bestAway = away;
        }
        CORE_ASSERT(best <= element.valueText.size());
        return best;
    }

    void Canvas::followCaret(const Element& element)
    {
        const float room = std::max(getField(element).width - 2.0f * mTheme.getStyle(Part::FIELD).padding.x - mTheme.getStyle(Part::CARET).size.x, 1.0f);
        const float caret = findAcross(element, mEdit.getCaret());
        const float whole = findAcross(element, element.valueText.size());
        mTypedShift = std::clamp(mTypedShift, caret - room, caret);
        mTypedShift = std::clamp(mTypedShift, 0.0f, std::max(whole - room, 0.0f));
        CORE_ASSERT(std::isfinite(mTypedShift));
        CORE_ASSERT(mTypedShift >= 0.0f);
    }

    void Canvas::drawTextBox(const Element& element, const Look& look)
    {
        const Style& style = mTheme.getStyle(element.style);
        const Rectangle field = getField(element);
        const float edge = mTheme.getStyle(Part::FIELD).padding.x;
        const bool isTyped = mTyped != ROOT && &element == &get(mTyped);
        drawLabel(element, look, mTheme.translate(element.text), TextAlign::LEFT);
        drawPart(element, Part::FIELD, field);

        const Rectangle inner = { field.x + edge, field.y, std::max(field.width - 2.0f * edge, 1.0f), field.height };
        const Vector2 corner = toScreen(element.space, { inner.x - 1.0f, inner.y });
        const Vector2 size = Vector2{ inner.width + 2.0f, inner.height } * getScale(element.space);
        mPainter.setClip(overlap(element.clip, { corner.x, corner.y, size.x, size.y }));
        const float left = inner.x - (isTyped ? mTypedShift : 0.0f);
        const float tall = std::min(style.text.size * 1.35f, inner.height);
        const float top = inner.y + (inner.height - tall) / 2.0f;
        if (isTyped && mEdit.hasSelection())
        {
            const float from = findAcross(element, mEdit.getSelectionStart());
            drawPart(element, Part::SELECTION, { left + from, top, findAcross(element, mEdit.getSelectionEnd()) - from, tall });
        }
        TextSpec spec = style.text;
        spec.align = TextAlign::LEFT;
        const bool isEmpty = element.valueText.empty();
        constexpr float HINT_PART = 0.45f;
        const Color color = isEmpty ? engine::fade(look.text, HINT_PART * (float)look.text.a / 255.0f) : look.text;
        const std::string shown = isEmpty ? mTheme.translate(element.hint) : getShown(element);
        mPainter.drawText(mTheme.getFont(style), spec, element.space, { left, inner.y, inner.width, inner.height }, shown.c_str(), { color, 0.0f, {} });
        if (isTyped && (mTheme.getMotion() <= 0.0f || std::fmod(mCaretTime, BLINK_SECONDS) < BLINK_SECONDS * BLINK_PART))
        {
            drawPart(element, Part::CARET, { left + findAcross(element, mEdit.getCaret()), top, mTheme.getStyle(Part::CARET).size.x, tall });
        }
        mPainter.setClip(element.clip);
        CORE_ASSERT(tall > 0.0f);
    }
}
