#include "objects/Tiles.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <limits>
#include <utility>

#include <core/Assert.h>
#include <core/Snapshot.h>
#include <engine/Conversions.h>
#include <engine/FileChoices.h>
#include <engine/Lighting.h>
#include <engine/SpritePainter.h>
#include <engine/TileSheet.h>

#include "objects/World.h"

namespace objects
{
    using engine::PaintedTiles;
    using engine::TileCell;
    using engine::TileSheet;
    using engine::toCyclone;
    using engine::Vector2;
    using engine::Vector3;

    void Tiles::visit(Properties& values)
    {
        values("file", file, { .help = "The picture they're from", .files = engine::PICTURE_ENDINGS });
        values("canStand", canStand, { .help = "They can be stood on and bumped into, as each of them is chosen to be. Off, they're only to look at." });
        values("seenFrom", seenFrom, { .help = "From the side, things land on platforms and walk up slopes. From above, whatever isn't only to look at is a wall.", .choices = getSeenFromNames(), .isUsed = canStand });
        values("depth", depth, { .help = "From front to back. Flat things bump into each other wherever these overlap.", .unit = "m", .least = 0.1, .most = 10000.0, .isUsed = canStand });
        values("layer", layer, { .help = "Those with higher ones are over the others, whatever their places. In the same one, sprites are over tiles.", .least = -1000.0, .most = 1000.0 });
        values("tint", tint, { .help = "Multiplies their own colours" });
        values("lit", isLit, { .help = "Lamps and the sun light them, rather than them being in their own colours" });
        values("castsShadow", castsShadow);
        if (mIsKeptOld)
        {
            mKept = mCells.write().write(false);
            mIsKeptOld = false;
        }
        const auto write = [this](const core::Data& data) { setCells(PaintedTiles::read(data)); };
        Property painted = { .name = "cells", .kind = Property::Kind::CELLS, .hints = { .help = "What's painted where", .isUsed = false }, .read = [this]() { return mCells.write(); }, .write = write };
        painted.check = [](const core::Data& data) { return PaintedTiles::findProblem(data); };
        values.add(std::move(painted), mKept);
        CORE_ASSERT(values.holds("cells"));
    }

    void Tiles::setTile(TileCell cell, const std::string& tile)
    {
        if (mCells.get(cell) == tile)
        {
            return;
        }
        mCells.set(cell, tile);
        noteChanged(cell);
        mIsKeptOld = true;
        mIsGroundOld = true;
        CORE_ASSERT(mCells.get(cell) == tile || std::abs(cell.x) > PaintedTiles::FURTHEST || std::abs(cell.y) > PaintedTiles::FURTHEST);
    }

    void Tiles::setCells(PaintedTiles cells)
    {
        const PaintedTiles before = std::exchange(mCells, std::move(cells));
        const auto compare = [this](const PaintedTiles& one, const PaintedTiles& other)
        {
            one.forAll([this, &other](TileCell cell, const std::string& tile)
            {
                if (other.get(cell) != tile)
                {
                    noteChanged(cell);
                }
            });
        };
        compare(before, mCells);
        compare(mCells, before);
        mIsKeptOld = true;
        mIsGroundOld = true;
        CORE_ASSERT(before == mCells || !mOldParts.empty());
    }

    void Tiles::onKeep(core::Snapshot& snapshot)
    {
        bool isCarried = mIsCarried;
        snapshot(isCarried, mSeconds);
        if (snapshot.isPuttingBack())
        {
            mIsGroundOld = mIsGroundOld || isCarried != mIsCarried;
            mIsCarried = isCarried;
        }
        CORE_ASSERT(std::isfinite(mSeconds));
    }

    // Any of its values may be another now, and what's kept of the cells is when it was rewound
    void Tiles::onChanged()
    {
        if (!mIsKeptOld)
        {
            const core::Result<core::Data> kept = core::Data::read(mKept);
            CORE_ASSERT(kept.isOk());
            const PaintedTiles cells = PaintedTiles::read(kept.getValue());
            if (cells != mCells)
            {
                setCells(cells);
            }
        }
        mIsGroundOld = true;
    }

    const TileSheet* Tiles::findSheet() const
    {
        return !file.empty() && hasObject() ? getObject().getWorld().getTiles(file) : nullptr;
    }

    Vector2 Tiles::getTileSize() const
    {
        const TileSheet* pSheet = findSheet();
        const Vector2 size = pSheet != nullptr ? pSheet->getTileSize() : Vector2{ 1.0f, 1.0f };
        CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
        return size;
    }

    TileCell Tiles::findCell(Vector3 point) const
    {
        static constexpr float MOST = (float)PaintedTiles::FURTHEST;
        const Vector2 size = getTileSize();
        const engine::Matrix& place = getObject().getPlace();
        const Vector3 right = { place.m0, place.m1, place.m2 };
        const Vector3 up = { place.m4, place.m5, place.m6 };
        const Vector3 out = cross(right, up);
        const Vector3 along = point - Vector3{ place.m12, place.m13, place.m14 };
        const float whole = dot(out, out); // Nothing when it's squashed flat, and then it's all in the first one
        const auto count = [whole](float far, float each) { return whole > 0.0f && std::isfinite(far / whole) ? (int)std::clamp(std::floor(far / (whole * each)), -MOST, MOST) : 0; };
        CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
        return { count(dot(cross(along, up), out), size.x), count(dot(cross(right, along), out), size.y) };
    }

    std::optional<TileCell> Tiles::findCell(const engine::Ray& ray) const
    {
        const engine::Matrix place = getObject().getPlace();
        const Vector3 out = cross(Vector3{ place.m0, place.m1, place.m2 }, Vector3{ place.m4, place.m5, place.m6 });
        const float into = dot(ray.direction, out);
        const float away = into != 0.0f ? dot(Vector3{ place.m12, place.m13, place.m14 } - ray.origin, out) / into : -1.0f;
        CORE_ASSERT(length(ray.direction) > 0.0f);
        return std::isfinite(away) && away >= 0.0f ? std::optional<TileCell>(findCell(ray.origin + ray.direction * away)) : std::nullopt;
    }

    Vector3 Tiles::findMiddle(TileCell cell) const
    {
        const Vector2 size = getTileSize();
        CORE_ASSERT(std::abs(cell.x) <= PaintedTiles::FURTHEST && std::abs(cell.y) <= PaintedTiles::FURTHEST);
        return transform(Vector3{ ((float)cell.x + 0.5f) * size.x, ((float)cell.y + 0.5f) * size.y, 0.0f }, getObject().getPlace());
    }

    void Tiles::onPrepare(engine::Loader& loader)
    {
        getObject().getWorld().prepareTiles(file, loader);
    }

    void Tiles::onUpdate(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        mSeconds += (double)dt;
    }

    bool Tiles::findBox(engine::Box& box)
    {
        const std::optional<engine::TileArea> area = mCells.findArea();
        if (!area.has_value())
        {
            return false;
        }
        const Vector2 size = getTileSize();
        box.lowest = { (float)area->lowest.x * size.x, (float)area->lowest.y * size.y, 0.0f };
        box.highest = { (float)(area->highest.x + 1) * size.x, (float)(area->highest.y + 1) * size.y, 0.0f };
        CORE_ASSERT(box.highest.x > box.lowest.x);
        return true;
    }

    engine::RayHit Tiles::castRay(const engine::Ray& ray)
    {
        engine::RayHit hit;
        const std::optional<TileCell> cell = findCell(ray);
        if (!cell.has_value() || mCells.get(*cell).empty())
        {
            return hit;
        }
        const engine::Matrix place = getObject().getPlace();
        const Vector3 out = normalize(cross(Vector3{ place.m0, place.m1, place.m2 }, Vector3{ place.m4, place.m5, place.m6 }));
        const Vector3 way = normalize(ray.direction);
        hit.isHit = true;
        hit.distance = dot(Vector3{ place.m12, place.m13, place.m14 } - ray.origin, out) / dot(way, out);
        hit.point = ray.origin + way * hit.distance;
        hit.normal = dot(way, out) < 0.0f ? out : -out;
        CORE_ASSERT(std::isfinite(hit.distance));
        return hit;
    }

    FlatOrder Tiles::findOrder(Vector3 forward) const
    {
        constexpr float STEPS = 1000.0f; // As in Sprite
        const Vector3 position = getObject().getWorldPosition();
        CORE_ASSERT(std::isfinite(position.x + position.y + position.z));
        return { .layer = layer, .away = std::round(dot(position, forward) * STEPS), .foot = std::numeric_limits<float>::infinity() };
    }

    TileCell Tiles::findPart(TileCell cell)
    {
        const TileCell part = { (int)std::floor((float)cell.x / (float)ACROSS), (int)std::floor((float)cell.y / (float)ACROSS) };
        CORE_ASSERT(part.x * ACROSS <= cell.x && part.y * ACROSS <= cell.y);
        return part;
    }

    void Tiles::noteChanged(TileCell cell)
    {
        // What's beside it may join to it
        for (const TileCell& near : { TileCell{ cell.x - 1, cell.y - 1 }, TileCell{ cell.x + 1, cell.y - 1 }, TileCell{ cell.x - 1, cell.y + 1 }, TileCell{ cell.x + 1, cell.y + 1 } })
        {
            mOldParts[findPart(near)] = true;
        }
        CORE_ASSERT(!mOldParts.empty());
    }

    void Tiles::makeMeshes(const TileSheet& sheet)
    {
        CORE_ASSERT(sheet.isLoaded());
        if (mpMadeFrom != &sheet || mMadeVersion != sheet.getVersion())
        {
            mParts.clear();
            mCells.forAll([this](TileCell cell, const std::string& /*tile*/) { mOldParts[findPart(cell)] = true; });
            mpMadeFrom = &sheet;
            mMadeVersion = sheet.getVersion();
        }
        for (const std::pair<const TileCell, bool>& old : mOldParts)
        {
            const TileCell first = { old.first.x * ACROSS, old.first.y * ACROSS };
            const engine::MeshData data = engine::makeTileMesh(mCells, sheet, { first, { first.x + ACROSS - 1, first.y + ACROSS - 1 } });
            if (data.positions.empty())
            {
                mParts.erase(old.first);
                continue;
            }
            Part& part = mParts[old.first];
            part.mesh = engine::Mesh(data);
            part.box = part.mesh.getBox();
        }
        mOldParts.clear();
        CORE_ASSERT(mParts.size() <= mCells.getCount());
    }

    template<typename Paint> void Tiles::forSeen(const Drawing& drawing, Paint draw)
    {
        const TileSheet* pSheet = findSheet();
        if (pSheet == nullptr || !pSheet->isLoaded())
        {
            return;
        }
        makeMeshes(*pSheet);
        const engine::Matrix place = getObject().getPlace();
        const Vector2 size = pSheet->getPictureSize();
        const engine::TextureHandle picture = pSheet->getTexture(pSheet->findFrame(mSeconds)).getHandle();
        CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
        for (const std::pair<const TileCell, Part>& part : mParts)
        {
            if (drawing.canSee(part.second.box, place))
            {
                draw(engine::SpritePainter::Piece{ &part.second.mesh, picture, { 0.0f, 0.0f, size.x, size.y }, pSheet->isCrisp(), place, tint });
            }
        }
        CORE_ASSERT(mOldParts.empty());
    }

    void Tiles::onDraw(const Drawing& drawing)
    {
        if (drawing.isOutline || (castsShadow && drawing.lighting.isCasting()))
        {
            forSeen(drawing, [&drawing](const engine::SpritePainter::Piece& piece) { engine::SpritePainter::draw(piece, drawing.lighting); });
        }
    }

    void Tiles::paint(const Drawing& drawing, engine::SpritePainter& painter)
    {
        CORE_ASSERT(!drawing.lighting.isCasting());
        const bool isInLight = isLit || drawing.lighting.isShowingPart();
        forSeen(drawing, [&drawing, &painter, isInLight](const engine::SpritePainter::Piece& piece) { isInLight ? engine::SpritePainter::draw(piece, drawing.lighting) : painter.draw(piece); });
    }

    void Tiles::onStart()
    {
        CORE_ASSERT(!mIsIn);
        mPlace = getObject().getWorldPosition();
        mTurn = getObject().getWorldTurn();
        putIn();
    }

    void Tiles::onStop()
    {
        CORE_ASSERT(mIsIn);
        takeOut();
        mIsCarried = false;
        mSeconds = 0.0;
        CORE_ASSERT(mColliders.empty());
    }

    void Tiles::putIn()
    {
        CORE_ASSERT(mColliders.empty());
        const TileSheet* pSheet = canStand && isInUse() ? findSheet() : nullptr;
        cyclone::World& physics = getWorld().getPhysics();
        mpBody.reset();
        if (pSheet != nullptr)
        {
            makeColliders(*pSheet);
        }
        if (mIsCarried)
        {
            mpBody = std::make_unique<cyclone::RigidBody>();
            mpBody->setMass(0);
            mpBody->setLinearDamping(1);
            mpBody->setAngularDamping(1);
            mpBody->setCanSleep(false);
            mpBody->setAcceleration({ 0, 0, 0 });
            mpBody->setPosition(toCyclone(mPlace));
            mpBody->setOrientation(toCyclone(mTurn));
            physics.bodies.push_back(mpBody.get());
        }
        getWorld().addSolid(*this, mColliders, mpBody.get());
        placeColliders();
        std::transform(mColliders.begin(), mColliders.end(), std::back_inserter(physics.colliders), [](const std::unique_ptr<cyclone::Collider>& pCollider) { return pCollider.get(); });
        mpGroundFrom = pSheet;
        mGroundVersion = pSheet != nullptr ? pSheet->getVersion() : 0;
        mIsGroundOld = false;
        mIsIn = true;
        CORE_ASSERT(mColliders.size() == mOffsets.size());
    }

    void Tiles::takeOut()
    {
        CORE_ASSERT(mIsIn);
        cyclone::World& physics = getWorld().getPhysics();
        for (const std::unique_ptr<cyclone::Collider>& pCollider : mColliders)
        {
            getWorld().tellGone(*pCollider);
            physics.removeCollider(*pCollider);
        }
        std::erase(physics.bodies, mpBody.get());
        getWorld().removeSolid(*this);
        mColliders.clear();
        mOffsets.clear();
        mpBody.reset();
        std::for_each(physics.bodies.begin(), physics.bodies.end(), [](cyclone::RigidBody* pBody) { pBody->setAwake(); }); // As what they rested on may be gone
        mIsIn = false;
        CORE_ASSERT(mpBody == nullptr);
    }

    void Tiles::makeColliders(const TileSheet& sheet)
    {
        const Vector3 scale = getObject().getWorldScale();
        const Vector2 size = sheet.getTileSize();
        for (const engine::TileGround& ground : engine::findTileGround(mCells, sheet, seenFrom == SeenFrom::ABOVE))
        {
            const Vector2 middle = (ground.lowest + ground.highest) * 0.5f;
            mColliders.push_back(makeCollider(ground, size, scale));
            mColliders.back()->isPlatform = ground.isPlatform;
            mOffsets.push_back(engine::makeTranslation(multiply(Vector3{ middle.x * size.x, middle.y * size.y, 0.0f }, scale)));
        }
        CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
        CORE_ASSERT(mColliders.size() == mOffsets.size());
    }

    // About the middle of the box that's around it
    std::unique_ptr<cyclone::Collider> Tiles::makeCollider(const engine::TileGround& ground, Vector2 size, Vector3 scale) const
    {
        static constexpr float THINNEST = 0.001f;
        const auto measure = [](float length) { return std::max(std::abs(length) * 0.5f, THINNEST); };
        const Vector3 half = { measure((ground.highest.x - ground.lowest.x) * size.x * scale.x), measure((ground.highest.y - ground.lowest.y) * size.y * scale.y), measure(depth) };
        CORE_ASSERT(half.x > 0.0f && half.y > 0.0f && half.z > 0.0f);
        if (!ground.isSlope())
        {
            return std::make_unique<cyclone::BoxCollider>(toCyclone(half));
        }
        // The outline from the front, anticlockwise, without a corner where one side is nothing
        const bool isMirrored = scale.x < 0.0f;
        const float whole = ground.highest.y - ground.lowest.y;
        const float left = (isMirrored ? ground.right : ground.left) / whole;
        const float right = (isMirrored ? ground.left : ground.right) / whole;
        std::vector<Vector2> outline = { { -half.x, -half.y }, { half.x, -half.y } };
        if (right > 0.0f)
        {
            outline.push_back({ half.x, half.y * (right * 2.0f - 1.0f) });
        }
        if (left > 0.0f)
        {
            outline.push_back({ -half.x, half.y * (left * 2.0f - 1.0f) });
        }
        const int count = (int)outline.size();
        std::vector<cyclone::Vector3> corners;
        std::vector<std::vector<int>> faces(2);
        for (int i = 0; i < count; i++)
        {
            const Vector2& corner = outline[(std::size_t)i];
            corners.push_back(toCyclone(Vector3{ corner.x, corner.y, half.z }));
            corners.push_back(toCyclone(Vector3{ corner.x, corner.y, -half.z }));
            faces[0].push_back(i * 2);
            faces[1].push_back(i * 2 + 1);
            const int next = (i + 1) % count * 2;
            faces.push_back({ i * 2, next, next + 1, i * 2 + 1 });
        }
        std::unique_ptr<cyclone::ConvexCollider> pSlope = std::make_unique<cyclone::ConvexCollider>();
        pSlope->setShape(corners, faces);
        CORE_ASSERT(pSlope->getVolume() > 0);
        return pSlope;
    }

    void Tiles::placeColliders()
    {
        CORE_ASSERT(mColliders.size() == mOffsets.size());
        const engine::Matrix place = mpBody == nullptr ? engine::makeRotation(mTurn) * engine::makeTranslation(mPlace) : engine::makeTranslation({});
        for (std::size_t i = 0; i < mColliders.size(); i++)
        {
            mColliders[i]->pBody = mpBody.get();
            mColliders[i]->offset = toCyclone(mOffsets[i] * place);
            mColliders[i]->updateInternals();
        }
        CORE_ASSERT(std::isfinite(mPlace.x + mPlace.y + mPlace.z));
    }

    void Tiles::beforeStep(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        const Vector3 place = getObject().getWorldPosition();
        const engine::Quaternion turn = getObject().getWorldTurn();
        const TileSheet* pSheet = canStand && isInUse() ? findSheet() : nullptr;
        const bool hasMoved = distance(place, mPlace) > 0.0f || turn.x != mTurn.x || turn.y != mTurn.y || turn.z != mTurn.z || turn.w != mTurn.w;
        const bool isOther = pSheet != mpGroundFrom || (pSheet != nullptr && pSheet->getVersion() != mGroundVersion);
        if (mIsGroundOld || isOther || (hasMoved && !mIsCarried))
        {
            mIsCarried = mIsCarried || hasMoved;
            takeOut();
            putIn();
        }
        if (mpBody != nullptr)
        {
            mPlace = place;
            mTurn = turn;
            carry(dt);
        }
        CORE_ASSERT(mIsIn);
    }

    // The physics doesn't move it, but looks at its speed to take along what's on it
    void Tiles::carry(float dt)
    {
        CORE_ASSERT(mpBody != nullptr);
        const Vector3 travel = mPlace - engine::toEngine(mpBody->getPosition());
        mpBody->setLinearVelocity(toCyclone(travel / dt));
        mpBody->setPosition(toCyclone(mPlace));
        mpBody->setOrientation(toCyclone(mTurn));
        placeColliders();
        CORE_ASSERT(std::isfinite(length(travel)));
    }
}
