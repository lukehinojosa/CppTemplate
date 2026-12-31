#include "objects/Plants.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <iterator>
#include <numbers>
#include <utility>

#include <core/Assert.h>
#include <cyclone/meshCollider.h>
#include <engine/Conversions.h>
#include <engine/Lighting.h>

#include "objects/Ground.h"
#include "objects/World.h"

namespace objects
{
    using engine::InstancedMesh;
    using engine::PaintedSpots;
    using engine::PlantKind;
    using engine::Vector2;
    using engine::Vector3;

    namespace
    {
        engine::Box join(const engine::Box& one, const engine::Box& other)
        {
            CORE_ASSERT(other.highest.x >= other.lowest.x);
            return { { std::min(one.lowest.x, other.lowest.x), std::min(one.lowest.y, other.lowest.y), std::min(one.lowest.z, other.lowest.z) },
                     { std::max(one.highest.x, other.highest.x), std::max(one.highest.y, other.highest.y), std::max(one.highest.z, other.highest.z) } };
        }
    }

    const std::vector<std::string_view>& Plants::getKindNames()
    {
        static const std::vector<std::string_view> names = { "pines", "trees", "bushes", "stones", "flowers", "reeds" };
        CORE_ASSERT(names.size() == (std::size_t)engine::PLANT_KINDS);
        return names;
    }

    void Plants::visit(Properties& values)
    {
        const bool isSolidKind = kind == PlantKind::PINE || kind == PlantKind::BROADLEAF || kind == PlantKind::STONE;
        values("kind", kind, { .choices = getKindNames() });
        values("tint", tint, { .help = "Multiplies their own colours" });
        values("size", size, { .help = "Of all of them, next to how large each was put there", .least = 0.1, .most = 10.0 });
        values("canStand", canStand, { .help = "Trunks and stones are in the way. Off, everything goes through them.", .isUsed = isSolidKind });
        values("castsShadow", castsShadow);
        if (mIsKeptOld)
        {
            mKept = mSpots.write().write(false);
            mIsKeptOld = false;
        }
        const auto write = [this](const core::Data& data) { setSpots(PaintedSpots::read(data)); };
        Property spots = { .name = "spots", .kind = Property::Kind::CELLS, .hints = { .help = "Where each of them is", .isUsed = false }, .read = [this]() { return mSpots.write(); }, .write = write };
        spots.check = [](const core::Data& data) { return PaintedSpots::findProblem(data); };
        values.add(std::move(spots), mKept);
        CORE_ASSERT(values.holds("spots"));
    }

    void Plants::setSpots(PaintedSpots spots)
    {
        mSpots = std::move(spots);
        mIsKeptOld = true;
        mChanges++;
        CORE_ASSERT(mSpots.getCount() <= PaintedSpots::MOST);
    }

    // What's kept of the spots is when it was rewound
    void Plants::onChanged()
    {
        if (mIsKeptOld)
        {
            return;
        }
        const core::Result<core::Data> kept = core::Data::read(mKept);
        CORE_ASSERT(kept.isOk());
        PaintedSpots spots = PaintedSpots::read(kept.getValue());
        if (spots != mSpots)
        {
            setSpots(std::move(spots));
        }
    }

    int Plants::findShape(const PaintedSpots::Spot& spot)
    {
        const std::uint32_t mixed = std::bit_cast<std::uint32_t>(spot.at.x) * 73856093u ^ std::bit_cast<std::uint32_t>(spot.at.y) * 19349663u;
        CORE_ASSERT(CHOICES > 0);
        return (int)((mixed ^ (mixed >> 15u)) % (std::uint32_t)CHOICES);
    }

    std::uint64_t Plants::findState(std::span<const Ground* const> grounds) const
    {
        constexpr std::uint64_t SPREAD = 0x9E3779B97F4A7C15u;
        const Vector3 place = getObject().getWorldPosition();
        std::uint64_t state = (std::uint64_t)mChanges + 1;
        const auto mix = [&state](std::uint32_t value) { state = (state ^ value) * SPREAD; };
        for (const float value : { place.x, place.y, place.z, size })
        {
            mix(std::bit_cast<std::uint32_t>(value));
        }
        mix((std::uint32_t)tint.r << 16u | (std::uint32_t)tint.g << 8u | tint.b);
        for (const Ground* pGround : grounds)
        {
            const Vector3 under = pGround->getObject().getWorldPosition();
            mix((std::uint32_t)pGround->getVersion());
            mix(std::bit_cast<std::uint32_t>(under.x) ^ std::bit_cast<std::uint32_t>(under.y) * 3u ^ std::bit_cast<std::uint32_t>(under.z) * 7u);
        }
        CORE_ASSERT(std::isfinite(place.x + place.y + place.z));
        return state;
    }

    engine::Matrix Plants::findPlace(const PaintedSpots::Spot& spot, std::span<const Ground* const> grounds) const
    {
        const Vector3 from = getObject().getWorldPosition();
        const Vector3 at = { from.x + spot.at.x, from.y, from.z + spot.at.y };
        const float scale = spot.size * size;
        CORE_ASSERT(scale > 0.0f);
        const Ground* pUnder = Ground::findUnder(grounds, at);
        const float height = pUnder != nullptr ? pUnder->getHeight(at) : at.y;
        const engine::Quaternion turn = engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, spot.turn * 2.0f * std::numbers::pi_v<float>);
        return engine::makeScale({ scale, scale, scale }) * engine::makeRotation(turn) * engine::makeTranslation({ at.x, height, at.z });
    }

    std::vector<PaintedSpots::Spot> Plants::listShown(std::span<const Ground* const> grounds) const
    {
        const Vector3 from = getObject().getWorldPosition();
        const bool isBared = std::any_of(grounds.begin(), grounds.end(), [](const Ground* pGround) { return pGround->hasPaths(); });
        std::vector<PaintedSpots::Spot> shown = mSpots.getAll();
        CORE_ASSERT(std::isfinite(from.x + from.z));
        isBared ? (void)std::erase_if(shown, [from, grounds](const PaintedSpots::Spot& spot)
        {
            const Vector3 at = { from.x + spot.at.x, from.y, from.z + spot.at.y };
            const Ground* pUnder = Ground::findUnder(grounds, at);
            return pUnder != nullptr && pUnder->isBare(at);
        }) : void();
        return shown;
    }

    const engine::Box& Plants::getOneBox()
    {
        if (mBoxKind != (int)kind)
        {
            const engine::MeshData data = makePlant(kind);
            mBox = { data.positions.front(), data.positions.front() };
            std::for_each(data.positions.begin(), data.positions.end(), [this](Vector3 corner) { mBox = join(mBox, { corner, corner }); });
            mBoxKind = (int)kind;
        }
        CORE_ASSERT(mBox.highest.y > mBox.lowest.y);
        return mBox;
    }

    bool Plants::isWanted() const
    {
        CORE_ASSERT((int)kind < engine::PLANT_KINDS);
        const bool isSolidKind = kind == PlantKind::PINE || kind == PlantKind::BROADLEAF || kind == PlantKind::STONE;
        return isSolidKind && canStand && isInUse() && mSpots.getCount() > 0;
    }

    void Plants::placeAll(std::span<const Ground* const> grounds)
    {
        std::array<std::vector<InstancedMesh::Copy>, CHOICES> copies;
        for (const PaintedSpots::Spot& spot : listShown(grounds))
        {
            copies[(std::size_t)findShape(spot)].push_back({ findPlace(spot, grounds), tint });
        }
        for (std::size_t i = 0; i < copies.size(); i++)
        {
            mMeshes[i].setCopies(copies[i]);
        }
        CORE_ASSERT(std::all_of(mMeshes.begin(), mMeshes.end(), [](const InstancedMesh& mesh) { return mesh.getCount() >= 0; }));
    }

    void Plants::onDrawSoon(const Showing& showing)
    {
        CORE_ASSERT(!showing.lighting.isCasting());
        const std::vector<const Ground*> grounds = Ground::listAll(getObject().getWorld());
        const std::uint64_t state = findState(grounds);
        if (mLoadedKind != (int)kind)
        {
            for (int i = 0; i < CHOICES; i++)
            {
                mMeshes[(std::size_t)i].load(engine::Mesh(makePlant(kind, i)), showing.lighting);
                mMeshes[(std::size_t)i].setSurface(getPlantSurface(kind));
            }
            mLoadedKind = (int)kind;
            mPlacedState = 0;
        }
        std::for_each(mMeshes.begin(), mMeshes.end(), [&showing](InstancedMesh& mesh) { mesh.follow(showing.lighting); });
        if (state != mPlacedState)
        {
            placeAll(grounds);
            mPlacedState = state;
        }
        CORE_ASSERT(mLoadedKind == (int)kind);
    }

    void Plants::onDraw(const Drawing& drawing)
    {
        if (mLoadedKind < 0 || (drawing.lighting.isCasting() && !castsShadow && !drawing.isOutline))
        {
            return;
        }
        for (InstancedMesh& mesh : mMeshes)
        {
            mesh.follow(drawing.lighting);
            mesh.draw(); // Which skips those that can't be seen
        }
        CORE_ASSERT(mLoadedKind == (int)kind);
    }

    bool Plants::findBox(engine::Box& box)
    {
        const std::vector<const Ground*> grounds = Ground::listAll(getObject().getWorld());
        const std::vector<PaintedSpots::Spot> all = listShown(grounds);
        if (all.empty())
        {
            return false;
        }
        const float from = getObject().getWorldPosition().y;
        const engine::Box one = getOneBox();
        box = { { INFINITY, INFINITY, INFINITY }, { -INFINITY, -INFINITY, -INFINITY } };
        for (const PaintedSpots::Spot& spot : all)
        {
            const float scale = spot.size * size;
            const float height = findPlace(spot, grounds).m13 - from;
            const Vector3 foot = { spot.at.x, height, spot.at.y };
            box = join(box, { foot + one.lowest * scale, foot + one.highest * scale });
        }
        CORE_ASSERT(box.highest.x > box.lowest.x);
        return true;
    }

    engine::RayHit Plants::castRay(const engine::Ray& ray)
    {
        const engine::Box one = getOneBox();
        const std::vector<const Ground*> grounds = Ground::listAll(getObject().getWorld());
        engine::RayHit nearest;
        for (const PaintedSpots::Spot& spot : listShown(grounds))
        {
            const engine::Matrix place = findPlace(spot, grounds);
            const float scale = spot.size * size;
            const Vector3 foot = { place.m12, place.m13, place.m14 };
            const engine::RayHit hit = castBox(ray, { foot + one.lowest * scale, foot + one.highest * scale });
            nearest = hit.isHit && (!nearest.isHit || hit.distance < nearest.distance) ? hit : nearest;
        }
        CORE_ASSERT(!nearest.isHit || nearest.distance >= 0.0f);
        return nearest;
    }

    void Plants::onStart()
    {
        CORE_ASSERT(!mIsIn);
        putIn();
        CORE_ASSERT(mIsIn);
    }

    void Plants::onStop()
    {
        CORE_ASSERT(mIsIn);
        takeOut();
        CORE_ASSERT(!mIsIn);
    }

    void Plants::makeCollider(std::span<const Ground* const> grounds)
    {
        std::array<engine::MeshData, CHOICES> solids;
        for (int i = 0; i < CHOICES; i++)
        {
            solids[(std::size_t)i] = makePlantSolid(kind, i);
        }
        std::vector<cyclone::Vector3> corners;
        std::vector<int> indices;
        for (const PaintedSpots::Spot& spot : listShown(grounds))
        {
            const engine::MeshData& solid = solids[(std::size_t)findShape(spot)];
            const engine::Matrix place = findPlace(spot, grounds);
            const int first = (int)corners.size();
            std::transform(solid.positions.begin(), solid.positions.end(), std::back_inserter(corners), [&place](Vector3 corner) { return engine::toCyclone(transform(corner, place)); });
            std::transform(solid.indices.begin(), solid.indices.end(), std::back_inserter(indices), [first](unsigned short index) { return first + (int)index; });
        }
        mpCollider.reset();
        if (!indices.empty())
        {
            std::unique_ptr<cyclone::MeshCollider> pMesh = std::make_unique<cyclone::MeshCollider>();
            pMesh->setTriangles(corners, indices);
            mpCollider = std::move(pMesh);
        }
        CORE_ASSERT(indices.size() % 3 == 0);
        CORE_ASSERT(mpCollider != nullptr || indices.empty());
    }

    void Plants::putIn()
    {
        CORE_ASSERT(!mIsIn);
        const std::vector<const Ground*> grounds = Ground::listAll(getWorld());
        mSolidState = findState(grounds);
        mpCollider.reset();
        if (isWanted())
        {
            makeCollider(grounds);
        }
        getWorld().addSolid(*this, mpCollider.get());
        if (mpCollider != nullptr)
        {
            mpCollider->updateInternals();
            getWorld().getPhysics().colliders.push_back(mpCollider.get());
        }
        mIsIn = true;
        CORE_ASSERT(mSolidState != 0);
    }

    void Plants::takeOut()
    {
        CORE_ASSERT(mIsIn);
        if (mpCollider != nullptr)
        {
            getWorld().tellGone(*mpCollider);
            getWorld().getPhysics().removeCollider(*mpCollider);
        }
        getWorld().removeSolid(*this);
        mpCollider.reset();
        mIsIn = false;
        CORE_ASSERT(mpCollider == nullptr);
    }

    void Plants::beforeStep(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        const bool isRight = isWanted() == (mpCollider != nullptr) && (mpCollider == nullptr || findState(Ground::listAll(getWorld())) == mSolidState);
        if (!isRight)
        {
            takeOut();
            putIn();
        }
        CORE_ASSERT(mIsIn);
    }
}
