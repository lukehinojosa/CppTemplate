#include "SurfaceValues.h"

#include <algorithm>
#include <array>
#include <tuple>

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

        void sendPainted(const Shader& shader, const PaintedSurfaces& painted)
        {
            const int layers = findUniformInUse(shader, "paintLayers");
            if (layers < 0)
            {
                return;
            }
            std::array<Vector4, std::tuple_size_v<decltype(painted.layers)>> values{};
            for (std::size_t i = 0; i < values.size(); i++)
            {
                const Vector3 light = toLight(painted.layers[i].color, 1.0f);
                values[i] = { light.x, light.y, light.z, painted.layers[i].roughness };
            }
            CORE_ASSERT(painted.tile > 0.0f);
            CORE_ASSERT(painted.grassShade >= 0.0f);
            SetShaderValueV(toRaylib(&shader), layers, values.data(), SHADER_UNIFORM_VEC4, (int)values.size());
            const Vector4 look = { 1.0f / painted.tile, painted.grassShade, painted.grassSkyLight - 1.0f, painted.grassThrough };
            SetShaderValue(toRaylib(&shader), findUniformInUse(shader, "paintLook"), &look, SHADER_UNIFORM_VEC4);
            const PaintedSurfaces::Sand& sand = painted.sand;
            const bool hasMap = sand.map.id != 0 && CORE_ASSERT(sand.size > 0.0f);
            const std::array<Vector4, 2> places = { { { sand.middle.x, sand.middle.y, sand.covers.x, sand.covers.y },
                                                      { hasMap ? 1.0f / sand.size : 0.0f, sand.size * 0.5f, sand.windWay.x, sand.windWay.y } } };
            SetShaderValueV(toRaylib(&shader), findUniformInUse(shader, "paintSand"), places.data(), SHADER_UNIFORM_VEC4, (int)places.size());
        }
    }

    void sendSurface(const Shader* pShader, const Surface& surface)
    {
        // Either will do, as grass on headsets has no use for how rough it is
        const int numbers = pShader == nullptr ? -1 : findUniformInUse(*pShader, "surfaceNumbers");
        const int glows = pShader == nullptr ? -1 : findUniformInUse(*pShader, "surfaceGlow");
        if (numbers < 0 && glows < 0)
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
        CORE_ASSERT(surface.translucency >= 0.0f && surface.translucency <= 1.0f);
        const std::array<float, 4> glow = { light.x, light.y, light.z, surface.translucency };
        SetShaderValue(shader, glows, glow.data(), SHADER_UNIFORM_VEC4);
        CORE_ASSERT(surface.shine >= 0.0f && surface.shine <= 1.0f);
        const float dullness = 1.0f - surface.shine;
        SetShaderValue(shader, findUniformInUse(*pShader, "surfaceDullness"), &dullness, SHADER_UNIFORM_FLOAT);
        CORE_ASSERT(surface.skyLight >= 0.0f);
        const float moreSky = surface.skyLight - 1.0f;
        SetShaderValue(shader, findUniformInUse(*pShader, "surfaceMoreSky"), &moreSky, SHADER_UNIFORM_FLOAT);
        CORE_ASSERT(surface.wet.amount >= 0.0f && surface.wet.amount <= 1.0f);
        const std::array<float, 4> wet = { surface.wet.way.x, surface.wet.way.y, surface.wet.way.z, -surface.wet.level };
        SetShaderValue(shader, findUniformInUse(*pShader, "surfaceWet"), wet.data(), SHADER_UNIFORM_VEC4);
        SetShaderValue(shader, findUniformInUse(*pShader, "surfaceWetness"), &surface.wet.amount, SHADER_UNIFORM_FLOAT);
        const Surface::Raised& raised = surface.raised;
        CORE_ASSERT(raised.height >= 0.0f && raised.bottomLight >= 0.0f && raised.mostSteps >= 0);
        const std::array<float, 4> raise = { raised.height, raised.bottomLight, raised.swept, (float)surface.bumpMap.width * (raised.picksRepeats ? 0.25f : 1.0f) };
        SetShaderValue(shader, findUniformInUse(*pShader, "surfaceRaise"), raise.data(), SHADER_UNIFORM_VEC4);
        const std::array<float, 4> bend = { raised.lean.x, raised.lean.y, raised.gusts, (float)raised.mostSteps };
        SetShaderValue(shader, findUniformInUse(*pShader, "surfaceBend"), bend.data(), SHADER_UNIFORM_VEC4);
        const float around = raised.picksRepeats ? (float)Surface::Raised::COMES_ROUND : 1.0f;
        const std::array<float, 4> detail = { std::max(raised.reach, 0.1f), around, 0.0f, (float)raised.steps.width / around };
        SetShaderValue(shader, findUniformInUse(*pShader, "surfaceDetail"), detail.data(), SHADER_UNIFORM_VEC4);
        const int maps = (surface.metalnessMap.id != 0 && raised.steps.id == 0 ? HAS_METALNESS : 0) | (surface.bumpMap.id != 0 ? HAS_BUMPS : 0) |
                         (surface.roughnessMap.id != 0 ? HAS_ROUGHNESS : 0) | (surface.nooksMap.id != 0 ? HAS_NOOKS : 0) |
                         (surface.glowMap.id != 0 ? HAS_GLOW : 0) | (surface.hasBakedLight ? HAS_BAKED : 0);
        SetShaderValue(shader, findUniformInUse(*pShader, "surfaceMaps"), &maps, SHADER_UNIFORM_INT);
        if (surface.pPainted != nullptr)
        {
            sendPainted(*pShader, *surface.pPainted);
        }
    }
}
