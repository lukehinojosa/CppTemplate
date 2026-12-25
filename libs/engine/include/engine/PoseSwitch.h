#pragma once

#include <span>
#include <vector>

#include "Skeleton.h"

namespace core
{
    class Snapshot;
}

namespace engine
{
    // Goes from one way of moving to another without a jump or a pause: the new one starts at once, and what was different
    // about the old one, its speed included, dies away over the top. Nothing of the old one has to keep running.
    class PoseSwitch
    {
    public:
        void reserve(std::size_t bones) { mOffsets.resize(bones); }

        // The last two poses of the old one and how far apart they were, each counted from the bone it hangs on
        void start(std::span<const BonePlace> last, std::span<const BonePlace> before, float secondsBetween, float switchSeconds);
        // The new one's first pose, and another a moment later
        void aim(std::span<const BonePlace> first);
        void aimNext(std::span<const BonePlace> next, float secondsBetween);

        // Adds what's left of the old one to the new one's pose, so long after the switch
        void apply(float seconds, std::span<BonePlace> pose) const;
        float getSeconds() const { return mSeconds; }
        void keep(core::Snapshot& snapshot);

    private:
        // For a bone's place, its turn as an axis times an angle, or its size
        struct Offset
        {
            Vector3 size{};
            Vector3 speed{};
        };

        struct BoneOffset
        {
            BonePlace last;
            BonePlace first;
            Offset position;
            Offset turn;
            Offset scale;
        };

        Vector3 fade(const Offset& offset, float share) const;
        void limit(Offset& offset) const;

        std::vector<BoneOffset> mOffsets;
        float mSeconds = 0.0f;
    };
}
