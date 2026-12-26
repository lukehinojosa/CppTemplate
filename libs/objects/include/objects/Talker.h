#pragma once

#include <vector>

#include "Usable.h"

namespace objects
{
    // Says something, a line at a time, and can want something from the player and give them something for it
    class Talker : public Usable
    {
    public:
        static constexpr const char* TYPE = "Talker";
        static constexpr const char* HELP = "Says something, and can want something for something";

        std::vector<std::string> says = { "Hello!" };
        std::vector<std::string> thanks = { "Thank you!" }; // Once they have what they wanted, and from then on
        std::string gives; // A name, for one more of that

        Talker();

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onStart() override;
        void onUpdate(float dt) override;

        void talk();
        [[nodiscard]] bool isTalking() const { return mLine >= 0; }
        // Whether they have got what they wanted
        [[nodiscard]] bool hasAgreed() const { return mHasAgreed; }

    protected:
        void begin() override { isTalking() ? goOn() : talk(); }
        std::string getWords() const override;
        std::string getHint() const override;

    private:
        const std::vector<std::string>& getLines() const { return mIsThanking ? thanks : says; }
        void goOn();
        void agree();
        void say(int line);

        int mLine = -1; // Of those, or -1 for none
        float mShown = 0.0f; // Seconds
        bool mIsThanking = false;
        bool mHasAgreed = false;
        bool mWasNear = false;
    };
}
