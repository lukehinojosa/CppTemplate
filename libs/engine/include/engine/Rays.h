#pragma once

#include <array>
#include <cstddef>
#include <memory>
#include <span>
#include <string_view>

#include "Math.h"
#include "Shader.h"
#include "TextureHandle.h"
#include "View.h"

namespace engine
{
    class ComputeShader;
    class RayScene;
    struct RayGuides;

    // Light thrown from one thing onto another as it happens, in place of baked light
    enum class Bounces
    {
        NONE,
        AUTOMATIC, // The quick way, but none where there's baked light
        QUICK, // Kept in small patches on everything, so shadows smaller than those are missing
        FINE // Followed for every pixel, which takes several times as long
    };
    const char* getName(Bounces bounces);
    // What has that name, or the other one if nothing does
    Bounces findBounces(std::string_view name, Bounces other);

    // What rays of light are followed for, in place of simpler ways. That takes a newer graphics card and our own Vulkan
    // renderer, and everywhere else these change nothing; see Lighting::canFollowRays().
    struct RayParts
    {
        bool hasShadows = false; // Sharp up close and soft further away, from any number of lights
        bool hasReflections = false; // Of everything, wherever it is. Rough surfaces keep the pictures of rooms.
        Bounces bounces = Bounces::NONE;

        // Whether what they show has grain, which upscalers can clean up
        [[nodiscard]] bool hasGrain() const { return hasShadows || hasReflections || bounces == Bounces::FINE; }
        // Which way it is once that's known, so never the automatic one
        [[nodiscard]] Bounces pickBounces(bool hasBakedLight) const;
        bool operator==(const RayParts&) const = default;
    };

    // Follows rays from everything on the screen, for Lighting. Few rays a frame make a grainy picture, so it's blended
    // over time and then with its neighbours. A headset's right eye takes what the left one found wherever both see the
    // same spot, and only has rays of its own for the rest.
    class Rays
    {
    public:
        static constexpr std::size_t MOST_EYES = 2;
        static constexpr std::size_t MOST_SOURCES = 8; // That cast shadows at once: the sun, and seven lamps

        Rays();
        ~Rays();
        Rays(const Rays&) = delete;
        Rays& operator=(const Rays&) = delete;

        void unload();
        // Gives back the memory for its pictures, until it's used again
        void rest();
        void moveOrigin(Vector3 by);
        [[nodiscard]] RayScene& getScene() { return *mpScene; }

        // Between these, draw everything solid as that view sees it, with these shaders. False when there's no view.
        // The left eye, or the only one, is 0 and comes first. What's traced after that is for the same eye.
        [[nodiscard]] bool beginSolids(const View& view, std::span<Shader* const> shaders, std::size_t eye = 0);
        void endSolids();
        // What's on the screen for that eye, with how far off it all is and which way it faces
        const View& getView() const { return mEyes[mEye].view; }
        const TextureHandle& getDepth() const { return mEyes[mEye].solids[mEyes[mEye].now].depth; }
        const TextureHandle& getFacing() const { return mEyes[mEye].solids[mEyes[mEye].now].texture; }
        // Finds what a right eye can take from the left one. Comes next, once rays can be followed.
        void findShared();

        // Each needs the lights sent to its shader first. The sources are lamps' numbers, -1 for the sun and -2 for none.
        [[nodiscard]] Shader& getShadowShader() { return mShadows; }
        void traceShadows(const std::array<int, MOST_SOURCES>& sources);
        [[nodiscard]] Shader& getBounceShader() { return mBounces; }
        // With the picture of the baked light, or none, and where light has just changed, with how far around each place
        void traceBounces(const TextureHandle& baked, std::span<const Vector4> lit);
        // Has this picture shown for the same eye in place of those, until its next beginSolids()
        void showBounces(const TextureHandle& picture) { mEyes[mEye].bounces = picture; }
        [[nodiscard]] std::size_t getEye() const { return mEye; }

        // Between endSolids() and the next frame, when the view has guides that are ready
        void fillGuides();

        // Whether an upscaler cleans up what's shown in this view
        [[nodiscard]] bool areRaw(const View& view) const { return mpGuides != nullptr && findEye(view) != nullptr; }
        void upload(Shader& shader, const View& view) const;
        // What was found for this view, if anything, to four slots from this one on
        void bind(int slot, const View& view) const;
        void forget();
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

        // What's kept for each eye
        struct Eye
        {
            std::array<TargetHandle, 2> solids{}; // Which way things face, for this frame and the last
            std::array<Finding, FINDINGS> findings;
            View view;
            TextureHandle bounces{}; // Made by something else
            Matrix before{}; // From the world to the last frame's picture
            std::size_t now = 0; // Which of each two is for this frame
            unsigned int solidFrames = 0; // Since the pictures were made
            bool isReady = false;
            bool hasSolidsBefore = false;
        };

        // Null when it's another player's, say
        const Eye* findEye(const View& view) const;
        [[nodiscard]] bool fit(int width, int height);
        [[nodiscard]] bool fitEye(Eye& eye) const;
        [[nodiscard]] bool loadShaders();
        static void freeEye(Eye& eye);
        void bindShared(Shader& shader, const Finding& other) const;
        void freeTargets();
        void run(const Shader& shader, const TargetHandle& picture, const TargetHandle& to) const;
        void settle(Finding& finding, bool isBounced, std::span<const Vector4> lit = {});
        void smoothen(Finding& finding, int times, bool isBounced);

        std::unique_ptr<RayScene> mpScene;
        Shader mShadows;
        Shader mBounces;
        Shader mBlend;
        Shader mSmoothen;
        Shader mGuide;
        RayGuides* mpGuides = nullptr; // While an upscaler cleans up after this
        Shader mShare;
        std::array<Eye, MOST_EYES> mEyes;
        std::size_t mEye = 0; // The one that's being done
        TargetHandle mRaw{};
        TargetHandle mSpare{};
        TargetHandle mShared{}; // Which spots the other eye saw too. Only once there are two.
        unsigned int mFrame = 0;
        bool mIsSharing = false;
        bool mHasFailed = false;
    };

    // Tells a shader with eye_values.hlsli in it where the picture is seen from
    void uploadEye(Shader& shader, const View& view);
    void uploadEye(ComputeShader& shader, const View& view);
}
