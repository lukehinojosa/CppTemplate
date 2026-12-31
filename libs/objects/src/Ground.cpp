#include "objects/Ground.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <numeric>
#include <string_view>
#include <utility>

#include <core/Assert.h>
#include <cyclone/meshCollider.h>
#include <engine/Conversions.h>
#include <engine/FrameCosts.h>
#include <engine/Lighting.h>
#include <engine/Loader.h>
#include <engine/Parallel.h>
#include <engine/Quality.h>
#include <engine/Tools.h>

#include "GroundSand.h"
#include "objects/Path.h"
#include "objects/Water.h"
#include "objects/Wind.h"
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
        constexpr float SHEER = 0.7f; // Metres of drop within one of grass's squares that make it a cliff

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

        // How high the grass closest to a place stands, less than a metre away, as what's past the edge of a cliff would
        // have what grows on top of it climb down into the air
        float findGrownHeight(const PaintedGround& painted, float x, float z, float apart)
        {
            const float here = painted.getHeightAt(x, z);
            const int steps = (int)std::ceil(1.0f / apart) - 1;
            float height = here;
            float nearest = INFINITY;
            CORE_ASSERT(apart > 0.0f);
            for (int i = 0; i < (steps * 2 + 1) * (steps * 2 + 1) && painted.getGrassAt(x, z) <= 0.5f; i++)
            {
                const std::div_t to = std::div(i, steps * 2 + 1);
                const Vector2 off = { (float)(to.rem - steps), (float)(to.quot - steps) };
                const bool isNearer = length(off) < nearest && painted.getGrassAt(x + off.x, z + off.y) > 0.5f;
                height = isNearer ? painted.getHeightAt(x + off.x, z + off.y) : height;
                nearest = isNearer ? length(off) : nearest;
            }
            CORE_ASSERT(std::isfinite(height));
            return std::abs(height - here) > SHEER ? height : here;
        }

        // Grass stands on squares of a metre. Where the ground is finer it has to be over the bumps between their corners.
        float findGrassFloor(const PaintedGround& painted, float x, float z, float apart)
        {
            constexpr float MOST_OVER = 0.3f; // Metres. More would be the edge of a cliff.
            const float here = findGrownHeight(painted, x, z, apart);
            const float whole = 1.0f / apart; // Squares of the ground in one of the grass
            const int steps = apart < 0.45f ? 4 : 2;
            const bool isGrown = painted.getGrassAt(x, z) > 0.5f;
            float over = 0.0f;
            CORE_ASSERT(apart > 0.0f);
            for (int side = 0; side < 9 && apart < 0.95f && isGrown; side++)
            {
                const std::div_t to = std::div(side, 3);
                const Vector2 way = { (float)(to.rem - 1) * whole, (float)(to.quot - 1) * whole };
                const float there = side != 4 ? findGrownHeight(painted, x + way.x, z + way.y, apart) : here;
                for (int i = 1; i < steps && side != 4; i++)
                {
                    const float along = (float)i / (float)steps;
                    over = std::max(over, painted.getHeightAt(x + way.x * along, z + way.y * along) - std::lerp(here, there, along));
                }
            }
            CORE_ASSERT(over >= 0.0f);
            return here + std::min(over, MOST_OVER);
        }

        // Whether blades there would hang in the air, as the corners of their square are both on top of a cliff and under it.
        // The place is in squares of the ground, and so is where the grass's first one begins.
        bool isOffGround(const PaintedGround& painted, Vector2 at, float first, float apart)
        {
            const float whole = 1.0f / apart;
            const Vector2 in = Vector2{ at.x - first, at.y - first } * apart;
            const Vector2 low = { std::floor(in.x), std::floor(in.y) };
            const Vector2 within = in - low;
            const Vector2 from = Vector2{ first, first } + low * whole;
            const std::array<Vector2, 4> corners = { from, from + Vector2{ whole, 0.0f }, from + Vector2{ 0.0f, whole }, from + Vector2{ whole, whole } };
            std::array<float, 4> heights{};
            CORE_ASSERT(apart > 0.0f);
            std::transform(corners.begin(), corners.end(), heights.begin(), [&painted](Vector2 corner) { return painted.getHeightAt(corner.x, corner.y); });
            const auto [lowest, highest] = std::minmax_element(heights.begin(), heights.end());
            if (*highest - *lowest < SHEER)
            {
                return false;
            }
            std::transform(corners.begin(), corners.end(), heights.begin(), [&painted, apart](Vector2 corner) { return findGrassFloor(painted, corner.x, corner.y, apart); });
            const float floor = std::lerp(std::lerp(heights[0], heights[1], within.x), std::lerp(heights[2], heights[3], within.x), within.y);
            CORE_ASSERT(std::isfinite(floor));
            return floor > painted.getHeightAt(at.x, at.y) + 0.35f;
        }

        // In centimetres. A corner of those squares where none grows takes that of what does around it, as blades beside it
        // are as tall as their corners say.
        float findGrassLength(const PaintedGround& painted, float x, float z, float apart)
        {
            const float here = painted.getGrassAt(x, z);
            const int steps = (int)std::ceil(1.0f / apart) - 1; // Of the ground's, less than a square away
            float all = 0.0f;
            int count = 0;
            CORE_ASSERT(apart > 0.0f);
            for (int i = 0; i < (steps * 2 + 1) * (steps * 2 + 1) && here < 1.0f; i++)
            {
                const std::div_t to = std::div(i, steps * 2 + 1);
                const float there = painted.getGrassAt(x + (float)(to.rem - steps), z + (float)(to.quot - steps));
                all += there >= 1.0f ? there : 0.0f;
                count += there >= 1.0f ? 1 : 0;
            }
            CORE_ASSERT(all >= 0.0f);
            return count > 0 ? all / (float)count : here;
        }

        std::unique_ptr<cyclone::MeshCollider> makeCollider(const PaintedGround& painted, const GroundArea& area, const engine::GroundLook& look)
        {
            const engine::MeshData data = makeGroundMesh(painted, area, look);
            std::vector<cyclone::Vector3> corners(data.positions.size());
            std::transform(data.positions.begin(), data.positions.end(), corners.begin(), [](Vector3 place) { return engine::toCyclone(place); });
            std::unique_ptr<cyclone::MeshCollider> pCollider = std::make_unique<cyclone::MeshCollider>();
            pCollider->thickness = (cyclone::real)THICKNESS;
            pCollider->setTriangles(corners, { data.indices.begin(), data.indices.end() });
            CORE_ASSERT(pCollider->getTriangles().size() * 3 == data.indices.size());
            return pCollider;
        }
    }

    Ground::Ground()
    {
        for (std::size_t i = 0; i < colors.size(); i++)
        {
            colors[i] = GroundPictures::getUsualColor((GroundSurface)i);
        }
        noteByHand(mPainted.getArea());
        CORE_ASSERT(mPainted.getAcross() == countSquares());
    }

    Ground::~Ground() = default;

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
        static constexpr std::array<std::string_view, engine::GROUND_SURFACES> SOAKS = { "grassSoaks", "soilSoaks", "rockSoaks", "sandSoaks", "snowSoaks" };
        static constexpr std::array<std::string_view, engine::GROUND_SURFACES> HELPS = { "The ground under grass", "", "", "", "" };
        values("size", size, { .help = "From one side to the other. What's painted stays where it is, and what's past the edge goes.", .unit = "m", .least = (double)SMALLEST, .most = (double)LARGEST });
        values("detail", detail, { .help = "How far apart the places it's shaped at are. Less shows smaller bumps, but it can have at most 512 each way.", .unit = "m", .least = 0.25, .most = 8.0 });
        for (std::size_t i = 0; i < colors.size(); i++)
        {
            values(NAMES[i], colors[i], { .help = HELPS[i] });
        }
        values("blades", blades, { .help = "The tips of the grass that grows on it" });
        values("dryness", dryness, { .help = "How much of the grass has dried", .least = 0.0, .most = 1.0 });
        for (std::size_t i = 0; i < soaks.size(); i++)
        {
            values(SOAKS[i], soaks[i], { .help = i == 0 ? "How much Water it drinks, where that comes over ground that began dry. The World Painter can say otherwise for a place." : "", .unit = "cm/min", .least = 0.0, .most = (double)PaintedGround::FASTEST_SOAK });
        }
        values("canStand", canStand, { .help = "Off, everything falls through it" });
        const bool hasSand = looseSand && canStand;
        values("looseSand", looseSand, { .help = "Where it's painted with sand, that can be dug, pushed aside and sunk into while playing", .isUsed = canStand });
        values("sandDepth", sandDepth, { .help = "How far down that goes. It's as fine as 3 cm, or coarser where detail is over 2 m.", .unit = "m", .least = 0.05, .most = 5.0, .isUsed = hasSand });
        values("dampFrom", dampFrom, { .help = "How far down the sand is damp. That holds steep walls, and dry sand on top of it slides down.", .unit = "m", .least = 0.0, .most = 5.0, .isUsed = hasSand });
        values("firmness", firmness, { .help = "How well it holds things up. They sink in less when it's more.", .least = 0.1, .most = 10.0, .isUsed = hasSand });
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
        mSandOld = mSandOld.join(area);
        mVersion = ++sLast;
        CORE_ASSERT(mGrassOld.has_value());
    }

    void Ground::noteByHand(const GroundArea& area)
    {
        noteChanged(area);
        mByHand = mByHand.join(area);
        CORE_ASSERT(mVersion > 0);
    }

    std::vector<Ground::LaidPath> Ground::listPaths() const
    {
        std::vector<LaidPath> all;
        const Vector3 middle = getObject().getWorldPosition();
        CORE_ASSERT(detail > 0.0f);
        for (const GameObject* pObject : getObject().getWorld().list())
        {
            const Path* pPath = pObject->get<Path>();
            if (pPath == nullptr || !pPath->isInUse() || pPath->points.empty())
            {
                continue;
            }
            LaidPath laid = { .path = pPath->findShape(middle) };
            const auto it = std::find_if(mPaths.begin(), mPaths.end(), [&laid](const LaidPath& before) { return before.path == laid.path; });
            const bool isKnown = it != mPaths.end() && mPathsDetail == detail && !it->way.area.touches(mByHand);
            laid.way = isKnown ? it->way : findWay(mPainted, laid.path, detail);
            laid.way.area.isEmpty() ? void() : all.push_back(std::move(laid));
        }
        return all;
    }

    void Ground::followPaths()
    {
        const auto isSame = [](const LaidPath& one, const LaidPath& other) { return one.path == other.path && one.way == other.way; };
        std::vector<LaidPath> paths = listPaths();
        const bool isNew = mPaths.empty() || mShaped.getAcross() != mPainted.getAcross() || mPathsDetail != detail;
        GroundArea old = isNew ? mPainted.getArea() : mByHand;
        for (std::size_t i = 0; i < std::max(paths.size(), mPaths.size()); i++)
        {
            const bool isThere = i < paths.size();
            const bool wasThere = i < mPaths.size();
            if (!isThere || !wasThere || !isSame(paths[i], mPaths[i]))
            {
                old = old.join(isThere ? paths[i].way.area : GroundArea::nothing()).join(wasThere ? mPaths[i].way.area : GroundArea::nothing());
            }
        }
        mByHand = GroundArea::nothing();
        mPathsDetail = detail;
        if ((paths.empty() && mPaths.empty()) || old.isEmpty())
        {
            return;
        }
        const std::size_t across = (std::size_t)mPainted.getAcross() + 1;
        const int half = mPainted.getAcross() / 2;
        isNew ? void(mShaped = mPainted) : mShaped.paste(mPainted.copy(old));
        mBare.resize(across * across, 0);
        const GroundArea inside = mPainted.getArea();
        for (int z = std::max(old.lowest.z, inside.lowest.z); z <= std::min(old.highest.z, inside.highest.z); z++)
        {
            const int from = std::max(old.lowest.x, inside.lowest.x);
            std::fill_n(mBare.begin() + (std::ptrdiff_t)((std::size_t)(z + half) * across) + from + half, std::min(old.highest.x, inside.highest.x) - from + 1, (std::uint8_t)0);
        }
        mPaths = std::move(paths);
        std::for_each(mPaths.begin(), mPaths.end(), [this, &old](const LaidPath& laid) { layPath(mShaped, laid.path, laid.way, detail, old, mBare); });
        noteChanged(old);
        CORE_ASSERT(mShaped.getAcross() == mPainted.getAcross());
    }

    bool Ground::isBare(Vector3 place) const
    {
        const Vector2 at = toSquares(place);
        const int half = mShaped.getAcross() / 2;
        const GroundPoint point = { (int)std::lround(at.x), (int)std::lround(at.y) };
        CORE_ASSERT(mPaths.empty() || !mBare.empty());
        return !mPaths.empty() && mShaped.getArea().has(point) && mBare[(std::size_t)(point.z + half) * (std::size_t)(mShaped.getAcross() + 1) + (std::size_t)(point.x + half)] != 0;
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
        noteByHand(changed);
        CORE_ASSERT(mGrassOld.has_value());
    }

    PaintedGround& Ground::edit(const GroundArea& area)
    {
        CORE_ASSERT(!area.isEmpty());
        noteByHand(area);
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
        return getObject().getWorldPosition() + Vector3{ (float)point.x * detail, getShaped().getHeight(point), (float)point.z * detail };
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
        const float height = mpSand != nullptr ? mpSand->getSand().getHeightAt(at.x * detail, at.y * detail) : getShaped().getHeightAt(at.x, at.y);
        return getObject().getWorldPosition().y + height;
    }

    Ground::Soaking Ground::findSoaking(Vector3 place, float calms) const
    {
        const Vector2 square = toSquares(place);
        const engine::PaintedGround& shaped = getShaped();
        const engine::GroundPoint low = { (int)std::floor(square.x), (int)std::floor(square.y) };
        const Vector2 in = { square.x - (float)low.x, square.y - (float)low.z };
        Soaking all{};
        CORE_ASSERT(std::isfinite(square.x + square.y));
        for (int i = 0; i < 4; i++)
        {
            const engine::GroundPoint corner = { low.x + i % 2, low.z + i / 2 };
            const float share = (i % 2 == 0 ? 1.0f - in.x : in.x) * (i / 2 == 0 ? 1.0f - in.y : in.y);
            const engine::PaintedGround::Soaking painted = shaped.getSoaking(corner);
            const engine::PaintedGround::Shares shares = shaped.getShares(corner);
            all.speed += share * painted.speed.value_or(std::inner_product(shares.begin(), shares.end(), soaks.begin(), 0.0f));
            all.calms += share * painted.calms.value_or(calms);
        }
        CORE_ASSERT(all.speed >= 0.0f);
        return all;
    }

    GroundSurface Ground::getSurface(Vector3 place) const
    {
        const Vector2 at = toSquares(place);
        const PaintedGround::Shares shares = getShaped().getSharesAt(at.x, at.y);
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
        for (const GroundArea& area : splitGround(getShaped()))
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

    void Ground::makeMeshes(std::span<const Vector3> eyes)
    {
        CORE_ASSERT(engine::isWindowOpen());
        const engine::CostPart cost("Ground's shape", engine::CostPart::Of::PROCESSOR);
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
        if (mpSand != nullptr)
        {
            noteTiles();
            mpSand->makeMeshes(getShaped(), look, eyes);
            look.isCovered = [this](GroundPoint square) { return mpSand->getSand().isTiled(square); };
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
                made[(std::size_t)i] = makeGroundMesh(getShaped(), old[(std::size_t)i]->area, look);
            }
        });
        for (std::size_t i = 0; i < old.size(); i++)
        {
            old[i]->mesh = !made[i].indices.empty() ? engine::Mesh(made[i]) : engine::Mesh(); // Sand may cover all of it
            old[i]->box = old[i]->mesh.isLoaded() ? old[i]->mesh.getBox() : engine::Box();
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
        const int most = getShaped().findLongestGrass();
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
        const auto groundAt = [this, place](float x, float z) { return place.y + findGrassFloor(getShaped(), (x - place.x) / detail, (z - place.z) / detail, detail); };
        const auto lengthAt = [this, place, longest](float x, float z) { return findGrassLength(getShaped(), (x - place.x) / detail, (z - place.z) / detail, detail) / 100.0f / longest; };
        const auto bareAt = [this, place](float x, float z)
        {
            const Vector2 at = { (x - place.x) / detail, (z - place.z) / detail };
            const bool isBare = getShaped().getGrassAt(at.x, at.y) < 1.0f || isOffGround(getShaped(), at, (float)mPainted.getAcross() * -0.5f, detail);
            return isBare ? place.y + getShaped().getHeightAt(at.x, at.y) : INFINITY;
        };
        if (hasGrass || mIsGrown)
        {
            // Grass follows the ground some way past what changed
            const Vector2 middle = { place.x, place.z };
            const Vector2 low = middle + Vector2{ (float)old.lowest.x, (float)old.lowest.z } * detail - Vector2{ MARGIN, MARGIN };
            const Vector2 high = middle + Vector2{ (float)old.highest.x, (float)old.highest.z } * detail + Vector2{ MARGIN, MARGIN };
            isAll ? mGrass.plant(mFieldCorner, mFieldCorner + Vector2{ half, half } * 2.0f, groundAt, lengthAt, shadeGrass, bareAt) : mGrass.plantAgain(low, high, groundAt, lengthAt, shadeGrass, bareAt);
            isAll ? void(mField = mGrass.makeFarPicture()) : mGrass.repaintFarPicture(mField, low, high);
            std::for_each(mParts.begin(), mParts.end(), [&old](Part& part) { part.isMeshOld = part.isMeshOld || part.area.touches(old); });
        }
        mIsGrown = hasGrass;
        CORE_ASSERT(!mGrassOld.has_value());
    }

    void Ground::soakGrass(std::span<Water* const> waters)
    {
        constexpr int AT_ONCE = 2048; // Metres that are asked about in a frame
        std::vector<Id> wets;
        float across = 0.0f;
        for (const Water* pWater : waters)
        {
            CORE_ASSERT(pWater != nullptr);
            pWater->isFlowing() ? wets.push_back(pWater->getId()) : void();
            across = pWater->isFlowing() ? std::max(across, pWater->findSize()) : across;
        }
        if (wets != mWets)
        {
            mWets = wets;
            mNextWet = 0;
            mGrass.dry();
        }
        if (wets.empty() || !mIsGrown)
        {
            return;
        }
        const int rows = (int)std::ceil(across) + 1;
        const int take = std::clamp(AT_ONCE / (rows * (int)wets.size()), 1, rows);
        const auto wetAt = [waters](float x, float z)
        {
            float wet = 0.0f;
            std::for_each(waters.begin(), waters.end(), [&wet, x, z](const Water* pWater) { wet = std::max(wet, pWater->findDamp({ x, 0.0f, z })); });
            return wet;
        };
        for (const Water* pWater : waters)
        {
            const Vector3 middle = pWater->findMiddle();
            const float half = pWater->findSize() * 0.5f;
            const float top = middle.z - half + (float)mNextWet;
            const float bottom = std::min(top + (float)take, middle.z + half);
            pWater->isFlowing() && bottom > top ? mGrass.soak({ middle.x - half, top }, { middle.x + half, bottom }, wetAt) : void();
        }
        mNextWet = mNextWet + take < rows ? mNextWet + take : 0;
        CORE_ASSERT(mNextWet >= 0);
    }

    void Ground::onDrawSoon(const Showing& showing)
    {
        CORE_ASSERT(!showing.lighting.isCasting());
        showing.lighting.allowPainted();
        followPaths();
        makeParts();
        if (mIsGrown || getShaped().findLongestGrass() > 0)
        {
            showing.lighting.allowGrass();
            suitGrass(showing.quality);
            if (!mGrass.isLoaded() && !mGrass.load(showing.lighting))
            {
                engine::logWarning("OBJECTS: couldn't make the grass on \"%s\"", getName().c_str());
            }
            growGrass();
        }
        const Vector3 place = getObject().getWorldPosition();
        const std::array<Vector3, 2> eyes = { showing.main.position - place, showing.whole.position - place };
        makeMeshes(eyes);
        const GroundPictures* pPictures = getObject().getWorld().getGroundPictures();
        mHasPictures = pPictures != nullptr;
        for (std::size_t i = 0; mHasPictures && i < mSurfaces.layers.size(); i++)
        {
            mSurfaces.layers[i] = { .picture = pPictures->get((GroundSurface)i).getHandle(), .color = colors[i], .roughness = GroundPictures::getRoughness((GroundSurface)i) };
        }
        mSurfaces.tile = GroundPictures::TILE;
        mSurfaces.sand = { .middle = { place.x, place.z } };
        const Wind* pWind = getObject().getWorld().findComponent<Wind>();
        const Vector3 blows = pWind != nullptr ? pWind->getObject().getForward() : Vector3{};
        const float strength = std::hypot(blows.x, blows.z);
        if (strength > 0.1f)
        {
            mSurfaces.sand.windWay = { blows.x / strength, blows.z / strength };
        }
        const std::vector<Water*> waters = Water::listOn(getObject().getWorld(), *this);
        if (mpSand != nullptr)
        {
            Water::wet(mpSand->getMap(), *this, waters);
            mpSand->getMap().addTo(mSurfaces.sand);
            mpSand->followGrains(showing.lighting, colors[(std::size_t)GroundSurface::SAND], eyes);
        }
        soakGrass(waters);
        const Vector3 eye = showing.main.position - place;
        if (mpSand == nullptr)
        {
            mWetMap.follow(Water::WET_APART, eye);
            Water::wet(mWetMap, *this, waters);
            mWetMap.addTo(mSurfaces.sand);
        }
        std::for_each(waters.begin(), waters.end(), [this, eye](Water* pWater) { pWater->wet(mSurfaces.sand, *this, eye); });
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
        if (mpSand != nullptr)
        {
            mpSand->draw(drawing, place, material);
            !drawing.isOutline ? mpSand->drawGrains(drawing.lighting, getObject().getWorldPosition()) : void();
        }
        CORE_ASSERT(mSurfaces.tile > 0.0f);
    }

    // In its object's own space, which may be turned or stretched though this isn't
    bool Ground::findBox(engine::Box& box)
    {
        box = findGroundBox(getShaped(), getShaped().getArea(), detail);
        CORE_ASSERT(box.highest.x > box.lowest.x);
        return true;
    }

    engine::RayHit Ground::castRay(const engine::Ray& ray)
    {
        const Vector3 place = getObject().getWorldPosition();
        engine::RayHit hit = castGround(getShaped(), { ray.origin - place, ray.direction }, detail);
        hit.point = hit.point + place;
        CORE_ASSERT(!hit.isHit || std::isfinite(hit.distance));
        return hit;
    }

    void Ground::onStart()
    {
        CORE_ASSERT(!mIsIn);
        followPaths();
        makeParts();
        suitSand();
        putIn();
        CORE_ASSERT(mIsIn);
    }

    void Ground::onStop()
    {
        CORE_ASSERT(mIsIn);
        takeOut();
        mMoments.clear();
        if (mpSand != nullptr)
        {
            mpSand.reset();
            for (Part& part : mParts)
            {
                part.isMeshOld = true;
                part.isColliderOld = true;
            }
        }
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
        engine::GroundLook look = { .apart = detail };
        if (mpSand != nullptr)
        {
            look.isCovered = [this](GroundPoint square) { return mpSand->getSand().isLooseSquare(square); };
        }
        engine::parallelFor((int)old.size(), [this, &old, &look](int first, int end)
        {
            for (int i = first; i < end; i++)
            {
                old[(std::size_t)i]->pCollider = makeCollider(getShaped(), old[(std::size_t)i]->area, look);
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
                if (!part.pCollider->getTriangles().empty()) // As all of it may be loose
                {
                    getWorld().addCollider(*this, *part.pCollider);
                    physics.colliders.push_back(part.pCollider.get());
                }
            }
        }
        mIsStoodOn && mpSand != nullptr ? mpSand->putIn(mPlace) : void();
        mIsIn = true;
        CORE_ASSERT(!mIsStoodOn || !mParts.empty());
    }

    void Ground::takeOut()
    {
        CORE_ASSERT(mIsIn);
        cyclone::World& physics = getWorld().getPhysics();
        mIsStoodOn && mpSand != nullptr ? mpSand->takeOut() : void();
        for (const Part& part : mParts)
        {
            if (mIsStoodOn && part.pCollider != nullptr && !part.pCollider->getTriangles().empty())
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

    void Ground::connect(Events& events)
    {
        CORE_ASSERT(detail > 0.0f);
        events.can<Vector3>("dig", [this](const Vector3& place) { dig(place); }, { .help = "A bucket of loose sand out at a place in the world" });
        events.can<Vector3>("heap", [this](const Vector3& place) { heap(place); }, { .help = "A bucket of loose sand on top there" });
    }

    void Ground::dig(Vector3 place, float cubicMetres)
    {
        spread(place, cubicMetres, false);
    }

    void Ground::heap(Vector3 place, float cubicMetres)
    {
        spread(place, cubicMetres, true);
    }

    void Ground::spread(Vector3 place, float cubicMetres, bool isHeap)
    {
        const Vector3 at = place - getObject().getWorldPosition();
        CORE_ASSERT(std::isfinite(at.x + at.z + cubicMetres));
        if (mpSand == nullptr || cubicMetres <= 0.0f)
        {
            return;
        }
        engine::LooseSand& sand = mpSand->getSand();
        const float radius = std::cbrt(cubicMetres) * 0.8f; // As round as a bucket's
        const GroundPoint low = sand.findPoint(at.x - radius, at.z - radius);
        const GroundPoint high = sand.findPoint(at.x + radius, at.z + radius);
        std::vector<GroundPoint> points;
        for (int z = low.z; z <= high.z; z++)
        {
            for (int x = low.x; x <= high.x; x++)
            {
                const Vector2 out = Vector2{ (float)x, (float)z } * sand.getCell() - Vector2{ at.x, at.z };
                if (length(out) <= radius && sand.isLoose({ x, z }))
                {
                    points.push_back({ x, z });
                }
            }
        }
        const float each = !points.empty() ? cubicMetres / (float)points.size() : 0.0f;
        for (const GroundPoint point : points)
        {
            isHeap ? sand.pour(point, each) : (void)sand.dig(point, each / (sand.getCell() * sand.getCell()));
        }
    }

    engine::LooseSand* Ground::getSand() const
    {
        return mpSand != nullptr ? &mpSand->getSand() : nullptr;
    }

    engine::LooseGrains* Ground::getGrains() const
    {
        return mpSand != nullptr ? &mpSand->getGrains() : nullptr;
    }

    int Ground::scoop(Vector3 place, float cubicMetres)
    {
        CORE_ASSERT(cubicMetres >= 0.0f);
        return mpSand != nullptr ? mpSand->getGrains().scoop(mpSand->getSand(), place - getObject().getWorldPosition(), cubicMetres) : 0;
    }

    bool Ground::wantsSand() const
    {
        CORE_ASSERT(hasObject());
        return looseSand && isStoodOn() && getObject().getWorld().isPlaying();
    }

    void Ground::suitSand()
    {
        CORE_ASSERT(!mIsIn);
        const engine::SandSettings wanted = { .apart = detail, .depth = sandDepth, .dampFrom = dampFrom };
        const bool isOther = wantsSand() != (mpSand != nullptr) || !(wanted == mSandSettings) || mpUnderSand != &getShaped();
        if (wantsSand() && (isOther || mpSand == nullptr))
        {
            mpSand = mpSand != nullptr ? std::move(mpSand) : std::make_unique<GroundSand>(getWorld(), *this);
            mpSand->lieOn(getShaped(), wanted);
        }
        else if (!wantsSand())
        {
            mpSand.reset();
        }
        else if (!mSandOld.isEmpty())
        {
            mpSand->smoothen(mSandOld);
        }
        mSandSettings = wanted;
        mpUnderSand = &getShaped();
        mSandOld = GroundArea::nothing();
        for (Part& part : mParts)
        {
            part.isMeshOld = part.isMeshOld || isOther;
            part.isColliderOld = part.isColliderOld || isOther;
        }
        CORE_ASSERT((mpSand != nullptr) == wantsSand());
    }

    // Those squares are drawn with the sand, and the others again without it
    void Ground::noteTiles()
    {
        const GroundArea changed = mpSand->takeChanged();
        for (Part& part : mParts)
        {
            part.isMeshOld = part.isMeshOld || (!changed.isEmpty() && part.area.touches(changed));
        }
        CORE_ASSERT(mpSand != nullptr);
    }

    void Ground::onKeep(core::Snapshot& snapshot)
    {
        int moment = mpSand != nullptr ? mpSand->keep() : 0;
        SandTreads none;
        snapshot(moment);
        (mpSand != nullptr ? mpSand->getTreads() : none).keep(snapshot);
        if (!snapshot.isPuttingBack() || mpSand == nullptr)
        {
            return;
        }
        mpSand->goTo(moment);
        mSandOld = GroundArea::nothing(); // The ground went back as well, and its sand is as it lay on that
        CORE_ASSERT(moment >= 0);
    }

    void Ground::beforeStep(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        followPaths();
        const bool hasMoved = distance(getObject().getWorldPosition(), mPlace) > 0.0f;
        const bool isOld = isStoodOn() && (mPartsDetail != detail || std::any_of(mParts.begin(), mParts.end(), [](const Part& part) { return part.isColliderOld; }));
        const engine::SandSettings wanted = { .apart = detail, .depth = sandDepth, .dampFrom = dampFrom };
        const bool isSandOld = wantsSand() != (mpSand != nullptr) || (mpSand != nullptr && (!(wanted == mSandSettings) || !mSandOld.isEmpty()));
        if (hasMoved || isOld || isSandOld || isStoodOn() != mIsStoodOn)
        {
            takeOut();
            makeParts();
            suitSand();
            putIn();
        }
        CORE_ASSERT(mIsIn);
    }

    void Ground::stepLast(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        if (mIsStoodOn && mpSand != nullptr)
        {
            const std::vector<Water*> waters = !mpSand->getGrains().getGrains().empty() ? Water::listOn(getObject().getWorld(), *this) : std::vector<Water*>{};
            mpSand->step(firmness, waters, dt);
        }
    }
}
