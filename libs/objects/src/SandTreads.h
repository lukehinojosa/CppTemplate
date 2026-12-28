#pragma once

#include <array>
#include <cstdint>
#include <vector>

#include <core/Snapshot.h>
#include <engine/LooseSand.h>
#include <engine/SandFeet.h>

#include "objects/Id.h"

namespace objects
{
    class Character;
    class Model;
    class World;

    // Leaves prints where people walk on loose sand: where the feet of their models come down, or a step at a time
    class SandTreads
    {
    public:
        // After they've moved
        void step(const World& world, engine::LooseSand& sand, engine::Vector3 middle, float dt);
        void keep(core::Snapshot& snapshot) { snapshot(mPeople); }

    private:
        static constexpr std::size_t MOST_FEET = 4;

        struct Foot
        {
            engine::Vector3 last{};
            float still = 0.0f; // Seconds it hasn't been anywhere else
            bool isDown = false;

            void keep(core::Snapshot& snapshot) { snapshot(last, still, isDown); }
        };
        struct Person
        {
            Id id{};
            engine::Vector3 last{};
            float walked = 0.5f; // Of the way to the next step
            bool isLeft = false;
            bool isUp = false;
            bool isThere = true;
            std::array<Foot, MOST_FEET> feet{};

            void keep(core::Snapshot& snapshot) { snapshot(id, last, walked, isLeft, isUp, isThere, feet[0], feet[1], feet[2], feet[3]); }
        };

        Person& findPerson(Id id, engine::Vector3 place);
        static void walk(Person& person, const Character& character, engine::LooseSand& sand, engine::Vector3 at);
        // False when it has no feet that are known
        [[nodiscard]] bool tread(Person& person, Model& model, const Character& character, engine::LooseSand& sand, engine::Vector3 middle, float dt);

        std::vector<Person> mPeople;
        std::vector<int> mFeet; // Bones of the skeleton that was looked at last
        int mSkeleton = 0;
    };
}
