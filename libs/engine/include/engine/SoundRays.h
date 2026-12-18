#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include <acoustics/Space.h>

#include "Mesh.h"
#include "Shader.h"
#include "TextureHandle.h"

namespace engine
{
    // Has the graphics card follow the rays that find echoes, on cards that can. That's the same work acoustics::Space does
    // on the processor, with room for many more rays. The picture comes back a few frames later, so nothing waits for it.
    // Game runs this by itself, for a SoundField set to EchoTracing::GRAPHICS_CARD.
    class SoundRays
    {
    public:
        static constexpr int MOST_RAYS = 2048;
        static constexpr int MOST_BOUNCES = 12;

        SoundRays();
        ~SoundRays();
        SoundRays(const SoundRays&) = delete;
        SoundRays& operator=(const SoundRays&) = delete;

        int rays = 512;
        int bounces = 10;

        // Once a frame, before anything is drawn to the window
        void update(acoustics::Space& space, float dt);
        // Hands the work back to the processor
        void rest(acoustics::Space& space);
        void unload();

        [[nodiscard]] std::uint32_t countPictures() const { return mPictures; } // Given to the space so far

    private:
        struct Known;

        enum class Progress
        {
            IDLE,
            DRAWN, // And on its way back
            READ // But the space was busy
        };

        [[nodiscard]] bool load();
        // The card's own copy of a shape, which it makes the first time
        [[nodiscard]] unsigned int findShape(const std::shared_ptr<const acoustics::Shape>& pShape);
        void gather(const acoustics::Scene& scene);
        void draw(const acoustics::Space& space);

        std::vector<Known> mKnown;
        Shader mShader;
        TargetHandle mTarget{};
        acoustics::Picture mPicture;
        Progress mProgress = Progress::IDLE;
        unsigned int mReader = 0;
        unsigned int mSeed = 1;
        std::uint32_t mPictures = 0;
        float mSinceLast = 0.0f;
        bool mHasFailed = false;
    };
}
