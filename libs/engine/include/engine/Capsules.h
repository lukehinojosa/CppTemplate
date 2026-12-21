#pragma once

#include <cstddef>
#include <span>
#include <vector>

#include "Math.h"
#include "Shader.h"

namespace engine
{
    class Animator;
    class Model;

    // A rounded stick, such as one that stands in for a limb
    struct Capsule
    {
        Vector3 from{};
        Vector3 to{};
        float radius = 0.0f;
    };

    // The one fitted to the parts of a mesh a bone moves most, in the model before anything moves
    struct BoneCapsule
    {
        int bone = -1;
        Capsule shape;
    };

    // Fits one to each bone from the corners of its mesh, each with the bone that moves it most. A bone that moves too
    // few has none.
    std::vector<BoneCapsule> fitBoneCapsules(std::span<const Vector3> corners, std::span<const int> bones, int boneCount);

    // Rounded sticks that stand in for characters, so Lighting can darken the ground and whatever else is near them by
    // the light from all around that they block, and shade them from lamps and the sun where shadow maps don't reach.
    // Clear and add them again each frame.
    class Capsules
    {
    public:
        static constexpr int MOST = 96; // The same numbers as in capsules.hlsli. With more, those nearest the eye are kept.
        static constexpr int MOST_BODIES = 16;
        static constexpr float SMALLEST = 0.015f; // Metres across, as fingers and the like make no shade worth the time

        void clear();
        // One character's, which are skipped together wherever they're too far away to matter
        void add(std::span<const Capsule> body);
        // Its bones, where an animator has them now
        void add(const Model& model, const Animator& animator, const Matrix& place);
        [[nodiscard]] bool isEmpty() const { return mBodies.empty(); }
        std::span<const Capsule> getParts() const { return mParts; }
        void upload(Shader& shader, Vector3 eye) const;

    private:
        struct Body
        {
            std::size_t first = 0;
            std::size_t count = 0;
            Vector3 middle{};
            float size = 0.0f; // From the middle to the furthest edge
        };

        std::vector<Capsule> mParts;
        std::vector<Body> mBodies;
        std::vector<Capsule> mScratch;
    };
}
