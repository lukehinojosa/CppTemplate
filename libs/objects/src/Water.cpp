#include "objects/Water.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <utility>

#include <core/Assert.h>
#include <engine/FrameCosts.h>
#include <engine/Lighting.h>
#include <engine/Tools.h>
#include <engine/Wind.h>

#include "WaterBed.h"
#include "WaterCascade.h"
#include "WaterRiver.h"
#include "WaterSand.h"
#include "WaterSoil.h"
#include "WaterSounds.h"
#include "WaterStir.h"
#include "WaterThings.h"
#include "objects/Character.h"
#include "objects/Cue.h"
#include "objects/Ground.h"
#include "objects/Path.h"
#include "objects/Spring.h"
#include "objects/UsualEvents.h"
#include "objects/World.h"

namespace objects
{
    using engine::Vector2;
    using engine::Vector3;

    namespace
    {
        constexpr float KEEP_EVERY = 0.5f; // Seconds
        constexpr std::size_t MOST_KEPT = (std::size_t)192 * 1024 * 1024; // Bytes
        constexpr float FIRST_WAVE = 0.3f; // Of the time between two of them
        constexpr float SOAK_EVERY = 0.1f; // Seconds
        constexpr float WIDEST_SOAKED = 12.0f; // Metres. Larger things have water at many heights along them.
        constexpr float WETS = 0.02f; // Metres deep, as less is only a film

        constexpr float SPLASHES_FROM = 1.0f; // Metres a second
        constexpr float DROPS_A_METRE = 2400.0f; // For each square metre of its sides that goes through
        constexpr float SPLASH_FOAMS = 0.6f;

        // Around a box that's somewhere else and turned
        engine::Box place(const engine::Box& box, const engine::Matrix& place)
        {
            constexpr float FAR = 1e9f;
            engine::Box placed = { { FAR, FAR, FAR }, { -FAR, -FAR, -FAR } };
            for (int i = 0; i < 8; i++)
            {
                const Vector3 corner = { (i & 1) != 0 ? box.highest.x : box.lowest.x, (i & 2) != 0 ? box.highest.y : box.lowest.y, (i & 4) != 0 ? box.highest.z : box.lowest.z };
                const Vector3 at = transform(corner, place);
                placed.lowest = { std::min(placed.lowest.x, at.x), std::min(placed.lowest.y, at.y), std::min(placed.lowest.z, at.z) };
                placed.highest = { std::max(placed.highest.x, at.x), std::max(placed.highest.y, at.y), std::max(placed.highest.z, at.z) };
            }
            CORE_ASSERT(placed.lowest.x <= placed.highest.x);
            return placed;
        }

        [[nodiscard]] bool isHidden(const Drawing& drawing, const Component& component)
        {
            return drawing.pLeftOut != nullptr && std::invoke(*drawing.pLeftOut, component.getObject());
        }
    }

    Water::Water() : mpRiver(std::make_unique<WaterRiver>()), mpCascade(std::make_unique<WaterCascade>()), mpSounds(std::make_unique<WaterSounds>()), mpThings(std::make_unique<WaterThings>()) {}
    Water::~Water() = default;

    void Water::visit(Properties& values)
    {
        const bool isRiver = hasObject() && getObject().get<Path>() != nullptr;
        values("size", size, { .help = "How far it flows, from one side to the other. A sea goes on past that, out to the horizon.", .unit = "m", .least = (double)SMALLEST, .most = (double)LARGEST, .isUsed = !isRiver });
        values("flow", flow, { .help = "How much comes down a river, which is Water on the same object as a Path: 0.1 is a brook, 1 a stream and 10 a small river", .unit = "m3/s", .least = 0.0, .most = 200.0, .isUsed = isRiver });
        values("detail", detail, { .help = "How far apart the places it's worked out at are. There are 1024 each way at most, so it's coarser where it's wide.", .unit = "m", .least = 0.03, .most = 1.0 });
        values("sea", isSea, { .help = "Waves come in and leave by its sides, the way its object faces. Off, those are walls, for ponds and pools.", .isUsed = !isRiver });
        values("waveHeight", waveHeight, { .help = "How high its waves are, from the still water. They get no higher than about half of how deep the sea is where they come in", .unit = "m", .least = 0.0, .most = 3.0, .isUsed = isSea });
        values("wavePeriod", wavePeriod, { .help = "How long it is between them", .unit = "s", .least = 1.0, .most = 30.0, .isUsed = isSea });
        values("bigWaveHeight", bigWaveHeight, { .help = "Now and then a far larger one comes in, so high", .unit = "m", .least = 0.0, .most = 5.0, .isUsed = isSea });
        values("bigWaveEvery", bigWaveEvery, { .help = "How often one does, or 0 for only when sendWave is asked for", .unit = "s", .least = 0.0, .most = 600.0, .isUsed = isSea });
        values("staysFull", staysFull, { .help = "It keeps its level whatever runs in or out, as a sea always does. Off, there's only as much as comes in, so it rises, runs over and can run dry.", .isUsed = !isRiver && !isSea });
        values("startsFull", startsFull, { .help = "How much of its hollow is full at first: 1 up to its object, and 0 for an empty one that other water runs into", .least = 0.0, .most = 1.0, .isUsed = !isRiver && !isSea && !staysFull });
        values("soaksIn", soaksIn, { .help = "Ground that it comes over drinks it, unless that began under water. How fast is up to the Ground: none for rock, and most for sand. Holes dug lower than a sea fill from beneath." });
        values("fastSoaksLess", fastSoaksLess, { .help = "How much less of it soaks in where it's fast: 0 for the same as anywhere, and 1 for next to none", .least = 0.0, .most = 1.0, .isUsed = soaksIn });
        values("depth", depth, { .help = "How deep it is where there's no Ground under it", .unit = "m", .least = 0.05, .most = 20.0 });
        values("color", color, { .help = "Of deep water" });
        values("clearness", clearness, { .help = "How far down something is when about a third of it is left to see", .unit = "m", .least = 0.05, .most = 50.0 });
        values("ripples", ripples, { .help = "How steep its small waves are in a light breeze, which light under it plays by. Wind makes them steeper, and none leaves it smooth.", .least = 0.0, .most = 3.0 });
        values("foam", foam, { .help = "How readily it foams and sprays, where waves break and things fall into it, or 0 for never", .least = 0.0, .most = 4.0 });
        values("loudness", loudness, { .help = "How loud its waves are, and splashes and steps in it, or 0 for none. All are made up as they happen, so there are no files.", .least = 0.0, .most = 4.0 });
        CORE_ASSERT(values.holds("clearness"));
    }

    void Water::load(const core::Data& data)
    {
        Component::load(data);
        // Scenes from before that could be chosen had water that always kept its level
        staysFull = staysFull || (data.has("size") && data.has("loudness") && !data.has("staysFull"));
        CORE_ASSERT(size > 0.0f);
    }

    bool Water::isCounted() const
    {
        CORE_ASSERT(mpRiver != nullptr);
        return !isSea && !staysFull && !mpRiver->isRunning() && !mpRiver->isDry();
    }

    void Water::connect(Events& events)
    {
        CORE_ASSERT(size > 0.0f);
        events.can("sendWave", [this]() { sendWave(); }, "One large wave comes in from the sea");
        events.can<Vector3>("pour", [this](const Vector3& place) { pour(place); }, { .help = "A bucket of water onto a place in the world" });
        events.can<Vector3>("splash", [this](const Vector3& place) { splash(place); }, { .help = "Drops and foam, as if something hit it at a place in the world" });
        events.on<EnteredWater>([this](const EnteredWater& entered, const GameObject* pFrom) { pFrom != nullptr ? mpSounds->enter(*this, *pFrom, entered.speed) : void(); });
        events.on<Reached>([this](const Reached& reached, const GameObject* pFrom) { pFrom != nullptr ? hearStep(reached.mark, *pFrom) : void(); });
    }

    void Water::hearStep(const std::string& mark, const GameObject& object)
    {
        constexpr Vector3 HAND = { 0.32f, 0.0f, 0.55f }; // Metres to the side, and ahead
        const bool isStroke = isSameName(mark, "stroke");
        if (!isStroke && !isSameName(mark, "footstep"))
        {
            return;
        }
        mpSounds->step(*this, object);
        const Character* pCharacter = object.get<Character>();
        if (!isStroke || pCharacter == nullptr || pCharacter->isUnder())
        {
            return;
        }
        Vector3 speed = pCharacter->getVelocity();
        speed.y = 0.0f;
        const float fast = length(speed);
        CORE_ASSERT(std::isfinite(fast));
        if (fast > 0.1f && getDepth(object.getWorldPosition()) > 0.0f)
        {
            const Vector3 ahead = speed / fast;
            const Vector3 side = Vector3{ -ahead.z, 0.0f, ahead.x } * (mIsRight ? HAND.x : -HAND.x);
            Vector3 place = object.getWorldPosition() + ahead * HAND.z + side;
            place.y += pCharacter->getWaterOverFeet();
            throwUp(place, 0.15f, speed * 0.4f - Vector3{ 0.0f, 3.0f, 0.0f });
            mIsRight = !mIsRight;
        }
    }

    std::vector<Water*> Water::listOn(const World& world, const Ground& ground)
    {
        std::vector<Water*> all;
        for (const std::unique_ptr<GameObject>& pObject : world.getObjects())
        {
            CORE_ASSERT(pObject != nullptr);
            Water* pWater = pObject->get<Water>();
            if (pWater != nullptr && pWater->isInUse() && pWater->mpBed != nullptr && pWater->mpBed->getGround() == &ground)
            {
                all.push_back(pWater);
            }
        }
        return all;
    }

    const Water* Water::findOver(const World& world, Vector3 place)
    {
        CORE_ASSERT(std::isfinite(place.x + place.y + place.z));
        for (const std::unique_ptr<GameObject>& pObject : world.getObjects())
        {
            CORE_ASSERT(pObject != nullptr);
            const Water* pWater = pObject->get<Water>();
            if (pWater != nullptr && pWater->isInUse())
            {
                const Spot spot = pWater->look(place);
                if (spot.depth > 0.0f && place.y < spot.surface)
                {
                    return pWater;
                }
            }
        }
        return nullptr;
    }

    Water* Water::findById(const World& world, Id id)
    {
        CORE_ASSERT(!id.isNone());
        for (const std::unique_ptr<GameObject>& pObject : world.getObjects())
        {
            Water* pWater = pObject->get<Water>();
            if (pWater != nullptr && pWater->getId() == id)
            {
                return pWater;
            }
        }
        return nullptr;
    }

    std::vector<const Water*> Water::listInflows() const
    {
        std::vector<const Water*> all;
        for (const std::unique_ptr<GameObject>& pObject : getWorld().getObjects())
        {
            CORE_ASSERT(pObject != nullptr);
            const Water* pWater = pObject->get<Water>();
            if (pWater != nullptr && pWater != this && pWater->isInUse() && pWater->mpRiver->isRunning() && pWater->mpRiver->getInto() == getId())
            {
                all.push_back(pWater);
            }
        }
        return all;
    }

    std::vector<const Water*> Water::listFalls() const
    {
        std::vector<const Water*> all;
        for (const std::unique_ptr<GameObject>& pObject : getWorld().getObjects())
        {
            const Water* pWater = pObject->get<Water>();
            if (pWater != nullptr && pWater != this && pWater->isInUse() && pWater->mpRiver->isFalling() && pWater->mpRiver->getFall().onto == getId())
            {
                all.push_back(pWater);
            }
        }
        CORE_ASSERT(all.size() <= getWorld().getObjects().size());
        return all;
    }

    Vector3 Water::findMiddle() const
    {
        CORE_ASSERT(mpRiver != nullptr);
        return mpRiver->isRunning() ? mpRiver->getMiddle() : getObject().getWorldPosition();
    }

    float Water::findSize() const
    {
        CORE_ASSERT(mpRiver != nullptr);
        return mpRiver->isRunning() ? mpRiver->getSize() : size;
    }

    bool Water::findStill(Vector3 place, float& level) const
    {
        const Vector3 middle = findMiddle();
        CORE_ASSERT(std::isfinite(place.x + place.z));
        if (mpRiver->isRunning() || mpRiver->isDry())
        {
            const WaterRiver::Still still = mpRiver->look(place);
            level = still.level;
            return still.isIn;
        }
        level = middle.y;
        return std::max(std::abs(place.x - middle.x), std::abs(place.z - middle.z)) < size * 0.5f;
    }

    bool Water::owns(Vector3 place) const
    {
        CORE_ASSERT(std::isfinite(place.x + place.z));
        const Ground* pGround = mpRiver->getGround();
        if (pGround != nullptr)
        {
            return mpRiver->owns({ place.x, pGround->getHeight(place), place.z });
        }
        const std::vector<const Water*> inflows = listInflows();
        return std::none_of(inflows.begin(), inflows.end(), [place](const Water* pInflow) { return pInflow->mpRiver->look(place).isIn; });
    }

    void Water::followRiver()
    {
        const bool wasRunning = mpRiver->isRunning();
        if (mpRiver->follow(*this) && isFlowing())
        {
            stop();
        }
        CORE_ASSERT(!isFlowing() || wasRunning == mpRiver->isRunning());
    }

    bool Water::isShownStill() const
    {
        CORE_ASSERT(mpRiver != nullptr);
        return mpRiver->isRunning() || isCounted() || !listInflows().empty(); // Which begins only in its own hollow
    }

    void Water::meetOther(float passed)
    {
        Water* pInto = mpRiver->findInto(getWorld());
        CORE_ASSERT(isFlowing() && passed >= 0.0f);
        const Vector3 mouth = mpRiver->isRunning() ? mpRiver->getMouth() : findMiddle();
        if (pInto == nullptr)
        {
            return;
        }
        const Spot there = pInto->look(mouth);
        mSurface.setMouth(mpRiver->makeMouth(there.depth > 0.0f ? there.surface : mouth.y));
        // One that keeps its level has no use for more
        const bool isTaken = pInto->isFlowing() && (pInto->mpRiver->isRunning() || pInto->isCounted());
        const bool isRunning = look(mouth - Vector3{ mpRiver->makeMouth(0.0f).way.x, 0.0f, mpRiver->makeMouth(0.0f).way.y } * mpRiver->makeMouth(0.0f).radius).depth > 0.0f;
        isTaken && isRunning && passed > 0.0f ? pInto->mSurface.pour(pInto->findInside(mouth), std::min(flow, 200.0f) * passed) : void();
    }

    std::vector<engine::WaterSurface::Spring> Water::listSprings() const
    {
        std::vector<engine::WaterSurface::Spring> springs;
        mpRiver->isRunning() ? springs.push_back(mpRiver->makeSpring()) : void();
        for (const std::unique_ptr<GameObject>& pObject : getWorld().getObjects())
        {
            CORE_ASSERT(pObject != nullptr);
            const Spring* pSpring = pObject->get<Spring>();
            if (pSpring != nullptr && pSpring->isInUse() && pSpring->isRunning && pSpring->flow > 0.0f && pSpring->findWater() == this)
            {
                springs.push_back({ .place = findInside(pObject->getWorldPosition()), .radius = pSpring->radius, .flow = pSpring->drains ? -pSpring->flow : pSpring->flow });
            }
        }
        return springs;
    }

    void Water::keepLevel(float passed)
    {
        constexpr float EVERY = 0.25f; // Seconds
        constexpr float TAKES = 4.0f; // Seconds that it's back in
        constexpr float FASTEST = 0.2f; // Metres a second
        constexpr float LEAST = 0.002f; // Metres off that nobody would see
        CORE_ASSERT(isFlowing() && passed >= 0.0f);
        if (isSea || mpRiver->isRunning() || isCounted())
        {
            mSurface.even(0.0f);
            return;
        }
        mUntilLevelled -= passed;
        if (mUntilLevelled > 0.0f)
        {
            return;
        }
        mUntilLevelled = EVERY;
        const float surplus = mpSoil->findSurplus(*mpBed, mSurface);
        mSurface.even(std::abs(surplus) > LEAST ? std::clamp(-surplus / TAKES, -FASTEST, FASTEST) : 0.0f);
    }

    std::vector<engine::WaterSurface::Current> Water::listCurrents() const
    {
        const std::vector<const Water*> inflows = listInflows();
        std::vector<engine::WaterSurface::Current> currents(inflows.size());
        std::transform(inflows.begin(), inflows.end(), currents.begin(), [this](const Water* pInflow) { return pInflow->getRiver().makeCurrent(mPlace); });
        CORE_ASSERT(currents.size() == inflows.size());
        return currents;
    }

    std::vector<engine::WaterSurface::Bed> Water::listBeds() const
    {
        std::vector<engine::WaterSurface::Bed> beds;
        const std::vector<const Water*> inflows = isSea ? listInflows() : std::vector<const Water*>{};
        for (const Water* pInflow : inflows)
        {
            const std::size_t most = std::max(engine::WaterSurface::MOST_BEDS / inflows.size(), (std::size_t)1);
            const std::vector<engine::WaterSurface::Bed> its = pInflow->getRiver().listBeds(mPlace, size, most);
            beds.insert(beds.end(), its.begin(), its.end());
        }
        CORE_ASSERT(isSea || beds.empty());
        return beds;
    }

    int Water::countOnto() const
    {
        constexpr int MOST = 8;
        int count = 0;
        const Water* pNext = mpRiver->isRunning() ? mpRiver->findInto(getWorld()) : nullptr;
        while (pNext != nullptr && count < MOST) // Bounded: by that
        {
            count++;
            pNext = pNext->mpRiver->isRunning() ? pNext->mpRiver->findInto(getWorld()) : nullptr;
        }
        CORE_ASSERT(count <= MOST);
        return count;
    }

    engine::WaterSettings Water::findSettings() const
    {
        const Vector3 ahead = getObject().getForward();
        const float flat = std::hypot(ahead.x, ahead.z);
        CORE_ASSERT(std::isfinite(flat));
        engine::WaterSettings settings = { .size = size, .detail = detail, .isSea = isSea, .waveHeight = waveHeight, .wavePeriod = wavePeriod, .soaksIn = soaksIn, .keepsLevel = staysFull && !isSea, .foam = foam, .fineness = mFineness };
        if (mpRiver->isRunning())
        {
            settings.size = mpRiver->getSize();
            settings.isSea = false;
            settings.roughness = WaterRiver::ROUGHNESS;
            settings.keepsLevel = false;
            settings.highest = mpRiver->getRise() + 3.0f;
        }
        else if (isSea)
        {
            // Or squares with the top of a high wave in them would be left out as if they weren't in view
            settings.highest = std::max(settings.highest, 2.0f * (waveHeight + bigWaveHeight) + 1.0f);
        }
        settings.way = flat > 0.01f ? Vector2{ ahead.x / flat, ahead.z / flat } : settings.way;
        return settings;
    }

    float Water::findDamp(Vector3 place) const
    {
        const Vector2 at = findInside(place);
        const bool isInside = isFlowing() && std::max(std::abs(at.x), std::abs(at.y)) < findSize() * 0.5f;
        const engine::WaterSurface::Spot spot = isInside ? mSurface.readAt(at) : engine::WaterSurface::Spot{};
        CORE_ASSERT(spot.damp >= 0.0f);
        return spot.depth > 0.01f ? 1.0f : std::min(spot.damp, 1.0f);
    }

    Vector2 Water::findInside(Vector3 place) const
    {
        CORE_ASSERT(std::isfinite(place.x + place.z));
        return { place.x - mPlace.x, place.z - mPlace.z };
    }

    void Water::start()
    {
        const engine::WaterSettings settings = findSettings();
        mPlace = findMiddle();
        mDepth = depth;
        mpBed = std::make_unique<WaterBed>();
        mpSand = std::make_unique<WaterSand>();
        mpStir = std::make_unique<WaterStir>();
        const bool isRiver = mpRiver->isRunning();
        isRiver ? mpRiver->prepare(engine::WaterSurface::countAcross(settings), engine::WaterSurface::findCell(settings)) : void();
        const std::vector<float> ground = mpBed->make(*this, settings, mPlace);
        std::vector<engine::WaterSurface::Cell> cells = isRiver ? mpRiver->fill(ground) : std::vector<engine::WaterSurface::Cell>{};
        const WaterSoil::Pond pond = isCounted() ? WaterSoil::findPond(ground, engine::WaterSurface::countAcross(settings)) : WaterSoil::Pond{};
        cells = isCounted() ? WaterSoil::fillPond(pond, ground, startsFull) : std::move(cells);
        mpSoil = std::make_unique<WaterSoil>();
        const std::vector<engine::WaterSurface::Soil> soil = mpSoil->make(*this, *mpBed, ground, cells, pond.isIn);
        mUntilLevelled = 0.0f;
        if (mSurface.start(settings, ground, cells, soil))
        {
            isRiver ? mSurface.setMouth(mpRiver->makeMouth(mPlace.y)) : void();
        }
        else if (!mIsWarned)
        {
            mIsWarned = true;
            engine::logWarning("OBJECTS: there's no room on the graphics card for \"%s\" to flow", getName().c_str());
        }
        CORE_ASSERT(mpBed != nullptr);
    }

    void Water::stop()
    {
        mSurface.clear();
        mDrops.clear();
        mpBed.reset();
        mpSand.reset();
        mpSoil.reset();
        mpStir.reset();
        mpCascade->clear();
        mpSounds->stop();
        mpThings->clear();
        mMoments.clear();
        mBytes = 0;
        mMoment = 0;
        mIsReady = false;
        CORE_ASSERT(!isFlowing());
    }

    void Water::onStart()
    {
        stop();
        mUntilWave = bigWaveEvery * FIRST_WAVE;
        mPassed = 0.0f;
        mIsWarned = false;
        mpSounds->prepare(*this);
        followRiver();
        CORE_ASSERT(mUntilWave >= 0.0f);
    }

    void Water::onStop()
    {
        stop();
    }

    void Water::onChanged()
    {
        if (!isFlowing())
        {
            return;
        }
        const engine::WaterSettings settings = findSettings();
        const bool isOther = settings.fineness != mSurface.getSettings().fineness || engine::WaterSurface::countAcross(settings) != mSurface.getAcross() || settings.size != mSurface.getSettings().size || depth != mDepth || (isCounted() && !getWorld().isPlaying());
        isOther ? stop() : mSurface.suit(settings);
        CORE_ASSERT(isOther != isFlowing());
    }

    void Water::sendWave()
    {
        CORE_ASSERT(bigWaveHeight >= 0.0f);
        isFlowing() && isSea ? mSurface.sendWave(bigWaveHeight) : void();
        mUntilWave = bigWaveEvery;
    }

    void Water::pour(Vector3 place, float cubicMetres, float radius)
    {
        CORE_ASSERT(std::isfinite(cubicMetres) && radius > 0.0f);
        isFlowing() ? mSurface.pour(findInside(place), cubicMetres, radius) : void();
    }

    void Water::churn(Vector3 place, float amount, float radius)
    {
        CORE_ASSERT(amount >= 0.0f && radius > 0.0f);
        isFlowing() ? mSurface.foam(findInside(place), amount * std::min(foam, 1.0f), radius) : void();
    }

    void Water::spray(Vector3 place, float radius, Vector3 velocity, float drops)
    {
        CORE_ASSERT(radius > 0.0f && drops >= 0.0f);
        isFlowing() && foam > 0.0f ? mDrops.splash({ .place = place - mPlace, .radius = radius, .speed = velocity, .drops = drops }) : void();
    }

    void Water::splash(Vector3 place, float radius, Vector3 velocity)
    {
        CORE_ASSERT(radius > 0.0f);
        mpSounds->splash(*this, place, radius * 2.0f, length(velocity));
        throwUp(place, radius, velocity);
    }

    void Water::throwUp(Vector3 place, float radius, Vector3 velocity)
    {
        CORE_ASSERT(radius > 0.0f);
        const float speed = length(velocity);
        if (!isFlowing() || foam <= 0.0f)
        {
            return;
        }
        const float hard = std::clamp((speed - SPLASHES_FROM) / 3.0f, 0.0f, 1.0f);
        const float through = 6.2831853f * radius * std::min(radius * 2.0f, 1.0f);
        mDrops.splash({ .place = place - mPlace, .radius = radius, .speed = velocity, .drops = DROPS_A_METRE * through * hard * foam });
        mSurface.foam(findInside(place), std::min(hard * foam, 1.0f) * SPLASH_FOAMS, radius * 1.7f);
        CORE_ASSERT(std::isfinite(speed));
    }

    float Water::getFoam(Vector3 place) const
    {
        CORE_ASSERT(std::isfinite(place.x + place.z));
        return mSurface.readAt(findInside(place)).foam;
    }

    float Water::getDepth(Vector3 place) const
    {
        CORE_ASSERT(std::isfinite(place.x + place.z));
        return look(place).depth;
    }

    float Water::getSurface(Vector3 place) const
    {
        CORE_ASSERT(std::isfinite(place.x + place.z));
        return look(place).surface;
    }

    Water::Spot Water::look(Vector3 place) const
    {
        const Vector3 middle = findMiddle();
        const Ground* pGround = isFlowing() ? mpBed->getGround() : Ground::findUnder(Ground::listAll(getWorld()), place);
        const float floor = pGround != nullptr ? pGround->getHeight(place) : middle.y - depth;
        const bool isInside = std::max(std::abs(place.x - middle.x), std::abs(place.z - middle.z)) < findSize() * 0.5f;
        const bool isRiver = mpRiver->isRunning() || mpRiver->isDry();
        CORE_ASSERT(std::isfinite(floor));
        if (isFlowing() && isInside)
        {
            const engine::WaterSurface::Spot spot = mSurface.readAt(findInside(place));
            const bool isOther = isRiver && !mpRiver->owns({ place.x, floor, place.z });
            return isOther ? Spot{ 0.0f, floor, {} } : Spot{ spot.depth, floor + spot.depth, spot.flow };
        }
        if (isRiver || !owns(place))
        {
            const WaterRiver::Still still = isRiver ? mpRiver->look(place) : WaterRiver::Still{};
            const float deep = still.isIn ? std::max(still.level - floor, 0.0f) : 0.0f;
            return { deep, floor + deep, deep > 0.0f ? still.flow : Vector2{} };
        }
        // Flat, or the sea past where it flows
        const float level = middle.y + (isFlowing() && isSea ? mSurface.findSwell(findInside(place)) : 0.0f);
        const float deep = isInside || isSea ? std::max(level - floor, 0.0f) : 0.0f;
        return { deep, floor + deep, {} };
    }

    bool Water::lookAround(Vector3 middle, float reach, engine::WaterAround& around) const
    {
        constexpr int LOOKS = 12;
        constexpr float LEAST = 0.01f; // Metres deep
        constexpr float STEADY = 0.05f; // Against slopes made up from a few places close together
        const float away = reach + 2.5f * (isFlowing() ? mSurface.getCell() : 0.0625f);
        std::array<Vector3, LOOKS> found{}; // How high it is at each place, from the middle
        int count = 0;
        Vector3 mean{};
        Vector2 speeds{};
        CORE_ASSERT(reach >= 0.0f);
        for (int i = 0; i < LOOKS; i++)
        {
            const float angle = 6.2831853f * (float)i / (float)LOOKS;
            const Vector3 from = { std::cos(angle) * away, 0.0f, std::sin(angle) * away };
            const Spot spot = look(middle + from);
            if (spot.depth > LEAST)
            {
                found[(std::size_t)count++] = { from.x, spot.surface, from.z };
                mean += Vector3{ from.x, spot.surface, from.z };
                speeds += spot.flow;
            }
        }
        if (count == 0)
        {
            const Spot spot = look(middle);
            around = { spot.surface, {}, spot.flow };
            return spot.depth > LEAST;
        }
        mean = mean / (float)count;
        Vector3 spread = { STEADY * (float)LOOKS * away * away, 0.0f, STEADY * (float)LOOKS * away * away };
        Vector2 rises{};
        for (int i = 0; i < count; i++)
        {
            const Vector3 off = found[(std::size_t)i] - mean;
            spread += Vector3{ off.x * off.x, off.x * off.z, off.z * off.z };
            rises += Vector2{ off.x, off.z } * off.y;
        }
        const float whole = spread.x * spread.z - spread.y * spread.y;
        CORE_ASSERT(whole > 0.0f);
        around.slope = { (rises.x * spread.z - rises.y * spread.y) / whole, (rises.y * spread.x - rises.x * spread.y) / whole };
        around.level = mean.y - around.slope.x * mean.x - around.slope.y * mean.z;
        around.flow = speeds / (float)count;
        return true;
    }

    Vector2 Water::getFlow(Vector3 place) const
    {
        CORE_ASSERT(std::isfinite(place.x + place.z));
        return look(place).flow;
    }

    void Water::onFixedUpdate(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        followRiver();
        const Ground* pGround = isFlowing() ? mpBed->getGround() : nullptr;
        engine::LooseSand* pSand = pGround != nullptr ? pGround->getSand() : nullptr;
        if (pSand != nullptr)
        {
            const Vector3 from = mPlace - pGround->getObject().getWorldPosition();
            mpSand->step(mSurface, *pSand, { from.x, from.z }, dt);
        }
        mpThings->step(*this, dt);
    }

    void Water::onUpdate(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        mPassed += dt;
        soakThings(dt);
        getWorld().findComponent<Water>() == this ? mpSounds->hear(*this) : void();
    }

    void Water::splashThing(const engine::Box& box, Vector3 velocity, float share, float dt)
    {
        const Vector3 middle = (box.lowest + box.highest) * 0.5f;
        const Vector3 half = (box.highest - box.lowest) * 0.5f;
        CORE_ASSERT(half.x >= 0.0f && half.z >= 0.0f);
        const float speed = length(velocity);
        const float surface = std::max(std::abs(middle.x - mPlace.x), std::abs(middle.z - mPlace.z)) < findSize() * 0.5f ? findHighest(box) : box.lowest.y - 1.0f;
        if (!isFlowing() || foam <= 0.0f || speed < SPLASHES_FROM || surface <= box.lowest.y || surface >= box.highest.y)
        {
            return;
        }
        const float hard = std::clamp((speed - SPLASHES_FROM) / 3.0f, 0.0f, 1.0f);
        const float radius = std::max(0.45f * (half.x + half.z), 0.03f);
        const Vector3 at = { middle.x, surface, middle.z };
        mDrops.splash({ .place = at - mPlace, .radius = radius, .speed = velocity, .drops = DROPS_A_METRE * 6.2831853f * radius * speed * dt * hard * share * foam });
        share >= 1.0f ? mSurface.foam(findInside(at), std::min(hard * foam, 1.0f) * SPLASH_FOAMS, radius * 1.6f) : void();
        CORE_ASSERT(radius > 0.0f);
    }

    float Water::findHighest(const engine::Box& box) const
    {
        constexpr int SIDES = 8;
        const Vector3 middle = (box.lowest + box.highest) * 0.5f;
        const Vector3 half = (box.highest - box.lowest) * 0.5f;
        CORE_ASSERT(half.x >= 0.0f && half.z >= 0.0f);
        float highest = box.lowest.y - 1.0f;
        for (int i = 0; i <= SIDES; i++)
        {
            // In the middle too, where it may only be under it
            const float angle = 6.2831853f * (float)i / (float)SIDES;
            const float out = i < SIDES ? 1.0f : 0.0f;
            const Vector3 at = { middle.x + std::cos(angle) * half.x * out, middle.y, middle.z + std::sin(angle) * half.z * out };
            highest = getDepth(at) > WETS ? std::max(highest, getSurface(at)) : highest;
        }
        CORE_ASSERT(std::isfinite(highest));
        return highest;
    }

    void Water::soakThings(float passed)
    {
        mSinceSoaked += passed;
        if (mSinceSoaked < SOAK_EVERY || !getWorld().isPlaying())
        {
            return;
        }
        mSinceSoaked = 0.0f;
        const engine::CostPart part("What gets wet", engine::CostPart::Of::PROCESSOR);
        const Vector3 from = findMiddle();
        for (const std::unique_ptr<GameObject>& pObject : getWorld().getObjects())
        {
            engine::Box own;
            CORE_ASSERT(pObject != nullptr);
            const std::span<const std::unique_ptr<Component>> components = pObject->getComponents();
            const bool canSoak = std::any_of(components.begin(), components.end(), [](const std::unique_ptr<Component>& pComponent) { return pComponent->canSoak(); });
            if (!canSoak || !pObject->isInUse() || !pObject->findBox(own))
            {
                continue;
            }
            const engine::Box box = place(own, pObject->getPlace());
            const Vector3 wide = box.highest - box.lowest;
            const bool isInside = std::max(std::abs(box.lowest.x + wide.x * 0.5f - from.x), std::abs(box.lowest.z + wide.z * 0.5f - from.z)) < findSize() * 0.5f;
            const float height = isInside && std::max(wide.x, wide.z) < WIDEST_SOAKED ? findHighest(box) : box.lowest.y;
            for (const std::unique_ptr<Component>& pComponent : components)
            {
                height > box.lowest.y ? pComponent->onSoak(height) : void();
            }
        }
        CORE_ASSERT(size > 0.0f);
    }

    void Water::suit(engine::WaterDetail wanted, float passed)
    {
        constexpr float WAITS = 1.0f; // Seconds
        const engine::WaterDetail suits = engine::WaterSurface::isPossible() ? wanted : engine::WaterDetail::PLAIN;
        mTooFine = suits < mFineness ? mTooFine + passed : 0.0f;
        if (suits > mFineness || (suits < mFineness && (!isFlowing() || mTooFine > WAITS)))
        {
            mFineness = suits;
            mTooFine = 0.0f;
            onChanged();
        }
        CORE_ASSERT(!isFlowing() || mSurface.getSettings().fineness == mFineness);
    }

    void Water::moveOn(float passed)
    {
        CORE_ASSERT(engine::isWindowOpen());
        const bool isPlaying = getWorld().isPlaying() && !mpRiver->isDry();
        if (isFlowing() && (distance(findMiddle(), mPlace) > 0.0f || (!isPlaying && (!isShownStill() || mpBed->isOther(*this)))))
        {
            stop(); // Which is another place to flow over
        }
        if (!isPlaying && !isFlowing() && !mIsWarned && isShownStill())
        {
            start();
            return;
        }
        if (isFlowing())
        {
            mSurface.setCurrents(listCurrents());
            mSurface.setBeds(listBeds());
        }
        if (mIsWarned || !isPlaying || (isFlowing() && passed <= 0.0f))
        {
            isFlowing() ? mpSounds->update(*this, 0.0f, {}) : void();
            return;
        }
        !isFlowing() ? start() : void();
        if (!isFlowing())
        {
            return;
        }
        mUntilWave -= passed;
        if (isSea && bigWaveEvery > 0.0f && mUntilWave <= 0.0f)
        {
            sendWave();
        }
        mSinceKept += passed;
        mSurface.setSprings(listSprings());
        meetOther(passed);
        mpBed->follow(*this, mSurface, passed);
        mpSoil->follow(*this, *mpBed, mSurface);
        mpSoil->pass(*this, *mpBed, passed);
        keepLevel(passed);
        mpStir->step(*this, *mpBed, mSurface, passed);
        mSurface.update(passed);
        mSurface.getGrid() == nullptr ? mDrops.update(mSurface, foam, passed) : void(); // Those take compute shaders
        const Id onto = mpRiver->isFalling() ? mpRiver->getFall().onto : Id{};
        mpRiver->isFalling() ? mpCascade->step(*this, onto.isNone() ? nullptr : findById(getWorld(), onto), passed) : void();
        mpSounds->update(*this, passed, mpRiver->isFalling() ? mpCascade->findNoise() : engine::FallingNoise{});
        CORE_ASSERT(mSinceKept >= 0.0f);
    }

    int Water::keepNow()
    {
        static int sLast = 0; // So no two are ever the same, whichever water they're of
        if (!isFlowing() || (mMoment != 0 && mSinceKept < KEEP_EVERY))
        {
            return mMoment;
        }
        mMoment = ++sLast;
        mSinceKept = 0.0f;
        mMoments.push_back({ mMoment, mSurface.keep() });
        mBytes += mMoments.back().kept.countBytes();
        while (mBytes > MOST_KEPT && mMoments.size() > 1) // Bounded: one less each time
        {
            mBytes -= mMoments.front().kept.countBytes();
            mMoments.pop_front();
        }
        CORE_ASSERT(!mMoments.empty());
        return mMoment;
    }

    void Water::goTo(int moment)
    {
        const std::deque<Moment>::const_iterator it = std::find_if(mMoments.begin(), mMoments.end(), [moment](const Moment& kept) { return kept.number == moment; });
        if (it == mMoments.end() || !isFlowing())
        {
            return;
        }
        mSurface.putBack(it->kept);
        mDrops.clear();
        mpBed->forget();
        mpSand->clear();
        mpSoil->clear();
        mpStir->clear();
        mpThings->clear();
        mMoment = moment;
        mSinceKept = 0.0f;
        CORE_ASSERT(isFlowing());
    }

    void Water::onKeep(core::Snapshot& snapshot)
    {
        int moment = snapshot.isPuttingBack() ? 0 : keepNow();
        snapshot(moment, mUntilWave);
        CORE_ASSERT(moment >= 0);
        snapshot.isPuttingBack() ? goTo(moment) : void();
    }

    void Water::wet(engine::SandMap& map, const Ground& ground, std::span<Water* const> waters)
    {
        const engine::LooseSand* pSand = ground.getSand();
        const Vector3 middle = ground.getObject().getWorldPosition();
        std::vector<engine::SandMap::Soaking> soaking;
        CORE_ASSERT(std::isfinite(middle.x + middle.z));
        for (const Water* pWater : waters)
        {
            if (pWater->isFlowing() && pWater->mSurface.getGrid() != nullptr)
            {
                soaking.push_back({ &pWater->mSurface, { pWater->mPlace.x - middle.x, pWater->mPlace.z - middle.z } });
            }
        }
        !soaking.empty() ? map.soak(pSand, soaking) : void();
    }

    void Water::wet(engine::PaintedSurfaces::Sand& sand, const Ground& ground, Vector3 eye)
    {
        const engine::LooseSand* pSand = ground.getSand();
        const Vector3 from = mPlace - ground.getObject().getWorldPosition();
        const float apart = pSand != nullptr ? pSand->getCell() : WET_APART;
        CORE_ASSERT(std::isfinite(eye.x + eye.z));
        if (!isFlowing() || mSurface.getGrid() != nullptr)
        {
            return; // Ground's own picture has the other kind
        }
        const float away = std::max(std::abs(from.x - eye.x), std::abs(from.z - eye.z)) - findSize() * 0.5f;
        if (!engine::WetSand::reaches(away, apart))
        {
            mWetSand.forget();
            return;
        }
        mWetSand.follow(sand, mSurface, { from.x, from.z }, apart, eye);
        mWetSand.isReady() ? mWetSand.addTo(sand) : void();
    }

    engine::WaterSheet::Look Water::findLook(const engine::Wind* pWind) const
    {
        CORE_ASSERT(clearness > 0.0f && ripples >= 0.0f);
        const Vector3 middle = findMiddle();
        const float steeper = pWind != nullptr ? engine::Whitecaps::findSteepness(length(pWind->getSteady(middle.y))) : 1.0f;
        // Tops only break where the wind has a long way over the water
        return { .middle = middle, .color = color, .clearness = clearness, .ripples = ripples * steeper, .whitens = isSea && !mpRiver->isRunning() ? std::min(foam, 3.0f) : 0.0f, .onto = countOnto() };
    }

    engine::WaterEye Water::findEye(const engine::View& view) const
    {
        constexpr float BESIDE = 0.25f; // Metres
        constexpr float COMES_FROM = 0.8f; // Metres, as a steep wave is here before it's known that it is
        constexpr float CLOSE = 0.35f; // Waves are known a little late, and reach some way up a lens
        engine::WaterEye eye;
        CORE_ASSERT(std::isfinite(length(view.position)));
        if (engine::isFlat(view))
        {
            return eye;
        }
        const Spot here = look(view.position);
        const Spot left = look(view.position - Vector3{ BESIDE, 0.0f, 0.0f });
        const Spot right = look(view.position + Vector3{ BESIDE, 0.0f, 0.0f });
        const Spot back = look(view.position - Vector3{ 0.0f, 0.0f, BESIDE });
        const Spot ahead = look(view.position + Vector3{ 0.0f, 0.0f, BESIDE });
        float highest = -INFINITY;
        const auto see = [&highest](const Spot& spot) { highest = spot.depth > 0.0f ? std::max(highest, spot.surface) : highest; };
        for (const Spot& spot : { here, left, right, back, ahead })
        {
            see(spot);
        }
        for (const float aside : { -COMES_FROM, COMES_FROM })
        {
            see(look(view.position + Vector3{ aside, 0.0f, 0.0f }));
            see(look(view.position + Vector3{ 0.0f, 0.0f, aside }));
        }
        eye.level = here.surface;
        eye.rises = { (right.surface - left.surface) / (2.0f * BESIDE), (ahead.surface - back.surface) / (2.0f * BESIDE) };
        eye.isClose = view.position.y < highest + CLOSE;
        eye.isIn = here.depth > 0.0f && view.position.y < here.surface;
        eye.isHazy = mIsHazy;
        return eye;
    }

    void Water::soakEye(const Showing& showing, const engine::WaterSheet::Look& look, float passed)
    {
        engine::Lighting& lighting = showing.lighting;
        const engine::WaterEye eye = findEye(showing.whole);
        CORE_ASSERT(passed >= 0.0f);
        lighting.isEyeNearWater = lighting.isEyeNearWater || (eye.isClose && !lighting.isPlain());
        mIsHazy = lighting.isPlain() || showing.main.area.width <= 0.0f || !mSheet.canShowInside();
        if (!eye.isIn)
        {
            return;
        }
        mSheet.drift(getFlow(showing.whole.position), passed);
        const float deep = std::max(eye.level - showing.whole.position.y, 0.0f);
        const engine::Fog fog = engine::WaterInside::makeFog(engine::WaterSheet::findColors(look, lighting), deep, lighting.exposure);
        if (mIsHazy)
        {
            lighting.fog = fog;
            lighting.mist.detail = engine::MistDetail::NONE;
        }
        else
        {
            lighting.eyeFog = fog;
        }
        CORE_ASSERT(fog.visibility > 0.0f);
    }

    void Water::onDrawSoon(const Showing& showing)
    {
        CORE_ASSERT(!showing.lighting.isCasting());
        const float passed = std::exchange(mPassed, 0.0f);
        followRiver();
        const engine::Wind* pWind = showing.lighting.pWind;
        const float height = findMiddle().y;
        const Vector3 blows = pWind != nullptr ? pWind->getSteady(height) : Vector3{};
        mWind = length(blows);
        mSheet.blow(pWind, height, passed);
        suit(showing.lighting.water, passed);
        moveOn(passed); // Here rather than in onUpdate(), as it's part of drawing for the graphics card
        mIsReady = isFlowing() && mSheet.prepare(mSurface);
        const Vector2 way = mWind > 0.1f ? Vector2{ blows.x, blows.z } / mWind : findSettings().way;
        mSheet.pass(way, passed);
        if (!showing.lighting.isPlain())
        {
            const engine::WaterSheet::Look look = findLook(pWind);
            mSheet.ripple(way, look, passed, mIsReady ? &mSurface : nullptr);
            // Without shaders for it a river's level isn't known, which isn't flat
            const bool isShading = mpRiver->isRunning() ? mSheet.isLightFlowing() : !mpRiver->isDry();
            isShading ? mSheet.shade(showing.lighting.waterShade, look, findSize()) : void();
            isShading ? showing.lighting.gatherWaters() : void();
        }
        soakEye(showing, findLook(pWind), passed);
    }

    void Water::onDrawOver(const Drawing& drawing)
    {
        if (drawing.pView == nullptr || drawing.isOutline || drawing.lighting.isShowingPart())
        {
            return;
        }
        const bool isFalling = mpRiver->isFalling() && !mpRiver->getFall().onto.isNone();
        const Water* pInto = isFalling ? findById(getWorld(), mpRiver->getFall().onto) : mpRiver->isRunning() ? mpRiver->findInto(getWorld()) : nullptr;
        if (pInto != nullptr && pInto->isInUse() && !isHidden(drawing, *pInto))
        {
            return; // That one has it drawn, as it fades over that or falls in front of it
        }
        std::vector<Water*> all = { this };
        for (std::size_t i = 0; i < all.size(); i++) // Bounded: a river only runs into one other
        {
            std::vector<const Water*> inflows = all[i]->listInflows();
            const std::vector<const Water*> falls = all[i]->listFalls();
            inflows.insert(inflows.end(), falls.begin(), falls.end());
            for (const Water* pInflow : inflows)
            {
                Water* pOther = findById(getWorld(), pInflow->getId());
                const bool isDrawn = isHidden(drawing, *pInflow) || std::find(all.begin(), all.end(), pOther) != all.end();
                isDrawn ? void() : all.push_back(pOther);
            }
            // Whichever of the river and what falls from it is further off comes first
            const bool isSeen = all[i]->mpRiver->isFalling() && all[i]->mIsReady && !findEye(*drawing.pView).isIn;
            const bool isInFront = isSeen && all[i]->mpCascade->isInFront(*drawing.pView);
            isSeen && !isInFront ? all[i]->mpCascade->draw(*drawing.pView, *all[i], drawing.lighting) : void();
            all[i]->drawOne(drawing, i > 0 ? this : nullptr);
            isInFront ? all[i]->mpCascade->draw(*drawing.pView, *all[i], drawing.lighting) : void();
        }
    }

    void Water::drawOne(const Drawing& drawing, const Water* pUnder)
    {
        engine::WaterSheet::Look look = findLook(drawing.lighting.pWind);
        look.eye = findEye(*drawing.pView);
        if (pUnder != nullptr && !look.eye.isClose && pUnder->findEye(*drawing.pView).isIn)
        {
            return; // Its surface is only known from above
        }
        if (mIsReady && isFlowing())
        {
            mSheet.draw(*drawing.pView, mSurface, look, drawing.lighting, drawing.pSeen, pUnder != nullptr && pUnder->mIsReady && pUnder->isFlowing() ? &pUnder->mSheet : nullptr);
            mSurface.getGrid() != nullptr ? void() : mDrops.draw(*drawing.pView, mPlace, mSheet.getFoam(), drawing.lighting);
            return;
        }
        if (mpRiver->isRunning() || mpRiver->isDry())
        {
            return; // Which isn't flat, and there was no room for it
        }
        mSheet.drawFlat(*drawing.pView, size, isSea, look, drawing.lighting);
        CORE_ASSERT(size > 0.0f);
    }

    bool Water::findBox(engine::Box& box)
    {
        constexpr float THICK = 0.02f;
        if (mpRiver->isRunning() || mpRiver->isDry())
        {
            return false; // Its Path has one
        }
        const Vector3 scale = getObject().getWorldScale();
        const auto divide = [](float by) { return std::abs(by) > 0.0001f ? 0.5f / std::abs(by) : 0.5f; };
        box.highest = { size * divide(scale.x), THICK * divide(scale.y), size * divide(scale.z) };
        box.lowest = { -box.highest.x, -box.highest.y, -box.highest.z };
        CORE_ASSERT(box.highest.x > 0.0f);
        return true;
    }
}
