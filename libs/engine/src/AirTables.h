#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include "engine/Math.h"

namespace engine
{
    struct Atmosphere;

    // What an Atmosphere does to light, worked out once into small tables that looking up in is quick, for Sky and its
    // shaders. air.hlsli reads the same tables the same way. Heights and distances here are in kilometres.
    class AirTables
    {
    public:
        static constexpr float METRES = 1000.0f; // In each of them
        static constexpr int HEIGHTS = 256; // The same numbers as in air.hlsli
        static constexpr int ROWS = 3;
        static constexpr int WAYS = 192;
        static constexpr int WAY_HEIGHTS = 48;
        static constexpr int SPREAD_WAYS = 32;
        static constexpr int SPREAD_HEIGHTS = 16;
        static constexpr int SHEET_HEIGHT = ROWS + WAY_HEIGHTS; // Of one picture as wide as HEIGHTS with all three in it

        // What each kilometre of it does at a height
        struct Air
        {
            Vector3 even{}; // Scattered as clear air does
            Vector3 forward{}; // Scattered as haze does
            Vector3 all{}; // Lost in any way
            float forwards = 0.0f;
        };

        void make(const Atmosphere& atmosphere);
        // Only what's needed for followSun()
        void makeHeights(const Atmosphere& atmosphere);
        [[nodiscard]] bool areMade() const { return !mSpread.empty(); }

        Air getAir(float height) const;
        // How much sunlight reaches a height, with the sun this far up from level as a sine
        Vector3 followSun(float height, float sunUp) const;
        // The same, from the table
        Vector3 getSun(float height, float sunUp) const;
        // Light that has been scattered many times, from all around
        Vector3 getSpread(float height, float sunUp) const;
        // What's seen from a height, for sunlight of 1 that comes straight down
        Vector3 look(float height, Vector3 way, Vector3 sun) const;

        float getRadius() const { return mRadius; }
        float getTop() const { return mTop; }
        // That picture, for the graphics card
        std::vector<Vector3> makeSheet() const;
        float getForwards() const { return mForwards; }

    private:
        // A way from somewhere, and where its sun is
        struct Ray
        {
            float height = 0.0f;
            float up = 0.0f;
            float sunUp = 0.0f;
            float towardsSun = 0.0f;
        };
        struct Followed
        {
            Vector3 light{};
            Vector3 carried{}; // Light scattered on the way if it came evenly from everywhere
            Vector3 through = { 1.0f, 1.0f, 1.0f };
        };
        enum class Light
        {
            ONCE, // Straight from the sun, sent all around alike
            ALL
        };
        Followed follow(const Ray& ray, float far, int steps, Light kind) const;
        float findGround(float height, float up) const; // How far, or less than 0 when it misses
        float findTop(float height, float up) const;
        float getHeight(float height, float up, float far) const;
        float getShown(float height, float sunUp) const; // How much of the sun is over the horizon
        Vector3 followOut(float height, float up) const;
        // From above the air, moves to where it comes in, or says no when it never does
        [[nodiscard]] bool enter(Ray& ray) const;
        Vector3 gather(float height, float sunUp) const;
        void makeSuns();

        std::array<Air, HEIGHTS> mAir{};
        std::vector<Vector3> mSuns;
        std::vector<Vector3> mSpread;
        Vector3 mGround{};
        float mForwards = 0.0f;
        float mRadius = 0.0f;
        float mTop = 0.0f;
        float mSunSize = 0.0f; // Half its width, as an angle
    };
}
