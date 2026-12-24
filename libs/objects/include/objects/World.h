#pragma once

#include <cstddef>
#include <functional>
#include <map>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>
#include <cyclone/cyclone.h>
#include <engine/Camera.h>
#include <engine/Mesh.h>
#include <engine/Model.h>

#include "GameObject.h"

namespace engine
{
    class AudioManager;
    class Gizmos;
    class Headset;
    class InputSystem;
    class SceneManager;
}

namespace objects
{
    class Body;

    // What the game around a world has for its components. Any of them can be null, as they are in the editor's own scene.
    struct Services
    {
        engine::AudioManager* pAudio = nullptr;
        engine::InputSystem* pInput = nullptr;
        engine::Headset* pHeadset = nullptr;
        engine::SceneManager* pScenes = nullptr;
        engine::Camera3D* pCamera = nullptr;
        engine::Gizmos* pGizmos = nullptr;
    };

    // Every GameObject of a scene, with the physics they share. It's what a .scene file holds. WorldScene runs one as one of
    // a game's scenes; a game can also have one of its own and call these itself.
    class World
    {
    public:
        World();
        ~World();
        World(const World&) = delete;
        World& operator=(const World&) = delete;

        GameObject& add(const std::string& name, GameObject* pParent = nullptr);
        // With everything inside it: at once, or once the step that's being taken is over
        void remove(GameObject& object);
        void clear();

        enum class Keep
        {
            OWN_PLACE, // Its position and turn, which are then counted from somewhere else
            WORLD_PLACE // Where it is, though it can't always keep its shape inside something stretched
        };
        // Puts it inside another, or null for none, before the child with that number, or last when there's none. False when
        // it would be inside itself.
        [[nodiscard]] bool move(GameObject& object, GameObject* pParent, Keep keep = Keep::WORLD_PLACE, std::size_t place = AT_END);
        static constexpr std::size_t AT_END = (std::size_t)-1;
        // Which of its parent's children it is, or of those that aren't inside any
        std::size_t findPlace(const GameObject& object) const;

        // The first by a name or a path, or null
        GameObject* find(std::string_view name) const;
        // All of them by a name such as Lamp, a path such as Barn/Lamp, or an Id such as #3f09a1c4be27
        std::vector<GameObject*> findAll(std::string_view name) const;
        Object* find(Id id) const;
        // The first component of a kind that's in use, or null
        template<typename T> [[nodiscard]] T* findComponent() const { return static_cast<T*>(findUsed(T::TYPE)); }

        // Those that aren't inside another
        std::span<GameObject* const> getRoots() const { return mRoots; }
        std::size_t getCount() const { return mObjects.size(); }
        // As a list reads: each one, then what's inside it, then the next. Of everything, or only of one and what's inside.
        std::vector<GameObject*> list() const;
        static std::vector<GameObject*> list(GameObject& from);

        core::Data save() const;
        // In place of what's there. Fails with the reason, leaving it as it was.
        [[nodiscard]] core::Result<bool> load(const core::Data& data);
        [[nodiscard]] core::Result<bool> loadFile(const std::string& path);
        // One of them, with its components but not what's inside it
        static core::Data describe(GameObject& object);
        // Makes one from that, or puts the one with that Id back to how it was then
        GameObject* restore(const core::Data& data, std::size_t place = AT_END);
        // Another like it, with everything inside it, right after it
        GameObject& copy(GameObject& object);

        // Everything starts before the next step, and what's added later before its own first one
        void start();
        void stop();
        [[nodiscard]] bool isPlaying() const { return mIsPlaying; }
        void fixedUpdate(float dt);
        // With how far between the last two fixed steps it is, from 0 to 1
        void update(float dt, float alpha);

        void prepare(engine::Loader& loader) const;
        void light(engine::Lighting& lighting, engine::Vector3 eye) const;
        void draw(const Drawing& drawing) const;
        // Only one of them, without what's inside it
        static void draw(const GameObject& object, const Drawing& drawing);
        void drawLast(const Drawing& drawing) const;
        // Before the window closes, as this empties it and lets go of what's on the graphics card
        void unload();

        struct Met
        {
            GameObject* pObject = nullptr;
            engine::RayHit hit;
        };
        // What's seen along a line, nearest first, with each object once
        std::vector<Met> castRay(const engine::Ray& ray) const;

        // Gravity and everything with a Body
        cyclone::World& getPhysics() { return mPhysics; }
        // Whose that is, or null when it's something the game added itself
        Body* findBody(const cyclone::Collider& collider) const;
        const Services& getServices() const { return mServices; }
        void setServices(const Services& services) { mServices = services; }

        // Read once, however many objects show it. Null when it couldn't be.
        const engine::Model* getModel(const std::string& path);
        void prepareModel(const std::string& path, engine::Loader& loader);
        // The same for simple shapes: each is a metre across, about its middle
        const engine::Mesh& getMesh(std::string_view shape);

        // Goes up when anything in it is changed from outside, or by a file
        int getVersion() const { return mVersion; }
        void noteChange() { mVersion++; }

    private:
        friend class Body;
        friend class GameObject;

        GameObject& make(Id id);
        Id makeId() const;
        void note(Object& object, Id id);
        void link(GameObject& object, GameObject* pParent, std::size_t place);
        void unlink(GameObject& object);
        std::vector<GameObject*>& getSiblings(GameObject* pParent) { return pParent != nullptr ? pParent->mChildren : mRoots; }
        void restoreComponents(GameObject& object, const core::Data& list);
        Component* findUsed(std::string_view type) const;

        // While components are being called nothing can go, so it waits until they have been
        void startNew();
        void sweep();
        void stopGoing();
        void tellTouches();
        // To what it was touching, as the physics says nothing of what is taken out
        void tellGone(const cyclone::Collider& collider);
        void tell(cyclone::Collider* pOne, cyclone::Collider* pOther, Touch touch) const;
        // Each component that's in use
        template<typename Do> void forEach(Do act) const
        {
            for (std::size_t i = 0; i < mObjects.size(); i++) // By number, as they can add more
            {
                GameObject& object = *mObjects[i];
                if (object.mComponents.empty() || object.mIsGoing || !object.isInUse())
                {
                    continue;
                }
                for (std::size_t j = 0; j < object.mComponents.size(); j++)
                {
                    Component& component = *object.mComponents[j];
                    if (component.isOn() && !component.mIsGoing)
                    {
                        act(component);
                    }
                }
            }
        }

        void addBody(Body& body, const cyclone::Collider& collider);
        void removeBody(Body& body, const cyclone::Collider& collider);

        std::vector<std::unique_ptr<GameObject>> mObjects;
        std::vector<GameObject*> mRoots;
        std::unordered_map<std::uint64_t, Object*> mById;
        cyclone::World mPhysics;
        std::vector<Body*> mBodies;
        std::unordered_map<const cyclone::Collider*, Body*> mOwners;
        Services mServices;
        std::map<std::string, std::unique_ptr<engine::Model>, std::less<>> mModels;
        std::map<std::string, engine::Mesh, std::less<>> mMeshes;
        int mVersion = 0;
        int mCalls = 0; // Of components, that are being made right now
        bool mIsPlaying = false;
        bool mHasNew = false;
        bool mHasGoing = false;
    };

    // A scene file as data. One that's open in the editor comes from there, with changes that haven't been saved.
    core::Result<core::Data> readScene(const std::string& path);
    // For the editor: what readScene() gives for a path from now on, or nothing to go back to the file
    void setOpenScene(const std::string& path, const core::Data& data);
}
