#pragma once

#include <array>
#include <cstdint>
#include <memory>

#include <engine/WaterNoise.h>

namespace objects
{
    class GameObject;
    class Water;

    // What a Water sounds like: surf wherever it foams, a splash for what goes in, and steps of those who wade. All of it is
    // worked out from what happens, so there are no files.
    class WaterSounds
    {
    public:
        // Makes all of them up, which would be noticed while the game goes on
        void prepare(const Water& water);
        // Once a frame while it flows, with 0 seconds while it stands still, and with what of it falls over a cliff
        void update(const Water& water, float seconds, const engine::FallingNoise& falling);
        // What it does to everything that's heard under it, once a frame. Only for one of all waters in the world.
        void hear(const Water& water);
        void stop();
        // Something so wide, in metres, that hits it so fast
        void splash(const Water& water, engine::Vector3 place, float across, float speed);
        void enter(const Water& water, const GameObject& object, float speed);
        void step(const Water& water, const GameObject& object);

    private:
        static constexpr std::size_t SIZES = 4;
        static constexpr std::size_t DEPTHS = 2;
        static constexpr std::size_t EACH = 3; // Of the same, so that no two in a row are alike
        using Made = std::shared_ptr<const engine::SoundField::Samples>;

        void play(const Water& water, const Made& pSound, const engine::PlacedSound& sound);
        std::size_t pick();
        float vary();

        engine::WaterNoise mSurf;
        engine::DeepNoise mDeep;
        engine::SoundField* mpHeardIn = nullptr; // Which has been told that the ears are under
        bool mIsSurfing = false;
        std::array<Made, SIZES * EACH> mSplashes;
        std::array<Made, DEPTHS * EACH> mSteps;
        std::uint32_t mTurn = 0;
    };
}
