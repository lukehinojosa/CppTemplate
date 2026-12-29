#include "objects/Water.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <core/Assert.h>
#include <engine/Lighting.h>
#include <engine/Tools.h>

#include "WaterBed.h"
#include "WaterSand.h"
#include "objects/Ground.h"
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
    }

    Water::Water() = default;
    Water::~Water() = default;

    void Water::visit(Properties& values)
    {
        values("size", size, { .help = "How far it flows, from one side to the other. A sea goes on past that, out to the horizon.", .unit = "m", .least = (double)SMALLEST, .most = (double)LARGEST });
        values("detail", detail, { .help = "How far apart the places it's worked out at are. There are 1024 each way at most, so it's coarser where it's wide.", .unit = "m", .least = 0.03, .most = 1.0 });
        values("sea", isSea, { .help = "Waves come in and leave by its sides, the way its object faces. Off, those are walls, for ponds and pools." });
        values("waveHeight", waveHeight, { .help = "How high its waves are, from the still water", .unit = "m", .least = 0.0, .most = 3.0, .isUsed = isSea });
        values("wavePeriod", wavePeriod, { .help = "How long it is between them", .unit = "s", .least = 1.0, .most = 30.0, .isUsed = isSea });
        values("bigWaveHeight", bigWaveHeight, { .help = "Now and then a far larger one comes in, so high", .unit = "m", .least = 0.0, .most = 5.0, .isUsed = isSea });
        values("bigWaveEvery", bigWaveEvery, { .help = "How often one does, or 0 for only when sendWave is asked for", .unit = "s", .least = 0.0, .most = 600.0, .isUsed = isSea });
        values("soaksIn", soaksIn, { .help = "Dry ground drinks it, and holes dug lower than a sea fill from beneath" });
        values("depth", depth, { .help = "How deep it is where there's no Ground under it", .unit = "m", .least = 0.05, .most = 20.0 });
        values("color", color, { .help = "Of deep water" });
        values("clearness", clearness, { .help = "How far down something is when about a third of it is left to see", .unit = "m", .least = 0.05, .most = 50.0 });
        CORE_ASSERT(values.holds("clearness"));
    }

    void Water::connect(Events& events)
    {
        CORE_ASSERT(size > 0.0f);
        events.can("sendWave", [this]() { sendWave(); }, "One large wave comes in from the sea");
        events.can<Vector3>("pour", [this](const Vector3& place) { pour(place); }, { .help = "A bucket of water onto a place in the world" });
    }

    Water* Water::findOn(const World& world, const Ground& ground)
    {
        for (const std::unique_ptr<GameObject>& pObject : world.getObjects())
        {
            CORE_ASSERT(pObject != nullptr);
            Water* pWater = pObject->get<Water>();
            if (pWater != nullptr && pWater->isInUse() && pWater->mpBed != nullptr && pWater->mpBed->getGround() == &ground)
            {
                return pWater;
            }
        }
        return nullptr;
    }

    engine::WaterSettings Water::findSettings() const
    {
        const Vector3 ahead = getObject().getForward();
        const float flat = std::hypot(ahead.x, ahead.z);
        CORE_ASSERT(std::isfinite(flat));
        engine::WaterSettings settings = { .size = size, .detail = detail, .isSea = isSea, .waveHeight = waveHeight, .wavePeriod = wavePeriod, .soaksIn = soaksIn };
        settings.way = flat > 0.01f ? Vector2{ ahead.x / flat, ahead.z / flat } : settings.way;
        return settings;
    }

    Vector2 Water::findInside(Vector3 place) const
    {
        CORE_ASSERT(std::isfinite(place.x + place.z));
        return { place.x - mPlace.x, place.z - mPlace.z };
    }

    void Water::start()
    {
        const engine::WaterSettings settings = findSettings();
        mPlace = getObject().getWorldPosition();
        mDepth = depth;
        mpBed = std::make_unique<WaterBed>();
        mpSand = std::make_unique<WaterSand>();
        const std::vector<float> ground = mpBed->make(getWorld(), settings, mPlace, depth);
        if (!mSurface.start(settings, ground) && !mIsWarned)
        {
            mIsWarned = true;
            engine::logWarning("OBJECTS: there's no room on the graphics card for \"%s\" to flow", getName().c_str());
        }
        CORE_ASSERT(mpBed != nullptr);
    }

    void Water::stop()
    {
        mSurface.clear();
        mpBed.reset();
        mpSand.reset();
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
        const bool isOther = engine::WaterSurface::countAcross(settings) != mSurface.getAcross() || size != mSurface.getSettings().size || depth != mDepth;
        isOther ? stop() : mSurface.suit(settings);
        CORE_ASSERT(isOther != isFlowing());
    }

    void Water::sendWave()
    {
        CORE_ASSERT(bigWaveHeight >= 0.0f);
        isFlowing() && isSea ? mSurface.sendWave(bigWaveHeight) : void();
        mUntilWave = bigWaveEvery;
    }

    void Water::pour(Vector3 place, float cubicMetres)
    {
        CORE_ASSERT(std::isfinite(cubicMetres));
        isFlowing() ? mSurface.pour(findInside(place), cubicMetres) : void();
    }

    float Water::getDepth(Vector3 place) const
    {
        CORE_ASSERT(std::isfinite(place.x + place.z));
        return mSurface.readAt(findInside(place)).depth;
    }

    float Water::getSurface(Vector3 place) const
    {
        const Ground* pGround = mpBed != nullptr ? mpBed->getGround() : nullptr;
        CORE_ASSERT(std::isfinite(place.x + place.z));
        const float floor = pGround != nullptr ? pGround->getHeight(place) : getObject().getWorldPosition().y - depth;
        return floor + getDepth(place);
    }

    Vector2 Water::getFlow(Vector3 place) const
    {
        CORE_ASSERT(std::isfinite(place.x + place.z));
        return mSurface.readAt(findInside(place)).flow;
    }

    void Water::onFixedUpdate(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        const Ground* pGround = isFlowing() ? mpBed->getGround() : nullptr;
        engine::LooseSand* pSand = pGround != nullptr ? pGround->getSand() : nullptr;
        if (pSand != nullptr)
        {
            const Vector3 from = mPlace - pGround->getObject().getWorldPosition();
            mpSand->step(mSurface, *pSand, { from.x, from.z }, dt);
        }
    }

    void Water::onUpdate(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        mPassed += dt;
    }

    void Water::flow()
    {
        CORE_ASSERT(engine::isWindowOpen());
        const float passed = std::exchange(mPassed, 0.0f);
        if (!engine::WaterSurface::isPossible() || mIsWarned || !getWorld().isPlaying() || (isFlowing() && passed <= 0.0f))
        {
            return;
        }
        if (isFlowing() && distance(getObject().getWorldPosition(), mPlace) > 0.0f)
        {
            stop(); // Which is another place to flow over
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
        mpBed->follow(getWorld(), mSurface, passed);
        mSurface.update(passed);
        CORE_ASSERT(mPassed <= 0.0f);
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
        mpBed->forget();
        mpSand->clear();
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

    void Water::wet(engine::PaintedSurfaces::Sand& sand, const Ground& ground, Vector3 eye)
    {
        const engine::LooseSand* pSand = ground.getSand();
        const Vector3 from = mPlace - ground.getObject().getWorldPosition();
        CORE_ASSERT(std::isfinite(eye.x + eye.z));
        if (!isFlowing())
        {
            return;
        }
        mWetSand.follow(sand, mSurface, { from.x, from.z }, pSand != nullptr ? pSand->getCell() : 1.0f / (float)engine::LooseSand::TILE, eye);
        mWetSand.isReady() ? mWetSand.addTo(sand) : void();
    }

    void Water::onDrawSoon(const Showing& showing)
    {
        CORE_ASSERT(!showing.lighting.isCasting());
        flow(); // Here rather than in onUpdate(), as it's part of drawing for the graphics card
        mIsReady = isFlowing() && mSheet.prepare(mSurface);
    }

    void Water::onDrawOver(const Drawing& drawing)
    {
        if (drawing.pView == nullptr || drawing.isOutline || drawing.lighting.isShowingPart())
        {
            return;
        }
        const engine::WaterSheet::Look look = { .middle = getObject().getWorldPosition(), .color = color, .clearness = clearness };
        if (mIsReady && isFlowing())
        {
            mSheet.draw(*drawing.pView, mSurface, look, drawing.lighting, drawing.pSeen);
            return;
        }
        mSheet.drawFlat(*drawing.pView, size, isSea, look, drawing.lighting);
        CORE_ASSERT(size > 0.0f);
    }

    bool Water::findBox(engine::Box& box)
    {
        constexpr float THICK = 0.02f;
        const Vector3 scale = getObject().getWorldScale();
        const auto divide = [](float by) { return std::abs(by) > 0.0001f ? 0.5f / std::abs(by) : 0.5f; };
        box.highest = { size * divide(scale.x), THICK * divide(scale.y), size * divide(scale.z) };
        box.lowest = { -box.highest.x, -box.highest.y, -box.highest.z };
        CORE_ASSERT(box.highest.x > 0.0f);
        return true;
    }
}
