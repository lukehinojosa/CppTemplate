#pragma once

#include "GroundMesh.h"
#include "LooseSand.h"
#include "Mesh.h"

namespace engine
{
    // One tile of sand, in place of the squares of ground it covers, and just like them where nothing touched it. It has every
    // point, or every second or fourth from further off. Its edges hang down a little, which hides gaps beside coarser ones.
    MeshData makeSandMesh(const LooseSand& sand, std::size_t tile, const PaintedGround& ground, const GroundLook& look, int every);
}
