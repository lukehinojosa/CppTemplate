#pragma once

#include <vector>

#include "Color.h"
#include "Math.h"
#include "Mesh.h"
#include "TerrainPatches.h"

namespace engine
{
    class Blockers;
    class Lighting;

    struct TerrainSettings
    {
        int resolution = 129; // Vertices per side, up to 256
        float size = 120.0f; // World width and depth, centered on the origin
        float height = 14.0f; // Peak height above y = 0
        float frequency = 0.012f;
        int octaves = 5; // Layers of noise, each finer than the last
        float lacunarity = 2.0f; // How much finer each octave is
        float gain = 0.5f; // How much weaker each octave is
        int seed = 1337;
    };

    // Fractal-noise heightmap with height-based vertex colors and smooth normals
    class Terrain
    {
    public:
        void generate(const TerrainSettings& settings);
        void unload();

        // Lit, with shadows, and right where getHeight() says it is. Skips what's out of sight, and inside renderShadows()
        // what can't shade the ground or anything on it, so things below it or past its edges don't get its shadow.
        void draw(const Lighting& lighting, Color color = WHITE);

        // Has it hide what's behind its hills, for Lighting::blockers
        void addTo(Blockers& blockers, Vector3 place = {}) const;

        // Bilinear height at a world position; 0 outside the terrain
        float getHeight(float x, float z) const;

        // For drawing all of it another way
        const Mesh& getMesh() const { return mMesh; }
        const TerrainSettings& getSettings() const { return mSettings; }
        [[nodiscard]] bool isGenerated() const { return mMesh.isLoaded(); }

    private:
        void makeHeights();
        // The height at a vertex, or the nearest one when it's past the edge
        float heightAt(int x, int z) const;
        Vector3 normalAt(int x, int z) const;
        MeshData makeMesh() const;
        void findCasters(Vector3 toSun);
        void drawPatches(const std::vector<bool>& isWanted) const;

        TerrainSettings mSettings;
        std::vector<float> mHeights;
        Mesh mMesh;
        TerrainPatches mPatches;
        std::vector<bool> mCasters; // Which patches can cast shadows from this sun
        Vector3 mCastersSun{};
    };
}
