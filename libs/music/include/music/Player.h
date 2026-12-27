#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

#include "Score.h"

namespace music
{
    // When a change that's asked for happens
    enum class When
    {
        BEAT,
        BAR,
        END // Of the part that's playing
    };

    // Where a song has come to
    struct Place
    {
        bool isPlaying = false;
        double tick = 0.0; // From the start of the song, and below 0 while counting in
        int part = -1;
        std::uint32_t beats = 0; // How many have gone by since it was made
        bool isBar = false; // Whether the last of those began a bar
    };

    // Plays a song note by note, so it can change while it plays. One thread tells it what to do, and another may call
    // fill(), which never waits.
    class Player
    {
    public:
        Player();
        ~Player();
        Player(const Player&) = delete;
        Player& operator=(const Player&) = delete;

        // Goes on from where it was, so a song can be changed while it's heard
        void setScore(std::shared_ptr<const Score> score);
        [[nodiscard]] bool hasScore() const { return !mKept.empty(); }

        // From this bar on, after so many of clicking
        void play(int bar = 0, int countIn = 0);
        void stop(); // What's heard rings out
        // To another part of the song, by its number
        void go(int part, When when = When::BAR);
        // Which instruments are heard, from 0 to 1
        void setIntensity(float intensity) { mIntensity.store(intensity, std::memory_order_relaxed); }
        float getIntensity() const { return mIntensity.load(std::memory_order_relaxed); }
        void setVolume(float volume) { mVolume.store(volume, std::memory_order_relaxed); }
        void setClick(bool isOn) { mHasClick.store(isOn, std::memory_order_relaxed); }
        // Whether a song without parts starts again at its end
        void setRound(bool isRound) { mIsRound.store(isRound, std::memory_order_relaxed); }

        // Played by hand
        void press(int instrument, int key, float loud);
        void letGo(int instrument, int key);
        void letGoAll();

        Place getPlace() const;
        // How loud it was just now, from 0 to 1
        float getLoudness() const { return mLoudness.load(std::memory_order_relaxed); }

        // Both sides in turn, at RATE. For the thread that makes sound.
        void fill(std::span<float> samples);

    private:
        class Band;

        struct Order
        {
            enum class Kind : std::uint8_t
            {
                PLAY,
                STOP,
                GO,
                PRESS,
                LET_GO,
                LET_GO_ALL
            };

            Kind kind = Kind::STOP;
            int first = 0;
            int second = 0;
            float loud = 0.0f;
        };

        static constexpr std::size_t MOST_ORDERS = 256;

        void order(const Order& order);

        std::vector<std::shared_ptr<const Score>> mKept; // The one in use and any newer
        std::atomic<const Score*> mpWaiting{ nullptr };
        std::atomic<const Score*> mpUsed{ nullptr };
        std::array<Order, MOST_ORDERS> mOrders{};
        std::atomic<std::uint32_t> mOrdered{ 0 };
        std::atomic<std::uint32_t> mDone{ 0 };
        std::atomic<float> mIntensity{ 0.0f };
        std::atomic<float> mVolume{ 1.0f };
        std::atomic<bool> mHasClick{ false };
        std::atomic<bool> mIsRound{ true };

        std::atomic<bool> mIsPlaying{ false };
        std::atomic<double> mTick{ 0.0 };
        std::atomic<int> mPart{ -1 };
        std::atomic<std::uint32_t> mBeats{ 0 };
        std::atomic<bool> mIsBar{ false };
        std::atomic<float> mLoudness{ 0.0f };

        std::unique_ptr<Band> mpBand; // Only the thread that makes sound touches it
    };

    // The whole song once, with what rings on after it, both sides in turn at RATE
    std::vector<float> renderSong(const Song& song, float intensity, const SoundLoader& loadSound = {});
}
