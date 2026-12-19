#pragma once

#include <array>
#include <string>
#include <vector>

#include "Light.h"
#include "Math.h"
#include "TextureHandle.h"

namespace engine
{
    // A picture of a whole sky, for Sky::setPicture(). It goes once all the way round, so it's twice as wide as it's high:
    // sites call it an HDRI, or equirectangular. The best are .hdr files, which know how bright things really were.
    class SkyPicture
    {
    public:
        SkyPicture() = default;
        ~SkyPicture();
        SkyPicture(const SkyPicture&) = delete;
        SkyPicture& operator=(const SkyPicture&) = delete;

        // False when it can't be read. Before the window opens it's only for asking about, such as for tests.
        [[nodiscard]] bool load(const std::string& path);
        // The same in two parts: any thread can read it, then the main one calls finish()
        [[nodiscard]] bool read(const std::string& path);
        [[nodiscard]] bool finish();
        void unload();

        [[nodiscard]] bool isLoaded() const { return !mSmall.empty(); }
        // Roughly how much light comes from a direction, leaving out the sun itself
        Vector3 look(Vector3 direction) const;
        // Whether the sun shows in it. Then getSun() is a sun in the same place and as bright, to cast its shadows.
        [[nodiscard]] bool hasSun() const { return mSun.intensity > 0.0f; }
        const SunLight& getSun() const { return mSun; }

        const TextureHandle& getPicture() const { return mPicture; }

    private:
        void shrink();
        void findSun();

        std::vector<Vector3> mPixels; // Amounts of light, until the graphics card has them
        int mWidth = 0;
        int mHeight = 0;
        std::vector<Vector3> mSmall;
        SunLight mSun{ .intensity = 0.0f };
        TextureHandle mPicture{};
    };
}
