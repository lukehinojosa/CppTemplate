#include "GltfFile.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <span>

#include <raylib.h>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        void addPrimitive(const cgltf_primitive& primitive, GltfShape& shape)
        {
            const std::span<const cgltf_attribute> attributes(primitive.attributes, primitive.attributes_count);
            const auto it = std::find_if(attributes.begin(), attributes.end(),
                                         [](const cgltf_attribute& attribute) { return attribute.type == cgltf_attribute_type_position; });
            if (primitive.type != cgltf_primitive_type_triangles || it == attributes.end())
            {
                return;
            }
            const int first = (int)shape.corners.size();
            for (cgltf_size i = 0; i < it->data->count; i++)
            {
                std::array<float, 3> place{};
                const bool isRead = cgltf_accessor_read_float(it->data, i, place.data(), place.size()) != 0;
                CORE_ASSERT(isRead);
                shape.corners.push_back({ place[0], place[1], place[2] });
            }
            const cgltf_size count = primitive.indices != nullptr ? primitive.indices->count : it->data->count;
            CORE_ASSERT(count % 3 == 0);
            for (cgltf_size i = 0; i < count; i++)
            {
                const cgltf_size index = primitive.indices != nullptr ? cgltf_accessor_read_index(primitive.indices, i) : i;
                shape.indices.push_back(first + (int)index);
            }
        }
    }

    GltfFile::GltfFile(const std::string& path)
    {
        int size = 0;
        mpBytes = LoadFileData(path.c_str(), &size);
        if (mpBytes == nullptr || !CORE_ASSERT(size > 0))
        {
            return;
        }
        const cgltf_options options{};
        cgltf_data* pFile = nullptr;
        if (cgltf_parse(&options, mpBytes, (cgltf_size)size, &pFile) != cgltf_result_success)
        {
            TraceLog(LOG_WARNING, "GLTF: couldn't read %s", path.c_str());
            return;
        }
        CORE_ASSERT(pFile != nullptr);
        // Only what's inside the one file
        if (pFile->file_type != cgltf_file_type_glb || cgltf_load_buffers(&options, pFile, path.c_str()) != cgltf_result_success ||
            cgltf_validate(pFile) != cgltf_result_success)
        {
            TraceLog(LOG_WARNING, "GLTF: %s isn't a whole .glb", path.c_str());
            cgltf_free(pFile);
            return;
        }
        mpFile = pFile;
    }

    GltfFile::~GltfFile()
    {
        cgltf_free(mpFile);
        UnloadFileData(mpBytes);
    }

    GltfShape readShape(const cgltf_mesh& mesh)
    {
        GltfShape shape;
        CORE_ASSERT(mesh.primitives_count > 0);
        for (const cgltf_primitive& primitive : std::span(mesh.primitives, mesh.primitives_count))
        {
            addPrimitive(primitive, shape);
        }
        const int corners = (int)shape.corners.size();
        const bool isWhole = std::all_of(shape.indices.begin(), shape.indices.end(), [corners](int index) { return index >= 0 && index < corners; });
        CORE_ASSERT(isWhole);
        return isWhole ? shape : GltfShape{};
    }

    Color readLightColor(const float* pColor, float solidity)
    {
        CORE_ASSERT(pColor != nullptr);
        CORE_ASSERT(solidity >= 0.0f);
        const auto part = [](float light)
        {
            const float amount = std::clamp(light, 0.0f, 1.0f);
            const float shown = amount <= 0.0031308f ? amount * 12.92f : 1.055f * std::pow(amount, 1.0f / 2.4f) - 0.055f;
            return (unsigned char)std::lround(shown * 255.0f);
        };
        return { part(pColor[0]), part(pColor[1]), part(pColor[2]), (unsigned char)std::lround(std::min(solidity, 1.0f) * 255.0f) };
    }
}
