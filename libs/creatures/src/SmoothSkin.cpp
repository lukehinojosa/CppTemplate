#include "SmoothSkin.h"

#include <algorithm>
#include <array>
#include <cmath>

#include "BodyField.h"
#include "Wrap.h"
#include "core/Assert.h"

using engine::Vector3;

namespace creatures
{
    namespace
    {
        constexpr int UNTANGLE_ROUNDS = 80;
        constexpr std::size_t MOST_CORNERS = 60000; // In one part, so that it can be counted in unsigned shorts

        // Splits a skin into parts that each have few enough corners and bones to be drawn in one go
        class Splitter
        {
        public:
            explicit Splitter(std::size_t corners) : mLocal(corners, -1), mOwner(corners, -1) { mParts.emplace_back(); }

            void add(const Wrapped& wrapped, const std::vector<BodyField::Shares>& shares, const std::vector<engine::Color>& colors, std::size_t triangle)
            {
                const std::size_t first = triangle * 3;
                if (!fits(shares, wrapped.indices, first))
                {
                    mParts.emplace_back();
                }
                for (std::size_t i = first; i < first + 3; i++)
                {
                    const std::uint32_t corner = wrapped.indices[i];
                    if (mOwner[corner] != (int)mParts.size() - 1)
                    {
                        addCorner(wrapped, shares[corner], colors[corner], corner);
                    }
                    mParts.back().shape.indices.push_back((unsigned short)mLocal[corner]);
                }
                CORE_ASSERT(mParts.back().shape.indices.size() % 3 == 0);
                CORE_ASSERT(mParts.back().bones.size() <= engine::MOST_BONES);
            }

            std::vector<Skin::Part> take() { return std::move(mParts); }

        private:
            bool fits(const std::vector<BodyField::Shares>& shares, const std::vector<std::uint32_t>& indices, std::size_t first) const
            {
                const Skin::Part& part = mParts.back();
                std::size_t newBones = 0;
                for (std::size_t i = first; i < first + 3; i++)
                {
                    const BodyField::Shares& corner = shares[indices[i]];
                    for (std::size_t j = 0; j < 4; j++)
                    {
                        const bool isNew = corner.shares[j] > 0.0f && std::find(part.bones.begin(), part.bones.end(), corner.bones[j]) == part.bones.end();
                        newBones += isNew ? 1 : 0;
                    }
                }
                CORE_ASSERT(newBones <= 12);
                return part.bones.size() + newBones <= engine::MOST_BONES && part.shape.positions.size() + 3 <= MOST_CORNERS;
            }

            unsigned char useBone(std::size_t bone)
            {
                std::vector<std::size_t>& bones = mParts.back().bones;
                const auto it = std::find(bones.begin(), bones.end(), bone);
                const std::size_t number = (std::size_t)(it - bones.begin());
                if (it == bones.end())
                {
                    bones.push_back(bone);
                }
                CORE_ASSERT(number < engine::MOST_BONES);
                return (unsigned char)number;
            }

            void addCorner(const Wrapped& wrapped, const BodyField::Shares& shares, engine::Color color, std::uint32_t corner)
            {
                engine::MeshData& shape = mParts.back().shape;
                std::array<unsigned char, 4> bones{};
                for (std::size_t j = 0; j < 4; j++)
                {
                    bones[j] = shares.shares[j] > 0.0f ? useBone(shares.bones[j]) : (unsigned char)0;
                }
                mLocal[corner] = (int)shape.positions.size();
                mOwner[corner] = (int)mParts.size() - 1;
                shape.positions.push_back(wrapped.positions[corner]);
                shape.normals.push_back(wrapped.normals[corner]);
                shape.colors.push_back(color);
                shape.bones.push_back(bones);
                shape.boneShares.push_back(shares.shares);
                CORE_ASSERT(shape.positions.size() <= MOST_CORNERS);
                CORE_ASSERT(shape.bones.size() == shape.positions.size());
            }

            std::vector<Skin::Part> mParts;
            std::vector<int> mLocal; // Each corner's number in the part it was last put in
            std::vector<int> mOwner; // And which part that was
        };

        void untangle(Wrapped& wrapped)
        {
            // Where folding a limb back crumpled the skin, smooth just those places until it lies flat again
            const std::size_t count = wrapped.positions.size();
            std::vector<Vector3> sums(count);
            std::vector<float> neighbours(count);
            std::vector<char> isBad(count);
            CORE_ASSERT(wrapped.indices.size() % 3 == 0);
            for (int round = 0; round < UNTANGLE_ROUNDS; round++)
            {
                std::fill(isBad.begin(), isBad.end(), (char)0);
                std::fill(sums.begin(), sums.end(), Vector3{});
                std::fill(neighbours.begin(), neighbours.end(), 0.0f);
                bool isAnyBad = false;
                for (std::size_t i = 0; i < wrapped.indices.size(); i += 3)
                {
                    const std::array<std::uint32_t, 3> corners = { wrapped.indices[i], wrapped.indices[i + 1], wrapped.indices[i + 2] };
                    const std::array<Vector3, 3> at = { wrapped.positions[corners[0]], wrapped.positions[corners[1]], wrapped.positions[corners[2]] };
                    const Vector3 face = cross(at[1] - at[0], at[2] - at[0]);
                    const bool isBackwards = dot(face, wrapped.normals[corners[0]] + wrapped.normals[corners[1]] + wrapped.normals[corners[2]]) < 0.0f;
                    for (std::size_t k = 0; k < 3; k++)
                    {
                        sums[corners[k]] = sums[corners[k]] + at[(k + 1) % 3] + at[(k + 2) % 3];
                        neighbours[corners[k]] += 2.0f;
                        isBad[corners[k]] = (char)(isBad[corners[k]] | (isBackwards ? 1 : 0));
                    }
                    isAnyBad = isAnyBad || isBackwards;
                }
                if (!isAnyBad)
                {
                    break;
                }
                // And the ring around them, so there's room to smooth it out
                for (std::size_t i = 0; i < wrapped.indices.size(); i += 3)
                {
                    const bool isNear = (isBad[wrapped.indices[i]] | isBad[wrapped.indices[i + 1]] | isBad[wrapped.indices[i + 2]]) == 1;
                    for (std::size_t k = 0; k < 3 && isNear; k++)
                    {
                        isBad[wrapped.indices[i + k]] = (char)(isBad[wrapped.indices[i + k]] | 2);
                    }
                }
                for (std::size_t i = 0; i < count; i++)
                {
                    if (isBad[i] != 0 && neighbours[i] > 0.0f)
                    {
                        wrapped.positions[i] = engine::lerp(wrapped.positions[i], sums[i] / neighbours[i], 0.6f);
                    }
                }
            }
        }
    }

    float findCell(const Design& design, float rounder)
    {
        CORE_ASSERT(rounder >= 0.0f && rounder <= 1.0f);
        CORE_ASSERT(!design.spine.empty());
        Vector3 lowest = design.spine.front().place;
        Vector3 highest = lowest;
        const auto take = [&lowest, &highest](Vector3 place)
        {
            lowest = { std::min(lowest.x, place.x), std::min(lowest.y, place.y), std::min(lowest.z, place.z) };
            highest = { std::max(highest.x, place.x), std::max(highest.y, place.y), std::max(highest.z, place.z) };
        };
        std::for_each(design.spine.begin(), design.spine.end(), [&take](const SpinePoint& point) { take(point.place); });
        std::vector<float> roots;
        for (const LimbDesign& limb : design.getAllLimbs())
        {
            std::for_each(limb.joints.begin(), limb.joints.end(), take);
            roots.push_back(limb.radii.front());
        }
        const Vector3 size = highest - lowest;
        const float longest = std::max({ size.x, size.y, size.z, 0.001f });
        float cell = longest / (90.0f + 70.0f * rounder);
        if (!roots.empty())
        {
            // Enough across the thinner limbs to keep them round, but not without end
            std::nth_element(roots.begin(), roots.begin() + (std::ptrdiff_t)(roots.size() / 4), roots.end());
            cell = std::clamp(roots[roots.size() / 4] / (1.6f + 1.0f * rounder), longest / (220.0f + 30.0f * rounder), cell);
        }
        return cell;
    }

    std::vector<Skin::Part> makeSmoothParts(const Design& design, float rounder)
    {
        const float cell = findCell(design, rounder);
        const BodyField field(design, cell);
        Wrapped wrapped = wrap(field, cell);
        std::vector<BodyField::Shares> shares;
        std::vector<engine::Color> colors;
        shares.reserve(wrapped.positions.size());
        colors.reserve(wrapped.positions.size());
        for (std::size_t i = 0; i < wrapped.positions.size(); i++)
        {
            shares.push_back(field.findShares(wrapped.positions[i]));
            colors.push_back(field.findColor(wrapped.positions[i], wrapped.normals[i]));
            field.foldBack(wrapped.positions[i], wrapped.normals[i], shares.back());
        }
        untangle(wrapped);
        Splitter splitter(wrapped.positions.size());
        for (std::size_t i = 0; i < wrapped.indices.size() / 3; i++)
        {
            splitter.add(wrapped, shares, colors, i);
        }
        std::vector<Skin::Part> parts = splitter.take();
        CORE_ASSERT(!parts.empty());
        std::for_each(parts.begin(), parts.end(), [](Skin::Part& part) { part.isBothSides = true; });
        CORE_ASSERT(!parts.front().shape.positions.empty());
        return parts;
    }
}
