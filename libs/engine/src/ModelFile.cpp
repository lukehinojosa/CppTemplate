#include <algorithm>
#include <cstdlib>
#include <iterator>
#include <optional>
#include <span>

#include "GltfFile.h"
#include "LevelReader.h"
#include "ModelData.h"
#include "ModelMoves.h"
#include "RaylibResources.h"
#include "core/Assert.h"
#include "core/Threads.h"
#include "engine/FileChoices.h"
#include "engine/Graphics.h"
#include "engine/ModelChoices.h"

// In raylib's rmodels.c, as one of our changes
extern "C" ::Model LoadModelParts(const char* pPath, ::Image** ppImages);

// Reads a model on any thread, then gives it to the graphics card a piece at a time
namespace engine
{
    namespace
    {
        constexpr std::size_t BONES_PER_CORNER = 4;
        constexpr float FRAMES_PER_SECOND = 60.0f; // What raylib turns every animation into

        // Only those from the file, as the plain white one is raylib's
        [[nodiscard]] bool isOwn(const TextureHandle& texture)
        {
            return texture.id != 0 && texture.id != rlGetTextureIdDefault();
        }

        void freeTextures(const ::Material& material)
        {
            CORE_ASSERT(IsWindowReady());
            CORE_ASSERT(material.maps != nullptr);
            for (const MaterialMap& map : std::span(material.maps, TEXTURES_IN_MATERIAL))
            {
                if (isOwn(map.texture))
                {
                    UnloadTexture(map.texture);
                }
            }
        }

        // Or they'd sparkle further away
        void smoothTexture(const TextureHandle& texture, bool isCrisp)
        {
            CORE_ASSERT(isOwn(texture));
            graphics::smoothWhenShrunk(texture.id);
            rlTextureParameters(texture.id, RL_TEXTURE_MAG_FILTER, isCrisp ? RL_TEXTURE_FILTER_NEAREST : RL_TEXTURE_FILTER_LINEAR);
            rlTextureParameters(texture.id, RL_TEXTURE_FILTER_ANISOTROPIC, 8);
        }

        // Once they're all on the graphics card
        void addPictures(const ::Model& model, std::span<Surface> surfaces)
        {
            CORE_ASSERT(surfaces.size() == (std::size_t)model.materialCount);
            for (std::size_t i = 0; i < surfaces.size(); i++)
            {
                const std::span<const MaterialMap> maps(model.materials[i].maps, TEXTURES_IN_MATERIAL);
                CORE_ASSERT(!maps.empty());
                surfaces[i].metalnessMap = maps[MATERIAL_MAP_METALNESS].texture;
                surfaces[i].roughnessMap = maps[MATERIAL_MAP_ROUGHNESS].texture;
                surfaces[i].nooksMap = maps[MATERIAL_MAP_OCCLUSION].texture;
                surfaces[i].bumpMap = maps[MATERIAL_MAP_NORMAL].texture;
                surfaces[i].glowMap = maps[MATERIAL_MAP_EMISSION].texture;
            }
        }

        BonePlace fromRaylib(const ::Transform& place)
        {
            return { place.translation, normalize(place.rotation), place.scale };
        }

        // The shader wants bones for every mesh, so one without any gets some that do nothing
        void addIdleBones(::Mesh& mesh)
        {
            CORE_ASSERT(mesh.vertexCount > 0 && mesh.vboId == nullptr);
            const std::size_t numbers = (std::size_t)mesh.vertexCount * BONES_PER_CORNER;
            MemFree(mesh.boneIndices);
            MemFree(mesh.boneWeights);
            mesh.boneIndices = (unsigned char*)MemAlloc((unsigned int)numbers);
            mesh.boneWeights = (float*)MemAlloc((unsigned int)(numbers * sizeof(float)));
            CORE_ASSERT(mesh.boneIndices != nullptr && mesh.boneWeights != nullptr);
        }

        // Each corner and the bone that moves it most, or -1, before the meshes' bones are numbered again
        std::vector<BoneCapsule> fitCapsules(const ::Model& model, int boneCount)
        {
            std::vector<Vector3> corners;
            std::vector<int> bones;
            for (const ::Mesh& mesh : std::span(model.meshes, (std::size_t)model.meshCount))
            {
                if (mesh.vertices == nullptr || mesh.boneIndices == nullptr || mesh.boneWeights == nullptr)
                {
                    continue;
                }
                for (std::size_t i = 0; i < (std::size_t)mesh.vertexCount; i++)
                {
                    const std::size_t at = i * BONES_PER_CORNER;
                    std::size_t most = at;
                    for (std::size_t j = at + 1; j < at + BONES_PER_CORNER; j++)
                    {
                        most = mesh.boneWeights[j] > mesh.boneWeights[most] ? j : most;
                    }
                    corners.push_back({ mesh.vertices[i * 3], mesh.vertices[i * 3 + 1], mesh.vertices[i * 3 + 2] });
                    bones.push_back(mesh.boneWeights[most] >= 0.5f ? (int)mesh.boneIndices[most] : -1);
                }
            }
            CORE_ASSERT(corners.size() == bones.size());
            return fitBoneCapsules(corners, bones, boneCount);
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
            CORE_ASSERT(mesh.vboId == nullptr); // Or the graphics card would keep the old numbers
            return used;
        }

        Surface readSurface(const cgltf_material& from)
        {
            const cgltf_pbr_metallic_roughness& numbers = from.pbr_metallic_roughness;
            Surface surface;
            surface.metalness = std::clamp(numbers.metallic_factor, 0.0f, 1.0f);
            surface.roughness = std::clamp(numbers.roughness_factor, 0.0f, 1.0f);
            surface.cutout = from.alpha_mode == cgltf_alpha_mode_mask ? from.alpha_cutoff : 0.0f;
            surface.bumpiness = from.normal_texture.texture != nullptr ? from.normal_texture.scale : 1.0f;
            surface.glow = readLightColor(from.emissive_factor, 1.0f);
            surface.glowStrength = from.has_emissive_strength != 0 ? from.emissive_strength.emissive_strength : 1.0f;
            CORE_ASSERT(surface.glowStrength >= 0.0f);
            return surface;
        }

        // raylib takes the colours as they are, which makes everything from Blender look too dark, and leaves out most
        // of what a surface is like
        std::vector<Surface> readMaterials(const GltfFile& file, ::Model& model)
        {
            std::vector<Surface> surfaces((std::size_t)std::max(model.materialCount, 0));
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
                    surfaces[i + 1] = readSurface(materials[i]);
                }
            }
            return surfaces;
        }

        void resize(::Transform& place, float scale)
        {
            place.translation = place.translation * scale;
        }

        // As if it had been made at that size, so that nothing else has to know. Before its corners are on the graphics card.
        void resizeModel(::Model& model, float scale)
        {
            CORE_ASSERT(scale > 0.0f);
            for (const ::Mesh& mesh : std::span(model.meshes, (std::size_t)model.meshCount))
            {
                CORE_ASSERT(mesh.vboId == nullptr && mesh.vertices != nullptr);
                for (float& number : std::span(mesh.vertices, (std::size_t)mesh.vertexCount * 3))
                {
                    number *= scale;
                }
            }
            for (::Transform& place : std::span(model.skeleton.bindPose, model.skeleton.boneCount))
            {
                resize(place, scale);
            }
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

        void readAnimations(const std::string& path, const GltfFile* pFile, float scale, Skeleton& skeleton)
        {
            int count = 0;
            ModelAnimation* pAnimations = LoadModelAnimations(path.c_str(), &count);
            CORE_ASSERT(pAnimations != nullptr || count == 0);
            const std::size_t bones = (std::size_t)skeleton.getBoneCount();
            for (int i = 0; i < count; i++)
            {
                const ModelAnimation& animation = pAnimations[i];
                std::vector<BonePlace> places;
                for (int frame = 0; frame < animation.keyframeCount && animation.boneCount == bones; frame++)
                {
                    const std::span<::Transform> pose(animation.keyframePoses[frame], bones);
                    std::for_each(pose.begin(), pose.end(), [scale](::Transform& place) { resize(place, scale); });
                    std::transform(pose.begin(), pose.end(), std::back_inserter(places), fromRaylib);
                }
                const int added = skeleton.addAnimation(animation.name, FRAMES_PER_SECOND, places);
                if (added < 0)
                {
                    TraceLog(LOG_WARNING, "MODEL: the animation %s doesn't fit the bones, so it's left out", animation.name);
                    continue;
                }
                skeleton.setGoesRound(added, seemsToGoRound(skeleton, added));
                const bool isInFile = pFile != nullptr && pFile->isLoaded() && (std::size_t)i < pFile->get().animations_count;
                const char* pExtras = isInFile ? pFile->get().animations[i].extras.data : nullptr;
                for (const LevelObject::Property& property : pExtras != nullptr ? readProperties(pExtras) : std::vector<LevelObject::Property>())
                {
                    if (property.name == "events")
                    {
                        const std::optional<std::vector<AnimationEvent>> events = parseMarks(property.text);
                        if (!events.has_value())
                        {
                            TraceLog(LOG_WARNING, "MODEL: the events \"%s\" need a name and its seconds each", property.text.c_str());
                        }
                        skeleton.setEvents(added, events.value_or(std::vector<AnimationEvent>()));
                    }
                }
            }
            if (pAnimations != nullptr)
            {
                UnloadModelAnimations(pAnimations, count);
            }
        }
    }

    Model::Data::~Data()
    {
        for (int i = 0; i < model.meshCount; i++)
        {
            freeMesh(model.meshes[i]);
        }
        model.meshCount = 0;
        for (int i = 0; i < model.materialCount; i++)
        {
            for (std::size_t map = 0; map < TEXTURES_IN_MATERIAL && pPictures != nullptr; map++)
            {
                UnloadImage(pPictures[(std::size_t)i * TEXTURES_IN_MATERIAL + map]);
            }
            if (IsWindowReady())
            {
                freeTextures(model.materials[i]);
            }
        }
        MemFree(pPictures);
        UnloadModel(model);
    }

    Model::Model(const std::string& path)
    {
        if (!CORE_ASSERT(IsWindowReady()) || !read(path))
        {
            return;
        }
        const std::size_t steps = mpData->getPartCount() + (std::size_t)mpData->model.materialCount * TEXTURES_IN_MATERIAL + 1;
        for (std::size_t i = 0; i < steps && !finish(); i++)
        {
        }
        CORE_ASSERT(isLoaded());
    }

    bool Model::read(const std::string& path)
    {
        return read(path, FileChoices::read(path));
    }

    void Model::Data::borrow(const std::vector<std::string>& paths)
    {
        for (const std::string& lender : paths)
        {
            CORE_ASSERT(!lender.empty());
            others.push_back(lender);
            const bool isGlb = IsFileExtension(FileChoices::findReadable(lender).c_str(), ".glb");
            FileChoices choices = FileChoices::read(lender);
            choices.surfaces.clear();
            std::unique_ptr<Data> pLender = isGlb && lender != path ? readAlone(lender, choices) : nullptr;
            const bool isRead = pLender != nullptr;
            if (isRead && pLender->skeleton.getBoneCount() > 0)
            {
                changeMoves(choices.moves, pLender->skeleton);
            }
            if (!isRead || !borrowMoves(pLender->skeleton, lender, skeleton))
            {
                TraceLog(LOG_WARNING, "MODEL: %s has no use for what %s does, as %s", path.c_str(), lender.c_str(), isRead ? "too few of their bones have the same names" : "that can't be read");
            }
            lenders.push_back(std::move(pLender));
        }
        CORE_ASSERT(lenders.size() == paths.size());
    }

    std::unique_ptr<Model::Data> Model::Data::readAlone(const std::string& path, const FileChoices& choices)
    {
        const float scale = choices.scale;
        const std::string readable = FileChoices::findReadable(path);
        // raylib makes a cube in place of a missing file
        if (!CORE_ASSERT(IsWindowReady()) || !FileExists(readable.c_str()))
        {
            TraceLog(LOG_WARNING, "MODEL: couldn't find %s", path.c_str());
            return nullptr;
        }
        std::unique_ptr<Data> pData = std::make_unique<Data>();
        pData->path = path;
        ::Model& model = pData->model;
        const bool isGlb = IsFileExtension(readable.c_str(), ".glb");
        if (!isGlb && !CORE_ASSERT(core::isMainThread()))
        {
            return nullptr; // raylib gives the others' pictures to the graphics card as it reads them
        }
        model = LoadModelParts(readable.c_str(), isGlb ? &pData->pPictures : nullptr);
        if (model.meshCount == 0)
        {
            return nullptr;
        }
        if (scale != 1.0f)
        {
            resizeModel(model, scale);
        }
        const BoundingBox around = GetModelBoundingBox(model);
        pData->box = { around.min, around.max };
        pData->surfaces.resize((std::size_t)model.materialCount);
        const std::unique_ptr<GltfFile> pFile = isGlb ? std::make_unique<GltfFile>(readable) : nullptr;
        if (pFile != nullptr)
        {
            pData->surfaces = readMaterials(*pFile, model);
        }
        pData->noteLooks(pFile.get());
        pData->takePictures(choices.surfaces);
        pData->wear(choices.surfaces);
        for (const SurfaceChoices& surface : choices.surfaces)
        {
            pData->others.push_back(surface.picture.value_or(std::string()));
            pData->others.push_back(surface.bumps.value_or(std::string()));
        }
        pData->skeleton = readSkeleton(model);
        if (pData->skeleton.getBoneCount() > 0)
        {
            readAnimations(readable, pFile.get(), scale, pData->skeleton);
        }
        return pData;
    }

    bool Model::read(const std::string& path, const FileChoices& choices)
    {
        mpData.reset();
        std::unique_ptr<Data> pData = Data::readAlone(path, choices);
        if (pData == nullptr)
        {
            return false;
        }
        CORE_ASSERT(pData->path == path);
        if (pData->skeleton.getBoneCount() > 0)
        {
            pData->borrow(choices.movesFrom);
            changeMoves(choices.moves, pData->skeleton);
            pData->capsules = fitCapsules(pData->model, pData->skeleton.getBoneCount());
            for (::Mesh& mesh : std::span(pData->model.meshes, pData->getPartCount()))
            {
                pData->bones.push_back(renumberBones(mesh, (std::size_t)pData->skeleton.getBoneCount()));
            }
        }
        mpData = std::move(pData);
        return true;
    }

    bool Model::finish()
    {
        if (mpData == nullptr || mpData->isReady)
        {
            return true;
        }
        CORE_ASSERT(core::isMainThread());
        ::Model& model = mpData->model;
        const std::size_t pictures = mpData->pPictures != nullptr ? (std::size_t)model.materialCount * TEXTURES_IN_MATERIAL : 0;
        for (std::size_t& next = mpData->nextPicture; next < pictures; next++)
        {
            ::Image& picture = mpData->pPictures[next];
            if (picture.data == nullptr)
            {
                continue;
            }
            TextureHandle& texture = model.materials[next / TEXTURES_IN_MATERIAL].maps[next % TEXTURES_IN_MATERIAL].texture;
            texture = LoadTextureFromImage(picture);
            if (texture.id != 0)
            {
                smoothTexture(texture, next % TEXTURES_IN_MATERIAL == MATERIAL_MAP_DIFFUSE && mpData->areCrisp[next / TEXTURES_IN_MATERIAL]);
            }
            UnloadImage(picture);
            picture = {};
            return false;
        }
        if (mpData->nextMesh < mpData->getPartCount())
        {
            UploadMesh(&model.meshes[mpData->nextMesh], false);
            mpData->nextMesh++;
            return false;
        }
        if (mpData->pPictures != nullptr)
        {
            addPictures(model, mpData->surfaces);
            MemFree(mpData->pPictures);
            mpData->pPictures = nullptr;
        }
        mpData->lenders.clear();
        mpData->isReady = true;
        mpData->watchFile();
        return true;
    }

    void Model::ignoreEdits()
    {
        if (CORE_ASSERT(mpData != nullptr))
        {
            mpData->ignoresEdits = true;
        }
    }

    void Model::Data::watchFile()
    {
        if (live::isOn() && !ignoresEdits && CORE_ASSERT(isReady))
        {
            watch = live::Watch(listFiles(), [this] { readAgain(); });
        }
    }

    std::vector<std::string> Model::Data::listFiles() const
    {
        std::vector<std::string> files = others;
        std::erase(files, std::string());
        files.push_back(path);
        CORE_ASSERT(!path.empty());
        CORE_ASSERT(files.size() <= others.size() + 1);
        return files;
    }

    void Model::Data::readAgain()
    {
        const std::shared_ptr<Model> pNew = std::make_shared<Model>();
        const int token = watch.getToken();
        CORE_ASSERT(token != 0);
        CORE_ASSERT(!path.empty());
        // Only a .glb can be read in the background
        const bool isGlb = IsFileExtension(FileChoices::findReadable(path).c_str(), ".glb");
        const auto work = [pNew, isGlb, file = path]
        {
            return !isGlb || pNew->read(file);
        };
        const auto finishNew = [pNew, isGlb, token, this]
        {
            if (!live::isWatched(token) || (!isGlb && !pNew->isLoaded() && !pNew->read(path)))
            {
                return true; // This model went while the file was being read, or the file is no good
            }
            pNew->ignoreEdits();
            if (!pNew->finish())
            {
                return false;
            }
            std::swap(model, pNew->mpData->model);
            std::swap(surfaces, pNew->mpData->surfaces);
            std::swap(skeleton, pNew->mpData->skeleton);
            std::swap(bones, pNew->mpData->bones);
            std::swap(capsules, pNew->mpData->capsules);
            std::swap(looks, pNew->mpData->looks);
            std::swap(box, pNew->mpData->box);
            if (others != pNew->mpData->others)
            {
                others = pNew->mpData->others;
                watch.setPaths(listFiles());
            }
            TraceLog(LOG_INFO, "LIVE: loaded %s again", path.c_str());
            return true;
        };
        live::getLoader().run(path, work, finishNew);
    }
}
