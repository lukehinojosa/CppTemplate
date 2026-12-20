#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

#include "engine/Clouds.h"
#include "engine/Math.h"

namespace engine
{
    // Cards that face the eye, for going through clouds without a fast graphics card. Each stands for the cloud in one place,
    // and they're larger further away. What's drawn on them comes from the same noise as every other detail.
    class CloudPuffs
    {
    public:
        struct Corner
        {
            Vector3 offset{}; // Metres from the eye
            Vector2 side{};
            float amount = 0.0f; // Of cloud, or how much more of it larger weather gives
            float shade = 0.0f; // How much cloud is between it and the sun
        };
        struct Puff
        {
            std::array<Corner, 4> corners{};
            float away = 0.0f;
            float thickness = 0.0f; // Kilometres of cloud it stands for, or under 0 when its corners have the whole amount
        };

        // The noise is cloudNoise's picture
        void setNoise(std::span<const std::uint8_t> picture);
        [[nodiscard]] bool hasNoise() const { return !mNoise.empty(); }
        // Puffs in one layer that can be seen from the eye, the furthest first, and good until the next time
        std::span<const Puff> find(const Clouds& clouds, std::size_t layer, const Matrix& toClip, Vector3 eye, Vector3 sun);

        // Metres from the eye, past which there are none, once some have been found
        float getReach() const;
        // About how many times over those that were found cover the picture
        float getLayers() const { return mLayers; }

    private:
        static constexpr std::size_t LEVELS = 7; // Each with places larger than the last
        static constexpr int REACHES = 12; // Places each way
        static constexpr int ACROSS = REACHES * 2 + 6;
        static constexpr int MOST_UP = 24;

        struct Place
        {
            float solid = 0.0f;
            float most = 0.0f; // What it could be nearby
            float shade = 0.0f;
        };
        struct Column
        {
            std::int64_t x = INT64_MIN;
            std::int64_t z = INT64_MIN;
            float amount = 0.0f;
            float most = 0.0f;
            std::array<Place, MOST_UP> places{};
        };
        struct Card
        {
            Vector3 middle{};
            Vector3 right{};
            Vector3 up{};
            float thickness = 0.0f;
        };
        struct Level
        {
            float size = 1.0f;
            float tall = 1.0f;
            int up = 1;
            std::vector<Column> columns;
        };

        void fit(const CloudLayer& layer);
        void fill(Column& column, const Level& level, Vector3 sun) const;
        void refresh(std::size_t level, Vector3 sun);
        float getSolid(Vector2 place, float height, float amount, float more) const;
        float readNoise(Vector3 place) const;
        const Column& getColumn(const Level& level, std::int64_t x, std::int64_t z) const;
        float getAmount(Vector2 place) const; // In the clouds' own space
        Corner makeCorner(const Level& level, Vector3 offset, Vector2 side) const;
        [[nodiscard]] bool isHidden(const Card& card) const;
        [[nodiscard]] bool isPlaceHidden(Vector3 offset, float away) const;
        void addPart(const Level& level, const Card& card, Vector2 corner, float size);
        void addLevel(std::size_t which, const Matrix& toClip);
        void addPuff(const Level& level, Vector3 offset, float share, const Matrix& toClip);

        std::array<Level, LEVELS> mLevels;
        std::vector<std::uint8_t> mNoise;
        std::vector<Puff> mPuffs;
        std::vector<Puff> mSorted;
        std::vector<std::uint32_t> mOrder;
        // While finding them
        const Clouds* mpClouds = nullptr;
        std::size_t mLayer = 0;
        std::size_t mLastLayer = SIZE_MAX;
        CloudLayer mLook;
        double mX = 0.0; // The eye in the clouds' own space
        double mZ = 0.0;
        double mDriftX = 0.0;
        double mDriftZ = 0.0;
        Vector2 mWay = { 1.0f, 0.0f };
        float mHeight = 0.0f;
        float mSqueeze = 1.0f;
        float mFilled = 0.0f;
        int mTurn = 0;
        float mLayers = 0.0f;
    };
}
