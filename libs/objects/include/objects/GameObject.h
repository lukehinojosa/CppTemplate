#pragma once

#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#include <engine/Math.h>

#include "Component.h"
#include "Object.h"

namespace objects
{
    // Something in a World: a name, a place, others inside it that go where it goes, and components that say what it is.
    // World::add() makes them.
    class GameObject final : public Object
    {
    public:
        static constexpr const char* TYPE = "GameObject";

        const std::string& getName() const override { return mName; }
        // A slash becomes a dash, as those are for paths such as "Barn/Lamp"
        void setName(const std::string& name);

        // Off, neither it nor anything inside it does or shows anything
        [[nodiscard]] bool isActive() const { return mIsActive; }
        void setActive(bool isActive);
        // Whether it is, and all that it's inside are too
        [[nodiscard]] bool isInUse() const;

        // Counted from the one it's inside
        engine::Vector3 getPosition() const { return mPosition; }
        void setPosition(engine::Vector3 position);
        engine::Quaternion getTurn() const { return mTurn; }
        void setTurn(engine::Quaternion turn);
        // The same in degrees, about x, then y, then z
        engine::Vector3 getAngles() const { return mAngles; }
        void setAngles(engine::Vector3 degrees);
        engine::Vector3 getScale() const { return mScale; }
        void setScale(engine::Vector3 scale);

        // In the world
        const engine::Matrix& getPlace() const;
        engine::Vector3 getWorldPosition() const;
        engine::Quaternion getWorldTurn() const;
        engine::Vector3 getWorldScale() const;
        void setWorldPlace(engine::Vector3 position, engine::Quaternion turn);
        void setWorldPosition(engine::Vector3 position);
        // Where it faces, which is along -z when it isn't turned, as cameras do
        engine::Vector3 getForward() const;

        // Null when it isn't inside another. World::move() changes it.
        GameObject* getParent() const { return mpParent; }
        std::span<GameObject* const> getChildren() const { return mChildren; }
        // Such as "Barn/Lamp"
        std::string getPath() const;
        // Whether it's this one, or somewhere inside it
        [[nodiscard]] bool holds(const GameObject& other) const;

        template<typename T> T& add()
        {
            static_assert(std::is_base_of_v<Component, T>);
            return static_cast<T&>(addComponent(std::make_unique<T>(), T::TYPE, {}));
        }
        // By its name. Null when there's no such kind.
        Component* add(std::string_view type);
        // The first of a kind, or null
        template<typename T> [[nodiscard]] T* get() const { return static_cast<T*>(find(T::TYPE)); }
        Component* find(std::string_view type) const;
        // The same, or else that of the first object inside it with one
        template<typename T> [[nodiscard]] T* getInside() const { return static_cast<T*>(findInside(T::TYPE)); }
        Component* findInside(std::string_view type) const;
        // At once, or once the step that's being taken is over
        void remove(Component& component);
        std::span<const std::unique_ptr<Component>> getComponents() const { return mComponents; }

        // The file it was made from, such as "assets/crate.prefab", or empty. Only the outermost object of an instance has it; see
        // World::findInstance().
        const std::string& getPrefab() const { return mPrefab; }
        // Whether that couldn't be read. It only holds the place then, and keeps what was changed for when it's back.
        [[nodiscard]] bool isPrefabMissing() const { return !mUnread.isNothing(); }

        // Around all of its components, in its own space. False when there's nothing to see.
        [[nodiscard]] bool findBox(engine::Box& box) const;

        void visit(Properties& values) override;
        // What any object can be told to do, besides what its components can
        void connect(Events& events);

    private:
        friend class World;
        friend class SceneWriter;

        Component& addComponent(std::unique_ptr<Component> pComponent, std::string_view type, Id id);
        // From the world to what it's inside
        engine::Vector3 findOwnPosition(engine::Vector3 position) const;
        // It and everything inside it have to be placed again
        void moved();

        std::string mName;
        std::string mPrefab;
        core::Data mUnread; // What a scene file has for it, while its prefab is missing
        engine::Vector3 mPosition{};
        engine::Quaternion mTurn = engine::identity();
        engine::Vector3 mAngles{};
        engine::Vector3 mScale = { 1.0f, 1.0f, 1.0f };
        mutable engine::Matrix mPlace{};
        mutable bool mIsPlaced = false;
        bool mIsActive = true;
        bool mIsGoing = false;
        GameObject* mpParent = nullptr;
        std::vector<GameObject*> mChildren;
        std::vector<std::unique_ptr<Component>> mComponents;
    };
}
