#include "objects/People.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <core/Assert.h>
#include <engine/SceneManager.h>

#include "objects/Body.h"
#include "objects/Canvas.h"
#include "objects/Character.h"
#include "objects/Checkpoint.h"
#include "objects/Effect.h"
#include "objects/Link.h"
#include "objects/Model.h"
#include "objects/Patrol.h"
#include "objects/Shape.h"
#include "objects/Sound.h"
#include "objects/Sprite.h"
#include "objects/Talker.h"
#include "objects/Walker.h"
#include "objects/World.h"

namespace objects
{
    using engine::Box;
    using engine::Vector3;

    namespace
    {
        constexpr float SCENE_FADE = 0.4f; // Seconds

        Box findBoxAround(const Box& box, const engine::Matrix& place)
        {
            Box around;
            for (int i = 0; i < 8; i++)
            {
                const Vector3 corner = engine::transform({ (i & 1) != 0 ? box.highest.x : box.lowest.x, (i & 2) != 0 ? box.highest.y : box.lowest.y, (i & 4) != 0 ? box.highest.z : box.lowest.z }, place);
                around = i > 0 ? around : Box{ corner, corner };
                around.lowest = { std::min(around.lowest.x, corner.x), std::min(around.lowest.y, corner.y), std::min(around.lowest.z, corner.z) };
                around.highest = { std::max(around.highest.x, corner.x), std::max(around.highest.y, corner.y), std::max(around.highest.z, corner.z) };
            }
            CORE_ASSERT(around.lowest.x <= around.highest.x);
            return around;
        }

        [[nodiscard]] bool isLook(const Component& component)
        {
            const std::string_view type = component.getType();
            CORE_ASSERT(!type.empty());
            return type == Model::TYPE || type == Sprite::TYPE || type == Shape::TYPE;
        }

        SeenFrom findSeenFrom(const GameObject& person)
        {
            const Character* pCharacter = person.get<Character>();
            CORE_ASSERT(!person.getId().isNone());
            return pCharacter != nullptr ? pCharacter->seenFrom : SeenFrom::ANYWHERE;
        }
    }

    bool isPlayer(const GameObject& object)
    {
        const Walker* pWalker = object.get<Walker>();
        CORE_ASSERT(!object.getId().isNone());
        if (object.get<Character>() == nullptr)
        {
            return false;
        }
        return pWalker != nullptr ? pWalker->isListening : object.get<Patrol>() == nullptr && object.get<Talker>() == nullptr;
    }

    void startAgain(const World& world)
    {
        engine::SceneManager* pScenes = world.getServices().pScenes;
        const engine::Scene* pScene = pScenes != nullptr ? pScenes->getCurrent() : nullptr;
        CORE_ASSERT(world.isPlaying());
        if (pScene != nullptr && !pScenes->isTransitioning())
        {
            pScenes->switchTo(pScene->getName(), engine::SceneTransition::fade(SCENE_FADE));
        }
    }

    void sendBack(GameObject& person)
    {
        const World& world = person.getWorld();
        CORE_ASSERT(world.isPlaying());
        const Checkpoint* pLast = Checkpoint::findLast(world);
        if (Walker* pWalker = person.get<Walker>())
        {
            pWalker->startOver();
        }
        else if (pLast != nullptr)
        {
            person.setWorldPosition(pLast->findPlace(person));
            Character* pCharacter = person.get<Character>();
            pCharacter != nullptr ? pCharacter->launch(-pCharacter->getVelocity()) : void();
        }
        else
        {
            startAgain(world);
        }
        CORE_ASSERT(std::isfinite(person.getWorldPosition().x));
    }

    Box findSpace(const GameObject& person)
    {
        const Character* pCharacter = person.get<Character>();
        const Vector3 feet = person.getWorldPosition();
        CORE_ASSERT(std::isfinite(feet.x + feet.y + feet.z));
        if (pCharacter == nullptr)
        {
            return { feet, feet };
        }
        const float radius = pCharacter->radius;
        CORE_ASSERT(radius >= 0.0f);
        const bool isAbove = pCharacter->seenFrom == SeenFrom::ABOVE; // Only their radius counts then
        return { { feet.x - radius, feet.y - (isAbove ? radius : 0.0f), feet.z - radius }, { feet.x + radius, feet.y + (isAbove ? radius : pCharacter->getHeight()), feet.z + radius } };
    }

    bool isLandingOn(const GameObject& person, const Box& box)
    {
        constexpr float FALLS = -0.5f; // Metres a second
        constexpr float UPPER = 0.6f; // How far up it their feet have to be
        const Character* pCharacter = person.get<Character>();
        CORE_ASSERT(box.lowest.y <= box.highest.y);
        if (pCharacter == nullptr || pCharacter->seenFrom == SeenFrom::ABOVE)
        {
            return false;
        }
        const float least = box.lowest.y + (box.highest.y - box.lowest.y) * UPPER;
        return pCharacter->getVelocity().y < FALLS && person.getWorldPosition().y > least;
    }

    Vector3 findWayFrom(Vector3 place, const GameObject& person)
    {
        const SeenFrom seenFrom = findSeenFrom(person);
        const Vector3 all = person.getWorldPosition() - place;
        const Vector3 way = { all.x, seenFrom == SeenFrom::ABOVE ? all.y : 0.0f, seenFrom == SeenFrom::ANYWHERE ? all.z : 0.0f };
        CORE_ASSERT(std::isfinite(length(all)));
        return length(way) > 0.001f ? normalize(way) : Vector3{ 1.0f, 0.0f, 0.0f };
    }

    GameObject* PlayerFinder::find(const World& world, float dt)
    {
        constexpr float BETWEEN = 0.25f; // Seconds
        GameObject* pKnown = mPlayer.get(world);
        CORE_ASSERT(dt >= 0.0f);
        if (pKnown != nullptr && pKnown->isInUse() && isPlayer(*pKnown))
        {
            return pKnown;
        }
        mWait -= dt;
        if (mWait > 0.0f)
        {
            return nullptr;
        }
        mWait = BETWEEN;
        const std::span<const std::unique_ptr<GameObject>> all = world.getObjects();
        const auto it = std::find_if(all.begin(), all.end(), [](const std::unique_ptr<GameObject>& pObject) { return pObject->isInUse() && isPlayer(*pObject); });
        mPlayer = it != all.end() ? Reference<GameObject>(**it) : Reference<GameObject>();
        CORE_ASSERT(it == all.end() || !mPlayer.id.isNone());
        return it != all.end() ? it->get() : nullptr;
    }

    void Reach::measure(GameObject& object)
    {
        const Vector3 middle = object.getWorldPosition();
        const engine::Quaternion back = inverse(object.getWorldTurn());
        const Vector3 scale = object.getWorldScale();
        const auto divide = [](float a, float b) { return std::abs(b) > 1.0e-6f ? a / b : 0.0f; };
        bool isFound = false;
        for (GameObject* pObject : World::list(object))
        {
            Box part;
            if (!pObject->isActive() || pObject->get<Canvas>() != nullptr || !pObject->findBox(part))
            {
                continue;
            }
            const engine::Matrix toOwn = pObject->getPlace() * engine::makeTranslation(-middle) * engine::makeRotation(back);
            const Box turned = findBoxAround(part, toOwn);
            const Vector3 lowest = { divide(turned.lowest.x, scale.x), divide(turned.lowest.y, scale.y), divide(turned.lowest.z, scale.z) };
            const Vector3 highest = { divide(turned.highest.x, scale.x), divide(turned.highest.y, scale.y), divide(turned.highest.z, scale.z) };
            mBox = isFound ? mBox : Box{ lowest, highest };
            mBox.lowest = { std::min(mBox.lowest.x, lowest.x), std::min(mBox.lowest.y, lowest.y), std::min(mBox.lowest.z, lowest.z) };
            mBox.highest = { std::max(mBox.highest.x, highest.x), std::max(mBox.highest.y, highest.y), std::max(mBox.highest.z, highest.z) };
            isFound = true;
        }
        const Body* pBody = object.get<Body>();
        if (!isFound) // Only somewhere to be, such as the edge of a cliff
        {
            const Vector3 half = (pBody != nullptr && !pBody->fits ? pBody->size : Vector3{ 1.0f, 1.0f, 1.0f }) * 0.5f;
            const Vector3 about = pBody != nullptr && !pBody->fits ? pBody->middle : Vector3{};
            mBox = { about - half, about + half };
        }
        CORE_ASSERT(std::isfinite(mBox.lowest.x + mBox.highest.x));
    }

    Box Reach::findBox(const engine::Matrix& place) const
    {
        CORE_ASSERT(mBox.lowest.y <= mBox.highest.y);
        return findBoxAround(mBox, place);
    }

    float Reach::findGap(const engine::Matrix& place, const GameObject& person) const
    {
        CORE_ASSERT(!person.getId().isNone());
        return findGap(place, findSpace(person), findSeenFrom(person) != SeenFrom::ANYWHERE);
    }

    float Reach::findGap(const engine::Matrix& place, const Box& other, bool isFlat) const
    {
        const Box box = findBox(place);
        const auto apart = [](float lowest, float highest, float otherLowest, float otherHighest) { return std::max({ lowest - otherHighest, otherLowest - highest, 0.0f }); };
        const float x = apart(box.lowest.x, box.highest.x, other.lowest.x, other.highest.x);
        const float y = apart(box.lowest.y, box.highest.y, other.lowest.y, other.highest.y);
        const float z = !isFlat ? apart(box.lowest.z, box.highest.z, other.lowest.z, other.highest.z) : 0.0f;
        CORE_ASSERT(x >= 0.0f && y >= 0.0f && z >= 0.0f);
        return length(Vector3{ x, y, z });
    }

    void Hider::hide(GameObject& object)
    {
        CORE_ASSERT(mHidden.empty());
        for (GameObject* pObject : World::list(object))
        {
            for (const std::unique_ptr<Component>& pComponent : pObject->getComponents())
            {
                if (pComponent->isOn() && isLook(*pComponent))
                {
                    mHidden.push_back(pComponent->getId());
                    pComponent->setOn(false);
                }
            }
        }
        CORE_ASSERT(mHidden.size() < 100000);
    }

    void Hider::takeOut(GameObject& object, const Component& kept)
    {
        CORE_ASSERT(mHidden.empty());
        CORE_ASSERT(object.holds(kept.getObject()));
        for (GameObject* pObject : World::list(object))
        {
            for (const std::unique_ptr<Component>& pComponent : pObject->getComponents())
            {
                const std::string_view type = pComponent->getType();
                const bool isStaying = pComponent.get() == &kept || type == Sound::TYPE || type == Effect::TYPE || type == Link::TYPE;
                if (pComponent->isOn() && !isStaying)
                {
                    mHidden.push_back(pComponent->getId());
                    pComponent->setOn(false);
                }
            }
        }
    }

    void Hider::putBack(const World& world)
    {
        for (const Id id : std::exchange(mHidden, {}))
        {
            Object* pFound = world.find(id);
            CORE_ASSERT(pFound == nullptr || pFound->getType() != GameObject::TYPE);
            pFound != nullptr ? static_cast<Component*>(pFound)->setOn(true) : void();
        }
        CORE_ASSERT(mHidden.empty());
    }

    void letMove(const GameObject& object)
    {
        Body* pBody = object.get<Body>();
        CORE_ASSERT(!object.getId().isNone());
        if (pBody != nullptr && pBody->kind == Body::Kind::STILL)
        {
            pBody->kind = Body::Kind::CARRIED;
            pBody->onChanged();
        }
    }
}
