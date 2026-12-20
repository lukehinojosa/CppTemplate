#include "CloudPuffs.h"

#include <algorithm>
#include <cmath>

#include "CloudNoise.h"
#include "CloudSky.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr float SMALLEST = 100.0f; // Metres across the nearest ones
        constexpr float FADES = 0.75f; // Of how far a level goes, from where it thins out
        constexpr float GROWTH = 1.7f; // From each level to the next
        constexpr float THICK = 5.5f; // So much cloud in front that nothing behind shows
        constexpr float KILOMETRE = 1000.0f;

        std::size_t wrap(std::int64_t value, std::int64_t size)
        {
            return (std::size_t)(((value % size) + size) % size);
        }

        // Graphics cards blend the map of them in steps that show close by
        bool hasAmounts(float size)
        {
            return size < 300.0f;
        }

        float fade(float from, float to, float value)
        {
            const float part = std::clamp((value - from) / (to - from), 0.0f, 1.0f);
            return part * part * (3.0f - 2.0f * part);
        }
    }

    float CloudPuffs::getReach() const
    {
        const float reach = mLevels.back().size * (float)REACHES;
        CORE_ASSERT(reach > 0.0f);
        CORE_ASSERT(!mLevels.back().columns.empty());
        return reach;
    }

    void CloudPuffs::setNoise(std::span<const std::uint8_t> picture)
    {
        constexpr std::size_t PARTS = 4;
        using namespace cloudNoise;
        CORE_ASSERT(picture.size() == (std::size_t)PICTURE * PICTURE * PARTS);
        mNoise.resize((std::size_t)SIZE * SIZE * SIZE);
        for (int i = 0; i < SIZE * SIZE * SIZE; i++)
        {
            const int slice = i / SIZE / SIZE;
            const int x = slice % cloudNoise::ACROSS * ROOM + 1 + i % SIZE;
            const int y = slice / cloudNoise::ACROSS * ROOM + 1 + i / SIZE % SIZE;
            mNoise[(std::size_t)i] = picture[((std::size_t)y * PICTURE + (std::size_t)x) * PARTS];
        }
        CORE_ASSERT(hasNoise());
    }

    float CloudPuffs::readNoise(Vector3 place) const
    {
        using cloudNoise::SIZE;
        const auto toStep = [](float value) { return (std::size_t)((value - std::floor(value)) * (float)SIZE) % (std::size_t)SIZE; };
        CORE_ASSERT(hasNoise());
        CORE_ASSERT(std::isfinite(place.x + place.y + place.z));
        return (float)mNoise[(toStep(place.z) * SIZE + toStep(place.y)) * SIZE + toStep(place.x)] / 255.0f;
    }

    // The same as getCloud() in clouds.hlsli, without the small lumps
    float CloudPuffs::getSolid(Vector2 place, float height, float amount, float more) const
    {
        const float part = height / mLook.thickness;
        if (part <= 0.0f || part >= 1.0f)
        {
            return 0.0f;
        }
        const float top = std::lerp(0.25f, 1.0f, amount);
        const float full = std::clamp(amount * 1.5f - 0.35f + mFilled, 0.0f, 1.0f) * std::clamp((part - 0.1f * (1.0f - amount)) * 9.0f, 0.0f, 1.0f) * std::clamp((top - part) / (top * 0.55f), 0.0f, 1.0f);
        if (full <= 0.02f)
        {
            return 0.0f;
        }
        const Vector3 at = Vector3{ (place.x * mWay.x + place.y * mWay.y) * mSqueeze, place.y * mWay.x - place.x * mWay.y, height } / mLook.size;
        const std::array<double, 3> noise = cloudNoise::tilt((double)at.x, (double)at.y, (double)at.z);
        const float large = readNoise({ (float)noise[0], (float)noise[1], (float)noise[2] + 0.37f * (float)mLayer });
        CORE_ASSERT(std::isfinite(large));
        return std::clamp((large + more - 1.0f + full) / std::max(full, 0.35f), 0.0f, 1.0f);
    }

    float CloudPuffs::getAmount(Vector2 place) const
    {
        CORE_ASSERT(mpClouds != nullptr);
        CORE_ASSERT(std::isfinite(place.x + place.y));
        return mpClouds->getAmount(mLayer, { (float)((double)place.x + mDriftX), 0.0f, (float)((double)place.y + mDriftZ) });
    }

    void CloudPuffs::fit(const CloudLayer& layer)
    {
        const bool isSame = mLastLayer == mLayer && mLook.thickness == layer.thickness && mLook.size == layer.size && mLook.cover == layer.cover && !mLevels[0].columns.empty();
        mLook = layer;
        mLastLayer = mLayer;
        CORE_ASSERT(layer.thickness > 0.0f);
        if (isSame)
        {
            return;
        }
        const float smallest = std::max(SMALLEST, layer.thickness / (float)MOST_UP);
        for (std::size_t i = 0; i < LEVELS; i++)
        {
            Level& level = mLevels[i];
            level.size = smallest * std::pow(GROWTH, (float)i);
            level.up = std::clamp((int)std::lround(layer.thickness / level.size), 3, MOST_UP);
            level.tall = layer.thickness / (float)level.up;
            level.columns.assign((std::size_t)ACROSS * ACROSS, Column{});
        }
        CORE_ASSERT(mLevels[0].up > 0);
    }

    void CloudPuffs::fill(Column& column, const Level& level, Vector3 sun) const
    {
        constexpr int STEPS = 4;
        const float nearby = std::min(0.15f + level.size * 0.0006f, 0.6f); // How much lumpier it can get between places
        const Vector2 middle = { ((float)column.x + 0.5f) * level.size, ((float)column.z + 0.5f) * level.size };
        column.amount = getAmount(middle);
        column.most = column.amount;
        for (int i = 0; i < 4; i++)
        {
            const Vector2 beside = { middle.x + level.size * (i % 2 == 0 ? -0.5f : 0.5f), middle.y + level.size * (i < 2 ? -0.5f : 0.5f) };
            column.most = std::max(column.most, getAmount(beside));
        }
        CORE_ASSERT(level.up <= MOST_UP);
        CORE_ASSERT(column.amount >= 0.0f && column.amount <= 1.0f);
        for (int i = 0; i < level.up; i++)
        {
            Place& place = column.places[(std::size_t)i];
            const float height = ((float)i + 0.5f) * level.tall;
            place.solid = getSolid(middle, height, column.amount, 0.0f);
            place.most = getSolid(middle, height, column.most, nearby);
            place.shade = 0.0f;
            float last = 0.0f;
            float next = mLook.thickness * 0.06f;
            for (int j = 0; j < STEPS; j++)
            {
                const float at = (last + next) * 0.5f;
                const Vector2 there = { middle.x + sun.x * at, middle.y + sun.z * at };
                const float up = height + sun.y * at;
                place.shade += up > 0.0f && up < mLook.thickness ? getSolid(there, up, getAmount(there), 0.0f) * (next - last) * mLook.density : 0.0f;
                last = next;
                next *= 2.6f;
            }
        }
    }

    const CloudPuffs::Column& CloudPuffs::getColumn(const Level& level, std::int64_t x, std::int64_t z) const
    {
        const std::size_t place = wrap(z, ACROSS) * (std::size_t)ACROSS + wrap(x, ACROSS);
        CORE_ASSERT(place < level.columns.size());
        return level.columns[place];
    }

    float CloudPuffs::getRoom(const Clouds& clouds, std::size_t layer, Vector3 eye)
    {
        const float height = eye.y - clouds.floor - clouds.layers[layer].bottom;
        CORE_ASSERT(layer < clouds.layers.size());
        CORE_ASSERT(std::isfinite(height));
        return std::max({ -height, height - clouds.layers[layer].thickness, 0.0f });
    }

    float CloudPuffs::getRoom() const
    {
        CORE_ASSERT(mLook.thickness > 0.0f);
        CORE_ASSERT(std::isfinite(mHeight));
        return std::max({ -mHeight, mHeight - mLook.thickness, 0.0f });
    }

    bool CloudPuffs::isOutOfReach(const Level& level) const
    {
        CORE_ASSERT(level.size > 0.0f);
        return level.size * (float)REACHES < getRoom() && &level != &mLevels.back();
    }

    void CloudPuffs::refresh(std::size_t which, int part, int parts)
    {
        Level& level = mLevels[which];
        if (isOutOfReach(level))
        {
            return;
        }
        const std::int64_t left = (std::int64_t)std::floor(mX / (double)level.size) - ACROSS / 2;
        const std::int64_t back = (std::int64_t)std::floor(mZ / (double)level.size) - ACROSS / 2;
        CORE_ASSERT(level.columns.size() == (std::size_t)ACROSS * ACROSS);
        CORE_ASSERT(mTurn >= 0 && mTurn < mTurns);
        CORE_ASSERT(part >= 0 && part < parts);
        for (int i = part; i < ACROSS * ACROSS; i += parts)
        {
            const std::int64_t x = left + i % ACROSS;
            const std::int64_t z = back + i / ACROSS;
            const std::size_t place = wrap(z, ACROSS) * (std::size_t)ACROSS + wrap(x, ACROSS);
            Column& column = level.columns[place];
            if (column.x != x || column.z != z || (int)(place * 37 % (std::size_t)mTurns) == mTurn)
            {
                column.x = x;
                column.z = z;
                fill(column, level, mSun);
            }
        }
    }

    CloudPuffs::Corner CloudPuffs::makeCorner(const Level& level, Vector3 offset, Vector2 side) const
    {
        Corner corner{ offset, side };
        // The near side of it is what's seen
        const Vector3 seen = offset - normalize(offset) * (level.size * 0.7f);
        const double x = (mX + (double)seen.x) / (double)level.size - 0.5;
        const double z = (mZ + (double)seen.z) / (double)level.size - 0.5;
        const std::int64_t left = (std::int64_t)std::floor(x);
        const std::int64_t back = (std::int64_t)std::floor(z);
        const float across = (float)(x - (double)left);
        const float along = (float)(z - (double)back);
        const float up = std::clamp((mHeight + seen.y) / level.tall - 0.5f, 0.0f, (float)(level.up - 1));
        const int low = std::min((int)up, level.up - 2);
        float all = 0.0f;
        CORE_ASSERT(low >= 0);
        for (int i = 0; i < 4; i++)
        {
            const float share = (i % 2 == 0 ? 1.0f - across : across) * (i / 2 == 0 ? 1.0f - along : along);
            const Column& column = getColumn(level, left + i % 2, back + i / 2);
            corner.amount += share * column.amount;
            // The gaps between rolls are in full sun, and the rolls aren't
            const float solid = std::lerp(column.places[(std::size_t)low].solid, column.places[(std::size_t)low + 1].solid, up - (float)low);
            const float counts = share * std::lerp(1.0f, solid + 0.02f, mLook.rolls);
            corner.shade += counts * std::lerp(column.places[(std::size_t)low].shade, column.places[(std::size_t)low + 1].shade, up - (float)low);
            all += counts;
        }
        corner.shade /= all;
        // Those with wide gaps between columns leave the rest to the shader
        corner.amount = hasAmounts(level.size) ? corner.amount : CloudSky::findWeather(*mpClouds, mLayer, (double)offset.x + mX + mDriftX, (double)offset.z + mZ + mDriftZ);
        CORE_ASSERT(std::isfinite(corner.amount + corner.shade));
        return corner;
    }

    float CloudPuffs::getSolidAt(const Level& level, Vector3 offset, int up, Care care) const
    {
        const double x = (mX + (double)offset.x) / (double)level.size;
        const double z = (mZ + (double)offset.z) / (double)level.size;
        CORE_ASSERT(up >= 0 && up < level.up);
        CORE_ASSERT(std::isfinite(x + z));
        if (care == Care::USUAL)
        {
            return getColumn(level, (std::int64_t)std::floor(x), (std::int64_t)std::floor(z)).places[(std::size_t)up].solid;
        }
        // A gap beside this one is still a gap
        const std::int64_t left = (std::int64_t)std::floor(x - 0.5);
        const std::int64_t back = (std::int64_t)std::floor(z - 0.5);
        float least = 1.0f;
        for (int i = 0; i < 4; i++)
        {
            least = std::min(least, getColumn(level, left + i % 2, back + i / 2).places[(std::size_t)up].solid);
        }
        return least;
    }

    bool CloudPuffs::isPlaceHidden(Vector3 offset, float away, Care care) const
    {
        constexpr float PACE = 1.2f;
        const Vector3 way = offset / away;
        float depth = 0.0f;
        const float room = getRoom();
        const bool isTowards = mHeight < 0.0f ? way.y > 0.0f : way.y < 0.0f;
        if (room > 0.0f && !isTowards)
        {
            return false;
        }
        const float into = room > 0.0f ? room / std::max(std::abs(way.y), 0.001f) : 0.0f;
        float at = std::max(mLevels[0].size * 1.3f, into); // Nearer ones are thinned out
        std::size_t which = 0;
        while (which + 1 < LEVELS && at > mLevels[which].size * (float)(REACHES - 1)) // Bounded: by how many levels there are
        {
            which++;
        }
        for (int i = 0; i < 64; i++)
        {
            which = at > mLevels[which].size * (float)(REACHES - 1) ? std::min(which + 1, LEVELS - 1) : which;
            const Level& level = mLevels[which];
            const float pace = level.size * PACE;
            const int up = (int)std::floor((mHeight + way.y * at) / level.tall);
            const bool isPast = way.y > 0.0f ? up >= level.up : up < 0;
            if (at + pace * 1.5f > away || depth > THICK || isPast)
            {
                break;
            }
            if (up >= 0 && up < level.up)
            {
                depth += getSolidAt(level, way * at, up, care) * mLook.density * pace * 0.5f;
            }
            at += pace;
        }
        CORE_ASSERT(away > 0.0f);
        CORE_ASSERT(depth >= 0.0f);
        return depth > THICK;
    }

    // How much they lie along the layer instead of facing the eye, from 0 to 1. In a thin one far off, what faces the eye has
    // gaps that can be seen through.
    float CloudPuffs::getFlatness(const Level& level, float steepness) const
    {
        const float across = level.size * steepness / mLook.thickness; // How far apart they'd be, out of the way through it
        CORE_ASSERT(steepness >= 0.0f);
        CORE_ASSERT(mLook.thickness > 0.0f);
        return fade(0.3f, 0.6f, across);
    }

    void CloudPuffs::addPuff(const Level& level, Vector3 offset, float share, const Matrix& toClip)
    {
        const float away = length(offset);
        const float w = offset.x * toClip.m3 + offset.y * toClip.m7 + offset.z * toClip.m11 + toClip.m15;
        const float x = offset.x * toClip.m0 + offset.y * toClip.m4 + offset.z * toClip.m8 + toClip.m12;
        const float y = offset.x * toClip.m1 + offset.y * toClip.m5 + offset.z * toClip.m9 + toClip.m13;
        const float room = level.size * 1.5f;
        const float wide = length(Vector3{ toClip.m0, toClip.m4, toClip.m8 });
        const float tall = length(Vector3{ toClip.m1, toClip.m5, toClip.m9 });
        CORE_ASSERT(away > 0.0f);
        if (w < -room || std::abs(x) > w + room * (1.0f + wide) || std::abs(y) > w + room * (1.0f + tall))
        {
            return;
        }
        const Vector3 way = offset / away;
        const Vector3 upright = std::abs(way.y) < 0.95f ? Vector3{ 0.0f, 1.0f, 0.0f } : Vector3{ 1.0f, 0.0f, 0.0f };
        const float flat = getFlatness(level, std::abs(way.y));
        const Vector3 facing = normalize(lerp(way, Vector3{ 0.0f, way.y < 0.0f ? -1.0f : 1.0f, 0.0f }, flat));
        // Those far off are wider than the layer is tall
        const float half = std::lerp(std::lerp(std::min(level.size, level.tall * 1.4f), level.size, std::abs(way.y)), level.size, flat);
        const float through = std::lerp(level.size, level.tall / std::max(std::abs(way.y), 0.05f), flat);
        const Vector3 right = normalize(cross(way, upright)) * level.size;
        const Card card = { offset, right, normalize(cross(right, facing)) * half, through * share / KILOMETRE * (hasAmounts(level.size) ? -1.0f : 1.0f) };
        if (isHidden(card) || isBehindFront(card))
        {
            return;
        }
        mLayers += std::min(level.size * wide / away, 1.0f) * std::min(half * tall / away, 1.0f);
        // Light changes a lot across the nearest
        constexpr float NEAR = 4.0f;
        const int parts = away < level.size * NEAR ? 2 : 1;
        const float step = 2.0f / (float)parts;
        for (int i = 0; i < parts * parts; i++)
        {
            const int row = i / parts;
            addPart(level, card, { (float)(i % parts) * step - 1.0f, (float)row * step - 1.0f }, step);
        }
        CORE_ASSERT(std::isfinite(mLayers));
    }

    void CloudPuffs::addPart(const Level& level, const Card& card, Vector2 corner, float size)
    {
        constexpr std::array<Vector2, 4> SIDES = { { { 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f } } };
        Puff puff;
        puff.away = length(card.middle);
        puff.thickness = card.thickness;
        for (std::size_t i = 0; i < SIDES.size(); i++)
        {
            const Vector2 side = corner + SIDES[i] * size;
            puff.corners[i] = makeCorner(level, card.middle + card.right * side.x + card.up * side.y, side);
        }
        mPuffs.push_back(puff);
        CORE_ASSERT(size > 0.0f);
        CORE_ASSERT(puff.thickness != 0.0f);
    }

    // All of it has to be, or there would be holes in what's in front
    bool CloudPuffs::isHidden(const Card& card) const
    {
        const std::array<Vector3, 5> places = { card.middle, card.middle - card.right - card.up, card.middle + card.right - card.up, card.middle - card.right + card.up, card.middle + card.right + card.up };
        CORE_ASSERT(length(card.right) > 0.0f);
        CORE_ASSERT(length(card.up) > 0.0f);
        return std::all_of(places.begin(), places.end(), [this](Vector3 place) { return isPlaceHidden(place, length(place), Care::USUAL); });
    }

    // Looks closely enough to find any gap in the nearer layer
    bool CloudPuffs::isBehindFront(const Card& card)
    {
        constexpr int MOST = 12;
        if (mpFront == nullptr)
        {
            return false;
        }
        const float wide = 2.0f * std::max(length(card.right), length(card.up)) / length(card.middle);
        const int across = std::clamp((int)std::ceil(wide * (float)WAYS * 0.5f) + 1, 2, MOST);
        CORE_ASSERT(wide > 0.0f);
        for (int i = 0; i < across * across; i++)
        {
            const int row = i / across;
            const Vector2 side = { (float)(i % across) / (float)(across - 1) * 2.0f - 1.0f, (float)row / (float)(across - 1) * 2.0f - 1.0f };
            if (!isWayHidden(card.middle + card.right * side.x + card.up * side.y))
            {
                return false;
            }
        }
        CORE_ASSERT(across >= 2);
        return true;
    }

    // Whether the nearer layer hides all of this one that way. It's only worked out once for each.
    bool CloudPuffs::isWayHidden(Vector3 offset)
    {
        const Vector3 way = offset / (std::abs(offset.x) + std::abs(offset.y) + std::abs(offset.z));
        const Vector2 folded = way.y >= 0.0f ? Vector2{ way.x, way.z } : Vector2{ (1.0f - std::abs(way.z)) * (way.x < 0.0f ? -1.0f : 1.0f), (1.0f - std::abs(way.x)) * (way.z < 0.0f ? -1.0f : 1.0f) };
        const int column = std::clamp((int)((folded.x * 0.5f + 0.5f) * (float)WAYS), 0, WAYS - 1);
        const int row = std::clamp((int)((folded.y * 0.5f + 0.5f) * (float)WAYS), 0, WAYS - 1);
        CORE_ASSERT(mpFront != nullptr);
        CORE_ASSERT(mWays.size() == (std::size_t)WAYS * WAYS);
        Way& found = mWays[(std::size_t)row * WAYS + (std::size_t)column];
        if (found == Way::UNKNOWN)
        {
            const Vector3 ahead = normalize(way);
            const float until = std::max(getRoom() / std::max(std::abs(ahead.y), 0.001f), 1.0f);
            found = mpFront->isPlaceHidden(ahead * until, until, Care::MORE) ? Way::HIDDEN : Way::CLEAR;
        }
        return found == Way::HIDDEN;
    }

    void CloudPuffs::addLevel(std::size_t which, const Matrix& toClip, int part, int parts)
    {
        const Level& level = mLevels[which];
        const float most = level.size * (float)REACHES;
        if (isOutOfReach(level))
        {
            return;
        }
        CORE_ASSERT(part >= 0 && part < parts);
        for (std::size_t at = (std::size_t)part; at < level.columns.size(); at += (std::size_t)parts)
        {
            const Column& column = level.columns[at];
            const float x = (float)(((double)column.x + 0.5) * (double)level.size - mX);
            const float z = (float)(((double)column.z + 0.5) * (double)level.size - mZ);
            if (column.most <= 0.0f || x * x + z * z > most * most)
            {
                continue;
            }
            for (int i = 0; i < level.up; i++)
            {
                const Vector3 offset = { x, ((float)i + 0.5f) * level.tall - mHeight, z };
                const float away = length(offset);
                // Each level gives way to the next, and the nearest to the eye
                const float near = which == 0 ? fade(level.size * 0.35f, level.size * 1.3f, away) : fade(FADES * most / GROWTH, most / GROWTH, away);
                const float share = near * (1.0f - fade(FADES * most, most, away));
                if (column.places[(std::size_t)i].most > 0.0f && share > 0.01f)
                {
                    addPuff(level, offset, share, toClip);
                }
            }
        }
        CORE_ASSERT(which < LEVELS);
        CORE_ASSERT(level.up > 0);
    }

    void CloudPuffs::begin(const Clouds& clouds, std::size_t layer, Vector3 eye, Vector3 sun, int turns, const CloudPuffs* pFront)
    {
        CORE_ASSERT(hasNoise());
        CORE_ASSERT(turns > 0);
        mpClouds = &clouds;
        mpFront = pFront;
        mLayer = layer;
        mSun = sun;
        fit(clouds.layers[layer]);
        const CloudSky::Drift place = CloudSky::findDrift(clouds, layer);
        mDriftX = place.x;
        mDriftZ = place.z;
        mWay = place.way;
        mSqueeze = place.squeeze;
        mFilled = place.filled;
        mX = (double)eye.x - mDriftX;
        mZ = (double)eye.z - mDriftZ;
        mHeight = eye.y - clouds.floor - mLook.bottom;
        mTurns = turns;
        mTurn = (mTurn + 1) % turns;
        mPuffs.clear();
        mLayers = 0.0f;
        mStep = 0;
        mWays.assign(pFront != nullptr ? (std::size_t)WAYS * WAYS : 0, Way::UNKNOWN);
    }

    std::span<const CloudPuffs::Puff> CloudPuffs::finish()
    {
        mOrder.resize(mPuffs.size());
        for (std::size_t i = 0; i < mOrder.size(); i++)
        {
            mOrder[i] = (std::uint32_t)i;
        }
        std::sort(mOrder.begin(), mOrder.end(), [this](std::uint32_t a, std::uint32_t b) { return mPuffs[a].away > mPuffs[b].away; });
        mSorted.clear();
        for (const std::uint32_t which : mOrder)
        {
            mSorted.push_back(mPuffs[which]);
        }
        CORE_ASSERT(mSorted.size() == mPuffs.size());
        mPuffs.clear();
        mFoundX = mX;
        mFoundZ = mZ;
        mFoundHeight = mHeight;
        mFoundLayers = mLayers;
        mLayers = 0.0f;
        CORE_ASSERT(mPuffs.empty());
        return mSorted;
    }

    std::span<const CloudPuffs::Puff> CloudPuffs::find(const Clouds& clouds, std::size_t layer, const Matrix& toClip, Vector3 eye, Vector3 sun, const CloudPuffs* pFront)
    {
        begin(clouds, layer, eye, sun, USUAL_TURNS, pFront);
        for (std::size_t i = 0; i < LEVELS; i++)
        {
            refresh(i, 0, 1);
        }
        for (std::size_t i = 0; i < LEVELS; i++)
        {
            addLevel(i, toClip, 0, 1);
        }
        CORE_ASSERT(mLayers >= 0.0f);
        CORE_ASSERT(mLayer == layer);
        return finish();
    }

    std::span<const CloudPuffs::Puff> CloudPuffs::findSlowly(const Clouds& clouds, std::size_t layer, const Matrix& toClip, Vector3 eye, Vector3 sun, const CloudPuffs* pFront)
    {
        constexpr int PARTS = 6;
        constexpr int STEPS = (int)LEVELS * PARTS;
        constexpr int FRAMES = 6;
        constexpr float WIDER = 0.7f; // So turning the head doesn't show where they end
        if (mSorted.empty() || mLastLayer != layer)
        {
            return find(clouds, layer, toClip, eye, sun, pFront);
        }
        if (mStep == 0)
        {
            begin(clouds, layer, eye, sun, USUAL_TURNS / 3, pFront);
            mToClip = toClip;
            for (float* pPart : { &mToClip.m0, &mToClip.m4, &mToClip.m8, &mToClip.m1, &mToClip.m5, &mToClip.m9 })
            {
                *pPart *= WIDER;
            }
        }
        for (int i = 0; i < STEPS / FRAMES; i++)
        {
            refresh((std::size_t)(mStep / PARTS), mStep % PARTS, PARTS);
            addLevel((std::size_t)(mStep / PARTS), mToClip, mStep % PARTS, PARTS);
            mStep++;
        }
        CORE_ASSERT(mStep <= STEPS);
        CORE_ASSERT(mLayer == layer);
        if (mStep == STEPS)
        {
            mStep = 0;
            return finish();
        }
        return mSorted;
    }

    Vector3 CloudPuffs::getMoved(const Clouds& clouds, Vector3 eye) const
    {
        const CloudSky::Drift place = CloudSky::findDrift(clouds, mLayer);
        const float height = eye.y - clouds.floor - mLook.bottom;
        CORE_ASSERT(std::isfinite(mFoundX + mFoundZ));
        CORE_ASSERT(std::isfinite(height));
        return { (float)((double)eye.x - place.x - mFoundX), height - mFoundHeight, (float)((double)eye.z - place.z - mFoundZ) };
    }
}
