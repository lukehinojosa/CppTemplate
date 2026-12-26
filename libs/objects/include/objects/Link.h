#pragma once

#include <string>
#include <vector>

#include "Component.h"

namespace objects
{
    // Has something done when an event is told of, without any code: when this Button is Clicked, the Door does "open". It's
    // kept with the object the event comes from, or for one from anyone with the object that does something about it. An
    // object can have any number of them.
    class Link : public Component
    {
    public:
        static constexpr const char* TYPE = "Link";

        enum class From
        {
            THIS,
            ANOTHER,
            ANYONE
        };
        enum class Check
        {
            IS,
            IS_NOT,
            AT_LEAST,
            AT_MOST,
            MORE_THAN,
            LESS_THAN
        };

        std::string event; // Such as "Clicked"
        From from = From::THIS;
        Reference<GameObject> sender; // For From::ANOTHER
        Reference<GameObject> to; // This one when it's none
        std::string does; // As Action::name has it, such as "Sound.play"
        std::string with; // What that takes, if it does. It can have what the event carries in it, or named values: {worth}
        // On the way there, in this order
        std::string onlyIf; // One of those as well, by its name
        Check check = Check::IS;
        std::string against = "yes";
        int every = 1; // Only each time it has happened this many times
        bool once = false;
        float wait = 0.0f; // Seconds

        void visit(Properties& values) override;
        void onKeep(core::Snapshot& snapshot) override { snapshot(mCount, mIsDone, mWaits, mWaiting); }
        void connect(Events& events) override;
        void onChanged() override;
        void onFixedUpdate(float dt) override;
        // Only when that's what it does
        [[nodiscard]] bool isForWhileOff() const override;

        // The same as from, but for what the player presses, which is always from anyone
        From findFrom() const;
        // The object it has do something, or null when that has gone
        GameObject* findTarget() const;
        // In words, such as "When Clicked, Door does open"
        std::string describe() const;
        // Does it right now, whatever is on the way there, with what the event usually carries. Fails with why it can't.
        [[nodiscard]] core::Result<bool> tryIt();
        // Why it does nothing as it is, such as when nothing has what it's to do, or empty
        std::string findProblem() const;

    private:
        void hear(const Told& told);
        // What's in the way right now, such as "coins is 3", or empty. It counts this time as one.
        std::string findHold(const core::Data& carried);
        // The same only for what's asked of a named value
        std::string findUnmet(const core::Data& carried);
        // Why it couldn't, or empty
        std::string act(const std::string& given);
        // For an EventHistory, if there's one
        void noteHeld(const std::string& why) const;
        // Says it in the log, but only the first time
        void complain(const std::string& problem);
        // What there is to choose from in the editor
        std::vector<std::string> suggestEvents() const;
        std::vector<std::string> suggestActions() const;
        std::vector<std::string> suggestNames() const;
        std::vector<std::string> suggestGiven() const;
        std::vector<std::string> suggestAgainst() const;
        // Something the event carries that can never be what it's asked to, such as a key that isn't there
        std::string findNever() const;
        // The one whose events it hears, or null for anyone's and for one that isn't there
        GameObject* findSender() const;
        // Whether a link has that object announce what this one hears
        [[nodiscard]] bool isAnnounced(const GameObject& by) const;

        int mCount = 0; // Since it last did it
        bool mIsDone = false; // Once at least
        std::vector<float> mWaits; // Seconds until each it's still to do
        std::vector<std::string> mWaiting; // What each of those is given
        bool mHasComplained = false;
    };
}
