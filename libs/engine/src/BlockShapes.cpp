#include "engine/BlockShapes.h"

#include <algorithm>
#include <array>
#include <cmath>

#include <core/Assert.h>

namespace engine
{
    namespace
    {
        constexpr int MOST_STEPS = 100;

        // Seen from outside its corners go round against the clock
        void addFace(MeshData& data, const std::array<Vector3, 4>& corners)
        {
            const Vector3 normal = normalize(cross(corners[1] - corners[0], corners[2] - corners[0]));
            const unsigned short first = (unsigned short)data.positions.size();
            constexpr std::array<Vector2, 4> SPOTS = { { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } } };
            CORE_ASSERT(length(normal) > 0.5f);
            for (std::size_t i = 0; i < corners.size(); i++)
            {
                data.positions.push_back(corners[i]);
                data.normals.push_back(normal);
                data.texturePlaces.push_back(SPOTS[i]);
            }
            for (const int corner : { 0, 1, 2, 0, 2, 3 })
            {
                data.indices.push_back((unsigned short)(first + corner));
            }
            CORE_ASSERT(data.positions.size() == data.normals.size());
        }
    }

    MeshData makeRamp()
    {
        constexpr float H = 0.5f;
        MeshData data;
        addFace(data, { { { -H, -H, H }, { H, -H, H }, { H, H, -H }, { -H, H, -H } } });
        addFace(data, { { { H, -H, -H }, { -H, -H, -H }, { -H, H, -H }, { H, H, -H } } });
        addFace(data, { { { -H, -H, -H }, { H, -H, -H }, { H, -H, H }, { -H, -H, H } } });
        for (const float side : { -H, H }) // Triangles
        {
            const unsigned short first = (unsigned short)data.positions.size();
            for (const Vector3 corner : { Vector3{ side, -H, H }, Vector3{ side, -H, -H }, Vector3{ side, H, -H } })
            {
                data.positions.push_back(corner);
                data.normals.push_back({ side > 0.0f ? 1.0f : -1.0f, 0.0f, 0.0f });
                data.texturePlaces.push_back({ corner.z + H, corner.y + H });
            }
            const bool isRight = side > 0.0f;
            for (const int corner : { 0, isRight ? 1 : 2, isRight ? 2 : 1 })
            {
                data.indices.push_back((unsigned short)(first + corner));
            }
        }
        CORE_ASSERT(data.indices.size() == 24);
        CORE_ASSERT(data.positions.size() == 18);
        return data;
    }

    MeshData makeStairs(int steps)
    {
        constexpr float H = 0.5f;
        const int count = std::clamp(steps, 1, MOST_STEPS);
        const float each = 1.0f / (float)count;
        MeshData data;
        CORE_ASSERT(steps >= 1);
        for (int i = 0; i < count; i++)
        {
            const float low = -H + (float)i * each;
            const float high = low + each;
            const float front = H - (float)i * each;
            const float back = front - each;
            addFace(data, { { { -H, low, front }, { H, low, front }, { H, high, front }, { -H, high, front } } });
            addFace(data, { { { -H, high, front }, { H, high, front }, { H, high, back }, { -H, high, back } } });
            addFace(data, { { { H, -H, front }, { H, -H, back }, { H, high, back }, { H, high, front } } });
            addFace(data, { { { -H, -H, back }, { -H, -H, front }, { -H, high, front }, { -H, high, back } } });
        }
        addFace(data, { { { H, -H, -H }, { -H, -H, -H }, { -H, H, -H }, { H, H, -H } } });
        addFace(data, { { { -H, -H, -H }, { H, -H, -H }, { H, -H, H }, { -H, -H, H } } });
        CORE_ASSERT(data.indices.size() == (std::size_t)(count * 4 + 2) * 6);
        return data;
    }

    int countStairs(float height)
    {
        constexpr float EACH = 0.2f; // Metres
        CORE_ASSERT(std::isfinite(height));
        return std::clamp((int)std::ceil(std::abs(height) / EACH - 0.01f), 1, MOST_STEPS);
    }
}
