#include "objects/Ground.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string_view>
#include <utility>

#include <core/Assert.h>
#include <cyclone/meshCollider.h>
#include <engine/Conversions.h>
#include <engine/Lighting.h>
#include <engine/Loader.h>
#include <engine/Parallel.h>
#include <engine/Quality.h>
#include <engine/Tools.h>

#include "objects/World.h"

namespace objects
{
    using engine::GroundArea;
    using engine::GroundPictures;
    using engine::GroundPoint;
    using engine::GroundSurface;
    using engine::PaintedGround;
    using engine::Vector2;
    using engine::Vector3;

    namespace
    {
        constexpr double PLANT_EVERY = 0.12; // Seconds at least, while a brush goes over it
        constexpr float THICKNESS = 0.5f; // Metres, so what falls fast doesn't go through

        // Places a few metres across differ in shade, from greener to yellower
        engine::Color shadeGrass(float x, float z)
        {
            const float shade = 0.5f + 0.25f * std::sin(x * 0.37f + std::sin(z * 0.21f) * 2.0f) * std::sin(z * 0.43f + 1.3f) + 0.25f * std::sin(x * 0.13f - z * 0.17f + std::sin(x * 0.07f) * 3.0f);
            const float yellow = 0.5f + 0.5f * std::sin(x * 0.11f + 2.0f) * std::sin(z * 0.09f + std::sin(x * 0.23f));
            const float light = 255.0f * (0.82f + 0.18f * shade);
            CORE_ASSERT(light >= 0.0f && light <= 255.0f);
            return { (unsigned char)light, (unsigned char)(light * (1.0f - 0.04f * yellow)), (unsigned char)(light * (1.0f - 0.2f * yellow)), 255 };
        }

        // The longest there is, up to the next of a few steps, as a new one changes how all of it looks
        float roundLongest(int longest)
        {
            constexpr std::array<int, 5> STEPS = { 10, 20, 40, 80, PaintedGround::MOST_GRASS };
            CORE_ASSERT(longest <= STEPS.back());
            return (float)*std::find_if(STEPS.begin(), STEPS.end(), [longest](int step) { return step >= longest; }) / 100.0f;
        }

        engine::Color multiply(engine::Color one, engine::Color other)
        {
            const auto part = [](unsigned char a, unsigned char b) { return (unsigned char)((int)a * (int)b / 255); };
            CORE_ASSERT(other.a == 255);
            return { part(one.r, other.r), part(one.g, other.g), part(one.b, other.b), 255 };
        }

        // From the four pixels around a place, which is counted in pixels from its corner
        engine::Color readBetween(const engine::Image& image, float x, float z)
        {
            CORE_ASSERT(!image.isEmpty());
            const float left = std::clamp(x - 0.5f, 0.0f, (float)image.getWidth() - 1.001f);
            const float up = std::clamp(z - 0.5f, 0.0f, (float)image.getHeight() - 1.001f);
            const int column = (int)left;
            const int row = (int)up;
            const auto read = [&image, column, row](int across, int down) { return image.getPixel(std::min(column + across, image.getWidth() - 1), std::min(row + down, image.getHeight() - 1)); };
            const std::array<engine::Color, 4> near = { read(0, 0), read(1, 0), read(0, 1), read(1, 1) };
            const float along = left - (float)column;
            const float down = up - (float)row;
            const auto blend = [&near, along, down](unsigned char engine::Color::* pPart)
            {
                const float above = std::lerp((float)(near[0].*pPart), (float)(near[1].*pPart), along);
                const float below = std::lerp((float)(near[2].*pPart), (float)(near[3].*pPart), along);
                return (unsigned char)std::lround(std::lerp(above, below, down));
            };
            return { blend(&engine::Color::r), blend(&engine::Color::g), blend(&engine::Color::b), 255 };
        }

        // Grass stands on squares of a metre. Where the ground is finer it has to be over the bumps between their corners, and
        // where none grows under the dips.
        float findGrassFloor(const PaintedGround& painted, float x, float z, float apart)
        {
            const float here = painted.getHeightAt(x, z);
            const float whole = 1.0f / apart; // Squares of the ground in one of the grass
            const int steps = apart < 0.45f ? 4 : 2;
            const float sign = painted.getGrassAt(x, z) > 0.5f ? 1.0f : -1.0f;
            float over = 0.0f;
            CORE_ASSERT(apart > 0.0f);
            for (int side = 0; side < 9 && apart < 0.95f; side++)
            {
                const std::div_t to = std::div(side, 3);
                const Vector2 way = { (float)(to.rem - 1) * whole, (float)(to.quot - 1) * whole };
                const float there = painted.getHeightAt(x + way.x, z + way.y);
                for (int i = 1; i < steps && side != 4; i++)
                {
                    const float along = (float)i / (float)steps;
                    over = std::max(over, (painted.getHeightAt(x + way.x * along, z + way.y * along) - std::lerp(here, there, along)) * sign);
                }
            }
            CORE_ASSERT(over >= 0.0f);
            return here + over * sign;
        }

        std::unique_ptr<cyclone::Collider> makeCollider(const PaintedGround& painted, const GroundArea& area, float apart)
        {
            const engine::MeshData data = makeGroundMesh(painted, area, { .apart = apart });
            std::vector<cyclone::Vector3> corners(data.positions.size());
            std::transform(data.positions.begin(), data.positions.end(), corners.begin(), [](Vector3 place) { return engine::toCyclone(place); });
            std::unique_ptr<cyclone::MeshCollider> pCollider = std::make_unique<cyclone::MeshCollider>();
            pCollider->thickness = (cyclone::real)THICKNESS;
            pCollider->setTriangles(corners, { data.indices.begin(), data.indices.end() });
            CORE_ASSERT(!pCollider->getTriangles().empty());
            return pCollider;
        }
    }

    Ground::Ground()
    {
        for (std::size_t i = 0; i < colors.size(); i++)
        {
            colors[i] = GroundPictures::getUsualColor((GroundSurface)i);
        }
        noteChanged(mPainted.getArea());
        CORE_ASSERT(mPainted.getAcross() == countSquares());
    }

    const Ground* Ground::findUnder(std::span<const Ground* const> grounds, Vector3 place)
    {
        CORE_ASSERT(std::isfinite(place.x + place.z));
        const auto it = std::find_if(grounds.begin(), grounds.end(), [place](const Ground* pGround) { return pGround->isBeneath(place); });
        return it != grounds.end() ? *it : nullptr;
    }

    std::vector<const Ground*> Ground::listAll(const World& world)
    {
        std::vector<const Ground*> grounds;
        for (const GameObject* pObject : world.list())
        {
            CORE_ASSERT(pObject != nullptr);
            const Ground* pGround = pObject->get<Ground>();
            pGround != nullptr && pGround->isInUse() ? grounds.push_back(pGround) : void();
        }
        return grounds;
    }

    void Ground::visit(Properties& values)
    {
        static constexpr std::array<std::string_view, engine::GROUND_SURFACES> NAMES = { "grass", "soil", "rock", "sand", "snow" };
        static constexpr std::array<std::string_view, engine::GROUND_SURFACES> HELPS = { "The ground under grass", "", "", "", "" };
        values("size", size, { .help = "From one side to the other. What's painted stays where it is, and what's past the edge goes.", .unit = "m", .least = (double)SMALLEST, .most = (double)LARGEST });
        values("detail", detail, { .help = "How far apart the places it's shaped at are. Less shows smaller bumps, but it can have at most 512 each way.", .unit = "m", .least = 0.25, .most = 8.0 });
        for (std::size_t i = 0; i < colors.size(); i++)
        {
            values(NAMES[i], colors[i], { .help = HELPS[i] });
        }
        values("blades", blades, { .help = "The tips of the grass that grows on it" });
        values("dryness", dryness, { .help = "How much of the grass has dried", .least = 0.0, .most = 1.0 });
        values("canStand", canStand, { .help = "Off, everything falls through it" });
        values("castsShadow", castsShadow, { .help = "Hills shade what's behind them" });
        keepNow();
        const auto write = [this](const core::Data& data) { setPainted(PaintedGround::read(data, countSquares())); };
        Property painted = { .name = "painted", .kind = Property::Kind::CELLS, .hints = { .help = "How it's shaped, and what's painted where", .isUsed = false }, .read = [this]() { return mPainted.write(); }, .write = write };
        painted.check = [](const core::Data& data) { return PaintedGround::findProblem(data); };
        values.add(std::move(painted), mVersion);
        CORE_ASSERT(values.holds("painted"));
    }

    int Ground::countSquares() const
    {
        CORE_ASSERT(detail > 0.0f);
        CORE_ASSERT(size > 0.0f);
        return std::clamp((int)std::lround(size / detail), PaintedGround::LEAST_ACROSS, PaintedGround::MOST_ACROSS) / 2 * 2;
    }

    void Ground::noteChanged(const GroundArea& area)
    {
        static int sLast = 0; // So no two are ever the same, whichever ground they're of
        const GroundArea near = area.grow(1); // As light falls on a point by those beside it
        for (Part& part : mParts)
        {
            const bool isIn = part.area.touches(near);
            part.isMeshOld = part.isMeshOld || isIn;
            part.isColliderOld = part.isColliderOld || isIn;
        }
        mGrassOld = mGrassOld.value_or(GroundArea::nothing()).join(near);
        mUnkept = mUnkept.join(area);
        mVersion = ++sLast;
        CORE_ASSERT(mGrassOld.has_value());
    }

    void Ground::setPainted(PaintedGround painted)
    {
        const GroundArea changed = painted.findChanged(mPainted);
        if (changed.isEmpty())
        {
            return;
        }
        if (painted.getAcross() != mPainted.getAcross())
        {
            mPartsDetail = 0.0f;
        }
        mPainted = std::move(painted);
        noteChanged(changed);
        CORE_ASSERT(mGrassOld.has_value());
    }

    PaintedGround& Ground::edit(const GroundArea& area)
    {
        CORE_ASSERT(!area.isEmpty());
        noteChanged(area);
        CORE_ASSERT(mGrassOld.has_value());
        return mPainted;
    }

    void Ground::keepNow()
    {
        if (hasObject() && getObject().getWorld().isPlaying())
        {
            mUnkept = mMoments.keep(mPainted, mVersion, mUnkept) ? GroundArea::nothing() : mUnkept;
        }
        CORE_ASSERT(mPainted.getAcross() >= PaintedGround::LEAST_ACROSS);
    }

    void Ground::onChanged()
    {
        const int version = mVersion;
        const PaintedGround* pThen = mMoments.goTo(version); // When it was rewound
        if (pThen != nullptr)
        {
            setPainted(PaintedGround(*pThen));
            mVersion = version;
            mUnkept = GroundArea::nothing();
        }
        if (mPainted.getAcross() != countSquares())
        {
            PaintedGround other = mPainted;
            other.resize(countSquares());
            setPainted(std::move(other));
        }
        CORE_ASSERT(mPainted.getAcross() == countSquares());
    }

    Vector2 Ground::toSquares(Vector3 place) const
    {
        const Vector3 from = place - getObject().getWorldPosition();
        CORE_ASSERT(detail > 0.0f);
        return { from.x / detail, from.z / detail };
    }

    Vector3 Ground::findPlace(GroundPoint point) const
    {
        CORE_ASSERT(detail > 0.0f);
        return getObject().getWorldPosition() + Vector3{ (float)point.x * detail, mPainted.getHeight(point), (float)point.z * detail };
    }

    bool Ground::isBeneath(Vector3 place) const
    {
        const Vector2 at = toSquares(place);
        const float half = (float)mPainted.getAcross() * 0.5f;
        CORE_ASSERT(half > 0.0f);
        return std::abs(at.x) <= half && std::abs(at.y) <= half;
    }

    float Ground::getHeight(Vector3 place) const
    {
        const Vector2 at = toSquares(place);
        CORE_ASSERT(std::isfinite(at.x + at.y));
        return getObject().getWorldPosition().y + mPainted.getHeightAt(at.x, at.y);
    }

    GroundSurface Ground::getSurface(Vector3 place) const
    {
        const Vector2 at = toSquares(place);
        const PaintedGround::Shares shares = mPainted.getSharesAt(at.x, at.y);
        CORE_ASSERT(std::isfinite(at.x + at.y));
        return (GroundSurface)std::distance(shares.begin(), std::max_element(shares.begin(), shares.end()));
    }

    void Ground::onPrepare(engine::Loader& loader)
    {
        CORE_ASSERT(hasObject());
        getObject().getWorld().prepareGroundPictures(loader);
    }

    void Ground::makeParts()
    {
        if (mPartsDetail == detail && !mParts.empty())
        {
            return;
        }
        const bool wasIn = mIsIn;
        if (wasIn)
        {
            takeOut();
        }
        mParts.clear();
        for (const GroundArea& area : splitGround(mPainted))
        {
            mParts.push_back({ .area = area });
        }
        mPartsDetail = detail;
        mGrassOld = mPainted.getArea();
        if (wasIn)
        {
            putIn();
        }
        CORE_ASSERT(!mParts.empty());
    }

    void Ground::makeMeshes()
    {
        CORE_ASSERT(engine::isWindowOpen());
        const bool isRecolored = mPartsColors != colors;
        mPartsColors = colors;
        engine::GroundLook look = { .apart = detail, .colors = colors };
        if (mIsGrown && !mField.isEmpty())
        {
            look.fieldAt = [this](GroundPoint point)
            {
                const Vector2 at = Vector2{ mGrassPlace.x + (float)point.x * detail, mGrassPlace.z + (float)point.z * detail };
                return multiply(readBetween(mField, at.x - mFieldCorner.x, at.y - mFieldCorner.y), shadeGrass(at.x, at.y));
            };
        }
        std::vector<Part*> old;
        for (Part& part : mParts)
        {
            if (part.isMeshOld || isRecolored)
            {
                old.push_back(&part);
            }
        }
        std::vector<engine::MeshData> made(old.size());
        engine::parallelFor((int)old.size(), [this, &old, &made, &look](int first, int end)
        {
            for (int i = first; i < end; i++)
            {
                made[(std::size_t)i] = makeGroundMesh(mPainted, old[(std::size_t)i]->area, look);
            }
        });
        for (std::size_t i = 0; i < old.size(); i++)
        {
            old[i]->mesh = engine::Mesh(made[i]);
            old[i]->box = old[i]->mesh.getBox();
            old[i]->isMeshOld = false;
        }
        CORE_ASSERT(std::none_of(mParts.begin(), mParts.end(), [](const Part& part) { return part.isMeshOld; }));
    }

    void Ground::suitGrass(const engine::Quality& quality)
    {
        engine::GrassSettings& grass = mGrass.settings;
        const auto darken = [this](float to) { return engine::Color{ (unsigned char)((float)blades.r * to), (unsigned char)((float)blades.g * to), (unsigned char)((float)blades.b * to), 255 }; };
        grass.share = quality.grass;
        grass.farthest = quality.grassReach;
        grass.size = quality.grassSize;
        grass.most = quality.grassMost;
        grass.tufts = quality.grassTufts;
        grass.tip = blades;
        grass.root = darken(0.33f);
        grass.dryness = dryness;
        CORE_ASSERT(grass.share >= 0.0f);
        CORE_ASSERT(grass.dryness >= 0.0f && grass.dryness <= 1.0f);
    }

    // In the world's own places, as it's drawn there
    void Ground::growGrass()
    {
        constexpr float MARGIN = 3.0f;
        const Vector3 place = getObject().getWorldPosition();
        const bool hasMoved = distance(place, mGrassPlace) > 0.0f;
        const bool isOther = blades != mGrassBlades || dryness != mGrassDryness;
        const double now = engine::getTime();
        if ((!mGrassOld.has_value() && !hasMoved && !isOther) || (mIsGrown && now - mPlantedAt < PLANT_EVERY))
        {
            return;
        }
        const int most = mPainted.findLongestGrass();
        const bool hasGrass = most > 0;
        const float longest = roundLongest(most);
        const bool isAll = hasMoved || isOther || longest != mGrass.settings.height || hasGrass != mIsGrown;
        const GroundArea old = isAll ? mPainted.getArea() : mGrassOld.value_or(mPainted.getArea());
        mGrassOld.reset();
        mGrassPlace = place;
        mGrassBlades = blades;
        mGrassDryness = dryness;
        mPlantedAt = now;
        mGrass.settings.height = longest;
        const float half = (float)mPainted.getAcross() * detail * 0.5f;
        mFieldCorner = { place.x - half, place.z - half };
        const auto groundAt = [this, place](float x, float z) { return place.y + findGrassFloor(mPainted, (x - place.x) / detail, (z - place.z) / detail, detail); };
        const auto lengthAt = [this, place, longest](float x, float z) { return mPainted.getGrassAt((x - place.x) / detail, (z - place.z) / detail) / 100.0f / longest; };
        if (hasGrass || mIsGrown)
        {
            // Grass follows the ground some way past what changed
            const Vector2 middle = { place.x, place.z };
            const Vector2 low = middle + Vector2{ (float)old.lowest.x, (float)old.lowest.z } * detail - Vector2{ MARGIN, MARGIN };
            const Vector2 high = middle + Vector2{ (float)old.highest.x, (float)old.highest.z } * detail + Vector2{ MARGIN, MARGIN };
            isAll ? mGrass.plant(mFieldCorner, mFieldCorner + Vector2{ half, half } * 2.0f, groundAt, lengthAt, shadeGrass) : mGrass.plantAgain(low, high, groundAt, lengthAt, shadeGrass);
            isAll ? void(mField = mGrass.makeFarPicture()) : mGrass.repaintFarPicture(mField, low, high);
            std::for_each(mParts.begin(), mParts.end(), [&old](Part& part) { part.isMeshOld = part.isMeshOld || part.area.touches(old); });
        }
        mIsGrown = hasGrass;
        CORE_ASSERT(!mGrassOld.has_value());
    }

    void Ground::onDrawSoon(const Showing& showing)
    {
        CORE_ASSERT(!showing.lighting.isCasting());
        showing.lighting.allowPainted();
        makeParts();
        if (mIsGrown || mPainted.findLongestGrass() > 0)
        {
            showing.lighting.allowGrass();
            suitGrass(showing.quality);
            if (!mGrass.isLoaded() && !mGrass.load(showing.lighting))
            {
                engine::logWarning("OBJECTS: couldn't make the grass on \"%s\"", getName().c_str());
            }
            growGrass();
        }
        makeMeshes();
        const GroundPictures* pPictures = getObject().getWorld().getGroundPictures();
        mHasPictures = pPictures != nullptr;
        for (std::size_t i = 0; mHasPictures && i < mSurfaces.layers.size(); i++)
        {
            mSurfaces.layers[i] = { .picture = pPictures->get((GroundSurface)i).getHandle(), .color = colors[i], .roughness = GroundPictures::getRoughness((GroundSurface)i) };
        }
        mSurfaces.tile = GroundPictures::TILE;
        CORE_ASSERT(!mParts.empty());
    }

    void Ground::onDraw(const Drawing& drawing)
    {
        const bool isCasting = drawing.lighting.isCasting();
        if (mParts.empty() || (isCasting && !castsShadow && !drawing.isOutline))
        {
            return;
        }
        if (mIsGrown && mGrass.isLoaded())
        {
            mGrass.follow(drawing.lighting);
            mSurfaces.grassShade = (float)mGrass.getFarShade().r / 255.0f;
            mSurfaces.grassSkyLight = mGrass.getFarSurface().skyLight;
            mSurfaces.grassThrough = mGrass.settings.surface.translucency;
            if (!isCasting && !drawing.isOutline)
            {
                mGrass.draw(); // First, as blades save drawing the ground they cover
            }
        }
        const engine::Matrix place = engine::makeTranslation(getObject().getWorldPosition());
        engine::Material material;
        material.pShader = &drawing.lighting.getShader();
        material.surface.roughness = 0.9f;
        material.surface.pPainted = mHasPictures ? &mSurfaces : nullptr;
        for (const Part& part : mParts)
        {
            if (part.mesh.isLoaded() && drawing.canSee(part.box, place))
            {
                drawMesh(part.mesh, place, material);
            }
        }
        CORE_ASSERT(mSurfaces.tile > 0.0f);
    }

    // In its object's own space, which may be turned or stretched though this isn't
    bool Ground::findBox(engine::Box& box)
    {
        box = findGroundBox(mPainted, mPainted.getArea(), detail);
        CORE_ASSERT(box.highest.x > box.lowest.x);
        return true;
    }

    engine::RayHit Ground::castRay(const engine::Ray& ray)
    {
        const Vector3 place = getObject().getWorldPosition();
        engine::RayHit hit = castGround(mPainted, { ray.origin - place, ray.direction }, detail);
        hit.point = hit.point + place;
        CORE_ASSERT(!hit.isHit || std::isfinite(hit.distance));
        return hit;
    }

    void Ground::onStart()
    {
        CORE_ASSERT(!mIsIn);
        makeParts();
        putIn();
        CORE_ASSERT(mIsIn);
    }

    void Ground::onStop()
    {
        CORE_ASSERT(mIsIn);
        takeOut();
        mMoments.clear();
        CORE_ASSERT(!mIsIn);
    }

    void Ground::makeColliders()
    {
        std::vector<Part*> old;
        for (Part& part : mParts)
        {
            if (part.isColliderOld || part.pCollider == nullptr)
            {
                old.push_back(&part);
            }
        }
        engine::parallelFor((int)old.size(), [this, &old](int first, int end)
        {
            for (int i = first; i < end; i++)
            {
                old[(std::size_t)i]->pCollider = makeCollider(mPainted, old[(std::size_t)i]->area, detail);
                old[(std::size_t)i]->isColliderOld = false;
            }
        });
        CORE_ASSERT(old.size() <= mParts.size());
        CORE_ASSERT(std::all_of(mParts.begin(), mParts.end(), [](const Part& part) { return part.pCollider != nullptr; }));
    }

    void Ground::putIn()
    {
        CORE_ASSERT(!mIsIn);
        cyclone::World& physics = getWorld().getPhysics();
        mPlace = getObject().getWorldPosition();
        mIsStoodOn = isStoodOn();
        getWorld().addSolid(*this);
        if (mIsStoodOn)
        {
            makeColliders();
            placeColliders();
            for (const Part& part : mParts)
            {
                getWorld().addCollider(*this, *part.pCollider);
                physics.colliders.push_back(part.pCollider.get());
            }
        }
        mIsIn = true;
        CORE_ASSERT(!mIsStoodOn || !mParts.empty());
    }

    void Ground::takeOut()
    {
        CORE_ASSERT(mIsIn);
        cyclone::World& physics = getWorld().getPhysics();
        for (const Part& part : mParts)
        {
            if (mIsStoodOn && part.pCollider != nullptr)
            {
                getWorld().tellGone(*part.pCollider);
                physics.removeCollider(*part.pCollider);
            }
        }
        getWorld().removeSolid(*this);
        std::for_each(physics.bodies.begin(), physics.bodies.end(), [](cyclone::RigidBody* pBody) { pBody->setAwake(); }); // As what they rested on may be gone
        mIsIn = false;
        CORE_ASSERT(!mIsIn);
    }

    void Ground::placeColliders()
    {
        CORE_ASSERT(std::isfinite(mPlace.x + mPlace.y + mPlace.z));
        for (const Part& part : mParts)
        {
            CORE_ASSERT(part.pCollider != nullptr);
            part.pCollider->offset = engine::toCyclone(engine::makeTranslation(mPlace));
            part.pCollider->updateInternals();
        }
    }

    void Ground::beforeStep(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        const bool hasMoved = distance(getObject().getWorldPosition(), mPlace) > 0.0f;
        const bool isOld = isStoodOn() && (mPartsDetail != detail || std::any_of(mParts.begin(), mParts.end(), [](const Part& part) { return part.isColliderOld; }));
        if (hasMoved || isOld || isStoodOn() != mIsStoodOn)
        {
            takeOut();
            makeParts();
            putIn();
        }
        CORE_ASSERT(mIsIn);
    }
}
