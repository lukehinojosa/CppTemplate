#pragma once

#include <array>
#include <cstddef>
#include <span>

#include <core/FixedVector.h>

#include "Camera.h"
#include "Light.h"
#include "Math.h"
#include "Shader.h"
#include "TextureHandle.h"

namespace engine
{
    // Shadows from everything but the sun, for Lighting. One large picture is shared out between the lights: a spot or a
    // panel gets one part of it, and the others six, which together see every way.
    class LightShadows
    {
    public:
        static constexpr std::size_t MOST = 8; // Lights at once, the same number as in lights.hlsli

        void unload();
        // 0 has none. Does nothing when it's that already.
        void setSize(int size);
        int getSize() const { return mSize; }

        // Picks the lights nearest to a spot, and gives how many pictures to draw
        [[nodiscard]] std::size_t start(std::span<const Light> lights, Vector3 around);
        // Between these, everything drawn goes into that picture
        void beginPicture(std::size_t picture);
        void endPicture();

        // Which of the shader's places a light has, or -1
        int findPlace(std::size_t light) const;
        void upload(Shader& shader) const;
        void bind(int slot) const;

    private:
        struct Picture
        {
            Camera3D camera{};
            int x = 0; // In the large picture, in its pixels
            int y = 0;
            int size = 0;
            float furthest = 0.0f;
        };
        struct Place
        {
            std::size_t light = 0;
            Vector4 home{}; // Where the shader finds it
        };

        void addSix(const Light& light, int x, int y);
        void addOne(const Light& light, int x, int y);
        [[nodiscard]] bool add(std::span<const Light> lights, std::size_t light, std::array<int, 4>& used);

        TargetHandle mMap{};
        int mSize = 0;
        core::FixedVector<Picture, MOST * 6> mPictures;
        core::FixedVector<Place, MOST> mPlaces;
    };
}
