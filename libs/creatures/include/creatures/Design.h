#pragma once

#include <string>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>
#include <engine/Color.h>
#include <engine/Math.h>

#include "Style.h"

namespace creatures
{
    // A creature as it stands at rest: facing +z with its left at +x, and the ground at a height of 0. All lengths are in
    // metres.

    struct SpinePoint
    {
        engine::Vector3 place{};
        float radius = 0.1f;
        float flatness = 1.0f; // How high it is for how wide
    };

    enum class LimbKind
    {
        LEG,
        ARM,
        NECK, // Its last part is the head
        TAIL,
        FEELER
    };

    enum class HipKind
    {
        BALL, // Swings every way, as most do
        UPRIGHT // Turns about the body's up first, which keeps the knees high, as an insect's do
    };

    struct LimbDesign
    {
        std::string name = "leg";
        LimbKind kind = LimbKind::LEG;
        int spinePoint = 0; // What it hangs on, counted from the tail end
        std::vector<engine::Vector3> joints; // From the hip to the tip, which for a leg is the ankle or the end of it
        std::vector<float> radii; // One for each of those
        HipKind hip = HipKind::BALL;
        float mostBend = 150.0f; // Of each joint, in degrees
        engine::Vector2 foot{}; // How long and how wide, or nothing for a leg that ends in a point
        bool hasJaw = false; // A neck's, which is its very last part and opens from the end of the head
        bool isMirrored = true; // There's one on the other side as well
        bool canGrab = false;
        bool canStrike = false;
        engine::Color color = engine::BLANK; // See-through for the body's own

        // Whether the last joint has a part of its own, rather than only being an end
        [[nodiscard]] bool hasTipBone() const { return (kind == LimbKind::LEG && foot.x > 0.0f) || (kind == LimbKind::NECK && hasJaw); }
        // Whether it starts with a shoulder blade, which puts the next two joints on either side of the line to the paw
        [[nodiscard]] bool hasBlade() const;
        std::size_t countBones() const { return joints.size() - (hasTipBone() ? 0 : 1); }
    };

    enum class DetailShape
    {
        BALL,
        BOX,
        CONE // Standing on its wide end
    };

    // Something to look at that moves with a part, such as an eye, an ear or a beak
    struct Detail
    {
        DetailShape shape = DetailShape::BALL;
        std::string limb; // The body when empty
        int part = -1; // Which length of that limb, or which spine point. The last one when below 0, and the head before its jaw.
        engine::Vector3 place{}; // In the creature at rest
        engine::Vector3 size = { 0.1f, 0.1f, 0.1f }; // All the way across
        engine::Vector3 turn{}; // Degrees
        bool isMirrored = false;
        engine::Color color = engine::BLACK;
    };

    struct Design
    {
        static constexpr int VERSION = 1;
        static constexpr std::size_t MOST_LIMBS = 64; // Counting both sides

        std::string name = "creature";
        std::vector<SpinePoint> spine; // From the tail end to the head end
        std::vector<LimbDesign> limbs;
        std::vector<Detail> details;
        Style style;
        engine::Color color = engine::GRAY;
        engine::Color belly = engine::LIGHTGRAY;

        // Whether it makes sense, with what's wrong in words when it doesn't
        core::Result<bool> check() const;
        // How far its hips are off the ground on average, which is what its speeds and times go by
        float getHipHeight() const;
        // Each limb on its own, with those on the other side added after the ones they mirror
        std::vector<LimbDesign> getAllLimbs() const;
    };

    // As JSON. A file only needs what isn't the same as usual, and "moves_like" picks the style that the rest starts from.
    core::Data writeDesign(const Design& design);
    core::Result<Design> readDesign(const core::Data& data);
    core::Result<Design> loadDesign(const std::string& path);

    // What sticks out furthest past the end of its neck, such as a nose, or nothing
    const Detail* findSnout(const Design& design);

    // Across the middle
    engine::Vector3 mirror(engine::Vector3 place);
}
