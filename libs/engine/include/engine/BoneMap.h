#pragma once

#include <span>
#include <string>
#include <vector>

#include "Skeleton.h"

namespace engine
{
    class Animator;

    // Puts part of one body's animation on another with different bones, such as a person's arms and back on a centaur.
    // What's carried over is how far each bone has turned since rest, so the two can be of any size, and can have been
    // modelled in different poses.
    class BoneMap
    {
    public:
        struct Pair
        {
            std::string from;
            std::string to;
        };

        BoneMap() = default;
        // The first pair is what the others are counted from, such as the two waists, and isn't moved itself. List the rest
        // from there outwards. Both skeletons have to outlive this.
        BoneMap(const Skeleton& from, const Skeleton& to, std::span<const Pair> pairs);

        // Every frame, after both have been updated
        void apply(const Animator& from, Animator& to, float strength = 1.0f) const;
        // The same on bare poses, as where each bone is in its model
        void apply(std::span<const BonePlace> from, std::span<BonePlace> to, float strength = 1.0f) const;

        [[nodiscard]] bool isWhole() const { return mIsWhole; }

    private:
        struct Link
        {
            int from = -1;
            int to = -1;
            Quaternion restFrom = { 0.0f, 0.0f, 0.0f, 1.0f }; // Undoes it
            Quaternion restTo = { 0.0f, 0.0f, 0.0f, 1.0f }; // Once it points the same way as the other
        };

        const Skeleton* mpFrom = nullptr;
        const Skeleton* mpTo = nullptr;
        std::vector<Link> mLinks;
        bool mIsWhole = false; // Every bone was found
    };
}
