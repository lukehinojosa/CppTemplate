#include "engine/Level.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <limits>

#include <raylib.h>

#include "GltfFile.h"
#include "LevelReader.h"
#include "core/Assert.h"
#include "core/Snapshot.h"
#include "engine/Blockers.h"
#include "engine/Conversions.h"
#include "engine/FileChoices.h"
#include "engine/Frustum.h"
#include "engine/Model.h"

namespace engine
{
    namespace
    {
        constexpr float LEAST_BLOCKER = 1.0f; // Metres across the middle; anything smaller hides too little to be worth it

        // The turn in a place without any scale
        Quaternion readTurn(const Matrix& place)
        {
            const Vector3 up = { place.m4, place.m5, place.m6 };
            const Vector3 right = { place.m0, place.m1, place.m2 };
            CORE_ASSERT(std::abs(dot(up, right)) < 0.01f);
            // Upright first, then round until its right is right
            const Quaternion lean = fromTo({ 0.0f, 1.0f, 0.0f }, up);
            const Vector3 leant = rotate({ 1.0f, 0.0f, 0.0f }, lean);
            const float angle = std::atan2(dot(cross(leant, right), up), dot(leant, right));
            CORE_ASSERT(std::isfinite(angle));
            return normalize(lean * fromAxisAngle(up, angle));
        }

        float readNumber(const std::string& text, float fallback)
        {
            char* pEnd = nullptr;
            const float number = std::strtof(text.c_str(), &pEnd);
            return pEnd != text.c_str() && std::isfinite(number) ? number : fallback;
        }

        void setInertia(cyclone::RigidBody& body, const cyclone::Collider* pCollider, Vector3 size)
        {
            const cyclone::real mass = body.getMass();
            CORE_ASSERT(body.hasFiniteMass());
            cyclone::Matrix3 tensor;
            if (pCollider != nullptr && pCollider->type == cyclone::ColliderType::Convex)
            {
                tensor = static_cast<const cyclone::ConvexCollider*>(pCollider)->computeInertiaTensor(mass);
            }
            else if (pCollider != nullptr && pCollider->type == cyclone::ColliderType::Sphere)
            {
                const cyclone::real radius = static_cast<const cyclone::SphereCollider*>(pCollider)->radius;
                const cyclone::real inertia = (cyclone::real)0.4 * mass * radius * radius;
                CORE_ASSERT(inertia > 0);
                tensor.setDiagonal(inertia, inertia, inertia);
            }
            else
            {
                tensor.setBlockInertiaTensor(toCyclone(size * 0.5f), mass);
            }
            body.setInertiaTensor(tensor);
        }
    }

    const std::string* LevelObject::find(const std::string& property) const
    {
        const auto it = std::find_if(properties.begin(), properties.end(), [&property](const Property& each) { return each.name == property; });
        return it != properties.end() ? &it->text : nullptr;
    }

    float LevelObject::getNumber(const std::string& property, float fallback) const
    {
        const std::string* pText = find(property);
        return pText != nullptr ? readNumber(*pText, fallback) : fallback;
    }

    std::string LevelObject::getText(const std::string& property, const std::string& fallback) const
    {
        const std::string* pText = find(property);
        return pText != nullptr ? *pText : fallback;
    }

    bool LevelObject::getFlag(const std::string& property, bool fallback) const
    {
        const std::string* pText = find(property);
        return pText != nullptr ? *pText == "true" || readNumber(*pText, 0.0f) != 0.0f : fallback;
    }

    Vector3 LevelObject::getVector(const std::string& property, Vector3 fallback) const
    {
        const std::string* pText = find(property);
        if (pText == nullptr || pText->empty() || pText->front() != '[')
        {
            return fallback;
        }
        std::array<float, 3> numbers{};
        const char* pAt = pText->c_str() + 1;
        for (float& number : numbers)
        {
            char* pEnd = nullptr;
            number = std::strtof(pAt, &pEnd);
            if (pEnd == pAt)
            {
                return fallback;
            }
            pAt = *pEnd == ',' ? pEnd + 1 : pEnd;
        }
        CORE_ASSERT(std::isfinite(numbers[0] + numbers[1] + numbers[2]));
        CORE_ASSERT(pAt <= pText->c_str() + pText->size());
        return { numbers[0], numbers[2], -numbers[1] };
    }

    Level::Level() = default;
    Level::~Level() = default;

    void Level::unload()
    {
        mObjects.clear();
        mParts.clear();
        mSeen.clear();
        mLights.clear();
        mRooms.clear();
        mHasSun = false;
        mSolids.clear();
        mpSpace = nullptr;
        mScenery.setTriangles({}, {});
        mBox = {};
        mpModel.reset();
        mBakedLight.unload();
        mFiles.clear();
    }

    bool Level::load(const std::string& path)
    {
        if (!read(path))
        {
            return false;
        }
        // Bounded: each of these is another piece of the model
        while (!finish())
        {
        }
        return mpModel != nullptr || !IsWindowReady() || mParts.empty();
    }

    bool Level::read(const std::string& path)
    {
        unload();
        const std::string readable = FileChoices::findReadable(path);
        const GltfFile file(readable);
        if (!file.isLoaded() || file.get().nodes_count == 0)
        {
            return false;
        }
        mFiles.add(path);
        for (const SurfaceChoices& surface : FileChoices::read(path).surfaces)
        {
            if (!surface.picture.value_or(std::string()).empty())
            {
                mFiles.add(*surface.picture);
            }
        }
        Reader(*this, file.get()).read();
        placeBodies();
        measure();
        if (!mBakedLight.read(path))
        {
            TraceLog(LOG_INFO, "LEVEL: %s has no baked light", path.c_str());
        }
        if (IsWindowReady() && !mParts.empty())
        {
            mpModel = std::make_unique<Model>();
            mSeen.reserve(mParts.size());
            FileChoices choices = FileChoices::read(path);
            choices.scale = 1.0f; // A level is always as large as it was made
            const bool isRead = mpModel->read(path, choices);
            if (isRead)
            {
                mpModel->ignoreEdits();
            }
            return isRead;
        }
        return true;
    }

    bool Level::finish()
    {
        if (!mBakedLight.finish() || (mpModel != nullptr && !mpModel->finish()))
        {
            return false;
        }
        if (mpModel != nullptr && !CORE_ASSERT(mpModel->getPartCount() == mParts.size()))
        {
            mpModel.reset();
        }
        return true;
    }

    Quaternion Level::getStartTurn(const LevelObject& object)
    {
        return readTurn(object.start);
    }

    void Level::placeBodies()
    {
        for (LevelObject& object : mObjects)
        {
            if (object.pBody == nullptr)
            {
                continue;
            }
            object.nextTurn = getStartTurn(object);
            object.lastTurn = object.nextTurn;
            object.nextPosition = transform(object.middle, object.start);
            object.lastPosition = object.nextPosition;
            object.pBody->setPosition(toCyclone(object.nextPosition));
            object.pBody->setOrientation(toCyclone(object.nextTurn));
            CORE_ASSERT(object.owner < 0);
            if (object.pBody->hasFiniteMass())
            {
                setInertia(*object.pBody, object.pCollider.get(), object.box.highest - object.box.lowest);
            }
        }
    }

    void Level::measure()
    {
        for (std::size_t i = 0; i < mParts.size(); i++)
        {
            const Part& part = mParts[i];
            CORE_ASSERT(part.radius >= 0.0f);
            const Vector3 middle = transform(part.middle, mObjects[(std::size_t)part.object].start);
            const Vector3 low = middle - Vector3{ part.radius, part.radius, part.radius };
            const Vector3 high = middle + Vector3{ part.radius, part.radius, part.radius };
            if (i == 0)
            {
                mBox = { low, high };
                continue;
            }
            mBox.lowest = { std::min(low.x, mBox.lowest.x), std::min(low.y, mBox.lowest.y), std::min(low.z, mBox.lowest.z) };
            mBox.highest = { std::max(high.x, mBox.highest.x), std::max(high.y, mBox.highest.y), std::max(high.z, mBox.highest.z) };
        }
        CORE_ASSERT(mBox.lowest.x <= mBox.highest.x);
    }

    void Level::addTo(cyclone::World& world)
    {
        CORE_ASSERT(std::find(world.colliders.begin(), world.colliders.end(), &mScenery) == world.colliders.end());
        if (!mScenery.getTriangles().empty())
        {
            world.colliders.push_back(&mScenery);
        }
        for (const LevelObject& object : mObjects)
        {
            if (object.pBody != nullptr)
            {
                world.bodies.push_back(object.pBody.get());
            }
            if (object.pCollider != nullptr)
            {
                CORE_ASSERT(object.isTrigger == object.pCollider->isTrigger);
                world.colliders.push_back(object.pCollider.get());
            }
        }
        world.updateColliders();
    }

    void Level::addTo(Blockers& blockers) const
    {
        if (!CORE_ASSERT(mpModel != nullptr) || !CORE_ASSERT(mpModel->getPartCount() == mParts.size()))
        {
            return;
        }
        std::vector<Vector3> corners;
        for (std::size_t i = 0; i < mParts.size(); i++)
        {
            const LevelObject& object = mObjects[(std::size_t)mParts[i].object];
            const bool isPlain = object.kind.empty() && object.pBody == nullptr && object.pCollider == nullptr && object.owner < 0;
            const bool isThere = !object.isHidden && !object.hasLeft && !object.isTrigger;
            if (isPlain && isThere && mParts[i].radius >= LEAST_BLOCKER && mpModel->isSolid(i))
            {
                mpModel->getCorners(i, corners);
                blockers.addTriangles(corners);
            }
        }
    }

    void Level::removeFrom(cyclone::World& world)
    {
        world.removeCollider(mScenery);
        for (const LevelObject& object : mObjects)
        {
            if (object.pCollider != nullptr)
            {
                world.removeCollider(*object.pCollider);
            }
            if (object.pBody != nullptr)
            {
                std::erase(world.bodies, object.pBody.get());
            }
        }
        CORE_ASSERT(std::find(world.colliders.begin(), world.colliders.end(), &mScenery) == world.colliders.end());
    }

    void Level::carry(LevelObject& object, Vector3 position, Quaternion turn, float fixedDt)
    {
        if (!CORE_ASSERT(object.pBody != nullptr && !object.pBody->hasFiniteMass()) || !CORE_ASSERT(fixedDt > 0.0f))
        {
            return;
        }
        const Vector3 wanted = position + rotate(object.middle, turn);
        const Vector3 travel = wanted - toEngine(object.pBody->getPosition());
        Quaternion change = normalize(inverse(toEngine(object.pBody->getOrientation())) * turn);
        if (change.w < 0.0f)
        {
            change = { -change.x, -change.y, -change.z, -change.w }; // The short way round
        }
        const Vector3 axis = { change.x, change.y, change.z };
        const float size = length(axis);
        const Vector3 spin = size > 0.0f ? axis * (2.0f * std::atan2(size, change.w) / (size * fixedDt)) : Vector3{};
        // The world only moves what has a mass, and looks at the speed of the rest to take along what's on them
        object.pBody->setLinearVelocity(toCyclone(travel / fixedDt));
        object.pBody->setAngularVelocity(toCyclone(spin));
        object.pBody->setPosition(toCyclone(wanted));
        object.pBody->setOrientation(toCyclone(turn));
        object.isCarried = true;
        for (const LevelObject& each : mObjects)
        {
            if (each.pCollider != nullptr && each.pCollider->pBody == object.pBody.get())
            {
                each.pCollider->updateInternals();
            }
        }
    }

    void Level::afterStep()
    {
        for (LevelObject& object : mObjects)
        {
            if (object.pBody == nullptr)
            {
                continue;
            }
            object.lastPosition = object.nextPosition;
            object.lastTurn = object.nextTurn;
            object.nextPosition = toEngine(object.pBody->getPosition());
            object.nextTurn = toEngine(object.pBody->getOrientation());
            CORE_ASSERT(std::isfinite(object.nextPosition.x + object.nextPosition.y + object.nextPosition.z));
            if (!object.pBody->hasFiniteMass() && !object.isCarried)
            {
                object.pBody->setLinearVelocity(cyclone::Vector3(0, 0, 0));
                object.pBody->setAngularVelocity(cyclone::Vector3(0, 0, 0));
            }
            object.isCarried = false;
        }
    }

    void Level::keep(core::Snapshot& snapshot)
    {
        std::size_t count = mObjects.size();
        snapshot(count);
        if (count != mObjects.size()) // Its file has been read again since
        {
            CORE_ASSERT(snapshot.isPuttingBack());
            return;
        }
        for (LevelObject& object : mObjects)
        {
            snapshot(object.isHidden, object.place);
            if (object.pBody != nullptr)
            {
                snapshot(*object.pBody, object.lastPosition, object.nextPosition, object.lastTurn, object.nextTurn, object.isCarried);
            }
        }
    }

    void Level::update(float alpha)
    {
        if (!CORE_ASSERT(alpha >= 0.0f && alpha <= 1.0f))
        {
            return;
        }
        for (LevelObject& object : mObjects)
        {
            if (object.pBody != nullptr)
            {
                // What stays still does so exactly, as Lighting::renderPaths() starts again at the slightest change
                const Quaternion& last = object.lastTurn;
                const Quaternion& next = object.nextTurn;
                const bool isTurning = last.x != next.x || last.y != next.y || last.z != next.z || last.w != next.w;
                const Quaternion turn = isTurning ? slerp(last, next, alpha) : next;
                const Vector3 position = lerp(object.lastPosition, object.nextPosition, alpha) - rotate(object.middle, turn);
                object.setPlace(makeRotation(turn) * makeTranslation(position));
            }
        }
        for (LevelObject& object : mObjects)
        {
            if (object.owner >= 0)
            {
                CORE_ASSERT(mObjects[(std::size_t)object.owner].pBody != nullptr);
                object.setPlace(object.toOwner * mObjects[(std::size_t)object.owner].place);
            }
        }
        moveSounds();
    }

    void Level::sortSeen(const Lighting& lighting, const Frustum* pSeen) const
    {
        CORE_ASSERT(mSeen.capacity() >= mParts.size());
        mSeen.clear();
        for (std::size_t i = 0; i < mParts.size(); i++)
        {
            const Part& part = mParts[i];
            const LevelObject& object = mObjects[(std::size_t)part.object];
            const Vector3 middle = transform(part.middle, object.place);
            const bool isLeftOut = object.isHidden || (object.isUnreflected && lighting.isReflecting()) || lighting.isLostInFog(middle, part.radius);
            if (isLeftOut || (pSeen != nullptr && !pSeen->canSee(middle, part.radius)))
            {
                continue;
            }
            if (lighting.isHidden(object.box, object.place))
            {
                continue;
            }
            // Large things such as the ground are mostly behind others. What has holes can't hide anything early, so it's last.
            const float furthest = distance(middle, lighting.getEye()) + part.radius;
            mSeen.push_back({ mpModel->hasHoles(i) ? std::numeric_limits<float>::max() : furthest, i });
        }
        if (!lighting.isCasting())
        {
            std::sort(mSeen.begin(), mSeen.end(), [](const Seen& a, const Seen& b) { return a.order != b.order ? a.order < b.order : a.part < b.part; });
        }
        CORE_ASSERT(mSeen.size() <= mParts.size());
    }

    void Level::draw(const Lighting& lighting, const Frustum* pSeen) const
    {
        if (mpModel == nullptr)
        {
            return;
        }
        CORE_ASSERT(mpModel->getPartCount() == mParts.size());
        const Shader& shader = lighting.getShader();
        sortSeen(lighting, pSeen);
        bool isElsewhere = false; // Whether the light is still that of the last thing's place
        for (const Seen& seen : mSeen)
        {
            const Part& part = mParts[seen.part];
            const LevelObject& object = mObjects[(std::size_t)part.object];
            const bool isBaked = part.hasBakedPlaces && !object.hasLeft && lighting.pBakedLight == &mBakedLight && mBakedLight.isLoaded();
            if (!isBaked)
            {
                lighting.lightFor(shader, transform(part.middle, object.place));
            }
            else if (isElsewhere)
            {
                lighting.lightForRest(shader);
            }
            isElsewhere = !isBaked;
            // Left exactly as it was made where it can be, so no gaps show between neighbours
            mpModel->drawPart(seen.part, object.hasLeft ? object.toOwn * object.place : makeIdentity(), shader, WHITE, { isBaked, object.isLamp });
        }
        lighting.lightForRest(shader);
    }

    void Level::setUpLights(Lighting& lighting) const
    {
        lighting.lights.clear();
        lighting.pBakedLight = nullptr;
        addLights(lighting);
        CORE_ASSERT(lighting.lights.size() == mLights.size());
    }

    void Level::addLights(Lighting& lighting) const
    {
        const std::size_t before = lighting.lights.size();
        if (mHasSun)
        {
            lighting.sun = mSun;
        }
        lighting.lights.insert(lighting.lights.end(), mLights.begin(), mLights.end());
        lighting.pBakedLight = mBakedLight.isLoaded() ? &mBakedLight : lighting.pBakedLight;
        CORE_ASSERT(lighting.lights.size() == before + mLights.size());
    }

    RayHit Level::cast(const Ray& ray) const
    {
        CORE_ASSERT(mpModel == nullptr || mpModel->getPartCount() == mParts.size());
        return mpModel != nullptr && mpModel->isLoaded() ? mpModel->cast(ray, makeIdentity()) : RayHit{};
    }

    LevelObject* Level::find(const std::string& name)
    {
        const auto it = std::find_if(mObjects.begin(), mObjects.end(), [&name](const LevelObject& object) { return object.name == name; });
        return it != mObjects.end() ? &*it : nullptr;
    }

    std::vector<LevelObject*> Level::findKind(const std::string& kind)
    {
        std::vector<LevelObject*> found;
        for (LevelObject& object : mObjects)
        {
            if (object.kind == kind)
            {
                found.push_back(&object);
            }
        }
        return found;
    }

    LevelObject* Level::findOwner(const cyclone::Collider& collider)
    {
        const bool isInRange = collider.id >= 0 && (std::size_t)collider.id < mObjects.size();
        if (!isInRange || mObjects[(std::size_t)collider.id].pCollider.get() != &collider)
        {
            return nullptr;
        }
        return &mObjects[(std::size_t)collider.id];
    }
}
