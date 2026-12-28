#include "RayScene.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>

#include <rlgl.h>

#include "RaylibResources.h"
#include "core/Assert.h"
#include "engine/Light.h"
#include "engine/Lighting.h"
#include "engine/Wind.h"

namespace engine
{
    namespace
    {
        constexpr std::uint64_t HASH_START = 14695981039346656037u;
        constexpr std::uint64_t HASH_STEP = 1099511628211u;
        constexpr std::size_t BONES_PER_CORNER = 4;

        // Where a corner goes, with each bone moving it as much as it holds it
        Vector3 bend(Vector3 corner, std::span<const Matrix> moves, std::span<const unsigned char, BONES_PER_CORNER> bones, std::span<const float, BONES_PER_CORNER> weights)
        {
            const float held = weights[0] + weights[1] + weights[2] + weights[3];
            CORE_ASSERT(std::isfinite(held));
            Vector3 bent = corner * (1.0f - held);
            for (std::size_t i = 0; i < BONES_PER_CORNER; i++)
            {
                if (weights[i] > 0.0f && CORE_ASSERT(bones[i] < moves.size()))
                {
                    bent += transform(corner, moves[bones[i]]) * weights[i];
                }
            }
            return bent;
        }
    }

    void RayScene::begin()
    {
        CORE_ASSERT(graphics::hasRays());
        start();
        mSolids.clear();
        mHash = HASH_START;
        std::for_each(mBent.begin(), mBent.end(), [](Bent& bent) { bent.isUsed = false; });
    }

    void RayScene::end()
    {
        stop();
        std::erase_if(mBent, [](const Bent& bent)
        {
            if (!bent.isUsed)
            {
                freeBent(bent);
            }
            return !bent.isUsed;
        });
        graphics::setRayScene(mSolids);
        CORE_ASSERT(getCurrent() == nullptr);
    }

    void RayScene::unload()
    {
        CORE_ASSERT(getCurrent() == nullptr);
        std::for_each(mBent.begin(), mBent.end(), freeBent);
        mBent.clear();
        mSolids.clear();
        graphics::setRayScene({});
    }

    void RayScene::mixIn(std::span<const float> values)
    {
        CORE_ASSERT(!values.empty());
        for (const float value : values)
        {
            mHash = (mHash ^ std::bit_cast<std::uint32_t>(value)) * HASH_STEP;
        }
    }

    void RayScene::addShape(unsigned int shape, const Matrix& local, Color color, const TextureHandle& picture, const Surface& surface, bool isRestless)
    {
        if (shape == 0)
        {
            return;
        }
        const Matrix place = local * rlGetMatrixTransform();
        graphics::RaySolid solid;
        solid.shape = shape;
        solid.place = { place.m0, place.m4, place.m8, place.m12, place.m1, place.m5, place.m9, place.m13, place.m2, place.m6, place.m10, place.m14 };
        solid.marks = (surface.hasBakedLight ? IS_BAKED : 0) | (surface.isLamp ? IS_LAMP : 0) | (isRestless ? IS_RESTLESS : 0);
        solid.groups = surface.isLamp ? CASTS_NONE : CASTS_SHADOWS;
        solid.hasHoles = surface.cutout > 0.0f;
        const unsigned int plain = rlGetTextureIdDefault();
        solid.textures = { picture.id != plain ? picture.id : 0, surface.roughnessMap.id, surface.metalnessMap.id, surface.glowMap.id, surface.bumpMap.id };
        solid.color = { (float)color.r / 255.0f, (float)color.g / 255.0f, (float)color.b / 255.0f, (float)color.a / 255.0f };
        solid.numbers = { surface.metalness, surface.roughness, surface.bumpiness, surface.cutout };
        const Vector3 glow = toLight(surface.glow, surface.glowStrength);
        solid.glow = { glow.x, glow.y, glow.z, 0.0f };
        CORE_ASSERT(surface.roughness >= 0.0f);
        CORE_ASSERT(surface.glowStrength >= 0.0f);
        mixIn(solid.place);
        mixIn(solid.color);
        mixIn(solid.numbers);
        mixIn(solid.glow);
        mHash = (mHash ^ shape) * HASH_STEP;
        mSolids.push_back(solid);
    }

    void RayScene::add(const ::Mesh& mesh, const Matrix& place, Color color, const TextureHandle& picture, const Surface& surface)
    {
        CORE_ASSERT(getCurrent() == this);
        CORE_ASSERT(mesh.vaoId != 0);
        const int indices = mesh.indices != nullptr ? mesh.triangleCount * 3 : 0;
        addShape(graphics::findRayShape(mesh.vaoId, mesh.vertexCount, indices, false), place, color, picture, surface);
    }

    void RayScene::addGround(Terrain&, const ::Mesh& mesh, const Lighting& lighting, Color color)
    {
        CORE_ASSERT(lighting.isCasting());
        CORE_ASSERT(mesh.vaoId != 0);
        add(mesh, makeIdentity(), color, {}, { .roughness = 0.9f });
    }

    void RayScene::addCopies(const GatheredCopies& given)
    {
        const Mesh& source = given.mesh;
        const std::span<const InstancedMesh::Copy> copies = given.copies;
        const Surface& surface = given.surface;
        const Wind* pWind = given.pWind;
        CORE_ASSERT(getCurrent() == this);
        CORE_ASSERT(source.isLoaded());
        const ::Mesh& mesh = source.getData()->mesh;
        const bool isSwaying = pWind != nullptr && surface.sway > 0.0f;
        const float top = isSwaying ? source.getBox().highest.y : 0.0f;
        CORE_ASSERT(mesh.vaoId != 0);
        const int indices = mesh.indices != nullptr ? mesh.triangleCount * 3 : 0;
        const unsigned int shape = graphics::findRayShape(mesh.vaoId, mesh.vertexCount, indices, false);
        const Matrix toWorld = rlGetMatrixTransform();
        const Vector3 moved = { toWorld.m12, toWorld.m13, toWorld.m14 };
        for (const InstancedMesh::Copy& copy : copies)
        {
            addShape(shape, isSwaying ? pWind->lean(copy.transform, top, surface.sway, moved) : copy.transform, copy.color, {}, surface, isSwaying);
        }
    }

    void RayScene::freeBent(const Bent& bent)
    {
        CORE_ASSERT(bent.vertexArray != 0);
        rlUnloadVertexArray(bent.vertexArray); // Along with its shape
        rlUnloadVertexBuffer(bent.places);
        rlUnloadVertexBuffer(bent.normals);
    }

    // Its corners' places and normals are its own, and the rest is the mesh's
    void RayScene::makeBent(const ::Mesh& mesh, Bent& bent)
    {
        const int size = mesh.vertexCount * (int)sizeof(Vector3);
        CORE_ASSERT(mesh.vboId != nullptr);
        CORE_ASSERT(bent.vertexArray == 0);
        bent.source = mesh.vaoId;
        bent.vertexArray = rlLoadVertexArray();
        rlEnableVertexArray(bent.vertexArray);
        bent.places = rlLoadVertexBuffer(mPlaces.data(), size, true);
        rlSetVertexAttribute(RL_DEFAULT_SHADER_ATTRIB_LOCATION_POSITION, 3, RL_FLOAT, false, 0, 0);
        rlEnableVertexAttribute(RL_DEFAULT_SHADER_ATTRIB_LOCATION_POSITION);
        bent.normals = rlLoadVertexBuffer(mNormals.data(), size, true);
        rlSetVertexAttribute(RL_DEFAULT_SHADER_ATTRIB_LOCATION_NORMAL, 3, RL_FLOAT, false, 0, 0);
        rlEnableVertexAttribute(RL_DEFAULT_SHADER_ATTRIB_LOCATION_NORMAL);
        if (mesh.texcoords != nullptr)
        {
            rlEnableVertexBuffer(mesh.vboId[RL_DEFAULT_SHADER_ATTRIB_LOCATION_TEXCOORD]);
            rlSetVertexAttribute(RL_DEFAULT_SHADER_ATTRIB_LOCATION_TEXCOORD, 2, RL_FLOAT, false, 0, 0);
            rlEnableVertexAttribute(RL_DEFAULT_SHADER_ATTRIB_LOCATION_TEXCOORD);
        }
        if (mesh.colors != nullptr)
        {
            rlEnableVertexBuffer(mesh.vboId[RL_DEFAULT_SHADER_ATTRIB_LOCATION_COLOR]);
            rlSetVertexAttribute(RL_DEFAULT_SHADER_ATTRIB_LOCATION_COLOR, 4, RL_UNSIGNED_BYTE, true, 0, 0);
            rlEnableVertexAttribute(RL_DEFAULT_SHADER_ATTRIB_LOCATION_COLOR);
        }
        if (mesh.indices != nullptr)
        {
            rlEnableVertexBufferElement(mesh.vboId[RL_DEFAULT_SHADER_ATTRIB_LOCATION_INDICES]);
        }
        rlDisableVertexArray();
        rlDisableVertexBuffer();
    }

    RayScene::Bent& RayScene::findBent(const ::Mesh& mesh)
    {
        CORE_ASSERT(mesh.vaoId != 0);
        const auto it = std::find_if(mBent.begin(), mBent.end(), [&mesh](const Bent& bent) { return bent.source == mesh.vaoId && !bent.isUsed; });
        if (it != mBent.end())
        {
            return *it;
        }
        mBent.emplace_back();
        CORE_ASSERT(!mBent.back().isUsed);
        return mBent.back();
    }

    void RayScene::addBent(const ::Mesh& mesh, std::span<const Matrix> moves, const Matrix& place, Color color, const TextureHandle& picture,
                           const Surface& surface)
    {
        if (!CORE_ASSERT(getCurrent() == this) || !CORE_ASSERT(mesh.boneIndices != nullptr && mesh.boneWeights != nullptr) || mesh.normals == nullptr)
        {
            return;
        }
        const std::size_t count = (std::size_t)mesh.vertexCount;
        mPlaces.resize(count);
        mNormals.resize(count);
        for (std::size_t i = 0; i < count; i++)
        {
            const std::span<const unsigned char, BONES_PER_CORNER> bones(mesh.boneIndices + i * BONES_PER_CORNER, BONES_PER_CORNER);
            const std::span<const float, BONES_PER_CORNER> weights(mesh.boneWeights + i * BONES_PER_CORNER, BONES_PER_CORNER);
            const Vector3 corner = { mesh.vertices[i * 3], mesh.vertices[i * 3 + 1], mesh.vertices[i * 3 + 2] };
            const Vector3 normal = { mesh.normals[i * 3], mesh.normals[i * 3 + 1], mesh.normals[i * 3 + 2] };
            mPlaces[i] = bend(corner, moves, bones, weights);
            mNormals[i] = bend(corner + normal, moves, bones, weights) - mPlaces[i];
        }
        Bent& bent = findBent(mesh);
        if (bent.vertexArray == 0)
        {
            makeBent(mesh, bent);
            const int indices = mesh.indices != nullptr ? mesh.triangleCount * 3 : 0;
            bent.shape = graphics::findRayShape(bent.vertexArray, mesh.vertexCount, indices, true);
        }
        else
        {
            rlUpdateVertexBuffer(bent.places, mPlaces.data(), (int)(count * sizeof(Vector3)), 0);
            rlUpdateVertexBuffer(bent.normals, mNormals.data(), (int)(count * sizeof(Vector3)), 0);
            graphics::updateRayShape(bent.shape);
        }
        bent.isUsed = true;
        mixIn(std::span<const float>(&mPlaces[0].x, 3));
        addShape(bent.shape, place, color, picture, surface, true);
    }
}
