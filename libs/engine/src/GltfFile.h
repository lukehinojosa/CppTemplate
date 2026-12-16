#pragma once

#include <string>
#include <vector>

#include <external/cgltf.h>

#include "engine/Color.h"
#include "engine/Math.h"

// What raylib leaves out when it loads a .glb, for the engine's own files
namespace engine
{
    // A .glb with everything in it, freed with this object
    class GltfFile
    {
    public:
        explicit GltfFile(const std::string& path);
        ~GltfFile();
        GltfFile(const GltfFile&) = delete;
        GltfFile& operator=(const GltfFile&) = delete;

        [[nodiscard]] bool isLoaded() const { return mpFile != nullptr; }
        // Only when it's loaded
        const cgltf_data& get() const { return *mpFile; }

    private:
        unsigned char* mpBytes = nullptr;
        cgltf_data* mpFile = nullptr;
    };

    // The corners and triangles of everything in a mesh, as it was modelled
    struct GltfShape
    {
        std::vector<Vector3> corners;
        std::vector<int> indices;
    };
    GltfShape readShape(const cgltf_mesh& mesh);

    // Files keep colours as amounts of light, and pictures don't, so they'd look too dark as they are
    Color readLightColor(const float* pColor, float solidity);
}
