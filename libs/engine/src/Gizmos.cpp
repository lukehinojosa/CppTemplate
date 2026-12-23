#include "engine/Gizmos.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <numbers>

#include <raylib.h>
#include <rlgl.h>

#include "core/Assert.h"
#include "engine/Animator.h"
#include "engine/DrawSettings.h"
#include "engine/Font.h"
#include "engine/Lighting.h"
#include "engine/Skeleton.h"
#include "engine/View.h"

namespace engine
{
    namespace
    {
        constexpr int CIRCLE_PARTS = 24;
        constexpr float HALF_TURN = std::numbers::pi_v<float>;
        constexpr float LABEL_PIXELS = 18.0f;
        constexpr float LINE_FADE = 0.25f; // How solid a line on top looks where something hides it

        Vector3 findAcross(Vector3 axis)
        {
            const Vector3 other = std::abs(axis.y) < 0.9f ? Vector3{ 0.0f, 1.0f, 0.0f } : Vector3{ 1.0f, 0.0f, 0.0f };
            return normalize(cross(axis, other));
        }

        // How big a pixel is in the world, one unit away or anywhere at all when the view has no perspective
        float findPixel(const View& view)
        {
            CORE_ASSERT(view.area.height > 0.0f);
            CORE_ASSERT(view.projection.m5 != 0.0f);
            return 2.0f / (std::abs(view.projection.m5) * std::max(view.area.height * view.finer, 1.0f));
        }

        [[nodiscard]] bool hasPerspective(const View& view)
        {
            return view.projection.m15 == 0.0f;
        }

        float findWidth(const View& view, Vector3 place, float pixel)
        {
            return hasPerspective(view) ? distance(view.position, place) * pixel : pixel;
        }

        std::array<Vector3, 8> findCorners(const Box& box, const Matrix& transform)
        {
            std::array<Vector3, 8> corners{};
            for (std::size_t i = 0; i < corners.size(); i++)
            {
                const Vector3 corner = { (i & 1) != 0 ? box.highest.x : box.lowest.x, (i & 2) != 0 ? box.highest.y : box.lowest.y,
                                         (i & 4) != 0 ? box.highest.z : box.lowest.z };
                corners[i] = engine::transform(corner, transform);
            }
            return corners;
        }
    }

    Gizmos::Gizmos() = default;
    Gizmos::~Gizmos() = default;

    void Gizmos::setShown(bool isShown)
    {
        mIsShown = isShown;
        if (isShown)
        {
            mLines.reserve(MOST_LINES);
            mLabels.reserve(MOST_LABELS);
        }
        else
        {
            mLines.clear();
            mLabels.clear();
        }
    }

    Gizmos::Line Gizmos::makeLook(Color color, const GizmoStyle& style) const
    {
        CORE_ASSERT(style.width > 0.0f);
        CORE_ASSERT(style.seconds >= 0.0f);
        Line look;
        look.color = color;
        look.width = style.width;
        look.isOnTop = style.isOnTop;
        look.life = makeLife(style);
        return look;
    }

    void Gizmos::add(Vector3 from, Vector3 to, const Line& look)
    {
        if (!mIsShown)
        {
            return;
        }
        if (mLines.size() >= MOST_LINES)
        {
            if (!mIsFull)
            {
                TraceLog(LOG_WARNING, "GIZMOS: too many lines, so some are left out");
                mIsFull = true;
            }
            return;
        }
        Line line = look;
        line.from = from;
        line.to = to;
        mLines.push_back(line);
    }

    void Gizmos::line(Vector3 from, Vector3 to, Color color, GizmoStyle style)
    {
        add(from, to, makeLook(color, style));
    }

    void Gizmos::arrow(Vector3 from, Vector3 to, Color color, GizmoStyle style)
    {
        const Line look = makeLook(color, style);
        add(from, to, look);
        const float size = std::min(distance(from, to) * 0.25f, 0.2f);
        if (size <= 0.0f)
        {
            return;
        }
        const Vector3 way = normalize(to - from);
        const Vector3 across = findAcross(way);
        const Vector3 other = cross(way, across);
        const Vector3 neck = to - way * size;
        for (const Vector3 side : { across, -across, other, -other })
        {
            add(to, neck + side * (size * 0.4f), look);
        }
    }

    void Gizmos::point(Vector3 place, float size, Color color, GizmoStyle style)
    {
        CORE_ASSERT(size >= 0.0f);
        const Line look = makeLook(color, style);
        const float reach = size / 2.0f;
        for (const Vector3 way : { Vector3{ reach, 0.0f, 0.0f }, Vector3{ 0.0f, reach, 0.0f }, Vector3{ 0.0f, 0.0f, reach } })
        {
            add(place - way, place + way, look);
        }
    }

    void Gizmos::arc(Vector3 center, Vector3 from, Vector3 towards, float radius, float angle, const Line& look)
    {
        CORE_ASSERT(radius >= 0.0f);
        CORE_ASSERT(angle > 0.0f);
        const int parts = std::max((int)std::lround((float)CIRCLE_PARTS * angle / (2.0f * HALF_TURN)), 1);
        Vector3 last = center + from * radius;
        for (int i = 1; i <= parts; i++)
        {
            const float turn = angle * (float)i / (float)parts;
            const Vector3 next = center + (from * std::cos(turn) + towards * std::sin(turn)) * radius;
            add(last, next, look);
            last = next;
        }
    }

    void Gizmos::circle(Vector3 center, Vector3 axis, float radius, Color color, GizmoStyle style)
    {
        const Vector3 up = normalize(axis);
        const Vector3 across = findAcross(up);
        arc(center, across, cross(up, across), radius, 2.0f * HALF_TURN, makeLook(color, style));
    }

    void Gizmos::sphere(Vector3 center, float radius, Color color, GizmoStyle style)
    {
        circle(center, { 1.0f, 0.0f, 0.0f }, radius, color, style);
        circle(center, { 0.0f, 1.0f, 0.0f }, radius, color, style);
        circle(center, { 0.0f, 0.0f, 1.0f }, radius, color, style);
    }

    void Gizmos::capsule(Vector3 bottom, Vector3 top, float radius, Color color, GizmoStyle style)
    {
        const Line look = makeLook(color, style);
        const Vector3 up = distance(bottom, top) > 0.0f ? normalize(top - bottom) : Vector3{ 0.0f, 1.0f, 0.0f };
        const Vector3 across = findAcross(up);
        const Vector3 other = cross(up, across);
        circle(top, up, radius, color, style);
        circle(bottom, up, radius, color, style);
        for (const Vector3 side : { across, other })
        {
            arc(top, side, up, radius, HALF_TURN, look);
            arc(bottom, side, -up, radius, HALF_TURN, look);
            add(bottom + side * radius, top + side * radius, look);
            add(bottom - side * radius, top - side * radius, look);
        }
    }

    void Gizmos::box(const Box& box, Color color, GizmoStyle style)
    {
        this->box(box, makeIdentity(), color, style);
    }

    void Gizmos::box(const Box& box, const Matrix& transform, Color color, GizmoStyle style)
    {
        const Line look = makeLook(color, style);
        const std::array<Vector3, 8> corners = findCorners(box, transform);
        // Corners one side apart differ by one bit
        for (std::size_t i = 0; i < corners.size(); i++)
        {
            for (const std::size_t side : { (std::size_t)1, (std::size_t)2, (std::size_t)4 })
            {
                if ((i & side) == 0)
                {
                    add(corners[i], corners[i | side], look);
                }
            }
        }
    }

    void Gizmos::axes(const Matrix& transform, float size, GizmoStyle style)
    {
        const Vector3 middle = { transform.m12, transform.m13, transform.m14 };
        arrow(middle, middle + normalize(Vector3{ transform.m0, transform.m1, transform.m2 }) * size, { 235, 70, 70, 255 }, style);
        arrow(middle, middle + normalize(Vector3{ transform.m4, transform.m5, transform.m6 }) * size, { 90, 210, 90, 255 }, style);
        arrow(middle, middle + normalize(Vector3{ transform.m8, transform.m9, transform.m10 }) * size, { 80, 130, 245, 255 }, style);
    }

    void Gizmos::label(Vector3 place, const char* pText, Color color, GizmoStyle style)
    {
        if (!CORE_ASSERT(pText != nullptr) || !mIsShown || mLabels.size() >= MOST_LABELS)
        {
            return;
        }
        Label label;
        label.place = place;
        label.color = color;
        label.isOnTop = style.isOnTop;
        label.life = makeLife(style);
        const std::size_t letters = std::min(std::strlen(pText), label.text.size() - 1);
        std::copy_n(pText, letters, label.text.begin());
        mLabels.push_back(label);
    }

    void Gizmos::view(const Camera3D& camera, float aspect, float distance, Color color, GizmoStyle style)
    {
        CORE_ASSERT(aspect > 0.0f && distance > 0.0f);
        const Line look = makeLook(color, style);
        const Vector3 forward = normalize(camera.target - camera.position);
        const Vector3 right = normalize(cross(forward, camera.up));
        const Vector3 up = cross(right, forward);
        const bool isFlat = camera.projection == Projection::ORTHOGRAPHIC;
        const float high = isFlat ? camera.fovy / 2.0f : distance * std::tan(toRadians(camera.fovy) / 2.0f);
        const Vector3 far = camera.position + forward * distance;
        std::array<Vector3, 4> corners{};
        for (std::size_t i = 0; i < corners.size(); i++)
        {
            const float x = i == 0 || i == 3 ? -1.0f : 1.0f;
            const float y = i < 2 ? -1.0f : 1.0f;
            const Vector3 aside = right * (x * high * aspect) + up * (y * high);
            corners[i] = far + aside;
            add(isFlat ? camera.position + aside : camera.position, corners[i], look);
        }
        for (std::size_t i = 0; i < corners.size(); i++)
        {
            add(corners[i], corners[(i + 1) % corners.size()], look);
        }
    }

    void Gizmos::outline(const Light& light, GizmoStyle style)
    {
        CORE_ASSERT(light.range >= 0.0f);
        if (light.kind == LightKind::POINT)
        {
            sphere(light.position, light.range, light.color, style);
            return;
        }
        const Vector3 side = normalize(light.across) * (light.area.x * 0.5f);
        if (light.kind == LightKind::TUBE)
        {
            line(light.position - side, light.position + side, light.color, style);
            return;
        }
        const Vector3 ahead = normalize(light.direction);
        CORE_ASSERT(std::isfinite(ahead.x));
        if (light.kind == LightKind::SPOT)
        {
            const Vector3 right = normalize(cross(ahead, std::abs(ahead.y) > 0.9f ? Vector3{ 1.0f, 0.0f, 0.0f } : Vector3{ 0.0f, 1.0f, 0.0f }));
            const float spread = std::tan(toRadians(light.outerAngle));
            for (const Vector3 way : { right, -right, cross(right, ahead), -cross(right, ahead) })
            {
                line(light.position, light.position + normalize(ahead + way * spread) * light.range, light.color, style);
            }
            return;
        }
        const Vector3 up = normalize(cross(ahead, side)) * (light.area.y * 0.5f);
        line(light.position - side - up, light.position + side - up, light.color, style);
        line(light.position + side - up, light.position + side + up, light.color, style);
        line(light.position + side + up, light.position - side + up, light.color, style);
        line(light.position - side + up, light.position - side - up, light.color, style);
        arrow(light.position, light.position + ahead, light.color, style);
    }

    void Gizmos::lights(const Lighting& lighting, Vector3 around, GizmoStyle style)
    {
        const Vector3 toSun = normalize(lighting.sun.direction);
        arrow(around + toSun * 3.0f, around + toSun * 1.5f, lighting.sun.color, style);
        for (const Light& light : lighting.lights)
        {
            CORE_ASSERT(light.range >= 0.0f);
            point(light.position, 0.3f, light.color, style);
            outline(light, style);
        }
    }

    void Gizmos::bones(const Skeleton& skeleton, const Animator& animator, const Matrix& transform, Color color, GizmoStyle style)
    {
        const Line look = makeLook(color, style);
        for (int bone = 0; bone < skeleton.getBoneCount() && mIsShown; bone++)
        {
            const Matrix place = animator.getBone(bone) * transform;
            const Vector3 here = { place.m12, place.m13, place.m14 };
            const int parent = skeleton.getParent(bone);
            CORE_ASSERT(parent < bone);
            if (parent >= 0)
            {
                const Matrix from = animator.getBone(parent) * transform;
                add({ from.m12, from.m13, from.m14 }, here, look);
            }
            point(here, 0.03f, color, style);
        }
    }

    void Gizmos::removeOld(bool isFromStep)
    {
        const auto isOver = [this, isFromStep](const Life& life) { return life.isFromStep == isFromStep && life.until <= mTime; };
        std::erase_if(mLines, [&isOver](const Line& line) { return isOver(line.life); });
        std::erase_if(mLabels, [&isOver](const Label& label) { return isOver(label.life); });
        CORE_ASSERT(mLines.size() <= MOST_LINES);
    }

    void Gizmos::moveOrigin(Vector3 by)
    {
        for (Line& line : mLines)
        {
            line.from -= by;
            line.to -= by;
        }
        for (Label& label : mLabels)
        {
            label.place -= by;
        }
        CORE_ASSERT(std::isfinite(length(by)));
    }

    void Gizmos::beginFrame(double seconds)
    {
        CORE_ASSERT(seconds >= 0.0);
        mTime += seconds;
        mIsInStep = false;
        removeOld(false);
    }

    void Gizmos::beginStep()
    {
        mIsInStep = true;
        removeOld(true);
    }

    void Gizmos::drawLines(const View& view, bool areOnTop) const
    {
        const float pixel = findPixel(view);
        rlBegin(RL_QUADS);
        for (const Line& line : mLines)
        {
            if (areOnTop && !line.isOnTop)
            {
                continue;
            }
            // Flat strips turned to whoever is looking, as plain lines are too thin to see on sharp screens
            const Vector3 middle = (line.from + line.to) * 0.5f;
            const Vector3 toEye = hasPerspective(view) ? view.position - middle : Vector3{ view.view.m2, view.view.m6, view.view.m10 };
            const Vector3 aside = normalize(cross(line.to - line.from, toEye)) * (line.width / 2.0f);
            const Vector3 atFrom = aside * findWidth(view, line.from, pixel);
            const Vector3 atTo = aside * findWidth(view, line.to, pixel);
            const float solid = areOnTop ? LINE_FADE : 1.0f;
            rlColor4ub(line.color.r, line.color.g, line.color.b, (unsigned char)((float)line.color.a * solid));
            for (const Vector3 corner : { line.from - atFrom, line.from + atFrom, line.to + atTo, line.to - atTo })
            {
                rlVertex3f(corner.x, corner.y, corner.z);
            }
        }
        rlEnd();
    }

    void Gizmos::drawLabels(const View& view, bool areOnTop)
    {
        if (mLabels.empty())
        {
            return;
        }
        if (mpFont == nullptr)
        {
            mpFont = std::make_unique<Font3D>(Font3D::makePlain());
        }
        const float pixel = findPixel(view);
        CORE_ASSERT(pixel > 0.0f);
        for (const Label& label : mLabels)
        {
            const float height = findWidth(view, label.place, pixel) * LABEL_PIXELS;
            if (label.isOnTop == areOnTop && height > 0.0f)
            {
                drawText3D(*mpFont, label.text.data(), faceView(view, label.place), height, label.color);
            }
        }
    }

    void Gizmos::unload()
    {
        setShown(false);
        mpFont.reset();
    }

    void Gizmos::draw(const View& view)
    {
        if (!mIsShown || (mLines.empty() && mLabels.empty()))
        {
            return;
        }
        CORE_ASSERT(mLines.size() <= MOST_LINES);
        setBothSides(true);
        setDepthWrite(false);
        // Those on top are drawn twice: solid where nothing hides them, and faintly everywhere
        setDepthTest(false);
        drawLines(view, true);
        setDepthTest(true);
        drawLines(view, false);
        drawLabels(view, false);
        setDepthTest(false);
        drawLabels(view, true);
        setDepthTest(true);
        setDepthWrite(true);
        setBothSides(false);
    }
}
