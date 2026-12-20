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
        // Puffs in one layer that can be seen from the eye, the furthest first, and good until the next time. Those of a nearer
        // layer, found already from the same place, can hide some.
        std::span<const Puff> find(const Clouds& clouds, std::size_t layer, const Matrix& toClip, Vector3 eye, Vector3 sun, const CloudPuffs* pFront = nullptr);

        // The same over a few frames, for layers that aren't close. In between it gives what it found last, which is getMoved()
        // too far along.
        std::span<const Puff> findSlowly(const Clouds& clouds, std::size_t layer, const Matrix& toClip, Vector3 eye, Vector3 sun, const CloudPuffs* pFront);
        // How far the eye has gone past the clouds since it was where they were found from
        Vector3 getMoved(const Clouds& clouds, Vector3 eye) const;

        // The same, a little at a time: refresh every part of every level, then for each view from there add them all and
        // finish. What was found last stays good until the next finish.
        static constexpr std::size_t LEVELS = 7; // Each with places larger than the last
        void begin(const Clouds& clouds, std::size_t layer, Vector3 eye, Vector3 sun, int turns, const CloudPuffs* pFront);
        void refresh(std::size_t level, int part, int parts);
        void addLevel(std::size_t which, const Matrix& toClip, int part, int parts);
        std::span<const Puff> finish();

        // Metres from the eye, past which there are none, once some have been found
        float getReach() const;
        // About how many times over those that were found cover the picture
        float getLayers() const { return mFoundLayers; }
        // Metres up or down to a layer
        static float getRoom(const Clouds& clouds, std::size_t layer, Vector3 eye);

    private:
        static constexpr int REACHES = 12; // Places each way
        static constexpr int ACROSS = REACHES * 2 + 6;
        static constexpr int MOST_UP = 24;

        static constexpr int USUAL_TURNS = 64; // How many times they have to be found to bring every place up to date

        static constexpr int WAYS = 128; // Looked past a nearer layer, along each side of a square of every way

        enum class Way : std::uint8_t
        {
            UNKNOWN,
            CLEAR,
            HIDDEN
        };
        enum class Care : std::uint8_t
        {
            USUAL,
            MORE
        };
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

        float getRoom() const;
        [[nodiscard]] bool isOutOfReach(const Level& level) const; // Wherever it's looked from, none of it is near enough
        void fit(const CloudLayer& layer);
        void fill(Column& column, const Level& level, Vector3 sun) const;
        float getSolid(Vector2 place, float height, float amount, float more) const;
        float readNoise(Vector3 place) const;
        const Column& getColumn(const Level& level, std::int64_t x, std::int64_t z) const;
        float getAmount(Vector2 place) const; // In the clouds' own space
        Corner makeCorner(const Level& level, Vector3 offset, Vector2 side) const;
        [[nodiscard]] bool isHidden(const Card& card) const;
        [[nodiscard]] bool isPlaceHidden(Vector3 offset, float away, Care care) const;
        float getSolidAt(const Level& level, Vector3 offset, int up, Care care) const;
        float getFlatness(const Level& level, float steepness) const;
        [[nodiscard]] bool isBehindFront(const Card& card);
        [[nodiscard]] bool isWayHidden(Vector3 offset);
        void addPart(const Level& level, const Card& card, Vector2 corner, float size);
        void addPuff(const Level& level, Vector3 offset, float share, const Matrix& toClip);

        std::array<Level, LEVELS> mLevels;
        std::vector<std::uint8_t> mNoise;
        std::vector<Puff> mPuffs;
        std::vector<Puff> mSorted;
        std::vector<std::uint32_t> mOrder;
        // While finding them
        const Clouds* mpClouds = nullptr;
        const CloudPuffs* mpFront = nullptr;
        std::size_t mLayer = 0;
        std::size_t mLastLayer = SIZE_MAX;
        CloudLayer mLook;
        Vector3 mSun{};
        double mX = 0.0; // The eye in the clouds' own space
        double mZ = 0.0;
        double mDriftX = 0.0;
        double mDriftZ = 0.0;
        Vector2 mWay = { 1.0f, 0.0f };
        float mHeight = 0.0f;
        float mSqueeze = 1.0f;
        float mFilled = 0.0f;
        int mTurn = 0;
        int mTurns = USUAL_TURNS;
        float mLayers = 0.0f;
        int mStep = 0;
        Matrix mToClip{};
        std::vector<Way> mWays;
        // Where they were found from last
        double mFoundX = 0.0;
        double mFoundZ = 0.0;
        float mFoundHeight = 0.0f;
        float mFoundLayers = 0.0f;
    };
}
