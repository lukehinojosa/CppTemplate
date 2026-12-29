#pragma once

#include "Fog.h"
#include "Math.h"
#include "Shader.h"

namespace engine
{
    struct View;

    // Where the water's surface is for an eye that's in it, or nearly
    struct WaterEye
    {
        float level = 0.0f; // How high it is right over or under the eye, in the world
        Vector2 rises{}; // And how that changes along x and z
        bool isClose = false; // So near that some of the view can be under it
        bool isIn = false;
        bool isHazy = false; // Lighting::fog is the water already, so that isn't drawn over what's in it
    };

    // What the water itself takes and gives, as light
    struct WaterColors
    {
        Vector3 color{}; // Of deep water from above
        Vector3 takes{}; // How much of each colour a metre of it takes
        Vector3 sky{}; // What comes down to it
        Vector3 sun{}; // The same on level ground
    };

    // How a WaterSheet is seen from inside the water: that's between the eye and everything else, with small things drifting in it.
    // There's a line across the lens where the surface is, and that has a shader of its own from below.
    class WaterInside
    {
    public:
        WaterInside() = default;
        ~WaterInside() { unload(); }
        WaterInside(const WaterInside&) = delete;
        WaterInside& operator=(const WaterInside&) = delete;

        // False when the graphics card can't
        [[nodiscard]] bool load();
        // Fills what's behind everything with the colour of fog, for makeFog()
        void fillBehind(const View& view, Vector3 color);
        // Has the small things go along with the water, once a frame
        void update(Vector2 flow, float seconds);

        // For the water, over everything solid. The caller tells it everything but the view and binds its pictures, and then fills that.
        Shader& getHaze() { return mHaze; }
        void aim(const View& view);
        void fill() const;
        // For the surface from below
        Shader& getBelow() { return mBelow; }
        void drawSpecks(const View& view, const WaterEye& eye, const WaterColors& colors, float exposure);

        // The same water as fog, for what can't have it drawn over it. That deep in metres is where the eye is.
        static Fog makeFog(const WaterColors& colors, float deep, float exposure);
        // How far ahead of the eye a view begins to see
        static float findNearest(const View& view);

    private:
        // Only what fillBehind() takes
        [[nodiscard]] bool loadCorners();
        void unload();
        static unsigned int connect(unsigned int buffer);

        Shader mDeep;
        Shader mHaze;
        Shader mBelow;
        Shader mSpeck;
        unsigned int mCorners = 0;
        unsigned int mOver = 0; // Vertex arrays
        unsigned int mPlaces = 0;
        unsigned int mSpecks = 0;
        Vector3 mDrifted{};
        float mSeconds = 0.0f;
        bool mHasFailed = false;
    };
}
