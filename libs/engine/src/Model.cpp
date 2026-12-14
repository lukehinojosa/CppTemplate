#include "engine/Model.h"

#include <algorithm>

#include "RaylibResources.h"
#include "core/Assert.h"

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
        }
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
        if (!CORE_ASSERT(isLoaded()))
        {
            return;
        }
        const ::Model& model = mpData->model;
        for (int i = 0; i < model.meshCount; i++)
        {
            const ::Material& from = model.materials[model.meshMaterial[i]];
            MaterialMaps maps{};
            std::copy_n(from.maps, maps.size(), maps.begin());
            maps[MATERIAL_MAP_DIFFUSE].color = mix(maps[MATERIAL_MAP_DIFFUSE].color, tint);
            ::Material material = from;
            material.shader = toRaylib(&shader);
            material.maps = maps.data();
            DrawMesh(model.meshes[i], material, model.transform * transform);
        }
    }
}
