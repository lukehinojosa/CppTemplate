#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

#include "AirNoise.h"
#include "LiveSound.h"
#include "NoiseMaker.h"
#include "SoundField.h"

namespace engine
{
    class AudioManager;
    class Wind;

    // A wire or rope, which hums at one note
    struct WindWire
    {
        float thickness = 0.0f; // Metres, or 0 for none
        float length = 0.0f;
        Vector3 along = { 1.0f, 0.0f, 0.0f }; // As only the wind across it counts
    };

    // Something the wind makes a noise on, from what it's made of. Several of each can be one, such as a whole fence.
    struct WindThing
    {
        Vector3 place{};
        float reach = 1.0f; // Metres round its middle that it fills, such as a tree's crown
        std::array<Strands, 3> strands{};
        Leaves leaves{};
        WindWire wire{};
        Gap gap{};
        Vector3 facing{}; // Which way a gap faces, as wind straight at it pushes hardest
        float shelter = 1.0f; // The share of the wind it feels, less low down or inside a wood
        float slows = 0.0f; // How much it slows the wind for someone standing under or beside it, such as a tree
        float unevenness = 0.4f; // How much it swells and fades by itself
    };

    // Common ones, with their sizes taken from real plants
    WindThing makeLeafyTree(Vector3 foot, float height);
    WindThing makeNeedleTree(Vector3 foot, float height);
    WindThing makeReeds(Vector3 middle, float radius, float height = 1.6f);
    WindThing makeGrass(Vector3 middle, float radius);
    WindThing makeWire(Vector3 from, Vector3 to, float thickness = 0.004f);
    // A slot facing outwards from a wall. The pipe is how long the room or chimney behind it is.
    WindThing makeGap(Vector3 place, Vector3 facing, float width, float height, float pipe = 0.0f);

    // Where the listener is, and how they move through the air
    struct WindListener
    {
        Vector3 position{};
        Vector3 forward = { 0.0f, 0.0f, -1.0f };
        Vector3 up = { 0.0f, 1.0f, 0.0f };
        // Going from place to place makes wind of its own, worked out from how position changes. This is any more on top,
        // in metres a second.
        Vector3 velocity{};
        bool hasJumped = false; // Such as a teleport, which isn't moving through the air
    };

    // What was heard in the last update, such as for a panel
    struct WindHeard
    {
        float ears = 0.0f; // Decibels, as people hear them
        float around = 0.0f; // Everything else
        float exposed = 1.0f; // The share of the wind that reaches the head
        float loudestTone = 0.0f; // Hertz
        int placed = 0; // Sounds that come from somewhere
    };

    struct WindNoiseSettings
    {
        int placedSounds = 6; // At most, for what's nearest and loudest. The rest come from all round.
        float volume = 1.0f;
        float hood = 0.0f; // From 0 for none to 1 for one that's up
    };

    // The sound of wind on everything round the listener and in their ears, worked out from how fast and thick the air is
    // and what it blows on. Nearby trees, reeds, wires and gaps come from where they are, echo and go behind walls.
    class WindNoise
    {
    public:
        WindNoiseSettings settings;

        // False when there's no sound, and then the rest does nothing
        [[nodiscard]] bool start(AudioManager& audio);
        // Before the audio device closes, such as in onShutdown()
        void stop();
        // Without an audio device, such as in tests: things are placed in this field, and fillEars() gives the rest
        void attach(SoundField& field);

        std::size_t add(const WindThing& thing);
        // Such as a door that closes over a gap
        void setOn(std::size_t number, bool isOn);
        void clear();
        std::size_t getCount() const { return mThings.size(); }

        // Once a frame, with the listener's ears, such as from Game::getEars(). Air is what it's like at their height, such as
        // from Atmosphere::getAir(). It falls silent by itself when that stops, such as while the game is paused.
        void update(float dt, const Wind& wind, const WindListener& listener, const AirState& air);
        void moveOrigin(Vector3 by);
        const WindHeard& getHeard() const { return mHeard; }

        // What one ear hears, as start() has it play. Public for tests.
        void fillEars(float* pOut, unsigned int frames);

    private:
        static constexpr float CELL = 16.0f; // Metres; things this close together are heard as one
        static constexpr float REGION = 128.0f; // Metres; past NEAR, cells this close together are heard as one
        static constexpr float NEAR = 96.0f;
        static constexpr std::size_t MOST_PLACED = 12;

        struct Thing
        {
            WindThing thing;
            std::size_t cell = 0;
            float power = 0.0f; // Of its sound, last it was heard
            bool isOn = true;
        };
        struct Cell
        {
            Vector3 middle{};
            float spread = 1.0f; // Metres from its middle that its things are, on average
            std::vector<std::size_t> things;
            Octaves octaves{}; // A metre from all of them
            std::array<AirTone, NoiseShape::TONES> tones{};
            float loudness = 0.0f; // At the listener, roughly, to choose those that are placed
            int placed = -1; // Which one plays it
            std::size_t region = 0;
        };
        struct Region
        {
            Vector3 anchor{}; // Where its first thing is, to find which region new ones go in
            Vector3 middle{};
            float spread = 1.0f;
            float radius = 0.0f; // Out to the furthest thing
            std::vector<std::size_t> cells;
            std::size_t things = 0;
            Octaves octaves{}; // A metre from all of it, last it was heard as a whole
            bool isHeard = false;
            bool isNear = false;
        };
        struct Placed
        {
            std::shared_ptr<NoiseMaker> pMaker;
            std::shared_ptr<LiveSamples> pLive;
            std::shared_ptr<std::atomic<unsigned int>> pUntold; // Samples made since it was last told how to sound
            SoundHandle handle;
            int cell = -1;
        };

        std::size_t findRegion(Vector3 place);
        void addToCell(std::size_t number);
        void fitRegion(Region& region);
        void findNear(const Wind& wind, const MovingAir& still);
        void hearCell(Cell& cell, const Wind& wind, const MovingAir& still);
        void chooseCells();
        void playCell(Placed& placed, const Cell& cell, float gain);
        void hearAround(float gain);
        void watchShelter(const Wind& wind, const WindListener& listener, float dt);
        Vector3 pickWay(Vector3 around, float spread);
        Octaves hearHead(const WindListener& listener, const MovingAir& air, Vector3 blowing, float side);
        float findGain(float heard, float all, float dt);
        void play(const std::array<Octaves, 2>& head, float gain);
        float countAt(const Cell& cell, Vector3& seemsFrom) const;
        float findSlowed() const;
        Octaves hearThing(Thing& thing, const MovingAir& air, Vector3 way, AirTone& tone) const;

        AudioManager* mpAudio = nullptr; // For the player's levels
        SoundField* mpField = nullptr;
        LiveSound mEarSound;
        std::atomic<unsigned int> mUntold{ 0u }; // The same for the ears
        std::array<NoiseMaker, 2> mEars{ NoiseMaker(11), NoiseMaker(12) };
        std::vector<Thing> mThings;
        std::vector<Cell> mCells;
        std::vector<Region> mRegions;
        std::vector<std::size_t> mNear; // Cells in regions near the listener, loudest first once chosen
        std::array<Placed, MOST_PLACED> mPlaced{};
        std::array<Octaves, 2> mAround{}; // Of what isn't placed, at each ear
        WindListener mListener;
        WindHeard mHeard;
        Octaves mThrough = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }; // How much of what's outside gets in, as the last few hundred looks round found it
        float mUpwindOpen = 1.0f; // The share of looks upwind that met nothing
        std::uint32_t mRandom = 2463534242u;
        std::size_t mNextCell = 0; // Of those near
        std::size_t mNextRegion = 0;
        float mEnclosed = 0.0f;
        float mExposed = 1.0f;
        float mSlowed = 1.0f;
        float mGain = 0.0f;
        Vector3 mMoving{}; // How fast the listener went, smoothed
        Vector3 mWasAt{};
        bool mHasBeenAnywhere = false;
        float mSinceJump = 0.0f; // Seconds
    };
}
