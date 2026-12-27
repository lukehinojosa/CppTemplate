#pragma once

#include <array>

#include "Mesh.h"
#include "PaintedGround.h"
#include "Texture.h"

namespace engine
{
    // Pictures of grass, soil, rock, sand and snow from up close, which repeat every so often, for Surface::pPainted. They're
    // worked out rather than read from files, and only say how light and how bumpy each part is, so games choose the colors.
    class GroundPictures
    {
    public:
        static constexpr int SIZE = 512; // Pixels each way
        static constexpr float TILE = 2.5f; // Metres that each covers

        // How steep it is along x and z, how light, and how high
        static Image make(GroundSurface surface, int size = SIZE);

        // Makes them all, which takes a moment. The work needs no window, so a Loader can do it.
        void prepare();
        // Once that's done, with a window
        [[nodiscard]] bool finish();
        [[nodiscard]] bool isLoaded() const { return mTextures.back().isLoaded(); }
        const Texture& get(GroundSurface surface) const { return mTextures[(std::size_t)surface]; }

        // The color each usually has, and how rough it is
        static Color getUsualColor(GroundSurface surface);
        static float getRoughness(GroundSurface surface);

    private:
        std::array<Image, GROUND_SURFACES> mImages;
        std::array<Texture, GROUND_SURFACES> mTextures;
    };
}
