#pragma once

#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <cyclone/collision.h>
#include <cyclone/rigidBody.h>
#include <engine/Color.h>
#include <engine/PaintedTiles.h>
#include <engine/TileLayer.h>

#include "Flat.h"
#include "Solid.h"

namespace objects
{
    // A layer of a level that's painted with tiles, which are parts of one picture. The bottom left of the first one is where
    // its object is, and they go on from there as far as anyone paints. The Tile Painter is for making them. See "Painting
    // with tiles" in the README.
    class Tiles : public Solid, public Flat
    {
    public:
        static constexpr const char* TYPE = "Tiles";
        static constexpr const char* HELP = "A layer of a level that's painted with tiles";

        std::string file; // The picture they're from, such as "assets/ground.aseprite"
        bool canStand = true; // Off, they're only to look at
        SeenFrom seenFrom = SeenFrom::SIDE;
        float depth = 4.0f; // As in Body
        int layer = 0; // As in Sprite. In the same one, sprites are over tiles.
        engine::Color tint = engine::WHITE;
        bool isLit = false;
        bool castsShadow = false;

        // By a name such as "C2" or "ground"; see engine::TileName. Empty where there's none.
        const std::string& getTile(engine::TileCell cell) const { return mCells.get(cell); }
        void setTile(engine::TileCell cell, const std::string& tile);
        const engine::PaintedTiles& getCells() const { return mCells; }
        void setCells(engine::PaintedTiles cells);
        // The one that has a place in the world in it, as seen straight on
        engine::TileCell findCell(engine::Vector3 point) const;
        // Where a line in the world goes through them, or nothing when it doesn't
        std::optional<engine::TileCell> findCell(const engine::Ray& ray) const;
        engine::Vector3 findMiddle(engine::TileCell cell) const;
        // Of each, in metres before it's stretched. A metre while there's no picture.
        engine::Vector2 getTileSize() const;
        // Null while there's no picture, or it isn't cut into tiles
        const engine::TileSheet* findSheet() const;

        void visit(Properties& values) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onChanged() override;
        void onPrepare(engine::Loader& loader) override;
        void onStart() override;
        void onStop() override;
        void onUpdate(float dt) override;
        void onDraw(const Drawing& drawing) override;
        [[nodiscard]] bool findBox(engine::Box& box) override;
        engine::RayHit castRay(const engine::Ray& ray) override;

        Flat* getFlat() override { return this; }
        FlatOrder findOrder(engine::Vector3 forward) const override;
        void paint(const Drawing& drawing, engine::SpritePainter& painter) override;

    private:
        static constexpr int ACROSS = 32; // Cells to each side of a mesh

        struct Part
        {
            engine::Mesh mesh;
            engine::Box box;
        };

        void beforeStep(float dt) override;

        // In the physics
        void putIn();
        void takeOut();
        void makeColliders(const engine::TileSheet& sheet);
        std::unique_ptr<cyclone::Collider> makeCollider(const engine::TileGround& ground, engine::Vector2 size, engine::Vector3 scale) const;
        void placeColliders();
        void carry(float dt);

        // Where the meshes are out of date
        void noteChanged(engine::TileCell cell);
        void makeMeshes(const engine::TileSheet& sheet);
        template<typename Paint> void forSeen(const Drawing& drawing, Paint draw);
        static engine::TileCell findPart(engine::TileCell cell);

        engine::PaintedTiles mCells;
        std::string mKept; // What's written of those, for rewinding
        bool mIsKeptOld = true;
        std::map<engine::TileCell, Part> mParts;
        std::map<engine::TileCell, bool> mOldParts; // Those to make again
        const engine::TileSheet* mpMadeFrom = nullptr;
        int mMadeVersion = 0;
        double mSeconds = 0.0; // That it has played, for tiles that move

        std::vector<std::unique_ptr<cyclone::Collider>> mColliders;
        std::vector<engine::Matrix> mOffsets; // Of each, from its object
        std::unique_ptr<cyclone::RigidBody> mpBody; // Once something has moved it, to take along what's on it
        engine::Vector3 mPlace{};
        engine::Quaternion mTurn = engine::identity();
        const engine::TileSheet* mpGroundFrom = nullptr;
        int mGroundVersion = 0;
        bool mIsCarried = false;
        bool mIsGroundOld = false;
        bool mIsIn = false;
    };
}
