#include <algorithm>
#include <utility>

#include <core/Assert.h>
#include <engine/Frustum.h>
#include <engine/Lighting.h>
#include <engine/Loader.h>
#include <engine/Tools.h>

#include "objects/Body.h"
#include "objects/World.h"

// Playing a world and drawing it
namespace objects
{
    void World::start()
    {
        CORE_ASSERT(!mIsPlaying);
        CORE_ASSERT(mCalls == 0);
        mIsPlaying = true;
        mHasNew = true;
    }

    void World::stop()
    {
        CORE_ASSERT(mCalls == 0);
        mIsPlaying = false;
        mCalls++;
        for (std::size_t i = 0; i < mObjects.size(); i++)
        {
            for (std::size_t j = 0; j < mObjects[i]->mComponents.size(); j++)
            {
                Component& component = *mObjects[i]->mComponents[j];
                if (std::exchange(component.mHasStarted, false))
                {
                    component.onStop();
                }
            }
        }
        mCalls--;
        sweep();
        CORE_ASSERT(mBodies.empty());
    }

    // One that's off starts when it's turned on, so those are looked for as well
    void World::startNew()
    {
        CORE_ASSERT(mIsPlaying);
        CORE_ASSERT(mCalls > 0);
        mHasNew = false;
        const auto startOne = [](Component& component)
        {
            if (!std::exchange(component.mHasStarted, true))
            {
                component.onStart();
            }
        };
        forEach(startOne);
    }

    void World::fixedUpdate(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        if (!mIsPlaying)
        {
            return;
        }
        mCalls++;
        startNew();
        forEach([dt](Component& component) { component.onFixedUpdate(dt); });
        for (std::size_t i = 0; i < mBodies.size(); i++)
        {
            mBodies[i]->beforeStep(dt);
        }
        mPhysics.runPhysics((cyclone::real)dt);
        for (std::size_t i = 0; i < mBodies.size(); i++)
        {
            mBodies[i]->afterStep();
        }
        tellTouches();
        mCalls--;
        sweep();
        CORE_ASSERT(mCalls >= 0);
    }

    void World::update(float dt, float alpha)
    {
        CORE_ASSERT(alpha >= 0.0f && alpha <= 1.0f);
        if (!mIsPlaying)
        {
            return;
        }
        mCalls++;
        startNew();
        for (std::size_t i = 0; i < mBodies.size(); i++)
        {
            mBodies[i]->show(alpha);
        }
        forEach([dt](Component& component) { component.onUpdate(dt); });
        mCalls--;
        sweep();
        CORE_ASSERT(mCalls >= 0);
    }

    void World::prepare(engine::Loader& loader) const
    {
        CORE_ASSERT(!mIsPlaying);
        forEach([&loader](Component& component) { component.onPrepare(loader); });
    }

    void World::light(engine::Lighting& lighting, engine::Vector3 eye) const
    {
        CORE_ASSERT(!lighting.isCasting());
        forEach([&lighting](Component& component) { component.onLight(lighting); });
        forEach([&lighting, eye](Component& component) { component.onLightAround(lighting, eye); });
    }

    void World::draw(const Drawing& drawing) const
    {
        forEach([&drawing](Component& component) { component.onDraw(drawing); });
    }

    void World::draw(const GameObject& object, const Drawing& drawing)
    {
        CORE_ASSERT(object.mpWorld != nullptr);
        for (const std::unique_ptr<Component>& pComponent : object.mComponents)
        {
            if (pComponent->isInUse() && !pComponent->mIsGoing)
            {
                pComponent->onDraw(drawing);
            }
        }
    }

    std::vector<World::Met> World::castRay(const engine::Ray& ray) const
    {
        std::vector<Met> all;
        CORE_ASSERT(length(ray.direction) > 0.0f);
        const auto look = [&ray, &all](Component& component)
        {
            const engine::RayHit hit = component.castRay(ray);
            GameObject& object = component.getObject();
            if (!hit.isHit)
            {
                return;
            }
            if (all.empty() || all.back().pObject != &object) // An object's components come one after another
            {
                all.push_back({ &object, hit });
            }
            else if (hit.distance < all.back().hit.distance)
            {
                all.back().hit = hit;
            }
        };
        forEach(look);
        std::stable_sort(all.begin(), all.end(), [](const Met& a, const Met& b) { return a.hit.distance < b.hit.distance; });
        CORE_ASSERT(all.size() <= mObjects.size());
        return all;
    }

    void World::drawLast(const Drawing& drawing) const
    {
        CORE_ASSERT(!drawing.lighting.isCasting());
        forEach([&drawing](Component& component) { component.onDrawLast(drawing); });
    }

    void World::unload()
    {
        clear();
        mModels.clear();
        mMeshes.clear();
        CORE_ASSERT(mObjects.empty());
    }

    Body* World::findBody(const cyclone::Collider& collider) const
    {
        const auto it = mOwners.find(&collider);
        return it != mOwners.end() ? it->second : nullptr;
    }

    void World::addBody(Body& body, const cyclone::Collider& collider)
    {
        CORE_ASSERT(!mOwners.contains(&collider));
        mBodies.push_back(&body);
        mOwners[&collider] = &body;
        CORE_ASSERT(mBodies.size() == mOwners.size());
    }

    void World::removeBody(Body& body, const cyclone::Collider& collider)
    {
        CORE_ASSERT(mOwners.contains(&collider));
        mOwners.erase(&collider);
        std::erase(mBodies, &body);
        CORE_ASSERT(mBodies.size() == mOwners.size());
    }

    void World::tell(cyclone::Collider* pOne, cyclone::Collider* pOther, Touch touch) const
    {
        CORE_ASSERT(pOne != nullptr);
        CORE_ASSERT(pOther != nullptr);
        const Body* pBody = findBody(*pOne);
        const Body* pTouched = findBody(*pOther);
        if (pBody == nullptr || pTouched == nullptr)
        {
            return;
        }
        GameObject& object = pBody->getObject();
        for (std::size_t i = 0; i < object.mComponents.size(); i++)
        {
            Component& component = *object.mComponents[i];
            if (component.mHasStarted && component.isInUse())
            {
                component.onTouch(pTouched->getObject(), touch);
            }
        }
    }

    void World::tellTouches()
    {
        CORE_ASSERT(mCalls > 0); // So nothing goes before they've all been told
        for (const cyclone::TriggerTouch& touch : mPhysics.getEntered())
        {
            tell(touch.pTrigger, touch.pOther, Touch::ENTERED);
            tell(touch.pOther, touch.pTrigger, Touch::ENTERED);
        }
        for (const cyclone::TriggerTouch& touch : mPhysics.getLeft())
        {
            tell(touch.pTrigger, touch.pOther, Touch::LEFT);
            tell(touch.pOther, touch.pTrigger, Touch::LEFT);
        }
    }

    void World::tellGone(const cyclone::Collider& collider)
    {
        if (!mIsPlaying)
        {
            return;
        }
        const std::vector<cyclone::TriggerTouch> inside(mPhysics.getInside().begin(), mPhysics.getInside().end());
        mCalls++; // So nothing goes before they've all been told
        for (const cyclone::TriggerTouch& touch : inside)
        {
            if (touch.pTrigger == &collider || touch.pOther == &collider)
            {
                tell(touch.pTrigger, touch.pOther, Touch::LEFT);
                tell(touch.pOther, touch.pTrigger, Touch::LEFT);
            }
        }
        mCalls--;
        CORE_ASSERT(mCalls >= 0);
        CORE_ASSERT(mPhysics.getInside().size() == inside.size());
    }

    void World::prepareModel(const std::string& path, engine::Loader& loader)
    {
        if (path.empty() || mModels.contains(path))
        {
            return;
        }
        std::unique_ptr<engine::Model>& pModel = mModels[path];
        pModel = std::make_unique<engine::Model>();
        loader.load(*pModel, path);
        CORE_ASSERT(mModels.contains(path));
    }

    const engine::Model* World::getModel(const std::string& path)
    {
        if (path.empty())
        {
            return nullptr;
        }
        const auto it = mModels.find(path);
        if (it != mModels.end())
        {
            CORE_ASSERT(it->second != nullptr);
            return it->second->isLoaded() ? it->second.get() : nullptr;
        }
        std::unique_ptr<engine::Model> pModel = std::make_unique<engine::Model>(path);
        if (!pModel->isLoaded())
        {
            engine::logWarning("OBJECTS: there's no model at %s", path.c_str()); // Said once, as it isn't tried again
        }
        const std::unique_ptr<engine::Model>& pKept = mModels[path] = std::move(pModel);
        CORE_ASSERT(pKept != nullptr);
        return pKept->isLoaded() ? pKept.get() : nullptr;
    }

    const engine::Mesh& World::getMesh(std::string_view shape)
    {
        constexpr int SIDES = 32;
        const auto it = mMeshes.find(shape);
        if (it != mMeshes.end())
        {
            return it->second;
        }
        engine::Mesh mesh;
        if (shape == "ball")
        {
            mesh = engine::Mesh::makeSphere(0.5f, SIDES / 2, SIDES);
        }
        else if (shape == "cylinder")
        {
            mesh = engine::Mesh::makeCylinder(0.5f, 1.0f, SIDES);
        }
        else if (shape == "cone")
        {
            mesh = engine::Mesh::makeCone(0.5f, 1.0f, SIDES);
        }
        else if (shape == "plane")
        {
            mesh = engine::Mesh::makePlane({ 1.0f, 1.0f }, 1, 1);
        }
        else
        {
            CORE_ASSERT(shape == "box");
            mesh = engine::Mesh::makeCube({ 1.0f, 1.0f, 1.0f });
        }
        return mMeshes.emplace(shape, std::move(mesh)).first->second;
    }
}
