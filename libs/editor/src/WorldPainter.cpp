#include "editor/WorldPainter.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <numbers>
#include <utility>

#include <core/Assert.h>
#include <engine/Conversions.h>
#include <objects/Body.h>
#include <objects/Camera.h>
#include <objects/Character.h>
#include <objects/Clouds.h>
#include <objects/Walker.h>
#include <objects/Wind.h>

#include "GroundBrushes.h"
#include "Suit.h"

namespace editor
{
    using engine::CloudPatch;
    using engine::GroundSurface;
    using engine::PaintedGround;
    using engine::PaintedSpots;
    using engine::PlantKind;
    using engine::Vector2;
    using engine::Vector3;
    using objects::Clouds;
    using objects::GameObject;
    using objects::Ground;
    using objects::Id;
    using objects::Path;
    using objects::Plants;

    namespace
    {
        constexpr float CLOUDS_UP = 1500.0f; // Metres, about where the lowest are
        constexpr float KILOMETRE = 1000.0f;
        constexpr const char* YOURS = "Planted"; // What those go inside
        constexpr float PRESS_SECONDS = 0.1f; // So that a click does something as well

        Vector2 flatten(Vector3 place)
        {
            return { place.x, place.z };
        }

        std::vector<const Ground*> listGrounds(const Edits& edits)
        {
            CORE_ASSERT(edits.getWorld() != nullptr);
            return Ground::listAll(*edits.getWorld());
        }

        const char* nameShaping(WorldPainter::Shaping shaping)
        {
            constexpr std::array<const char*, 6> NAMES = { "Raise", "Dig", "Smooth", "Flatten", "Ramp Up", "Roughen" };
            CORE_ASSERT((std::size_t)shaping < NAMES.size());
            return NAMES[(std::size_t)shaping];
        }

        core::Data wrap(const char* pName, core::Data value)
        {
            core::Data values = core::Data::makeGroup();
            values.set(pName, std::move(value));
            CORE_ASSERT(values.has(pName));
            return values;
        }

        // Trees don't grow on cliffs, and nothing does on paths
        [[nodiscard]] bool isNoPlace(const Ground& ground, Vector3 place, WorldPainter::Planting planting)
        {
            const Vector2 at = ground.toSquares(place);
            const Vector3 up = ground.getShaped().getNormal({ (int)std::lround(at.x), (int)std::lround(at.y) }, ground.detail);
            const bool isTree = planting == WorldPainter::Planting::PINES || planting == WorldPainter::Planting::TREES;
            CORE_ASSERT(std::isfinite(up.y));
            return up.y < (isTree ? 0.75f : 0.55f) || ground.isBare(place);
        }

        // How much room something with everything inside it takes, across
        float findRoom(GameObject& object)
        {
            constexpr float LEAST = 0.3f;
            float room = LEAST;
            for (const GameObject* pObject : objects::World::list(object))
            {
                engine::Box box;
                if (findStandingBox(*pObject, box))
                {
                    const Vector3 wide = multiply(box.highest - box.lowest, pObject->getWorldScale());
                    room = std::max({ room, std::abs(wide.x), std::abs(wide.z) });
                }
            }
            CORE_ASSERT(room >= LEAST);
            return room;
        }
    }

    struct WorldPainter::Stroke
    {
        Edits* pEdits = nullptr;
        const objects::World* pWorld = nullptr;
        Page page = Page::SHAPE;
        Brush brush{}; // As it was pressed
        bool isOther = false;
        Vector3 start{};
        Vector3 last{};
        Id object{}; // What's painted
        std::unique_ptr<GroundStroke> pGround;
        PaintedSpots spotsBefore{};
        std::vector<CloudPatch> cloudsBefore{};
        std::vector<Id> made{};
        std::vector<Id> taken{}; // Which are only hidden until it's over
        float room = 0.0f; // For each of what's planted

        template<typename T> T* find() const
        {
            const GameObject* pObject = pEdits->find(object);
            return pObject != nullptr ? pObject->get<T>() : nullptr;
        }
    };

    WorldPainter::WorldPainter() : mRandom(1u)
    {
        CORE_ASSERT(!mIsOn);
    }

    WorldPainter::~WorldPainter() = default;

    float WorldPainter::Brush::getSize() const
    {
        CORE_ASSERT((int)page <= (int)Page::PATHS);
        return page == Page::SHAPE ? shapeSize : page == Page::SURFACES ? paintSize : page == Page::PLANTS ? plantSize : page == Page::SKY ? skySize * KILOMETRE : std::max(snap, 0.1f);
    }

    void WorldPainter::Brush::setSize(float size)
    {
        const float wanted = std::clamp(size, SMALLEST, LARGEST);
        CORE_ASSERT(std::isfinite(size));
        switch (page)
        {
        case Page::SHAPE: shapeSize = wanted; break;
        case Page::SURFACES: paintSize = wanted; break;
        case Page::PLANTS: plantSize = wanted; break;
        case Page::SKY: skySize = std::clamp(size / KILOMETRE, 0.5f, 20.0f); break;
        case Page::BLOCKS: // Those are as large as they're drawn
        case Page::PATHS: break;
        }
    }

    void WorldPainter::Brush::grow(float notches)
    {
        constexpr float EACH = 1.15f;
        const float step = std::max(snap, 0.1f);
        CORE_ASSERT(std::isfinite(notches));
        page == Page::BLOCKS ? (void)(height = std::clamp(height + step * notches, step, 100.0f)) : setSize(getSize() * std::pow(EACH, notches));
        CORE_ASSERT(height > 0.0f);
    }

    std::optional<Vector3> WorldPainter::readPlace(const Edits& edits, const std::string& text)
    {
        std::array<float, 3> numbers{};
        std::size_t count = 0;
        const char* pAt = text.c_str();
        while (count < numbers.size()) // Bounded: by how many there can be
        {
            char* pEnd = nullptr;
            numbers[count] = std::strtof(pAt, &pEnd);
            if (pEnd == pAt || !std::isfinite(numbers[count]) || std::abs(numbers[count]) > Clouds::FURTHEST)
            {
                return std::nullopt;
            }
            count++;
            pAt = pEnd;
            if (*pAt != ',')
            {
                break;
            }
            pAt++;
        }
        CORE_ASSERT(count <= numbers.size());
        if (*pAt != '\0' || count < 2)
        {
            return std::nullopt;
        }
        Vector3 place = { numbers[0], count == 3 ? numbers[1] : 0.0f, numbers[count - 1] };
        count == 2 ? (void)findGround(edits) : void(); // Which is as its paths make it then
        const std::vector<const Ground*> grounds = Ground::listAll(*edits.getWorld());
        const Ground* pUnder = count == 2 ? Ground::findUnder(grounds, place) : nullptr;
        place.y = pUnder != nullptr ? pUnder->getHeight(place) : place.y;
        return place;
    }

    void WorldPainter::grow(Edits& edits, float notches)
    {
        CORE_ASSERT(edits.getWorld() != nullptr);
        brush.page == Page::PATHS ? PathPainter::widen(edits, notches) : brush.grow(notches);
    }

    Edits::Outcome WorldPainter::run(Edits& edits, const Brush& used, Vector3 from, Vector3 to, bool isOther)
    {
        constexpr int MOST_STEPS = 400;
        giveUp();
        const Brush kept = std::exchange(brush, used);
        const bool wasOn = std::exchange(mIsOn, true);
        const std::optional<Vector3> pointed = std::exchange(mPointed, from);
        const int steps = std::clamp((int)std::ceil(distance(from, to) / (used.getSize() * 0.25f)), 0, MOST_STEPS);
        CORE_ASSERT(edits.getWorld() != nullptr);
        const std::vector<const Ground*> grounds = listGrounds(edits);
        press(edits, isOther);
        for (int i = 1; i <= steps; i++)
        {
            mPointed = from + (to - from) * ((float)i / (float)steps);
            const Ground* pUnder = Ground::findUnder(grounds, *mPointed);
            mPointed->y = pUnder != nullptr ? pUnder->getHeight(*mPointed) : mPointed->y;
            drag(0.0f);
        }
        const Edits::Outcome done = letGo();
        brush = kept;
        mIsOn = wasOn;
        mPointed = pointed;
        CORE_ASSERT(mpStroke == nullptr);
        return done;
    }

    const char* WorldPainter::getName(BlockPlan::Kind kind)
    {
        constexpr std::array<const char*, 5> NAMES = { "Box", "Ramp", "Stairs", "Wall", "Pillar" };
        CORE_ASSERT((std::size_t)kind < NAMES.size());
        return NAMES[(std::size_t)kind];
    }

    const char* WorldPainter::getName(PlantKind kind)
    {
        constexpr std::array<const char*, engine::PLANT_KINDS> NAMES = { "Pines", "Trees", "Bushes", "Stones", "Flowers", "Reeds" };
        CORE_ASSERT((std::size_t)kind < NAMES.size());
        return NAMES[(std::size_t)kind];
    }

    void WorldPainter::setOn(bool isOn)
    {
        if (!isOn)
        {
            giveUp();
            mPointed.reset();
        }
        mIsOn = isOn;
        CORE_ASSERT(mIsOn || mpStroke == nullptr);
    }

    Ground* WorldPainter::findGround(const Edits& edits)
    {
        Ground* pFound = nullptr;
        CORE_ASSERT(edits.getWorld() != nullptr);
        for (const Id id : edits.getChosen())
        {
            Ground* pGround = edits.find(id)->get<Ground>();
            pFound = pFound == nullptr ? pGround : pFound;
        }
        for (const GameObject* pObject : edits.getWorld()->list())
        {
            Ground* pGround = pObject->get<Ground>();
            pFound = pFound == nullptr && pGround != nullptr && pGround->isInUse() ? pGround : pFound;
        }
        pFound != nullptr ? pFound->followPaths() : void();
        CORE_ASSERT(pFound == nullptr || pFound->hasObject());
        return pFound;
    }

    Plants* WorldPainter::findPlants(const Edits& edits, PlantKind kind)
    {
        CORE_ASSERT(edits.getWorld() != nullptr);
        CORE_ASSERT((int)kind < engine::PLANT_KINDS);
        for (const GameObject* pObject : edits.getWorld()->list())
        {
            Plants* pPlants = pObject->get<Plants>();
            if (pPlants != nullptr && pPlants->kind == kind)
            {
                return pPlants;
            }
        }
        return nullptr;
    }

    std::optional<Vector3> WorldPainter::findOnGround(const Edits& edits, const engine::Ray& ray) const
    {
        engine::RayHit nearest;
        CORE_ASSERT(mIsOn);
        for (const Ground* pGround : listGrounds(edits))
        {
            const engine::RayHit hit = pGround->getObject().get<Ground>()->castRay(ray);
            nearest = hit.isHit && (!nearest.isHit || hit.distance < nearest.distance) ? hit : nearest;
        }
        CORE_ASSERT(!nearest.isHit || nearest.distance >= 0.0f);
        return nearest.isHit ? std::optional(nearest.point) : std::nullopt;
    }

    std::optional<Vector3> WorldPainter::findOnSolid(const Edits& edits, const engine::Ray& ray) const
    {
        constexpr float FURTHEST = 500.0f;
        CORE_ASSERT(edits.getWorld() != nullptr);
        for (const objects::World::Met& met : edits.getWorld()->castRay(ray))
        {
            const bool isMade = mpStroke != nullptr && std::any_of(mpStroke->made.begin(), mpStroke->made.end(), [&met](Id id) { return met.pObject->getId() == id || (met.pObject->getParent() != nullptr && met.pObject->getParent()->getId() == id); });
            const bool isPlanted = met.pObject->getParent() != nullptr && met.pObject->getParent()->getName() == YOURS;
            if (met.pObject->get<Plants>() == nullptr && !isMade && !isPlanted && !edits.isShownFile(*met.pObject) && met.hit.distance < FURTHEST)
            {
                return met.hit.point;
            }
        }
        const float away = ray.direction.y < -0.001f ? -ray.origin.y / ray.direction.y : -1.0f;
        CORE_ASSERT(std::isfinite(away));
        return away > 0.0f && away < FURTHEST ? std::optional(ray.origin + ray.direction * away) : std::nullopt;
    }

    void WorldPainter::point(const Edits& edits, const engine::Ray& ray)
    {
        const Stroke* pStroke = mpStroke.get();
        const Page page = pStroke != nullptr ? pStroke->page : brush.page;
        CORE_ASSERT(edits.getWorld() != nullptr);
        if (page == Page::SKY)
        {
            const bool isUp = ray.direction.y > 0.03f && ray.origin.y < CLOUDS_UP;
            mPointed = isUp ? std::optional(ray.origin + ray.direction * ((CLOUDS_UP - ray.origin.y) / ray.direction.y)) : std::nullopt;
            return;
        }
        if (page == Page::PATHS)
        {
            mPointed = findOnGround(edits, ray);
            mPaths.point(edits, ray, mPointed);
            return;
        }
        if (page == Page::BLOCKS && pStroke != nullptr) // The rest of it is level with where it was begun
        {
            const float away = std::abs(ray.direction.y) > 0.001f ? (pStroke->start.y - ray.origin.y) / ray.direction.y : -1.0f;
            mPointed = away > 0.0f && away < 500.0f ? std::optional(ray.origin + ray.direction * away) : mPointed;
            return;
        }
        const bool isForGround = page == Page::SHAPE || page == Page::SURFACES || (page == Page::PLANTS && brush.planting == Planting::GRASS);
        mPointed = isForGround ? findOnGround(edits, ray) : findOnSolid(edits, ray);
        CORE_ASSERT(!mPointed.has_value() || std::isfinite(mPointed->x + mPointed->z));
    }

    void WorldPainter::press(Edits& edits, bool isOther)
    {
        CORE_ASSERT(mIsOn);
        if (brush.page == Page::PATHS && edits.getWorld() != nullptr)
        {
            mpPathEdits = &edits;
            mpPathWorld = edits.getWorld();
            mPaths.press(edits, isOther);
            return;
        }
        if (!mPointed.has_value() || edits.getWorld() == nullptr)
        {
            return;
        }
        mpStroke = std::make_unique<Stroke>();
        Stroke& stroke = *mpStroke;
        stroke.pEdits = &edits;
        stroke.pWorld = edits.getWorld();
        stroke.page = brush.page;
        stroke.brush = brush;
        stroke.isOther = isOther;
        stroke.start = *mPointed;
        stroke.last = *mPointed;
        const std::vector<const Ground*> grounds = listGrounds(edits);
        const Ground* pGround = Ground::findUnder(grounds, *mPointed);
        const bool isGround = brush.page == Page::SHAPE || brush.page == Page::SURFACES || (brush.page == Page::PLANTS && brush.planting == Planting::GRASS);
        if (isGround)
        {
            if (pGround == nullptr)
            {
                mpStroke.reset();
                return;
            }
            stroke.object = pGround->getObject().getId();
            stroke.pGround = std::make_unique<GroundStroke>(pGround->getPainted());
        }
        drag(PRESS_SECONDS);
        CORE_ASSERT(mpStroke != nullptr);
    }

    bool WorldPainter::isStillThere() const
    {
        CORE_ASSERT(mpStroke != nullptr);
        const bool isSame = mpStroke->pEdits->getWorld() == mpStroke->pWorld;
        return isSame && (mpStroke->object.isNone() || mpStroke->pEdits->find(mpStroke->object) != nullptr);
    }

    void WorldPainter::drag(float dt, bool isUpwards)
    {
        if (mPaths.isHeld())
        {
            mpPathEdits->getWorld() == mpPathWorld ? mPaths.drag(*mpPathEdits, isUpwards) : mPaths.giveUp(nullptr);
            return;
        }
        if (mpStroke == nullptr)
        {
            return;
        }
        if (!isStillThere())
        {
            mpStroke.reset();
            return;
        }
        Stroke& stroke = *mpStroke;
        const float moved = mPointed.has_value() ? distance(flatten(*mPointed), flatten(stroke.last)) : 0.0f;
        CORE_ASSERT(dt >= 0.0f);
        if (!mPointed.has_value() || stroke.page == Page::BLOCKS)
        {
            return;
        }
        if (stroke.pGround != nullptr)
        {
            dragGround(dt, moved);
        }
        else if (stroke.page == Page::SKY)
        {
            dragClouds(dt, moved);
        }
        else
        {
            stroke.brush.planting == Planting::YOURS ? dragYours(dt, moved) : dragPlants(dt, moved);
        }
        stroke.last = *mPointed;
        CORE_ASSERT(mpStroke != nullptr);
    }

    void WorldPainter::dragGround(float dt, float moved)
    {
        Stroke& stroke = *mpStroke;
        Ground* pGround = stroke.find<Ground>();
        if (pGround == nullptr || stroke.pGround->getBefore().getAcross() != pGround->getPainted().getAcross())
        {
            mpStroke.reset();
            return;
        }
        const Brush& used = stroke.brush;
        const bool isShaped = stroke.page == Page::SHAPE;
        if (isShaped && used.shaping == Shaping::RAMP)
        {
            dragRamp(*pGround);
            return;
        }
        const float radius = std::max(brush.getSize() * 0.5f / pGround->detail, 0.75f);
        const Vector2 from = pGround->toSquares(stroke.last);
        const Vector2 to = pGround->toSquares(*mPointed);
        const int steps = !isShaped ? 1 : std::clamp((int)std::ceil(moved / pGround->detail / (radius * 0.3f)), 1, 40);
        const float seconds = dt / (float)steps;
        const float share = moved / pGround->detail / radius / (float)steps;
        const float speed = used.shapeStrength * (0.8f + used.shapeSize * 0.35f); // Metres a second
        const bool isDown = (used.shaping == Shaping::DIG) != stroke.isOther;
        GroundAct act = { .kind = GroundAct::Kind::RAISE, .surface = stroke.isOther ? GroundSurface::GRASS : used.surface, .grass = stroke.isOther ? 0 : used.grass };
        float amount = speed * seconds * (isDown ? -1.0f : 1.0f);
        if (!isShaped)
        {
            act.kind = stroke.page == Page::SURFACES ? GroundAct::Kind::PAINT : GroundAct::Kind::GROW;
            amount = stroke.page == Page::SURFACES ? used.paintStrength : 1.0f;
            if (stroke.page == Page::SURFACES && used.paintsSoaking)
            {
                act.kind = GroundAct::Kind::SOAK;
                act.soaking.speed = used.soaksOwn && !stroke.isOther ? std::optional<float>(used.soakSpeed) : std::nullopt;
                act.soaking.calms = used.calmsOwn && !stroke.isOther ? std::optional<float>(used.soakCalms) : std::nullopt;
                amount = 1.0f;
            }
        }
        else if (used.shaping == Shaping::FLATTEN)
        {
            act = { .kind = GroundAct::Kind::FLATTEN, .height = stroke.pGround->getBefore().getHeightAt(pGround->toSquares(stroke.start).x, pGround->toSquares(stroke.start).y) };
            amount = (seconds * 6.0f + share) * used.shapeStrength * 2.0f;
        }
        else if (used.shaping == Shaping::ROUGHEN)
        {
            act.kind = GroundAct::Kind::ROUGHEN;
            amount = speed * seconds * (stroke.isOther ? -0.4f : 0.4f);
        }
        for (int i = 1; i <= steps; i++)
        {
            GroundBrush each = { from + (to - from) * ((float)i / (float)steps), radius, isShaped ? used.soft : 0.6f };
            if (!isShaped)
            {
                each.to = from; // All of the way at once
            }
            PaintedGround& ground = pGround->edit(each.getArea());
            isShaped && used.shaping == Shaping::SMOOTH ? smoothGround(ground, each, 1.0f - std::exp(-(seconds * 14.0f + share * 2.0f) * used.shapeStrength * 2.0f)) : stroke.pGround->add(ground, each, act, amount);
        }
        stroke.pEdits->getWorld()->noteChange();
        CORE_ASSERT(radius > 0.0f);
    }

    // Another one in place of the last, until it's let go
    void WorldPainter::dragRamp(Ground& ground)
    {
        Stroke& stroke = *mpStroke;
        const float radius = std::max(brush.getSize() * 0.5f / ground.detail, 0.75f);
        const GroundBrush way = { ground.toSquares(stroke.start), radius, stroke.brush.soft, ground.toSquares(*mPointed) };
        PaintedGround& painted = ground.edit(ground.getPainted().getArea());
        stroke.pGround->putBack(painted);
        stroke.pGround->add(painted, way, { .kind = GroundAct::Kind::RAISE }, 0.0f);
        (void)rampGround(painted, way, *way.to);
        stroke.pEdits->getWorld()->noteChange();
        CORE_ASSERT(radius > 0.0f);
    }

    std::size_t WorldPainter::plant(const Edits& edits, PaintedSpots& spots, Vector3 at, const Brush& brush, float share, std::minstd_rand& random)
    {
        CORE_ASSERT(brush.planting != Planting::GRASS && brush.planting != Planting::YOURS);
        const std::vector<const Ground*> grounds = listGrounds(edits);
        const PlantKind kind = (PlantKind)((int)brush.planting - (int)Planting::PINES);
        const Plants* pPlants = findPlants(edits, kind);
        const Vector3 middle = pPlants != nullptr ? pPlants->getObject().getWorldPosition() : Vector3{};
        const float room = getPlantRoom(kind) * std::lerp(2.2f, 0.7f, std::clamp(brush.thickness, 0.0f, 1.0f)) * std::max(brush.tallness, 0.3f);
        const float radius = brush.plantSize * 0.5f;
        const int tries = std::clamp((int)std::ceil(radius * radius * std::numbers::pi_v<float> / (room * room) * share), 1, 400);
        std::uniform_real_distribution<float> any(0.0f, 1.0f);
        std::size_t count = 0;
        for (int i = 0; i < tries; i++)
        {
            const float out = i == 0 && share >= 1.0f ? 0.0f : radius * std::sqrt(any(random));
            const float angle = any(random) * 2.0f * std::numbers::pi_v<float>;
            const Vector3 place = at + Vector3{ std::cos(angle) * out, 0.0f, std::sin(angle) * out };
            const Vector2 from = flatten(place - middle);
            const Ground* pUnder = Ground::findUnder(grounds, place);
            const bool isFine = grounds.empty() || (pUnder != nullptr && !isNoPlace(*pUnder, place, brush.planting));
            const float varies = 0.75f + 0.5f * any(random);
            const float turn = any(random);
            if (isFine && !spots.hasNear(from, room) && spots.add({ from, brush.tallness * varies, turn }))
            {
                count++;
            }
        }
        CORE_ASSERT(count <= (std::size_t)tries);
        return count;
    }

    void WorldPainter::dragPlants(float dt, float moved)
    {
        Stroke& stroke = *mpStroke;
        const PlantKind kind = (PlantKind)((int)stroke.brush.planting - (int)Planting::PINES);
        Plants* pPlants = findPlants(*stroke.pEdits, kind);
        const bool isFirst = stroke.object.isNone();
        if (pPlants == nullptr && stroke.isOther)
        {
            return;
        }
        if (pPlants == nullptr)
        {
            Ground* pGround = findGround(*stroke.pEdits);
            GameObject& added = stroke.pEdits->getWorld()->add(getName(kind), pGround != nullptr ? &pGround->getObject() : nullptr);
            pPlants = &added.add<Plants>();
            pPlants->kind = kind;
            pGround == nullptr ? added.setPosition({ 0.0f, stroke.start.y, 0.0f }) : void();
            stroke.made.push_back(added.getId());
        }
        if (isFirst)
        {
            stroke.object = pPlants->getObject().getId();
            stroke.spotsBefore = pPlants->getSpots();
        }
        PaintedSpots spots = pPlants->getSpots();
        Brush used = stroke.brush;
        used.plantSize = brush.plantSize;
        const float share = isFirst ? 1.0f : dt * 1.5f + moved / used.plantSize * 1.5f;
        const std::size_t changed = stroke.isOther ? spots.remove(flatten(*mPointed - pPlants->getObject().getWorldPosition()), used.plantSize * 0.5f) : plant(*stroke.pEdits, spots, *mPointed, used, share, mRandom);
        if (changed > 0)
        {
            pPlants->setSpots(std::move(spots));
            stroke.pEdits->getWorld()->noteChange();
        }
        CORE_ASSERT(!stroke.object.isNone());
    }

    void WorldPainter::takeYours()
    {
        Stroke& stroke = *mpStroke;
        const GameObject* pFolder = stroke.pEdits->getWorld()->find(YOURS);
        const float radius = brush.plantSize * 0.5f;
        CORE_ASSERT(stroke.isOther);
        for (GameObject* pObject : pFolder != nullptr ? pFolder->getChildren() : std::span<GameObject* const>())
        {
            if (pObject->isActive() && distance(flatten(pObject->getWorldPosition()), flatten(*mPointed)) < radius)
            {
                pObject->setActive(false); // Until it's let go
                stroke.taken.push_back(pObject->getId());
                stroke.pEdits->getWorld()->noteChange();
            }
        }
        CORE_ASSERT(radius > 0.0f);
    }

    void WorldPainter::dragYours(float dt, float moved)
    {
        Stroke& stroke = *mpStroke;
        if (stroke.isOther)
        {
            takeYours();
            return;
        }
        objects::World& world = *stroke.pEdits->getWorld();
        const float radius = brush.plantSize * 0.5f;
        const float room = std::max(stroke.room, 0.2f) * std::lerp(2.5f, 1.05f, stroke.brush.thickness);
        const float share = dt * 1.5f + moved / brush.plantSize * 1.5f;
        const bool isFirst = stroke.room <= 0.0f;
        const int tries = isFirst ? 1 : std::clamp((int)std::ceil(radius * radius * std::numbers::pi_v<float> / (room * room) * share), 1, 40);
        const std::vector<const Ground*> grounds = listGrounds(*stroke.pEdits);
        std::uniform_real_distribution<float> any(0.0f, 1.0f);
        for (int i = 0; i < tries && !stroke.brush.yours.empty(); i++)
        {
            GameObject* pFolder = world.find(YOURS);
            const float out = isFirst ? 0.0f : radius * std::sqrt(any(mRandom));
            const float angle = any(mRandom) * 2.0f * std::numbers::pi_v<float>;
            Vector3 place = *mPointed + Vector3{ std::cos(angle) * out, 0.0f, std::sin(angle) * out };
            const Ground* pUnder = Ground::findUnder(grounds, place);
            place.y = pUnder != nullptr ? pUnder->getHeight(place) : place.y;
            const auto isNear = [place, room](const GameObject* pObject) { return pObject->isActive() && distance(flatten(pObject->getWorldPosition()), flatten(place)) < room; };
            const std::span<GameObject* const> beside = pFolder != nullptr ? pFolder->getChildren() : std::span<GameObject* const>();
            if (!isFirst && std::any_of(beside.begin(), beside.end(), isNear))
            {
                continue;
            }
            if (pFolder == nullptr)
            {
                pFolder = &world.add(YOURS);
                stroke.made.push_back(pFolder->getId());
            }
            const core::Result<Id> added = stroke.pEdits->putOn(stroke.brush.yours, pFolder->getId(), place);
            GameObject* pAdded = added.isOk() ? stroke.pEdits->find(added.getValue()) : nullptr;
            if (pAdded == nullptr)
            {
                return; // It's said once it's let go
            }
            pAdded->setAngles({ 0.0f, any(mRandom) * 360.0f, 0.0f });
            pAdded->setScale(pAdded->getScale() * (stroke.brush.tallness * (0.85f + 0.3f * any(mRandom))));
            stroke.room = isFirst ? findRoom(*pAdded) : stroke.room;
            std::find(stroke.made.begin(), stroke.made.end(), pFolder->getId()) == stroke.made.end() ? stroke.made.push_back(pAdded->getId()) : void();
            world.noteChange();
        }
        CORE_ASSERT(tries >= 1);
    }

    bool WorldPainter::addCloud(std::vector<CloudPatch>& painted, Vector2 at, float radius, float amount)
    {
        constexpr float SAME = 0.45f; // Of how far they reach
        const auto isNearer = [at](const CloudPatch& one, const CloudPatch& other) { return distance(one.at, at) < distance(other.at, at); };
        const auto it = std::min_element(painted.begin(), painted.end(), isNearer);
        CORE_ASSERT(radius > 0.0f);
        if (it != painted.end() && distance(it->at, at) < std::max(radius, it->radius) * SAME)
        {
            it->amount = std::clamp(it->amount + amount, -1.0f, 1.0f);
            it->radius = std::max(it->radius, radius);
            return true;
        }
        if (painted.size() >= engine::Clouds::MOST_PAINTED || std::abs(at.x) > Clouds::FURTHEST || std::abs(at.y) > Clouds::FURTHEST)
        {
            return false;
        }
        painted.push_back({ at, radius, std::clamp(amount, -1.0f, 1.0f) });
        CORE_ASSERT(painted.size() <= engine::Clouds::MOST_PAINTED);
        return true;
    }

    void WorldPainter::dragClouds(float dt, float moved)
    {
        Stroke& stroke = *mpStroke;
        Clouds* pClouds = stroke.pEdits->getWorld()->findComponent<Clouds>();
        if (pClouds == nullptr)
        {
            GameObject& added = stroke.pEdits->getWorld()->add("Clouds");
            pClouds = &added.add<Clouds>();
            stroke.made.push_back(added.getId());
        }
        if (stroke.object.isNone())
        {
            stroke.object = pClouds->getObject().getId();
            stroke.cloudsBefore = pClouds->getPainted();
        }
        const float radius = brush.skySize * KILOMETRE * 0.65f; // As they fade out before that
        const float way = stroke.brush.clears != stroke.isOther ? -1.0f : 1.0f;
        std::vector<CloudPatch> painted = pClouds->getPainted();
        const bool isAdded = addCloud(painted, flatten(*mPointed), radius, way * (dt * 2.0f + moved / radius * 0.6f));
        if (isAdded)
        {
            pClouds->setPainted(std::move(painted));
            stroke.pEdits->getWorld()->noteChange();
        }
        CORE_ASSERT(radius > 0.0f);
    }

    Edits::Outcome WorldPainter::letGo()
    {
        if (mPaths.isHeld())
        {
            CORE_ASSERT(mpPathEdits != nullptr);
            const bool isSame = mpPathEdits->getWorld() == mpPathWorld;
            isSame ? void() : mPaths.giveUp(nullptr);
            return isSame ? mPaths.letGo(*mpPathEdits) : Edits::Outcome::failure("the path is no longer there");
        }
        if (mpStroke == nullptr)
        {
            return false;
        }
        if (!isStillThere())
        {
            mpStroke.reset();
            return Edits::Outcome::failure("what was painted is no longer there");
        }
        const std::unique_ptr<Stroke> pStroke = std::move(mpStroke);
        CORE_ASSERT(mpStroke == nullptr);
        return keepStroke(*pStroke);
    }

    // What was shown while it was pressed is put back first, so that all of it is one step
    Edits::Outcome WorldPainter::keepStroke(Stroke& stroke) const
    {
        Edits& edits = *stroke.pEdits;
        CORE_ASSERT(edits.getWorld() != nullptr);
        if (stroke.page == Page::BLOCKS)
        {
            const Vector3 to = mPointed.value_or(stroke.start);
            const auto snap = [&stroke](float value) { return stroke.brush.snap > 0.0f ? std::round(value / stroke.brush.snap) * stroke.brush.snap : value; };
            return addBlock(edits, planBlock(stroke.brush.block, { snap(stroke.start.x), stroke.start.y, snap(stroke.start.z) }, { snap(to.x), stroke.start.y, snap(to.z) }, stroke.brush.height));
        }
        if (stroke.pGround != nullptr)
        {
            Ground* pGround = stroke.find<Ground>();
            CORE_ASSERT(pGround != nullptr);
            const PaintedGround after = pGround->getPainted();
            pGround->setPainted(stroke.pGround->getBefore());
            const std::string name = stroke.page == Page::SHAPE ? nameShaping(stroke.brush.shaping) : stroke.page == Page::SURFACES ? stroke.brush.paintsSoaking ? "Change Soaking of" : "Paint" : stroke.isOther ? "Cut Grass on" : "Grow Grass on";
            return keepGround(edits, *pGround, name + " " + pGround->getObject().getName(), after);
        }
        if (!stroke.taken.empty())
        {
            std::for_each(stroke.taken.begin(), stroke.taken.end(), [&edits](Id id) { edits.find(id)->setActive(true); });
            return edits.remove(stroke.taken);
        }
        const bool isYours = stroke.page == Page::PLANTS && stroke.brush.planting == Planting::YOURS;
        if (!stroke.made.empty())
        {
            edits.noteMade(isYours ? "Plant" : stroke.page == Page::SKY ? "Paint the Sky" : "Plant " + edits.find(stroke.made.front())->getName(), stroke.made, false);
            return true;
        }
        if (isYours && !stroke.isOther)
        {
            const std::string problem = stroke.brush.yours.empty() ? "choose something of yours to plant first" : edits.findProblem(stroke.brush.yours);
            return problem.empty() ? Edits::Outcome(false) : Edits::Outcome::failure(problem);
        }
        if (Plants* pPlants = stroke.find<Plants>())
        {
            PaintedSpots after = pPlants->getSpots();
            pPlants->setSpots(std::move(stroke.spotsBefore));
            return keepPlants(edits, pPlants->kind, (stroke.isOther ? "Take Away " : "Plant ") + pPlants->getObject().getName(), std::move(after));
        }
        if (Clouds* pClouds = stroke.find<Clouds>())
        {
            std::vector<CloudPatch> after = pClouds->getPainted();
            std::erase_if(after, [](const CloudPatch& patch) { return std::abs(patch.amount) < 0.05f; });
            pClouds->setPainted(std::move(stroke.cloudsBefore));
            return keepClouds(edits, "Paint the Sky", wrap("painted", Clouds::writePainted(after)));
        }
        return false;
    }

    void WorldPainter::giveUp()
    {
        mPaths.giveUp(mPaths.isHeld() && mpPathEdits->getWorld() == mpPathWorld ? mpPathEdits : nullptr);
        if (mpStroke != nullptr && isStillThere())
        {
            Stroke& stroke = *mpStroke;
            objects::World& world = *stroke.pEdits->getWorld();
            Ground* pGround = stroke.pGround != nullptr ? stroke.find<Ground>() : nullptr;
            pGround != nullptr ? pGround->setPainted(stroke.pGround->getBefore()) : void();
            Plants* pPlants = stroke.find<Plants>();
            pPlants != nullptr ? pPlants->setSpots(std::move(stroke.spotsBefore)) : void();
            Clouds* pClouds = stroke.find<Clouds>();
            pClouds != nullptr ? pClouds->setPainted(std::move(stroke.cloudsBefore)) : void();
            std::for_each(stroke.taken.begin(), stroke.taken.end(), [&stroke](Id id) { stroke.pEdits->find(id)->setActive(true); });
            for (const Id id : stroke.made)
            {
                GameObject* pMade = stroke.pEdits->find(id);
                pMade != nullptr ? world.remove(*pMade) : void();
            }
            world.noteChange();
        }
        mpStroke.reset();
        CORE_ASSERT(mpStroke == nullptr);
    }

    std::string WorldPainter::describe(const Edits& edits) const
    {
        const std::optional<BlockPlan> plan = findPlan(edits);
        std::array<char, 96> text{};
        if (!mPointed.has_value())
        {
            return {};
        }
        if (plan.has_value())
        {
            (void)std::snprintf(text.data(), text.size(), "%.4g x %.4g m, %.4g m tall", (double)plan->size.x, (double)plan->size.z, (double)brush.height);
            return text.data();
        }
        if (brush.page == Page::PATHS)
        {
            const Path* pPath = PathPainter::findPath(edits);
            const std::optional<PathPainter::Spot>& spot = mPaths.getSpot();
            if (pPath != nullptr && spot.has_value() && spot->isThere && spot->point < pPath->points.size())
            {
                const float above = pPath->points[spot->point].y;
                std::abs(above) > 0.001f ? (void)std::snprintf(text.data(), text.size(), "%.2f m %s", (double)std::abs(above), above > 0.0f ? "above the land" : "into the land") : void();
            }
            return text.data();
        }
        if (brush.page == Page::SKY)
        {
            return brush.clears ? "Clear up" : "Add clouds";
        }
        const std::vector<const Ground*> grounds = listGrounds(edits);
        const Ground* pGround = Ground::findUnder(grounds, *mPointed);
        if (brush.page == Page::SHAPE && pGround != nullptr)
        {
            const float height = pGround->getHeight(*mPointed) - pGround->getObject().getWorldPosition().y;
            (void)std::snprintf(text.data(), text.size(), "%.1f m %s", (double)std::abs(height), height < -0.05f ? "down" : "up");
            return text.data();
        }
        if (brush.page == Page::PLANTS && brush.planting == Planting::GRASS && pGround != nullptr)
        {
            const Vector2 at = pGround->toSquares(*mPointed);
            (void)std::snprintf(text.data(), text.size(), "%.0f cm here", (double)pGround->getShaped().getGrassAt(at.x, at.y));
            return text.data();
        }
        CORE_ASSERT(brush.page != Page::BLOCKS);
        return {};
    }

    std::optional<BlockPlan> WorldPainter::findPlan(const Edits& edits) const
    {
        const Stroke* pStroke = mpStroke.get();
        const bool isBlock = (pStroke != nullptr ? pStroke->page : brush.page) == Page::BLOCKS;
        CORE_ASSERT(edits.getWorld() != nullptr);
        if (!isBlock || !mPointed.has_value())
        {
            return std::nullopt;
        }
        const auto snap = [this](float value) { return brush.snap > 0.0f ? std::round(value / brush.snap) * brush.snap : value; };
        const Vector3 from = pStroke != nullptr ? pStroke->start : *mPointed;
        CORE_ASSERT(brush.height > 0.0f);
        return planBlock(brush.block, { snap(from.x), from.y, snap(from.z) }, { snap(mPointed->x), from.y, snap(mPointed->z) }, brush.height);
    }

    BlockPlan planBlock(BlockPlan::Kind kind, Vector3 from, Vector3 to, float height)
    {
        using Kind = BlockPlan::Kind;
        constexpr float THICK = 0.2f; // Of a wall
        const bool isWalked = kind == Kind::RAMP || kind == Kind::STAIRS;
        Vector2 out = flatten(to - from);
        CORE_ASSERT(height > 0.0f);
        BlockPlan plan;
        plan.kind = kind;
        if (kind == Kind::WALL)
        {
            out = length(out) < 0.05f ? Vector2{ 2.0f, 0.0f } : out;
            plan.size = { length(out), height, THICK };
            plan.turn = engine::toDegrees(std::atan2(-out.y, out.x));
            plan.middle = from + Vector3{ out.x * 0.5f, height * 0.5f, out.y * 0.5f };
            return plan;
        }
        const float usual = isWalked ? 1.5f : 1.0f;
        const float usualLong = isWalked ? std::max(height * 1.5f, 1.0f) : 1.0f;
        const bool isClick = std::abs(out.x) < 0.05f && std::abs(out.y) < 0.05f;
        out = isClick ? Vector2{ usual, -usualLong } : out;
        const Vector2 middle = isClick ? flatten(from) : flatten(from) + out * 0.5f;
        const bool isAcross = isWalked && std::abs(out.x) > std::abs(out.y); // Goes up along the longer side
        const auto suit = [](float drawn, float instead) { return drawn < 0.05f ? instead : drawn; }; // For one that's drawn straight along
        const float wide = suit(std::abs(isAcross ? out.y : out.x), usual);
        const float deep = suit(std::abs(isAcross ? out.x : out.y), usualLong);
        plan.size = { wide, height, deep };
        plan.turn = !isWalked ? 0.0f : isAcross ? (out.x > 0.0f ? -90.0f : 90.0f) : (out.y > 0.0f ? 180.0f : 0.0f);
        plan.middle = { middle.x, from.y + height * 0.5f, middle.y };
        CORE_ASSERT(plan.size.x > 0.0f && plan.size.z > 0.0f);
        return plan;
    }

    Edits::Outcome WorldPainter::addBlock(Edits& edits, const BlockPlan& given)
    {
        using Kind = BlockPlan::Kind;
        static constexpr engine::Color GREY = { 112, 118, 130, 255 };
        constexpr int TRIED = 9; // Places each way
        BlockPlan plan = given;
        CORE_ASSERT(plan.size.y > 0.0f);
        if (edits.getWorld() != nullptr && plan.kind != Kind::RAMP && plan.kind != Kind::STAIRS) // Those go down to the ground wherever it's lower
        {
            const std::vector<const Ground*> grounds = listGrounds(edits);
            const float bottom = plan.middle.y - plan.size.y * 0.5f;
            float lowest = bottom;
            const engine::Quaternion turn = engine::fromEuler(0.0f, engine::toRadians(plan.turn), 0.0f);
            for (int i = 0; i < TRIED * TRIED; i++)
            {
                const std::div_t spot = std::div(i, TRIED);
                const Vector3 share = { (float)spot.rem / (TRIED - 1) - 0.5f, 0.0f, (float)spot.quot / (TRIED - 1) - 0.5f };
                const Vector3 place = plan.middle + rotate(multiply(share, plan.size), turn);
                const Ground* pUnder = Ground::findUnder(grounds, place);
                lowest = pUnder != nullptr ? std::min(lowest, pUnder->getHeight(place)) : lowest;
            }
            const float deeper = std::min(bottom - lowest, 50.0f);
            plan.size.y += deeper;
            plan.middle.y -= deeper * 0.5f;
        }
        return edits.make(std::string("Add ") + getName(plan.kind), {}, [&plan](objects::World& world)
        {
            GameObject& block = world.add(getName(plan.kind));
            block.setPosition(plan.middle);
            block.setAngles({ 0.0f, plan.turn, 0.0f });
            block.setScale(plan.size);
            objects::Shape& shape = block.add<objects::Shape>();
            shape.form = plan.kind == Kind::RAMP ? objects::Shape::Form::RAMP : plan.kind == Kind::STAIRS ? objects::Shape::Form::STAIRS : plan.kind == Kind::PILLAR ? objects::Shape::Form::CYLINDER : objects::Shape::Form::BOX;
            shape.color = GREY;
            objects::Body& body = block.add<objects::Body>();
            body.kind = objects::Body::Kind::STILL;
            body.form = plan.kind == Kind::RAMP ? objects::Body::Form::RAMP : plan.kind == Kind::STAIRS ? objects::Body::Form::STAIRS : plan.kind == Kind::PILLAR ? objects::Body::Form::CYLINDER : objects::Body::Form::BOX;
            CORE_ASSERT(block.getComponents().size() == 2);
            return std::vector<GameObject*>{ &block };
        });
    }

    Edits::Outcome WorldPainter::addPlayer(Edits& edits, Vector3 at)
    {
        using Form = objects::Shape::Form;
        struct Piece
        {
            const char* pName = "";
            Vector3 place{};
            Vector3 size{};
            Form form = Form::BALL;
            engine::Color color{};
        };
        static constexpr std::array<Piece, 3> PIECES = { { { "Body", { 0.0f, 0.62f, 0.0f }, { 0.5f, 1.24f, 0.3f }, Form::CYLINDER, { 88, 132, 178, 255 } }, { "Head", { 0.0f, 1.5f, 0.0f }, { 0.46f, 0.5f, 0.46f }, Form::BALL, { 214, 176, 140, 255 } }, { "Nose", { 0.0f, 1.5f, -0.25f }, { 0.12f, 0.12f, 0.12f }, Form::BALL, { 240, 240, 240, 255 } } } };
        constexpr float HIGH = 500.0f;
        CORE_ASSERT(std::isfinite(at.x + at.y + at.z));
        if (edits.getWorld() == nullptr)
        {
            return Edits::Outcome::failure("there's no scene open");
        }
        const std::vector<objects::World::Met> below = edits.getWorld()->castRay({ at + Vector3{ 0.0f, HIGH, 0.0f }, { 0.0f, -1.0f, 0.0f } });
        const auto it = std::min_element(below.begin(), below.end(), [](const objects::World::Met& one, const objects::World::Met& other) { return one.hit.distance < other.hit.distance; });
        at.y = it != below.end() ? it->hit.point.y : at.y;
        return edits.make("Add a Player", {}, [at](objects::World& world)
        {
            GameObject& player = world.add("Player");
            player.setPosition(at);
            objects::Character& character = player.add<objects::Character>();
            character.radius = 0.3f;
            player.add<objects::Walker>().view = objects::Walker::View::BEHIND;
            for (const Piece& piece : PIECES)
            {
                GameObject& part = world.add(piece.pName, &player);
                part.setPosition(piece.place);
                part.setScale(piece.size);
                objects::Shape& shape = part.add<objects::Shape>();
                shape.form = piece.form;
                shape.color = piece.color;
            }
            std::vector<GameObject*> all = { &player };
            if (world.findComponent<objects::Camera>() == nullptr)
            {
                GameObject& camera = world.add("Camera");
                camera.add<objects::Camera>();
                all.insert(all.begin(), &camera);
            }
            CORE_ASSERT(player.getChildren().size() == PIECES.size());
            return all;
        });
    }

    Edits::Outcome WorldPainter::keepGround(Edits& edits, Ground& ground, const std::string& name, const PaintedGround& painted)
    {
        const Id id = ground.getObject().getId();
        if (painted == ground.getPainted())
        {
            edits.getWorld()->noteChange();
            return false;
        }
        CORE_ASSERT(edits.find(id) != nullptr);
        CORE_ASSERT(painted.getAcross() == ground.getPainted().getAcross());
        return edits.changeParts(name, Ground::TYPE, { { .object = id, .component = ground.getId(), .values = wrap("painted", painted.write()) } });
    }

    Edits::Outcome WorldPainter::keepPlants(Edits& edits, PlantKind kind, const std::string& name, PaintedSpots spots)
    {
        const Plants* pPlants = findPlants(edits, kind);
        if (pPlants != nullptr && spots == pPlants->getSpots())
        {
            edits.getWorld()->noteChange();
            return false;
        }
        if (pPlants != nullptr)
        {
            return edits.changeParts(name, Plants::TYPE, { { .object = pPlants->getObject().getId(), .component = pPlants->getId(), .values = wrap("spots", spots.write()) } });
        }
        Ground* pGround = findGround(edits);
        GameObject& added = edits.getWorld()->add(getName(kind), pGround != nullptr ? &pGround->getObject() : nullptr);
        Plants& plants = added.add<Plants>();
        plants.kind = kind;
        plants.setSpots(std::move(spots));
        edits.noteMade(name, { added.getId() }, false);
        CORE_ASSERT(findPlants(edits, kind) == &plants);
        return true;
    }

    Edits::Outcome WorldPainter::keepClouds(Edits& edits, const std::string& name, const core::Data& values)
    {
        const Clouds* pClouds = edits.getWorld() != nullptr ? edits.getWorld()->findComponent<Clouds>() : nullptr;
        CORE_ASSERT(values.isGroup());
        if (edits.getWorld() == nullptr)
        {
            return Edits::Outcome::failure("there's no scene open");
        }
        if (pClouds != nullptr && edits.find(pClouds->getObject().getId()) != nullptr)
        {
            return edits.changeParts(name, Clouds::TYPE, { { .object = pClouds->getObject().getId(), .component = pClouds->getId(), .values = values } });
        }
        GameObject& added = edits.getWorld()->add("Clouds");
        setValues(added.add<Clouds>(), values);
        edits.noteMade(name, { added.getId() }, false);
        return true;
    }
}
