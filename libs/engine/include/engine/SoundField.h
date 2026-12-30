#pragma once

#include <array>
#include <atomic>
#include <memory>
#include <vector>

#include <acoustics/Reverb.h>
#include <acoustics/Space.h>

#include "Math.h"
#include "SoundVoice.h"

namespace engine
{
    struct SoundHandle
    {
        unsigned int id = 0; // 0 is none
    };

    // What finds out how walls and echoes change sounds
    enum class EchoTracing
    {
        NONE, // Sounds go straight through everything
        PROCESSOR,
        GRAPHICS_CARD // With many more rays. The processor does it where the card can't.
    };

    // For what's in a SoundField's space, from a matrix without any scale
    acoustics::Place toSoundPlace(const Matrix& place);

    // Mixes sounds so each comes from where it is: later, quieter and duller in the ear that's further from it. Once it's
    // told what's around, in getSpace(), walls hold sounds back and everything echoes as that place would. Games use it
    // through AudioManager or SoundBank. mix() is for the audio thread and everything else for the game's; they never wait
    // for each other.
    class SoundField
    {
    public:
        static constexpr std::size_t MOST_VOICES = 32; // At once; any more don't play
        using Samples = SoundVoice::Samples;

        // Keeps the samples until it's done with them
        SoundHandle start(std::shared_ptr<const Samples> pSamples, const PlacedSound& sound);
        // One made as it plays, such as wind. It plays until it's stopped, and starts over from silence each time.
        SoundHandle start(std::shared_ptr<LiveSamples> pLive, const PlacedSound& sound);
        // A handle whose sound has ended is harmless in all of these
        void stop(SoundHandle handle);
        void stopAll();
        void move(SoundHandle handle, Vector3 position);
        void setVolume(SoundHandle handle, float volume);
        void setPitch(SoundHandle handle, float pitch);
        // For something in the way, from 0 to 1. Walls in getSpace() do this by themselves.
        void setMuffled(SoundHandle handle, float amount);
        [[nodiscard]] bool isPlaying(SoundHandle handle) const;
        std::size_t countPlaying() const;

        // What's around that sounds bounce off and are held back by. Empty until a game or Level adds to it.
        acoustics::Space& getSpace() { return mSpace; }
        const acoustics::Space& getSpace() const { return mSpace; }
        void setTracing(EchoTracing tracing) { mTracing = tracing; }
        EchoTracing getTracing() const { return mTracing; }
        // How loud echoes are. 1 is true to life, and 0 is none.
        void setEchoes(float amount);

        // Whether sounds take time to arrive, as they really do, so thunder comes after its flash and whatever goes by
        // drops in pitch. Echoes come after the sound by just as much either way.
        void setTravelTime(bool isOn) { mHasTravelTime = isOn; }
        [[nodiscard]] bool hasTravelTime() const { return mHasTravelTime; }

        // How much moving changes a sound's pitch, where it takes time to arrive: 1 is true to life, and 0 keeps all in tune
        void setDoppler(float amount);
        // Lifts bounces that come back on their own, such as off a cliff, as they're often too quiet to notice through
        // headphones. 0 is true to life and 1 makes most of them nearly as loud as the sound.
        void setBounces(float amount);

        // Something over the ears, such as a hood, from 0 to 1. It dulls everything else.
        void setCovered(float amount);
        // Whether the ears are under water, which dulls everything a lot. It takes a moment to change.
        void setUnder(bool isUnder) { mIsUnder = isUnder; }
        // How much they are by now, from 0 to 1
        float getUnder() const { return mUnder; }
        // How loud things still are through all that
        float getThrough() const;

        // For a game seen from the side: sounds slide from ear to ear over this many metres each way, and fade evenly from
        // fullWithin to silentPast, bent by the curve so that halfway can sound halfway. 0 metres is as in real life again.
        void setFlat(float across, float curve = 1.0f);
        // Where the ears are
        void setListener(Vector3 position, Vector3 forward, Vector3 up);
        Vector3 getEars() const { return mEars; }
        Vector3 getForward() const { return mForward; }
        Vector3 getUp() const { return cross(mRight, mForward); }
        // See GameConfig::originReach; Game does this. Walls that were given to it have to be given again.
        void moveOrigin(Vector3 by);
        // Over every sound at once
        void setLevel(float level) { mLevel = level; }
        // And over each group of them, such as from a menu
        void setLevels(const std::array<float, SOUND_GROUPS>& levels) { mGroupLevels = levels; }
        // Once a frame, after moving things
        void update(float dt = 1.0f / 60.0f);

        // Makes room for echoes, before the first mix()
        void prepare(int sampleRate);
        // Fills in both channels, taking turns from the left
        void mix(float* pOut, unsigned int frames, int sampleRate);

    private:
        static constexpr unsigned int PIECE = 1024; // Frames mixed in one go

        SoundHandle begin(std::shared_ptr<const Samples> pSamples, std::shared_ptr<LiveSamples> pLive, const PlacedSound& sound);
        SoundVoice* find(SoundHandle handle);
        const SoundVoice* find(SoundHandle handle) const;
        float getLevel(const SoundVoice& voice) const;
        void traceSounds(float dt);
        void mixAround(const acoustics::Sources& sources);
        // What each ear hears of the lingering echo, which stays where it is as the head turns
        void aimAround();
        [[nodiscard]] bool isTracing() const { return mTracing != EchoTracing::NONE && mSpace.isInUse(); }
        // Works out what each ear hears of a sound that seems to be somewhere
        void aimEars(std::array<SoundVoice::Ear, 2>& ears, Vector3 from, float volume, float brightness, float delay) const;
        void aim(SoundVoice& voice, float dt) const;
        void aimFlat(SoundVoice& voice, float volume, float brightness) const;
        // Eases what walls do to it towards how it is now
        void hear(SoundVoice& voice, const acoustics::Heard* pHeard, float dt) const;
        void aimEchoes(SoundVoice& voice, const acoustics::Heard& heard) const;
        // How long it takes to arrive
        void aimTravel(SoundVoice& voice, float further, float dt) const;
        void aimLate(SoundVoice& voice, const acoustics::Bands& energy, float after) const;
        // The highest pitch that gets through what's over the ears, in hertz
        float getDullness() const;

        std::array<SoundVoice, MOST_VOICES> mVoices;
        acoustics::Space mSpace;
        acoustics::Bands mUsualLate{}; // For sounds without echoes of their own
        acoustics::Around mAround = acoustics::EVENLY; // Where the lingering echo comes from
        std::array<float, SOUND_GROUPS> mGroupLevels = { 1.0f, 1.0f, 1.0f, 1.0f };
        Vector3 mEars{};
        Vector3 mForward = { 0.0f, 0.0f, -1.0f };
        Vector3 mRight = { 1.0f, 0.0f, 0.0f };
        float mLevel = 1.0f;
        float mEchoes = 1.0f;
        bool mHasTravelTime = true;
        float mDoppler = 1.0f;
        float mCovered = 0.0f;
        float mUnder = 0.0f;
        bool mIsUnder = false;
        float mBounces = 0.0f;
        float mAcross = 0.0f; // Metres, or 0 when it isn't flat
        float mCurve = 1.0f;
        EchoTracing mTracing = EchoTracing::PROCESSOR;
        unsigned int mNextId = 1;
        std::array<std::atomic<float>, acoustics::BANDS> mSeconds; // How long echoes last
        std::array<std::array<std::atomic<float>, acoustics::WAYS>, 2> mSides; // For each ear

        // The audio thread's own
        acoustics::Reverb mReverb;
        acoustics::Bands mSecondsNow{};
        std::array<float, PIECE> mLate{};
        int mReverbRate = 0;
    };
}
