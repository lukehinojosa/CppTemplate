#include "GroundSand.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <utility>

#include <core/Assert.h>
#include <cyclone/shapeQueries.h>
#include <engine/Conversions.h>
#include <engine/FrameCosts.h>
#include <engine/Parallel.h>
#include <engine/SandMesh.h>
#include <engine/Tools.h>

#include "objects/Solid.h"
#include "objects/Water.h"
#include "objects/World.h"

namespace objects
{
    using engine::GroundArea;
    using engine::GroundPoint;
    using engine::LooseSand;
    using engine::Vector3;

    namespace
    {
        constexpr float STEP = 1.0f / 60.0f; // Seconds between LooseSand::step()
        constexpr int MOST_STEPS = 2; // At once, as it may slow down rather than the game
        constexpr int SMOOTH_PART = 16; // Squares each way
        constexpr int STOOD_EVERY = 4; // Points
        constexpr int STOOD_WAITS = 4; // Steps between making those that move again
        constexpr int LEFT_WAITS = 32; // The same where there's nobody and nothing
        constexpr float THICKNESS = 0.5f; // Metres, so what falls fast doesn't go through
        constexpr float SECOND = 12.0f; // Metres, from where every second point is drawn
        constexpr int MOST_MESHES = 64; // Made again in a frame, nearest first
        constexpr std::size_t MOST_KEPT = (std::size_t)64 * 1024 * 1024; // Bytes

        std::vector<cyclone::Vector3> toCorners(std::span<const Vector3> positions, Vector3 middle)
        {
            std::vector<cyclone::Vector3> corners(positions.size());
            std::transform(positions.begin(), positions.end(), corners.begin(), [middle](Vector3 place) { return engine::toCyclone(place - middle); });
            CORE_ASSERT(corners.size() == positions.size());
            return corners;
        }
    }

    GroundSand::~GroundSand()
    {
        CORE_ASSERT(!mIsIn);
    }

    void GroundSand::lieOn(const engine::PaintedGround& ground, const engine::SandSettings& settings)
    {
        CORE_ASSERT(!mIsIn);
        mpGround = &ground;
        mSettings = settings;
        mSand.lieOn(ground, settings);
        mSmooth.clear();
        makeSmooth();
        matchShapes();
        CORE_ASSERT(mShapes.size() == mSand.getTileCount());
    }

    void GroundSand::smoothen(const GroundArea& area)
    {
        mSand.smoothen(area.grow(1));
        std::for_each(mSmooth.begin(), mSmooth.end(), [&area](Smooth& smooth) { smooth.isOld = smooth.isOld || smooth.area.touches(area.grow(1)); });
        matchShapes();
        CORE_ASSERT(mShapes.size() == mSand.getTileCount());
    }

    GroundArea GroundSand::findSquares(GroundPoint tile) const
    {
        const auto divide = [this](int point) { return (int)std::floor((float)point / (float)mSand.getPerSquare()); };
        const GroundPoint low = { tile.x * LooseSand::TILE, tile.z * LooseSand::TILE };
        const GroundPoint high = { low.x + LooseSand::TILE - 1, low.z + LooseSand::TILE - 1 };
        CORE_ASSERT(mSand.getPerSquare() > 0);
        return { { divide(low.x), divide(low.z) }, { divide(high.x) + 1, divide(high.z) + 1 } };
    }

    Vector3 GroundSand::findMiddle(const GroundArea& area) const
    {
        const GroundPoint middle = { (area.lowest.x + area.highest.x) / 2, (area.lowest.z + area.highest.z) / 2 };
        CORE_ASSERT(mpGround != nullptr);
        return { (float)middle.x * mSettings.apart, mpGround->getHeight(middle), (float)middle.z * mSettings.apart };
    }

    void GroundSand::makeSmooth()
    {
        const GroundArea all = mpGround->getArea();
        for (int z = all.lowest.z; z < all.highest.z; z += SMOOTH_PART)
        {
            for (int x = all.lowest.x; x < all.highest.x; x += SMOOTH_PART)
            {
                const GroundArea area = { { x, z }, { std::min(x + SMOOTH_PART, all.highest.x), std::min(z + SMOOTH_PART, all.highest.z) } };
                bool isLoose = false;
                for (int i = 0; i < SMOOTH_PART * SMOOTH_PART && !isLoose; i++)
                {
                    isLoose = mSand.isLooseSquare({ x + i % SMOOTH_PART, z + i / SMOOTH_PART });
                }
                if (isLoose)
                {
                    mSmooth.push_back({ .area = area });
                }
            }
        }
        CORE_ASSERT(all.highest.x > all.lowest.x);
    }

    // Tiles come one by one while something's going on, and are others altogether once it's rewound
    void GroundSand::matchShapes()
    {
        const std::size_t count = mSand.getTileCount();
        std::size_t same = 0;
        while (same < std::min(count, mShapes.size()) && mShapes[same].place == mSand.getTile(same).place) // Bounded: goes on by one each time
        {
            same++;
        }
        if (same == count && count == mShapes.size())
        {
            return;
        }
        std::unordered_map<std::int64_t, Shape> others;
        const auto makeKey = [](GroundPoint place) { return (std::int64_t)place.x * 1000003 + place.z; };
        for (std::size_t i = same; i < mShapes.size(); i++)
        {
            mChanged = mChanged.join(findSquares(mShapes[i].place));
            others.emplace(makeKey(mShapes[i].place), std::move(mShapes[i]));
        }
        mShapes.resize(same);
        for (std::size_t i = same; i < count; i++)
        {
            const GroundPoint place = mSand.getTile(i).place;
            const std::unordered_map<std::int64_t, Shape>::iterator it = others.find(makeKey(place));
            mShapes.push_back(it != others.end() ? std::move(it->second) : Shape{ .place = place });
            it != others.end() ? void(others.erase(it)) : void();
            mChanged = mChanged.join(findSquares(place));
        }
        for (const std::unordered_map<std::int64_t, Shape>::value_type& other : others)
        {
            mIsIn && other.second.pCollider != nullptr ? removeCollider(*other.second.pCollider) : void();
        }
        std::for_each(mSmooth.begin(), mSmooth.end(), [this](Smooth& smooth) { smooth.isOld = smooth.isOld || smooth.area.touches(mChanged); });
        CORE_ASSERT(mShapes.size() == count);
    }

    GroundArea GroundSand::takeChanged()
    {
        CORE_ASSERT(mpGround != nullptr);
        return std::exchange(mChanged, GroundArea::nothing());
    }

    void GroundSand::addCollider(cyclone::MeshCollider& collider, Vector3 middle)
    {
        CORE_ASSERT(mIsIn);
        putAt(collider, middle);
        mWorld.addCollider(mOwner, collider);
        mWorld.getPhysics().colliders.push_back(&collider);
    }

    void GroundSand::putAt(cyclone::MeshCollider& collider, Vector3 middle) const
    {
        CORE_ASSERT(std::isfinite(middle.x + middle.y + middle.z));
        collider.offset = engine::toCyclone(engine::makeTranslation(mPlace + middle));
        collider.updateInternals();
    }

    void GroundSand::removeCollider(const cyclone::MeshCollider& collider)
    {
        CORE_ASSERT(mIsIn);
        mWorld.removeCollider(collider);
    }

    void GroundSand::putIn(Vector3 place)
    {
        CORE_ASSERT(!mIsIn);
        mIsIn = true;
        mPlace = place;
        updateSmooth();
        for (const Shape& shape : mShapes)
        {
            shape.pCollider != nullptr ? addCollider(*shape.pCollider, findMiddle(findSquares(shape.place))) : void();
        }
        updateTiles();
        CORE_ASSERT(mIsIn);
    }

    void GroundSand::takeOut()
    {
        CORE_ASSERT(mIsIn);
        for (Smooth& smooth : mSmooth)
        {
            std::exchange(smooth.isIn, false) ? removeCollider(*smooth.pCollider) : void();
        }
        for (const Shape& shape : mShapes)
        {
            shape.pCollider != nullptr ? removeCollider(*shape.pCollider) : void();
        }
        mBodies.clear();
        mIsIn = false;
        CORE_ASSERT(!mIsIn);
    }

    void GroundSand::updateSmooth()
    {
        CORE_ASSERT(mIsIn);
        const engine::GroundLook look = { .apart = mSettings.apart, .isCovered = [this](GroundPoint square) { return !mSand.isLooseSquare(square) || mSand.isTiled(square); } };
        for (Smooth& smooth : mSmooth)
        {
            const Vector3 middle = findMiddle(smooth.area);
            if (smooth.pCollider == nullptr)
            {
                smooth.pCollider = std::make_unique<cyclone::MeshCollider>();
                smooth.pCollider->thickness = (cyclone::real)THICKNESS;
                smooth.pCollider->layers = engine::SAND_LAYER;
            }
            if (std::exchange(smooth.isOld, false))
            {
                const engine::MeshData data = engine::makeGroundMesh(*mpGround, smooth.area, look);
                smooth.pCollider->setTriangles(toCorners(data.positions, middle), { data.indices.begin(), data.indices.end() });
                putAt(*smooth.pCollider, middle);
            }
            const bool isWanted = !smooth.pCollider->getTriangles().empty();
            if (isWanted != smooth.isIn)
            {
                isWanted ? addCollider(*smooth.pCollider, middle) : removeCollider(*smooth.pCollider);
                smooth.isIn = isWanted;
            }
        }
        CORE_ASSERT(mpGround != nullptr);
    }

    void GroundSand::shapeTile(std::size_t which)
    {
        constexpr int ACROSS = LooseSand::TILE / STOOD_EVERY + 1;
        const LooseSand::TileView tile = mSand.getTile(which);
        Shape& shape = mShapes[which];
        LooseSand::Heights heights{};
        mSand.readAround(which, heights);
        const Vector3 middle = findMiddle(findSquares(tile.place));
        std::vector<cyclone::Vector3> corners;
        std::vector<int> indices;
        corners.reserve((std::size_t)ACROSS * ACROSS);
        indices.reserve((std::size_t)LooseSand::TILE * LooseSand::TILE);
        for (int i = 0; i < ACROSS * ACROSS; i++)
        {
            const int x = i % ACROSS * STOOD_EVERY;
            const int z = i / ACROSS * STOOD_EVERY;
            const float height = heights[LooseSand::findPlace(x + 1, z + 1, LooseSand::AROUND)];
            const Vector3 place = { (float)(tile.place.x * LooseSand::TILE + x) * mSand.getCell(), height, (float)(tile.place.z * LooseSand::TILE + z) * mSand.getCell() };
            corners.push_back(engine::toCyclone(place - middle));
            if (i % ACROSS + 1 < ACROSS && i / ACROSS + 1 < ACROSS)
            {
                indices.insert(indices.end(), { i, i + ACROSS, i + 1, i + 1, i + ACROSS, i + ACROSS + 1 });
            }
        }
        shape.pCollider->setTriangles(corners, indices);
        putAt(*shape.pCollider, middle);
        shape.stood = { tile.looks, tile.looksFar };
        CORE_ASSERT(!shape.pCollider->getTriangles().empty());
    }

    void GroundSand::findBusy()
    {
        constexpr float NEAR = 1.0f; // Metres
        mBusy.clear();
        for (const cyclone::Collider* pCollider : mWorld.getPhysics().colliders)
        {
            const cyclone::RigidBody* pBody = pCollider->pBody;
            if (pBody != nullptr && !pCollider->isTrigger && (pBody->isAwake() || !pBody->hasFiniteMass()))
            {
                const Vector3 at = engine::toEngine(pCollider->getAxis(3)) - mPlace;
                const float speed = (float)pBody->getLinearVelocity().magnitude();
                mBusy.push_back({ at.x, std::max((float)cyclone::ShapeQueries::getReach(*pCollider), 0.0f) + NEAR + speed * STEP * (float)LEFT_WAITS, at.z });
            }
        }
        CORE_ASSERT(mBusy.size() <= mWorld.getPhysics().colliders.size());
    }

    bool GroundSand::isBusy(GroundPoint tile) const
    {
        const float wide = (float)LooseSand::TILE * mSand.getCell();
        const Vector3 low = { (float)tile.x * wide, 0.0f, (float)tile.z * wide };
        CORE_ASSERT(wide > 0.0f);
        return std::any_of(mBusy.begin(), mBusy.end(), [low, wide](Vector3 each)
        {
            const float x = std::max({ low.x - each.x, each.x - low.x - wide, 0.0f });
            const float z = std::max({ low.z - each.z, each.z - low.z - wide, 0.0f });
            return x * x + z * z < each.y * each.y;
        });
    }

    void GroundSand::updateTiles()
    {
        CORE_ASSERT(mIsIn);
        mOld.clear();
        findBusy();
        for (std::size_t i = 0; i < mShapes.size(); i++)
        {
            const LooseSand::TileView tile = mSand.getTile(i);
            const bool isOther = mShapes[i].stood[0] != tile.looks;
            const bool isNear = isOther && isBusy(tile.place);
            const bool isOld = isNear || (isOther && mShapes[i].stood[1] != tile.looksFar);
            const int waits = !isNear ? LEFT_WAITS : tile.isMoving ? STOOD_WAITS : 1;
            const bool isDue = isOld && (mSteps + (int)i) % waits == 0; // By turns, so that no step has all the work
            if (mShapes[i].pCollider == nullptr || isDue)
            {
                mOld.push_back(i);
            }
        }
        for (const std::size_t which : mOld)
        {
            Shape& shape = mShapes[which];
            if (shape.pCollider == nullptr)
            {
                shape.pCollider = std::make_unique<cyclone::MeshCollider>();
                shape.pCollider->thickness = (cyclone::real)THICKNESS;
                shape.pCollider->layers = engine::SAND_LAYER;
                addCollider(*shape.pCollider, findMiddle(findSquares(shape.place)));
            }
        }
        engine::parallelFor((int)mOld.size(), [this](int first, int end)
        {
            for (int i = first; i < end; i++)
            {
                shapeTile(mOld[(std::size_t)i]);
            }
        }, 2);
        CORE_ASSERT(mOld.size() <= mShapes.size());
    }

    void GroundSand::stepGrains(std::span<Water* const> waters, float dt)
    {
        constexpr float SPLASHES = 0.0002f; // Cubic metres
        constexpr float DRY = -1.0e6f;
        CORE_ASSERT(dt > 0.0f);
        if (mGrains.getGrains().empty())
        {
            return;
        }
        const engine::CostPart part("Handfuls", engine::CostPart::Of::PROCESSOR);
        mThings.clear();
        for (const cyclone::Collider* pCollider : mWorld.getPhysics().colliders)
        {
            const bool isGround = pCollider->type == cyclone::ColliderType::Mesh && mWorld.findOwner(*pCollider) == &mOwner.getObject();
            !pCollider->isTrigger && !isGround ? mThings.push_back(pCollider) : void();
        }
        engine::LooseGrains::Around around = { .colliders = mThings, .middle = mPlace };
        const auto findIn = [waters](Vector3 place)
        {
            const auto it = std::find_if(waters.begin(), waters.end(), [place](const Water* pWater) { return pWater->getDepth(place) > 0.0f; });
            return it != waters.end() ? *it : nullptr;
        };
        if (!waters.empty())
        {
            around.findWater = [this, findIn](float x, float z)
            {
                const Vector3 place = mPlace + Vector3{ x, 0.0f, z };
                const Water* pWater = findIn(place);
                return pWater != nullptr ? pWater->getSurface(place) - mPlace.y : DRY;
            };
        }
        mGrains.step(mSand, around, dt);
        const engine::LooseGrains::Splash& splash = mGrains.getSplash();
        mSplashed += splash.cubicMetres;
        if (!waters.empty() && splash.cubicMetres > 0.0f && mSplashed > SPLASHES)
        {
            Water* pWater = findIn(splash.place + mPlace);
            pWater = pWater != nullptr ? pWater : waters.front();
            pWater->splash(splash.place + mPlace, std::cbrt(mSplashed) * 0.6f, splash.speed);
            mSplashed = 0.0f;
        }
    }

    void GroundSand::step(float firmness, std::span<Water* const> waters, float dt)
    {
        CORE_ASSERT(mIsIn);
        CORE_ASSERT(dt > 0.0f);
        const engine::CostPart part("Sand", engine::CostPart::Of::PROCESSOR);
        {
            const engine::CostPart each("Things in it", engine::CostPart::Of::PROCESSOR);
            mBodies.step(mSand, mWorld.getPhysics(), mPlace, firmness, dt);
        }
        for (const engine::SandBodies::Landing& landing : mBodies.getLandings())
        {
            mWorld.tellLanding(*landing.pCollider->pBody, mOwner.getObject(), landing.place, landing.speed);
        }
        mTreads.step(mWorld, mSand, mPlace, dt);
        stepGrains(waters, dt);
        mWaited = std::min(mWaited + dt, STEP * ((float)MOST_STEPS + 0.5f));
        while (mWaited >= STEP * 0.999f) // Bounded: by the line above
        {
            const engine::CostPart each("Sliding", engine::CostPart::Of::PROCESSOR);
            mWaited -= STEP;
            mSand.step();
        }
        mSteps++;
        const engine::CostPart each("What's walked on", engine::CostPart::Of::PROCESSOR);
        matchShapes();
        updateSmooth();
        updateTiles();
    }

    int GroundSand::chooseEvery(float away, Shape& shape)
    {
        constexpr float FOURTH = 25.0f;
        constexpr int WAITS = 60; // Looks before it goes back, as the next may be from another place that's nearer
        CORE_ASSERT(away >= 0.0f);
        const int wanted = away > FOURTH ? 4 : away > SECOND ? 2 : 1;
        shape.unneeded = wanted > shape.every ? shape.unneeded + 1 : 0;
        return shape.every == 0 || wanted < shape.every || shape.unneeded > WAITS ? wanted : shape.every;
    }

    void GroundSand::makeMeshes(const engine::PaintedGround& ground, const engine::GroundLook& look, std::span<const Vector3> eyes)
    {
        struct Wanted
        {
            std::size_t which = 0;
            float away = 0.0f;
            int every = 1;
        };
        CORE_ASSERT(engine::isWindowOpen());
        CORE_ASSERT(mShapes.size() == mSand.getTileCount());
        const bool isRecolored = std::exchange(mColors, look.colors) != look.colors;
        std::vector<Wanted> wanted;
        mFrames = (mFrames + 1) % 1024;
        for (std::size_t i = 0; i < mShapes.size(); i++)
        {
            Shape& shape = mShapes[i];
            const Vector3 middle = findMiddle(findSquares(shape.place));
            float away = 10000.0f;
            std::for_each(eyes.begin(), eyes.end(), [&away, middle](Vector3 eye) { away = std::min(away, distance(eye, middle)); });
            const int every = chooseEvery(away, shape);
            const int waits = away < 3.0f ? 1 : away < 6.0f ? 2 : away < SECOND ? 4 : 8; // Frames, as nobody sees a grain move from further off
            const bool isFar = away > SECOND * 0.5f;
            const bool isOld = shape.seen[isFar ? 1 : 0] != mSand.getDrawn(i, isFar) && (mFrames + (int)i) % waits == 0;
            if (!shape.mesh.isLoaded() || isOld || shape.every != every || isRecolored)
            {
                wanted.push_back({ i, shape.mesh.isLoaded() ? away : -1.0f, every }); // One that isn't there leaves a hole
            }
        }
        std::sort(wanted.begin(), wanted.end(), [](const Wanted& one, const Wanted& other) { return one.away < other.away; });
        const std::size_t missing = (std::size_t)std::count_if(wanted.begin(), wanted.end(), [](const Wanted& each) { return each.away < 0.0f; });
        wanted.resize(isRecolored ? wanted.size() : std::min(wanted.size(), std::max(missing, (std::size_t)MOST_MESHES)));
        std::vector<engine::MeshData> made(wanted.size());
        engine::parallelFor((int)wanted.size(), [this, &wanted, &made, &ground, &look](int first, int end)
        {
            for (int i = first; i < end; i++)
            {
                made[(std::size_t)i] = engine::makeSandMesh(mSand, wanted[(std::size_t)i].which, ground, look, wanted[(std::size_t)i].every);
            }
        });
        for (std::size_t i = 0; i < wanted.size(); i++)
        {
            Shape& shape = mShapes[wanted[i].which];
            shape.mesh = engine::Mesh(made[i]);
            shape.box = shape.mesh.getBox();
            shape.seen = { mSand.getDrawn(wanted[i].which), mSand.getDrawn(wanted[i].which, true) };
            shape.every = wanted[i].every;
        }
        if (!eyes.empty())
        {
            mMap.follow(mSand, eyes.front());
        }
    }

    void GroundSand::followGrains(const engine::Lighting& lighting, engine::Color color, std::span<const Vector3> eyes)
    {
        CORE_ASSERT(engine::isWindowOpen());
        mGrainShapes.follow(mGrains, lighting, color, eyes);
    }

    void GroundSand::draw(const Drawing& drawing, const engine::Matrix& place, const engine::Material& material) const
    {
        CORE_ASSERT(material.pShader != nullptr);
        for (const Shape& shape : mShapes)
        {
            if (shape.mesh.isLoaded() && drawing.canSee(shape.box, place))
            {
                drawMesh(shape.mesh, place, material);
            }
        }
    }

    int GroundSand::keep()
    {
        static int sLast = 0; // So no two are ever the same, whichever ground they're of
        if (mSand.getVersion() == mMomentVersion && mGrains.getVersion() == mMomentGrains)
        {
            return mMoment;
        }
        mMoment = ++sLast;
        mMomentVersion = mSand.getVersion();
        mMomentGrains = mGrains.getVersion();
        engine::LooseSand::Kept now = mSand.keep();
        engine::LooseGrains::Kept grains = mGrains.keep();
        const std::size_t bytes = (!mMoments.empty() ? now.countOthers(mMoments.back().sand) : 0) + grains.grains.size() * sizeof(engine::LooseGrains::Grain);
        mMoments.push_back({ mMoment, bytes, std::move(now), std::move(grains) });
        mMomentBytes += bytes;
        while (mMomentBytes > MOST_KEPT && mMoments.size() > 1) // Bounded: one less each time
        {
            mMomentBytes -= mMoments.front().bytes;
            mMoments.pop_front();
        }
        CORE_ASSERT(!mMoments.empty());
        return mMoment;
    }

    void GroundSand::goTo(int moment)
    {
        const std::deque<Kept>::const_iterator it = std::find_if(mMoments.begin(), mMoments.end(), [moment](const Kept& kept) { return kept.moment == moment; });
        if (it == mMoments.end() || (moment == mMoment && mSand.getVersion() == mMomentVersion && mGrains.getVersion() == mMomentGrains))
        {
            return;
        }
        mSand.putBack(it->sand);
        mGrains.putBack(it->grains);
        mBodies.clear();
        mMoment = moment;
        mMomentVersion = mSand.getVersion();
        mMomentGrains = mGrains.getVersion();
        matchShapes();
        CORE_ASSERT(mShapes.size() == mSand.getTileCount());
    }
}
