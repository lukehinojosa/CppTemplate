#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include "creatures/Skin.h"

namespace creatures
{
    // Puts a skin's triangles together
    class SkinBuilder
    {
    public:
        explicit SkinBuilder(float rounder);

        // A tube along some places, bent by the bones between them
        struct Tube
        {
            std::vector<engine::Vector3> places;
            std::vector<float> radii;
            std::vector<float> flatness;
            std::size_t firstBone = 0;
            engine::Color color = engine::GRAY;
            engine::Color under = engine::GRAY;
        };
        void addTube(const Tube& tube);
        // Moved by one bone
        void addBall(const engine::Matrix& place, std::size_t bone, engine::Color color, float lowest = -1.0e9f);
        void addBox(const engine::Matrix& place, std::size_t bone, engine::Color color);
        void addCone(const engine::Matrix& place, std::size_t bone, engine::Color color);

        std::vector<Skin::Part> takeParts() { return std::move(mParts); }

    private:
        struct Ring
        {
            engine::Vector3 middle{};
            engine::Vector3 along{};
            float radius = 0.0f;
            float flatness = 1.0f;
            float place = 0.0f; // Which length of the tube, and how far along it
        };

        struct Follow
        {
            std::array<unsigned char, 4> bones{};
            std::array<float, 4> shares{};
        };

        std::vector<Ring> makeRings(const Tube& tube) const;
        static void addEnd(std::vector<Ring>& rings, const Ring& last, float way, int steps);
        Follow follow(const Tube& tube, float place);
        // Makes room for so many more bones and corners
        void makeRoom(std::size_t bones, std::size_t corners);
        unsigned char useBone(std::size_t bone);
        void addCorner(engine::Vector3 position, engine::Color color, const Follow& moves);
        void addTriangle(std::size_t a, std::size_t b, std::size_t c);
        void smooth(std::size_t from);

        Skin::Part& get() { return mParts.back(); }

        std::vector<Skin::Part> mParts;
        int mSides = 14;
        int mRings = 5; // For each length
    };
}
