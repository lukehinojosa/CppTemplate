#include "Herd.h"

#include <algorithm>
#include <array>
#include <cmath>

#include <creatures/Animals.h>
#include <engine/Gizmos.h>
#include <engine/Tools.h>

#include "core/Assert.h"

using engine::Vector3;

namespace
{
    constexpr float HIPS = 0.7f; // How high they're all made to be, so that an ant can be seen next to a horse
    constexpr float LONGEST = 3.2f;
    constexpr float HARD = 0.95f; // How hard a foot comes down to raise dust
    constexpr float PUFFS = 14.0f; // From each foot each second, for how fast it slides
    constexpr float FLAT_OUT = 2.2f; // For their size
    constexpr float SHOVE = 0.4f; // Hip heights a beat
    constexpr float LOST = -12.0f; // Metres down, where there's nothing left to land on
    constexpr const char* PERSON = "person from blender";
    constexpr const char* FILE_START = "assets/";

    const engine::MoveSet& getGaits()
    {
        static const engine::MoveSet GAITS = { "gaits", { { "idle", {} }, { "walk", { 0.0f, 1.6f } }, { "run", { 0.0f, 4.2f } } } };
        return GAITS;
    }

    float pickSeconds(int least, int most)
    {
        CORE_ASSERT(least <= most);
        return (float)engine::randomInt(least * 10, most * 10) / 10.0f;
    }

    constexpr std::array<const char*, 2> MOVES_FOR = { "dog", "cat" };

    float getLength(const creatures::Design& design)
    {
        CORE_ASSERT(design.spine.size() >= 2);
        return distance(design.spine.front().place, design.spine.back().place);
    }
}

void Herd::load()
{
    for (std::size_t i = 0; i < MOVES_FOR.size(); i++)
    {
        core::Result<creatures::Moves> moves = creatures::loadMoves(std::string("assets/") + MOVES_FOR[i] + ".moves.json");
        if (moves)
        {
            mMoves[i] = moves.getValue();
        }
        else
        {
            engine::logWarning("CREATURES: can't read %s", moves.getError().c_str());
        }
    }
    mPerson = engine::Model("assets/figure.glb");
    if (!mPerson.isLoaded())
    {
        return;
    }
    const engine::Skeleton& bones = mPerson.getSkeleton();
    creatures::RigNames names;
    names.spine = { "hips", "spine", "head" };
    names.limbs = { { "upper_leg_left", "foot_left", creatures::LimbKind::LEG, creatures::HipKind::BALL, { 0.22f, 0.09f } },
                    { "upper_leg_right", "foot_right", creatures::LimbKind::LEG, creatures::HipKind::BALL, { 0.22f, 0.09f } } };
    names.style = creatures::getStyle("person");
    mRig = creatures::Rig(bones, names);
    const std::array<engine::BoneMap::Pair, 6> arms = { { { "hips", "hips" }, { "upper_arm_left", "upper_arm_left" }, { "lower_arm_left", "lower_arm_left" },
                                                          { "upper_arm_right", "upper_arm_right" }, { "lower_arm_right", "lower_arm_right" }, { "head", "head" } } };
    mArms = engine::BoneMap(bones, bones, arms);
    mActor = engine::Animator(bones);
    CORE_ASSERT(mRig.isWhole());
    CORE_ASSERT(mArms.isWhole());
}

creatures::Design Herd::makeDesign(const HerdSettings& settings, const std::string& name) const
{
    CORE_ASSERT(settings.size > 0.0f && settings.extraPairs >= 0 && settings.missingLegs >= 0);
    creatures::Design design = creatures::makeAnimal(name);
    if (name == PERSON)
    {
        return mRig.getDesign(); // Its bones are where the model has them
    }
    if (name.starts_with(FILE_START))
    {
        core::Result<creatures::Design> loaded = creatures::loadDesign(name);
        if (loaded)
        {
            design = loaded.getValue();
        }
        else
        {
            engine::logWarning("CREATURES: can't read %s", loaded.getError().c_str());
        }
    }
    const float big = std::min(HIPS / design.getHipHeight(), LONGEST / getLength(design));
    design = creatures::addLegs(creatures::scaleDesign(design, big * settings.size), settings.extraPairs);
    for (int i = 0; i < settings.missingLegs; i++)
    {
        // From alternate sides
        const auto isLeg = [](const creatures::LimbDesign& limb) { return limb.kind == creatures::LimbKind::LEG && limb.isMirrored; };
        const auto it = std::find_if(design.limbs.begin(), design.limbs.end(), isLeg);
        if (it != design.limbs.end())
        {
            const std::string limb = it->name;
            design = creatures::removeLeg(design, limb, i % 2 == 0 ? 1 : -1);
        }
    }
    if (!settings.style.empty())
    {
        design.style = creatures::getStyle(settings.style);
    }
    CORE_ASSERT(design.check().isOk());
    return design;
}

void Herd::addKind(const HerdSettings& settings, const std::string& name)
{
    Kind kind;
    kind.design = makeDesign(settings, name);
    kind.isPerson = name == PERSON && mRig.isWhole();
    if (!kind.isPerson)
    {
        kind.skin = creatures::Skin(kind.design);
        kind.skeleton = creatures::Creature(kind.design).getSkeleton();
    }
    mKinds.push_back(std::move(kind));
    CORE_ASSERT(!mKinds.empty());
}

void Herd::addWalker(std::size_t number, const Ground& ground)
{
    CORE_ASSERT(number < mKinds.size());
    const Kind& kind = mKinds[number];
    const float apart = kind.design.getHipHeight() * 1.6f + getLength(kind.design) * 0.6f;
    const float round = (float)mMembers.size() * 2.399963f;
    const float out = apart * std::sqrt((float)mMembers.size());
    Vector3 place = ground.getStart() + Vector3{ out * std::cos(round), 0.0f, out * std::sin(round) };
    if (ground.isInSpace())
    {
        place = rotate(ground.getStart(), engine::fromAxisAngle({ std::cos(round), 0.0f, std::sin(round) }, out / ground.getSize()));
    }
    place = ground.findFloor(place);
    creatures::MoverSettings settings;
    settings.stopsAtEdges = true;
    Walker walker{ number, creatures::Creature(kind.design), creatures::Mover(kind.design, settings), creatures::Reflexes(kind.design), {}, place, 0.0f, 0.0f, 0.0f, round, false, false, {}, {} };
    walker.mover.place(creatures::makeFrame(place, ground.getUp(place), { std::sin(round), 0.1f, std::cos(round) }));
    const creatures::Moves* pMoves = findMoves(kind.design.name);
    if (pMoves != nullptr)
    {
        walker.creature.setMoves(*pMoves);
        creatures::MindSettings wishes;
        wishes.roam = ground.isInSpace() ? ground.getSize() * 4.0f : std::min(ground.getSize() * 0.8f, 16.0f);
        walker.mind = creatures::Mind(wishes, place, (std::uint32_t)mMembers.size() + 1u);
    }
    if (kind.isPerson)
    {
        walker.animator = engine::Animator(mPerson.getSkeleton());
        walker.feet = engine::Feet(mPerson.getSkeleton(), { "foot_left", "foot_right" });
    }
    else if (kind.wave.isWhole())
    {
        walker.animator = engine::Animator(kind.skeleton);
    }
    mMembers.push_back(std::move(walker));
    CORE_ASSERT(mMembers.size() <= (std::size_t)MOST);
}

Vector3 Herd::mind(Walker& walker, const Ground& ground, float dt) const
{
    const creatures::FindGround findGround = [&ground](Vector3 from, Vector3 to) { return ground.cast(from, to); };
    const Vector3 place = walker.mover.getPlace().position;
    CORE_ASSERT(walker.creature.hasMoves());
    CORE_ASSERT(dt >= 0.0f);
    walker.mind.settings.speed = mSpeed * std::sqrt(walker.creature.getHipHeight() * 9.81f);
    walker.mind.settings.isWandering = mIsWandering;
    if (mMembers.size() > 1 && engine::randomInt(0, 400) == 0)
    {
        // One of the others catches its eye
        const Walker& other = mMembers[(std::size_t)engine::randomInt(0, (int)mMembers.size() - 1)];
        if (&other != &walker && distance(other.mover.getPlace().position, place) < 12.0f * walker.creature.getHipHeight())
        {
            walker.mind.notice(other.creature.getPlace().toWorld({ 0.0f, other.creature.getHipHeight() * 1.2f, 0.0f }));
        }
    }
    mindBall(walker);
    const Vector3 wanted = walker.mind.update(walker.creature, walker.mover, ground.getUp(place), findGround, dt, keepApart(walker));
    walker.mover.settings.daring = walker.mind.getDaring();
    return wanted;
}

void Herd::mindBall(Walker& walker) const
{
    CORE_ASSERT(walker.creature.hasMoves());
    CORE_ASSERT(std::isfinite(dot(mBallPlace, mBallPlace)));
    switch (mBall)
    {
    case Ball::LEADS:
        walker.mind.follow(mBallPlace, mBallSpeed);
        break;
    case Ball::CHASED:
        walker.mind.chase(mBallPlace, mBallSpeed);
        break;
    case Ball::SCARES:
        walker.mind.flee(mBallPlace);
        break;
    case Ball::NONE:
        break;
    }
}

Vector3 Herd::goByBall(Walker& walker) const
{
    const creatures::Frame& now = walker.mover.getPlace();
    const float height = walker.creature.getHipHeight();
    const float flatOut = FLAT_OUT * std::sqrt(height * 9.81f);
    const Vector3 way = creatures::flatten(mBallPlace - now.position, now.getUp());
    const float far = length(way);
    const float near = height * 1.3f + getLength(walker.creature.getDesign()) * 0.5f;
    CORE_ASSERT(mBall != Ball::NONE);
    CORE_ASSERT(near > 0.0f);
    walker.goal = now.position;
    walker.hurry = mBall == Ball::LEADS ? 0.0f : 0.1f;
    const Vector3 apart = keepApart(walker) * flatOut;
    if (mBall == Ball::SCARES)
    {
        const bool isScared = far < height * 12.0f && far > 0.01f;
        return apart + (isScared ? way * (-flatOut / far) : Vector3{});
    }
    if (far < near)
    {
        return apart;
    }
    const float speed = mBall == Ball::CHASED ? flatOut : std::min(length(mBallSpeed) + std::sqrt((far - near) * 6.0f), flatOut);
    return apart + way * (speed / far);
}

void Herd::rescue(Walker& walker, const Ground& ground) const
{
    const creatures::Frame& now = walker.mover.getPlace();
    CORE_ASSERT(std::isfinite(dot(now.position, now.position)));
    CORE_ASSERT(ground.getSize() > 0.0f);
    if (ground.isInSpace() || now.position.y > LOST)
    {
        return;
    }
    walker.mover.place(creatures::makeFrame(ground.getStart(), { 0.0f, 1.0f, 0.0f }, now.getForward()));
    walker.mind.halt();
    walker.goal = ground.getStart();
}

void Herd::act(std::string_view name)
{
    CORE_ASSERT(!name.empty());
    CORE_ASSERT(!mMembers.empty());
    for (Walker& walker : mMembers)
    {
        if (walker.creature.hasMoves())
        {
            walker.mind.wantTo(name);
        }
    }
}

void Herd::start(const HerdSettings& settings, const Ground& ground)
{
    mMembers.clear();
    mKinds.clear();
    mWorld.colliders = { &ground.getSolid() };
    creatures::quicken(mWorld);
    if (settings.who == "everyone")
    {
        for (const std::string& name : creatures::getAnimalNames())
        {
            addKind(settings, name);
        }
    }
    else
    {
        addKind(settings, settings.who);
    }
    const std::array<engine::BoneMap::Pair, 5> arms = { { { "hips", "spine4" }, { "upper_arm_left", "arm1.L" }, { "lower_arm_left", "arm2.L" }, { "upper_arm_right", "arm1.R" }, { "lower_arm_right", "arm2.R" } } };
    for (Kind& kind : mKinds)
    {
        if (kind.design.name == "centaur" && mPerson.isLoaded())
        {
            kind.wave = engine::BoneMap(mPerson.getSkeleton(), kind.skeleton, arms);
        }
    }
    const int count = std::clamp(settings.count, (int)mKinds.size(), MOST);
    mMembers.reserve((std::size_t)count);
    for (int i = 0; i < count; i++)
    {
        addWalker((std::size_t)i % mKinds.size(), ground);
    }
    mCrowd.clear();
    for (Walker& walker : mMembers)
    {
        creatures::Member member;
        member.pCreature = &walker.creature;
        member.pMover = &walker.mover;
        member.pReflexes = &walker.reflexes;
        mCrowd.push_back(member);
    }
    CORE_ASSERT(mCrowd.size() == mMembers.size());
    CORE_ASSERT(!mMembers.empty());
}

Vector3 Herd::climb(Walker& walker, const Ground& ground, float speed, float dt) const
{
    // Anywhere is ground to these, so they go on ahead, turning as they like
    const creatures::Frame& now = walker.mover.getPlace();
    walker.wander += dt * speed / walker.creature.getHipHeight() * 0.12f;
    const float turn = 0.07f * std::sin(walker.wander) * std::sin(walker.wander * 0.37f + 1.0f);
    Vector3 way = rotate(now.getForward(), engine::fromAxisAngle(now.getUp(), turn));
    const Vector3 flat = { now.position.x, 0.0f, now.position.z };
    CORE_ASSERT(speed >= 0.0f);
    if (!ground.isInSpace() && length(flat) > ground.getSize() && dot(way, flat) > 0.0f)
    {
        way = creatures::flatten(-flat, now.getUp());
    }
    if (walker.isSent)
    {
        way = creatures::flatten(walker.goal - now.position, now.getUp());
        walker.isSent = length(walker.goal - now.position) > walker.creature.getHipHeight() * 2.5f;
    }
    way = (length(way) > 0.01f ? normalize(way) : now.getForward()) + keepApart(walker);
    CORE_ASSERT(std::isfinite(dot(way, way)));
    return length(way) > 0.01f ? normalize(way) * speed : Vector3{};
}

Vector3 Herd::keepApart(const Walker& walker) const
{
    const Vector3 place = walker.mover.getPlace().position;
    const auto getRoom = [](const Walker& one) { return one.creature.getHipHeight() * 0.7f + getLength(one.creature.getDesign()) * 0.3f; };
    const float own = getRoom(walker);
    Vector3 push{};
    CORE_ASSERT(own > 0.0f);
    for (const Walker& other : mMembers)
    {
        const Vector3 away = place - other.mover.getPlace().position;
        const float far = length(away);
        const float room = own + getRoom(other);
        push += &other != &walker && far < room && far > 0.001f ? away / far * (1.0f - far / room) : Vector3{};
    }
    CORE_ASSERT(std::isfinite(dot(push, push)));
    return push;
}

Vector3 Herd::decide(Walker& walker, const Ground& ground, float dt) const
{
    if (walker.creature.hasMoves())
    {
        return mind(walker, ground, dt);
    }
    const creatures::Frame& now = walker.mover.getPlace();
    const float height = walker.creature.getHipHeight();
    const float speed = mSpeed * std::sqrt(height * 9.81f);
    CORE_ASSERT(speed >= 0.0f);
    if (walker.creature.getDesign().style.isClinging)
    {
        walker.isSent = walker.isSent || mBall == Ball::LEADS || mBall == Ball::CHASED;
        walker.goal = mBall == Ball::LEADS || mBall == Ball::CHASED ? mBallPlace : walker.goal;
        return climb(walker, ground, speed, dt);
    }
    if (mBall != Ball::NONE)
    {
        const Vector3 wanted = goByBall(walker);
        walker.mover.settings.daring = walker.hurry > 0.0f ? 1.0f : 0.0f;
        return wanted;
    }
    walker.hurry = std::max(walker.hurry - dt, 0.0f);
    walker.mover.settings.daring = walker.hurry > 0.0f ? 1.0f : 0.0f;
    if (walker.rest > 0.0f)
    {
        walker.rest -= dt;
        return {};
    }
    const Vector3 way = creatures::flatten(walker.goal - now.position, now.getUp());
    walker.stuck = walker.mover.isBlocked() ? walker.stuck + dt : 0.0f;
    const float near = height * (1.0f + mSpeed) + getLength(walker.creature.getDesign()) * 0.5f;
    if (length(way) < near || walker.stuck > 0.4f)
    {
        walker.rest = walker.stuck == 0.0f && engine::randomInt(0, 3) == 0 ? pickSeconds(1, 3) : 0.0f;
        walker.goal = ground.pickPlace(now.position, 14.0f);
        walker.stuck = 0.0f;
    }
    const Vector3 wanted = (length(way) > 0.01f ? normalize(way) : Vector3{}) + keepApart(walker) * 1.5f;
    CORE_ASSERT(std::isfinite(dot(wanted, wanted)));
    return length(wanted) > 0.01f ? normalize(wanted) * speed : Vector3{};
}

void Herd::update(const Ground& ground, Vector3 eye, float dt)
{
    CORE_ASSERT(mCrowd.size() == mMembers.size());
    CORE_ASSERT(dt >= 0.0f);
    for (std::size_t i = 0; i < mMembers.size(); i++)
    {
        mCrowd[i].wanted = decide(mMembers[i], ground, dt);
        mCrowd[i].up = ground.getUp(mMembers[i].mover.getPlace().position);
    }
    const creatures::FindGround findGround = [&ground](Vector3 from, Vector3 to) { return ground.cast(from, to); };
    creatures::updateCrowd(mCrowd, eye, findGround, dt);
    creatures::updateReflexes(mCrowd, mWorld, findGround, dt);
    mActor.update(dt);
    mWaving = std::max(mWaving - dt, 0.0f);
    for (Walker& walker : mMembers)
    {
        rescue(walker, ground);
        animate(walker, ground, dt);
    }
}

void Herd::animate(Walker& walker, const Ground& ground, float dt)
{
    const Kind& kind = mKinds[walker.kind];
    CORE_ASSERT(dt >= 0.0f);
    if (kind.isPerson)
    {
        animatePerson(walker, ground, dt);
        return;
    }
    if (!kind.wave.isWhole())
    {
        return;
    }
    // A person's animation for the arms, over a horse's legs
    walker.animator.follow(walker.creature.getPlaces(), 0.0f);
    walker.animator.update(dt);
    kind.wave.apply(mActor, walker.animator, creatures::ease(std::min(mWaving * 2.0f, 1.0f)));
    CORE_ASSERT(walker.animator.isFollowing());
}

void Herd::animatePerson(Walker& walker, const Ground& ground, float dt)
{
    const creatures::Motion& motion = walker.mover.getMotion();
    const float speed = length(walker.mover.getVelocity());
    const bool isPlaying = mIsPlaying && !walker.mover.isJumping();
    CORE_ASSERT(mRig.isWhole());
    CORE_ASSERT(std::isfinite(speed));
    walker.animator.setMove(speed);
    if (isPlaying)
    {
        walker.animator.play(getGaits(), 0.35f);
    }
    else
    {
        mRig.apply(walker.creature, walker.animator, 0.35f);
    }
    walker.animator.update(dt);
    if (!isPlaying && mArms.isWhole())
    {
        mActor.setMove(speed);
        mActor.play(getGaits());
        mArms.apply(mActor, walker.animator, 0.8f);
    }
    walker.feet.setOn(isPlaying && !motion.isInAir);
    const auto findGround = [&ground](Vector3 from, Vector3 to) { return ground.cast(from, to); };
    walker.feet.update(walker.animator, mRig.getTransform(walker.creature), findGround, dt);
}

void Herd::sendTo(Vector3 place)
{
    for (Walker& walker : mMembers)
    {
        walker.goal = place;
        walker.mind.goTo(place);
        walker.rest = 0.0f;
        walker.isSent = true;
    }
    CORE_ASSERT(std::isfinite(dot(place, place)));
}

void Herd::showBall(Ball ball, Vector3 place, Vector3 velocity)
{
    mBall = ball;
    mBallPlace = place;
    mBallSpeed = velocity;
    CORE_ASSERT(std::isfinite(dot(place, place)));
    CORE_ASSERT(std::isfinite(dot(velocity, velocity)));
}

void Herd::halt()
{
    for (Walker& walker : mMembers)
    {
        walker.mind.halt();
        walker.rest = 2.0f;
        walker.hurry = 2.0f;
        walker.isSent = false;
        CORE_ASSERT(walker.rest > 0.0f);
    }
    CORE_ASSERT(!mMembers.empty());
}

void Herd::scrape(engine::Effects& effects, float dt) const
{
    CORE_ASSERT(effects.hasEffect("scrape"));
    CORE_ASSERT(dt >= 0.0f);
    for (const Walker& walker : mMembers)
    {
        const Vector3 skid = walker.creature.getSkid();
        const float height = walker.creature.getHipHeight();
        const float fast = length(skid) * walker.creature.getBeat() / height;
        for (const creatures::Footfall& footfall : walker.creature.getFootfalls())
        {
            if (footfall.strength > HARD)
            {
                effects.play("scrape", footfall.place, footfall.normal, height * 0.7f);
            }
        }
        for (const creatures::Creature::Foot& foot : walker.creature.getFeet())
        {
            const bool isPuff = !foot.isUp && fast > 0.2f && (float)engine::randomInt(0, 1000) < PUFFS * fast * dt * 1000.0f;
            if (isPuff)
            {
                effects.play("scrape", foot.place.position, normalize(foot.place.getUp() + normalize(skid) * 0.8f), height);
            }
        }
    }
}

void Herd::jump(const Ground& ground)
{
    const creatures::FindGround findGround = [&ground](Vector3 from, Vector3 to) { return ground.cast(from, to); };
    for (Walker& walker : mMembers)
    {
        const bool isJumping = walker.mover.jumpAhead(findGround);
        walker.rest = isJumping ? 0.0f : walker.rest;
    }
    CORE_ASSERT(!mMembers.empty());
}

const creatures::Moves* Herd::findMoves(const std::string& animal) const
{
    CORE_ASSERT(MOVES_FOR.size() == mMoves.size());
    for (std::size_t i = 0; i < MOVES_FOR.size(); i++)
    {
        if (animal == MOVES_FOR[i])
        {
            return mMoves[i].getCount() > 0 ? &mMoves[i] : nullptr;
        }
    }
    CORE_ASSERT(!animal.empty());
    return nullptr;
}

int Herd::findWorker(const creatures::Creature& creature)
{
    CORE_ASSERT(creature.getLimbCount() > 0);
    const creatures::Design& design = creature.getDesign();
    for (const creatures::LimbDesign& limb : design.limbs)
    {
        if (limb.canGrab)
        {
            return creature.findLimb(limb.name, 1);
        }
    }
    // Any leg will do, and the one furthest forward is best
    int best = -1;
    float ahead = -1.0e9f;
    for (const creatures::Creature::Foot& foot : creature.getFeet())
    {
        best = foot.rest.z > ahead ? foot.limb : best;
        ahead = std::max(ahead, foot.rest.z);
    }
    CORE_ASSERT(best < creature.getLimbCount());
    return best;
}

void Herd::strike()
{
    for (Walker& walker : mMembers)
    {
        const creatures::Frame& now = walker.mover.getPlace();
        const float front = walker.creature.getDesign().spine.back().place.z;
        const int limb = walker.creature.findStriker(now.toWorld({ 0.01f, walker.creature.getHipHeight(), front + walker.creature.getHipHeight() }));
        CORE_ASSERT(limb < walker.creature.getLimbCount());
        if (limb < 0)
        {
            continue;
        }
        const Vector3 tip = walker.creature.getTip(limb);
        const float reach = walker.creature.getReach(limb);
        const bool isBite = limb == walker.creature.findLimb("neck");
        const float height = walker.creature.getHipHeight();
        // At the air in front of it, where it will be by then
        const Vector3 ahead = walker.mover.getVelocity() * (walker.creature.getBeat() * 1.4f) + now.getForward() * (height * 0.3f) - now.getUp() * (height * 0.05f);
        walker.creature.strike(limb, tip + (isBite ? ahead : now.getForward() * (reach * 0.7f) + now.getUp() * (reach * 0.5f)));
    }
    CORE_ASSERT(!mMembers.empty());
}

void Herd::carry()
{
    for (Walker& walker : mMembers)
    {
        const int limb = findWorker(walker.creature);
        walker.isCarrying = !walker.isCarrying && limb >= 0;
        if (limb < 0)
        {
            continue;
        }
        if (walker.isCarrying)
        {
            const float reach = walker.creature.getReach(limb);
            walker.creature.carry(limb, { 0.0f, reach * 0.45f, reach * 0.35f });
        }
        else
        {
            walker.creature.release(limb);
        }
    }
    CORE_ASSERT(!mMembers.empty());
}

void Herd::shove(float strength)
{
    CORE_ASSERT(strength >= 0.0f);
    CORE_ASSERT(mCrowd.size() == mMembers.size());
    for (std::size_t i = 0; i < mMembers.size(); i++)
    {
        Walker& walker = mMembers[i];
        const creatures::Frame& now = walker.creature.getPlace();
        const float height = walker.creature.getHipHeight();
        const float round = pickSeconds(0, 62);
        const Vector3 way = now.getLeft() * std::cos(round) + now.getForward() * std::sin(round);
        const float speed = strength * SHOVE * height / walker.creature.getBeat();
        walker.reflexes.knock(mWorld, mCrowd[i], now.toWorld({ 0.0f, height * 1.1f, 0.0f }) - way * height, way * (speed * walker.reflexes.getMass()));
    }
}

void Herd::setHurt(float hurt)
{
    CORE_ASSERT(hurt >= 0.0f && hurt <= 1.0f);
    for (Walker& walker : mMembers)
    {
        // The leg furthest forward on its left
        int sore = -1;
        float ahead = -1.0e9f;
        for (const creatures::Creature::Foot& foot : walker.creature.getFeet())
        {
            const bool isLeft = foot.rest.x >= 0.0f;
            sore = isLeft && foot.rest.z > ahead ? foot.limb : sore;
            ahead = isLeft ? std::max(ahead, foot.rest.z) : ahead;
        }
        if (sore >= 0)
        {
            walker.creature.setHurt(sore, hurt);
        }
        CORE_ASSERT(sore < walker.creature.getLimbCount());
    }
}

void Herd::goLimp()
{
    CORE_ASSERT(!mMembers.empty());
    CORE_ASSERT(mCrowd.size() == mMembers.size());
    for (std::size_t i = 0; i < mMembers.size(); i++)
    {
        creatures::Reflexes& reflexes = mMembers[i].reflexes;
        const bool isLimp = reflexes.isDown() && !reflexes.settings.getsUp;
        reflexes.settings.getsUp = isLimp;
        if (!isLimp)
        {
            reflexes.drop(mWorld, mCrowd[i]);
        }
    }
}

void Herd::wave()
{
    CORE_ASSERT(mWaving >= 0.0f);
    if (mPerson.isLoaded())
    {
        mActor.play("wave", engine::Playback::LOOP);
        mWaving = 4.0f;
    }
}

void Herd::draw(const engine::Lighting& lighting) const
{
    CORE_ASSERT(mCrowd.size() == mMembers.size());
    for (const Walker& walker : mMembers)
    {
        const Kind& kind = mKinds[walker.kind];
        if (kind.isPerson)
        {
            mPerson.draw(walker.animator, mRig.getTransform(walker.creature), lighting.getAnimatedShader());
        }
        else if (kind.wave.isWhole())
        {
            kind.skin.draw(walker.animator, walker.creature.getTransform(), lighting, walker.creature.getCare());
        }
        else
        {
            kind.skin.draw(walker.creature, lighting);
        }
    }
}

void Herd::showBones(engine::Gizmos& gizmos) const
{
    const engine::GizmoStyle onTop = { .isOnTop = true };
    CORE_ASSERT(!mMembers.empty());
    for (const Walker& walker : mMembers)
    {
        const std::span<const engine::BonePlace> places = walker.creature.getPlaces();
        const engine::Skeleton& skeleton = walker.creature.getSkeleton();
        const engine::Matrix transform = walker.creature.getTransform();
        for (std::size_t i = 0; i < places.size(); i++)
        {
            const int parent = skeleton.getParent((int)i);
            if (parent >= 0)
            {
                gizmos.line(engine::transform(places[(std::size_t)parent].position, transform), engine::transform(places[i].position, transform), engine::ORANGE, onTop);
            }
        }
        for (const creatures::Creature::Foot& foot : walker.creature.getFeet())
        {
            const float size = walker.creature.getHipHeight() * 0.12f;
            gizmos.circle(foot.isUp ? foot.to.position : foot.place.position, foot.to.getUp(), size, foot.isUp ? engine::SKYBLUE : engine::LIME, onTop);
        }
    }
    CORE_ASSERT(gizmos.countLines() <= engine::Gizmos::MOST_LINES);
}
