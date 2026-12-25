#include "objects/Body.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>
#include <vector>

#include <core/Assert.h>
#include <engine/Conversions.h>

#include "objects/UsualEvents.h"
#include "objects/World.h"

namespace objects
{
    using engine::Quaternion;
    using engine::toCyclone;
    using engine::toEngine;
    using engine::Vector3;

    namespace
    {
        constexpr int ROUND = 12; // Sides of a cylinder
        constexpr float THINNEST = 0.05f; // Half of it, in metres, as what falls would go through anything thinner in a step

        bool isSame(Vector3 a, Vector3 b)
        {
            return a.x == b.x && a.y == b.y && a.z == b.z;
        }

        bool isSame(Quaternion a, Quaternion b)
        {
            return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w;
        }

        // Upright, about its middle, with its corners as far out as it's wide
        std::unique_ptr<cyclone::ConvexCollider> makeCylinder(Vector3 half)
        {
            CORE_ASSERT(half.x > 0.0f && half.y > 0.0f && half.z > 0.0f);
            std::vector<cyclone::Vector3> corners;
            std::vector<std::vector<int>> faces(2);
            for (int i = 0; i < ROUND; i++)
            {
                const float angle = 2.0f * std::numbers::pi_v<float> * (float)i / (float)ROUND;
                const Vector3 rim = { std::cos(angle) * half.x, half.y, std::sin(angle) * half.z };
                corners.push_back(toCyclone(rim));
                corners.push_back(toCyclone(Vector3{ rim.x, -rim.y, rim.z }));
                faces[0].push_back(i * 2);
                faces[1].push_back(i * 2 + 1);
                const int next = (i + 1) % ROUND * 2;
                faces.push_back({ i * 2, next, next + 1, i * 2 + 1 });
            }
            std::unique_ptr<cyclone::ConvexCollider> pCylinder = std::make_unique<cyclone::ConvexCollider>();
            pCylinder->setShape(corners, faces);
            CORE_ASSERT(pCylinder->getVolume() > 0);
            return pCylinder;
        }
    }

    void Body::visit(Properties& values)
    {
        values("kind", kind, { .help = "What moves it: physics, nothing, or whatever else moves its object", .choices = { "moves", "still", "carried" } });
        values("form", form, { .help = "What shape it is to bump into", .choices = { "box", "ball", "capsule", "cylinder" } });
        values("fits", fits, { .help = "As large as what's seen of the object, rather than size" });
        values("size", size, { .help = "Of the form it has to bump into", .unit = "m", .isUsed = !fits });
        values("middle", middle, { .help = "Where the middle of that is", .unit = "m", .isUsed = !fits });
        values("mass", mass, { .help = "How heavy it is", .unit = "kg", .least = 0.001, .most = 1000000.0, .isUsed = kind == Kind::MOVES });
        values("drag", drag, { .help = "How much of its speed it loses each second", .least = 0.0, .most = 1.0, .isUsed = kind == Kind::MOVES });
        values("spinDrag", spinDrag, { .help = "The same for spinning, which also stops what rolls", .least = 0.0, .most = 1.0, .isUsed = kind == Kind::MOVES });
        values("trigger", isTrigger, { .help = "Solid to nothing, and tells what comes and goes instead" });
        values("echo", echo, { .help = "What it's made of to sounds, which bounce off it and are held back by it", .choices = { "none", "stone", "plaster", "wood", "metal", "glass", "cloth", "earth", "water" }, .isUsed = !isTrigger });
    }

    void Body::connect(Events& events)
    {
        events.tells<Entered>("When something comes into it, if it's a trigger");
        events.tells<Left>("When that goes out again");
        events.tells<Knocked>("When something solid runs into it, or it into that, unless it's still");
    }

    void Body::onStart()
    {
        CORE_ASSERT(mpCollider == nullptr);
        build();
        getWorld().addSolid(*this, mpCollider.get(), mpBody.get());
        putIn();
        setVelocity(std::exchange(mStartVelocity, {}));
        CORE_ASSERT(mpCollider != nullptr);
    }

    void Body::onStop()
    {
        CORE_ASSERT(mpCollider != nullptr);
        takeOut();
        getWorld().removeSolid(*this);
        mpCollider.reset();
        mpBody.reset();
        CORE_ASSERT(!mIsIn);
    }

    void Body::onChanged()
    {
        if (mpCollider == nullptr)
        {
            return;
        }
        mStartVelocity = getVelocity();
        onStop();
        onStart();
        CORE_ASSERT(mpCollider != nullptr);
    }

    void Body::onKeep(core::Snapshot& snapshot)
    {
        bool isIn = mIsIn;
        bool hasBody = mpBody != nullptr;
        cyclone::RigidBody body = hasBody ? *mpBody : cyclone::RigidBody();
        snapshot(isIn, hasBody);
        if (snapshot.isPuttingBack() && mpCollider != nullptr && isIn != mIsIn)
        {
            isIn ? putIn() : takeOut();
        }
        if (hasBody)
        {
            snapshot(body);
        }
        snapshot(mPosition, mTurn, mLastPosition, mNextPosition, mLastTurn, mNextTurn, mStartVelocity, mLastOwn, mNextOwn, mShown, mNextAngles);
        if (!snapshot.isPuttingBack() || mpCollider == nullptr)
        {
            return;
        }
        if (hasBody && CORE_ASSERT(mpBody != nullptr))
        {
            *mpBody = body;
        }
        placeStill();
        moveEcho();
        CORE_ASSERT(mIsIn == isIn);
    }

    void Body::build()
    {
        const GameObject& object = getObject();
        const Vector3 scale = object.getWorldScale();
        engine::Box box = { middle - size * 0.5f, middle + size * 0.5f };
        engine::Box seen;
        if (fits && object.findBox(seen))
        {
            box = seen;
        }
        Vector3 half = multiply(box.highest - box.lowest, scale) * 0.5f;
        mOffset = multiply(box.lowest + box.highest, scale) * 0.5f;
        half = { std::abs(half.x), std::abs(half.y), std::abs(half.z) };
        mOffset.y -= std::max(0.0f, THINNEST - half.y); // So the top of a flat floor stays where it's seen
        half = { std::max(half.x, THINNEST), std::max(half.y, THINNEST), std::max(half.z, THINNEST) };
        mHalf = half;
        mPosition = object.getWorldPosition();
        mTurn = object.getWorldTurn();
        makeCollider(half);
        CORE_ASSERT(mpCollider != nullptr);
        CORE_ASSERT((mpBody == nullptr) == (kind == Kind::STILL));
    }

    void Body::makeCollider(Vector3 half)
    {
        const float across = std::max(half.x, half.z);
        CORE_ASSERT(half.x > 0.0f && half.y > 0.0f && half.z > 0.0f);
        cyclone::Matrix3 inertia;
        inertia.setBlockInertiaTensor(toCyclone(half), (cyclone::real)mass);
        if (form == Form::BALL)
        {
            const float radius = std::max(across, half.y);
            const cyclone::real spin = (cyclone::real)(0.4f * mass * radius * radius);
            inertia.setDiagonal(spin, spin, spin);
            mpCollider = std::make_unique<cyclone::SphereCollider>((cyclone::real)radius);
        }
        else if (form == Form::CAPSULE)
        {
            std::unique_ptr<cyclone::CapsuleCollider> pCapsule = std::make_unique<cyclone::CapsuleCollider>((cyclone::real)across, (cyclone::real)std::max(0.0f, half.y - across));
            inertia = pCapsule->computeInertiaTensor((cyclone::real)mass);
            mpCollider = std::move(pCapsule);
        }
        else if (form == Form::CYLINDER)
        {
            std::unique_ptr<cyclone::ConvexCollider> pCylinder = makeCylinder(half);
            inertia = pCylinder->computeInertiaTensor((cyclone::real)mass);
            mpCollider = std::move(pCylinder);
        }
        else
        {
            mpCollider = std::make_unique<cyclone::BoxCollider>(toCyclone(half));
        }
        mpCollider->isTrigger = isTrigger;
        mpBody.reset();
        if (kind == Kind::STILL)
        {
            return;
        }
        mpBody = std::make_unique<cyclone::RigidBody>();
        mpBody->setMass(kind == Kind::MOVES ? (cyclone::real)mass : 0);
        if (kind == Kind::MOVES)
        {
            mpBody->setInertiaTensor(inertia);
            mpBody->setLinearDamping((cyclone::real)(1.0f - drag));
            mpBody->setAngularDamping((cyclone::real)(1.0f - spinDrag));
        }
        else
        {
            mpBody->setAcceleration({ 0, 0, 0 });
            mpBody->setLinearDamping(1);
            mpBody->setAngularDamping(1);
            mpBody->setCanSleep(false);
        }
        mpCollider->pBody = mpBody.get();
        CORE_ASSERT(mpBody->hasFiniteMass() == (kind == Kind::MOVES));
    }

    Vector3 Body::findMiddle() const
    {
        return mPosition + rotate(mOffset, mTurn);
    }

    void Body::putIn()
    {
        CORE_ASSERT(!mIsIn);
        cyclone::World& physics = getWorld().getPhysics();
        if (mpBody != nullptr)
        {
            mpBody->setPosition(toCyclone(findMiddle()));
            mpBody->setOrientation(toCyclone(mTurn));
            physics.bodies.push_back(mpBody.get());
        }
        mNextPosition = findMiddle();
        mNextTurn = mTurn;
        mLastPosition = mNextPosition;
        mLastTurn = mNextTurn;
        mNextOwn = { getObject().getPosition(), getObject().getTurn() };
        mNextAngles = getObject().getAngles();
        mLastOwn = mNextOwn;
        mShown = mNextOwn;
        placeStill();
        physics.colliders.push_back(mpCollider.get());
        mIsIn = true;
        addEcho();
        CORE_ASSERT(!physics.colliders.empty());
    }

    void Body::takeOut()
    {
        if (!mIsIn)
        {
            return;
        }
        CORE_ASSERT(mpCollider != nullptr);
        getWorld().tellGone(*mpCollider);
        cyclone::World& physics = getWorld().getPhysics();
        physics.removeCollider(*mpCollider);
        std::erase(physics.bodies, mpBody.get());
        removeEcho();
        mIsIn = false;
        wakeAll();
        CORE_ASSERT(std::find(physics.colliders.begin(), physics.colliders.end(), mpCollider.get()) == physics.colliders.end());
    }

    // What had come to rest on this would otherwise stay in the air
    void Body::wakeAll()
    {
        if (isTrigger)
        {
            return; // Nothing rests on those
        }
        for (cyclone::RigidBody* pBody : getWorld().getPhysics().bodies)
        {
            CORE_ASSERT(pBody != nullptr);
            pBody->setAwake();
        }
    }

    void Body::placeStill()
    {
        CORE_ASSERT(mpCollider != nullptr);
        if (mpBody == nullptr)
        {
            mpCollider->offset = toCyclone(engine::makeRotation(mTurn) * engine::makeTranslation(findMiddle()));
        }
        mpCollider->updateInternals();
    }

    void Body::goBack()
    {
        if (!mIsIn || kind == Kind::STILL)
        {
            return;
        }
        if (kind == Kind::MOVES)
        {
            show(1.0f);
            return;
        }
        GameObject& object = getObject();
        if (isSame(object.getPosition(), mShown.position) && isSame(object.getTurn(), mShown.turn))
        {
            object.setPosition(mNextOwn.position);
            object.setAngles(mNextAngles); // As they were given, for a script that adds to them
            mShown = { object.getPosition(), object.getTurn() };
        }
        CORE_ASSERT(std::isfinite(mShown.position.x + mShown.position.y + mShown.position.z));
    }

    void Body::beforeStep(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        const bool isWanted = isInUse();
        if (isWanted != mIsIn)
        {
            mPosition = getObject().getWorldPosition();
            mTurn = getObject().getWorldTurn();
            isWanted ? putIn() : takeOut();
        }
        const Vector3 position = getObject().getWorldPosition();
        const Quaternion turn = getObject().getWorldTurn();
        const bool hasMoved = !isSame(position, mPosition) || !isSame(turn, mTurn);
        if (mIsIn && kind == Kind::CARRIED)
        {
            mLastOwn = mNextOwn;
            mNextOwn = { getObject().getPosition(), getObject().getTurn() };
            mNextAngles = getObject().getAngles();
            mShown = mNextOwn;
        }
        if (!mIsIn || (!hasMoved && kind != Kind::CARRIED))
        {
            return;
        }
        mPosition = position;
        mTurn = turn;
        if (mpBody == nullptr)
        {
            placeStill();
            moveEcho();
            wakeAll();
        }
        else if (!mpBody->hasFiniteMass())
        {
            carry(dt);
        }
        else // Something else put its object there, so it goes along at once
        {
            mpBody->setPosition(toCyclone(findMiddle()));
            mpBody->setOrientation(toCyclone(turn));
            mpBody->setAwake();
            mNextPosition = findMiddle();
            mNextTurn = turn;
        }
        CORE_ASSERT(std::isfinite(mPosition.x + mPosition.y + mPosition.z));
    }

    // The physics doesn't move it, but looks at its speed to take along what's on it
    void Body::carry(float dt)
    {
        const Vector3 wanted = findMiddle();
        CORE_ASSERT(mpBody != nullptr);
        const Vector3 travel = wanted - toEngine(mpBody->getPosition());
        Quaternion change = normalize(mTurn * inverse(toEngine(mpBody->getOrientation())));
        if (change.w < 0.0f)
        {
            change = { -change.x, -change.y, -change.z, -change.w }; // The short way round
        }
        const Vector3 axis = { change.x, change.y, change.z };
        const float sine = length(axis);
        const Vector3 spin = sine > 0.0f ? axis * (2.0f * std::atan2(sine, change.w) / (sine * dt)) : Vector3{};
        mpBody->setLinearVelocity(toCyclone(travel / dt));
        mpBody->setAngularVelocity(toCyclone(spin));
        mpBody->setPosition(toCyclone(wanted));
        mpBody->setOrientation(toCyclone(mTurn));
        mpCollider->updateInternals();
        moveEcho();
        CORE_ASSERT(std::isfinite(sine));
    }

    void Body::afterStep()
    {
        if (!mIsIn || kind != Kind::MOVES || mpBody == nullptr)
        {
            return;
        }
        mLastPosition = mNextPosition;
        mLastTurn = mNextTurn;
        mNextPosition = toEngine(mpBody->getPosition());
        mNextTurn = toEngine(mpBody->getOrientation());
        CORE_ASSERT(std::isfinite(mNextPosition.x + mNextPosition.y + mNextPosition.z));
        show(1.0f); // So that others find it where it is while they step
        moveEcho();
    }

    // By where it is inside another, as that's being moved along as well
    void Body::showCarried(float alpha)
    {
        GameObject& object = getObject();
        const bool isMoving = !isSame(mLastOwn.position, mNextOwn.position) || !isSame(mLastOwn.turn, mNextOwn.turn);
        if (!isMoving || !isSame(object.getPosition(), mShown.position) || !isSame(object.getTurn(), mShown.turn))
        {
            return; // Or it was moved by something else, which the next step sees to
        }
        CORE_ASSERT(mpBody != nullptr);
        object.setPosition(lerp(mLastOwn.position, mNextOwn.position, alpha));
        object.setTurn(slerp(mLastOwn.turn, mNextOwn.turn, alpha));
        mShown = { object.getPosition(), object.getTurn() };
        CORE_ASSERT(std::isfinite(mShown.position.x + mShown.position.y + mShown.position.z));
    }

    void Body::show(float alpha)
    {
        CORE_ASSERT(alpha >= 0.0f && alpha <= 1.0f);
        if (mIsIn && kind == Kind::CARRIED)
        {
            showCarried(alpha);
            return;
        }
        GameObject& object = getObject();
        if (!mIsIn || kind != Kind::MOVES || mpBody == nullptr || !isSame(object.getWorldPosition(), mPosition) || !isSame(object.getWorldTurn(), mTurn))
        {
            return; // Or it was moved by something else, which the next step sees to
        }
        const Quaternion turn = slerp(mLastTurn, mNextTurn, alpha);
        object.setWorldPlace(lerp(mLastPosition, mNextPosition, alpha) - rotate(mOffset, turn), turn);
        mPosition = object.getWorldPosition();
        mTurn = object.getWorldTurn();
        CORE_ASSERT(std::isfinite(mPosition.x + mPosition.y + mPosition.z));
    }

    Vector3 Body::getVelocity() const
    {
        return mpBody != nullptr ? toEngine(mpBody->getLinearVelocity()) : Vector3{};
    }

    void Body::setVelocity(Vector3 velocity)
    {
        if (mpCollider == nullptr)
        {
            mStartVelocity = velocity;
        }
        if (mpBody != nullptr && mpBody->hasFiniteMass())
        {
            mpBody->setLinearVelocity(toCyclone(velocity));
            mpBody->setAwake();
        }
    }

    void Body::push(Vector3 force)
    {
        if (mpBody != nullptr && mpBody->hasFiniteMass())
        {
            mpBody->addForce(toCyclone(force));
            mpBody->setAwake();
        }
    }
}
