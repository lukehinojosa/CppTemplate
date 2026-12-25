#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "Playback.h"
#include "Skeleton.h"
#include "core/FixedVector.h"

namespace core
{
    class Snapshot;
}

namespace engine
{
    // What happened in the animations during an update, such as "footstep"
    using AnimationEvents = core::FixedVector<std::string_view, 16>;

    enum class LayerKind
    {
        REPLACE, // The bones do this instead, such as a waving arm
        ADD // They do this as well, counted from how the animation starts, such as a flinch or leaning
    };

    struct LayerSettings
    {
        std::string fromBone; // That bone and all that hangs on it, or the whole body when empty
        LayerKind kind = LayerKind::REPLACE;
        Playback playback = Playback::ONCE; // Once makes way for what's underneath when it ends
        float fadeSeconds = 0.2f; // In and out
        float strength = 1.0f; // Up to 1
        float speed = 1.0f;
    };

    // An animation over the top of what the rest of the body does. For Animator, which has a few.
    class AnimationLayer
    {
    public:
        void play(const Skeleton& skeleton, const std::string& name, const LayerSettings& settings);
        void stop(float fadeSeconds);
        void update(const Skeleton& skeleton, float dt, AnimationEvents& events);
        // Puts itself over a pose
        void apply(std::span<BonePlace> pose) const;

        // Until it has ended or been stopped
        [[nodiscard]] bool isPlaying() const { return mAnimation >= 0 && mIsWanted; }
        const std::string& getName() const { return mName; }
        void setStrength(float strength) { mSettings.strength = strength; }
        // The skeleton has changed, such as from its file being edited
        void refit(const Skeleton& skeleton);
        void keep(core::Snapshot& snapshot);

    private:
        void sample(const Skeleton& skeleton);

        std::string mName;
        LayerSettings mSettings;
        int mAnimation = -1;
        bool mIsWanted = false;
        float mSeconds = 0.0f;
        float mAmount = 0.0f; // How far it has faded in
        float mFadeSeconds = 0.0f;
        float mChange = 1.0f; // How far it has got from what this layer was doing before
        // One for each bone
        std::vector<bool> mHasBone;
        std::vector<BonePlace> mPose;
        std::vector<BonePlace> mStart;
        std::vector<BonePlace> mFrom;
    };

    // Adds what an animation has between two moments, the later of which can be past its end when it loops
    void findEvents(const Skeleton& skeleton, int animation, float before, float after, AnimationEvents& events);
}
