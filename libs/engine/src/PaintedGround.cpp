#include "engine/PaintedGround.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <string_view>

#include <core/Assert.h>

#include "PackedText.h"

namespace engine
{
    namespace
    {
        constexpr int WHOLE = 255; // What the shares of a spot add up to
        constexpr float SOAK_STEPS = 254.0f; // After the one for what wasn't painted

        // Rounds down for places before the middle too
        int findChunk(int at, int size)
        {
            CORE_ASSERT(size > 0);
            const int chunk = at >= 0 ? at / size : -((size - 1 - at) / size);
            CORE_ASSERT(chunk * size <= at && (chunk + 1) * size > at);
            return chunk;
        }
    }

    GroundArea GroundArea::join(const GroundArea& other) const
    {
        if (isEmpty() || other.isEmpty())
        {
            return isEmpty() ? other : *this;
        }
        const GroundArea both = { { std::min(lowest.x, other.lowest.x), std::min(lowest.z, other.lowest.z) }, { std::max(highest.x, other.highest.x), std::max(highest.z, other.highest.z) } };
        CORE_ASSERT(both.has(lowest) && both.has(other.highest));
        return both;
    }

    PaintedGround::PaintedGround(int across) : mAcross(std::clamp(across, LEAST_ACROSS, MOST_ACROSS) / 2 * 2)
    {
        mSpots.resize((std::size_t)(mAcross + 1) * (std::size_t)(mAcross + 1));
        CORE_ASSERT(mAcross % 2 == 0);
    }

    GroundArea PaintedGround::getArea() const
    {
        const int half = mAcross / 2;
        CORE_ASSERT(half > 0);
        return { { -half, -half }, { half, half } };
    }

    void PaintedGround::resize(int across)
    {
        PaintedGround other(across);
        if (other.mAcross == mAcross)
        {
            return;
        }
        const GroundArea area = other.getArea();
        const GroundArea mine = getArea();
        for (int z = std::max(area.lowest.z, mine.lowest.z); z <= std::min(area.highest.z, mine.highest.z); z++)
        {
            for (int x = std::max(area.lowest.x, mine.lowest.x); x <= std::min(area.highest.x, mine.highest.x); x++)
            {
                other.mSpots[other.findIndex({ x, z })] = findSpot({ x, z });
            }
        }
        *this = std::move(other);
        CORE_ASSERT(mSpots.size() == (std::size_t)(mAcross + 1) * (std::size_t)(mAcross + 1));
    }

    std::size_t PaintedGround::findIndex(GroundPoint point) const
    {
        const int half = mAcross / 2;
        CORE_ASSERT(getArea().has(point));
        return (std::size_t)(point.z + half) * (std::size_t)(mAcross + 1) + (std::size_t)(point.x + half);
    }

    const PaintedGround::Spot& PaintedGround::findSpot(GroundPoint point) const
    {
        const int half = mAcross / 2;
        CORE_ASSERT(!mSpots.empty());
        return mSpots[findIndex({ std::clamp(point.x, -half, half), std::clamp(point.z, -half, half) })];
    }

    void PaintedGround::setHeight(GroundPoint point, float height)
    {
        if (getArea().has(point) && CORE_ASSERT(std::isfinite(height)))
        {
            mSpots[findIndex(point)].height = (std::int32_t)std::lround(std::clamp(height, -FURTHEST, FURTHEST) / STEP);
        }
    }

    PaintedGround::Shares PaintedGround::getShares(GroundPoint point) const
    {
        const Spot& spot = findSpot(point);
        Shares shares{};
        const int rest = std::accumulate(spot.shares.begin(), spot.shares.end(), 0);
        shares[0] = (float)(WHOLE - rest) / (float)WHOLE;
        std::transform(spot.shares.begin(), spot.shares.end(), shares.begin() + 1, [](std::uint8_t share) { return (float)share / (float)WHOLE; });
        CORE_ASSERT(rest >= 0 && rest <= WHOLE);
        return shares;
    }

    void PaintedGround::setShares(GroundPoint point, const Shares& shares)
    {
        const float sum = std::accumulate(shares.begin(), shares.end(), 0.0f, [](float total, float share) { return total + std::max(share, 0.0f); });
        if (!getArea().has(point) || !CORE_ASSERT(std::isfinite(sum)) || sum <= 0.0f)
        {
            return;
        }
        Spot& spot = mSpots[findIndex(point)];
        int left = WHOLE;
        for (std::size_t i = 0; i < spot.shares.size(); i++)
        {
            const int share = std::min((int)std::lround(std::max(shares[i + 1], 0.0f) / sum * (float)WHOLE), left);
            spot.shares[i] = (std::uint8_t)share;
            left -= share;
        }
        CORE_ASSERT(left >= 0);
    }

    void PaintedGround::setGrass(GroundPoint point, int length)
    {
        if (getArea().has(point))
        {
            mSpots[findIndex(point)].grass = (std::uint8_t)std::clamp(length, 0, MOST_GRASS);
        }
        CORE_ASSERT(getGrass(point) <= MOST_GRASS);
    }

    PaintedGround::Soaking PaintedGround::getSoaking(GroundPoint point) const
    {
        const Spot& spot = findSpot(point);
        const auto read = [](std::uint8_t kept) { return kept > 0 ? std::optional<float>((float)(kept - 1) / SOAK_STEPS) : std::nullopt; };
        Soaking soaking = { read(spot.soaking[0]), read(spot.soaking[1]) };
        // Finer where it's slow, as that's where a little more or less shows
        soaking.speed = soaking.speed.has_value() ? std::optional<float>(*soaking.speed * *soaking.speed * FASTEST_SOAK) : std::nullopt;
        CORE_ASSERT(soaking.speed.value_or(0.0f) >= 0.0f && soaking.speed.value_or(0.0f) <= FASTEST_SOAK);
        return soaking;
    }

    void PaintedGround::setSoaking(GroundPoint point, const Soaking& soaking)
    {
        const auto keep = [](const std::optional<float>& share) { return share.has_value() ? (std::uint8_t)(1 + (int)std::lround(std::clamp(*share, 0.0f, 1.0f) * SOAK_STEPS)) : (std::uint8_t)0; };
        const std::optional<float> speed = soaking.speed.has_value() ? std::optional<float>(std::sqrt(std::max(*soaking.speed, 0.0f) / FASTEST_SOAK)) : std::nullopt;
        CORE_ASSERT(std::isfinite(soaking.speed.value_or(0.0f)) && std::isfinite(soaking.calms.value_or(0.0f)));
        if (getArea().has(point))
        {
            mSpots[findIndex(point)].soaking = { keep(speed), keep(soaking.calms) };
        }
    }

    float PaintedGround::getHeightAt(float x, float z) const
    {
        const float half = (float)mAcross * 0.5f; // It's always even
        const float px = std::clamp(x, -half, half);
        const float pz = std::clamp(z, -half, half);
        const GroundPoint low = { std::min((int)std::floor(px), mAcross / 2 - 1), std::min((int)std::floor(pz), mAcross / 2 - 1) };
        const float inX = px - (float)low.x;
        const float inZ = pz - (float)low.z;
        const float right = getHeight({ low.x + 1, low.z });
        const float below = getHeight({ low.x, low.z + 1 });
        CORE_ASSERT(inX >= 0.0f && inX <= 1.0f && inZ >= 0.0f && inZ <= 1.0f);
        if (inX + inZ <= 1.0f)
        {
            const float corner = getHeight(low);
            return corner + (right - corner) * inX + (below - corner) * inZ;
        }
        const float corner = getHeight({ low.x + 1, low.z + 1 });
        return corner + (below - corner) * (1.0f - inX) + (right - corner) * (1.0f - inZ);
    }

    PaintedGround::Shares PaintedGround::getSharesAt(float x, float z) const
    {
        const GroundPoint low = { (int)std::floor(x), (int)std::floor(z) };
        const Vector2 in = { x - (float)low.x, z - (float)low.z };
        const std::array<float, 4> counts = { (1.0f - in.x) * (1.0f - in.y), in.x * (1.0f - in.y), (1.0f - in.x) * in.y, in.x * in.y };
        Shares shares{};
        for (int i = 0; i < 4; i++)
        {
            const Shares at = getShares({ low.x + i % 2, low.z + i / 2 });
            for (std::size_t j = 0; j < shares.size(); j++)
            {
                shares[j] += at[j] * counts[(std::size_t)i];
            }
        }
        CORE_ASSERT(std::abs(std::accumulate(shares.begin(), shares.end(), 0.0f) - 1.0f) < 0.01f);
        return shares;
    }

    float PaintedGround::getGrassAt(float x, float z) const
    {
        const GroundPoint low = { (int)std::floor(x), (int)std::floor(z) };
        const Vector2 in = { x - (float)low.x, z - (float)low.z };
        const float above = std::lerp((float)getGrass(low), (float)getGrass({ low.x + 1, low.z }), in.x);
        const float below = std::lerp((float)getGrass({ low.x, low.z + 1 }), (float)getGrass({ low.x + 1, low.z + 1 }), in.x);
        CORE_ASSERT(in.x >= 0.0f && in.y >= 0.0f);
        return std::lerp(above, below, in.y);
    }

    Vector3 PaintedGround::getNormal(GroundPoint point, float apart) const
    {
        CORE_ASSERT(apart > 0.0f);
        const int half = mAcross / 2;
        const GroundPoint low = { std::max(point.x - 1, -half), std::max(point.z - 1, -half) };
        const GroundPoint high = { std::min(point.x + 1, half), std::min(point.z + 1, half) };
        const float alongX = (getHeight({ high.x, point.z }) - getHeight({ low.x, point.z })) / ((float)std::max(high.x - low.x, 1) * apart);
        const float alongZ = (getHeight({ point.x, high.z }) - getHeight({ point.x, low.z })) / ((float)std::max(high.z - low.z, 1) * apart);
        CORE_ASSERT(std::isfinite(alongX + alongZ));
        return normalize(Vector3{ -alongX, 1.0f, -alongZ });
    }

    int PaintedGround::findLongestGrass() const
    {
        int longest = 0;
        for (const Spot& spot : mSpots)
        {
            longest = std::max(longest, (int)spot.grass);
        }
        CORE_ASSERT(longest <= MOST_GRASS);
        CORE_ASSERT(!mSpots.empty());
        return longest;
    }

    std::optional<GroundArea> PaintedGround::findGrass() const
    {
        const GroundArea area = getArea();
        GroundArea found = GroundArea::nothing();
        for (int z = area.lowest.z; z <= area.highest.z; z++)
        {
            for (int x = area.lowest.x; x <= area.highest.x; x++)
            {
                found = getGrass({ x, z }) > 0 ? found.join({ { x, z }, { x, z } }) : found;
            }
        }
        CORE_ASSERT(found.isEmpty() || area.has(found.lowest));
        return found.isEmpty() ? std::nullopt : std::optional<GroundArea>(found);
    }

    GroundArea PaintedGround::findChanged(const PaintedGround& before) const
    {
        const GroundArea area = getArea();
        if (before.mAcross != mAcross)
        {
            return area;
        }
        GroundArea changed = GroundArea::nothing();
        for (std::size_t i = 0; i < mSpots.size(); i++)
        {
            if (mSpots[i] != before.mSpots[i])
            {
                const GroundPoint point = { area.lowest.x + (int)(i % (std::size_t)(mAcross + 1)), area.lowest.z + (int)(i / (std::size_t)(mAcross + 1)) };
                changed = changed.join({ point, point });
            }
        }
        CORE_ASSERT(changed.isEmpty() || area.has(changed.highest));
        return changed;
    }

    PaintedGround::Patch PaintedGround::copy(const GroundArea& area) const
    {
        const GroundArea mine = getArea();
        Patch patch = { mAcross, { { std::max(area.lowest.x, mine.lowest.x), std::max(area.lowest.z, mine.lowest.z) }, { std::min(area.highest.x, mine.highest.x), std::min(area.highest.z, mine.highest.z) } } };
        if (patch.area.isEmpty())
        {
            return patch;
        }
        const int wide = patch.area.highest.x - patch.area.lowest.x + 1;
        patch.spots.reserve((std::size_t)wide * (std::size_t)(patch.area.highest.z - patch.area.lowest.z + 1));
        for (int z = patch.area.lowest.z; z <= patch.area.highest.z; z++)
        {
            const std::vector<Spot>::const_iterator first = mSpots.begin() + (std::ptrdiff_t)findIndex({ patch.area.lowest.x, z });
            patch.spots.insert(patch.spots.end(), first, first + wide);
        }
        CORE_ASSERT(patch.spots.size() == patch.spots.capacity());
        return patch;
    }

    void PaintedGround::paste(const Patch& patch)
    {
        if (patch.across != mAcross)
        {
            *this = PaintedGround(patch.across);
        }
        if (patch.area.isEmpty() || !CORE_ASSERT(getArea().has(patch.area.lowest) && getArea().has(patch.area.highest)))
        {
            return;
        }
        const int wide = patch.area.highest.x - patch.area.lowest.x + 1;
        std::vector<Spot>::const_iterator from = patch.spots.begin();
        for (int z = patch.area.lowest.z; z <= patch.area.highest.z; z++)
        {
            std::copy(from, from + wide, mSpots.begin() + (std::ptrdiff_t)findIndex({ patch.area.lowest.x, z }));
            from += wide;
        }
        CORE_ASSERT(from == patch.spots.end());
    }

    // From those before it, as if the slope went on, so that what's kept are small numbers
    std::int64_t PaintedGround::guessHeight(const Chunk& chunk, std::size_t which)
    {
        CORE_ASSERT(which < chunk.size());
        const bool hasLeft = which % CHUNK > 0;
        const bool hasAbove = which >= CHUNK;
        const std::int64_t left = hasLeft ? chunk[which - 1].height : 0;
        const std::int64_t above = hasAbove ? chunk[which - CHUNK].height : 0;
        return hasLeft && hasAbove ? left + above - chunk[which - CHUNK - 1].height : hasAbove ? above : left;
    }

    // Four parts, of which the last ones are left out when there's nothing in them: heights, surfaces, grass and how it soaks
    std::string PaintedGround::writeChunk(const Chunk& chunk)
    {
        PackedText heights;
        PackedText shares;
        PackedText grass;
        PackedText soaking;
        for (std::size_t i = 0; i < chunk.size(); i++)
        {
            heights.addStep((std::int32_t)(chunk[i].height - guessHeight(chunk, i)));
            grass.addStep(chunk[i].grass - (i > 0 ? chunk[i - 1].grass : 0));
            for (std::size_t j = 0; j < chunk[i].shares.size(); j++)
            {
                shares.addStep(chunk[i].shares[j] - (i > 0 ? chunk[i - 1].shares[j] : 0));
            }
            for (std::size_t j = 0; j < chunk[i].soaking.size(); j++)
            {
                soaking.addStep(chunk[i].soaking[j] - (i > 0 ? chunk[i - 1].soaking[j] : 0));
            }
        }
        std::string text = heights.write() + " " + shares.write() + " " + grass.write() + " " + soaking.write();
        text.erase(text.find_last_not_of(' ') + 1);
        CORE_ASSERT(!text.empty());
        return text;
    }

    std::optional<PaintedGround::Chunk> PaintedGround::readChunk(const std::string& text)
    {
        std::array<std::string_view, 4> parts{};
        std::string_view rest = text;
        for (std::size_t i = 0; i < parts.size(); i++)
        {
            const std::size_t end = i + 1 < parts.size() ? std::min(rest.find(' '), rest.size()) : rest.size();
            parts[i] = rest.substr(0, end);
            rest.remove_prefix(std::min(end + 1, rest.size()));
        }
        PackedText heights(parts[0]);
        PackedText shares(parts[1]);
        PackedText grass(parts[2]);
        PackedText soaking(parts[3]);
        Chunk chunk{};
        for (std::size_t i = 0; i < chunk.size(); i++)
        {
            const std::int64_t height = (std::int64_t)heights.takeStep() + guessHeight(chunk, i);
            const int grown = grass.takeStep() + (i > 0 ? chunk[i - 1].grass : 0);
            chunk[i].height = (std::int32_t)std::clamp<std::int64_t>(height, -(std::int64_t)(FURTHEST / STEP), (std::int64_t)(FURTHEST / STEP));
            chunk[i].grass = (std::uint8_t)std::clamp(grown, 0, MOST_GRASS);
            int sum = 0;
            for (std::size_t j = 0; j < chunk[i].shares.size(); j++)
            {
                const int share = shares.takeStep() + (i > 0 ? chunk[i - 1].shares[j] : 0);
                chunk[i].shares[j] = (std::uint8_t)std::clamp(share, 0, WHOLE - sum);
                sum += chunk[i].shares[j];
            }
            for (std::size_t j = 0; j < chunk[i].soaking.size(); j++)
            {
                chunk[i].soaking[j] = (std::uint8_t)std::clamp(soaking.takeStep() + (i > 0 ? chunk[i - 1].soaking[j] : 0), 0, 255);
            }
        }
        const bool isGood = heights.isGood() && shares.isGood() && grass.isGood() && soaking.isGood();
        CORE_ASSERT(rest.empty());
        return isGood ? std::optional<Chunk>(chunk) : std::nullopt;
    }

    core::Data PaintedGround::write() const
    {
        core::Data data = core::Data::makeGroup();
        const GroundArea area = getArea();
        const GroundPoint last = { findChunk(area.highest.x, CHUNK), findChunk(area.highest.z, CHUNK) };
        for (int row = findChunk(area.lowest.z, CHUNK); row <= last.z; row++)
        {
            for (int column = findChunk(area.lowest.x, CHUNK); column <= last.x; column++)
            {
                Chunk chunk{};
                for (int i = 0; i < CHUNK * CHUNK; i++)
                {
                    const GroundPoint point = { column * CHUNK + i % CHUNK, row * CHUNK + i / CHUNK };
                    chunk[(std::size_t)i] = area.has(point) ? mSpots[findIndex(point)] : Spot();
                }
                if (chunk != Chunk())
                {
                    data.set(SquareName{ column, row }.write(), writeChunk(chunk));
                }
            }
        }
        CORE_ASSERT(data.isGroup());
        return data;
    }

    PaintedGround PaintedGround::read(const core::Data& data, int across)
    {
        PaintedGround ground(across);
        const GroundArea area = ground.getArea();
        for (std::size_t i = 0; data.isGroup() && i < data.getCount(); i++)
        {
            const std::optional<SquareName> name = SquareName::read(data.getName(i));
            const std::optional<Chunk> chunk = readChunk(data.at(i).getText());
            for (int j = 0; name.has_value() && chunk.has_value() && j < CHUNK * CHUNK; j++)
            {
                const GroundPoint point = { name->x * CHUNK + j % CHUNK, name->z * CHUNK + j / CHUNK };
                if (area.has(point))
                {
                    ground.mSpots[ground.findIndex(point)] = (*chunk)[(std::size_t)j];
                }
            }
        }
        CORE_ASSERT(ground.mAcross >= LEAST_ACROSS);
        return ground;
    }

    std::string PaintedGround::findProblem(const core::Data& data)
    {
        if (!data.isGroup() && !data.isNothing())
        {
            return "has to be a group of small squares by name, such as { \"0,0\": \"...\" }";
        }
        for (std::size_t i = 0; i < data.getCount(); i++)
        {
            if (!SquareName::read(data.getName(i)).has_value() || !readChunk(data.at(i).getText()).has_value())
            {
                return "has a small square that can't be read, \"" + data.getName(i) + "\"";
            }
        }
        CORE_ASSERT(data.isGroup() || data.getCount() == 0);
        return {};
    }
}
