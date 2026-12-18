#include "creatures2d/Look.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <core/Assert.h>
#include <engine/Draw2D.h>

#include "creatures2d/Creature.h"

namespace creatures2d
{
    using creatures::Detail;
    using creatures::LimbKind;
    using engine::Color;
    using engine::Vector2;

    namespace
    {
        enum class Pass
        {
            OUTLINE,
            FILL
        };

        // Narrower while it turns round, as it faces the viewer half way
        struct Squash
        {
            Vector2 middle{};
            Vector2 across = { 1.0f, 0.0f };
            float scale = 1.0f;

            Vector2 apply(Vector2 at) const { return at - across * (engine::dot(at - middle, across) * (1.0f - scale)); }
        };

        // Two circles joined smoothly, wider at one end than the other
        void drawTaper(Vector2 a, float aRadius, Vector2 b, float bRadius, Color color)
        {
            CORE_ASSERT(aRadius >= 0.0f && bRadius >= 0.0f);
            CORE_ASSERT(std::isfinite(a.x) && std::isfinite(b.x));
            engine::drawCircle(a, aRadius, color);
            engine::drawCircle(b, bRadius, color);
            const Vector2 way = b - a;
            const float far = engine::length(way);
            if (far <= std::abs(aRadius - bRadius) + 0.01f)
            {
                return;
            }
            const Vector2 side = turnRight(way / far);
            engine::drawTriangle(a + side * aRadius, b + side * bRadius, b - side * bRadius, color);
            engine::drawTriangle(a + side * aRadius, b - side * bRadius, a - side * aRadius, color);
        }

        Color findColor(const Creature& creature, const Limb* pLimb, int depth, float shade)
        {
            const Color own = pLimb != nullptr && pLimb->color.a > 0 ? pLimb->color : creature.getDesign().color;
            return depth < 0 ? engine::brighten(own, -shade) : own;
        }

        void drawLimb(const Creature& creature, const Limb& limb, const Squash& squash, float grow, Color color)
        {
            CORE_ASSERT(limb.count >= 0);
            CORE_ASSERT(limb.joints.size() == limb.radii.size());
            const float least = 0.5f; // Even the thinnest legs stay a pixel wide
            for (std::size_t i = 1; i < limb.joints.size(); i++)
            {
                const float from = std::max(limb.radii[i - 1], least) + grow;
                const float to = std::max(limb.radii[i], least) + grow;
                drawTaper(squash.apply(limb.joints[i - 1]), from, squash.apply(limb.joints[i]), to, color);
            }
            if (limb.foot > 0.0f)
            {
                const Vector2 ankle = squash.apply(limb.joints.back());
                const Vector2 toe = squash.apply(limb.joints.back() + creature.getAlong() * (limb.foot * 0.8f * (float)creature.getFacing()));
                const float radius = std::max(limb.radii.back() * 0.7f, least) + grow;
                drawTaper(ankle, radius, toe, radius * 0.8f, color);
            }
        }

        void drawSpine(const Creature& creature, const Squash& squash, float grow, Color color)
        {
            CORE_ASSERT(squash.scale != 0.0f);
            const Points& points = creature.getPoints();
            const std::vector<creatures::SpinePoint>& spine = creature.getDesign().spine;
            CORE_ASSERT((int)spine.size() == creature.getSpineCount());
            for (int i = 0; i < creature.getSpineCount(); i++)
            {
                const float radius = spine[(std::size_t)i].radius * std::min(spine[(std::size_t)i].flatness, 1.0f) * creature.getScale() + grow;
                const Vector2 at = squash.apply(points.points[(std::size_t)i].at);
                if (i == 0)
                {
                    engine::drawCircle(at, radius, color);
                    continue;
                }
                const float before = spine[(std::size_t)i - 1].radius * std::min(spine[(std::size_t)i - 1].flatness, 1.0f) * creature.getScale() + grow;
                drawTaper(squash.apply(points.points[(std::size_t)i - 1].at), before, at, radius, color);
            }
        }

        // Everything at one depth, so its outline goes round all of it together
        void drawLayer(const Creature& creature, const Look& look, const Squash& squash, int depth, Pass pass)
        {
            CORE_ASSERT(depth >= -1 && depth <= 1);
            CORE_ASSERT(squash.scale != 0.0f);
            const float grow = pass == Pass::OUTLINE ? look.outline : 0.0f;
            const bool isFlipped = squash.scale < 0.0f;
            for (const Limb& limb : creature.getLimbs())
            {
                const int seen = isFlipped ? -limb.depth : limb.depth;
                if (seen == depth)
                {
                    drawLimb(creature, limb, squash, grow, pass == Pass::OUTLINE ? look.outlineColor : findColor(creature, &limb, seen, look.farShade));
                }
            }
            if (depth == 0)
            {
                drawSpine(creature, squash, grow, pass == Pass::OUTLINE ? look.outlineColor : findColor(creature, nullptr, 0, look.farShade));
            }
        }

        struct Bone
        {
            Vector2 from{};
            Vector2 to{};
            Vector2 restFrom{};
            Vector2 restTo{};
        };

        const Limb* findLimb(const Creature& creature, const Detail& detail, int depth)
        {
            CORE_ASSERT(depth >= -1 && depth <= 1);
            CORE_ASSERT(detail.limb.size() < 64);
            const Limb* pFound = nullptr;
            for (const Limb& limb : creature.getLimbs())
            {
                if (limb.name == detail.limb && (pFound == nullptr || limb.depth == depth))
                {
                    pFound = &limb;
                }
            }
            return pFound;
        }

        // The length of the body or a limb that a detail moves with, now and at rest
        [[nodiscard]] bool findBone(const Creature& creature, const Detail& detail, int depth, Bone& bone)
        {
            CORE_ASSERT(depth >= -1 && depth <= 1);
            if (detail.limb.empty())
            {
                const int count = creature.getSpineCount();
                const int to = std::clamp(detail.part < 0 ? count - 1 : detail.part, 1, std::max(count - 1, 1));
                if (count < 2)
                {
                    return false;
                }
                const Points& points = creature.getPoints();
                bone = { points.points[(std::size_t)to - 1].at, points.points[(std::size_t)to].at, creature.getRest(to - 1), creature.getRest(to) };
                return true;
            }
            const Limb* pLimb = findLimb(creature, detail, depth);
            if (pLimb == nullptr || pLimb->joints.size() < 2)
            {
                return false;
            }
            const int last = (int)pLimb->joints.size() - 1;
            const int to = std::clamp(detail.part < 0 ? last : detail.part + 1, 1, last);
            const bool isChain = pLimb->kind != LimbKind::LEG && pLimb->kind != LimbKind::ARM;
            const auto findRest = [&creature, pLimb, isChain](int joint) {
                if (isChain)
                {
                    return creature.getRest(joint == 0 ? pLimb->root : pLimb->first + joint - 1);
                }
                return creature.getRest(pLimb->root) + pLimb->hip + pLimb->rest[(std::size_t)joint];
            };
            bone = { pLimb->joints[(std::size_t)to - 1], pLimb->joints[(std::size_t)to], findRest(to - 1), findRest(to) };
            CORE_ASSERT(to >= 1 && to <= last);
            return true;
        }

        // Turned to lie along its axis
        void drawEllipse(Vector2 at, Vector2 axis, Vector2 radii, Color color)
        {
            CORE_ASSERT(engine::length(axis) > 0.99f && engine::length(axis) < 1.01f);
            constexpr int SIDES = 18;
            const Vector2 side = turnRight(axis);
            Vector2 last = at + side * radii.x;
            for (int i = 1; i <= SIDES; i++)
            {
                const float angle = 2.0f * std::numbers::pi_v<float> * (float)i / (float)SIDES;
                const Vector2 next = at + side * (std::cos(angle) * radii.x) + axis * (std::sin(angle) * radii.y);
                engine::drawTriangle(at, last, next, color);
                last = next;
            }
            CORE_ASSERT(radii.x >= 0.0f && radii.y >= 0.0f);
        }

        void drawShape(const Detail& detail, Vector2 at, Vector2 size, Vector2 axis, Color color, float grow)
        {
            CORE_ASSERT(size.x >= 0.0f && size.y >= 0.0f);
            CORE_ASSERT(grow >= 0.0f);
            const Vector2 side = turnRight(axis) * (size.x / 2.0f + grow);
            switch (detail.shape)
            {
            case creatures::DetailShape::BALL:
                drawEllipse(at, axis, { std::max(size.x / 2.0f, 0.4f) + grow, std::max(size.y / 2.0f, 0.4f) + grow }, color);
                break;
            case creatures::DetailShape::CONE:
                engine::drawTriangle(at - axis * (size.y / 2.0f + grow) + side, at - axis * (size.y / 2.0f + grow) - side, at + axis * (size.y / 2.0f + grow), color);
                break;
            case creatures::DetailShape::BOX:
                engine::drawTriangle(at - axis * (size.y / 2.0f + grow) + side, at - axis * (size.y / 2.0f + grow) - side, at + axis * (size.y / 2.0f + grow) + side, color);
                engine::drawTriangle(at + axis * (size.y / 2.0f + grow) + side, at - axis * (size.y / 2.0f + grow) - side, at + axis * (size.y / 2.0f + grow) - side, color);
                break;
            }
        }

        void drawDetail(const Creature& creature, const Look& look, const Squash& squash, const Detail& detail, engine::Vector3 place)
        {
            CORE_ASSERT(squash.scale != 0.0f);
            CORE_ASSERT(look.outline >= 0.0f);
            const int depth = creature.isSideways() ? 0 : place.x > 0.0f ? 1 : place.x < 0.0f ? -1 : 0;
            Bone bone;
            if (!findBone(creature, detail, depth, bone))
            {
                return;
            }
            const Vector2 restAlong = engine::normalize(bone.restTo - bone.restFrom);
            const Vector2 rest = creature.flatten(place) - bone.restTo;
            const float facing = (float)creature.getFacing();
            const Vector2 from = squash.apply(bone.from);
            const Vector2 to = squash.apply(bone.to);
            const Vector2 along = engine::normalize(to - from);
            const float flip = squash.scale < 0.0f ? -facing : facing;
            const Vector2 at = to + along * engine::dot(rest, restAlong) + turnRight(along) * (engine::dot(rest, turnRight(restAlong)) * flip);
            const engine::Vector3 axis3 = engine::rotate(engine::Vector3{ 0.0f, 1.0f, 0.0f }, engine::fromEuler(engine::toRadians(detail.turn.x), engine::toRadians(detail.turn.y), engine::toRadians(detail.turn.z)));
            Vector2 axis = creature.flatten(axis3);
            axis = engine::dot(axis, axis) > 1e-8f ? engine::normalize(axis) : Vector2{ 0.0f, -1.0f };
            axis = rotate({ axis.x * flip, axis.y }, findAngle({ restAlong.x * flip, restAlong.y }, along));
            const engine::Vector3 big = detail.size * creature.getScale();
            const Vector2 size = creature.isSideways() ? Vector2{ big.x, big.y } : Vector2{ big.z, big.y };
            const Color color = depth < 0 ? engine::brighten(detail.color, -look.farShade) : detail.color;
            if (std::min(size.x, size.y) > 3.0f)
            {
                drawShape(detail, at, size, axis, look.outlineColor, look.outline);
            }
            drawShape(detail, at, size, axis, color, 0.0f);
        }

        void drawDetails(const Creature& creature, const Look& look, const Squash& squash, int depth)
        {
            CORE_ASSERT(depth >= -1 && depth <= 1);
            CORE_ASSERT(squash.scale != 0.0f);
            const bool isFlipped = squash.scale < 0.0f;
            for (const Detail& detail : creature.getDesign().details)
            {
                for (int side = 0; side < (detail.isMirrored ? 2 : 1); side++)
                {
                    const engine::Vector3 place = side == 0 ? detail.place : creatures::mirror(detail.place);
                    const int own = creature.isSideways() ? 0 : place.x > 0.0f ? 1 : place.x < 0.0f ? -1 : 0;
                    if ((isFlipped ? -own : own) == depth)
                    {
                        drawDetail(creature, look, squash, detail, place);
                    }
                }
            }
        }

        void drawHolds(const Creature& creature)
        {
            CORE_ASSERT(creature.getSpineCount() > 0);
            CORE_ASSERT(!creature.getPoints().points.empty());
            drawPoints(creature.getPoints(), engine::fade(engine::YELLOW, 0.8f));
            for (const Limb& limb : creature.getLimbs())
            {
                if (limb.isHolding)
                {
                    engine::drawCircleLines(limb.hold.at, 2.5f, engine::RED);
                    engine::drawLine(limb.hold.at, limb.hold.at + limb.hold.out * 6.0f, 1.0f, engine::RED);
                }
            }
            const Vector2 middle = creature.getMiddle();
            engine::drawLine(middle, middle + creature.getUp() * creature.getHipHeight(), 1.0f, engine::SKYBLUE);
        }
    }

    void drawCreature(const Creature& creature, const Look& look)
    {
        CORE_ASSERT(look.outline >= 0.0f);
        Squash squash{ creature.getMiddle(), creature.getAlong(), 1.0f };
        const float turning = creature.getTurning();
        if (turning < 1.0f)
        {
            const float scale = -std::cos(std::numbers::pi_v<float> * turning);
            squash.scale = std::abs(scale) < 0.15f ? std::copysign(0.15f, scale) : scale;
        }
        CORE_ASSERT(std::abs(squash.scale) <= 1.0f);
        for (int depth = -1; depth <= 1; depth++)
        {
            drawLayer(creature, look, squash, depth, Pass::OUTLINE);
            drawLayer(creature, look, squash, depth, Pass::FILL);
            drawDetails(creature, look, squash, depth);
        }
        if (look.showPoints)
        {
            drawHolds(creature);
        }
    }

    void drawPoints(const Points& points, Color color)
    {
        CORE_ASSERT(points.points.size() <= points.points.capacity());
        for (const Link& link : points.links)
        {
            engine::drawLine(points.points[(std::size_t)link.a].at, points.points[(std::size_t)link.b].at, 0.5f, color);
        }
        for (const Point& point : points.points)
        {
            engine::drawCircleLines(point.at, std::max(point.radius, 0.5f), color);
        }
        CORE_ASSERT(color.a > 0);
    }
}
