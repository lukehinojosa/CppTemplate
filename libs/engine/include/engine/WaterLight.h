#pragma once

#include <array>
#include <cstddef>

#include "ComputeBuffer.h"
#include "ComputeShader.h"
#include "Math.h"
#include "Texture.h"

namespace engine
{
    class WaterSurface;
    struct WaterShade;

    // The small waves on water, as a picture that repeats, and the bright lines they throw on what's under them. WaterSheet has
    // one, and gives what it finds to Lighting for everything else.
    class WaterLight
    {
    public:
        static constexpr float WIDE = 2.5f; // Metres until the small waves repeat, as in water_ripples.hlsli

        // Once a frame before anything is drawn, with which way they mostly go and what has passed. False where there are no
        // compute shaders.
        [[nodiscard]] bool prepare(Vector2 way, float strength, float seconds);
        // How high water that flows is, as WaterSheet shows it, and how its large waves gather light. Otherwise it's still.
        void follow(const WaterSurface& water, const ComputeBuffer& shown);
        void beStill() { mIsFlowing = false; }

        [[nodiscard]] bool isReady() const { return mIsReady; }
        const TextureHandle& getRipples() const { return mRipples.getHandle(); }
        // How long the small waves have gone on for, in seconds
        float getSeconds() const { return mSeconds; }
        [[nodiscard]] bool isFlowing() const { return mIsFlowing; }
        // The pictures, for water of this size around a place, unless there are as many as it takes
        void addTo(WaterShade& shade, Vector3 middle, float size) const;

    private:
        static constexpr int SIDE = 512; // Pixels each way
        static constexpr std::size_t RIPPLES = 44; // The shader has room for 48

        [[nodiscard]] bool load();
        // How often one of them repeats each way, when most go a way
        static Vector2 findTurns(std::size_t wave, Vector2 way);
        void arrange(Vector2 way);
        // The same a few at a time, each of them fading out before it goes another way
        void turn(Vector2 way, float seconds);

        ComputeShader mRipple;
        ComputeShader mClear;
        ComputeShader mSend;
        ComputeShader mGather;
        ComputeShader mFind;
        ComputeBuffer mArrived;
        ComputePicture mRipples;
        ComputePicture mPattern;
        ComputePicture mLight;
        Texture mStill;
        std::array<Vector4, RIPPLES> mWaves{};
        std::array<float, RIPPLES> mPhases{};
        std::array<float, RIPPLES> mShares{}; // How much of each there is
        Vector2 mWay{};
        float mSeconds = 0.0f;
        float mStrength = -1.0f;
        int mAcross = 0;
        float mWide = 0.0f; // Metres that the light's picture covers
        bool mIsReady = false;
        bool mIsFlowing = false;
        bool mHasFailed = false;
    };
}
