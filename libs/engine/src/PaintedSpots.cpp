#include "engine/PaintedSpots.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <map>
#include <optional>

#include <core/Assert.h>

#include "PackedText.h"

namespace engine
{
    namespace
    {
        constexpr float ACROSS = 16.0f; // Metres of one small square
        constexpr float PER_METRE = 100.0f; // Steps that are kept
        constexpr float PER_SIZE = 50.0f;
        constexpr float PER_TURN = 64.0f;
        constexpr float SMALLEST = 0.1f;
        constexpr float LARGEST = 5.0f;

        // One as whole numbers: its place in its square, its size and its turn
        using Steps = std::array<std::int32_t, 4>;

        std::optional<std::vector<Steps>> readSquare(const std::string& text)
        {
            PackedText packed(text);
            const std::int32_t count = packed.takeStep();
            if (count <= 0 || count > (std::int32_t)PaintedSpots::MOST)
            {
                return std::nullopt;
            }
            std::vector<Steps> all;
            Steps last{};
            for (std::int32_t i = 0; i < count; i++)
            {
                std::for_each(last.begin(), last.end(), [&packed](std::int32_t& step) { step = (std::int32_t)((std::uint32_t)step + (std::uint32_t)packed.takeStep()); });
                all.push_back(last);
            }
            CORE_ASSERT(all.size() == (std::size_t)count);
            return packed.isGood() ? std::optional(std::move(all)) : std::nullopt;
        }

        PaintedSpots::Spot toSpot(SquareName square, const Steps& steps)
        {
            CORE_ASSERT(PER_TURN > 0.0f);
            return { { (float)square.x * ACROSS + (float)steps[0] / PER_METRE, (float)square.z * ACROSS + (float)steps[1] / PER_METRE }, (float)steps[2] / PER_SIZE, (float)steps[3] / PER_TURN };
        }

        SquareName findSquare(Vector2 at)
        {
            CORE_ASSERT(std::isfinite(at.x + at.y));
            return { (int)std::floor(at.x / ACROSS), (int)std::floor(at.y / ACROSS) };
        }

        Steps toSteps(const PaintedSpots::Spot& spot, SquareName square)
        {
            CORE_ASSERT(spot.size > 0.0f);
            const float turn = spot.turn - std::floor(spot.turn);
            return { (std::int32_t)std::lround((spot.at.x - (float)square.x * ACROSS) * PER_METRE), (std::int32_t)std::lround((spot.at.y - (float)square.z * ACROSS) * PER_METRE),
                     (std::int32_t)std::lround(std::clamp(spot.size, SMALLEST, LARGEST) * PER_SIZE), (std::int32_t)std::lround(turn * PER_TURN) % (std::int32_t)PER_TURN };
        }
    }

    bool PaintedSpots::add(const Spot& spot)
    {
        const bool isIn = std::isfinite(spot.at.x + spot.at.y + spot.size + spot.turn) && std::abs(spot.at.x) <= FURTHEST && std::abs(spot.at.y) <= FURTHEST;
        if (!isIn || mSpots.size() >= MOST)
        {
            return false;
        }
        const SquareName square = findSquare(spot.at);
        mSpots.push_back(toSpot(square, toSteps(spot, square)));
        CORE_ASSERT(mSpots.size() <= MOST);
        return true;
    }

    bool PaintedSpots::hasNear(Vector2 at, float distance) const
    {
        CORE_ASSERT(distance >= 0.0f);
        return std::any_of(mSpots.begin(), mSpots.end(), [at, distance](const Spot& spot) { return std::hypot(spot.at.x - at.x, spot.at.y - at.y) < distance; });
    }

    std::size_t PaintedSpots::remove(Vector2 at, float distance)
    {
        CORE_ASSERT(distance >= 0.0f);
        return std::erase_if(mSpots, [at, distance](const Spot& spot) { return std::hypot(spot.at.x - at.x, spot.at.y - at.y) < distance; });
    }

    // In an order that only their places decide, so that a file is the same however they were painted
    core::Data PaintedSpots::write() const
    {
        std::map<SquareName, std::vector<Steps>> squares;
        for (const Spot& spot : mSpots)
        {
            const SquareName square = findSquare(spot.at);
            squares[square].push_back(toSteps(spot, square));
        }
        core::Data data = core::Data::makeGroup();
        for (std::pair<const SquareName, std::vector<Steps>>& square : squares)
        {
            std::sort(square.second.begin(), square.second.end());
            PackedText packed;
            packed.addStep((std::int32_t)square.second.size());
            Steps last{};
            for (const Steps& steps : square.second)
            {
                for (std::size_t i = 0; i < steps.size(); i++)
                {
                    packed.addStep(steps[i] - last[i]);
                }
                last = steps;
            }
            data.set(square.first.write(), packed.write());
        }
        CORE_ASSERT(data.getCount() <= mSpots.size());
        return data;
    }

    PaintedSpots PaintedSpots::read(const core::Data& data)
    {
        PaintedSpots spots;
        for (std::size_t i = 0; data.isGroup() && i < data.getCount(); i++)
        {
            const std::optional<SquareName> square = SquareName::read(data.getName(i));
            const std::vector<Steps> all = readSquare(data.at(i).getText()).value_or(std::vector<Steps>());
            bool hasRoom = true;
            for (std::size_t j = 0; square.has_value() && hasRoom && j < all.size(); j++)
            {
                hasRoom = spots.add(toSpot(*square, all[j]));
            }
        }
        CORE_ASSERT(spots.getCount() <= MOST);
        return spots;
    }

    std::string PaintedSpots::findProblem(const core::Data& data)
    {
        if (!data.isGroup() && !data.isNothing())
        {
            return "has to be a group of small squares by name, such as { \"0,0\": \"...\" }";
        }
        for (std::size_t i = 0; i < data.getCount(); i++)
        {
            if (!SquareName::read(data.getName(i)).has_value() || !readSquare(data.at(i).getText()).has_value())
            {
                return "has a small square that can't be read, \"" + data.getName(i) + "\"";
            }
        }
        CORE_ASSERT(data.isGroup() || data.getCount() == 0);
        return {};
    }
}
