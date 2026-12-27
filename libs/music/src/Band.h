#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

#include "Room.h"
#include "Voice.h"
#include "music/Player.h"

namespace music
{
    // Everything that's heard, and where in the song it is
    class Player::Band
    {
    public:
        struct Wishes
        {
            float intensity = 0.0f;
            bool hasClick = false;
            bool isRound = true;
        };

        Band();

        // The one before isn't used any more when this is done
        void setScore(const Score& score);
        void obey(const Order& order);
        // Up to Voice::MOST samples of each side. Gives back how many it made.
        std::size_t make(std::span<float> left, std::span<float> right, const Wishes& wishes);

        Place place;

    private:
        static constexpr std::size_t VOICES = 56;
        static constexpr std::size_t MOST_TRACKS = 64;

        void startAt(int bar, int countIn);
        void enter(int tick);
        void findRange();
        // At the end of a part, or where a change was asked for
        void moveOn(const Wishes& wishes);
        int findChange() const;
        void playDue();
        void countBeats(const Wishes& wishes);
        void startNote(const Score::Event& event, bool isByHand);
        void letGo(int instrument, int key);
        void click(bool isBar);
        Voice& findVoice();
        void mix(std::span<float> left, std::span<float> right, const Wishes& wishes);

        const Score* mpScore = nullptr;
        std::vector<Voice> mVoices;
        Room mRoom;
        std::array<float, MOST_TRACKS> mHeard{}; // How much of each instrument
        std::array<Recording, 2> mClicks;
        double mTick = 0.0;
        std::size_t mNext = 0; // Of the score's events
        int mRangeEnd = 0;
        int mPart = -1;
        int mWanted = -1;
        When mWhen = When::BAR;
        std::int64_t mBeat = 0; // The next to count
        bool mIsFresh = true; // Whether it just began, so nothing has to fade in
    };
}
