#include "engine/Mesh.h"

#include <array>
#include <cmath>
#include <map>
#include <numbers>
#include <span>
#include <utility>
#include <vector>

#include "RaylibResources.h"
#include "core/Assert.h"

// The round shapes. raylib's own cones and cylinders have many more corners than their looks need, and its spheres share
// none between triangles, which is slow when a game draws thousands.
namespace engine
{
    namespace
    {
        constexpr std::size_t MOST_CORNERS = 65536; // That 16-bit indices can tell apart

        // Where raylib's begin, so that textures stay where they were
        constexpr float CONE_START = std::numbers::pi_v<float>;
        constexpr float CYLINDER_START = -std::numbers::pi_v<float> * 0.5f;

        // A cone's tip faces every way at once. Giving it almost no say lets its sides blend smoothly all the way up.
        constexpr float TIP_SAY = 0.01f;

        struct Ring
        {
            float radius = 0.0f;
            float height = 0.0f;
            float along = 0.0f; // Of the texture
            float say = 1.0f; // How much its normals count next to those of other rings
        };

        // Around the upright axis
        Vector3 pointAround(float start, float turn, float radius, float height)
        {
            CORE_ASSERT(std::isfinite(radius) && std::isfinite(height));
            const float angle = start + turn * 2.0f * std::numbers::pi_v<float>;
            return { std::cos(angle) * radius, height, std::sin(angle) * radius };
        }

        void addTriangle(MeshData& data, std::size_t a, std::size_t b, std::size_t c)
        {
            CORE_ASSERT(a < data.positions.size() && b < data.positions.size() && c < data.positions.size());
            CORE_ASSERT(data.positions.size() <= MOST_CORNERS);
            data.indices.insert(data.indices.end(), { (unsigned short)a, (unsigned short)b, (unsigned short)c });
        }

        // The slope is how far its normals point outwards, then up. The last ring's corners come last.
        void addSide(MeshData& data, std::span<const Ring> rings, Vector2 slope, float start, int sides)
        {
            CORE_ASSERT(!rings.empty());
            CORE_ASSERT(sides >= 3);
            const std::size_t width = (std::size_t)sides + 1; // The first corner twice, as the texture starts and ends there
            for (const Ring& ring : rings)
            {
                for (std::size_t i = 0; i < width; i++)
                {
                    const float turn = (float)i / (float)sides;
                    data.positions.push_back(pointAround(start, turn, ring.radius, ring.height));
                    data.normals.push_back(normalize(pointAround(start, turn, slope.x, slope.y)) * ring.say);
                    data.texturePlaces.push_back({ ring.along, turn });
                }
            }
            for (std::size_t i = data.positions.size() - width * rings.size(); i + width < data.positions.size(); i += width)
            {
                for (std::size_t corner = i; corner < i + (std::size_t)sides; corner++)
                {
                    addTriangle(data, corner, corner + width, corner + 1);
                    addTriangle(data, corner + 1, corner + width, corner + width + 1);
                }
            }
        }

        // On top of the ring that was added last
        void addTip(MeshData& data, float height, int sides)
        {
            CORE_ASSERT(data.positions.size() > (std::size_t)sides);
            CORE_ASSERT(height > 0.0f);
            const std::size_t ring = data.positions.size() - (std::size_t)sides - 1;
            for (std::size_t i = 0; i < (std::size_t)sides; i++)
            {
                data.positions.push_back({ 0.0f, height, 0.0f });
                data.normals.push_back({ 0.0f, TIP_SAY, 0.0f });
                data.texturePlaces.push_back({ 1.0f, ((float)i + 0.5f) / (float)sides });
                addTriangle(data, ring + i, data.positions.size() - 1, ring + i + 1);
            }
        }

        // A flat end facing up or down, all in one place of the texture
        void addEnd(MeshData& data, const Ring& ring, bool isUp, float start, int sides)
        {
            CORE_ASSERT(ring.radius > 0.0f);
            CORE_ASSERT(sides >= 3);
            const std::size_t first = data.positions.size();
            for (std::size_t i = 0; i < (std::size_t)sides; i++)
            {
                data.positions.push_back(pointAround(start, (float)i / (float)sides, ring.radius, ring.height));
                data.normals.push_back({ 0.0f, isUp ? 1.0f : -1.0f, 0.0f });
                data.texturePlaces.push_back({ ring.along, ring.along });
            }
            for (std::size_t i = first + 1; i + 1 < data.positions.size(); i++)
            {
                addTriangle(data, first, isUp ? i + 1 : i, isUp ? i : i + 1);
            }
        }

        // The same shape, with corners that are alike made into one
        MeshData shareCorners(const ::Mesh& mesh)
        {
            MeshData data;
            if (!CORE_ASSERT(mesh.indices == nullptr && mesh.vertices != nullptr) ||
                !CORE_ASSERT(mesh.normals != nullptr && mesh.texcoords != nullptr))
            {
                return data;
            }
            std::map<std::array<float, 8>, std::size_t> places;
            for (std::size_t i = 0; i < (std::size_t)mesh.vertexCount; i++)
            {
                const Vector3 position = { mesh.vertices[i * 3], mesh.vertices[i * 3 + 1], mesh.vertices[i * 3 + 2] };
                const Vector3 normal = { mesh.normals[i * 3], mesh.normals[i * 3 + 1], mesh.normals[i * 3 + 2] };
                const Vector2 place = { mesh.texcoords[i * 2], mesh.texcoords[i * 2 + 1] };
                const std::array<float, 8> corner = { position.x, position.y, position.z, normal.x, normal.y, normal.z, place.x, place.y };
                const std::size_t next = data.positions.size();
                const std::size_t index = places.try_emplace(corner, next).first->second;
                if (index == next)
                {
                    data.positions.push_back(position);
                    data.normals.push_back(normal);
                    data.texturePlaces.push_back(place);
                }
                data.indices.push_back((unsigned short)index);
            }
            return data;
        }
    }

    Mesh Mesh::makeSphere(float radius, int rings, int sides)
    {
        CORE_ASSERT(IsWindowReady());
        CORE_ASSERT(rings >= 3 && sides >= 3);
        const ::Mesh whole = GenMeshSphere(radius, rings, sides);
        MeshData data = shareCorners(whole);
        if (data.positions.empty() || data.positions.size() > MOST_CORNERS)
        {
            return Mesh(std::make_unique<Data>(whole));
        }
        freeMesh(whole);
        return Mesh(data);
    }

    Mesh Mesh::makeCylinder(float radius, float height, int sides)
    {
        CORE_ASSERT(radius > 0.0f && height > 0.0f);
        if (!CORE_ASSERT(sides >= 3) || !CORE_ASSERT((std::size_t)sides <= MOST_CORNERS / 5))
        {
            return {};
        }
        MeshData data;
        const std::array<Ring, 2> rings = { { { radius, 0.0f, 0.0f }, { radius, height, 1.0f } } };
        addSide(data, rings, { 1.0f, 0.0f }, CYLINDER_START, sides);
        addEnd(data, { radius, height, 0.0f }, true, CYLINDER_START, sides);
        addEnd(data, { radius, 0.0f, 0.95f }, false, CYLINDER_START, sides);
        return Mesh(data);
    }

    Mesh Mesh::makeCone(float radius, float height, int sides, int rings)
    {
        CORE_ASSERT(radius > 0.0f && height > 0.0f);
        if (!CORE_ASSERT(sides >= 3 && rings >= 1) || !CORE_ASSERT(((std::size_t)rings + 3) * ((std::size_t)sides + 1) <= MOST_CORNERS))
        {
            return {};
        }
        std::vector<Ring> all;
        for (int i = 0; i < rings; i++)
        {
            const float along = (float)i / (float)rings;
            all.push_back({ radius * (1.0f - along), height * along, along, 1.0f - along });
        }
        MeshData data;
        addSide(data, all, { height, radius }, CONE_START, sides);
        addTip(data, height, sides);
        addEnd(data, { radius, 0.0f, 0.95f }, false, CONE_START, sides);
        return Mesh(data);
    }
}
