#pragma once

#include <array>

#include "ComputeShader.h"
#include "Math.h"
#include "Texture.h"

namespace engine
{
    // What water does to the light on things under it, which Water works out. Several may be in sight at once.
    struct WaterShade
    {
        static constexpr int MOST = 4;

        struct One
        {
            TextureHandle light{}; // How high it is and how large waves gather light
            Vector4 place{}; // What water_light_values.hlsli has
            Vector3 takes{}; // How much of each colour a metre of it takes
            float strength = 1.0f; // Of the pattern, from 0 for none
            int onto = 0; // How many others it runs into one after another, as it fades over those
        };
        std::array<One, MOST> all{};
        int count = 0;
        TextureHandle pattern{}; // How small waves gather it
        TextureHandle shared{}; // All of theirs side by side, once there are several

        [[nodiscard]] bool isAny() const { return count > 0 && all[0].light.id != 0 && pattern.id != 0; }
        // The picture that has one's own in it, and where in that
        const TextureHandle& getLight() const { return shared.id != 0 ? shared : all[0].light; }
        Vector4 findTile(int which) const;
    };

    // Puts the light under several waters into one picture, as shaders have no room for more
    class WaterTiles
    {
    public:
        // Each time another one was added
        void gather(WaterShade& shade);

    private:
        [[nodiscard]] bool prepare(int wide);

        ComputeShader mCopy;
        ComputePicture mPicture;
        int mWide = 0; // Pixels of each
        bool mHasFailed = false;
    };
}
