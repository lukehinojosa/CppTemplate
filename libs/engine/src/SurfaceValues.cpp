#include "SurfaceValues.h"

#include <array>

#include "RaylibResources.h"
#include "core/Assert.h"
#include "engine/Light.h"

namespace engine
{
    namespace
    {
        // The same numbers as in lit.frag.hlsl
        constexpr int HAS_METALNESS = 1;
        constexpr int HAS_BUMPS = 2;
        constexpr int HAS_ROUGHNESS = 4;
        constexpr int HAS_NOOKS = 8;
        constexpr int HAS_GLOW = 16;
        constexpr int HAS_BAKED = 32;
    }

    void sendSurface(const Shader* pShader, const Surface& surface)
    {
        const int numbers = pShader == nullptr ? -1 : findUniformInUse(*pShader, "surfaceNumbers");
        if (numbers < 0)
        {
            return;
        }
        CORE_ASSERT(surface.metalness >= 0.0f && surface.metalness <= 1.0f);
        CORE_ASSERT(surface.roughness >= 0.0f && surface.roughness <= 1.0f);
        CORE_ASSERT(surface.glowStrength >= 0.0f);
        const ::Shader shader = toRaylib(pShader);
        const std::array<float, 4> values = { surface.metalness, surface.roughness, surface.bumpiness, surface.cutout };
        SetShaderValue(shader, numbers, values.data(), SHADER_UNIFORM_VEC4);
        const Vector3 light = toLight(surface.glow, surface.glowStrength);
        const std::array<float, 4> glow = { light.x, light.y, light.z, 0.0f };
        SetShaderValue(shader, findUniformInUse(*pShader, "surfaceGlow"), glow.data(), SHADER_UNIFORM_VEC4);
        const int maps = (surface.metalnessMap.id != 0 ? HAS_METALNESS : 0) | (surface.bumpMap.id != 0 ? HAS_BUMPS : 0) |
                         (surface.roughnessMap.id != 0 ? HAS_ROUGHNESS : 0) | (surface.nooksMap.id != 0 ? HAS_NOOKS : 0) |
                         (surface.glowMap.id != 0 ? HAS_GLOW : 0) | (surface.hasBakedLight ? HAS_BAKED : 0);
        SetShaderValue(shader, findUniformInUse(*pShader, "surfaceMaps"), &maps, SHADER_UNIFORM_INT);
    }
}
