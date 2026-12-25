#include "engine/Terrain.h"

#include <algorithm>
#include <cmath>
#include <functional>

#include <FastNoiseLite.h>
#include <raylib.h>
#include <rlgl.h>

#include "Gathering.h"
#include "RaylibResources.h"
#include "SurfaceValues.h"
#include "core/Assert.h"
#include "engine/Blockers.h"
#include "engine/FrameCosts.h"
#include "engine/Frustum.h"
#include "engine/Lighting.h"

namespace engine
{
    namespace
    {
        // Sand at the bottom, then grass, rock, and snow on the peaks
        Color colorForHeight(float t)
        {
            if (!CORE_ASSERT(std::isfinite(t)))
            {
                return BLANK;
            }

            struct Band
            {
                float start;
                Color color;
            };
            const Band bands[] = {
                { 0.00f, { 194, 178, 128, 255 } }, { 0.12f, { 90, 140, 60, 255 } },   { 0.45f, { 70, 110, 50, 255 } },
                { 0.65f, { 120, 110, 100, 255 } }, { 0.85f, { 240, 240, 245, 255 } },
            };

            for (int i = 4; i > 0; i--)
            {
                if (t >= bands[i - 1].start)
                {
                    float blend = std::clamp((t - bands[i - 1].start) / (bands[i].start - bands[i - 1].start), 0.0f, 1.0f);
                    return ColorLerp(bands[i - 1].color, bands[i].color, blend);
                }
            }
            return bands[0].color;
        }
    }

    void Terrain::makeHeights()
    {
        CORE_ASSERT(mSettings.octaves > 0);
        CORE_ASSERT(mSettings.size > 0.0f);
        FastNoiseLite noise(mSettings.seed);
        noise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
        noise.SetFractalType(FastNoiseLite::FractalType_FBm);
        noise.SetFrequency(mSettings.frequency);
        noise.SetFractalOctaves(mSettings.octaves);
        noise.SetFractalLacunarity(mSettings.lacunarity);
        noise.SetFractalGain(mSettings.gain);

        const int n = mSettings.resolution;
        CORE_ASSERT(n >= 2);
        const float step = mSettings.size / (float)(n - 1);
        const float half = mSettings.size * 0.5f;
        mHeights.assign((std::size_t)n * n, 0.0f);
        for (int z = 0; z < n; z++)
        {
            for (int x = 0; x < n; x++)
            {
                const float value = noise.GetNoise(-half + (float)x * step, -half + (float)z * step) * 0.5f + 0.5f; // Noise is -1 to 1
                mHeights[(std::size_t)z * n + x] = value * value * mSettings.height; // Squaring flattens valleys
            }
        }
    }

    float Terrain::heightAt(int x, int z) const
    {
        const int n = mSettings.resolution;
        if (!CORE_ASSERT(mHeights.size() == (std::size_t)n * n))
        {
            return 0.0f;
        }
        return mHeights[(std::size_t)std::clamp(z, 0, n - 1) * n + std::clamp(x, 0, n - 1)];
    }

    Vector3 Terrain::normalAt(int x, int z) const
    {
        if (!CORE_ASSERT(mSettings.resolution >= 2))
        {
            return Vector3();
        }
        // From how the ground falls between the neighbours on each side
        const float step = mSettings.size / (float)(mSettings.resolution - 1);
        return normalize(Vector3{ heightAt(x - 1, z) - heightAt(x + 1, z), 2.0f * step, heightAt(x, z - 1) - heightAt(x, z + 1) });
    }

    MeshData Terrain::makeMesh() const
    {
        const int n = mSettings.resolution;
        if (!CORE_ASSERT(n >= 2 && n <= 256) || !CORE_ASSERT(mSettings.size > 0.0f))
        {
            return {};
        }

        const float step = mSettings.size / (float)(n - 1);
        const float half = mSettings.size * 0.5f;
        MeshData data;
        for (int z = 0; z < n; z++)
        {
            for (int x = 0; x < n; x++)
            {
                const float h = heightAt(x, z);
                const Vector3 normal = normalAt(x, z);
                data.positions.push_back({ -half + (float)x * step, h, -half + (float)z * step });
                data.normals.push_back(normal);
                data.texturePlaces.push_back({ (float)x / (float)(n - 1), (float)z / (float)(n - 1) });

                // Steep slopes show rock whatever their height
                const Color byHeight = colorForHeight(mSettings.height > 0.0f ? h / mSettings.height : 0.0f);
                Color color = ColorLerp(byHeight, Color{ 115, 105, 95, 255 }, std::clamp((0.85f - normal.y) * 4.0f, 0.0f, 1.0f));
                color.a = 255;
                data.colors.push_back(color);
            }
        }
        data.indices = mPatches.getIndices();
        return data;
    }

    void Terrain::generate(const TerrainSettings& settings)
    {
        CORE_ASSERT(settings.size > 0.0f);
        CORE_ASSERT(settings.height >= 0.0f);
        unload();
        mSettings = settings;
        // 256 per side is the most that 16-bit mesh indices can address
        mSettings.resolution = std::clamp(settings.resolution, 2, 256);
        makeHeights();
        mPatches.make(mHeights, mSettings.resolution, mSettings.size);
        mMesh = Mesh(makeMesh());
    }

    void Terrain::unload()
    {
        mMesh = Mesh();
        mHeights.clear();
        mPatches.clear();
        mCasters.clear();
    }

    void Terrain::findCasters(Vector3 toSun)
    {
        CORE_ASSERT(isGenerated());
        const bool isSameSun = toSun.x == mCastersSun.x && toSun.y == mCastersSun.y && toSun.z == mCastersSun.z;
        if (isSameSun && !mCasters.empty())
        {
            return;
        }
        mCasters = mPatches.findCasters(toSun);
        mCastersSun = toSun;
        CORE_ASSERT(mCasters.size() == mPatches.getPatches().size());
    }

    void Terrain::drawPatches(const std::vector<bool>& isWanted) const
    {
        const std::vector<TerrainPatches::Patch>& patches = mPatches.getPatches();
        CORE_ASSERT(!patches.empty());
        if (!CORE_ASSERT(isWanted.size() == patches.size()) || !rlEnableVertexArray(mMesh.getData()->mesh.vaoId))
        {
            return;
        }
        // Patches that follow each other are drawn together
        int first = 0;
        int count = 0;
        for (std::size_t i = 0; i <= patches.size(); i++)
        {
            if (i < patches.size() && isWanted[i])
            {
                first = count == 0 ? patches[i].firstIndex : first;
                count += patches[i].indexCount;
            }
            else if (count > 0)
            {
                rlDrawVertexArrayElements(first, count, nullptr);
                count = 0;
            }
        }
        rlDisableVertexArray();
    }

    void Terrain::draw(const Lighting& lighting, Color color)
    {
        const CostPart part("Ground");
        if (!CORE_ASSERT(isGenerated()) || !CORE_ASSERT(lighting.getShader().isLoaded()))
        {
            return;
        }
        if (Gathering* pGathering = Gathering::getCurrent())
        {
            pGathering->addGround(*this, mMesh.getData()->mesh, lighting, color);
            return;
        }
        const Matrix toWorld = rlGetMatrixTransform();
        const Matrix toPicture = toWorld * rlGetMatrixModelview() * rlGetMatrixProjection();
        std::vector<bool> isWanted;
        const Frustum frustum(toPicture);
        for (const TerrainPatches::Patch& patch : mPatches.getPatches())
        {
            isWanted.push_back(frustum.canSee(patch.center, patch.radius) && !lighting.isHidden(patch.box, toWorld));
        }
        if (lighting.isSunCasting())
        {
            findCasters(normalize(lighting.sun.direction));
            std::transform(isWanted.begin(), isWanted.end(), mCasters.begin(), isWanted.begin(), std::logical_and<>());
        }
        if (std::find(isWanted.begin(), isWanted.end(), true) == isWanted.end())
        {
            return;
        }

        rlDrawRenderBatchActive();
        const int slot = 0;
        const float tint[4] = { (float)color.r / 255.0f, (float)color.g / 255.0f, (float)color.b / 255.0f, (float)color.a / 255.0f };
        const ::Shader shader = toRaylib(&lighting.getShader());
        SetShaderValueMatrix(shader, shader.locs[SHADER_LOC_MATRIX_MVP], toPicture);
        SetShaderValueMatrix(shader, shader.locs[SHADER_LOC_MATRIX_MODEL], toWorld);
        SetShaderValueMatrix(shader, shader.locs[SHADER_LOC_MATRIX_NORMAL], makeIdentity());
        SetShaderValue(shader, shader.locs[SHADER_LOC_COLOR_DIFFUSE], tint, SHADER_UNIFORM_VEC4);
        SetShaderValue(shader, shader.locs[SHADER_LOC_MAP_DIFFUSE], &slot, SHADER_UNIFORM_INT);
        sendSurface(&lighting.getShader(), { .roughness = 0.9f });
        rlEnableShader(shader.id);
        rlActiveTextureSlot(slot);
        rlEnableTexture(rlGetTextureIdDefault());
        drawPatches(isWanted);
        rlDisableTexture();
        rlDisableShader();
    }

    void Terrain::addTo(Blockers& blockers, Vector3 place) const
    {
        if (!CORE_ASSERT(isGenerated()))
        {
            return;
        }
        blockers.addGround(mHeights, mSettings.resolution, mSettings.size, place);
        CORE_ASSERT(blockers.getCount() > 0);
    }

    float Terrain::getHeight(float x, float z) const
    {
        if (!CORE_ASSERT(mSettings.size > 0.0f) || !CORE_ASSERT(std::isfinite(x) && std::isfinite(z)))
        {
            return 0.0f;
        }
        if (mHeights.empty())
        {
            return 0.0f;
        }

        const int n = mSettings.resolution;
        const float half = mSettings.size * 0.5f;
        float gx = (x + half) / mSettings.size * (float)(n - 1);
        float gz = (z + half) / mSettings.size * (float)(n - 1);
        if (gx < 0.0f || gz < 0.0f || gx > (float)(n - 1) || gz > (float)(n - 1))
        {
            return 0.0f;
        }

        int x0 = std::min((int)gx, n - 2);
        int z0 = std::min((int)gz, n - 2);
        float fx = gx - (float)x0;
        float fz = gz - (float)z0;
        float h00 = mHeights[(std::size_t)z0 * n + x0];
        float h10 = mHeights[(std::size_t)z0 * n + x0 + 1];
        float h01 = mHeights[(std::size_t)(z0 + 1) * n + x0];
        float h11 = mHeights[(std::size_t)(z0 + 1) * n + x0 + 1];
        return lerp(lerp(h00, h10, fx), lerp(h01, h11, fx), fz);
    }
}
