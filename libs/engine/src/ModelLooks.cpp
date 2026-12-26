#include <algorithm>
#include <cstring>
#include <span>

#include "GltfFile.h"
#include "ModelData.h"
#include "RaylibResources.h"
#include "core/Assert.h"
#include "engine/FileChoices.h"
#include "engine/Texture.h"

// How a model's surfaces look: as the file has them, and with what was chosen since
namespace engine
{
    namespace
    {
        constexpr int NEAREST = 9728; // How a .glb says that a picture is pixel art
        constexpr float HOLES = 0.5f; // Any less solid than this is one

        const SurfaceChoices* findChoices(std::span<const SurfaceChoices> choices, const std::string& name)
        {
            const auto it = std::find_if(choices.begin(), choices.end(), [&name](const SurfaceChoices& each) { return each.name == name; });
            CORE_ASSERT(!name.empty());
            return it != choices.end() ? &*it : nullptr;
        }

        [[nodiscard]] bool isPixelArt(const cgltf_material& material)
        {
            const cgltf_texture* pTexture = material.pbr_metallic_roughness.base_color_texture.texture;
            CORE_ASSERT(pTexture == nullptr || pTexture->image != nullptr || pTexture->has_basisu != 0 || pTexture->has_webp != 0);
            return pTexture != nullptr && pTexture->sampler != nullptr && (int)pTexture->sampler->mag_filter == NEAREST;
        }

        // For raylib to free
        ::Image copyPicture(const Image& from)
        {
            const std::size_t bytes = from.getPixels().size_bytes();
            CORE_ASSERT(!from.isEmpty());
            ::Image picture = { MemAlloc((unsigned int)bytes), from.getWidth(), from.getHeight(), 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
            if (CORE_ASSERT(picture.data != nullptr))
            {
                std::memcpy(picture.data, from.getPixels().data(), bytes);
            }
            return picture;
        }
    }

    void Model::Data::noteLooks(const GltfFile* pFile)
    {
        const std::size_t count = (std::size_t)std::max(model.materialCount, 0);
        const bool isGlb = pFile != nullptr && pFile->isLoaded() && pFile->get().materials_count + 1 == count;
        CORE_ASSERT(surfaces.size() == count);
        for (std::size_t i = 0; i < count; i++)
        {
            const cgltf_material* pMaterial = isGlb && i > 0 ? &pFile->get().materials[i - 1] : nullptr;
            const bool isNamed = pMaterial != nullptr && pMaterial->name != nullptr && pMaterial->name[0] != 0;
            SurfaceLook look;
            look.name = isNamed ? pMaterial->name : isGlb && i == 0 ? "plain" : "surface " + std::to_string(isGlb ? i : i + 1);
            look.color = model.materials[i].maps[MATERIAL_MAP_DIFFUSE].color;
            look.surface = surfaces[i];
            look.isCrisp = pMaterial != nullptr && isPixelArt(*pMaterial);
            for (const int map : { MATERIAL_MAP_DIFFUSE, MATERIAL_MAP_NORMAL })
            {
                const unsigned int id = model.materials[i].maps[map].texture.id;
                const bool hasOwn = (pPictures != nullptr && pPictures[i * TEXTURES_IN_MATERIAL + (std::size_t)map].data != nullptr) || (id != 0 && id != rlGetTextureIdDefault());
                (map == MATERIAL_MAP_DIFFUSE ? look.hasPicture : look.hasBumps) = hasOwn;
            }
            looks.push_back(std::move(look));
        }
        CORE_ASSERT(looks.size() == count);
    }

    void Model::Data::wear(std::span<const SurfaceChoices> choices)
    {
        CORE_ASSERT(looks.size() == surfaces.size());
        for (std::size_t i = 0; i < looks.size(); i++)
        {
            const SurfaceLook& usual = looks[i];
            Surface& surface = surfaces[i];
            Color& color = model.materials[i].maps[MATERIAL_MAP_DIFFUSE].color;
            const SurfaceChoices* pChosen = findChoices(choices, usual.name);
            const SurfaceChoices chosen = pChosen != nullptr ? *pChosen : SurfaceChoices{ .name = usual.name };
            color = chosen.color.value_or(usual.color);
            surface.roughness = chosen.roughness.value_or(usual.surface.roughness);
            surface.metalness = chosen.metalness.value_or(usual.surface.metalness);
            surface.glow = chosen.glow.value_or(usual.surface.glow);
            surface.glowStrength = chosen.glowStrength.value_or(usual.surface.glowStrength);
            const float holes = usual.surface.cutout > 0.0f ? usual.surface.cutout : HOLES;
            surface.cutout = !chosen.hasHoles.has_value() ? usual.surface.cutout : *chosen.hasHoles ? holes : 0.0f;
            CORE_ASSERT(surface.roughness >= 0.0f);
        }
    }

    void Model::Data::takePicture(std::size_t material, int map, const std::string& file)
    {
        const std::size_t count = (std::size_t)model.materialCount * TEXTURES_IN_MATERIAL;
        CORE_ASSERT(material < (std::size_t)model.materialCount);
        const Image read = file.empty() ? Image() : Image(file);
        if (read.isEmpty() && !file.empty())
        {
            TraceLog(LOG_WARNING, "MODEL: there's no picture at %s for %s", file.c_str(), looks[material].name.c_str());
            return; // Its own is better than none
        }
        if (pPictures == nullptr)
        {
            pPictures = (::Image*)MemAlloc((unsigned int)(count * sizeof(::Image)));
        }
        ::Image& picture = pPictures[material * TEXTURES_IN_MATERIAL + (std::size_t)map];
        TextureHandle& texture = model.materials[material].maps[map].texture;
        UnloadImage(picture);
        picture = file.empty() ? ::Image{} : copyPicture(read);
        if (texture.id != 0 && texture.id != rlGetTextureIdDefault())
        {
            UnloadTexture(texture); // Only for what the main thread reads
        }
        texture = map == MATERIAL_MAP_DIFFUSE ? TextureHandle{ rlGetTextureIdDefault(), 1, 1, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 } : TextureHandle{};
        CORE_ASSERT(file.empty() == (picture.data == nullptr));
    }

    void Model::Data::takePictures(std::span<const SurfaceChoices> choices)
    {
        for (std::size_t i = 0; i < looks.size(); i++)
        {
            const SurfaceChoices* pChosen = findChoices(choices, looks[i].name);
            bool isPixels = looks[i].isCrisp;
            if (pChosen != nullptr && pChosen->picture.has_value())
            {
                takePicture(i, MATERIAL_MAP_DIFFUSE, *pChosen->picture);
                isPixels = !pChosen->picture->empty() && FileChoices::read(*pChosen->picture).getSmoothing(Smoothing::SMOOTH) == Smoothing::NONE;
            }
            if (pChosen != nullptr && pChosen->bumps.has_value())
            {
                takePicture(i, MATERIAL_MAP_NORMAL, *pChosen->bumps);
            }
            areCrisp.push_back(pChosen != nullptr ? pChosen->isCrisp.value_or(isPixels) : isPixels);
        }
        CORE_ASSERT(areCrisp.size() == looks.size());
        CORE_ASSERT(looks.size() == (std::size_t)model.materialCount);
    }

    std::vector<SurfaceLook> Model::listSurfaces() const
    {
        std::vector<SurfaceLook> used;
        if (!CORE_ASSERT(isLoaded()))
        {
            return used;
        }
        const std::span<const int> materials(mpData->model.meshMaterial, getPartCount());
        for (std::size_t i = 0; i < mpData->looks.size(); i++)
        {
            if (std::find(materials.begin(), materials.end(), (int)i) != materials.end())
            {
                used.push_back(mpData->looks[i]);
            }
        }
        CORE_ASSERT(used.size() <= mpData->looks.size());
        return used;
    }

    void Model::wear(std::span<const SurfaceChoices> choices)
    {
        if (CORE_ASSERT(isLoaded()))
        {
            mpData->wear(choices);
        }
    }

    std::string Model::findSurface(const Ray& ray, const Matrix& transform) const
    {
        std::size_t part = 0;
        if (!cast(ray, transform, &part).isHit)
        {
            return {};
        }
        CORE_ASSERT(part < getPartCount());
        return mpData->looks[(std::size_t)mpData->model.meshMaterial[part]].name;
    }
}
