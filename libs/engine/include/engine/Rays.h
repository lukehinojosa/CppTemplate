#pragma once

#include <array>
#include <cstddef>
#include <memory>
#include <span>

#include "Math.h"
#include "Shader.h"
#include "TextureHandle.h"
#include "View.h"

namespace engine
{
    class RayScene;
    struct RayGuides;

    // What rays of light are followed for, in place of simpler ways. That takes a newer graphics card and our own Vulkan
    // renderer, and everywhere else these change nothing; see Lighting::canFollowRays().
    struct RayParts
    {
        bool hasShadows = false; // Sharp up close and soft further away, from any number of lights
        bool hasReflections = false; // Of everything, wherever it is. Rough surfaces keep the pictures of rooms.
        bool hasBounces = false; // Light thrown from one thing onto another as it happens, in place of baked light

        [[nodiscard]] bool isAny() const { return hasShadows || hasReflections || hasBounces; }
        bool operator==(const RayParts&) const = default;
    };

    // Follows rays from everything on the screen, for Lighting. Few rays a frame make a grainy picture, so it's blended
    // over time and then with its neighbours.
    class Rays
    {
    public:
        static constexpr std::size_t MOST_SOURCES = 8; // That cast shadows at once: the sun, and seven lamps

        Rays();
        ~Rays();
        Rays(const Rays&) = delete;
        Rays& operator=(const Rays&) = delete;

        void unload();
        // Gives back the memory for its pictures, until it's used again
        void rest();
        void moveOrigin(Vector3 by) { mBefore = makeTranslation(by) * mBefore; }
        [[nodiscard]] RayScene& getScene() { return *mpScene; }

        // Between these, draw everything solid as that view sees it, with these shaders. False when there's no view.
        [[nodiscard]] bool beginSolids(const View& view, std::span<Shader* const> shaders);
        void endSolids();

        // Each needs the lights sent to its shader first. The sources are lamps' numbers, -1 for the sun and -2 for none.
        [[nodiscard]] Shader& getShadowShader() { return mShadows; }
        void traceShadows(const std::array<int, MOST_SOURCES>& sources);
        [[nodiscard]] Shader& getBounceShader() { return mBounces; }
        // With the picture of the baked light, or none
        void traceBounces(const TextureHandle& baked);

        // Between endSolids() and the next frame, when the view has guides that are ready
        void fillGuides();

        // Whether an upscaler cleans up what's shown in this view
        [[nodiscard]] bool areRaw(const View& view) const { return mpGuides != nullptr && areFor(view); }
        // Whether it's for this view, rather than for another player's
        [[nodiscard]] bool areFor(const View& view) const;
        void upload(Shader& shader, const View& view) const;
        // To four slots from this one on
        void bind(int slot) const;
        void forget() { mIsReady = false; }
        // Starts the shadows again, as they'd be mixed up with other lights'
        void forgetShadows();

        // A number that's another one every frame, for the shaders
        [[nodiscard]] float getSeed() const { return (float)(mFrame % 1024); }

    private:
        // One thing that's found with rays
        struct Finding
        {
            std::array<TargetHandle, 2> settled{}; // Over time, for this frame and the last
            TargetHandle smooth{};
            unsigned int lastFrame = 0; // That it was found in
        };
        static constexpr std::size_t BOUNCES = 2; // Where those are kept, after two lots of shadows
        static constexpr std::size_t FINDINGS = 3;

        [[nodiscard]] bool fit(int width, int height);
        void freeTargets();
        void run(const Shader& shader, const TargetHandle& picture, const TargetHandle& to) const;
        void settle(Finding& finding, bool isBounced);
        void smoothen(Finding& finding, int times, bool isBounced);

        std::unique_ptr<RayScene> mpScene;
        Shader mShadows;
        Shader mBounces;
        Shader mBlend;
        Shader mSmoothen;
        Shader mGuide;
        RayGuides* mpGuides = nullptr; // While an upscaler cleans up after this
        std::array<TargetHandle, 2> mSolids{}; // Which way things face, for this frame and the last
        std::array<Finding, FINDINGS> mFindings;
        TargetHandle mRaw{};
        TargetHandle mSpare{};
        View mView;
        Matrix mBefore{}; // From the world to the last frame's picture
        std::size_t mNow = 0; // Which of each two is for this frame
        unsigned int mFrame = 0;
        unsigned int mSolidFrames = 0; // Since the pictures were made
        bool mIsReady = false;
        bool mHasSolidsBefore = false;
        bool mHasFailed = false;
    };

    // Tells a shader with eye_values.hlsli in it where the picture is seen from
    void uploadEye(Shader& shader, const View& view);
}
