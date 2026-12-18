#include "creatures/Ragdoll.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <numbers>

#include <engine/Conversions.h>

#include "core/Assert.h"

using engine::Quaternion;
using engine::toCyclone;
using engine::toEngine;
using engine::Vector3;

namespace creatures
{
    namespace
    {
        constexpr float PI = std::numbers::pi_v<float>;
        constexpr float LEAST_MASS = 0.2f; // Kilograms in all, since physics can't tell anything much lighter from nothing
        constexpr float LIGHTEST = 0.004f; // Share of the whole that any part weighs at least, or thin legs would shake
        constexpr float STOUTEST = 0.3f; // How thick a part is at least, for its length, when it's turned
        constexpr float NOTABLE = 0.03f; // Share of the whole that counts when asking how fast it moves
        constexpr float FLAT = 0.12f; // How far from round a part gets two solids
        constexpr float BARELY_BENT = 0.05f; // Radians
        constexpr float GIVE = 0.1f; // Radians that a hinge gives sideways
        constexpr float YIELD = 0.5f; // Radians off at which a muscle pulls as hard as it can
        constexpr float LOOSE = 0.04f; // How much even a limp joint drags, next to what it carries
        constexpr float SHARED = 0.6f; // Of a knock that goes into the whole body at once
        constexpr float HARDEST = 4.0f; // Hip heights a beat that one part can be knocked to
        constexpr int MOST_PARTS = 64; // That can tell each other apart
        constexpr int NEAR_PARTS = 2; // Joints apart that never touch

        // How hard a rod with round ends is to turn about its middle
        cyclone::Matrix3 findInertia(Vector3 half, float radius, float mass)
        {
            const float reach = length(half);
            CORE_ASSERT(mass > 0.0f);
            CORE_ASSERT(radius > 0.0f);
            const Vector3 way = reach > 1e-6f ? half / reach : Vector3{ 0.0f, 1.0f, 0.0f };
            const float wide = std::max(radius, reach * STOUTEST);
            const float about = mass * wide * wide * 0.5f;
            const float across = mass * (wide * wide * 0.25f + reach * reach / 3.0f);
            const std::array<float, 3> d = { way.x, way.y, way.z };
            cyclone::Matrix3 inertia;
            for (std::size_t i = 0; i < 9; i++)
            {
                inertia.data[i] = d[i / 3] * d[i % 3] * (about - across) + (i / 3 == i % 3 ? across : 0.0f);
            }
            return inertia;
        }

        // How far one turn is from another, as an axis times an angle
        Vector3 findTurning(Quaternion from, Quaternion to)
        {
            Quaternion between = engine::normalize(to * inverse(from));
            between = between.w < 0.0f ? Quaternion{ -between.x, -between.y, -between.z, -between.w } : between;
            const Vector3 axis = { between.x, between.y, between.z };
            const float sine = length(axis);
            CORE_ASSERT(std::isfinite(sine));
            return sine > 1e-6f ? axis / sine * (2.0f * std::atan2(sine, between.w)) : Vector3{};
        }

        int takeFamily()
        {
            static std::atomic<int> next = 1;
            return next++;
        }
    }

    Ragdoll::Ragdoll(const Design& design, float gravity) : mGravity(gravity), mHeight(design.getHipHeight())
    {
        CORE_ASSERT(gravity > 0.0f);
        CORE_ASSERT(mHeight > 0.0f);
        mBeat = std::sqrt(mHeight / gravity);
        addSpine(design);
        const int lastSpine = (int)mParts.size() - 1;
        for (const LimbDesign& limb : design.getAllLimbs())
        {
            addLimb(limb, lastSpine);
        }
        weigh();
        findStrains();
        chooseTouching();
    }

    Ragdoll::~Ragdoll()
    {
        leave();
    }

    Ragdoll::Part& Ragdoll::addPart(const Shape& shape, int parent)
    {
        std::unique_ptr<Part> pPart = std::make_unique<Part>();
        pPart->parent = parent;
        pPart->half = (shape.to - shape.from) * 0.5f;
        pPart->rest = (shape.from + shape.to) * 0.5f;
        pPart->radius = std::max(shape.radius * std::min(shape.flatness, 1.0f), 0.0005f);
        const float round = shape.radius * shape.radius * shape.flatness;
        pPart->mass = DENSITY * PI * round * (2.0f * length(pPart->half) + shape.radius * 1.33f);
        addSolids(*pPart, shape);
        mParts.push_back(std::move(pPart));
        CORE_ASSERT(parent < (int)mParts.size() - 1);
        CORE_ASSERT(mParts.back()->mass > 0.0f);
        return *mParts.back();
    }

    void Ragdoll::addSolids(Part& part, const Shape& shape)
    {
        const float reach = length(part.half);
        const Vector3 way = reach > 1e-6f ? part.half / reach : Vector3{ 0.0f, 0.0f, 1.0f };
        const float spare = std::abs(1.0f - shape.flatness) > FLAT ? shape.radius * std::abs(1.0f - shape.flatness) : 0.0f;
        const Vector3 across = std::abs(way.x) < 0.9f ? normalize(Vector3{ 1.0f, 0.0f, 0.0f } - way * way.x) : Vector3{ 0.0f, 0.0f, 1.0f };
        const Vector3 aside = shape.flatness < 1.0f ? across : normalize(cross(way, across));
        const float straight = std::max(reach - part.radius * 0.5f, 0.0f);
        const int count = spare > 0.0f ? 2 : 1;
        CORE_ASSERT(part.radius > 0.0f);
        for (int i = 0; i < count; i++)
        {
            std::unique_ptr<cyclone::CapsuleCollider> pSolid = std::make_unique<cyclone::CapsuleCollider>(part.radius, straight, &part.body);
            const engine::Matrix turn = engine::makeRotation(engine::fromTo({ 0.0f, 1.0f, 0.0f }, way));
            pSolid->offset = toCyclone(turn * engine::makeTranslation(aside * (i == 0 ? spare : -spare)));
            part.solids.push_back(std::move(pSolid));
        }
        CORE_ASSERT(!part.solids.empty());
    }

    void Ragdoll::addSpine(const Design& design)
    {
        CORE_ASSERT(design.spine.size() >= 2);
        for (std::size_t i = 0; i + 1 < design.spine.size(); i++)
        {
            const SpinePoint& from = design.spine[i];
            const SpinePoint& to = design.spine[i + 1];
            Part& part = addPart({ from.place, to.place, (from.radius + to.radius) * 0.5f, (from.flatness + to.flatness) * 0.5f }, (int)i - 1);
            part.isSpine = true;
            part.limits.isOn = true;
            part.limits.axis = toCyclone(normalize(to.place - from.place));
            part.limits.lowest = -0.2f;
            part.limits.highest = 0.2f;
            part.limits.swing = design.style.isLong ? 0.5f : 0.32f;
        }
        CORE_ASSERT(mParts.size() + 1 == design.spine.size());
    }

    void Ragdoll::limitHip(Part& part, const LimbDesign& limb)
    {
        float swing = 0.8f;
        float twist = 0.4f;
        switch (limb.kind)
        {
            case LimbKind::LEG:
                swing = limb.hip == HipKind::UPRIGHT ? 0.8f : 1.1f;
                break;
            case LimbKind::ARM:
                swing = 1.8f;
                twist = 0.9f;
                break;
            case LimbKind::NECK:
                swing = 0.6f;
                break;
            case LimbKind::TAIL:
            case LimbKind::FEELER:
                break;
        }
        part.limits.isOn = true;
        part.limits.axis = toCyclone(normalize(limb.joints[1] - limb.joints[0]));
        part.limits.lowest = -twist;
        part.limits.highest = twist;
        part.limits.swing = swing;
        CORE_ASSERT(swing > 0.0f && twist > 0.0f);
    }

    void Ragdoll::limitBend(Part& part, const LimbDesign& limb, std::size_t joint)
    {
        CORE_ASSERT(joint > 0 && joint < limb.joints.size());
        const Vector3 before = normalize(limb.joints[joint] - limb.joints[joint - 1]);
        part.limits.isOn = true;
        part.limits.axis = toCyclone(before);
        part.limits.lowest = -0.25f;
        part.limits.highest = 0.25f;
        part.limits.swing = limb.kind == LimbKind::LEG ? 0.8f : 0.5f;
        const bool isHinge = joint + 1 < limb.joints.size() && (limb.kind == LimbKind::LEG || limb.kind == LimbKind::ARM);
        if (!isHinge)
        {
            return;
        }
        const Vector3 after = normalize(limb.joints[joint + 1] - limb.joints[joint]);
        const Vector3 axis = cross(before, after);
        const float bent = std::atan2(length(axis), dot(before, after));
        const Vector3 aside = std::abs(before.x) < 0.9f ? Vector3{ 1.0f, 0.0f, 0.0f } : Vector3{ 0.0f, 0.0f, 1.0f };
        // Knees that are straight at rest bend the way LimbShape bends them
        part.limits.axis = toCyclone(bent > BARELY_BENT ? normalize(axis) : normalize(aside - before * dot(aside, before)));
        part.limits.lowest = -bent - BARELY_BENT;
        part.limits.highest = std::max(engine::toRadians(limb.mostBend) - bent, 0.2f);
        part.limits.swing = GIVE;
        CORE_ASSERT(part.limits.lowest < part.limits.highest);
    }

    Ragdoll::Shape Ragdoll::findShape(const LimbDesign& limb, std::size_t joint)
    {
        Shape shape{ limb.joints[joint], {}, limb.radii[joint], 1.0f };
        CORE_ASSERT(joint < limb.joints.size());
        CORE_ASSERT(shape.radius > 0.0f);
        if (joint + 1 < limb.joints.size())
        {
            shape.to = limb.joints[joint + 1];
            shape.radius = (limb.radii[joint] + limb.radii[joint + 1]) * 0.5f;
            return shape;
        }
        if (limb.kind != LimbKind::LEG)
        {
            shape.to = shape.from + Vector3{ 0.0f, 0.0f, shape.radius * 2.0f }; // A jaw
            return shape;
        }
        shape.radius = std::max(std::min(limb.foot.y, shape.from.y) * 0.45f, shape.radius * 0.5f);
        shape.from.y = std::min(shape.radius, shape.from.y);
        shape.to = shape.from + Vector3{ 0.0f, 0.0f, limb.foot.x * 0.6f };
        return shape;
    }

    void Ragdoll::addLimb(const LimbDesign& limb, int lastSpine)
    {
        CORE_ASSERT(limb.joints.size() >= 2);
        CORE_ASSERT(limb.joints.size() == limb.radii.size());
        int parent = std::min(limb.spinePoint, lastSpine);
        const int root = (int)mParts.size();
        for (std::size_t i = 0; i < limb.countBones(); i++)
        {
            Part& part = addPart(findShape(limb, i), parent);
            part.half = part.rest - limb.joints[i]; // A foot hangs from its ankle instead of one of its ends
            part.isLeg = limb.kind == LimbKind::LEG;
            part.root = root;
            if (i == 0)
            {
                limitHip(part, limb);
            }
            else
            {
                limitBend(part, limb, i);
            }
            parent = (int)mParts.size() - 1;
        }
    }

    void Ragdoll::weigh()
    {
        float all = 0.0f;
        for (const std::unique_ptr<Part>& pPart : mParts)
        {
            all += pPart->mass;
        }
        const float heavier = std::max(LEAST_MASS / all, 1.0f);
        mMass = 0.0f;
        for (const std::unique_ptr<Part>& pPart : mParts)
        {
            pPart->mass = std::max(pPart->mass, all * LIGHTEST) * heavier;
            mMass += pPart->mass;
            pPart->body.setMass(pPart->mass);
            pPart->body.setInertiaTensor(findInertia(pPart->half, pPart->radius, pPart->mass));
        }
        CORE_ASSERT(all > 0.0f);
        CORE_ASSERT(mMass >= all * 0.999f);
    }

    void Ragdoll::findStrains()
    {
        for (const std::unique_ptr<Part>& pPart : mParts)
        {
            pPart->strain = 0.0f;
            pPart->spin = 0.0f;
        }
        for (std::size_t i = 0; i < mParts.size(); i++)
        {
            // Every joint between it and the body carries it
            const Part& part = *mParts[i];
            int above = (int)i;
            for (std::size_t j = 0; j < mParts.size() && above >= 0; j++)
            {
                Part& joint = *mParts[(std::size_t)above];
                const float arm = distance(part.rest, joint.rest - joint.half) + part.radius;
                joint.strain += part.mass * mGravity * arm;
                joint.spin += part.mass * arm * arm;
                above = joint.parent;
            }
        }
        CORE_ASSERT(!mParts.empty());
        CORE_ASSERT(mParts.front()->strain > 0.0f);
    }

    bool Ragdoll::isJustAbove(int above, int part) const
    {
        CORE_ASSERT(above >= 0 && part >= 0);
        for (int i = 0; i <= NEAR_PARTS && part >= 0; i++)
        {
            if (part == above)
            {
                return true;
            }
            part = mParts[(std::size_t)part]->parent;
        }
        return false;
    }

    bool Ragdoll::canPartsTouch(int one, int other) const
    {
        const Part& a = *mParts[(std::size_t)one];
        const Part& b = *mParts[(std::size_t)other];
        CORE_ASSERT(one != other);
        if ((a.isSpine && b.isSpine) || isJustAbove(one, other) || isJustAbove(other, one))
        {
            return false;
        }
        // Not if they're in each other at rest, going by a few places along each
        constexpr int LOOKS = 5;
        float apart = 1.0e9f;
        for (int i = 0; i < LOOKS * LOOKS; i++)
        {
            const int alongB = i / LOOKS;
            const Vector3 from = a.rest + a.half * ((float)(i % LOOKS) * 0.5f - 1.0f);
            const Vector3 to = b.rest + b.half * ((float)alongB * 0.5f - 1.0f);
            apart = std::min(apart, distance(from, to));
        }
        CORE_ASSERT(std::isfinite(apart));
        return apart > (a.radius + b.radius) * 1.05f;
    }

    void Ragdoll::chooseTouching()
    {
        const int family = takeFamily();
        const int count = std::min((int)mParts.size(), MOST_PARTS);
        mTouching.assign(mParts.size(), 0);
        for (int i = 0; i < count; i++)
        {
            for (int j = i + 1; j < count; j++)
            {
                if (canPartsTouch(i, j))
                {
                    mTouching[(std::size_t)i] |= std::uint64_t{ 1 } << j;
                    mTouching[(std::size_t)j] |= std::uint64_t{ 1 } << i;
                }
            }
        }
        for (std::size_t i = 0; i < mParts.size(); i++)
        {
            for (const std::unique_ptr<cyclone::CapsuleCollider>& pSolid : mParts[i]->solids)
            {
                pSolid->family = family;
                pSolid->part = std::min((int)i, MOST_PARTS - 1);
            }
        }
        CORE_ASSERT(family > 0);
        CORE_ASSERT(count > 0);
    }

    void Ragdoll::setSolid(bool isSolid)
    {
        CORE_ASSERT(mTouching.size() == mParts.size());
        for (std::size_t i = 0; i < mParts.size(); i++)
        {
            for (const std::unique_ptr<cyclone::CapsuleCollider>& pSolid : mParts[i]->solids)
            {
                pSolid->touchesParts = isSolid ? mTouching[i] : 0;
            }
        }
    }

    Frame Ragdoll::findGoal(const Creature& creature, std::size_t part) const
    {
        const engine::BonePlace& place = creature.getPlaces()[part];
        const Frame& base = creature.getPlace();
        const Quaternion turn = engine::normalize(base.turn * place.turn);
        CORE_ASSERT(std::isfinite(dot(place.position, place.position)));
        return { base.toWorld(place.position) + rotate(mParts[part]->half, turn), turn };
    }

    void Ragdoll::joinUp(Part& part, cyclone::World& world)
    {
        CORE_ASSERT(part.parent >= 0 && part.parent < (int)mParts.size());
        Part& parent = *mParts[(std::size_t)part.parent];
        // Where the joint is in this pose, as a creature's hips shift about a little
        const Vector3 joint = part.to.position - rotate(part.half, part.to.turn);
        part.joint.set(&parent.body, parent.body.getPointInLocalSpace(toCyclone(joint)), &part.body, toCyclone(-part.half), 0);
        part.joint.limits = part.limits;
        part.joint.widenLimits();
        world.joints.push_back(&part.joint);
        CORE_ASSERT(part.joint.limits.isOn);
    }

    void Ragdoll::enter(cyclone::World& world, const Creature& creature, Vector3 velocity)
    {
        if (!CORE_ASSERT(mpWorld == nullptr) || !CORE_ASSERT(creature.getPlaces().size() == mParts.size()))
        {
            return;
        }
        mpWorld = &world;
        for (std::size_t i = 0; i < mParts.size(); i++)
        {
            Part& part = *mParts[i];
            part.to = findGoal(creature, i);
            part.from = part.to;
            part.before = part.to.position;
            part.body.setPosition(toCyclone(part.to.position));
            part.body.setOrientation(toCyclone(part.to.turn));
            part.body.setAwake();
            part.body.setLinearVelocity(toCyclone(velocity));
            part.body.setAngularVelocity(cyclone::Vector3());
            part.body.setLinearDamping(0.9f);
            part.body.setAngularDamping(0.4f);
            world.bodies.push_back(&part.body);
            for (const std::unique_ptr<cyclone::CapsuleCollider>& pSolid : part.solids)
            {
                pSolid->updateInternals();
                world.colliders.push_back(pSolid.get());
            }
            if (part.parent >= 0)
            {
                joinUp(part, world);
            }
        }
        setSolid(false);
        tense();
    }

    void Ragdoll::leave()
    {
        if (mpWorld == nullptr)
        {
            return;
        }
        for (const std::unique_ptr<Part>& pPart : mParts)
        {
            std::erase(mpWorld->bodies, &pPart->body);
            std::erase(mpWorld->joints, &pPart->joint);
            for (const std::unique_ptr<cyclone::CapsuleCollider>& pSolid : pPart->solids)
            {
                mpWorld->removeCollider(*pSolid);
            }
        }
        mpWorld = nullptr;
        CORE_ASSERT(!isIn());
    }

    void Ragdoll::follow(const Creature& creature, float dt, float bow)
    {
        CORE_ASSERT(dt >= 0.0f);
        if (!CORE_ASSERT(creature.getPlaces().size() == mParts.size()))
        {
            return;
        }
        mFrameSeconds = dt;
        for (std::size_t i = 0; i < mParts.size(); i++)
        {
            mParts[i]->from = mParts[i]->to;
            mParts[i]->to = findGoal(creature, i);
        }
        if (bow != 0.0f)
        {
            bowGoals(creature.getPlace(), bow);
        }
        for (const std::unique_ptr<Part>& pPart : mParts)
        {
            Part& part = *pPart;
            // Put somewhere else, rather than having gone there
            part.from = distance(part.from.position, part.to.position) > mHeight ? part.to : part.from;
        }
    }

    void Ragdoll::bowGoals(const Frame& base, float bow)
    {
        const Part& first = *mParts.front();
        const Vector3 hips = first.to.position - rotate(first.half, first.to.turn);
        const Quaternion turn = engine::fromAxisAngle(base.getLeft(), bow);
        CORE_ASSERT(first.isSpine);
        CORE_ASSERT(std::isfinite(bow));
        Vector3 moved{};
        for (std::size_t i = 0; i < mParts.size(); i++)
        {
            Part& part = *mParts[i];
            if (part.isSpine)
            {
                part.to = { hips + rotate(part.to.position - hips, turn), engine::normalize(turn * part.to.turn) };
            }
            else if (!part.isLeg)
            {
                if (part.root == (int)i)
                {
                    const Vector3 joint = part.to.position - rotate(part.half, part.to.turn);
                    moved = hips + rotate(joint - hips, turn) - joint;
                }
                part.to.position += moved;
            }
        }
    }

    void Ragdoll::tense()
    {
        for (const std::unique_ptr<Part>& pPart : mParts)
        {
            if (pPart->parent >= 0)
            {
                pPart->joint.muscle.wanted = pPart->joint.getTurn();
            }
        }
        CORE_ASSERT(isIn());
    }

    void Ragdoll::pull(Part& part, float rate, float through, float dt) const
    {
        CORE_ASSERT(rate > 0.0f);
        CORE_ASSERT(dt > 0.0f);
        const float share = dt / (1.0f + 2.0f * rate * dt + rate * rate * dt * dt);
        const float each = mFrameSeconds > 0.0f ? 1.0f / mFrameSeconds : 0.0f;
        const Vector3 speed = (part.to.position - part.from.position) * each;
        const Vector3 spin = findTurning(part.from.turn, part.to.turn) * each;
        const Vector3 off = engine::lerp(part.from.position, part.to.position, through) - toEngine(part.body.getPosition());
        const Vector3 turned = findTurning(toEngine(part.body.getOrientation()), slerp(part.from.turn, part.to.turn, through));
        const Vector3 now = toEngine(part.body.getLinearVelocity());
        const Vector3 spinning = toEngine(part.body.getAngularVelocity());
        part.body.setLinearVelocity(toCyclone(now + ((speed - now) * (2.0f * rate) + off * (rate * rate)) * share));
        part.body.setAngularVelocity(toCyclone(spinning + ((spin - spinning) * (2.0f * rate) + turned * (rate * rate)) * share));
    }

    void Ragdoll::hold(const Hold& hold, Vector3 up, float through, float dt)
    {
        CORE_ASSERT(isIn());
        CORE_ASSERT(through >= 0.0f && through <= 1.001f);
        for (const std::unique_ptr<Part>& pPart : mParts)
        {
            Part& part = *pPart;
            const float rate = (part.isLeg ? hold.legs : hold.body) / mBeat;
            part.body.setAcceleration(toCyclone(up * (-mGravity * (1.0f - hold.weight))));
            part.body.setCanSleep(rate <= 0.0f);
            if (rate > 0.0f)
            {
                pull(part, rate, through, dt);
            }
            cyclone::JointMuscle& muscle = part.joint.muscle;
            muscle.stiffness = part.strain * hold.tone / YIELD;
            muscle.damping = std::sqrt(muscle.stiffness * part.spin) + LOOSE * part.strain * mBeat;
            muscle.strength = part.strain * (hold.tone + LOOSE * 3.0f);
        }
    }

    void Ragdoll::finish(const FindGround& findGround)
    {
        CORE_ASSERT(findGround != nullptr);
        for (const std::unique_ptr<Part>& pPart : mParts)
        {
            Part& part = *pPart;
            const Vector3 now = toEngine(part.body.getPosition());
            const bool hasMoved = distance(now, part.before) > part.radius * 0.25f;
            const engine::RayHit hit = hasMoved ? findGround(part.before, now) : engine::RayHit{};
            if (hit.isHit)
            {
                const Vector3 speed = toEngine(part.body.getLinearVelocity());
                part.body.setPosition(toCyclone(hit.point + hit.normal * part.radius));
                part.body.setLinearVelocity(toCyclone(speed - hit.normal * std::min(dot(speed, hit.normal), 0.0f)));
            }
            part.before = toEngine(part.body.getPosition());
            CORE_ASSERT(std::isfinite(dot(part.before, part.before)));
        }
    }

    void Ragdoll::push(Vector3 place, Vector3 knock)
    {
        CORE_ASSERT(isIn());
        CORE_ASSERT(std::isfinite(dot(knock, knock)));
        Part* pNearest = mParts.front().get();
        float nearest = 1.0e9f;
        for (const std::unique_ptr<Part>& pPart : mParts)
        {
            const Vector3 middle = toEngine(pPart->body.getPosition());
            const Vector3 half = rotate(pPart->half, toEngine(pPart->body.getOrientation()));
            const float along = std::clamp(dot(place - middle, half) / std::max(dot(half, half), 1e-9f), -1.0f, 1.0f);
            const float far = distance(place, middle + half * along) - pPart->radius;
            pNearest = far < nearest ? pPart.get() : pNearest;
            nearest = std::min(nearest, far);
            // The rest takes some of it straight away, or a light part would be torn off
            pPart->body.setLinearVelocity(pPart->body.getLinearVelocity() + toCyclone(knock * (SHARED / mMass)));
        }
        Vector3 own = knock * ((1.0f - SHARED) / std::max(pNearest->mass, mMass * 0.1f));
        const float most = HARDEST * mHeight / mBeat;
        own = length(own) > most ? normalize(own) * most : own;
        const Vector3 arm = place - toEngine(pNearest->body.getPosition());
        const float size = std::max(length(pNearest->half) + pNearest->radius, 0.001f);
        pNearest->body.setLinearVelocity(pNearest->body.getLinearVelocity() + toCyclone(own));
        pNearest->body.setAngularVelocity(pNearest->body.getAngularVelocity() + toCyclone(cross(arm, own) / (size * size)));
    }

    void Ragdoll::show(Creature& creature) const
    {
        const Frame& base = creature.getPlace();
        const Quaternion back = inverse(base.turn);
        const std::span<engine::BonePlace> places = creature.changePlaces();
        if (!CORE_ASSERT(places.size() == mParts.size()) || !CORE_ASSERT(isIn()))
        {
            return;
        }
        for (std::size_t i = 0; i < mParts.size(); i++)
        {
            const Quaternion turn = toEngine(mParts[i]->body.getOrientation());
            places[i].position = base.toLocal(toEngine(mParts[i]->body.getPosition()) - rotate(mParts[i]->half, turn));
            places[i].turn = engine::normalize(back * turn);
        }
    }

    Vector3 Ragdoll::getMiddle() const
    {
        Vector3 sum{};
        for (const std::unique_ptr<Part>& pPart : mParts)
        {
            sum += toEngine(pPart->body.getPosition()) * pPart->mass;
        }
        CORE_ASSERT(mMass > 0.0f);
        return sum / mMass;
    }

    Vector3 Ragdoll::getVelocity() const
    {
        Vector3 sum{};
        for (const std::unique_ptr<Part>& pPart : mParts)
        {
            sum += toEngine(pPart->body.getLinearVelocity()) * pPart->mass;
        }
        CORE_ASSERT(mMass > 0.0f);
        return sum / mMass;
    }

    float Ragdoll::getFastest() const
    {
        float fastest = 0.0f;
        for (const std::unique_ptr<Part>& pPart : mParts)
        {
            const float speed = length(toEngine(pPart->body.getLinearVelocity()));
            fastest = pPart->mass > mMass * NOTABLE ? std::max(fastest, speed) : fastest;
        }
        CORE_ASSERT(std::isfinite(fastest));
        return fastest;
    }

    Quaternion Ragdoll::getTurn() const
    {
        std::size_t lengths = 0;
        for (const std::unique_ptr<Part>& pPart : mParts)
        {
            lengths += pPart->isSpine ? 1 : 0;
        }
        CORE_ASSERT(lengths > 0);
        return toEngine(mParts[lengths / 2]->body.getOrientation());
    }

    float Ragdoll::getApart() const
    {
        float sum = 0.0f;
        for (const std::unique_ptr<Part>& pPart : mParts)
        {
            sum += distance(toEngine(pPart->body.getPosition()), pPart->to.position) * pPart->mass;
        }
        CORE_ASSERT(mMass > 0.0f);
        return sum / mMass;
    }
}
