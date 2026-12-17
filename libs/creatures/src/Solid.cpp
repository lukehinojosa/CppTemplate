#include "creatures/Solid.h"

#include <array>
#include <cmath>

#include "core/Assert.h"
#include "creatures/Frame.h"

using engine::RayHit;
using engine::Vector3;

namespace creatures
{
    namespace
    {
        constexpr float CORNER = 0.57735f;
        constexpr float FARTHEST = 4.0f; // Times its radius that it feels for
        constexpr float SURE = 0.6f; // The share of that there's bound to be, as something could be between two of the ways
        constexpr int TRUSTED = 8; // Looks before it checks again, as things move
        constexpr int WAYS_EACH_TIME = 7;
        constexpr int REMEMBERED = 24;
        constexpr float GOLDEN_TURN = 2.399963f;

        constexpr std::array<Vector3, 14> WAYS = { { { 1.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, -1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, -1.0f },
            { CORNER, CORNER, CORNER }, { -CORNER, CORNER, CORNER }, { CORNER, -CORNER, CORNER }, { CORNER, CORNER, -CORNER },
            { -CORNER, -CORNER, CORNER }, { -CORNER, CORNER, -CORNER }, { CORNER, -CORNER, -CORNER }, { -CORNER, -CORNER, -CORNER } } };
    }

    bool Feeler::findTouch(const FindGround& findGround, Vector3 core, Vector3 middle, float radius, Touch& touch)
    {
        CORE_ASSERT(radius > 0.0f);
        CORE_ASSERT(std::isfinite(dot(core, middle)));
        touch = {};
        mRoom -= distance(middle, mPlace);
        mPlace = middle;
        mAge++;
        if (mRoom > radius && mAge < TRUSTED)
        {
            return false;
        }
        mAge = 0;
        const float reach = radius * FARTHEST;
        mRoom = reach * SURE;
        const RayHit between = findGround(core, middle);
        if (between.isHit && dot(between.normal, core - middle) > 0.0f)
        {
            touch = { between.normal, radius + dot(between.point - middle, between.normal) };
            mRoom = 0.0f;
            return true;
        }
        for (const Vector3 way : WAYS)
        {
            const RayHit hit = findGround(middle, middle + way * reach);
            const float off = dot(middle - hit.point, hit.normal);
            mRoom = hit.isHit ? std::min(mRoom, distance(middle, hit.point) * SURE) : mRoom;
            if (!hit.isHit || off < 0.0f || radius - off <= touch.depth)
            {
                continue;
            }
            // The surface may stop short of being right beside it, and then its edge is what counts
            const RayHit straight = findGround(middle, middle - hit.normal * (off + radius * 0.05f));
            const float apart = distance(middle, hit.point);
            if (straight.isHit)
            {
                touch = { hit.normal, radius - off };
            }
            else if (radius - apart > touch.depth && apart > 1e-5f)
            {
                touch = { (middle - hit.point) / apart, radius - apart };
            }
        }
        return touch.depth > 0.0f;
    }

    bool Whiskers::update(const FindGround& findGround, Vector3 core, Vector3 up, float reach)
    {
        CORE_ASSERT(reach > 0.0f);
        CORE_ASSERT(length(up) > 0.5f);
        const Frame frame = makeFrame(core, up, std::abs(up.y) < 0.9f ? Vector3{ 0.0f, 1.0f, 0.0f } : Vector3{ 0.0f, 0.0f, 1.0f });
        mLeft = std::max(mLeft - 1, 0);
        for (int i = 0; i < WAYS_EACH_TIME; i++)
        {
            const float round = (float)(mCount % 1000) * GOLDEN_TURN;
            const float height = (float)(mCount % 5) * 0.3f - 0.2f;
            const Vector3 way = normalize(Vector3{ std::cos(round), height, std::sin(round) });
            mLeft = findGround(core, frame.toWorld(way * reach)).isHit ? REMEMBERED : mLeft;
            mCount++;
        }
        mLeft = findGround(core, core + up * reach).isHit ? REMEMBERED : mLeft;
        return mLeft > 0;
    }
}
