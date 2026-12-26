#include "objects/GameObject.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <core/Assert.h>
#include <engine/SceneManager.h>
#include <engine/Tools.h>

#include "MissingComponent.h"
#include "objects/Actions.h"
#include "objects/InputEvents.h"
#include "objects/World.h"

namespace objects
{
    namespace
    {
        void include(engine::Box& box, engine::Vector3 point)
        {
            box.lowest = { std::min(box.lowest.x, point.x), std::min(box.lowest.y, point.y), std::min(box.lowest.z, point.z) };
            box.highest = { std::max(box.highest.x, point.x), std::max(box.highest.y, point.y), std::max(box.highest.z, point.z) };
        }

        constexpr float SCENE_FADE = 0.4f; // Seconds

        bool isFinite(engine::Vector3 v)
        {
            return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
        }
    }

    void GameObject::setName(const std::string& name)
    {
        mName = name.empty() ? "Object" : name;
        std::replace(mName.begin(), mName.end(), '/', '-');
        CORE_ASSERT(!mName.empty());
    }

    void GameObject::setActive(bool isActive)
    {
        mIsActive = isActive;
    }

    bool GameObject::isInUse() const
    {
        const GameObject* pEach = this;
        // Bounded: by how many it's inside, as each time goes up one
        while (pEach != nullptr && pEach->mIsActive)
        {
            CORE_ASSERT(pEach->mpParent != this);
            pEach = pEach->mpParent;
        }
        return pEach == nullptr;
    }

    void GameObject::setPosition(engine::Vector3 position)
    {
        if (CORE_ASSERT(isFinite(position)))
        {
            mPosition = position;
            moved();
        }
    }

    void GameObject::setTurn(engine::Quaternion turn)
    {
        mTurn = normalize(turn);
        mAngles = engine::toEuler(mTurn) * engine::toDegrees(1.0f);
        CORE_ASSERT(isFinite(mAngles));
        moved();
    }

    void GameObject::setAngles(engine::Vector3 degrees)
    {
        if (CORE_ASSERT(isFinite(degrees)))
        {
            mAngles = degrees; // Kept as they are, as others can mean the same turn
            mTurn = engine::fromEuler(engine::toRadians(degrees.x), engine::toRadians(degrees.y), engine::toRadians(degrees.z));
            moved();
        }
    }

    void GameObject::setScale(engine::Vector3 scale)
    {
        if (CORE_ASSERT(isFinite(scale)))
        {
            mScale = scale;
            moved();
        }
    }

    void GameObject::moved()
    {
        mIsPlaced = false;
        if (mChildren.empty())
        {
            return;
        }
        for (GameObject* pInside : World::list(*this))
        {
            CORE_ASSERT(pInside != nullptr);
            pInside->mIsPlaced = false;
        }
        CORE_ASSERT(!mIsPlaced);
    }

    const engine::Matrix& GameObject::getPlace() const
    {
        if (mIsPlaced)
        {
            return mPlace;
        }
        mPlace = engine::makeIdentity();
        const GameObject* pEach = this;
        // Bounded: by how many it's inside, as each time goes up one
        while (pEach != nullptr)
        {
            mPlace = mPlace * engine::makeScale(pEach->mScale) * engine::makeRotation(pEach->mTurn) * engine::makeTranslation(pEach->mPosition);
            pEach = pEach->mpParent;
            CORE_ASSERT(pEach != this);
        }
        mIsPlaced = true;
        return mPlace;
    }

    engine::Vector3 GameObject::getWorldPosition() const
    {
        const engine::Matrix& place = getPlace();
        return { place.m12, place.m13, place.m14 };
    }

    engine::Quaternion GameObject::getWorldTurn() const
    {
        engine::Quaternion turn = mTurn;
        const GameObject* pEach = mpParent;
        // Bounded: by how many it's inside, as each time goes up one
        while (pEach != nullptr)
        {
            CORE_ASSERT(pEach != this);
            turn = pEach->mTurn * turn;
            pEach = pEach->mpParent;
        }
        return normalize(turn);
    }

    engine::Vector3 GameObject::getWorldScale() const
    {
        engine::Vector3 scale = mScale;
        const GameObject* pEach = mpParent;
        // Bounded: by how many it's inside, as each time goes up one
        while (pEach != nullptr)
        {
            CORE_ASSERT(pEach != this);
            scale = multiply(scale, pEach->mScale);
            pEach = pEach->mpParent;
        }
        return scale;
    }

    void GameObject::setWorldPlace(engine::Vector3 position, engine::Quaternion turn)
    {
        CORE_ASSERT(isFinite(position));
        if (mpParent == nullptr)
        {
            mPosition = position;
            setTurn(turn);
            return;
        }
        mPosition = findOwnPosition(position);
        setTurn(inverse(mpParent->getWorldTurn()) * turn);
        CORE_ASSERT(isFinite(mPosition));
    }

    void GameObject::setWorldPosition(engine::Vector3 position)
    {
        setPosition(mpParent != nullptr ? findOwnPosition(position) : position);
    }

    engine::Vector3 GameObject::findOwnPosition(engine::Vector3 position) const
    {
        CORE_ASSERT(mpParent != nullptr);
        const engine::Vector3 scale = mpParent->getWorldScale();
        const engine::Vector3 from = rotate(position - mpParent->getWorldPosition(), inverse(mpParent->getWorldTurn()));
        const auto divide = [](float a, float b) { return std::abs(b) > 1e-6f ? a / b : 0.0f; }; // Nothing has a place inside what's flat
        const engine::Vector3 own = { divide(from.x, scale.x), divide(from.y, scale.y), divide(from.z, scale.z) };
        CORE_ASSERT(isFinite(own));
        return own;
    }

    engine::Vector3 GameObject::getForward() const
    {
        return rotate({ 0.0f, 0.0f, -1.0f }, getWorldTurn());
    }

    std::string GameObject::getPath() const
    {
        std::string path = mName;
        const GameObject* pEach = mpParent;
        // Bounded: by how many it's inside, as each time goes up one
        while (pEach != nullptr)
        {
            CORE_ASSERT(pEach != this);
            path.insert(0, pEach->mName + "/");
            pEach = pEach->mpParent;
        }
        CORE_ASSERT(!path.empty());
        return path;
    }

    bool GameObject::holds(const GameObject& other) const
    {
        const GameObject* pEach = &other;
        // Bounded: by how many it's inside, as each time goes up one
        while (pEach != nullptr && pEach != this)
        {
            pEach = pEach->mpParent;
        }
        return pEach == this;
    }

    Component* GameObject::add(std::string_view type)
    {
        const ComponentType* pType = findComponentType(type);
        return pType != nullptr ? &addComponent(pType->make(), type, {}) : nullptr;
    }

    Component& GameObject::addComponent(std::unique_ptr<Component> pComponent, std::string_view type, Id id)
    {
        CORE_ASSERT(pComponent != nullptr);
        CORE_ASSERT(mpWorld != nullptr);
        pComponent->mType = type;
        pComponent->mpObject = this;
        mpWorld->note(*pComponent, id);
        mpWorld->mHasNew = true;
        mComponents.push_back(std::move(pComponent));
        return *mComponents.back();
    }

    Component* GameObject::find(std::string_view type) const
    {
        const auto it = std::find_if(mComponents.begin(), mComponents.end(), [type](const std::unique_ptr<Component>& pEach) { return pEach->getType() == type && !pEach->mIsGoing; });
        return it != mComponents.end() ? it->get() : nullptr;
    }

    Component* GameObject::findInside(std::string_view type) const
    {
        std::vector<const GameObject*> left = { this };
        CORE_ASSERT(!type.empty());
        // Bounded: each object is only inside one other
        while (!left.empty())
        {
            const GameObject* pObject = left.back();
            left.pop_back();
            if (Component* pFound = pObject->find(type))
            {
                return pFound;
            }
            left.insert(left.end(), pObject->mChildren.rbegin(), pObject->mChildren.rend());
        }
        return nullptr;
    }

    void GameObject::remove(Component& component)
    {
        if (!CORE_ASSERT(component.mpObject == this))
        {
            return;
        }
        component.mIsGoing = true;
        mpWorld->mHasGoing = true;
        mpWorld->sweep();
    }

    bool GameObject::findBox(engine::Box& box) const
    {
        bool isFound = false;
        for (const std::unique_ptr<Component>& pComponent : mComponents)
        {
            engine::Box part;
            if (pComponent->mIsGoing || !pComponent->findBox(part))
            {
                continue;
            }
            CORE_ASSERT(isFinite(part.lowest) && isFinite(part.highest));
            box = isFound ? box : part;
            include(box, part.lowest);
            include(box, part.highest);
            isFound = true;
        }
        return isFound;
    }

    void GameObject::visit(Properties& values)
    {
        using Kind = Property::Kind;
        values.add({ .name = "name", .kind = Kind::TEXT, .read = [this]() { return writeValue(mName); }, .write = [this](const core::Data& data) { setName(data.getText(mName)); } });
        values.add({ .name = "active", .kind = Kind::FLAG, .hints = { .help = "Off, neither it nor anything inside it does or shows anything" }, .read = [this]() { return writeValue(mIsActive); }, .write = [this](const core::Data& data) { setActive(data.getFlag(mIsActive)); } });
        const bool isPlaced = std::none_of(mComponents.begin(), mComponents.end(), [](const std::unique_ptr<Component>& pComponent) { return pComponent->isLaidOut(); });
        const auto addVector = [&values](std::string_view name, Hints hints, const engine::Vector3& now, std::function<void(engine::Vector3)> set)
        {
            const auto write = [&now, set = std::move(set)](const core::Data& data)
            {
                engine::Vector3 value = now;
                readValue(data, value);
                set(value);
            };
            values.add({ .name = name, .kind = Kind::VECTOR3, .hints = std::move(hints), .read = [&now]() { return writeValue(now); }, .write = write });
        };
        addVector("position", { .help = "Counted from the object it's inside", .unit = "m", .isUsed = isPlaced }, mPosition, [this](engine::Vector3 value) { setPosition(value); });
        addVector("turn", { .help = "About x, then y, then z", .unit = "degrees", .isUsed = isPlaced }, mAngles, [this](engine::Vector3 value) { setAngles(value); });
        addVector("scale", { .help = "How many times as large it is along each side", .isUsed = isPlaced }, mScale, [this](engine::Vector3 value) { setScale(value); });
        CORE_ASSERT(values.holds("scale"));
    }

    void GameObject::connect(Events& events)
    {
        const auto goTo = [this](const std::string& scene)
        {
            engine::SceneManager* pScenes = getWorld().getServices().pScenes;
            if (pScenes != nullptr && !scene.empty())
            {
                pScenes->switchTo(scene, engine::SceneTransition::fade(SCENE_FADE));
            }
        };
        events.can("turnOn", [this]() { setActive(true); }, "With everything inside it");
        events.can("turnOff", [this]() { setActive(false); }, "With everything inside it");
        events.can("toggle", [this]() { setActive(!isActive()); }, "On when it's off, and off when it's on");
        events.can("remove", [this]() { getWorld().remove(*this); }, "For good, with everything inside it");
        events.can<std::string>("goToScene", goTo, { .help = "The whole game, to a scene by its name" });
        const auto listEvents = [this]()
        {
            std::vector<std::string> names = listAnnounced(getWorld());
            for (const Connection& told : listAllTold())
            {
                if (!isInputEvent(told.name) && std::find(names.begin(), names.end(), told.name) == names.end())
                {
                    names.emplace_back(told.name);
                }
            }
            return names;
        };
        const auto announce = [this](const std::string& event)
        {
            if (!event.empty())
            {
                getWorld().announce(*this, event);
            }
        };
        events.can<std::string>(ANNOUNCE, announce, { .help = "An event by that name, for anyone who hears it. It can be a new one.", .suggest = listEvents });
        CORE_ASSERT(mpWorld != nullptr);
    }
}
