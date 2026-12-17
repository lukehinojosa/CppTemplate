#pragma once

#include <algorithm>
#include <cmath>
#include <vector>

#include <creatures/Creature.h>
#include <creatures/Mover.h>
#include <engine/Picking.h>

// Boxes and balls for creatures to walk on in tests
struct CreatureWorld
{
    struct Box
    {
        engine::Vector3 low{};
        engine::Vector3 high{};
    };

    struct Ball
    {
        engine::Vector3 middle{};
        float radius = 1.0f;
    };

    // A box that can be turned, for slopes and rocks
    struct Block
    {
        engine::Vector3 middle{};
        engine::Vector3 half{};
        engine::Quaternion turn = engine::identity();
    };

    std::vector<Box> boxes;
    std::vector<Block> blocks;
    std::vector<Ball> balls;
    float grip = 1.0f; // Of all of it

    static engine::RayHit hitBox(const Box& box, engine::Vector3 from, engine::Vector3 to)
    {
        const float starts[3] = { from.x, from.y, from.z };
        const float ways[3] = { to.x - from.x, to.y - from.y, to.z - from.z };
        const float lows[3] = { box.low.x, box.low.y, box.low.z };
        const float highs[3] = { box.high.x, box.high.y, box.high.z };
        float first = -1.0f;
        float last = 1.0f;
        float normal[3] = {};
        for (int i = 0; i < 3; i++)
        {
            if (std::abs(ways[i]) < 1e-9f)
            {
                if (starts[i] < lows[i] || starts[i] > highs[i])
                {
                    return {};
                }
                continue;
            }
            const float a = ((ways[i] > 0.0f ? lows[i] : highs[i]) - starts[i]) / ways[i];
            const float b = ((ways[i] > 0.0f ? highs[i] : lows[i]) - starts[i]) / ways[i];
            if (a > first)
            {
                first = a;
                normal[0] = normal[1] = normal[2] = 0.0f;
                normal[i] = ways[i] > 0.0f ? -1.0f : 1.0f;
            }
            last = std::min(last, b);
        }
        if (first < 0.0f || first > last)
        {
            return {};
        }
        return { true, first * distance(from, to), engine::lerp(from, to, first), { normal[0], normal[1], normal[2] } };
    }

    static engine::RayHit hitBall(const Ball& ball, engine::Vector3 from, engine::Vector3 to)
    {
        const float size = distance(from, to);
        const engine::Vector3 way = (to - from) / std::max(size, 1e-9f);
        const engine::Vector3 away = from - ball.middle;
        const float along = dot(away, way);
        const float inside = along * along - dot(away, away) + ball.radius * ball.radius;
        const float far = inside > 0.0f ? -along - std::sqrt(inside) : -1.0f;
        if (far < 0.0f || far > size)
        {
            return {};
        }
        const engine::Vector3 point = from + way * far;
        return { true, far, point, normalize(point - ball.middle) };
    }

    engine::RayHit cast(engine::Vector3 from, engine::Vector3 to) const
    {
        engine::RayHit best;
        const auto keep = [&best](const engine::RayHit& hit)
        {
            if (hit.isHit && (!best.isHit || hit.distance < best.distance))
            {
                best = hit;
            }
        };
        for (const Box& box : boxes)
        {
            keep(hitBox(box, from, to));
        }
        for (const Ball& ball : balls)
        {
            keep(hitBall(ball, from, to));
        }
        for (const Block& block : blocks)
        {
            const engine::Quaternion back = inverse(block.turn);
            engine::RayHit hit = hitBox({ -block.half, block.half }, rotate(from - block.middle, back), rotate(to - block.middle, back));
            hit.point = block.middle + rotate(hit.point, block.turn);
            hit.normal = rotate(hit.normal, block.turn);
            keep(hit);
        }
        best.grip = grip;
        return best;
    }

    static float findDepthIn(const Block& block, engine::Vector3 place)
    {
        const engine::Vector3 local = rotate(place - block.middle, inverse(block.turn));
        const engine::Vector3 past = { std::abs(local.x) - block.half.x, std::abs(local.y) - block.half.y, std::abs(local.z) - block.half.z };
        const engine::Vector3 outside = { std::max(past.x, 0.0f), std::max(past.y, 0.0f), std::max(past.z, 0.0f) };
        return -length(outside) - std::min(std::max({ past.x, past.y, past.z }), 0.0f);
    }

    // How far inside something a place is, or less than 0 for how far it is from anything
    float findDepth(engine::Vector3 place) const
    {
        float deepest = -1.0e9f;
        for (const Box& box : boxes)
        {
            deepest = std::max(deepest, findDepthIn({ (box.low + box.high) * 0.5f, (box.high - box.low) * 0.5f, engine::identity() }, place));
        }
        for (const Block& block : blocks)
        {
            deepest = std::max(deepest, findDepthIn(block, place));
        }
        return deepest;
    }

    creatures::FindGround getFinder() const
    {
        return [this](engine::Vector3 from, engine::Vector3 to) { return cast(from, to); };
    }
};

inline CreatureWorld makeFlatWorld()
{
    CreatureWorld world;
    world.boxes.push_back({ { -1000.0f, -10.0f, -1000.0f }, { 1000.0f, 0.0f, 1000.0f } });
    return world;
}

// What its feet do over a walk, with lengths as shares of how high its hips are
struct FootReport
{
    float slid = 0.0f; // The most that a foot on the ground moved in a frame
    float sank = 0.0f;
    float missed = 0.0f; // How often the leg didn't get to where its foot is
    float down = 0.0f; // The share of the time feet were on the ground
    float noneDown = 0.0f;
    float jolt = 0.0f; // The most the body moved in a frame, besides walking along
    int footfalls = 0;
};

class CreatureWalker
{
public:
    CreatureWalker(const creatures::Design& design, const CreatureWorld& world)
        : creature(design), mover(design), mpWorld(&world), mFinder(world.getFinder()), mHeight(design.getHipHeight())
    {
    }

    float getUnit() const { return std::sqrt(mHeight * 9.81f); }

    void step(engine::Vector3 wanted, engine::Vector3 up = { 0.0f, 1.0f, 0.0f }, float dt = 1.0f / 60.0f)
    {
        mover.update(wanted, up, mFinder, dt);
        creature.update(mover.getMotion(), mFinder, dt);
    }

    // Goes on from wherever it is, and reports on that bit only
    FootReport walk(engine::Vector3 wanted, float seconds, engine::Vector3 up = { 0.0f, 1.0f, 0.0f }, float dt = 1.0f / 60.0f)
    {
        FootReport report;
        const std::size_t feet = creature.getFeet().size();
        std::vector<engine::Vector3> before(feet);
        std::vector<bool> wasDown(feet, false);
        const int steps = (int)(seconds / dt);
        int downs = 0;
        int misses = 0;
        int empty = 0;
        for (int i = 0; i < steps; i++)
        {
            const engine::Vector3 bodyBefore = creature.getPlaces()[0].position;
            step(wanted, up, dt);
            report.jolt = i > 0 ? std::max(report.jolt, distance(creature.getPlaces()[0].position, bodyBefore) / mHeight) : 0.0f;
            report.footfalls += (int)creature.getFootfalls().size();
            int downNow = 0;
            for (std::size_t f = 0; f < feet; f++)
            {
                const creatures::Creature::Foot& foot = creature.getFeet()[f];
                const engine::Vector3 place = foot.place.position + foot.slip.now;
                const engine::Vector3 above = foot.place.getUp() * mHeight;
                const engine::RayHit ground = mpWorld->cast(place + above, place - above);
                report.sank = ground.isHit ? std::max(report.sank, dot(ground.point - place, foot.place.getUp()) / mHeight) : report.sank;
                if (!foot.isUp && wasDown[f])
                {
                    report.slid = std::max(report.slid, distance(place, before[f]) / mHeight);
                }
                if (!foot.isUp && foot.heel < 0.01f)
                {
                    misses += distance(creature.getTip(foot.limb), place + foot.place.getUp() * foot.ankle) > mHeight * 0.06f ? 1 : 0;
                }
                downNow += foot.isUp ? 0 : 1;
                wasDown[f] = !foot.isUp;
                before[f] = place;
            }
            downs += downNow;
            empty += downNow == 0 ? 1 : 0;
        }
        const float looks = (float)std::max<std::size_t>(feet, 1) * (float)std::max(steps, 1);
        report.down = (float)downs / looks;
        report.missed = (float)misses / looks;
        report.noneDown = (float)empty / (float)std::max(steps, 1);
        return report;
    }

    creatures::Creature creature;
    creatures::Mover mover;

private:
    const CreatureWorld* mpWorld;
    creatures::FindGround mFinder;
    float mHeight;
};
