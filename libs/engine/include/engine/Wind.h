#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include "Math.h"

namespace engine
{
    class ComputeShader;
    class Shader;

    // The wind at one height, such as the fast and steady one that airliners fly in
    struct WindLayer
    {
        float height = 1000.0f; // Metres over Wind::floor
        Vector3 direction = { 1.0f, 0.0f, 0.0f };
        float speed = 10.0f;
        float gusts = 0.0f; // Smoother than near the ground, as there's less in the way
    };

    // One wind for everything outdoors. Gusts drift across the ground with it, and whatever asks about the same place gets
    // the same answer, in the game or in a shader that includes wind.hlsli: Lighting::pWind bends InstancedMesh copies
    // with Surface::sway, and Effects::setWind() carries particles.
    class Wind
    {
    public:
        Vector3 direction = { 1.0f, 0.0f, 0.35f }; // Where it blows to, along the ground
        float speed = 4.0f; // Metres a second: 2 stirs leaves, 6 moves branches, 12 whole trees and 20 is a gale
        float gusts = 0.5f; // How much it comes and goes, from 0 for steady to 1

        // Other winds higher up, from the lowest to the highest, up to MOST_LAYERS of them. It turns smoothly from each to
        // the next, starting with the one above at the floor, and stays the same past the last.
        static constexpr std::size_t MOST_LAYERS = 4; // The same number as in wind_values.hlsli
        std::vector<WindLayer> layers;
        float floor = 0.0f; // How high up in the game the ground is

        // How far apart gusts are, in metres. It starts their pattern again.
        void setGustSize(float metres);

        // Once a frame, or in each fixed step
        void update(float dt);
        // See Game::onOriginMoved()
        void moveOrigin(Vector3 by);

        // How fast the air is moving at a place, in metres a second
        Vector3 getAt(Vector3 place) const;
        // The same without the gusts, for what's too large to feel them
        Vector3 getSteady(float height) const { return getBlowing(height).steady; }
        // From -1 in a lull to 1 in a strong gust
        float getGust(Vector3 place) const;

        // Leans something standing at a place over, much as shaders bend it. The top is how tall it is before its transform,
        // and moved is for what pushTransform() adds to that.
        Matrix lean(const Matrix& place, float top, float sway, Vector3 moved = {}) const;

        // Seconds it has blown for
        float getTime() const { return mTime; }
        // For shaders of your own that include wind.hlsli
        void upload(Shader& shader) const;
        void upload(ComputeShader& shader) const;

    private:
        template<typename T> void tell(T& shader) const;

        static constexpr std::size_t WAVES = 8; // The same number as in wind.hlsli

        // Adds up the gusts at a place, along the wind and across it
        Vector2 addWaves(Vector3 place) const;
        // Along the ground, and how gusty
        struct Blowing
        {
            Vector3 steady{};
            float gusts = 0.0f;
        };
        Blowing getBlowing(float height) const;

        // Each is which way and how tightly it's spaced, how far along it is, and how much it counts
        std::array<Vector4, WAVES> mWaves = makeWaves(45.0f);
        static std::array<Vector4, WAVES> makeWaves(float size);
        float mTime = 0.0f;
    };
}
