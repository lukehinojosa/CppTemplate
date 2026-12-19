#include "ui/Canvas.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

// Works out where everything goes. Elements come after what they're in, so one pass backwards adds up how much room
// each needs, and one forwards hands it out.
namespace ui
{
    namespace
    {
        constexpr float CONTROL_WIDTH = 150.0f; // At least, on the right of a setting's label
        constexpr float CONTROL_GAP = 28.0f;
    }

    float Canvas::getGap(const Element& element) const
    {
        return element.gap >= 0.0f ? element.gap : mTheme.getStyle(element.style).gap;
    }

    Vector2 Canvas::getContentSize(Element& element) const
    {
        const Style& style = mTheme.getStyle(element.style);
        if (element.kind == Element::Kind::IMAGE)
        {
            const Frames& frames = element.frames;
            return { (float)element.texture.width / (float)frames.columns, (float)element.texture.height / (float)frames.rows };
        }
        if (element.text.empty())
        {
            return {};
        }
        // Text breaks into lines only where a width was asked for
        const float room = element.size.x > 0.0f && element.kind == Element::Kind::TEXT ? element.size.x - 2.0f * style.padding.x : 0.0f;
        if (element.measuredVersion != mTheme.getVersion() || element.measuredWidth != room)
        {
            element.textSize = measureText(mTheme.getFont(style), style.text, mTheme.translate(element.text), room);
            element.measuredVersion = mTheme.getVersion();
            element.measuredWidth = room;
        }
        CORE_ASSERT(element.textSize.x >= 0.0f);
        Vector2 size = element.textSize;
        if (element.kind != Element::Kind::TEXT && element.kind != Element::Kind::BUTTON)
        {
            size.x += CONTROL_GAP + CONTROL_WIDTH;
        }
        CORE_ASSERT(std::isfinite(size.x) && std::isfinite(size.y));
        return size;
    }

    void Canvas::measureElement(Element& element) const
    {
        const Style& style = mTheme.getStyle(element.style);
        const Vector2 content = getContentSize(element);
        const Vector2 inside = { std::max(content.x, element.inside.x), std::max(content.y, element.inside.y) };
        element.wanted = { std::max(inside.x + 2.0f * style.padding.x, style.size.x), std::max(inside.y + 2.0f * style.padding.y, style.size.y) };
        element.wanted.x = element.size.x > 0.0f ? element.size.x : element.wanted.x;
        element.wanted.y = element.size.y > 0.0f ? element.size.y : element.wanted.y;
        CORE_ASSERT(element.wanted.x >= 0.0f);
        CORE_ASSERT(element.wanted.y >= 0.0f);
    }

    void Canvas::fitPanel(Element& element) const
    {
        constexpr float MARGIN = 10.0f; // At the top and the bottom
        if (element.kind != Element::Kind::BOX || element.style != (int)Part::PANEL || element.flow != Flow::COLUMN || element.size.y > 0.0f)
        {
            return;
        }
        const float most = std::max(mScreen.y - 2.0f * std::max(std::abs(element.offset.y), MARGIN), MARGIN);
        CORE_ASSERT(std::isfinite(most));
        element.isScrolling = element.wanted.y > most;
        element.wanted.y = std::min(element.wanted.y, most);
        if (!element.isScrolling)
        {
            element.scroll = 0.0f;
            element.wantedScroll = 0.0f;
        }
        CORE_ASSERT(element.wanted.y <= most);
    }

    Rectangle Canvas::getWindow(const Element& list) const
    {
        const Rectangle inner = getInner(list, mTheme.getStyle(list.style));
        CORE_ASSERT(list.isScrolling);
        CORE_ASSERT(std::isfinite(inner.height));
        return { list.area.x, inner.y, list.area.width, std::max(inner.height, 0.0f) };
    }

    bool Canvas::canScroll(const Element& element) const
    {
        return element.isScrolling && element.inside.y > getWindow(element).height + 1.0f;
    }

    void Canvas::measure()
    {
        for (Element& element : mElements)
        {
            element.inside = {};
            element.shares = 0.0f;
            element.numInside = 0;
            const bool isRoot = &element == mElements.data();
            element.isThere = isRoot || (get(element.parent).isThere && !isGone(element));
        }
        for (std::size_t i = mElements.size() - 1; i > 0; i--)
        {
            Element& element = mElements[i];
            if (!element.isThere)
            {
                continue;
            }
            measureElement(element);
            fitPanel(element);
            CORE_ASSERT((std::size_t)element.parent < i);
            Element& parent = get(element.parent);
            const float gap = parent.numInside > 0 ? getGap(parent) : 0.0f;
            Vector2& room = parent.inside;
            const Vector2 wanted = element.wanted;
            if (parent.flow == Flow::COLUMN)
            {
                room = { std::max(room.x, wanted.x), room.y + wanted.y + gap };
            }
            else if (parent.flow == Flow::ROW)
            {
                room = { room.x + wanted.x + gap, std::max(room.y, wanted.y) };
            }
            else
            {
                room = { std::max(room.x, wanted.x), std::max(room.y, wanted.y) };
            }
            parent.shares += element.share;
            parent.numInside++;
        }
        CORE_ASSERT(get(ROOT).numInside >= 0);
    }

    void Canvas::startInside(Element& element) const
    {
        const Rectangle inner = getInner(element, mTheme.getStyle(element.style));
        const bool isRow = element.flow == Flow::ROW;
        const float spare = isRow ? inner.width - element.inside.x : inner.height - element.inside.y;
        CORE_ASSERT(std::isfinite(spare));
        element.perShare = element.shares > 0.0f && !element.isScrolling ? std::max(spare, 0.0f) / element.shares : 0.0f;
        element.cursor = isRow ? inner.x : inner.y;
        if (element.kind == Element::Kind::BUTTON && element.shares <= 0.0f)
        {
            element.cursor += spare / 2.0f;
        }
        if (element.isScrolling)
        {
            const float most = std::max(-spare, 0.0f);
            element.wantedScroll = std::clamp(element.wantedScroll, 0.0f, most);
            element.scroll = std::clamp(element.scroll, 0.0f, most);
            element.cursor -= element.scroll;
        }
        CORE_ASSERT(element.perShare >= 0.0f);
    }

    void Canvas::placeInside(Element& parent, Element& element) const
    {
        const Rectangle inner = getInner(parent, mTheme.getStyle(parent.style));
        const float gap = getGap(parent);
        const Vector2 wanted = element.wanted;
        const Vector2 spare = { inner.width - wanted.x, inner.height - wanted.y };
        const float more = element.share * parent.perShare;
        CORE_ASSERT(more >= 0.0f);
        if (parent.flow == Flow::COLUMN)
        {
            // As wide as the column, unless it has a size of its own, which goes in the middle
            const bool hasOwnWidth = element.size.x > 0.0f || element.kind == Element::Kind::IMAGE;
            const float width = hasOwnWidth ? wanted.x : inner.width;
            element.area = { inner.x + (inner.width - width) / 2.0f, parent.cursor, width, wanted.y + more };
            parent.cursor += element.area.height + gap;
            return;
        }
        if (parent.flow == Flow::ROW)
        {
            element.area = { parent.cursor, inner.y + spare.y / 2.0f, wanted.x + more, wanted.y };
            parent.cursor += element.area.width + gap;
            return;
        }
        if (element.anchor == Anchor::FILL)
        {
            element.area = inner;
            return;
        }
        // Offsets go inwards from an edge
        const int column = (int)element.anchor % 3;
        const int row = (int)element.anchor / 3;
        CORE_ASSERT(row <= 2);
        const float x = column == 0 ? element.offset.x : column == 1 ? spare.x / 2.0f + element.offset.x : spare.x - element.offset.x;
        const float y = row == 0 ? element.offset.y : row == 1 ? spare.y / 2.0f + element.offset.y : spare.y - element.offset.y;
        element.area = { inner.x + x, inner.y + y, wanted.x, wanted.y };
    }

    void Canvas::arrange(Vector2 screen)
    {
        CORE_ASSERT(screen.x > 0.0f && screen.y > 0.0f);
        Element& root = get(ROOT);
        root.area = { 0.0f, 0.0f, screen.x, screen.y };
        startInside(root);
        for (std::size_t i = 1; i < mElements.size(); i++)
        {
            Element& element = mElements[i];
            if (!element.isThere)
            {
                continue;
            }
            placeInside(get(element.parent), element);
            CORE_ASSERT(std::isfinite(element.area.x) && std::isfinite(element.area.y));
            if (element.numInside > 0)
            {
                startInside(element);
            }
        }
    }

    Pose Canvas::getPose(const Element& element) const
    {
        const Style& style = mTheme.getStyle(element.style);
        const Look look = getLook(style, element);
        Pose pose = combine(element.pose, { look.shift, look.scale, 0.0f, 1.0f });
        pose = combine(pose, getEntrancePose(getMove(element), element.presence));
        if (element.effect != Effect::NONE)
        {
            pose = combine(pose, getEffectPose(element.effect, element.effectTime));
        }
        if (mTheme.getMotion() > 0.0f)
        {
            pose = combine(pose, getIdlePose(element.hasOwnIdle ? element.idle : style.idle, mTime));
        }
        pose.opacity = std::max(pose.opacity, 0.0f);
        pose.scale = std::max(pose.scale, 0.001f);
        CORE_ASSERT(std::isfinite(pose.turn));
        CORE_ASSERT(std::isfinite(pose.shift.x) && std::isfinite(pose.shift.y));
        return pose;
    }

    void Canvas::placeSpaces()
    {
        Element& root = get(ROOT);
        root.isLive = mIsShown;
        CORE_ASSERT(!root.isScrolling);
        for (std::size_t i = 1; i < mElements.size(); i++)
        {
            Element& element = mElements[i];
            const Element& parent = get(element.parent);
            element.isLive = parent.isLive && isWanted(element) && element.isEnabled;
            if (!element.isThere)
            {
                continue;
            }
            element.space = nest(parent.space, makeSpace(getPose(element), getCenter(element.area)));
            element.clip = parent.clip;
            if (parent.isScrolling)
            {
                const Rectangle window = getWindow(parent);
                const Vector2 corner = toScreen(parent.space, { window.x, window.y });
                const Vector2 size = Vector2{ window.width, window.height } * getScale(parent.space);
                element.clip = overlap(parent.clip, { corner.x, corner.y, size.x, size.y });
            }
            CORE_ASSERT(element.space.opacity >= 0.0f);
        }
    }
}
