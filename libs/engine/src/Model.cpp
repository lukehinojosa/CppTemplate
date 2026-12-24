#include "engine/Model.h"

#include <algorithm>
#include <array>
#include <span>

#include "ModelData.h"
#include "MovedMeshes.h"
#include "Gathering.h"
#include "RaylibResources.h"
#include "SurfaceValues.h"
#include "core/Assert.h"
#include "engine/Animator.h"

namespace engine
{
    namespace
    {
        Color mix(Color color, Color tint)
        {
            const auto part = [](unsigned char a, unsigned char b) { return (unsigned char)(a * b / 255); };
            return { part(color.r, tint.r), part(color.g, tint.g), part(color.b, tint.b), part(color.a, tint.a) };
        }

        using Moves = std::array<Matrix, MOST_BONES>;

        // In the order the mesh numbers its bones
        Moves pickMoves(const Animator& animator, const BoneNumbers& bones)
        {
            Moves moves{};
            CORE_ASSERT(bones.size() <= moves.size());
            std::transform(bones.begin(), bones.end(), moves.begin(), [&animator](std::size_t bone) { return animator.getMoves()[bone]; });
            return moves;
        }
    }

    Model::Model() = default;
    Model::~Model() = default;
    Model::Model(Model&& other) noexcept = default;
    Model& Model::operator=(Model&& other) noexcept = default;

    bool Model::isLoaded() const
    {
        return mpData != nullptr && mpData->isReady;
    }

    const Skeleton& Model::getSkeleton() const
    {
        static const Skeleton NONE;
        if (!CORE_ASSERT(mpData != nullptr))
        {
            return NONE;
        }
        return mpData->skeleton;
    }

    std::span<const BoneCapsule> Model::getCapsules() const
    {
        if (!CORE_ASSERT(mpData != nullptr))
        {
            return {};
        }
        return mpData->capsules;
    }

    Box Model::getBox() const
    {
        if (!CORE_ASSERT(isLoaded()))
        {
            return {};
        }
        const BoundingBox box = GetModelBoundingBox(mpData->model);
        return { box.min, box.max };
    }

    void Model::draw(const Matrix& transform, const Shader& shader, Color tint) const
    {
        drawMeshes(nullptr, transform, shader, tint);
    }

    void Model::draw(const Animator& animator, const Matrix& transform, const Shader& shader, Color tint) const
    {
        drawMeshes(&animator, transform, shader, tint);
    }

    std::size_t Model::getPartCount() const
    {
        return isLoaded() ? mpData->getPartCount() : 0;
    }

    bool Model::hasHoles(std::size_t part) const
    {
        if (!CORE_ASSERT(part < getPartCount()))
        {
            return false;
        }
        const std::size_t material = (std::size_t)mpData->model.meshMaterial[part];
        return CORE_ASSERT(material < mpData->surfaces.size()) && mpData->surfaces[material].cutout > 0.0f;
    }

    bool Model::isSolid(std::size_t part) const
    {
        if (!CORE_ASSERT(part < getPartCount()))
        {
            return false;
        }
        const std::size_t material = (std::size_t)mpData->model.meshMaterial[part];
        CORE_ASSERT(material < (std::size_t)mpData->model.materialCount);
        return !hasHoles(part) && mpData->model.materials[material].maps[MATERIAL_MAP_ALBEDO].color.a == 255;
    }

    RayHit Model::cast(const Ray& ray, const Matrix& transform) const
    {
        RayHit nearest;
        if (!CORE_ASSERT(isLoaded()) || !CORE_ASSERT(length(ray.direction) > 0.0f))
        {
            return nearest;
        }
        const Matrix place = mpData->model.transform * transform;
        for (int i = 0; i < mpData->model.meshCount; i++)
        {
            const RayCollision found = GetRayCollisionMesh({ ray.origin, normalize(ray.direction) }, mpData->model.meshes[i], place);
            if (found.hit && (!nearest.isHit || found.distance < nearest.distance))
            {
                nearest = { found.hit, found.distance, found.point, found.normal };
            }
        }
        return nearest;
    }

    void Model::getCorners(std::size_t part, std::vector<Vector3>& corners) const
    {
        corners.clear();
        if (!CORE_ASSERT(part < getPartCount()) || !CORE_ASSERT(mpData->model.meshes[part].vertices != nullptr))
        {
            return;
        }
        const ::Mesh& mesh = mpData->model.meshes[part];
        corners.reserve((std::size_t)mesh.triangleCount * 3);
        for (std::size_t i = 0; i < (std::size_t)mesh.triangleCount * 3; i++)
        {
            const std::size_t corner = mesh.indices != nullptr ? mesh.indices[i] : i;
            const Vector3 place = { mesh.vertices[corner * 3], mesh.vertices[corner * 3 + 1], mesh.vertices[corner * 3 + 2] };
            corners.push_back(transform(place, mpData->model.transform));
        }
    }

    void Model::drawPart(std::size_t part, const Matrix& transform, const Shader& shader, Color tint, PartMarks marks) const
    {
        if (!CORE_ASSERT(part < getPartCount()))
        {
            return;
        }
        if (Gathering::getCurrent() != nullptr)
        {
            gatherPart(part, nullptr, transform, tint, marks);
            return;
        }
        drawPart(part, {}, transform, shader, tint, marks);
    }

    void Model::drawPart(std::size_t part, std::span<const Matrix> bones, const Matrix& transform, const Shader& shader, Color tint, PartMarks marks) const
    {
        const ::Model& model = mpData->model;
        const ::Material& from = model.materials[model.meshMaterial[part]];
        CORE_ASSERT(from.maps != nullptr);
        MaterialMaps maps{};
        std::copy_n(from.maps, maps.size(), maps.begin());
        maps[MATERIAL_MAP_DIFFUSE].color = mix(maps[MATERIAL_MAP_DIFFUSE].color, tint);
        ::Material material = from;
        material.maps = maps.data();
        Surface surface = mpData->surfaces[(std::size_t)model.meshMaterial[part]];
        surface.hasBakedLight = marks.hasBakedLight;
        const Shader* pShader = pickShader(&shader, surface);
        material.shader = toRaylib(pShader);
        sendSurface(pShader, surface);
        const Matrix place = model.transform * transform;
        if (MovedMeshes* pMoved = MovedMeshes::getNoting())
        {
            pMoved->add(model.meshes[part], place, bones);
        }
        DrawMesh(model.meshes[part], material, place);
    }

    void Model::gatherPart(std::size_t part, const Animator* pAnimator, const Matrix& transform, Color tint, PartMarks marks) const
    {
        Gathering* pScene = Gathering::getCurrent();
        if (!CORE_ASSERT(pScene != nullptr) || !CORE_ASSERT(part < getPartCount()))
        {
            return;
        }
        const ::Model& model = mpData->model;
        const std::size_t material = (std::size_t)model.meshMaterial[part];
        const MaterialMap& map = model.materials[material].maps[MATERIAL_MAP_DIFFUSE];
        Surface surface = mpData->surfaces[material];
        surface.hasBakedLight = marks.hasBakedLight;
        surface.isLamp = marks.isLamp;
        const Matrix place = model.transform * transform;
        if (pAnimator == nullptr)
        {
            pScene->add(model.meshes[part], place, mix(map.color, tint), map.texture, surface);
            return;
        }
        const BoneNumbers& bones = mpData->bones[part];
        const Moves moves = pickMoves(*pAnimator, bones);
        pScene->addBent(model.meshes[part], std::span<const Matrix>(moves.data(), bones.size()), place, mix(map.color, tint), map.texture, surface);
    }

    void Model::drawMeshes(const Animator* pAnimator, const Matrix& transform, const Shader& shader, Color tint) const
    {
        if (!CORE_ASSERT(isLoaded()))
        {
            return;
        }
        const std::size_t bones = (std::size_t)mpData->skeleton.getBoneCount();
        const bool isAnimated = pAnimator != nullptr && bones > 0 && CORE_ASSERT(pAnimator->getMoves().size() == bones);
        for (std::size_t i = 0; i < getPartCount(); i++)
        {
            if (isAnimated && Gathering::getCurrent() != nullptr)
            {
                gatherPart(i, pAnimator, transform, tint, {});
                continue;
            }
            if (isAnimated)
            {
                const Moves moves = pickMoves(*pAnimator, mpData->bones[i]);
                const std::span<const Matrix> bent(moves.data(), mpData->bones[i].size());
                sendBones(shader, bent);
                drawPart(i, bent, transform, shader, tint, {});
                continue;
            }
            drawPart(i, transform, shader, tint);
        }
    }
}
