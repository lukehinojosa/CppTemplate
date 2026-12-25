#include "ui/Canvas.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

// Draws a canvas, each element over those before it
namespace ui
{
    namespace
    {
        Rectangle shiftBy(const Rectangle& area, Vector2 shift)
        {
            return { area.x + shift.x, area.y + shift.y, area.width, area.height };
        }

        Box makeBox(const Rectangle& area, const Look& look)
        {
            return { area, look.corners, look.fill, look.fillEnd, look.fillAngle };
        }

        Box makePlainBox(const Rectangle& area, const Look& look, Color color)
        {
            return { area, look.corners, color, color, 0.0f };
        }
    }

    namespace
    {
        // Whether the theme shows that it's on at all, as with a switch but not the row it's in
        bool showsOn(const Style& style)
        {
            const auto isSame = [](Color a, Color b) { return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a; };
            const Look& on = style.on;
            const Look& normal = style.normal;
            return !isSame(on.fill, normal.fill) || !isSame(on.fillEnd, normal.fillEnd) || !isSame(on.border, normal.border) || !isSame(on.text, normal.text);
        }
    }

    Look Canvas::getLook(const Style& style, const Element& element)
    {
        CORE_ASSERT(element.hover >= 0.0f && element.hover <= 1.0f);
        constexpr float HOVER_WHILE_ON = 0.25f; // Enough to notice, while it still looks on
        const float on = ease(Ease::IN_OUT, element.on);
        const float most = showsOn(style) ? 1.0f - (1.0f - HOVER_WHILE_ON) * on : 1.0f;
        Look look = mix(style.normal, style.on, on);
        look = mix(look, style.hover, ease(Ease::IN_OUT, element.hover) * most);
        look = mix(look, style.pressed, ease(Ease::IN_OUT, element.press));
        look = mix(look, style.disabled, ease(Ease::IN_OUT, element.off));
        CORE_ASSERT(look.scale > 0.0f);
        return look;
    }

    Rectangle Canvas::getInner(const Element& element, const Style& style)
    {
        const Rectangle& area = element.area;
        return { area.x + style.padding.x, area.y + style.padding.y, std::max(area.width - 2.0f * style.padding.x, 0.0f),
                 std::max(area.height - 2.0f * style.padding.y, 0.0f) };
    }

    float Canvas::getPart(const Element& element, float value)
    {
        const Range& range = element.range;
        CORE_ASSERT(range.high > range.low);
        return std::clamp((value - range.low) / (range.high - range.low), 0.0f, 1.0f);
    }

    Rectangle Canvas::getSliderTrack(const Element& element) const
    {
        const Rectangle inner = getInner(element, mTheme.getStyle(element.style));
        const float height = mTheme.getStyle(Part::TRACK).size.y;
        const Vector2 knob = mTheme.getStyle(Part::KNOB).size;
        CORE_ASSERT(height > 0.0f && knob.y > 0.0f);
        const float middle = inner.y + inner.height - std::max(knob.y, height) / 2.0f;
        return { inner.x + knob.x / 2.0f, middle - height / 2.0f, std::max(inner.width - knob.x, 1.0f), height };
    }

    Rectangle Canvas::getPickerArea(const Element& element, const Style& style)
    {
        constexpr float PART = 0.5f; // Of the whole, after its label
        const Rectangle inner = getInner(element, style);
        const float width = element.text.empty() ? inner.width : inner.width * PART;
        return { inner.x + inner.width - width, inner.y, width, inner.height };
    }

    void Canvas::draw()
    {
        drawAll(mScale, true);
    }

    void Canvas::drawInWorld(float pixelsPerUnit)
    {
        drawAll(pixelsPerUnit, false);
    }

    void Canvas::drawAll(float pixelsPerUnit, bool isOnScreen)
    {
        if (isGone() || !CORE_ASSERT(pixelsPerUnit > 0.0f))
        {
            return;
        }
        mPainter.begin(pixelsPerUnit, isOnScreen);
        for (std::size_t i = 1; i < mElements.size(); i++)
        {
            const Element& element = mElements[i];
            if (element.isThere && element.space.opacity > 0.0f)
            {
                drawElement(element);
            }
        }
        drawFocus();
        mPainter.end();
        CORE_ASSERT(!mElements.empty());
    }

    void Canvas::drawElement(const Element& element)
    {
        const Style& style = mTheme.getStyle(element.style);
        const Look look = getLook(style, element);
        CORE_ASSERT(look.scale > 0.0f);
        mPainter.setClip(element.clip);
        drawFace(element, look);
        if (element.isScrolling)
        {
            drawScroll(element);
        }
        switch (element.kind)
        {
        case Element::Kind::BAR:
            drawBar(element, look);
            break;
        case Element::Kind::SLIDER:
            drawSlider(element, look);
            break;
        case Element::Kind::SWITCH:
            drawSwitch(element, look);
            break;
        case Element::Kind::PICKER:
            drawPicker(element, look);
            break;
        case Element::Kind::TEXT_BOX:
            drawTextBox(element, look);
            break;
        case Element::Kind::BOX:
        case Element::Kind::TEXT:
        case Element::Kind::IMAGE:
        case Element::Kind::BUTTON:
            drawLabel(element, look, mTheme.translate(element.text), style.text.align);
            break;
        }
    }

    void Canvas::drawShape(const Space& space, const Rectangle& area, const Look& look)
    {
        CORE_ASSERT(look.borderWidth >= 0.0f && look.shadowSize >= 0.0f);
        mPainter.drawShadow(space, makePlainBox(shiftBy(area, look.shadowShift), look, look.shadow), look.shadowSize);
        mPainter.drawBox(space, makeBox(area, look));
        mPainter.drawBorder(space, makePlainBox(area, look, look.border), look.borderWidth);
    }

    Picture Canvas::getPicture(const Element& element) const
    {
        Picture picture = { element.texture, {}, element.slice, element.sliceSize };
        const engine::Texture* pImage = mTheme.getImage(element.style);
        if (picture.texture.id == 0 && pImage != nullptr)
        {
            const Style& style = mTheme.getStyle(element.style);
            picture = { pImage->getHandle(), {}, style.slice, style.sliceSize };
        }
        const Frames& frames = element.frames;
        if (frames.count > 1)
        {
            const int frame = (int)(mTime * frames.perSecond) % frames.count;
            const Vector2 size = { (float)picture.texture.width / (float)frames.columns, (float)picture.texture.height / (float)frames.rows };
            CORE_ASSERT(frame >= 0 && frame < frames.count);
            const int row = frame / frames.columns;
            picture.part = { (float)(frame % frames.columns) * size.x, (float)row * size.y, size.x, size.y };
        }
        CORE_ASSERT(picture.slice >= 0.0f);
        return picture;
    }

    void Canvas::drawFace(const Element& element, const Look& look)
    {
        constexpr float SHEEN_STRENGTH = 0.35f;
        constexpr float FLASH_STRENGTH = 0.7f;
        const Style& style = mTheme.getStyle(element.style);
        const Rectangle& area = element.area;
        if (area.width <= 0.0f || area.height <= 0.0f)
        {
            return;
        }
        const Picture picture = getPicture(element);
        const Picture* pPicture = picture.texture.id != 0 ? &picture : nullptr;
        engine::Shader* pShader = element.pShader != nullptr ? element.pShader : style.pShader;
        const Box box = makeBox(area, look);
        mPainter.drawShadow(element.space, makePlainBox(shiftBy(area, look.shadowShift), look, look.shadow), look.shadowSize);
        if (pShader != nullptr)
        {
            mPainter.drawWithShader(element.space, box, pPicture, *pShader, mTime);
        }
        else
        {
            mPainter.drawBox(element.space, box, pPicture);
        }
        const float sheen = mTheme.getMotion() > 0.0f ? getSheenPlace(element.hasOwnIdle ? element.idle : style.idle, mTime) : -1.0f;
        if (sheen >= 0.0f)
        {
            mPainter.drawSheen(element.space, box, sheen, engine::fade(engine::WHITE, SHEEN_STRENGTH));
        }
        if (element.effect == Effect::FLASH)
        {
            const float left = std::clamp(1.0f - element.effectTime / EFFECT_SECONDS, 0.0f, 1.0f);
            mPainter.drawBox(element.space, makePlainBox(area, look, engine::fade(engine::WHITE, FLASH_STRENGTH * left)));
        }
        mPainter.drawBorder(element.space, makePlainBox(area, look, look.border), look.borderWidth);
        CORE_ASSERT(look.borderWidth >= 0.0f);
    }

    void Canvas::drawLabel(const Element& element, const Look& look, const char* pText, TextAlign align)
    {
        if (!CORE_ASSERT(pText != nullptr) || *pText == '\0')
        {
            return;
        }
        const Style& style = mTheme.getStyle(element.style);
        const engine::Font3D& font = mTheme.getFont(style);
        const Space& space = element.space;
        Rectangle area = getInner(element, style);
        TextSpec spec = style.text;
        spec.align = align;
        if (element.kind == Element::Kind::SLIDER)
        {
            area.height = std::max(area.height - mTheme.getStyle(Part::KNOB).size.y, 1.0f); // Above the track
        }
        const float most = element.kind == Element::Kind::TEXT ? element.measuredWidth : 0.0f;
        if (look.textShadow.a > 0)
        {
            mPainter.drawText(font, spec, space, area, pText, { look.textShadow, look.textEdgeWidth, look.textShadowShift }, most);
        }
        if (look.textEdgeWidth > 0.0f)
        {
            mPainter.drawText(font, spec, space, area, pText, { look.textEdge, look.textEdgeWidth, {} }, most);
        }
        mPainter.drawText(font, spec, space, area, pText, { look.text, 0.0f, {} }, most);
        CORE_ASSERT(spec.size > 0.0f);
    }

    void Canvas::drawPart(const Element& element, Part part, const Rectangle& area)
    {
        const Look look = getLook(mTheme.getStyle(part), element);
        CORE_ASSERT(area.width >= 0.0f && area.height >= 0.0f);
        drawShape(nest(element.space, makeSpace({ look.shift, look.scale, 0.0f, 1.0f }, getCenter(area))), area, look);
    }

    void Canvas::drawSlider(const Element& element, const Look& look)
    {
        const Rectangle track = getSliderTrack(element);
        const Vector2 knob = mTheme.getStyle(Part::KNOB).size;
        const float at = track.width * getPart(element, element.shownValue);
        drawLabel(element, look, mTheme.translate(element.text), TextAlign::LEFT);
        drawLabel(element, look, element.valueText.c_str(), TextAlign::RIGHT);
        // The knob stops where its edge meets the end of the track
        const float spare = knob.x / 2.0f;
        drawPart(element, Part::TRACK, { track.x - spare, track.y, track.width + knob.x, track.height });
        drawPart(element, Part::FILL, { track.x - spare, track.y, at + spare, track.height });
        drawPart(element, Part::KNOB, { track.x + at - knob.x / 2.0f, track.y + (track.height - knob.y) / 2.0f, knob.x, knob.y });
        CORE_ASSERT(at >= 0.0f);
    }

    void Canvas::drawSwitch(const Element& element, const Look& look)
    {
        const Rectangle inner = getInner(element, mTheme.getStyle(element.style));
        const Vector2 size = mTheme.getStyle(Part::SWITCH_TRACK).size;
        const Vector2 knob = mTheme.getStyle(Part::SWITCH_KNOB).size;
        const float edge = (size.y - knob.y) / 2.0f;
        const Rectangle track = { inner.x + inner.width - size.x, inner.y + (inner.height - size.y) / 2.0f, size.x, size.y };
        const float along = std::max(track.width - 2.0f * edge - knob.x, 0.0f) * ease(Ease::IN_OUT, element.on);
        CORE_ASSERT(along >= 0.0f);
        drawLabel(element, look, mTheme.translate(element.text), TextAlign::LEFT);
        drawPart(element, Part::SWITCH_TRACK, track);
        drawPart(element, Part::SWITCH_KNOB, { track.x + edge + along, track.y + edge, knob.x, knob.y });
    }

    void Canvas::drawPicker(const Element& element, const Look& look)
    {
        const Style& style = mTheme.getStyle(element.style);
        const Style& arrow = mTheme.getStyle(Part::ARROW);
        const Rectangle area = getPickerArea(element, style);
        const std::size_t choice = (std::size_t)element.value;
        drawLabel(element, look, mTheme.translate(element.text), TextAlign::LEFT);
        if (!CORE_ASSERT(choice < element.options.size()) || !CORE_ASSERT(arrow.size.x > 0.0f))
        {
            return;
        }
        TextSpec spec = style.text;
        spec.align = TextAlign::MIDDLE;
        mPainter.drawText(mTheme.getFont(style), spec, element.space, area, mTheme.translate(element.options[choice]), { look.text, 0.0f, {} });

        // Two short bars make each arrow
        const float reach = arrow.size.x * 0.35f;
        const float middle = area.y + area.height / 2.0f;
        for (const float side : { -1.0f, 1.0f })
        {
            const float tip = side < 0.0f ? area.x + 4.0f : area.x + area.width - 4.0f;
            for (const float half : { -1.0f, 1.0f })
            {
                const Vector2 at = { tip - side * reach, middle + half * reach };
                const Rectangle bar = { at.x - arrow.size.x / 2.0f, at.y - arrow.size.y / 2.0f, arrow.size.x, arrow.size.y };
                const Pose turned = { {}, 1.0f, -45.0f * side * half, 1.0f };
                drawShape(nest(element.space, makeSpace(turned, at)), bar, getLook(arrow, element));
            }
        }
    }

    void Canvas::drawBar(const Element& element, const Look& look)
    {
        const Rectangle inner = grow(element.area, -look.borderWidth);
        const float filled = inner.width * getPart(element, element.shownValue);
        const float lost = inner.width * getPart(element, element.trail);
        CORE_ASSERT(filled >= 0.0f && lost >= 0.0f);
        // As round as the bar even when there's little left
        const float least = std::min(inner.height, inner.width);
        if (lost > filled + 1.0f)
        {
            drawPart(element, Part::BAR_TRAIL, { inner.x, inner.y, std::max(lost, least), inner.height });
        }
        if (filled > 0.5f)
        {
            drawPart(element, Part::BAR_FILL, { inner.x, inner.y, std::max(filled, least), inner.height });
        }
        CORE_ASSERT(inner.height >= 0.0f);
    }

    void Canvas::drawScroll(const Element& element)
    {
        constexpr float ROOM = 4.0f; // Between it and the list
        constexpr float SHORTEST = 24.0f;
        const Rectangle area = getWindow(element);
        CORE_ASSERT(element.isScrolling);
        if (!canScroll(element) || !CORE_ASSERT(area.height > 0.0f))
        {
            return;
        }
        const float length = std::min(std::max(area.height * area.height / element.inside.y, SHORTEST), area.height);
        const float along = std::clamp(element.scroll / (element.inside.y - area.height), 0.0f, 1.0f);
        const float width = mTheme.getStyle(Part::SCROLL).size.x;
        // Beside a list, but at the edge inside a panel
        const float x = element.style == (int)Part::PANEL ? area.x + area.width - width - ROOM : area.x + area.width + ROOM;
        drawPart(element, Part::SCROLL, { x, area.y + (area.height - length) * along, width, length });
    }

    void Canvas::drawFocus()
    {
        if (mFocusFade <= 0.0f || mFocus == ROOT)
        {
            return;
        }
        const Style& style = mTheme.getStyle(Part::FOCUS);
        const Element& element = get(mFocus);
        const Corners corners = getLook(mTheme.getStyle(element.style), element).corners;
        const float room = style.padding.x;
        Look look = style.normal;
        look.corners = { corners.topLeft + room, corners.topRight + room, corners.bottomRight + room, corners.bottomLeft + room };
        Space space;
        space.opacity = mFocusFade * element.space.opacity;
        space.isMoving = true;
        CORE_ASSERT(room >= 0.0f);
        mPainter.setClip(element.clip.width < EVERYWHERE.width ? grow(element.clip, room) : EVERYWHERE);
        drawShape(space, grow(mFocusArea, room), look);
        CORE_ASSERT(mFocusFade <= 1.0f);
    }
}
