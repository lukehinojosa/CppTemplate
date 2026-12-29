#include "engine/WindNoise.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "core/Assert.h"
#include "engine/Audio.h"
#include "engine/PathGizmos.h"
#include "engine/Wind.h"

namespace engine
{
    namespace
    {
        constexpr int PLACED_RATE = 32000;
        constexpr int EAR_RATE = 44100;
        constexpr Vector3 UP = { 0.0f, 1.0f, 0.0f };
        constexpr float LOOK = 20.0f; // Metres to look for shelter
        constexpr float SHELTERED = 0.12f; // The share of the wind right behind a wall
        constexpr float HOLD_DOWN = 0.05f; // Seconds to turn down a wind too loud to play, and to let it back up
        constexpr float LET_UP = 0.5f;
        constexpr float COVERED = 0.6f; // How much a hood dulls everything else
        constexpr Octaves AIR_TAKES = { 0.0f, 0.0f, 0.0004f, 0.001f, 0.002f, 0.005f, 0.01f, 0.03f, 0.1f, 0.3f }; // Decibels a metre
        // How much of each speakers and headphones play, as the lowest would only take room from the rest
        constexpr Octaves PLAYED = { 0.1f, 0.4f, 0.8f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
        // From the three the rays give to all ten, carrying on as they slope past either end
        Octaves spreadBands(const acoustics::Bands& bands)
        {
            Octaves octaves{};
            for (std::size_t i = 0; i < OCTAVES; i++)
            {
                const float place = std::log2(getOctaveHertz(i) / acoustics::BAND_HERTZ[0]) / 2.0f; // Bands are two octaves apart
                const std::size_t low = place < 1.0f ? 0 : 1;
                const float along = place - (float)low;
                const float logged = lerp(std::log(std::max(bands[low], 1e-9f)), std::log(std::max(bands[low + 1], 1e-9f)), along);
                octaves[i] = std::min(std::exp(logged), 1.0f);
            }
            return octaves;
        }

        float addUpPlayed(const Octaves& octaves)
        {
            float total = 0.0f;
            for (std::size_t i = 0; i < OCTAVES; i++)
            {
                total += octaves[i] * PLAYED[i];
            }
            return total;
        }

        // Above this samples are eased down rather than cut off
        float limit(float value)
        {
            constexpr float LOUDEST = 0.8f;
            constexpr float ROOM = 1.0f - LOUDEST;
            const float size = std::abs(value);
            return size <= LOUDEST ? value : std::copysign(LOUDEST + ROOM * std::tanh((size - LOUDEST) / ROOM), value);
        }

        Octaves crossAir(const Octaves& octaves, float metres)
        {
            Octaves left{};
            CORE_ASSERT(metres >= 0.0f);
            for (std::size_t i = 0; i < OCTAVES; i++)
            {
                left[i] = octaves[i] * std::pow(10.0f, -AIR_TAKES[i] * metres * 0.1f);
            }
            return left;
        }

        Octaves scale(const Octaves& octaves, float by)
        {
            Octaves scaled{};
            std::transform(octaves.begin(), octaves.end(), scaled.begin(), [by](float each) { return each * by; });
            return scaled;
        }

        void addTo(Octaves& total, const Octaves& more)
        {
            for (std::size_t i = 0; i < OCTAVES; i++)
            {
                total[i] += more[i];
            }
        }

        // Places the loudest notes first
        void keepTone(std::array<AirTone, NoiseShape::TONES>& tones, const AirTone& tone)
        {
            std::array<AirTone, NoiseShape::TONES>::iterator it = std::min_element(tones.begin(), tones.end(),
                                                                                    [](const AirTone& a, const AirTone& b) { return a.pascals < b.pascals; });
            if (tone.pascals > it->pascals)
            {
                *it = tone;
            }
        }
    }

    WindThing makeLeafyTree(Vector3 foot, float height)
    {
        CORE_ASSERT(height > 0.0f);
        const float scale = height * height / 144.0f; // Measured on trees 12 metres tall
        WindThing thing;
        thing.place = foot + UP * (height * 0.65f);
        thing.reach = height * 0.3f;
        thing.strands[0] = { 0.004f, 900.0f * scale, 0.9f }; // Twigs
        thing.strands[1] = { 0.025f, 90.0f * scale, 0.8f }; // Branches
        thing.leaves = { 170.0f * scale, 0.06f };
        thing.shelter = 0.7f;
        thing.slows = 0.5f;
        thing.unevenness = 0.55f;
        CORE_ASSERT(thing.reach > 0.0f);
        return thing;
    }

    WindThing makeNeedleTree(Vector3 foot, float height)
    {
        CORE_ASSERT(height > 0.0f);
        const float scale = height * height / 144.0f;
        WindThing thing;
        thing.place = foot + UP * (height * 0.6f);
        thing.reach = height * 0.25f;
        thing.strands[0] = { 0.0012f, 7000.0f * scale, 0.6f }; // Needles
        thing.strands[1] = { 0.006f, 300.0f * scale, 0.8f };
        thing.strands[2] = { 0.03f, 60.0f * scale, 0.8f };
        thing.shelter = 0.7f;
        thing.slows = 0.5f;
        thing.unevenness = 0.4f;
        CORE_ASSERT(thing.reach > 0.0f);
        return thing;
    }

    WindThing makeReeds(Vector3 middle, float radius, float height)
    {
        CORE_ASSERT(radius > 0.0f && height > 0.0f);
        const float area = std::numbers::pi_v<float> * radius * radius;
        WindThing thing;
        thing.place = middle + UP * (height * 0.6f);
        thing.reach = radius;
        thing.strands[0] = { 0.006f, area * 200.0f * height, 0.5f }; // Stems
        thing.leaves = { area * 1.5f, 0.12f };
        thing.shelter = 0.55f;
        thing.unevenness = 0.5f;
        return thing;
    }

    WindThing makeGrass(Vector3 middle, float radius)
    {
        CORE_ASSERT(radius > 0.0f);
        const float area = std::numbers::pi_v<float> * radius * radius;
        WindThing thing;
        thing.place = middle + UP * 0.2f;
        thing.reach = radius;
        thing.strands[0] = { 0.003f, area * 300.0f, 0.7f }; // Blades
        thing.leaves = { area * 0.3f, 0.02f };
        thing.shelter = 0.35f;
        thing.unevenness = 0.5f;
        return thing;
    }

    WindThing makeWire(Vector3 from, Vector3 to, float thickness)
    {
        const float length = distance(from, to);
        CORE_ASSERT(thickness > 0.0f);
        WindThing thing;
        thing.place = (from + to) * 0.5f;
        thing.reach = std::max(length * 0.5f, 0.5f);
        thing.wire = { thickness, length, length > 0.0f ? (to - from) / length : Vector3{ 1.0f, 0.0f, 0.0f } };
        thing.unevenness = 0.25f;
        CORE_ASSERT(std::isfinite(thing.wire.along.x));
        return thing;
    }

    WindThing makeGap(Vector3 place, Vector3 facing, float width, float height, float pipe)
    {
        CORE_ASSERT(width > 0.0f && height > 0.0f && pipe >= 0.0f);
        WindThing thing;
        thing.place = place;
        thing.reach = std::max(height * 0.5f, 0.3f);
        thing.gap = { width, height, 0.03f, pipe };
        thing.facing = length(facing) > 0.0f ? normalize(facing) : Vector3{ 1.0f, 0.0f, 0.0f };
        thing.unevenness = 0.3f;
        return thing;
    }

    void WindNoise::attach(SoundField& field)
    {
        mpField = &field;
        for (std::size_t i = 0; i < mPlaced.size(); i++)
        {
            Placed& placed = mPlaced[i];
            placed.pMaker = std::make_shared<NoiseMaker>((std::uint32_t)(100 + i));
            placed.pUntold = std::make_shared<std::atomic<unsigned int>>(0u);
            const auto fill = [pMaker = placed.pMaker, pUntold = placed.pUntold](float* pOut, unsigned int frames)
            {
                pUntold->fetch_add(frames, std::memory_order_relaxed) > (unsigned int)PLACED_RATE / 2u ? pMaker->set({}) : void();
                pMaker->fill(pOut, frames, PLACED_RATE);
            };
            placed.pLive = std::make_shared<LiveSamples>(fill, PLACED_RATE);
            placed.cell = -1;
        }
        CORE_ASSERT(mPlaced.back().pLive != nullptr);
    }

    bool WindNoise::start(AudioManager& audio)
    {
        CORE_ASSERT(!mEarSound.isPlaying());
        mpAudio = &audio;
        attach(audio.getField());
        constexpr int FRAMES = 1024;
        constexpr int BOTH_EARS = 2;
        const auto fill = [this](float* pOut, unsigned int frames)
        {
            if (mUntold.fetch_add(frames, std::memory_order_relaxed) > (unsigned int)EAR_RATE / 2u)
            {
                std::for_each(mEars.begin(), mEars.end(), [](NoiseMaker& ear) { ear.set({}); });
            }
            fillEars(pOut, frames);
        };
        const bool isPlaying = mEarSound.start(fill, EAR_RATE, FRAMES, BOTH_EARS);
        if (!isPlaying)
        {
            mpAudio = nullptr;
            mpField = nullptr;
        }
        CORE_ASSERT(isPlaying == mEarSound.isPlaying());
        return isPlaying;
    }

    void WindNoise::stop()
    {
        if (mpField != nullptr)
        {
            for (Placed& placed : mPlaced)
            {
                mpField->stop(placed.handle);
                placed.handle = {};
                placed.cell = -1;
            }
        }
        mEarSound.stop();
        mpAudio = nullptr;
        mpField = nullptr;
        CORE_ASSERT(!mEarSound.isPlaying());
    }

    void WindNoise::fillEars(float* pOut, unsigned int frames)
    {
        if (!CORE_ASSERT(pOut != nullptr) || !CORE_ASSERT(frames < 1000000u))
        {
            return;
        }
        mEars[0].fill(pOut, frames, EAR_RATE, 2);
        mEars[1].fill(pOut + 1, frames, EAR_RATE, 2);
        std::transform(pOut, pOut + (std::size_t)frames * 2, pOut, limit);
    }

    std::size_t WindNoise::add(const WindThing& thing)
    {
        CORE_ASSERT(thing.reach > 0.0f && thing.shelter >= 0.0f);
        CORE_ASSERT(std::isfinite(thing.place.x + thing.place.y + thing.place.z));
        mThings.push_back({ thing });
        addToCell(mThings.size() - 1);
        return mThings.size() - 1;
    }

    std::size_t WindNoise::findRegion(Vector3 place)
    {
        const auto key = [](Vector3 at) { return Vector3{ std::floor(at.x / REGION), 0.0f, std::floor(at.z / REGION) }; };
        for (std::size_t i = 0; i < mRegions.size(); i++)
        {
            if (distance(key(mRegions[i].anchor), key(place)) < 0.5f)
            {
                return i;
            }
        }
        mRegions.emplace_back();
        mRegions.back().anchor = place;
        CORE_ASSERT(!mRegions.empty());
        return mRegions.size() - 1;
    }

    void WindNoise::addToCell(std::size_t number)
    {
        Thing& thing = mThings[number];
        const Vector3 place = thing.thing.place;
        const auto key = [](Vector3 at) { return Vector3{ std::floor(at.x / CELL), std::floor(at.y / CELL), std::floor(at.z / CELL) }; };
        const std::size_t regionNumber = findRegion(place);
        Region& region = mRegions[regionNumber];
        const std::vector<std::size_t>::iterator it = std::find_if(region.cells.begin(), region.cells.end(), [this, key, place](std::size_t each)
                                                                   { return distance(key(mCells[each].middle), key(place)) < 0.5f && distance(mCells[each].middle, place) <= CELL; });
        const std::size_t index = it != region.cells.end() ? *it : mCells.size();
        if (index == mCells.size())
        {
            mCells.emplace_back();
            mCells.back().region = regionNumber;
            region.cells.push_back(index);
        }
        Cell& cell = mCells[index];
        cell.things.push_back(number);
        thing.cell = index;
        // Its middle is the average of everything in it, and its spread how far they are from that
        Vector3 middle{};
        for (const std::size_t each : cell.things)
        {
            middle += mThings[each].thing.place / (float)cell.things.size();
        }
        float spread = 0.0f;
        for (const std::size_t each : cell.things)
        {
            const float away = distance(mThings[each].thing.place, middle);
            spread += (away * away + mThings[each].thing.reach * mThings[each].thing.reach) / (float)cell.things.size();
        }
        cell.middle = middle;
        cell.spread = std::sqrt(spread);
        fitRegion(region);
        CORE_ASSERT(thing.cell < mCells.size());
    }

    void WindNoise::fitRegion(Region& region)
    {
        region.things = 0;
        Vector3 middle{};
        for (const std::size_t each : region.cells)
        {
            region.things += mCells[each].things.size();
            middle += mCells[each].middle * (float)mCells[each].things.size();
        }
        CORE_ASSERT(region.things > 0);
        region.middle = middle / (float)region.things;
        float spread = 0.0f;
        region.radius = 0.0f;
        for (const std::size_t each : region.cells)
        {
            const Cell& cell = mCells[each];
            const float away = distance(cell.middle, region.middle);
            spread += (away * away + cell.spread * cell.spread) * (float)cell.things.size() / (float)region.things;
            region.radius = std::max(region.radius, away + cell.spread);
        }
        region.spread = std::sqrt(spread);
        CORE_ASSERT(std::isfinite(region.spread));
    }

    void WindNoise::setOn(std::size_t number, bool isOn)
    {
        if (CORE_ASSERT(number < mThings.size()))
        {
            mThings[number].isOn = isOn;
        }
    }

    void WindNoise::clear()
    {
        if (mpField != nullptr)
        {
            for (Placed& placed : mPlaced)
            {
                mpField->stop(placed.handle);
                placed.handle = {};
                placed.cell = -1;
            }
        }
        mThings.clear();
        mCells.clear();
        mRegions.clear();
        mNear.clear();
        mAround = {};
        CORE_ASSERT(mCells.empty());
    }

    void WindNoise::moveOrigin(Vector3 by)
    {
        CORE_ASSERT(std::isfinite(length(by)));
        for (Thing& thing : mThings)
        {
            thing.thing.place -= by;
        }
        for (Cell& cell : mCells)
        {
            cell.middle -= by;
        }
        for (Region& region : mRegions)
        {
            region.anchor -= by;
            region.middle -= by;
        }
        mListener.position -= by;
        mWasAt -= by;
    }

    Octaves WindNoise::hearThing(Thing& thing, const MovingAir& air, Vector3 way, AirTone& tone) const
    {
        const WindThing& what = thing.thing;
        MovingAir felt = air;
        felt.speed *= what.shelter;
        Octaves octaves{};
        tone = {};
        if (!thing.isOn)
        {
            thing.power = 0.0f;
            return octaves;
        }
        for (const Strands& strands : what.strands)
        {
            addTo(octaves, hearStrands(strands, felt));
        }
        addTo(octaves, hearLeaves(what.leaves, felt));
        if (what.wire.thickness > 0.0f)
        {
            const float along = dot(what.wire.along, way);
            MovingAir across = felt;
            across.speed *= std::sqrt(std::max(1.0f - along * along, 0.0f));
            tone = hearWire(what.wire.thickness, what.wire.length, across);
        }
        if (what.gap.width > 0.0f)
        {
            MovingAir into = felt;
            // Pushed through hardest facing the wind, and only drawn out gently on the sheltered sides
            into.speed *= 0.35f + 0.65f * std::max(-dot(what.facing, way), 0.0f);
            tone = hearGap(what.gap, into);
        }
        thing.power = addUp(octaves) + tone.pascals * tone.pascals;
        CORE_ASSERT(std::isfinite(thing.power));
        return octaves;
    }

    void WindNoise::hearCell(Cell& cell, const Wind& wind, const MovingAir& still)
    {
        const Vector3 blowing = wind.getAt(cell.middle);
        const float speed = length(blowing);
        const Vector3 way = speed > 0.001f ? blowing / speed : Vector3{ 1.0f, 0.0f, 0.0f };
        MovingAir air = still;
        air.speed = speed;
        cell.octaves = {};
        cell.tones = {};
        for (const std::size_t number : cell.things)
        {
            AirTone tone;
            addTo(cell.octaves, hearThing(mThings[number], air, way, tone));
            keepTone(cell.tones, tone);
        }
        CORE_ASSERT(std::isfinite(cell.octaves[0]));
    }

    // Trees round about keep some of the wind off, the more of them the more
    float WindNoise::findSlowed() const
    {
        constexpr float LEAST = 0.15f; // Deep in a forest, about what's measured at head height
        float slowing = 0.0f;
        for (const std::size_t each : mNear)
        {
            const Cell& cell = mCells[each];
            const Vector3 apart = cell.middle - mListener.position;
            if (apart.x * apart.x + apart.z * apart.z > (CELL + cell.spread) * (CELL + cell.spread))
            {
                continue;
            }
            for (const std::size_t number : cell.things)
            {
                const WindThing& thing = mThings[number].thing;
                const Vector3 away = thing.place - mListener.position;
                const float flatSquared = away.x * away.x + away.z * away.z;
                const float reachSquared = thing.reach * thing.reach;
                slowing += thing.slows * reachSquared / (flatSquared + reachSquared); // A whole wood adds up, not only the nearest
            }
        }
        CORE_ASSERT(slowing >= 0.0f);
        return std::max(std::exp(-slowing), LEAST);
    }

    float WindNoise::countAt(const Cell& cell, Vector3& seemsFrom) const
    {
        float power = 0.0f;
        float heard = 0.0f;
        Vector3 place{};
        for (const std::size_t number : cell.things)
        {
            const Thing& thing = mThings[number];
            const float away = distance(thing.thing.place, mListener.position);
            const float each = thing.power / (away * away + thing.thing.reach * thing.thing.reach);
            power += thing.power;
            heard += each;
            place += thing.thing.place * each;
        }
        seemsFrom = heard > 0.0f ? place / heard : cell.middle;
        CORE_ASSERT(std::isfinite(seemsFrom.x + seemsFrom.y + seemsFrom.z));
        return power > 0.0f ? heard / power : 0.0f;
    }

    void WindNoise::chooseCells()
    {
        constexpr float KEEPS = 1.5f; // How much louder another has to be to take a placed one's place
        const std::size_t wanted = std::min((std::size_t)std::max(settings.placedSounds, 0), MOST_PLACED);
        for (const std::size_t each : mNear)
        {
            Cell& cell = mCells[each];
            const float away = distance(cell.middle, mListener.position);
            const float heard = addUpHeard(cell.octaves) + cell.tones[0].pascals * cell.tones[0].pascals;
            cell.loudness = heard / (away * away + cell.spread * cell.spread + 1.0f) * (cell.placed >= 0 ? KEEPS : 1.0f);
        }
        const std::size_t kept = std::min(wanted, mNear.size());
        std::partial_sort(mNear.begin(), mNear.begin() + (std::ptrdiff_t)kept, mNear.end(), [this](std::size_t a, std::size_t b) { return mCells[a].loudness > mCells[b].loudness; });
        // Those no longer among the loudest, or no longer near, stop
        for (Placed& placed : mPlaced)
        {
            const std::vector<std::size_t>::const_iterator it = std::find(mNear.cbegin(), mNear.cbegin() + (std::ptrdiff_t)kept, (std::size_t)std::max(placed.cell, 0));
            if (placed.cell >= 0 && (it == mNear.cbegin() + (std::ptrdiff_t)kept || mCells[(std::size_t)placed.cell].loudness <= 0.0f))
            {
                mCells[(std::size_t)placed.cell].placed = -1;
                mpField->stop(placed.handle);
                placed.handle = {};
                placed.cell = -1;
            }
        }
        for (std::size_t i = 0; i < kept; i++)
        {
            Cell& cell = mCells[mNear[i]];
            // One whose last sound has finished with its samples
            const std::array<Placed, MOST_PLACED>::iterator it = std::find_if(mPlaced.begin(), mPlaced.end(), [](const Placed& placed)
                                                                               { return placed.cell < 0 && placed.pLive.use_count() == 1; });
            if (cell.placed < 0 && cell.loudness > 0.0f && it != mPlaced.end())
            {
                it->cell = (int)mNear[i];
                cell.placed = (int)(it - mPlaced.begin());
            }
        }
    }

    void WindNoise::playCell(Placed& placed, const Cell& cell, float gain)
    {
        SoundField& field = *mpField;
        Vector3 seemsFrom{};
        const float heard = countAt(cell, seemsFrom);
        const float away = distance(seemsFrom, mListener.position);
        NoiseShape shape;
        shape.octaves = scale(crossAir(cell.octaves, away), gain * gain);
        std::transform(shape.octaves.begin(), shape.octaves.end(), PLAYED.begin(), shape.octaves.begin(), [](float each, float played) { return each * played; });
        for (std::size_t i = 0; i < shape.tones.size(); i++)
        {
            shape.tones[i] = cell.tones[i];
            shape.tones[i].pascals *= gain;
        }
        shape.unevenness = cell.things.empty() ? 0.3f : mThings[cell.things.front()].thing.unevenness;
        placed.pMaker->set(shape);
        placed.pUntold->store(0u, std::memory_order_relaxed);
        // The field makes it quieter past a metre, and these are already as loud as they are from here
        const float volume = std::sqrt(heard) * std::max(away, 1.0f) * settings.volume;
        CORE_ASSERT(std::isfinite(volume));
        if (!field.isPlaying(placed.handle) && placed.pLive.use_count() == 1)
        {
            PlacedSound sound;
            sound.position = seemsFrom;
            sound.volume = volume;
            sound.fullWithin = 1.0f;
            sound.silentPast = 100000.0f;
            sound.group = SoundGroup::SURROUNDINGS;
            placed.handle = field.start(placed.pLive, sound);
            return;
        }
        field.move(placed.handle, seemsFrom);
        field.setVolume(placed.handle, volume);
    }

    void WindNoise::hearAround(float gain)
    {
        const Vector3 right = normalize(cross(mListener.forward, mListener.up));
        mAround = {};
        const auto addFrom = [this, right, gain](Vector3 middle, float spread, const Octaves& octaves)
        {
            const Vector3 way = middle - mListener.position;
            const float away = length(way);
            const float side = away > 0.01f ? dot(way / away, right) : 0.0f;
            const Octaves heard = scale(crossAir(octaves, away), gain * gain / (away * away + spread * spread + 1.0f));
            for (std::size_t i = 0; i < OCTAVES; i++)
            {
                mAround[0][i] += heard[i] * (0.5f - 0.3f * side);
                mAround[1][i] += heard[i] * (0.5f + 0.3f * side);
            }
        };
        for (const std::size_t each : mNear)
        {
            const Cell& cell = mCells[each];
            if (cell.placed < 0)
            {
                addFrom(cell.middle, cell.spread, cell.octaves);
            }
        }
        for (const Region& region : mRegions)
        {
            if (!region.isNear)
            {
                addFrom(region.middle, region.spread, region.octaves);
            }
        }
        CORE_ASSERT(std::isfinite(mAround[0][0] + mAround[1][0]));
    }

    // Any way within the spread of one, from 0 for only that way to 1 for anywhere above the ground
    Vector3 WindNoise::pickWay(Vector3 around, float spread)
    {
        const auto next = [this]()
        {
            mRandom ^= mRandom << 13u;
            mRandom ^= mRandom >> 17u;
            mRandom ^= mRandom << 5u;
            return (float)(mRandom >> 8u) / 16777216.0f;
        };
        const float turn = (next() * 2.0f - 1.0f) * spread * std::numbers::pi_v<float>;
        const float rise = next() * std::max(spread, 0.15f) * 0.5f * std::numbers::pi_v<float>;
        const Vector3 flat = normalize(Vector3{ around.x, 0.0f, around.z } + Vector3{ 1e-6f, 0.0f, 0.0f });
        const Vector3 turned = { flat.x * std::cos(turn) - flat.z * std::sin(turn), 0.0f, flat.z * std::cos(turn) + flat.x * std::sin(turn) };
        CORE_ASSERT(spread >= 0.0f && spread <= 1.0f);
        return turned * std::cos(rise) + UP * std::sin(rise);
    }

    // A few looks a frame, any way round for walls and a roof, and upwind for what keeps the wind off. Walls let through
    // as much as what they're made of does, and an open door lets in the most.
    void WindNoise::watchShelter(const Wind& wind, const WindListener& listener, float dt)
    {
        constexpr int ROUND = 4;
        constexpr int UPWIND = 2;
        const acoustics::Scene& scene = mpField->getSpace().getScene();
        const Vector3 steady = wind.getSteady(listener.position.y);
        const Vector3 upwind = length(steady) > 0.01f ? -normalize(steady) : -listener.forward;
        const acoustics::Vec3 from = toAi(listener.position);
        acoustics::Bands through{};
        float enclosed = 0.0f;
        for (int i = 0; i < ROUND; i++)
        {
            const Vector3 way = pickWay(listener.forward, 1.0f);
            const bool isOpen = scene.isEmpty() || !scene.cast(from, toAi(way), LOOK).isSolid;
            const acoustics::Bands passed = isOpen ? acoustics::Bands{ 1.0f, 1.0f, 1.0f } : scene.pass(from, toAi(listener.position + way * LOOK));
            for (std::size_t band = 0; band < acoustics::BANDS; band++)
            {
                through[band] += passed[band] / (float)ROUND;
            }
            enclosed += isOpen ? 0.0f : 1.0f / (float)ROUND;
        }
        float upwindOpen = 0.0f;
        for (int i = 0; i < UPWIND; i++)
        {
            const bool isOpen = scene.isEmpty() || !scene.cast(from, toAi(pickWay(upwind, 0.3f)), LOOK).isSolid;
            upwindOpen += isOpen ? 1.0f / (float)UPWIND : 0.0f;
        }
        // Just after a jump it catches up with the new place quickly, and then settles
        const float share = 1.0f - std::exp(-dt / (mSinceJump < 0.3f ? 0.06f : 0.5f));
        const Octaves throughNow = spreadBands(through);
        for (std::size_t i = 0; i < OCTAVES; i++)
        {
            mThrough[i] += (throughNow[i] - mThrough[i]) * share;
        }
        mEnclosed += (enclosed - mEnclosed) * share;
        mUpwindOpen += (upwindOpen - mUpwindOpen) * share;
        // Air through an opening upwind comes in as a jet, and behind a wall some still curls round, but not into a room
        const float exposed = mSlowed * std::max(std::sqrt(mUpwindOpen), SHELTERED * (1.0f - mEnclosed));
        mExposed += (exposed - mExposed) * share;
        CORE_ASSERT(mExposed >= 0.0f && mExposed <= 1.01f);
    }

    Octaves WindNoise::hearHead(const WindListener& listener, const MovingAir& air, Vector3 blowing, float side)
    {
        const Vector3 felt = blowing * mExposed - listener.velocity;
        const float speed = length(felt);
        const Vector3 upwind = speed > 0.001f ? -felt / speed : listener.forward;
        const Vector3 outward = normalize(cross(listener.forward, listener.up)) * side;
        const float facing = std::clamp(dot(outward, upwind), -1.0f, 1.0f);
        MovingAir atEar = air;
        // A hood's opening faces forward, so wind from in front still gets in
        atEar.speed = speed * lerp(1.0f, 0.12f + 0.3f * std::max(dot(listener.forward, upwind), 0.0f), settings.hood);
        const float ahead = std::clamp(dot(listener.forward, upwind), -1.0f, 1.0f);
        Octaves heard = hearEar(facing, ahead, atEar);
        MovingAir outside = air;
        outside.speed = length(blowing);
        addTo(heard, scale(hearWalls(outside), mEnclosed));
        CORE_ASSERT(std::isfinite(heard[0]));
        return heard;
    }

    float WindNoise::findGain(float heard, float all, float dt)
    {
        // Always the same, so it's as loud as it really is: a fresh breeze in the face plays at about a sixteenth of full volume
        constexpr float TRUE_GAIN = 0.08f;
        constexpr float LOUDEST = 0.3f; // Played, on average, which only gales get near
        constexpr float MOST = 0.35f; // Played, as what's too low to notice still takes room in the samples
        CORE_ASSERT(heard >= 0.0f && all >= 0.0f);
        const float pressure = std::sqrt(heard);
        if (pressure <= 1e-7f)
        {
            return mGain;
        }
        // Too loud to play is eased down rather than cut off
        const float played = TRUE_GAIN * pressure;
        const float eased = played / std::sqrt(1.0f + (played / LOUDEST) * (played / LOUDEST));
        const float wanted = std::min(eased / pressure, MOST / std::sqrt(std::max(all, 1e-12f)));
        const float seconds = wanted < mGain ? HOLD_DOWN : LET_UP;
        mGain = mGain <= 0.0f ? wanted : std::exp(lerp(std::log(mGain), std::log(wanted), 1.0f - std::exp(-dt / seconds)));
        CORE_ASSERT(std::isfinite(mGain));
        return mGain;
    }

    // Which regions are near enough to hear cell by cell, and one far one heard as a whole each frame
    void WindNoise::findNear(const Wind& wind, const MovingAir& still)
    {
        mNear.clear();
        for (Region& region : mRegions)
        {
            const Vector3 apart = region.middle - mListener.position;
            const float reach = NEAR + region.radius;
            region.isNear = apart.x * apart.x + apart.z * apart.z < reach * reach;
            if (region.isNear)
            {
                mNear.insert(mNear.end(), region.cells.begin(), region.cells.end());
            }
        }
        for (std::size_t tries = 0; tries < mRegions.size(); tries++)
        {
            mNextRegion = (mNextRegion + 1) % mRegions.size();
            Region& region = mRegions[mNextRegion];
            region.octaves = {};
            for (const std::size_t each : region.cells)
            {
                // Near ones are heard cell by cell already, and only added up for when they're far again
                if (!region.isNear)
                {
                    hearCell(mCells[each], wind, still);
                }
                addTo(region.octaves, mCells[each].octaves);
            }
            region.isHeard = true;
            if (!region.isNear)
            {
                break;
            }
        }
        // Those never heard yet count as soon as they can, a few hundred things a frame
        constexpr std::size_t MOST_THINGS = 500;
        std::size_t heard = 0;
        for (std::size_t i = 0; i < mRegions.size() && heard < MOST_THINGS; i++)
        {
            Region& region = mRegions[i];
            for (std::size_t j = 0; j < region.cells.size() && !region.isHeard; j++)
            {
                hearCell(mCells[region.cells[j]], wind, still);
                addTo(region.octaves, mCells[region.cells[j]].octaves);
            }
            heard += region.isHeard ? 0 : region.things;
            region.isHeard = true;
        }
        CORE_ASSERT(mNear.size() <= mCells.size());
    }

    void WindNoise::update(float dt, const Wind& wind, const WindListener& listener, const AirState& air)
    {
        CORE_ASSERT(dt >= 0.0f);
        constexpr float SMOOTHING = 0.2f; // Seconds, so a jolt or a wobble of the head isn't a gust
        const bool canMeasure = mHasBeenAnywhere && !listener.hasJumped && dt > 0.0f;
        constexpr float MOST_ACCELERATION = 150.0f; // Metres a second each second, so a jump nobody said was one is barely heard
        const Vector3 measured = canMeasure ? (listener.position - mWasAt) / dt : Vector3{};
        Vector3 change = (measured - mMoving) * (1.0f - std::exp(-dt / SMOOTHING));
        change = length(change) > MOST_ACCELERATION * dt ? normalize(change) * (MOST_ACCELERATION * dt) : change;
        mMoving = canMeasure ? mMoving + change : Vector3{};
        mSinceJump = listener.hasJumped ? 0.0f : mSinceJump + dt;
        mWasAt = listener.position;
        mHasBeenAnywhere = true;
        mListener = listener;
        mListener.velocity = listener.velocity + mMoving;
        const MovingAir still = makeMovingAir(0.0f, air);
        const Vector3 blowing = air.density > 0.0f ? wind.getAt(listener.position) : Vector3{};
        if (mpField != nullptr)
        {
            watchShelter(wind, mListener, dt);
        }
        findNear(wind, still);
        // A few near ones each frame, and those that are placed every frame
        for (std::size_t i = 0; i < std::max(mNear.size() / 8, (std::size_t)1) && !mNear.empty(); i++)
        {
            mNextCell = (mNextCell + 1) % mNear.size();
            hearCell(mCells[mNear[mNextCell]], wind, still);
        }
        for (const Placed& placed : mPlaced)
        {
            if (placed.cell >= 0)
            {
                hearCell(mCells[(std::size_t)placed.cell], wind, still);
            }
        }
        if (mpField != nullptr)
        {
            chooseCells();
        }
        mSlowed = findSlowed();
        mExposed = mpField == nullptr ? mSlowed : mExposed;
        std::array<Octaves, 2> head = { hearHead(mListener, still, blowing, -1.0f), hearHead(mListener, still, blowing, 1.0f) };
        hearAround(1.0f);
        float heard = (addUpHeard(head[0]) + addUpHeard(head[1])) * 0.5f + (addUpHeard(mAround[0]) + addUpHeard(mAround[1])) * 0.5f;
        float all = std::max(addUpPlayed(head[0]) + addUpPlayed(mAround[0]), addUpPlayed(head[1]) + addUpPlayed(mAround[1]));
        for (const Placed& placed : mPlaced)
        {
            Vector3 from{};
            const Cell* pCell = placed.cell >= 0 ? &mCells[(std::size_t)placed.cell] : nullptr;
            const float near = pCell != nullptr ? countAt(*pCell, from) : 0.0f;
            heard += pCell != nullptr ? addUpHeard(pCell->octaves) * near : 0.0f;
            all += pCell != nullptr ? addUpPlayed(pCell->octaves) * near : 0.0f;
        }
        const float gain = findGain(heard, all, dt);
        play(head, gain);
        const float ears = (addUpHeard(head[0]) + addUpHeard(head[1])) * 0.5f;
        mHeard.ears = toDecibels(ears);
        mHeard.around = toDecibels(std::max(heard - ears, 0.0f));
        mHeard.exposed = mExposed;
    }

    void WindNoise::play(const std::array<Octaves, 2>& head, float gain)
    {
        mHeard.placed = 0;
        mHeard.loudestTone = 0.0f;
        float loudest = 0.0f;
        for (Placed& placed : mPlaced)
        {
            if (placed.cell < 0 || mpField == nullptr)
            {
                continue;
            }
            const Cell& cell = mCells[(std::size_t)placed.cell];
            playCell(placed, cell, gain);
            mHeard.placed++;
            mHeard.loudestTone = cell.tones[0].pascals > loudest ? cell.tones[0].hertz : mHeard.loudestTone;
            loudest = std::max(loudest, cell.tones[0].pascals);
        }
        if (mpField != nullptr)
        {
            mpField->setCovered(settings.hood * COVERED);
        }
        if (mpAudio != nullptr)
        {
            const float dry = mpField != nullptr ? 1.0f - mpField->getUnder() : 1.0f; // There's none under water
            mEarSound.setVolume(settings.volume * dry * mpAudio->getLevel(SoundGroup::SURROUNDINGS));
        }
        mUntold.store(0u, std::memory_order_relaxed);
        for (std::size_t ear = 0; ear < mEars.size(); ear++)
        {
            NoiseShape shape;
            for (std::size_t i = 0; i < OCTAVES; i++)
            {
                // What's outside comes through the walls when inside
                shape.octaves[i] = (head[ear][i] + mAround[ear][i] * mThrough[i]) * gain * gain * PLAYED[i];
            }
            shape.unevenness = 0.25f;
            mEars[ear].set(shape);
        }
        CORE_ASSERT(mHeard.placed <= (int)MOST_PLACED);
    }
}
