#include "engine/Terrain.h"

#include <algorithm>
#include <cmath>

#include <FastNoiseLite.h>
#include <raylib.h>

#include "core/Assert.h"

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

        // Two triangles for every square between four vertices
        std::vector<unsigned short> makeIndices(int n)
        {
            CORE_ASSERT(n >= 2);
            CORE_ASSERT(n <= 256);
            std::vector<unsigned short> indices;
            indices.reserve((std::size_t)(n - 1) * (std::size_t)(n - 1) * 6);
            for (int z = 0; z < n - 1; z++)
            {
                for (int x = 0; x < n - 1; x++)
                {
                    const unsigned short topLeft = (unsigned short)(z * n + x);
                    const unsigned short topRight = (unsigned short)(topLeft + 1);
                    const unsigned short bottomLeft = (unsigned short)((z + 1) * n + x);
                    const unsigned short bottomRight = (unsigned short)(bottomLeft + 1);
                    indices.insert(indices.end(), { topLeft, bottomLeft, topRight, topRight, bottomLeft, bottomRight });
                }
            }
            return indices;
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
        data.indices = makeIndices(n);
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
        mMesh = Mesh(makeMesh());
    }

    void Terrain::unload()
    {
        mMesh = Mesh();
        mHeights.clear();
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
