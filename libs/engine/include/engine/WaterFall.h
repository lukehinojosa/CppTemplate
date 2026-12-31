#pragma once

#include <vector>

#include "Color.h"
#include "Math.h"
#include "Shader.h"
#include "View.h"

namespace engine
{
    class Lighting;

    // Water that falls over an edge, down to where it lands: sheets that come apart into strands on their way, and the spray
    // they throw up. Its shaders work out where all of it is, so it looks the same without compute shaders.
    class WaterFall
    {
    public:
        struct Shape
        {
            Vector3 lip{}; // The middle of its surface right at the edge, in the world
            Vector2 way{ 1.0f, 0.0f }; // That it goes, one long
            float half = 1.0f; // Metres from its middle to its sides
            float speed = 1.0f; // Metres a second that it leaves with
            float deep = 0.1f; // Metres
            float down = 1.0f; // Metres to where it lands
            float seen = 0.5f; // Metres past the edge until it's drawn whole, as a WaterSheet goes on for so long
            float sprays = 1.0f; // How much spray there is, from 0 to 1
        };
        // Where it comes down, that far beside its middle as a share of its half, and how long it takes to
        static Vector3 findLanding(const Shape& shape, float aside);
        static float findSeconds(const Shape& shape);
        // How fast it lands, in metres a second, and how much of it does, in cubic metres a second
        static float findLandingSpeed(const Shape& shape);
        static float findAmount(const Shape& shape);

        WaterFall() = default;
        ~WaterFall() { unload(); }
        WaterFall(const WaterFall&) = delete;
        WaterFall& operator=(const WaterFall&) = delete;

        // Once a frame while it falls
        void pass(float seconds);
        // After the water that it lands in
        void draw(const View& view, const Shape& shape, Color color, const Lighting& lighting);

    private:
        void unload();
        [[nodiscard]] bool load();
        void tell(Shader& shader, const View& view, const Shape& shape, Color color, const Lighting& lighting) const;

        Shader mDraw;
        Shader mDrawFull;
        unsigned int mArray = 0; // Of vertices
        unsigned int mBuffer = 0;
        float mSeconds = 0.0f;
        bool mHasFailed = false;
    };
}
