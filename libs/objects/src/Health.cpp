#include "objects/Health.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

#include "objects/Character.h"
#include "objects/Counts.h"
#include "objects/Cue.h"
#include "objects/UsualEvents.h"
#include "objects/Walker.h"
#include "objects/World.h"

namespace objects
{
    using engine::Vector3;

    namespace
    {
        constexpr float DOWN_FOR = 0.7f; // Seconds
        constexpr float LINGERS = 4.0f; // So that its sound can end
        constexpr const char* NAME = "health"; // What the player's is known by
    }

    void Health::visit(Properties& values)
    {
        values("most", most, { .help = "How much it starts with, where each hit usually takes 1", .least = 0.1, .most = 100000.0 });
        values("safeFor", safeFor, { .help = "How long after it's hurt it can't be again", .unit = "s", .least = 0.0, .most = 1000.0 });
        values("atNone", atNone, { .help = "Usually the player goes back to the last Checkpoint or where they started, and anything else goes away", .choices = { "usual", "goes back", "goes away", "starts again", "nothing" } });
        values("hurtFromAbove", isHurtFromAbove, { .help = "By whoever lands on it, who bounces off" });
        values("shown", isShown, { .help = "Has the player's in the corner of the screen, unless the game shows that somewhere itself" });
        CORE_ASSERT(most > 0.0f);
    }

    void Health::publish(NamedValues& values)
    {
        mIsPlayer = mHasBegun ? mIsPlayer : hasObject() && isPlayer(getObject());
        mLeft = mHasBegun ? mLeft : most;
        CORE_ASSERT(mLeft >= 0.0f);
        if (mIsPlayer)
        {
            values(NAME, mLeft, { .help = "What the player has left", .full = (double)most });
        }
    }

    void Health::connect(Events& events)
    {
        events.tells<Hurt>("Each time");
        events.tells<Healed>();
        events.tells<Died>("When there's none left");
        events.can<float>("hurt", [this](const float& by) { (void)hurt(by); }, { .help = "Takes that much away", .least = 0.0 }); // It may be safe
        events.can<float>("heal", [this](const float& by) { heal(by); }, { .help = "Gives that much back", .least = 0.0 });
        CORE_ASSERT(events.getAll().size() < 100);
    }

    void Health::onKeep(core::Snapshot& snapshot)
    {
        snapshot(mReach, mPlayer, mBlinking, mHider, mLeft, mSafe, mDown, mGone, mIsPlayer, mHasBegun, mWasListening, mIsGone);
        CORE_ASSERT(mSafe >= 0.0f);
    }

    void Health::onStart()
    {
        mReach.measure(getObject());
        mIsPlayer = isPlayer(getObject());
        mLeft = most;
        mHasBegun = true;
        mIsPlayer && isShown ? showCount(getWorld(), NAME) : void();
        CORE_ASSERT(mLeft > 0.0f);
    }

    engine::Box Health::findSpace() const
    {
        CORE_ASSERT(hasObject());
        return getObject().get<Character>() != nullptr ? objects::findSpace(getObject()) : mReach.findBox(getObject().getPlace());
    }

    bool Health::hurt(float by, GameObject* pBy)
    {
        CORE_ASSERT(std::isfinite(by));
        if (isSafe() || by <= 0.0f)
        {
            return false;
        }
        mLeft = std::max(mLeft - by, 0.0f);
        mSafe = safeFor;
        tell(Hurt{ .by = pBy != nullptr ? Reference<GameObject>(*pBy) : Reference<GameObject>(), .left = mLeft });
        if (mLeft > 0.0f)
        {
            perform("hurt");
            return true;
        }
        mDown = DOWN_FOR;
        perform("die");
        if (Walker* pWalker = getObject().get<Walker>())
        {
            mWasListening = pWalker->isListening;
            pWalker->isListening = false;
        }
        tell(Died{});
        CORE_ASSERT(isSafe());
        return true;
    }

    void Health::heal(float by)
    {
        CORE_ASSERT(by >= 0.0f);
        if (mLeft <= 0.0f || isFull())
        {
            return;
        }
        mLeft = std::min(mLeft + by, most);
        tell(Healed{ .left = mLeft });
        CORE_ASSERT(mLeft > 0.0f);
    }

    void Health::perform(const char* pMove) const
    {
        Walker* pWalker = getObject().get<Walker>();
        const std::vector<std::string> moves = pWalker != nullptr ? pWalker->listMoves() : std::vector<std::string>();
        const auto it = std::find_if(moves.begin(), moves.end(), [pMove](const std::string& move) { return isSameName(move, pMove); });
        CORE_ASSERT(pMove != nullptr);
        it != moves.end() ? pWalker->perform(*it) : void();
    }

    void Health::onFixedUpdate(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        if (mIsGone)
        {
            mGone += dt;
            mGone > LINGERS ? getWorld().remove(getObject()) : void();
            return;
        }
        mSafe = std::max(mSafe - dt, 0.0f);
        blink();
        if (mDown > 0.0f)
        {
            mDown = std::max(mDown - dt, 0.0f);
            mDown == 0.0f ? end() : void();
        }
        else if (isHurtFromAbove && !mIsPlayer)
        {
            feelLanding(dt);
        }
        CORE_ASSERT(mSafe >= 0.0f && mDown >= 0.0f);
    }

    void Health::blink()
    {
        constexpr float EACH = 0.2f; // Seconds
        const bool isOff = mSafe > 0.0f && mDown == 0.0f && std::fmod(mSafe, EACH) > EACH * 0.5f;
        if (isOff == mBlinking.isHiding())
        {
            return;
        }
        isOff ? mBlinking.hide(getObject()) : mBlinking.putBack(getWorld());
        CORE_ASSERT(isOff || !mBlinking.isHiding());
    }

    void Health::feelLanding(float dt)
    {
        constexpr float BOUNCE = 7.0f; // Metres a second
        GameObject* pPlayer = mPlayer.find(getWorld(), dt);
        CORE_ASSERT(mDown == 0.0f);
        if (pPlayer == nullptr || isSafe() || mReach.findGap(getObject().getPlace(), *pPlayer) > 0.1f || !isLandingOn(*pPlayer, mReach.findBox(getObject().getPlace())))
        {
            return;
        }
        if (hurt(1.0f, pPlayer))
        {
            Character* pCharacter = pPlayer->get<Character>();
            CORE_ASSERT(pCharacter != nullptr);
            pCharacter->launch({ 0.0f, BOUNCE - pCharacter->getVelocity().y, 0.0f });
        }
    }

    void Health::end()
    {
        const End what = atNone != End::USUAL ? atNone : mIsPlayer ? End::GOES_BACK : End::GOES_AWAY;
        Walker* pWalker = getObject().get<Walker>();
        CORE_ASSERT(mLeft <= 0.0f);
        if (what == End::GOES_AWAY)
        {
            mIsGone = true;
            mHider.takeOut(getObject(), *this);
            return;
        }
        if (what == End::STARTS_AGAIN)
        {
            startAgain(getWorld());
            return;
        }
        if (what == End::GOES_BACK)
        {
            if (pWalker != nullptr)
            {
                pWalker->isListening = mWasListening;
            }
            sendBack(getObject());
            mLeft = most;
            mSafe = safeFor;
        }
        CORE_ASSERT(what != End::USUAL);
    }

    void Harm::visit(Properties& values)
    {
        values("amount", amount, { .help = "How much Health it takes", .least = 0.0, .most = 100000.0 });
        values("whom", whom, { .help = "The player, anything else with Health, or both", .choices = { "player", "others", "anyone" } });
        values("reach", reach, { .help = "How near they have to come", .unit = "m", .least = 0.0, .most = 1000.0 });
        values("pushes", pushes, { .help = "How fast they're pushed away", .unit = "m/s", .least = 0.0, .most = 1000.0 });
        values("when", when, { .help = "Only at a move, or a mark in one, such as attack. None for all the time.", .suggest = [this]() { return hasObject() ? listCues(getObject()) : std::vector<std::string>(); } });
        values("once", isOnce, { .help = "It goes away as it does, such as something thrown" });
        CORE_ASSERT(reach >= 0.0f);
    }

    void Harm::connect(Events& events)
    {
        events.can("strike", [this]() { strike(); }, "Hurts whoever it reaches right now");
        CORE_ASSERT(pushes >= 0.0f);
        if (hasObject())
        {
            hearCue(events, getObject(), when, [this]() { strike(); }, nullptr);
        }
    }

    void Harm::onKeep(core::Snapshot& snapshot)
    {
        snapshot(mReach, mPlayer, mOthers, mWait);
        CORE_ASSERT(std::isfinite(mWait));
    }

    void Harm::onStart()
    {
        mReach.measure(getObject());
        CORE_ASSERT(amount >= 0.0f);
    }

    void Harm::onFixedUpdate(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        look(dt);
        whom != Whom::OTHERS ? (void)mPlayer.find(getWorld(), dt) : void();
        if (when.empty())
        {
            strike();
        }
    }

    void Harm::look(float dt)
    {
        constexpr float BETWEEN = 0.25f; // Seconds
        mWait -= dt;
        if (whom == Whom::PLAYER || mWait > 0.0f)
        {
            return;
        }
        mWait = BETWEEN;
        mOthers.clear();
        for (const std::unique_ptr<GameObject>& pObject : getWorld().getObjects())
        {
            const Health* pHealth = pObject->get<Health>();
            if (pHealth != nullptr && !isPlayer(*pObject))
            {
                mOthers.push_back(pHealth->getId());
            }
        }
        CORE_ASSERT(mWait > 0.0f);
    }

    bool Harm::canHurt(const GameObject& other) const
    {
        const Health* pOwn = findDoer(getObject()).get<Health>();
        const Health* pOther = other.get<Health>();
        const Character* pCharacter = other.get<Character>();
        const engine::Matrix& place = getObject().getPlace();
        const engine::Box space = pOther != nullptr ? pOther->findSpace() : findSpace(other);
        const bool isFlat = pCharacter != nullptr && pCharacter->seenFrom != SeenFrom::ANYWHERE;
        CORE_ASSERT(!other.getId().isNone());
        if (other.holds(getObject()) || getObject().holds(other) || !other.isInUse() || mReach.findGap(place, space, isFlat) > reach)
        {
            return false;
        }
        const bool isLandedOn = pOwn != nullptr && pOwn->isHurtFromAbove && isLandingOn(other, mReach.findBox(place));
        return !isLandedOn && (pOwn == nullptr || !pOwn->isSafe());
    }

    void Harm::hurt(GameObject& other)
    {
        constexpr float UP = 0.6f; // Of how fast they go across
        Health* pHealth = other.get<Health>();
        Character* pCharacter = other.get<Character>();
        CORE_ASSERT(&other != &getObject());
        if (pHealth == nullptr)
        {
            sendBack(other); // With none to lose, that's the end of them
            return;
        }
        if (!pHealth->hurt(amount, &getObject()))
        {
            return;
        }
        if (pCharacter != nullptr && pushes > 0.0f)
        {
            const Vector3 way = findWayFrom(getObject().getWorldPosition(), other) * pushes;
            const bool isAbove = pCharacter->seenFrom == SeenFrom::ABOVE;
            pCharacter->push(way + Vector3{ 0.0f, isAbove ? 0.0f : pushes * UP, 0.0f });
        }
        if (isOnce)
        {
            getWorld().remove(getObject());
        }
        CORE_ASSERT(pHealth->isSafe() || pHealth->safeFor <= 0.0f);
    }

    void Harm::strike()
    {
        CORE_ASSERT(hasObject());
        GameObject* pPlayer = whom != Whom::OTHERS ? mPlayer.find(getWorld(), 0.0f) : nullptr;
        if (pPlayer != nullptr && canHurt(*pPlayer))
        {
            hurt(*pPlayer);
        }
        for (std::size_t i = 0; i < mOthers.size() && whom != Whom::PLAYER; i++)
        {
            const Object* pFound = getWorld().find(mOthers[i]);
            const Component* pHealth = pFound != nullptr && pFound->getType() == Health::TYPE ? static_cast<const Component*>(pFound) : nullptr;
            if (pHealth != nullptr && canHurt(pHealth->getObject()))
            {
                hurt(pHealth->getObject());
            }
        }
        CORE_ASSERT(mOthers.size() < 100000);
    }
}
