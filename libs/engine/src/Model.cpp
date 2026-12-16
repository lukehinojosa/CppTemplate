#include "engine/Model.h"

#include <algorithm>
#include <array>
#include <span>

#include "ModelData.h"
#include "RayScene.h"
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

        constexpr std::size_t ROWS = 3; // Of each bone's matrix, as the last never changes

        void sendBones(const Shader& shader, std::span<const Matrix> moves, const BoneNumbers& bones)
        {
            CORE_ASSERT(bones.size() <= MOST_BONES);
            std::array<Vector4, MOST_BONES * ROWS> rows{};
            for (std::size_t i = 0; i < bones.size(); i++)
            {
                const Matrix& move = moves[bones[i]];
                rows[i * ROWS] = { move.m0, move.m4, move.m8, move.m12 };
                rows[i * ROWS + 1] = { move.m1, move.m5, move.m9, move.m13 };
                rows[i * ROWS + 2] = { move.m2, move.m6, move.m10, move.m14 };
            }
            const int place = findUniformInUse(shader, "boneRows");
            CORE_ASSERT(place >= 0); // Only a shader that moves bones can draw an animated model
            if (!bones.empty())
            {
                SetShaderValueV(toRaylib(&shader), place, rows.data(), SHADER_UNIFORM_VEC4, (int)(bones.size() * ROWS));
            }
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

    void Model::drawPart(std::size_t part, const Matrix& transform, const Shader& shader, Color tint, PartMarks marks) const
    {
        if (!CORE_ASSERT(part < getPartCount()))
        {
            return;
        }
        if (RayScene::getGathering() != nullptr)
        {
            gatherPart(part, nullptr, transform, tint, marks);
            return;
        }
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
        DrawMesh(model.meshes[part], material, model.transform * transform);
    }

    void Model::gatherPart(std::size_t part, const Animator* pAnimator, const Matrix& transform, Color tint, PartMarks marks) const
    {
        RayScene* pScene = RayScene::getGathering();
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
        // In the order the mesh numbers its bones
        const BoneNumbers& bones = mpData->bones[part];
        std::array<Matrix, MOST_BONES> moves{};
        CORE_ASSERT(bones.size() <= moves.size());
        std::transform(bones.begin(), bones.end(), moves.begin(), [pAnimator](std::size_t bone) { return pAnimator->getMoves()[bone]; });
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
            if (isAnimated && RayScene::getGathering() != nullptr)
            {
                gatherPart(i, pAnimator, transform, tint, {});
                continue;
            }
            if (isAnimated)
            {
                sendBones(shader, pAnimator->getMoves(), mpData->bones[i]);
            }
            drawPart(i, transform, shader, tint);
        }
    }
}
