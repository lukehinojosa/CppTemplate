#include "engine/Terrain.h"

#include <algorithm>
#include <cmath>

#include <FastNoiseLite.h>
#include <raylib.h>
#include <raymath.h>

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

        // raylib frees a mesh's arrays itself, so they have to come from it
        template <typename T> T* allocate(int count)
        {
            CORE_ASSERT(count > 0);
            return (T*)MemAlloc((unsigned int)((std::size_t)count * sizeof(T)));
        }

        // Two triangles for every square between four vertices
        void fillIndices(int n, unsigned short* pIndices)
        {
            if (!CORE_ASSERT(n >= 2))
            {
                return;
            }
            if (!CORE_ASSERT(pIndices != nullptr) || !CORE_ASSERT(n <= 256))
            {
                return;
            }
            for (int z = 0; z < n - 1; z++)
            {
                for (int x = 0; x < n - 1; x++)
                {
                    const unsigned short topLeft = (unsigned short)(z * n + x);
                    const unsigned short topRight = (unsigned short)(topLeft + 1);
                    const unsigned short bottomLeft = (unsigned short)((z + 1) * n + x);
                    const unsigned short bottomRight = (unsigned short)(bottomLeft + 1);
                    const unsigned short square[6] = { topLeft, bottomLeft, topRight, topRight, bottomLeft, bottomRight };
                    std::copy_n(square, 6, pIndices + ((std::size_t)z * (n - 1) + x) * 6);
                }
            }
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
        return Vector3Normalize({ heightAt(x - 1, z) - heightAt(x + 1, z), 2.0f * step, heightAt(x, z - 1) - heightAt(x, z + 1) });
    }

    Mesh Terrain::makeMesh() const
    {
        if (!CORE_ASSERT(mSettings.resolution >= 2 && mSettings.resolution <= 256) || !CORE_ASSERT(mSettings.size > 0.0f))
        {
            return Mesh();
        }

        const int n = mSettings.resolution;
        const float step = mSettings.size / (float)(n - 1);
        const float half = mSettings.size * 0.5f;
        Mesh mesh{};
        mesh.vertexCount = n * n;
        mesh.triangleCount = (n - 1) * (n - 1) * 2;
        mesh.vertices = allocate<float>(mesh.vertexCount * 3);
        mesh.normals = allocate<float>(mesh.vertexCount * 3);
        mesh.texcoords = allocate<float>(mesh.vertexCount * 2);
        mesh.colors = allocate<unsigned char>(mesh.vertexCount * 4);
        mesh.indices = allocate<unsigned short>(mesh.triangleCount * 3);
        if (!CORE_ASSERT(mesh.vertices != nullptr && mesh.normals != nullptr && mesh.texcoords != nullptr) ||
            !CORE_ASSERT(mesh.colors != nullptr && mesh.indices != nullptr))
        {
            UnloadMesh(mesh);
            return Mesh{};
        }

        for (int z = 0; z < n; z++)
        {
            for (int x = 0; x < n; x++)
            {
                const int vertex = z * n + x;
                const float h = heightAt(x, z);
                const Vector3 position = { -half + (float)x * step, h, -half + (float)z * step };
                const Vector3 normal = normalAt(x, z);
                std::copy_n(&position.x, 3, mesh.vertices + vertex * 3);
                std::copy_n(&normal.x, 3, mesh.normals + vertex * 3);
                mesh.texcoords[vertex * 2] = (float)x / (float)(n - 1);
                mesh.texcoords[vertex * 2 + 1] = (float)z / (float)(n - 1);

                // Steep slopes show rock whatever their height
                const Color byHeight = colorForHeight(mSettings.height > 0.0f ? h / mSettings.height : 0.0f);
                Color color = ColorLerp(byHeight, Color{ 115, 105, 95, 255 }, std::clamp((0.85f - normal.y) * 4.0f, 0.0f, 1.0f));
                color.a = 255;
                std::copy_n(&color.r, 4, mesh.colors + vertex * 4);
            }
        }
        fillIndices(n, mesh.indices);
        return mesh;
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
        Mesh mesh = makeMesh();
        UploadMesh(&mesh, false);
        mModel = LoadModelFromMesh(mesh);
    }

    void Terrain::unload()
    {
        if (mModel.meshCount > 0)
        {
            UnloadModel(mModel);
            mModel = Model{};
        }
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
        return Lerp(Lerp(h00, h10, fx), Lerp(h01, h11, fx), fz);
    }
}
