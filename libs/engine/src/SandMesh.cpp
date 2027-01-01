#include "engine/SandMesh.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

#include <core/Assert.h>

#include "GroundCorners.h"

namespace engine
{
    namespace
    {
        constexpr float HANGS_DOWN = 0.05f; // Metres
        constexpr float DAMP_LIGHT = 0.45f; // Of what dry sand reflects

        // Colours are never below zero, and this is far quicker for them than std::lround
        unsigned char roundPart(float part)
        {
            constexpr float HALF = 0.5f;
            return (unsigned char)(part + HALF);
        }

        std::size_t findPlace(int x, int z)
        {
            CORE_ASSERT(x >= -1 && z >= -1 && x < LooseSand::AROUND - 1 && z < LooseSand::AROUND - 1);
            return LooseSand::findPlace(std::clamp(x + 1, 0, LooseSand::AROUND - 1), std::clamp(z + 1, 0, LooseSand::AROUND - 1), LooseSand::AROUND);
        }

        // Between the corners of the ground's squares, the way their triangles are filled in
        class Corners
        {
        public:
            Corners(const LooseSand& sand, GroundPoint first, const PaintedGround& ground, const GroundLook& look) : mPerSquare(sand.getPerSquare()), mFirst(first)
            {
                mSquares = std::max(1, LooseSand::TILE / mPerSquare);
                mLow = findSquare(first);
                for (int i = 0; i < (mSquares + 1) * (mSquares + 1); i++)
                {
                    mCorners.push_back(findCorner(ground, { mLow.x + i % (mSquares + 1), mLow.z + i / (mSquares + 1) }, look));
                }
                CORE_ASSERT(!mCorners.empty());
            }

            // How far into the tile
            GroundCorner find(int x, int z) const
            {
                const GroundPoint square = findSquare({ mFirst.x + std::min(x, LooseSand::TILE - 1), mFirst.z + std::min(z, LooseSand::TILE - 1) });
                const float inX = (float)(mFirst.x + x - square.x * mPerSquare) / (float)mPerSquare;
                const float inZ = (float)(mFirst.z + z - square.z * mPerSquare) / (float)mPerSquare;
                const std::size_t at = (std::size_t)((square.z - mLow.z) * (mSquares + 1) + square.x - mLow.x);
                const GroundCorner& right = mCorners[at + 1];
                const GroundCorner& below = mCorners[at + (std::size_t)mSquares + 1];
                CORE_ASSERT(inX >= 0.0f && inX <= 1.0f && inZ >= 0.0f && inZ <= 1.0f);
                return inX + inZ <= 1.0f ? mix(mCorners[at], right, below, inX, inZ) : mix(mCorners[at + (std::size_t)mSquares + 2], below, right, 1.0f - inX, 1.0f - inZ);
            }

        private:
            GroundPoint findSquare(GroundPoint point) const
            {
                const auto divide = [this](int number) { return (int)std::floor((float)number / (float)mPerSquare); };
                return { divide(point.x), divide(point.z) };
            }

            static GroundCorner mix(const GroundCorner& one, const GroundCorner& second, const GroundCorner& third, float toSecond, float toThird)
            {
                const float left = 1.0f - toSecond - toThird;
                const auto blend = [&one, &second, &third, left, toSecond, toThird](unsigned char Color::* pPart)
                {
                    return roundPart((float)(one.color.*pPart) * left + (float)(second.color.*pPart) * toSecond + (float)(third.color.*pPart) * toThird);
                };
                GroundCorner mixed;
                CORE_ASSERT(left > -0.001f);
                mixed.normal = one.normal * left + second.normal * toSecond + third.normal * toThird;
                for (std::size_t i = 0; i < mixed.shares.size(); i++)
                {
                    mixed.shares[i] = one.shares[i] * left + second.shares[i] * toSecond + third.shares[i] * toThird;
                }
                mixed.color = { blend(&Color::r), blend(&Color::g), blend(&Color::b), blend(&Color::a) };
                return mixed;
            }

            int mPerSquare = 0;
            GroundPoint mFirst{};
            GroundPoint mLow{}; // The square it begins in
            int mSquares = 0; // Each way
            std::vector<GroundCorner> mCorners;
        };

        // Between a point and those around it, as crests would zigzag from one point to the next and so would their shadows
        float findSmooth(const LooseSand::Heights& over, const LooseSand::Heights& ground, GroundPoint in)
        {
            constexpr std::size_t DOWN = LooseSand::AROUND;
            const std::size_t at = findPlace(in.x, in.z);
            CORE_ASSERT(in.x >= 0 && in.z >= 0 && in.x <= LooseSand::TILE && in.z <= LooseSand::TILE);
            const auto sum = [&over](std::size_t middle) { return over[middle - 1] + 2.0f * over[middle] + over[middle + 1]; };
            return ground[at] + (sum(at - DOWN) + 2.0f * sum(at) + sum(at + DOWN)) / 16.0f;
        }

        // The ground's own, tilted by as much as the sand differs from it
        Vector3 tilt(Vector3 normal, const LooseSand::Heights& over, GroundPoint in, int every, float cell)
        {
            const auto findOver = [&over](int x, int z) { return over[findPlace(x, z)]; };
            const auto findAcross = [&findOver, in](int x) { return (findOver(x, in.z - 1) + findOver(x, in.z) * 2.0f + findOver(x, in.z + 1)) * 0.25f; };
            const auto findDown = [&findOver, in](int z) { return (findOver(in.x - 1, z) + findOver(in.x, z) * 2.0f + findOver(in.x + 1, z)) * 0.25f; };
            const int left = std::max(in.x - every, -1);
            const int right = std::min(in.x + every, LooseSand::AROUND - 2);
            const int up = std::max(in.z - every, -1);
            const int down = std::min(in.z + every, LooseSand::AROUND - 2);
            const float alongX = (findAcross(right) - findAcross(left)) / ((float)(right - left) * cell);
            const float alongZ = (findDown(down) - findDown(up)) / ((float)(down - up) * cell);
            const Vector3 tilted = { normal.x - alongX * normal.y, normal.y, normal.z - alongZ * normal.y };
            CORE_ASSERT(length(tilted) > 0.0f);
            return tilted * (length(normal) / length(tilted));
        }

        void makeRoom(MeshData& data, int across)
        {
            const std::size_t corners = (std::size_t)across * (std::size_t)across + (std::size_t)across * 4;
            CORE_ASSERT(across > 1);
            data.positions.reserve(corners);
            data.normals.reserve(corners);
            data.texturePlaces.reserve(corners);
            data.bakedPlaces.reserve(corners);
            data.colors.reserve(corners);
            data.indices.reserve((std::size_t)(across - 1) * (std::size_t)(across + 3) * 6);
        }

        void addCorner(MeshData& data, const GroundCorner& corner, Vector3 position, float damp)
        {
            const auto darken = [damp](unsigned char part) { return roundPart((float)part * (1.0f + (DAMP_LIGHT - 1.0f) * damp)); };
            CORE_ASSERT(damp >= 0.0f && damp <= 1.0f);
            data.positions.push_back(position);
            data.normals.push_back(corner.normal);
            data.texturePlaces.push_back({ corner.shares[1], corner.shares[2] });
            data.bakedPlaces.push_back({ corner.shares[3], corner.shares[4] });
            data.colors.push_back({ darken(corner.color.r), darken(corner.color.g), darken(corner.color.b), corner.color.a });
        }

        // Each edge once more a little lower down, with what joins the two, facing out
        void addSkirt(MeshData& data, int across)
        {
            for (int side = 0; side < 4; side++)
            {
                const std::size_t first = data.positions.size();
                const auto findOwn = [side, across](int i) { return side == 0 ? i : side == 1 ? (across - 1) * across + i : side == 2 ? i * across : i * across + across - 1; };
                const bool isTurned = side == 0 || side == 3;
                for (int i = 0; i < across; i++)
                {
                    const std::size_t own = (std::size_t)findOwn(i);
                    data.positions.push_back(data.positions[own] - Vector3{ 0.0f, HANGS_DOWN, 0.0f });
                    data.normals.push_back(Vector3(data.normals[own]));
                    data.texturePlaces.push_back(Vector2(data.texturePlaces[own]));
                    data.bakedPlaces.push_back(Vector2(data.bakedPlaces[own]));
                    data.colors.push_back(Color(data.colors[own]));
                }
                for (int i = 0; i + 1 < across; i++)
                {
                    const unsigned short one = (unsigned short)findOwn(isTurned ? i + 1 : i);
                    const unsigned short next = (unsigned short)findOwn(isTurned ? i : i + 1);
                    const unsigned short oneLow = (unsigned short)(first + (std::size_t)(isTurned ? i + 1 : i));
                    const unsigned short nextLow = (unsigned short)(first + (std::size_t)(isTurned ? i : i + 1));
                    data.indices.insert(data.indices.end(), { one, oneLow, next, next, oneLow, nextLow });
                }
            }
            CORE_ASSERT(data.positions.size() == (std::size_t)(across * across + across * 4));
        }
    }

    MeshData makeSandMesh(const LooseSand& sand, std::size_t tile, const PaintedGround& ground, const GroundLook& look, int every)
    {
        MeshData data;
        if (!CORE_ASSERT(every > 0 && LooseSand::TILE % every == 0) || !CORE_ASSERT(tile < sand.getTileCount()))
        {
            return data;
        }
        LooseSand::Heights heights{};
        LooseSand::Heights bed{};
        sand.readSurface(tile, heights);
        sand.readGround(tile, bed);
        const GroundPoint place = sand.getTile(tile).place;
        const GroundPoint first = { place.x * LooseSand::TILE, place.z * LooseSand::TILE };
        const Corners corners(sand, first, ground, look);
        const float cell = sand.getCell();
        const int across = LooseSand::TILE / every + 1;
        const LooseSand::Grains& grains = *sand.getTile(tile).pGrains;
        LooseSand::Heights over{};
        std::transform(heights.begin(), heights.end(), bed.begin(), over.begin(), [](float height, float under) { return height - under; });
        makeRoom(data, across);
        for (int i = 0; i < across * across; i++)
        {
            const GroundPoint in = { i % across * every, i / across * every };
            GroundCorner corner = corners.find(in.x, in.z);
            corner.normal = tilt(corner.normal, over, in, every, cell);
            const Vector3 position = { (float)(first.x + in.x) * cell, findSmooth(over, bed, in), (float)(first.z + in.z) * cell };
            const bool isInside = in.x < LooseSand::TILE && in.z < LooseSand::TILE;
            addCorner(data, corner, position, isInside ? LooseSand::findDamp(grains[LooseSand::findPlace(in.x, in.z, LooseSand::TILE)]) : sand.getDamp({ first.x + in.x, first.z + in.z }));
        }
        for (int i = 0; i < (across - 1) * (across - 1); i++)
        {
            const unsigned short corner = (unsigned short)(i / (across - 1) * across + i % (across - 1));
            const unsigned short below = (unsigned short)(corner + across);
            const unsigned short right = (unsigned short)(corner + 1);
            data.indices.insert(data.indices.end(), { corner, below, right, right, below, (unsigned short)(below + 1) });
        }
        addSkirt(data, across);
        CORE_ASSERT(data.positions.size() == data.colors.size());
        return data;
    }
}
