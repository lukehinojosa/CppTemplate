#pragma once

#include <array>
#include <memory>
#include <span>
#include <string>
#include <vector>

#include <cyclone/collision.h>
#include <engine/Color.h>
#include <engine/InstancedMesh.h>
#include <engine/PaintedSpots.h>
#include <engine/PlantShapes.h>

#include "Solid.h"

namespace objects
{
    class Ground;

    // Many plants of one kind, or stones, put by hand with a brush. They stand on the Ground that's under them, and follow it
    // when it's shaped again. Where there's none they're as high as their object. The World Painter is for planting them.
    class Plants : public Solid
    {
    public:
        static constexpr const char* TYPE = "Plants";
        static constexpr const char* HELP = "Trees, bushes, stones or flowers that stand on the ground";

        engine::PlantKind kind = engine::PlantKind::PINE;
        engine::Color tint = engine::WHITE;
        float size = 1.0f; // Of all of them
        bool canStand = true; // Off, nothing bumps into their trunks
        bool castsShadow = true;

        const engine::PaintedSpots& getSpots() const { return mSpots; }
        void setSpots(engine::PaintedSpots spots);
        // As a scene file has them
        static const std::vector<std::string_view>& getKindNames();
        // Where one stands in the world, on whichever of those is under it
        engine::Matrix findPlace(const engine::PaintedSpots::Spot& spot, std::span<const Ground* const> grounds) const;

        void visit(Properties& values) override;
        void onChanged() override;
        void onStart() override;
        void onStop() override;
        void onDrawSoon(const Showing& showing) override;
        void onDraw(const Drawing& drawing) override;
        [[nodiscard]] bool findBox(engine::Box& box) override;
        [[nodiscard]] bool canSoak() const override { return false; }
        engine::RayHit castRay(const engine::Ray& ray) override;

    private:
        static constexpr int CHOICES = engine::PLANT_SHAPES;

        void beforeStep(float dt) override;

        // Without those that a Path goes over
        std::vector<engine::PaintedSpots::Spot> listShown(std::span<const Ground* const> grounds) const;
        // Another number whenever any of them stands elsewhere or looks otherwise
        std::uint64_t findState(std::span<const Ground* const> grounds) const;
        // Around one that stands on the origin
        const engine::Box& getOneBox();
        [[nodiscard]] bool isWanted() const;
        // The same place always has the same shape
        static int findShape(const engine::PaintedSpots::Spot& spot);
        void placeAll(std::span<const Ground* const> grounds);
        void putIn();
        void takeOut();
        void makeCollider(std::span<const Ground* const> grounds);

        engine::PaintedSpots mSpots;
        std::string mKept; // What's written of those, for rewinding
        bool mIsKeptOld = true;
        int mChanges = 0;

        std::array<engine::InstancedMesh, CHOICES> mMeshes;
        engine::Box mBox{};
        int mBoxKind = -1;
        int mLoadedKind = -1;
        std::uint64_t mPlacedState = 0;

        std::unique_ptr<cyclone::Collider> mpCollider; // Around all that's solid of them, in the world's own places
        std::uint64_t mSolidState = 0;
        bool mIsIn = false;
    };
}
