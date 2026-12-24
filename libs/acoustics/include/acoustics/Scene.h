#pragma once

#include <cstdint>
#include <memory>
#include <span>
#include <vector>

#include <ai/TriangleTree.h>

#include "Material.h"

namespace acoustics
{
    using ai::Vec3;

    // Where something is and which way it's turned
    struct Place
    {
        Vec3 position{};
        Vec3 right = { 1.0f, 0.0f, 0.0f };
        Vec3 up = { 0.0f, 1.0f, 0.0f };
        Vec3 back = { 0.0f, 0.0f, 1.0f };

        Vec3 toWorld(Vec3 own) const { return position + turn(own); }
        Vec3 turn(Vec3 own) const { return right * own.x + up * own.y + back * own.z; }
        Vec3 toOwn(Vec3 world) const;
    };

    using Shape = ai::TriangleTree;

    // Something sound bounces off and is held back by. A few simple shapes do: nobody hears the detail.
    struct Solid
    {
        std::shared_ptr<const Shape> pShape;
        Material material = Material::STONE;
        Place place{};
        bool isOn = true;
    };

    struct Hit
    {
        bool isSolid = false;
        float distance = 0.0f;
        Vec3 position{};
        Vec3 normal{}; // On the side it came from
        Material material = Material::STONE;
    };

    // Everything sound meets. Copying it is cheap, as the shapes are shared.
    class Scene
    {
    public:
        // Its number, which stays the same until it's removed
        std::size_t add(const Solid& solid);
        void remove(std::size_t number);
        void move(std::size_t number, const Place& place);
        void setOn(std::size_t number, bool isOn);
        void clear();
        [[nodiscard]] bool isEmpty() const { return getCount() == 0; }
        std::size_t getCount() const { return mSolids.size() - mFree.size(); }
        // Goes up whenever something has moved enough to hear
        std::uint32_t countChanges() const { return mChanges; }
        // Those that were removed are among them, turned off
        std::span<const Solid> getSolids() const { return mSolids; }

        // The first thing on the way, up to so many metres
        Hit cast(Vec3 from, Vec3 direction, float furthest) const { return castFor(from, direction, furthest, Wanted::NEAREST); }
        [[nodiscard]] bool isBlocked(Vec3 from, Vec3 to) const;
        // Just above the ground when a place is on it or a little into it, as feet are, which would muffle what's there
        Vec3 liftOff(Vec3 place) const;
        // How much energy gets straight through everything between
        Bands pass(Vec3 from, Vec3 to) const;

    private:
        // Round each solid, to skip those a ray comes nowhere near
        struct Bounds
        {
            Vec3 lowest{};
            Vec3 highest{};
        };
        static Bounds measure(const Solid& solid);

        enum class Wanted
        {
            NEAREST,
            ANY // The first it finds, which is quicker
        };
        Hit castFor(Vec3 from, Vec3 direction, float furthest, Wanted wanted) const;
        // Puts it in the hit, if it's nearer than what's there
        [[nodiscard]] static bool meet(const Solid& solid, Vec3 from, Vec3 direction, Hit& hit);

        std::vector<Solid> mSolids;
        std::vector<Bounds> mBounds;
        std::vector<std::size_t> mFree; // Numbers that can be given again
        std::vector<Place> mSettled; // Where each was when it last counted as a change
        std::uint32_t mChanges = 0;
    };

    // Twelve triangles, for walls and the like
    std::shared_ptr<const Shape> makeBoxShape(Vec3 size);
}
