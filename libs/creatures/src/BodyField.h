#pragma once

#include <array>
#include <cstddef>
#include <span>
#include <vector>

#include <engine/Color.h>
#include <engine/Math.h>
#include <engine/Mesh.h>

#include "creatures/Design.h"

namespace creatures
{
    // A design as rounded sticks that melt into each other where they meet, measured as how far any place is outside the
    // body. Below 0 is inside.
    class BodyField
    {
    public:
        // Which bones move a place on the skin, and how much each counts
        struct Shares
        {
            std::array<std::size_t, 4> bones{};
            std::array<float, 4> shares{};
        };

        // Bones gathered for a place before the four that count most are kept
        struct Pool
        {
            std::array<std::size_t, 16> bones{};
            std::array<float, 16> shares{};
            std::size_t count = 0;
        };

        // Thinner sticks than this are made this thick, so that a grid that size can still find them. Arms and legs are
        // swung out from the body first, so none lies against it, and foldBack() puts the skin back.
        BodyField(const Design& design, float thinnest);

        // Moves a place on the skin, and its normal, from where the arms and legs were swung out to the design's own pose
        void foldBack(engine::Vector3& place, engine::Vector3& normal, const Shares& shares) const;

        // The sticks and lumps that matter somewhere, which makes measuring there quicker
        struct Nearby
        {
            std::vector<unsigned short> sticks;
            std::vector<unsigned short> lumps;
        };

        float measure(engine::Vector3 place) const;
        float measure(engine::Vector3 place, const Nearby& nearby) const;
        // Those within so far of a row along x, from one place to the given x
        void findNearby(engine::Vector3 from, float to, float room, Nearby& nearby) const;
        // Pointing out of the body
        engine::Vector3 findNormal(engine::Vector3 place, float step, const Nearby& nearby) const;
        Shares findShares(engine::Vector3 place) const;
        engine::Color findColor(engine::Vector3 place, engine::Vector3 normal) const;

        // Everything there is, and room around it
        engine::Box getBounds() const { return mBounds; }
        float getThinnest() const { return mThinnest; }

    private:
        struct Stick
        {
            engine::Vector3 from{};
            engine::Vector3 to{};
            float fromRadius = 0.1f;
            float toRadius = 0.1f;
            float fromFlatness = 1.0f; // How high for how wide
            float toFlatness = 1.0f;
            int group = 0; // The body, and then one for each limb
            std::size_t firstBone = 0; // Of the tube it's a length of
            int length = 0;
            int lengths = 1;
            float alongFrom = 0.0f; // How far along that length it starts and ends, when it's a piece of a curve
            float alongTo = 1.0f;
            float melting = 0.0f; // Into the sticks of the same tube
            engine::Color color = engine::GRAY;
            engine::Color under = engine::GRAY;
            engine::Box box; // Where it's worth measuring
        };

        // A round foot, cut off flat at the ground
        struct Lump
        {
            engine::Vector3 middle{};
            engine::Vector3 half{};
            int group = 0;
            std::size_t bone = 0;
            engine::Color color = engine::GRAY;
            engine::Box box;
            // It's measured turned back to where the design has it, so its sole stays flat
            engine::Quaternion back = engine::identity();
            engine::Vector3 pivot{};
            engine::Quaternion tilt = engine::identity(); // Its own turn, as a detail's
            bool isFlat = false; // A foot, flat underneath where it stands
        };

        struct Near
        {
            float distance = 0.0f;
            float along = 0.0f; // From 0 at the start of a stick to 1 at its end
            float radius = 0.0f;
        };

        static constexpr std::size_t MOST_GROUPS = Design::MOST_LIMBS + 1;

        // In a smooth curve through the places, or straight from one to the next, which keeps knees sharp
        void addTube(const std::vector<engine::Vector3>& places, const std::vector<float>& radii, const std::vector<float>& flatness, int group, std::size_t firstBone,
                     bool isCurved, engine::Color color, engine::Color under);
        // How a limb was swung out, about its root, and which bones it has
        struct Turn
        {
            engine::Quaternion back = engine::identity();
            engine::Vector3 pivot{};
            std::size_t firstBone = 0;
            std::size_t bones = 0;
            std::size_t parent = 0; // The spine bone it hangs on
            float firstLength = 0.0f;
            float leaving = 0.0f; // How far along it the limb comes out of the body
            float blending = 0.0f; // How far either side of that it bends with the parent as well
        };

        void addLimb(const Design& design, const LimbDesign& limb, std::size_t firstBone);
        // How far to swing a limb out so that it stands clear of the body
        engine::Quaternion findSpread(const Design& design, const LimbDesign& limb) const;
        [[nodiscard]] bool isClear(const LimbDesign& limb, engine::Quaternion turn) const;
        void addDetails(const Design& design);
        void addFoot(const LimbDesign& limb, const Turn& turn, int group, engine::Color color);
        void finish();
        Near measureStick(const Stick& stick, engine::Vector3 place) const;
        static float measureLump(const Lump& lump, engine::Vector3 place);
        // Only sticks and lumps with these numbers
        float measureSome(engine::Vector3 place, std::span<const unsigned short> sticks, std::span<const unsigned short> lumps) const;
        float measureBody(engine::Vector3 place) const;
        float measurePlaced(engine::Vector3 place) const;
        // How far each group's surface is from a place
        struct Nearest
        {
            std::array<float, MOST_GROUPS> distances{};
        };
        Nearest findNearest(engine::Vector3 place) const;
        void addAlong(Pool& found, const Stick& stick, float along, float weight) const;
        // How far a group melts into the body at a place, less the further it is from the group's root
        float findJoining(std::size_t group, engine::Vector3 place) const;

        std::vector<Stick> mSticks;
        std::vector<Lump> mLumps;
        std::vector<unsigned short> mAllSticks; // The number of each, to measure them all
        std::vector<unsigned short> mAllLumps;
        mutable std::vector<Near> mNears; // To work in, for findShares()
        std::vector<float> mJoining; // How far each group melts into the rest, starting with the body
        std::vector<engine::Vector3> mRoots; // Where each group comes out of the body, so it only melts in near there
        std::vector<float> mRootDepths; // How deep in the body that is
        std::vector<Turn> mTurns;
        engine::Box mBounds;
        float mThinnest = 0.0f;
    };
}
