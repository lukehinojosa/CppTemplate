#pragma once

#include <array>

#include "Bubble.h"
#include "Component.h"
#include "Counts.h"

namespace objects
{
    // Something the player can go up to, for it to do what it does: when they come near, when they press the control called
    // "use" beside it, or only when an event has it. It can want something first, such as a key, and says so.
    class Usable : public Component
    {
    public:
        enum class Starts
        {
            NEARBY,
            USED,
            TOLD
        };

        Starts starts = Starts::NEARBY;
        float reach = 1.0f; // From its sides
        std::string word; // What it does, for beside the key: "Open"
        Need need;

        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onStart() override;
        void onStop() override;
        void onFixedUpdate(float dt) override;
        void onUpdate(float dt) override;
        Usable* getUsable() override { return this; }

        // Whether pressing "use" would do anything right now
        [[nodiscard]] bool isWaiting() const { return isInUse() && starts == Starts::USED && !mPerson.id.isNone() && canBeUsed(); }
        // To whoever is played, in metres
        float getGap() const { return mGap; }

    protected:
        static constexpr std::array<std::string_view, 3> STARTS = { "near", "used", "told" };

        // By someone who's near and has what it wants, or by nobody when it's told to
        virtual void begin() = 0;
        [[nodiscard]] virtual bool canBeUsed() const { return true; }
        // Where it counts as being, for something that moves out of the way
        virtual engine::Matrix findPlace() const;
        // What it says over itself while someone is near
        virtual std::string getWords() const { return {}; }
        virtual std::string getHint() const;
        // What using it does right now, or empty to not say
        virtual std::string getWord() const { return word; }

        [[nodiscard]] bool isNear() const { return !mPerson.id.isNone(); }
        [[nodiscard]] bool hasPaid() const { return mHasPaid; }
        const Reach& getReach() const { return mReach; }
        // Takes what it wants, once. False when they don't have it, which it then says.
        [[nodiscard]] bool pay();
        // Such as "E  Open"
        std::string describeKey(const std::string& does) const;

    private:
        void press() const;

        Reach mReach;
        PlayerFinder mPlayer;
        Bubble mBubble;
        Reference<GameObject> mPerson; // Who's near, or none
        float mGap = 0.0f;
        bool mHasPaid = false;
        bool mHasRefused = false; // Since they came near
    };
}
