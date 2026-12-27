#pragma once

#include "Mesh.h"

namespace engine
{
    enum class PlantKind
    {
        PINE,
        BROADLEAF,
        BUSH,
        STONE, // Which grows nowhere, but goes where plants do
        FLOWERS,
        REEDS
    };
    constexpr int PLANT_KINDS = 6;
    constexpr int PLANT_SHAPES = 3; // Of each kind, so that a wood isn't all one tree

    // Plants to copy all over the place, with InstancedMesh. Each stands on the origin, about as large as real ones.
    MeshData makePlant(PlantKind kind, int shape = 0);
    // Only what's solid of it, such as a trunk, with few triangles. Empty for what can be walked through.
    MeshData makePlantSolid(PlantKind kind, int shape = 0);
    // What its leaves are like, and how the wind bends it
    Surface getPlantSurface(PlantKind kind);
    // How far apart they usually grow, in metres
    float getPlantRoom(PlantKind kind);
}
