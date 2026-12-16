#include "engine/Model.h"

#include <algorithm>
#include <array>
#include <iterator>
#include <span>
#include <vector>

#include "GltfFile.h"
#include "RayScene.h"
#include "RaylibResources.h"
#include "SurfaceValues.h"
#include "core/Assert.h"
#include "engine/Animator.h"
#include "engine/Graphics.h"

namespace engine
{
    namespace
    {
        Color mix(Color color, Color tint)
        {
            const auto part = [](unsigned char a, unsigned char b) { return (unsigned char)(a * b / 255); };
            return { part(color.r, tint.r), part(color.g, tint.g), part(color.b, tint.b), part(color.a, tint.a) };
        }

        // Only those from the file, as the plain white one is raylib's
        void freeTextures(const ::Material& material)
        {
            CORE_ASSERT(IsWindowReady());
            CORE_ASSERT(material.maps != nullptr);
            for (std::size_t i = 0; i < TEXTURES_IN_MATERIAL; i++)
            {
                const TextureHandle& texture = material.maps[i].texture;
                if (texture.id != 0 && texture.id != rlGetTextureIdDefault())
                {
                    UnloadTexture(texture);
                }
            }
        }

        // Or they'd sparkle further away
        void smoothTextures(const ::Model& model)
        {
            CORE_ASSERT(model.materialCount > 0);
            for (const ::Material& material : std::span(model.materials, (std::size_t)model.materialCount))
            {
                for (const MaterialMap& map : std::span(material.maps, TEXTURES_IN_MATERIAL))
                {
                    if (map.texture.id != 0 && map.texture.id != rlGetTextureIdDefault())
                    {
                        graphics::smoothWhenShrunk(map.texture.id);
                        rlTextureParameters(map.texture.id, RL_TEXTURE_MAG_FILTER, RL_TEXTURE_FILTER_LINEAR);
                        rlTextureParameters(map.texture.id, RL_TEXTURE_FILTER_ANISOTROPIC, 8);
                    }
                }
            }
            CORE_ASSERT(model.materials != nullptr);
        }

        constexpr std::size_t MOST_BONES = 72; // For one mesh, the same number as in lit_animated.vert.hlsl
        constexpr std::size_t ROWS = 3; // Of each bone's matrix, as the last never changes
        constexpr std::size_t BONES_PER_CORNER = 4;
        constexpr int INDICES_PLACE = RL_DEFAULT_SHADER_ATTRIB_LOCATION_BONEINDICES;
        constexpr int WEIGHTS_PLACE = RL_DEFAULT_SHADER_ATTRIB_LOCATION_BONEWEIGHTS;
        constexpr float FRAMES_PER_SECOND = 60.0f; // What raylib turns every animation into

        using BoneNumbers = std::vector<std::size_t>; // Of the bones a mesh uses, in the order the shader gets them

        BonePlace fromRaylib(const ::Transform& place)
        {
            return { place.translation, normalize(place.rotation), place.scale };
        }

        // The shader wants bones for every mesh, so one without any gets some that do nothing
        void addIdleBones(::Mesh& mesh)
        {
            CORE_ASSERT(mesh.vaoId != 0 && mesh.vboId != nullptr);
            const std::size_t numbers = (std::size_t)mesh.vertexCount * BONES_PER_CORNER;
            MemFree(mesh.boneIndices);
            MemFree(mesh.boneWeights);
            mesh.boneIndices = (unsigned char*)MemAlloc((unsigned int)numbers);
            mesh.boneWeights = (float*)MemAlloc((unsigned int)(numbers * sizeof(float)));
            rlEnableVertexArray(mesh.vaoId);
            rlUnloadVertexBuffer(mesh.vboId[INDICES_PLACE]);
            mesh.vboId[INDICES_PLACE] = rlLoadVertexBuffer(mesh.boneIndices, (int)numbers, false);
            rlSetVertexAttribute(INDICES_PLACE, (int)BONES_PER_CORNER, RL_UNSIGNED_BYTE, false, 0, 0);
            rlEnableVertexAttribute(INDICES_PLACE);
            rlUnloadVertexBuffer(mesh.vboId[WEIGHTS_PLACE]);
            mesh.vboId[WEIGHTS_PLACE] = rlLoadVertexBuffer(mesh.boneWeights, (int)(numbers * sizeof(float)), false);
            rlSetVertexAttribute(WEIGHTS_PLACE, (int)BONES_PER_CORNER, RL_FLOAT, false, 0, 0);
            rlEnableVertexAttribute(WEIGHTS_PLACE);
            rlDisableVertexArray();
            CORE_ASSERT(mesh.vboId[INDICES_PLACE] != 0 && mesh.vboId[WEIGHTS_PLACE] != 0);
        }

        // Numbers a mesh's bones from 0 again, so a model can have more of them than the shader has room for
        BoneNumbers renumberBones(::Mesh& mesh, std::size_t bones)
        {
            BoneNumbers used;
            if (mesh.boneIndices == nullptr || mesh.boneWeights == nullptr)
            {
                addIdleBones(mesh);
                return used;
            }
            const std::size_t count = (std::size_t)mesh.vertexCount * BONES_PER_CORNER;
            const std::span<unsigned char> indices(mesh.boneIndices, count);
            for (std::size_t i = 0; i < count; i++)
            {
                const bool isUsed = mesh.boneWeights[i] != 0.0f && CORE_ASSERT(indices[i] < bones);
                if (isUsed && std::find(used.begin(), used.end(), (std::size_t)indices[i]) == used.end())
                {
                    used.push_back(indices[i]);
                }
            }
            if (used.size() > MOST_BONES)
            {
                TraceLog(LOG_WARNING, "MODEL: a mesh has %d bones and the most is %d, so it won't move", (int)used.size(), (int)MOST_BONES);
                addIdleBones(mesh);
                return {};
            }
            for (unsigned char& index : indices)
            {
                const auto it = std::find(used.begin(), used.end(), (std::size_t)index);
                index = it == used.end() ? (unsigned char)0 : (unsigned char)(it - used.begin());
            }
            rlUpdateVertexBuffer(mesh.vboId[INDICES_PLACE], mesh.boneIndices, (int)count, 0);
            return used;
        }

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

        Surface readSurface(const cgltf_material& from, std::span<const MaterialMap> maps)
        {
            CORE_ASSERT(maps.size() == TEXTURES_IN_MATERIAL);
            const cgltf_pbr_metallic_roughness& numbers = from.pbr_metallic_roughness;
            Surface surface;
            surface.metalness = std::clamp(numbers.metallic_factor, 0.0f, 1.0f);
            surface.roughness = std::clamp(numbers.roughness_factor, 0.0f, 1.0f);
            surface.cutout = from.alpha_mode == cgltf_alpha_mode_mask ? from.alpha_cutoff : 0.0f;
            surface.bumpiness = from.normal_texture.texture != nullptr ? from.normal_texture.scale : 1.0f;
            surface.glow = readLightColor(from.emissive_factor, 1.0f);
            surface.glowStrength = from.has_emissive_strength != 0 ? from.emissive_strength.emissive_strength : 1.0f;
            surface.metalnessMap = maps[MATERIAL_MAP_METALNESS].texture;
            surface.roughnessMap = maps[MATERIAL_MAP_ROUGHNESS].texture;
            surface.nooksMap = maps[MATERIAL_MAP_OCCLUSION].texture;
            surface.bumpMap = maps[MATERIAL_MAP_NORMAL].texture;
            surface.glowMap = maps[MATERIAL_MAP_EMISSION].texture;
            CORE_ASSERT(surface.glowStrength >= 0.0f);
            return surface;
        }

        // raylib takes the colours as they are, which makes everything from Blender look too dark, and leaves out most
        // of what a surface is like
        std::vector<Surface> readMaterials(const std::string& path, ::Model& model)
        {
            std::vector<Surface> surfaces((std::size_t)std::max(model.materialCount, 0));
            const GltfFile file(path);
            if (!file.isLoaded())
            {
                return surfaces;
            }
            const std::span<const cgltf_material> materials(file.get().materials, file.get().materials_count);
            CORE_ASSERT(surfaces.size() == materials.size() + 1); // The first is for what has none
            for (std::size_t i = 0; i < materials.size() && i + 1 < surfaces.size(); i++)
            {
                const std::span<MaterialMap> maps(model.materials[i + 1].maps, TEXTURES_IN_MATERIAL);
                const float* pColor = materials[i].pbr_metallic_roughness.base_color_factor;
                if (materials[i].has_pbr_metallic_roughness != 0)
                {
                    maps[MATERIAL_MAP_DIFFUSE].color = readLightColor(pColor, pColor[3]);
                    surfaces[i + 1] = readSurface(materials[i], maps);
                }
            }
            return surfaces;
        }

        Skeleton readSkeleton(const ::Model& model)
        {
            Skeleton skeleton;
            CORE_ASSERT(model.skeleton.boneCount == 0 || model.skeleton.bones != nullptr);
            for (unsigned int i = 0; i < model.skeleton.boneCount; i++)
            {
                const BoneInfo& bone = model.skeleton.bones[i];
                if (skeleton.addBone(bone.name, bone.parent, fromRaylib(model.skeleton.bindPose[i])) < 0)
                {
                    TraceLog(LOG_WARNING, "MODEL: the bone %s comes before the one it hangs on, so this can't be animated", bone.name);
                    return {};
                }
            }
            return skeleton;
        }

        void readAnimations(const std::string& path, Skeleton& skeleton)
        {
            int count = 0;
            ModelAnimation* pAnimations = LoadModelAnimations(path.c_str(), &count);
            CORE_ASSERT(pAnimations != nullptr || count == 0);
            const std::size_t bones = (std::size_t)skeleton.getBoneCount();
            for (const ModelAnimation& animation : std::span(pAnimations, (std::size_t)count))
            {
                std::vector<BonePlace> places;
                for (int frame = 0; frame < animation.keyframeCount && animation.boneCount == bones; frame++)
                {
                    const std::span<const ::Transform> pose(animation.keyframePoses[frame], bones);
                    std::transform(pose.begin(), pose.end(), std::back_inserter(places), fromRaylib);
                }
                if (skeleton.addAnimation(animation.name, FRAMES_PER_SECOND, places) < 0)
                {
                    TraceLog(LOG_WARNING, "MODEL: the animation %s doesn't fit the bones, so it's left out", animation.name);
                }
            }
            if (pAnimations != nullptr)
            {
                UnloadModelAnimations(pAnimations, count);
            }
        }
    }

    struct Model::Data
    {
        explicit Data(::Model loaded) : model(loaded) {}
        Data(const Data&) = delete;
        Data& operator=(const Data&) = delete;

        ~Data()
        {
            for (int i = 0; i < model.meshCount; i++)
            {
                freeMesh(model.meshes[i]);
            }
            model.meshCount = 0;
            for (int i = 0; i < model.materialCount && IsWindowReady(); i++)
            {
                freeTextures(model.materials[i]);
            }
            UnloadModel(model);
        }

        ::Model model;
        std::vector<Surface> surfaces; // For each material
        Skeleton skeleton;
        std::vector<BoneNumbers> bones; // For each mesh, when there's a skeleton
    };

    Model::Model() = default;
    Model::~Model() = default;
    Model::Model(Model&& other) noexcept = default;
    Model& Model::operator=(Model&& other) noexcept = default;

    Model::Model(const std::string& path)
    {
        if (!CORE_ASSERT(IsWindowReady()))
        {
            return;
        }
        // raylib makes a cube in place of a missing file
        if (!FileExists(path.c_str()))
        {
            TraceLog(LOG_WARNING, "MODEL: couldn't find %s", path.c_str());
            return;
        }
        mpData = std::make_unique<Data>(LoadModel(path.c_str()));
        if (mpData->model.meshCount == 0)
        {
            mpData.reset();
            return;
        }
        mpData->surfaces.resize((std::size_t)mpData->model.materialCount);
        if (IsFileExtension(path.c_str(), ".glb"))
        {
            mpData->surfaces = readMaterials(path, mpData->model);
            smoothTextures(mpData->model);
        }
        mpData->skeleton = readSkeleton(mpData->model);
        if (mpData->skeleton.getBoneCount() > 0)
        {
            readAnimations(path, mpData->skeleton);
            for (::Mesh& mesh : std::span(mpData->model.meshes, (std::size_t)mpData->model.meshCount))
            {
                mpData->bones.push_back(renumberBones(mesh, (std::size_t)mpData->skeleton.getBoneCount()));
            }
        }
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
        return isLoaded() ? (std::size_t)mpData->model.meshCount : 0;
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
