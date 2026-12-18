#include "creatures/Reflexes.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"

using engine::Quaternion;
using engine::Vector3;

namespace creatures
{
    namespace
    {
        constexpr float LONGEST_STEP = 1.0f / 120.0f; // Seconds
        constexpr float STILL = 0.12f; // Hip heights a beat under which it's lying still
        constexpr float LONGEST_FALL = 7.0f; // Seconds until it gets up, even if it's still rolling
        constexpr float RISING_BEATS = 7.0f;
        constexpr float QUICKEST_RISE = 0.8f; // Seconds
        constexpr float GATHERING = 0.45f; // The share of getting up spent on getting its legs under it
        constexpr float BOW = 1.15f; // Radians that something upright bends over its feet by to get up
        constexpr float LEAVING = 0.15f; // Seconds to go back to the creature's own pose
        constexpr float CAUGHT = 0.02f; // Hip heights away from that pose which are near enough
        constexpr float UPSIDE_DOWN = -0.6f;

        float rampUp(float value, float from, float to)
        {
            CORE_ASSERT(from < to);
            return ease(std::clamp((value - from) / (to - from), 0.0f, 1.0f));
        }

        [[nodiscard]] bool isWhole(const Member& member)
        {
            return CORE_ASSERT(member.pCreature != nullptr) && CORE_ASSERT(member.pMover != nullptr);
        }
    }

    Reflexes::Reflexes(const Design& design, const ReflexSettings& chosen, float gravity)
        : settings(chosen), mpRagdoll(std::make_unique<Ragdoll>(design, gravity)), mHeight(design.getHipHeight())
    {
        CORE_ASSERT(gravity > 0.0f);
        CORE_ASSERT(!design.spine.empty());
        mBeat = std::sqrt(mHeight / gravity);
        mLowest = mHeight;
        for (const SpinePoint& point : design.spine)
        {
            mCentre += point.place / (float)design.spine.size();
            mLowest = std::min(mLowest, point.place.y - point.radius * std::min(point.flatness, 1.0f));
        }
        mLowest = std::max(mLowest, 0.0f) * 0.92f;
        const Vector3 along = design.spine.back().place - design.spine.front().place;
        mIsUpright = along.y > std::abs(along.z);
        for (const LimbDesign& limb : design.limbs)
        {
            mLegs += limb.kind != LimbKind::LEG ? 0 : limb.isMirrored ? 2 : 1;
        }
    }

    float Reflexes::findBalance(const Member& member) const
    {
        const float legs = std::clamp(0.32f + 0.05f * (float)mLegs, 0.0f, 0.75f);
        CORE_ASSERT(settings.balance >= 0.0f);
        CORE_ASSERT(mLegs >= 0);
        const bool isShaky = member.pMover->isJumping() || mFooting == Footing::RISING;
        const float sound = 1.0f - 0.5f * member.pCreature->getLameness();
        return legs * settings.balance * sound * (isShaky ? 0.5f : 1.0f);
    }

    void Reflexes::enter(cyclone::World& world, const Member& member)
    {
        CORE_ASSERT(mHeight > 0.0f);
        if (!mpRagdoll->isIn())
        {
            mpRagdoll->enter(world, *member.pCreature, member.pMover->getVelocity());
        }
        mLeaving = 0.0f;
        CORE_ASSERT(mpRagdoll->isIn());
    }

    void Reflexes::collapse()
    {
        CORE_ASSERT(mpRagdoll->isIn());
        mpRagdoll->tense();
        mpRagdoll->setSolid(true);
        mFooting = Footing::DOWN;
        mSeconds = 0.0f;
        mStill = 0.0f;
        mIsWanted = false;
        CORE_ASSERT(isDown());
    }

    void Reflexes::knock(cyclone::World& world, const Member& member, Vector3 place, Vector3 knock)
    {
        if (!isWhole(member) || !CORE_ASSERT(std::isfinite(dot(knock, knock))))
        {
            return;
        }
        enter(world, member);
        mpRagdoll->push(place, knock);
        mStill = 0.0f;
        if (mFooting == Footing::DOWN)
        {
            return;
        }
        const Vector3 speed = flatten(knock / getMass(), member.up);
        const float relative = length(speed) * mBeat / mHeight;
        if (relative > findBalance(member))
        {
            mBrace = 1.0f;
            collapse();
            return;
        }
        member.pMover->shove(speed);
        if (mFooting == Footing::STEADY)
        {
            mFooting = Footing::STUMBLING;
        }
        mSeconds = mFooting == Footing::STUMBLING ? 0.0f : mSeconds;
    }

    void Reflexes::drop(cyclone::World& world, const Member& member)
    {
        if (!isWhole(member) || mFooting == Footing::DOWN)
        {
            return;
        }
        enter(world, member);
        mBrace = 0.0f;
        collapse();
        CORE_ASSERT(isDown());
    }

    Frame Reflexes::findStand(Vector3 up, Vector3 ground) const
    {
        const Quaternion turn = mpRagdoll->getTurn();
        const Vector3 own = rotate({ 0.0f, 1.0f, 0.0f }, turn);
        CORE_ASSERT(length(up) > 0.5f);
        // The shortest way up, except that something on its back rolls over instead of going head over heels
        const bool isOver = dot(own, up) < UPSIDE_DOWN;
        const Vector3 forward = rotate({ 0.0f, 0.0f, 1.0f }, isOver ? turn : engine::fromTo(own, up) * turn);
        const Frame stand = makeFrame(ground, up, forward);
        CORE_ASSERT(std::isfinite(dot(forward, forward)));
        return { ground - rotate({ mCentre.x, 0.0f, mCentre.z }, stand.turn), stand.turn };
    }

    bool Reflexes::startRising(Member& member, const FindGround& findGround, float dt)
    {
        const bool isStill = mpRagdoll->getFastest() < STILL * mHeight / mBeat;
        mStill = isStill ? mStill + dt : 0.0f;
        CORE_ASSERT(dt >= 0.0f);
        CORE_ASSERT(mFooting == Footing::DOWN);
        const bool isReady = mStill >= settings.rest || mSeconds > LONGEST_FALL;
        if (!isReady || (!settings.getsUp && !mIsWanted))
        {
            return false;
        }
        const Vector3 middle = mpRagdoll->getMiddle();
        const engine::RayHit hit = findGround(middle + member.up * (mHeight * 0.1f), middle - member.up * (mHeight * 1.5f));
        if (!hit.isHit)
        {
            return false;
        }
        const bool isClinging = member.pCreature->getDesign().style.isClinging;
        member.pMover->place(findStand(isClinging ? hit.normal : member.up, hit.point));
        member.pMover->setLow(mLowest);
        member.pCreature->reset();
        mpRagdoll->setSolid(false);
        mFooting = Footing::RISING;
        mSeconds = 0.0f;
        mIsWanted = false;
        return true;
    }

    float Reflexes::findRising() const
    {
        CORE_ASSERT(mBeat > 0.0f);
        return std::min(mSeconds / std::max(RISING_BEATS * mBeat, QUICKEST_RISE), 1.0f);
    }

    void Reflexes::begin(Member& member, const FindGround& findGround, float dt)
    {
        if (!mpRagdoll->isIn() || !isWhole(member) || dt <= 0.0f)
        {
            return;
        }
        mSeconds += dt;
        const bool isStarting = mFooting == Footing::DOWN && startRising(member, findGround, dt);
        if (mFooting == Footing::RISING)
        {
            const float rising = findRising();
            member.pMover->setLow(mLowest * (1.0f - rampUp(rising, GATHERING * 0.8f, 1.0f)));
            if (isStarting)
            {
                // Its own pose straight away, for physics to go to
                member.pMover->update({}, member.up, findGround, dt);
                member.pCreature->update(member.pMover->getMotion(), findGround, dt);
            }
        }
        if (mFooting != Footing::DOWN)
        {
            const bool isBowing = mIsUpright && mFooting == Footing::RISING;
            mpRagdoll->follow(*member.pCreature, dt, isBowing ? BOW * (1.0f - rampUp(findRising(), GATHERING * 0.9f, 1.0f)) : 0.0f);
        }
        CORE_ASSERT(std::isfinite(mSeconds));
    }

    Hold Reflexes::findHold() const
    {
        const float beats = mSeconds / mBeat;
        const float rising = findRising();
        Hold hold;
        CORE_ASSERT(mSeconds >= 0.0f);
        switch (mFooting)
        {
            case Footing::STEADY:
                break;
            case Footing::STUMBLING:
                hold.body = engine::lerp(1.2f, 6.0f, rampUp(beats, 0.5f, 4.0f));
                hold.legs = 12.0f;
                hold.weight = 1.0f;
                hold.tone = 0.6f;
                break;
            case Footing::DOWN:
                hold.tone = 0.02f + mBrace * 0.7f * std::exp(-beats * 0.8f);
                break;
            case Footing::RISING:
                hold.legs = 9.0f * rampUp(rising, 0.0f, GATHERING);
                hold.body = 8.0f * rampUp(rising, 0.0f, GATHERING * 1.3f);
                hold.weight = rampUp(rising, 0.0f, GATHERING);
                hold.tone = 0.02f;
                break;
        }
        CORE_ASSERT(hold.weight >= 0.0f && hold.weight <= 1.0f);
        return hold;
    }

    void Reflexes::hold(Vector3 up, float through, float dt)
    {
        if (mpRagdoll->isIn())
        {
            mpRagdoll->hold(findHold(), up, through, dt);
        }
    }

    void Reflexes::settle(Member& member)
    {
        const std::span<engine::BonePlace> places = member.pCreature->changePlaces();
        CORE_ASSERT(mpRagdoll->isIn());
        mpRagdoll->show(*member.pCreature);
        mLeft.assign(places.begin(), places.end());
        mLeaving = 1.0f;
        mpRagdoll->leave();
        member.pMover->setLow(0.0f);
        mFooting = Footing::STEADY;
        CORE_ASSERT(!mpRagdoll->isIn());
    }

    void Reflexes::finish(Member& member, const FindGround& findGround, float dt)
    {
        if (!isWhole(member))
        {
            return;
        }
        if (mpRagdoll->isIn())
        {
            mpRagdoll->finish(findGround);
            if (mFooting == Footing::DOWN)
            {
                const Vector3 middle = mpRagdoll->getMiddle();
                const Frame stand = findStand(member.up, middle - member.up * (mHeight * 0.5f));
                member.pMover->place(stand);
                member.pCreature->setPlace(stand);
            }
            mpRagdoll->show(*member.pCreature);
            const bool hasCaught = mFooting == Footing::STUMBLING && mSeconds > 3.0f * mBeat && mpRagdoll->getApart() < CAUGHT * mHeight;
            const bool hasRisen = mFooting == Footing::RISING && findRising() >= 1.0f;
            if (hasCaught || hasRisen)
            {
                settle(member);
            }
            return;
        }
        const std::span<engine::BonePlace> places = member.pCreature->changePlaces();
        mLeaving = std::max(mLeaving - dt / LEAVING, 0.0f);
        if (mLeaving <= 0.0f || !CORE_ASSERT(places.size() == mLeft.size()))
        {
            return;
        }
        for (std::size_t i = 0; i < places.size(); i++)
        {
            places[i].position = engine::lerp(places[i].position, mLeft[i].position, ease(mLeaving));
            places[i].turn = slerp(places[i].turn, mLeft[i].turn, ease(mLeaving));
        }
    }

    void quicken(cyclone::World& world)
    {
        world.resolverType = cyclone::World::Resolver::SIMULTANEOUS;
        world.simultaneousResolver.iterations = 8;
        world.simultaneousResolver.positionCorrection = 0.35f;
        world.simultaneousResolver.penetrationSlop = 0.002f; // Metres. Small animals would sink in at the usual one.
        world.jointVelocityIterations = 8;
        world.jointPositionIterations = 6;
        CORE_ASSERT(LONGEST_STEP > 0.0f);
    }

    void updateReflexes(std::span<Member> members, cyclone::World& world, const FindGround& findGround, float dt)
    {
        if (!CORE_ASSERT(findGround != nullptr) || !CORE_ASSERT(dt >= 0.0f) || dt <= 0.0f)
        {
            return;
        }
        const auto isIn = [](const Member& member) { return member.pReflexes != nullptr; };
        for (Member& member : members)
        {
            if (isIn(member))
            {
                member.pReflexes->begin(member, findGround, dt);
            }
        }
        const int steps = countPieces(dt, LONGEST_STEP);
        const float step = dt / (float)steps;
        for (int i = 1; i <= steps && !world.bodies.empty(); i++)
        {
            for (const Member& member : members)
            {
                if (isIn(member))
                {
                    member.pReflexes->hold(member.up, (float)i / (float)steps, step);
                }
            }
            world.runPhysics(step);
        }
        for (Member& member : members)
        {
            if (isIn(member))
            {
                member.pReflexes->finish(member, findGround, dt);
            }
        }
    }
}
