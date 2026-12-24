#include "Overlay.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>

#include <core/Assert.h>

namespace editor
{
    using engine::Vector2;
    using engine::Vector3;

    namespace
    {
        constexpr int PARTS = 64;

        std::array<Vector3, 2> findAcross(Vector3 axis)
        {
            const Vector3 way = normalize(axis);
            const Vector3 other = std::abs(way.y) < 0.9f ? Vector3{ 0.0f, 1.0f, 0.0f } : Vector3{ 1.0f, 0.0f, 0.0f };
            const Vector3 first = normalize(cross(way, other));
            CORE_ASSERT(length(way) > 0.5f);
            return { first, cross(way, first) };
        }
    }

    Overlay::Overlay(ImDrawList& list, const SceneSight& sight) : mList(list), mSight(sight)
    {
        const engine::Rectangle& area = sight.getArea();
        CORE_ASSERT(area.width > 0.0f && area.height > 0.0f);
        mList.PushClipRect({ area.x, area.y }, { area.x + area.width, area.y + area.height }, true);
    }

    Overlay::~Overlay()
    {
        mList.PopClipRect();
    }

    void Overlay::line(Vector3 from, Vector3 to, ImU32 color, float width)
    {
        CORE_ASSERT(width > 0.0f);
        if (!mSight.clip(from, to))
        {
            return;
        }
        const std::optional<Vector2> start = mSight.find(from);
        const std::optional<Vector2> end = mSight.find(to);
        if (CORE_ASSERT(start.has_value() && end.has_value()))
        {
            mList.AddLine(toGui(*start), toGui(*end), color, width);
        }
    }

    void Overlay::arrow(Vector3 from, Vector3 to, ImU32 color, float width, float point)
    {
        const std::optional<Vector2> start = mSight.find(from);
        const std::optional<Vector2> end = mSight.find(to);
        CORE_ASSERT(width > 0.0f && point > 0.0f);
        if (!start.has_value() || !end.has_value())
        {
            line(from, to, color, width);
            return;
        }
        const Vector2 way = normalize(*end - *start);
        const float whole = distance(*start, *end);
        const float used = std::min(point, whole);
        const Vector2 neck = *end - way * used;
        const Vector2 aside = { -way.y * point * 0.36f, way.x * point * 0.36f };
        mList.AddLine(toGui(*start), toGui(neck + way), color, width);
        mList.AddTriangleFilled(toGui(*end), toGui(neck + aside), toGui(neck - aside), color);
        CORE_ASSERT(used <= whole);
    }

    void Overlay::circle(Vector3 middle, Vector3 axis, float radius, ImU32 color, float width, bool isHalf)
    {
        CORE_ASSERT(radius >= 0.0f);
        CORE_ASSERT(width > 0.0f);
        const std::array<Vector3, 2> across = findAcross(axis);
        const Vector3 way = mSight.findWay(middle);
        for (int i = 0; i < PARTS; i++)
        {
            const float from = 2.0f * std::numbers::pi_v<float> * (float)i / (float)PARTS;
            const float to = 2.0f * std::numbers::pi_v<float> * (float)(i + 1) / (float)PARTS;
            const Vector3 first = across[0] * std::cos(from) + across[1] * std::sin(from);
            const Vector3 second = across[0] * std::cos(to) + across[1] * std::sin(to);
            if (!isHalf || dot(first + second, way) < 0.05f)
            {
                line(middle + first * radius, middle + second * radius, color, width);
            }
        }
    }

    void Overlay::sphere(Vector3 middle, float radius, ImU32 color, float width)
    {
        CORE_ASSERT(radius >= 0.0f);
        CORE_ASSERT(width > 0.0f);
        for (const Vector3 axis : { Vector3{ 1.0f, 0.0f, 0.0f }, Vector3{ 0.0f, 1.0f, 0.0f }, Vector3{ 0.0f, 0.0f, 1.0f } })
        {
            circle(middle, axis, radius, color, width);
        }
    }

    void Overlay::slice(Vector3 middle, Vector3 axis, Vector3 from, float degrees, float radius, ImU32 color)
    {
        CORE_ASSERT(radius > 0.0f);
        const float shown = std::clamp(degrees, -360.0f, 360.0f);
        const int parts = std::max(1, (int)std::ceil(std::abs(shown) / 6.0f));
        const std::optional<Vector2> center = mSight.find(middle);
        std::optional<Vector2> before = mSight.find(middle + from * radius);
        const std::optional<Vector2> start = before;
        CORE_ASSERT(parts <= 60);
        for (int i = 1; i <= parts; i++)
        {
            const Vector3 way = rotate(from, engine::fromAxisAngle(axis, engine::toRadians(shown * (float)i / (float)parts)));
            const std::optional<Vector2> now = mSight.find(middle + way * radius);
            if (center.has_value() && before.has_value() && now.has_value())
            {
                mList.AddTriangleFilled(toGui(*center), toGui(*before), toGui(*now), color);
            }
            before = now;
        }
        if (center.has_value() && before.has_value() && start.has_value())
        {
            const ImU32 edge = color | IM_COL32_A_MASK;
            mList.AddLine(toGui(*center), toGui(*start), edge, 1.5f);
            mList.AddLine(toGui(*center), toGui(*before), edge, 1.5f);
        }
    }

    void Overlay::box(const engine::Box& box, const engine::Matrix& place, ImU32 color, float width)
    {
        std::array<Vector3, 8> corners{};
        CORE_ASSERT(box.lowest.x <= box.highest.x);
        CORE_ASSERT(width > 0.0f);
        for (std::size_t i = 0; i < corners.size(); i++)
        {
            const Vector3 corner = { (i & 1) != 0 ? box.highest.x : box.lowest.x, (i & 2) != 0 ? box.highest.y : box.lowest.y, (i & 4) != 0 ? box.highest.z : box.lowest.z };
            corners[i] = engine::transform(corner, place);
        }
        for (std::size_t i = 0; i < corners.size(); i++)
        {
            for (const std::size_t bit : { std::size_t{ 1 }, std::size_t{ 2 }, std::size_t{ 4 } })
            {
                if ((i & bit) == 0)
                {
                    line(corners[i], corners[i | bit], color, width);
                }
            }
        }
    }

    void Overlay::patch(const std::array<Vector3, 4>& corners, ImU32 fill, ImU32 edge)
    {
        std::array<ImVec2, 4> spots{};
        for (std::size_t i = 0; i < corners.size(); i++)
        {
            const std::optional<Vector2> spot = mSight.find(corners[i]);
            if (!spot.has_value())
            {
                return;
            }
            spots[i] = toGui(*spot);
        }
        CORE_ASSERT(mList.CmdBuffer.Size > 0);
        mList.AddQuadFilled(spots[0], spots[1], spots[2], spots[3], fill);
        mList.AddQuad(spots[0], spots[1], spots[2], spots[3], edge, 1.5f);
    }

    void Overlay::square(Vector3 middle, float size, ImU32 color)
    {
        const std::optional<Vector2> spot = mSight.find(middle);
        CORE_ASSERT(size > 0.0f);
        if (spot.has_value())
        {
            mList.AddRectFilled({ spot->x - size * 0.5f, spot->y - size * 0.5f }, { spot->x + size * 0.5f, spot->y + size * 0.5f }, color, 1.5f);
        }
    }
}
