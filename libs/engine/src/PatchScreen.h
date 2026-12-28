#pragma once

#include <array>
#include <cstddef>

#include "LightPatches.h"
#include "engine/ComputeShader.h"
#include "engine/TextureHandle.h"

namespace engine
{
    // Puts the patches' light on the screen, for each eye. It's read at half the size, evened out, and brought to the full
    // size along the edges of things. Nothing is kept from earlier frames, as the patches have settled already, so nothing
    // lags behind when the eye moves.
    class PatchScreen
    {
    public:
        static constexpr std::size_t MOST_EYES = 2;

        // Once rays can be followed, after LightPatches::run(). False when there's no room.
        [[nodiscard]] bool run(const LightPatches& patches, const LightPatches::Sight& sight, std::size_t eye);
        // Twice as high as what's seen: the light, then above it which way most of it comes from
        const TextureHandle& get(std::size_t eye) const;
        void unload();

    private:
        [[nodiscard]] bool fit(int width, int height, std::size_t eye);

        ComputeShader mShow;
        ComputeShader mEven;
        ComputeShader mFill;
        ComputePicture mLight; // These four are half the size each way
        ComputePicture mShape;
        ComputePicture mEvenLight;
        ComputePicture mEvenShape;
        std::array<ComputePicture, MOST_EYES> mShown;
        bool mHasFailed = false;
    };
}
