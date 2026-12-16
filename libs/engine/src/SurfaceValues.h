#pragma once

#include "engine/Mesh.h"
#include "engine/Shader.h"

// How the lit shaders are told what a surface is like
namespace engine
{
    // A shader that isn't lit has no use for it, and nothing happens
    void sendSurface(const Shader* pShader, const Surface& surface);
}
