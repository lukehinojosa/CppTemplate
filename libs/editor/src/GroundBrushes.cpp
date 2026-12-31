#include "GroundBrushes.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <numbers>

#include <core/Assert.h>

namespace editor
{
    using engine::GroundArea;
    using engine::GroundPoint;
    using engine::GroundSurface;
    using engine::PaintedGround;
    using engine::Vector2;

    namespace
    {
        float ease(float from, float to, float value)
        {
            CORE_ASSERT(from != to);
            const float part = std::clamp((value - from) / (to - from), 0.0f, 1.0f);
            return part * part * (3.0f - 2.0f * part);
        }

        // From -1 to 1, always the same at a place
        float findNoise(float x, float z, std::uint32_t seed)
        {
            const float left = std::floor(x);
            const float back = std::floor(z);
            const auto corner = [seed](float cornerX, float cornerZ)
            {
                std::uint32_t mixed = (std::uint32_t)(std::int32_t)cornerX * 374761393u + (std::uint32_t)(std::int32_t)cornerZ * 668265263u + seed * 2246822519u;
                mixed = (mixed ^ (mixed >> 13u)) * 1274126177u;
                return (float)((mixed ^ (mixed >> 16u)) & 0xFFFFu) / 32767.5f - 1.0f;
            };
            const float across = ease(0.0f, 1.0f, x - left);
            const float along = ease(0.0f, 1.0f, z - back);
            CORE_ASSERT(std::isfinite(x + z));
            return std::lerp(std::lerp(corner(left, back), corner(left + 1.0f, back), across), std::lerp(corner(left, back + 1.0f), corner(left + 1.0f, back + 1.0f), across), along);
        }

        // The same of several sizes, each half as large as the last
        float findHills(Vector2 metres, float size, int layers, std::uint32_t seed)
        {
            float total = 0.0f;
            float all = 0.0f;
            float share = 1.0f;
            float each = size;
            CORE_ASSERT(size > 0.0f);
            for (int i = 0; i < layers; i++)
            {
                total += findNoise(metres.x / each + 17.3f, metres.y / each - 5.7f, seed + (std::uint32_t)i) * share;
                all += share;
                share *= 0.45f;
                each *= 0.5f;
            }
            CORE_ASSERT(all > 0.0f);
            return total / all;
        }

        PaintedGround::Shares paintOver(const PaintedGround::Shares& before, GroundSurface surface, float share)
        {
            PaintedGround::Shares shares = before;
            CORE_ASSERT(share >= 0.0f && share <= 1.0f);
            for (std::size_t i = 0; i < shares.size(); i++)
            {
                shares[i] = std::lerp(shares[i], i == (std::size_t)surface ? 1.0f : 0.0f, share);
            }
            return shares;
        }

        void paintPoint(PaintedGround& ground, const PaintedGround& before, GroundPoint point, GroundSurface surface, float share)
        {
            constexpr float BARE = 0.55f; // Painted that much, no grass is left
            ground.setShares(point, paintOver(before.getShares(point), surface, share));
            CORE_ASSERT((std::size_t)surface < engine::GROUND_SURFACES);
            if (surface != GroundSurface::GRASS)
            {
                ground.setGrass(point, (int)std::lround((float)before.getGrass(point) * std::max(1.0f - share / BARE, 0.0f)));
            }
        }

        // Of a point, which can be past the edge
        std::size_t findIndex(const PaintedGround& ground, GroundPoint point)
        {
            const GroundArea area = ground.getArea();
            CORE_ASSERT(area.has(point));
            return (std::size_t)(point.z - area.lowest.z) * (std::size_t)(ground.getAcross() + 1) + (std::size_t)(point.x - area.lowest.x);
        }

        GroundArea keepInside(const GroundArea& area, const GroundArea& all)
        {
            CORE_ASSERT(!all.isEmpty());
            return { { std::max(area.lowest.x, all.lowest.x), std::max(area.lowest.z, all.lowest.z) }, { std::min(area.highest.x, all.highest.x), std::min(area.highest.z, all.highest.z) } };
        }

        // Calls it for each point of an area
        template<typename T> void eachPoint(const GroundArea& area, const T& act)
        {
            for (int z = area.lowest.z; z <= area.highest.z; z++)
            {
                for (int x = area.lowest.x; x <= area.highest.x; x++)
                {
                    act(GroundPoint{ x, z });
                }
            }
        }
    }

    float GroundBrush::getShare(GroundPoint point) const
    {
        const Vector2 out = Vector2{ (float)point.x, (float)point.z } - at;
        const Vector2 way = to.value_or(at) - at;
        const float far = dot(way, way);
        const float along = far > 0.0f ? std::clamp(dot(out, way) / far, 0.0f, 1.0f) : 0.0f;
        const float away = length(out - way * along);
        const float inner = radius * (1.0f - std::clamp(soft, 0.05f, 1.0f));
        CORE_ASSERT(radius > 0.0f);
        return ease(radius, inner, away);
    }

    GroundArea GroundBrush::getArea() const
    {
        CORE_ASSERT(std::isfinite(at.x + at.y));
        CORE_ASSERT(radius > 0.0f);
        const Vector2 end = to.value_or(at);
        return { { (int)std::floor(std::min(at.x, end.x) - radius), (int)std::floor(std::min(at.y, end.y) - radius) }, { (int)std::ceil(std::max(at.x, end.x) + radius), (int)std::ceil(std::max(at.y, end.y) + radius) } };
    }

    GroundStroke::GroundStroke(const PaintedGround& before) : mBefore(before), mAmounts((std::size_t)(before.getAcross() + 1) * (std::size_t)(before.getAcross() + 1), 0.0f)
    {
        CORE_ASSERT(!mAmounts.empty());
    }

    float GroundStroke::findAmount(float share)
    {
        CORE_ASSERT(share >= 0.0f);
        return -std::log(1.0f - std::min(share, 0.999f));
    }

    void GroundStroke::add(PaintedGround& ground, const GroundBrush& brush, const GroundAct& act, float amount)
    {
        constexpr float BUMP = 3.0f; // Squares across
        const GroundArea area = keepInside(brush.getArea(), mBefore.getArea());
        CORE_ASSERT(ground.getAcross() == mBefore.getAcross());
        mTouched = area.isEmpty() ? mTouched : mTouched.join(area);
        const bool isCover = act.kind == GroundAct::Kind::PAINT || act.kind == GroundAct::Kind::GROW || act.kind == GroundAct::Kind::SOAK;
        CORE_ASSERT(!isCover || (amount >= 0.0f && amount <= 1.0f));
        eachPoint(area, [this, &ground, &brush, &act, amount, isCover](GroundPoint point)
        {
            float& total = mAmounts[findIndex(mBefore, point)];
            const float added = brush.getShare(point) * amount;
            total = isCover ? std::max(total, added) : total + added;
            const float before = mBefore.getHeight(point);
            const float share = 1.0f - std::exp(-std::max(total, 0.0f));
            switch (act.kind)
            {
            case GroundAct::Kind::RAISE: ground.setHeight(point, before + total); break;
            case GroundAct::Kind::ROUGHEN: ground.setHeight(point, before + findHills({ (float)point.x, (float)point.z }, BUMP, 2, 91u) * total); break;
            case GroundAct::Kind::FLATTEN: ground.setHeight(point, std::lerp(before, act.height, share)); break;
            case GroundAct::Kind::PAINT: paintPoint(ground, mBefore, point, act.surface, total); break;
            case GroundAct::Kind::GROW: ground.setGrass(point, (int)std::lround(std::lerp((float)mBefore.getGrass(point), (float)act.grass, total))); break;
            case GroundAct::Kind::SOAK: ground.setSoaking(point, total >= 0.5f ? act.soaking : mBefore.getSoaking(point)); break;
            }
        });
        CORE_ASSERT(std::isfinite(amount));
    }

    void GroundStroke::putBack(PaintedGround& ground) const
    {
        CORE_ASSERT(ground.getAcross() == mBefore.getAcross());
        eachPoint(mTouched, [this, &ground](GroundPoint point)
        {
            ground.setHeight(point, mBefore.getHeight(point));
            ground.setShares(point, mBefore.getShares(point));
            ground.setGrass(point, mBefore.getGrass(point));
            ground.setSoaking(point, mBefore.getSoaking(point));
        });
    }

    void smoothGround(PaintedGround& ground, const GroundBrush& brush, float share)
    {
        const GroundArea area = keepInside(brush.getArea(), ground.getArea());
        std::vector<float> heights;
        CORE_ASSERT(share >= 0.0f && share <= 1.0f);
        eachPoint(area, [&ground, &heights](GroundPoint point)
        {
            float total = 0.0f;
            for (int i = 0; i < 9; i++)
            {
                const int weight = (i % 3 == 1 ? 2 : 1) * (i / 3 == 1 ? 2 : 1);
                total += ground.getHeight({ point.x + i % 3 - 1, point.z + i / 3 - 1 }) * (float)weight / 16.0f;
            }
            heights.push_back(total);
        });
        std::size_t which = 0;
        eachPoint(area, [&ground, &heights, &brush, &which, share](GroundPoint point)
        {
            ground.setHeight(point, std::lerp(ground.getHeight(point), heights[which], brush.getShare(point) * share));
            which++;
        });
        CORE_ASSERT(which == heights.size());
    }

    GroundArea rampGround(PaintedGround& ground, const GroundBrush& from, Vector2 to)
    {
        const float low = ground.getHeightAt(from.at.x, from.at.y);
        const float high = ground.getHeightAt(to.x, to.y);
        const Vector2 way = to - from.at;
        const float far = std::max(length(way), 0.001f);
        const GroundBrush whole = { from.at, from.radius, from.soft, to };
        const GroundArea area = keepInside(whole.getArea(), ground.getArea());
        CORE_ASSERT(std::isfinite(low + high));
        eachPoint(area, [&ground, &from, &whole, &way, far, low, high](GroundPoint point)
        {
            const Vector2 out = Vector2{ (float)point.x, (float)point.z } - from.at;
            const float along = std::clamp(dot(out, way) / (far * far), 0.0f, 1.0f);
            ground.setHeight(point, std::lerp(ground.getHeight(point), std::lerp(low, high, along), whole.getShare(point)));
        });
        CORE_ASSERT(far > 0.0f);
        return area;
    }

    void paintSteep(PaintedGround& ground, float apart, float degrees, GroundSurface surface)
    {
        constexpr float SOFT = 6.0f; // Degrees over which it comes in
        constexpr float TO_DEGREES = 180.0f / std::numbers::pi_v<float>;
        const PaintedGround before = ground;
        CORE_ASSERT(apart > 0.0f);
        eachPoint(ground.getArea(), [&ground, &before, apart, degrees, surface](GroundPoint point)
        {
            const float steep = std::acos(std::clamp(before.getNormal(point, apart).y, 0.0f, 1.0f)) * TO_DEGREES;
            const float bent = steep + findHills({ (float)point.x, (float)point.z }, 7.0f, 2, 23u) * 4.0f; // So its edge isn't a straight line
            const float share = ease(degrees - SOFT, degrees + SOFT, bent);
            share > 0.0f ? paintPoint(ground, before, point, surface, share) : void();
        });
        CORE_ASSERT(degrees > 0.0f && degrees < 90.0f);
    }

    namespace
    {
        // Land at a place, in metres from the middle of ground that's this wide
        float findLand(GroundStart start, Vector2 at, float wide, std::uint32_t seed)
        {
            const float tall = std::clamp(wide * 0.09f, 3.0f, 60.0f);
            const float out = length(at) / (wide * 0.5f);
            const float hills = findHills(at, wide * 0.3f, 4, seed);
            CORE_ASSERT(wide > 0.0f);
            if (start == GroundStart::HILLS)
            {
                return hills * tall * 0.8f * ease(0.02f, 0.25f, out); // With somewhere level to stand in the middle
            }
            if (start == GroundStart::VALLEY)
            {
                const float bend = std::sin(at.y / wide * 7.0f) * wide * 0.06f;
                const float side = std::abs(at.x - bend) / (wide * 0.5f);
                return ease(0.12f, 0.8f, side) * tall * 2.0f + hills * tall * 0.45f * ease(0.1f, 0.4f, side) - (1.0f - ease(0.0f, 0.05f, side)) * tall * 0.08f;
            }
            if (start == GroundStart::ISLAND)
            {
                const float edge = out + hills * 0.18f;
                return (1.0f - ease(0.3f, 0.95f, edge)) * tall * 0.7f + (1.0f - ease(0.0f, 0.5f, edge)) * std::max(hills + 0.5f, 0.0f) * tall * 0.9f;
            }
            if (start == GroundStart::MOUNTAINS)
            {
                // Ridges with round tops, all around somewhere level, that come down again before the ground ends
                const float bent = findHills(at, wide * 0.42f, 4, seed + 40u);
                const float ridge = 1.0f - std::sqrt(bent * bent + 0.004f) * 1.7f;
                const float around = ease(0.12f, 0.6f, out) * (1.0f - ease(0.72f, 1.05f, out) * 0.85f);
                return std::pow(std::max(ridge, 0.0f), 1.5f) * tall * 2.2f * around;
            }
            if (start == GroundStart::BEACH)
            {
                // Down to the sea at the front, and up to dunes at the back
                const float back = at.y / (wide * 0.5f) + findHills(at, wide * 0.4f, 2, seed + 60u) * 0.12f;
                const float dunes = ease(0.25f, 0.75f, back) * wide * 0.055f * (1.0f + hills * 0.6f);
                return std::min(at.y, wide * 0.2f) / 12.0f + dunes + findHills(at, 5.0f, 2, seed + 61u) * 0.05f;
            }
            return 0.0f;
        }
    }

    PaintedGround makeGround(GroundStart start, int across, float apart, std::uint32_t seed)
    {
        constexpr int GRASS = 12; // Centimetres
        const float wide = (float)across * apart;
        PaintedGround ground(across);
        CORE_ASSERT(apart > 0.0f);
        eachPoint(ground.getArea(), [&ground, start, apart, wide, seed](GroundPoint point)
        {
            const Vector2 at = { (float)point.x * apart, (float)point.z * apart };
            const float varies = findHills(at, 9.0f, 2, seed + 7u);
            const float height = findLand(start, at, wide, seed);
            ground.setHeight(point, height);
            ground.setGrass(point, std::max((int)std::lround((float)GRASS * (1.0f + varies * 0.5f)), 3));
            const float tall = std::clamp(wide * 0.09f, 3.0f, 60.0f);
            const float side = std::abs(at.x - std::sin(at.y / wide * 7.0f) * wide * 0.06f) / (wide * 0.5f);
            const float dune = start == GroundStart::BEACH ? ease(0.6f, 0.85f, at.y / (wide * 0.5f) + varies * 0.25f) : 0.0f;
            const float sand = start == GroundStart::BEACH ? 1.0f - dune * 0.75f : start == GroundStart::ISLAND ? 1.0f - ease(0.06f, 0.16f, height / tall + varies * 0.03f) : 0.0f;
            const float soil = start == GroundStart::VALLEY ? 1.0f - ease(0.025f, 0.06f, side + varies * 0.012f) : 0.0f;
            const float snow = start == GroundStart::MOUNTAINS ? ease(1.0f, 1.35f, height / tall + varies * 0.15f) : 0.0f;
            CORE_ASSERT(tall > 0.0f);
            sand > 0.0f ? paintPoint(ground, ground, point, GroundSurface::SAND, sand) : void();
            soil > 0.0f ? paintPoint(ground, ground, point, GroundSurface::SOIL, soil) : void();
            snow > 0.0f ? paintPoint(ground, ground, point, GroundSurface::SNOW, snow) : void();
        });
        const float middle = ground.getHeight({ 0, 0 }); // So that what's there already still stands on it
        eachPoint(ground.getArea(), [&ground, middle](GroundPoint point) { ground.setHeight(point, ground.getHeight(point) - middle); });
        start != GroundStart::FLAT ? paintSteep(ground, apart, start == GroundStart::MOUNTAINS ? 40.0f : 34.0f, GroundSurface::ROCK) : void();
        CORE_ASSERT(ground.getAcross() == across);
        return ground;
    }
}
