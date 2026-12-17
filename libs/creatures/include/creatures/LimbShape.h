#pragma once

#include <span>
#include <vector>

#include <engine/Math.h>

#include "Design.h"

namespace creatures
{
    // A limb with any number of joints that bends as a whole, in the way it's drawn at rest: an even share at each joint,
    // up to what each can take. It comes to full stretch gently rather than snapping straight.
    class LimbShape
    {
    public:
        LimbShape() = default;
        // All the joints in a row, or only the first few of a limb
        LimbShape(std::span<const engine::Vector3> joints, HipKind hip, float mostBend);

        // Where each joint goes to get the last one to a place, and how each length between them has turned since rest.
        // The frame is how what it hangs on has turned. False when it was too far, and only came near.
        [[nodiscard]] bool solve(engine::Vector3 hip, engine::Quaternion frame, engine::Vector3 place, std::span<engine::Vector3> joints,
                   std::span<engine::Quaternion> turns) const;

        // The same, but starting from a pose and changing it no more than it has to. Turns come in as how each length is
        // turned in that pose, and go out as how they ended up.
        [[nodiscard]] bool fit(engine::Vector3 hip, engine::Vector3 place, std::span<engine::Vector3> joints, std::span<engine::Quaternion> turns) const;
        // Less and less of a pose that points another way than the place does, or that's folded up, as it can't say which way
        // the knee goes. What takes over is how the limb bends by itself from the frame it hangs in.
        void steady(engine::Vector3 hip, engine::Quaternion frame, engine::Vector3 place, std::span<engine::Quaternion> turns) const;

        float getLength() const { return mLength; }
        // As far as it reaches without easing off
        float getEasyReach() const;
        float getLeastReach() const { return mLeastReach; }
        std::size_t getJointCount() const { return mLengths.size() + 1; }

    private:
        // The end seen from the hip, when everything is bent by a share of how it's bent at rest
        engine::Vector3 findEnd(float bend) const;
        engine::Vector3 findEndOf(std::span<const engine::Quaternion> turns) const;
        float findBend(float reach) const;

        std::vector<float> mLengths;
        std::vector<engine::Vector3> mRestWays; // Each length's
        std::vector<engine::Vector3> mBends; // Which way and how far each joint bends at rest
        std::vector<engine::Quaternion> mUndoRest;
        engine::Vector3 mFirst = { 0.0f, -1.0f, 0.0f }; // Which way the first length points at rest
        engine::Vector3 mRestWay = { 0.0f, -1.0f, 0.0f }; // And the end
        HipKind mHip = HipKind::BALL;
        float mLength = 0.0f;
        float mMostBend = 1.0f; // As a share of the bend at rest
        float mLeastReach = 0.0f;
    };
}
