#pragma once

#include <vector>

#include "GroundPath.h"
#include "Math.h"

namespace engine
{
    // How water runs down along a path that's been laid over the ground: how deep it is and how fast it goes everywhere along
    // it, once as much flows out as in. Places are in metres from the ground's middle.
    struct RiverCourse
    {
        struct Place
        {
            Vector2 place{};
            Vector2 way{}; // That it flows there, one long
            float far = 0.0f; // Metres along it from the first
            float bed = 0.0f; // How high its middle is
            float level = 0.0f; // And the water
            float speed = 0.0f; // Metres a second
        };
        // Where a place is along it
        struct Near
        {
            float at = -1.0f; // Between which places, or less than 0 for further off than was looked
            float away = 0.0f; // Metres from its middle
        };

        std::vector<Place> places{};
        float half = 1.0f; // Metres from its middle to its banks
        float flow = 0.0f; // Cubic metres a second
        float roughness = 0.04f; // Of its bed, after Manning
        float sunk = 0.0f; // Metres that its bed is lower than its banks
        int lip = -1; // Which place is the last on the ground, where it falls over a cliff after that

        // Between those around it
        Place read(float at) const;
        Near find(Vector2 place, float reach) const;
        // The same for all of a square of places, row by row from its corner
        std::vector<Near> findAll(Vector2 corner, float apart, int across, float reach) const;
        // What's past there is gone
        void cut(std::size_t last);
        // Has water that high stand in it from its end on, and back up it as far as it does
        void holdBack(float level);
        // How much higher its bed is so far beside its middle, in metres
        float findRise(float away) const;
        // Has it go on over a cliff from its end, bending down as water does that falls, and then level for some metres to run off
        void goOver(float drop, float level);
    };

    // With the way the path goes over ground whose points are so far apart
    RiverCourse findCourse(const GroundPath& path, const GroundWay& way, float apart, float cubicMetresASecond, float roughness);
}
