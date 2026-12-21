#include "engine/Capsules.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <numeric>
#include <optional>

#include "core/Assert.h"
#include "engine/Animator.h"
#include "engine/Model.h"

namespace engine
{
    namespace
    {
        constexpr std::size_t FEWEST_CORNERS = 12;
        constexpr int AXIS_STEPS = 32;

        Vector3 findMiddle(std::span<const Vector3> points)
        {
            CORE_ASSERT(!points.empty());
            Vector3 sum{};
            for (const Vector3& point : points)
            {
                sum = sum + point;
            }
            return sum * (1.0f / (float)points.size());
        }

        // The way the points spread out furthest, from how they spread about their middle
        Vector3 findLongest(std::span<const Vector3> points, Vector3 middle)
        {
            float xx = 0.0f;
            float xy = 0.0f;
            float xz = 0.0f;
            float yy = 0.0f;
            float yz = 0.0f;
            float zz = 0.0f;
            for (const Vector3& point : points)
            {
                const Vector3 d = point - middle;
                xx += d.x * d.x;
                xy += d.x * d.y;
                xz += d.x * d.z;
                yy += d.y * d.y;
                yz += d.y * d.z;
                zz += d.z * d.z;
            }
            Vector3 way = xx >= yy && xx >= zz ? Vector3{ 1.0f, 0.1f, 0.1f } : (yy >= zz ? Vector3{ 0.1f, 1.0f, 0.1f } : Vector3{ 0.1f, 0.1f, 1.0f });
            for (int i = 0; i < AXIS_STEPS; i++)
            {
                const Vector3 next = { xx * way.x + xy * way.y + xz * way.z, xy * way.x + yy * way.y + yz * way.z, xz * way.x + yz * way.y + zz * way.z };
                const float size = length(next);
                if (size <= 1e-12f)
                {
                    break;
                }
                way = next * (1.0f / size);
            }
            CORE_ASSERT(std::abs(length(way) - 1.0f) < 0.01f);
            return way;
        }

        float atShare(std::vector<float>& values, float share)
        {
            CORE_ASSERT(!values.empty() && share >= 0.0f && share <= 1.0f);
            const std::size_t place = std::min((std::size_t)(share * (float)values.size()), values.size() - 1);
            std::nth_element(values.begin(), values.begin() + (std::ptrdiff_t)place, values.end());
            return values[place];
        }

        // Long enough for most of the points and as thick as half of them are from its middle, which a limb's skin is
        std::optional<Capsule> fitCapsule(std::span<const Vector3> points)
        {
            if (points.size() < FEWEST_CORNERS)
            {
                return std::nullopt;
            }
            const Vector3 middle = findMiddle(points);
            const Vector3 way = findLongest(points, middle);
            std::vector<float> along;
            std::vector<float> out;
            along.reserve(points.size());
            out.reserve(points.size());
            for (const Vector3& point : points)
            {
                const Vector3 d = point - middle;
                const float t = dot(d, way);
                along.push_back(t);
                out.push_back(length(d - way * t));
            }
            const float low = atShare(along, 0.03f);
            const float high = atShare(along, 0.97f);
            const float radius = atShare(out, 0.5f);
            if (radius <= 0.0f || !CORE_ASSERT(high >= low))
            {
                return std::nullopt;
            }
            const float centre = (low + high) * 0.5f;
            const float half = std::max((high - low) * 0.5f - radius, 0.0f);
            return Capsule{ middle + way * (centre - half), middle + way * (centre + half), radius };
        }

        Vector3 lowest(Vector3 a, Vector3 b)
        {
            return { std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z) };
        }

        Vector3 highest(Vector3 a, Vector3 b)
        {
            return { std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z) };
        }

        float getScale(const Matrix& matrix)
        {
            return length(Vector3{ matrix.m0, matrix.m1, matrix.m2 });
        }

        // How far from its middle a capsule still hides a hundredth or more of the light from all around
        float findReach(const Capsule& capsule)
        {
            CORE_ASSERT(capsule.radius >= 0.0f);
            const float span = length(capsule.to - capsule.from);
            const float reach = std::sqrt(100.0f * capsule.radius * (0.64f * span + capsule.radius));
            CORE_ASSERT(reach >= 0.0f);
            return reach + span * 0.5f;
        }
    }

    std::vector<BoneCapsule> fitBoneCapsules(std::span<const Vector3> corners, std::span<const int> bones, int boneCount)
    {
        CORE_ASSERT(corners.size() == bones.size());
        CORE_ASSERT(boneCount >= 0);
        std::vector<std::vector<Vector3>> byBone((std::size_t)std::max(boneCount, 0));
        for (std::size_t i = 0; i < corners.size(); i++)
        {
            if (bones[i] >= 0 && bones[i] < boneCount)
            {
                byBone[(std::size_t)bones[i]].push_back(corners[i]);
            }
        }
        std::vector<BoneCapsule> fitted;
        for (std::size_t bone = 0; bone < byBone.size(); bone++)
        {
            const std::optional<Capsule> shape = fitCapsule(byBone[bone]);
            if (shape.has_value())
            {
                fitted.push_back({ (int)bone, *shape });
            }
        }
        return fitted;
    }

    void Capsules::clear()
    {
        mParts.clear();
        mBodies.clear();
        CORE_ASSERT(isEmpty());
    }

    void Capsules::add(std::span<const Capsule> body)
    {
        if (body.empty())
        {
            return;
        }
        Vector3 low = body[0].from;
        Vector3 high = body[0].from;
        for (const Capsule& part : body)
        {
            CORE_ASSERT(part.radius >= 0.0f);
            const Vector3 round = { part.radius, part.radius, part.radius };
            low = lowest(low, lowest(part.from, part.to) - round);
            high = highest(high, highest(part.from, part.to) + round);
        }
        Body added;
        added.first = mParts.size();
        added.count = body.size();
        added.middle = (low + high) * 0.5f;
        added.size = length(high - low) * 0.5f;
        mBodies.push_back(added);
        mParts.insert(mParts.end(), body.begin(), body.end());
        CORE_ASSERT(added.first + added.count == mParts.size());
    }

    void Capsules::add(const Model& model, const Animator& animator, const Matrix& place)
    {
        CORE_ASSERT(model.isLoaded());
        const std::span<const Matrix> moves = animator.getMoves();
        const float scale = getScale(place);
        mScratch.clear();
        for (const BoneCapsule& part : model.getCapsules())
        {
            if (part.bone < 0 || (std::size_t)part.bone >= moves.size())
            {
                continue;
            }
            const Matrix whole = moves[(std::size_t)part.bone] * place;
            const Capsule moved = { transform(part.shape.from, whole), transform(part.shape.to, whole), part.shape.radius * scale };
            if (moved.radius * 2.0f >= SMALLEST)
            {
                mScratch.push_back(moved);
            }
        }
        add(mScratch);
    }

    void Capsules::upload(Shader& shader, Vector3 eye) const
    {
        CORE_ASSERT(shader.isLoaded());
        std::vector<std::size_t> order(mBodies.size());
        std::iota(order.begin(), order.end(), (std::size_t)0);
        const auto isNearer = [this, eye](std::size_t a, std::size_t b)
        {
            return length(mBodies[a].middle - eye) - mBodies[a].size < length(mBodies[b].middle - eye) - mBodies[b].size;
        };
        std::sort(order.begin(), order.end(), isNearer);
        std::array<Vector4, MOST> froms{};
        std::array<Vector4, MOST> tos{};
        std::array<Vector4, MOST_BODIES> bodies{};
        std::array<Vector4, MOST_BODIES> ranges{};
        std::size_t parts = 0;
        std::size_t count = 0;
        for (std::size_t index : order)
        {
            const Body& body = mBodies[index];
            if (count == (std::size_t)MOST_BODIES || parts + body.count > (std::size_t)MOST)
            {
                break;
            }
            float bodyReach = 0.0f;
            for (std::size_t i = 0; i < body.count; i++)
            {
                const Capsule& part = mParts[body.first + i];
                const float reach = findReach(part);
                froms[parts + i] = { part.from.x, part.from.y, part.from.z, part.radius };
                tos[parts + i] = { part.to.x, part.to.y, part.to.z, reach };
                bodyReach = std::max(bodyReach, length((part.from + part.to) * 0.5f - body.middle) + reach);
            }
            bodies[count] = { body.middle.x, body.middle.y, body.middle.z, bodyReach };
            ranges[count] = { (float)parts, (float)body.count, body.size, 0.0f };
            parts += body.count;
            count++;
        }
        CORE_ASSERT(parts <= (std::size_t)MOST && count <= (std::size_t)MOST_BODIES);
        shader.set("capsuleCount", (int)count);
        if (count == 0)
        {
            return;
        }
        shader.set("capsuleFrom", std::span<const Vector4>(froms.data(), parts));
        shader.set("capsuleTo", std::span<const Vector4>(tos.data(), parts));
        shader.set("capsuleBodies", std::span<const Vector4>(bodies.data(), count));
        shader.set("capsuleParts", std::span<const Vector4>(ranges.data(), count));
    }
}
