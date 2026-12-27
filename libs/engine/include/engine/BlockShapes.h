#pragma once

#include "Mesh.h"

namespace engine
{
    // Simple solid shapes to build levels from, a metre each way about their middle, that go up towards -z
    MeshData makeRamp();
    MeshData makeStairs(int steps);
    // How many steps stairs of that height need for anyone to walk up them
    int countStairs(float height);
}
