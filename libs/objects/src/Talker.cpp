#include "objects/Talker.h"

#include <core/Assert.h>

#include "objects/UsualEvents.h"
#include "objects/World.h"

namespace objects
{
    Talker::Talker()
    {
        starts = Starts::USED;
        word = "Talk";
        CORE_ASSERT(!says.empty());
    }

    void Talker::visit(Properties& values)
    {
        const bool canAgree = !need.name.empty() || !gives.empty();
        const auto suggest = [this]() { return hasObject() ? suggestCounts(getWorld()) : std::vector<std::string>(); };
        values("says", says, { .help = "One line after another. Values can be in them, such as {coins}, and what the language has, such as @shop.hello." });
        values("talks", starts, { .help = "When someone is near, when they use it, or only when it's told to", .choices = { STARTS.begin(), STARTS.end() } });
        need.visit(values, "wants", "What they'd like, such as mushrooms. It's a name that a Pickup counts.", *this);
        values("gives", gives, { .help = "What the player gets one of then, such as key", .suggest = suggest });
        values("thanks", thanks, { .help = "What they say once they have what they wanted", .isUsed = canAgree });
        values("reach", reach, { .help = "How near the player has to be", .unit = "m", .least = 0.0, .most = 1000.0 });
        values("word", word, { .help = "Shown beside the key to press", .isUsed = starts == Starts::USED });
        CORE_ASSERT(reach >= 0.0f);
    }

    void Talker::connect(Events& events)
    {
        Usable::connect(events);
        events.tells<Said>("With each line");
        events.tells<Agreed>("When they get what they wanted, or have given what they have");
        events.can("talk", [this]() { talk(); }, "From the first line");
        CORE_ASSERT(events.getAll().size() < 100);
    }

    void Talker::onKeep(core::Snapshot& snapshot)
    {
        Usable::onKeep(snapshot);
        snapshot(mLine, mShown, mIsThanking, mHasAgreed, mWasNear);
        CORE_ASSERT(mLine >= -1);
    }

    void Talker::onStart()
    {
        Usable::onStart();
        makeCount(getWorld(), gives);
        showCount(getWorld(), gives);
        CORE_ASSERT(!isTalking());
    }

    void Talker::say(int line)
    {
        CORE_ASSERT(line >= 0 && line < (int)getLines().size());
        mLine = line;
        mShown = 0.0f;
        tell(Said{ .line = getLines()[(std::size_t)line] });
    }

    void Talker::agree()
    {
        CORE_ASSERT(!mHasAgreed);
        mHasAgreed = true;
        addToCount(getWorld(), gives, 1.0);
        tell(Agreed{ .gives = gives });
        CORE_ASSERT(hasAgreed());
    }

    void Talker::talk()
    {
        if (!mHasAgreed && !need.name.empty() && need.isMet(getWorld()) && pay())
        {
            agree();
        }
        mIsThanking = mHasAgreed && !thanks.empty();
        CORE_ASSERT(getLines().size() < 100000);
        if (!getLines().empty())
        {
            say(0);
        }
    }

    void Talker::goOn()
    {
        CORE_ASSERT(isTalking());
        if (mLine + 1 < (int)getLines().size())
        {
            say(mLine + 1);
            return;
        }
        mLine = -1;
        if (need.name.empty() && !gives.empty() && !mHasAgreed)
        {
            agree();
        }
        CORE_ASSERT(!isTalking());
    }

    std::string Talker::getWords() const
    {
        CORE_ASSERT(mLine < (int)getLines().size());
        return isTalking() ? getLines()[(std::size_t)mLine] : std::string();
    }

    std::string Talker::getHint() const
    {
        const bool isWanting = isTalking() && !mHasAgreed && !need.name.empty();
        const bool isLast = mLine + 1 >= (int)getLines().size();
        std::string wanted = isWanting && isLast ? need.describe(getWorld()) : std::string();
        CORE_ASSERT(wanted.size() < 10000);
        if (starts != Starts::USED)
        {
            return wanted;
        }
        const std::string key = describeKey(isTalking() ? std::string() : word);
        CORE_ASSERT(key.size() < 10000);
        return wanted.empty() ? key : wanted + "   " + key;
    }

    void Talker::onUpdate(float dt)
    {
        constexpr float AT_LEAST = 1.4f; // Seconds for a line
        constexpr float EACH_LETTER = 0.055f;
        CORE_ASSERT(dt >= 0.0f);
        mShown += dt;
        if (!isNear())
        {
            mLine = -1;
        }
        else if (starts == Starts::NEARBY && !mWasNear)
        {
            talk();
        }
        else if (starts != Starts::USED && isTalking() && mShown > AT_LEAST + (float)getWords().size() * EACH_LETTER)
        {
            goOn();
        }
        mWasNear = isNear();
        Usable::onUpdate(dt);
        CORE_ASSERT(isNear() || !isTalking());
    }
}
