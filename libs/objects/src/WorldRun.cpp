#include <algorithm>
#include <charconv>
#include <functional>
#include <utility>

#include <core/Assert.h>
#include <ui/Theme.h>
#include <engine/BlockShapes.h>
#include <engine/Frustum.h>
#include <engine/Lighting.h>
#include <engine/Loader.h>
#include <engine/SpritePainter.h>
#include <engine/SpriteSheet.h>
#include <engine/TileSheet.h>
#include <engine/Tools.h>

#include "objects/EventHistory.h"
#include "objects/Solid.h"
#include "objects/World.h"

// Playing a world and drawing it
namespace objects
{
    namespace
    {
        constexpr float SECONDS_BETWEEN_KEEPING = 0.25f; // Looking at what's saved. What setValue() changes is kept at once.

        [[nodiscard]] bool isLeftOut(const LeftOut* pLeftOut, const Component& component)
        {
            return pLeftOut != nullptr && std::invoke(*pLeftOut, component.getObject());
        }
    }

    void World::start()
    {
        CORE_ASSERT(!mIsPlaying);
        CORE_ASSERT(mCalls == 0);
        mIsPlaying = true;
        mTellers.clear();
        mCircles.clear();
        mAnnounced.clear();
        mHasNew = true;
        mStarts++;
        mPlayedSeconds = 0.0;
        mHeld.clear();
        mHeldControls.clear();
        mGamepads.clear();
    }

    void World::setGlobal(World* pGlobal)
    {
        CORE_ASSERT(!mIsPlaying);
        CORE_ASSERT(pGlobal != this && (pGlobal == nullptr || pGlobal->mpGlobal == nullptr));
        mpGlobal = pGlobal;
    }

    void World::beginLevel(World& level)
    {
        CORE_ASSERT(&level != this);
        mLevels.push_back(&level);
        if (!mIsPlaying)
        {
            return;
        }
        mCalls++;
        startOwn(); // As they'd have to be there before it
        forEach([&level](Component& component) { component.onLevelStart(level); });
        mCalls--;
        sweep();
        CORE_ASSERT(mCalls >= 0);
    }

    void World::endLevel(World& level)
    {
        CORE_ASSERT(std::find(mLevels.begin(), mLevels.end(), &level) != mLevels.end());
        if (mIsPlaying)
        {
            mCalls++;
            const auto tell = [&level](Component& component)
            {
                if (component.mHasStarted)
                {
                    component.onLevelEnd(level);
                }
            };
            forEach(tell);
            mCalls--;
            sweep();
        }
        std::erase(mLevels, &level);
        CORE_ASSERT(getLevel() != &level);
    }

    void World::stop()
    {
        CORE_ASSERT(mCalls == 0);
        keepValues(); // First, as they may be put away in onStop()
        if (std::exchange(mHasBegun, false))
        {
            mpGlobal->endLevel(*this);
        }
        mIsPlaying = false;
        mIsPaused = false;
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
        mPublished.clear();
        mListening.clear();
        mAnnounced.clear();
        sweep();
        CORE_ASSERT(mSolids.empty());
    }

    // One that's off starts when it's turned on, so those are looked for as well
    void World::startNew()
    {
        CORE_ASSERT(mIsPlaying);
        CORE_ASSERT(mCalls > 0);
        World& first = getFirst();
        first.mStarting++; // What's told of meanwhile is for all of them
        if (mpGlobal != nullptr && !std::exchange(mHasBegun, true))
        {
            mpGlobal->beginLevel(*this);
        }
        startOwn();
        first.mStarting--;
        first.tellWaiting();
    }

    void World::startOwn()
    {
        CORE_ASSERT(mCalls > 0);
        mHasNew = false;
        std::vector<Component*> unstarted = findUnstarted();
        // Bounded: each starts once, and there's only more when those that did have added some
        while (!unstarted.empty())
        {
            // All of them before any starts, so each finds what the others publish
            std::for_each(unstarted.begin(), unstarted.end(), [this](Component* pComponent) { notePublished(*pComponent); });
            for (Component* pComponent : unstarted)
            {
                const bool isWanted = pComponent->isInUse() && !pComponent->getObject().mIsGoing; // One before it may have seen to that
                if (isWanted && !std::exchange(pComponent->mHasStarted, true))
                {
                    noteListening(*pComponent);
                    pComponent->onStart();
                }
            }
            unstarted = findUnstarted();
        }
    }

    std::vector<Component*> World::findUnstarted() const
    {
        std::vector<Component*> found;
        const auto look = [&found](Component& component)
        {
            if (!component.mHasStarted)
            {
                found.push_back(&component);
            }
        };
        forEach(look);
        CORE_ASSERT(mIsPlaying);
        return found;
    }

    void World::fixedUpdate(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        if (!mIsPlaying || mIsPaused)
        {
            return;
        }
        mCalls++;
        startNew();
        const auto forSolids = [this](const std::function<void(Solid&)>& act)
        {
            for (std::size_t i = 0; i < mSolids.size(); i++) // By number, as they can add more
            {
                act(*mSolids[i]);
            }
        };
        forSolids([](Solid& solid) { solid.goBack(); });
        const auto step = [dt](Component& component)
        {
            const engine::CostPart part(component.getType(), engine::CostPart::Of::PROCESSOR);
            component.onFixedUpdate(dt);
        };
        forEach(step);
        {
            const engine::CostPart part("Physics", engine::CostPart::Of::PROCESSOR);
            forSolids([dt](Solid& solid) { solid.beforeStep(dt); });
            forSolids([dt](Solid& solid) { solid.stepLast(dt); });
            mPhysics.runPhysics((cyclone::real)dt);
            forSolids([](Solid& solid) { solid.afterStep(); });
        }
        tellTouches();
        tellKnocks();
        forSolids([dt](Solid& solid) { solid.settleWater(dt); });
        mCalls--;
        sweep();
        mPlayedSeconds += (double)dt;
        if (mpGlobal == nullptr && getEventHistory() != nullptr) // Or time would go twice as fast
        {
            getEventHistory()->step(dt);
        }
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
        readInput(dt);
        if (!mIsPaused)
        {
            for (std::size_t i = 0; i < mSolids.size(); i++)
            {
                mSolids[i]->show(alpha);
            }
            const auto update = [dt](Component& component)
            {
                const engine::CostPart part(component.getType(), engine::CostPart::Of::PROCESSOR);
                component.onUpdate(dt);
            };
            forEach(update);
        }
        mCalls--;
        sweep();
        mSinceKept += dt;
        if (mSinceKept >= SECONDS_BETWEEN_KEEPING)
        {
            mSinceKept = 0.0f;
            keepValues();
        }
        CORE_ASSERT(mCalls >= 0);
    }

    void World::prepare(engine::Loader& loader) const
    {
        CORE_ASSERT(!mIsPlaying);
        forEach([&loader](Component& component) { component.onPrepare(loader); });
    }

    void World::light(engine::Lighting& lighting, engine::Vector3 eye, const LeftOut* pLeftOut) const
    {
        CORE_ASSERT(!lighting.isCasting());
        const auto shine = [&lighting, pLeftOut](Component& component)
        {
            if (!isLeftOut(pLeftOut, component))
            {
                component.onLight(lighting);
            }
        };
        const auto shineAround = [&lighting, eye, pLeftOut](Component& component)
        {
            if (!isLeftOut(pLeftOut, component))
            {
                component.onLightAround(lighting, eye);
            }
        };
        forAll(shine); // This one's own sun or sky is the one that counts
        forAll(shineAround);
    }

    void World::drawSoon(const Showing& showing, const LeftOut* pLeftOut) const
    {
        CORE_ASSERT(!showing.lighting.isCasting());
        const auto prepare = [&showing, pLeftOut](Component& component)
        {
            if (!isLeftOut(pLeftOut, component))
            {
                component.onDrawSoon(showing);
            }
        };
        forAll(prepare);
    }

    const engine::GroundPictures* World::getGroundPictures()
    {
        CORE_ASSERT(engine::isWindowOpen());
        if (mpGroundPictures == nullptr)
        {
            mpGroundPictures = std::make_unique<engine::GroundPictures>();
            mpGroundPictures->prepare();
            const bool isMade = mpGroundPictures->finish();
            CORE_ASSERT(isMade);
        }
        return mpGroundPictures->isLoaded() ? mpGroundPictures.get() : nullptr;
    }

    const engine::RockPictures& World::getRockPictures()
    {
        CORE_ASSERT(engine::isWindowOpen());
        mpRockPictures = mpRockPictures != nullptr ? std::move(mpRockPictures) : std::make_unique<engine::RockPictures>();
        CORE_ASSERT(mpRockPictures->isLoaded());
        return *mpRockPictures;
    }

    const World::Rock& World::getRockSides(std::uint32_t seed)
    {
        const std::map<std::uint32_t, Rock>::iterator it = mRocks.find(seed);
        if (it != mRocks.end())
        {
            return it->second;
        }
        Rock rock = { .sides = engine::makeRockSides(seed), .box = {} };
        CORE_ASSERT(!rock.sides.corners.empty());
        rock.box = { rock.sides.corners.front(), rock.sides.corners.front() };
        for (const engine::Vector3 corner : rock.sides.corners)
        {
            rock.box.lowest = { std::min(rock.box.lowest.x, corner.x), std::min(rock.box.lowest.y, corner.y), std::min(rock.box.lowest.z, corner.z) };
            rock.box.highest = { std::max(rock.box.highest.x, corner.x), std::max(rock.box.highest.y, corner.y), std::max(rock.box.highest.z, corner.z) };
        }
        return mRocks.emplace(seed, std::move(rock)).first->second;
    }

    void World::prepareGroundPictures(engine::Loader& loader)
    {
        if (mpGroundPictures != nullptr)
        {
            return;
        }
        mpGroundPictures = std::make_unique<engine::GroundPictures>();
        engine::GroundPictures* pPictures = mpGroundPictures.get();
        const auto work = [pPictures]()
        {
            pPictures->prepare();
            return true;
        };
        loader.run("Ground", work, [pPictures]() { return pPictures->finish(); });
        CORE_ASSERT(mpGroundPictures != nullptr);
    }

    void World::draw(const Drawing& drawing) const
    {
        const auto show = [&drawing](Component& component)
        {
            if (!isLeftOut(drawing.pLeftOut, component))
            {
                component.onDraw(drawing);
            }
        };
        forAll(show);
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
        sortSprites(all, normalize(ray.direction));
        CORE_ASSERT(all.size() <= mObjects.size());
        return all;
    }

    void World::drawLast(const Drawing& drawing) const
    {
        CORE_ASSERT(!drawing.lighting.isCasting());
        const auto show = [&drawing](Component& component)
        {
            if (!isLeftOut(drawing.pLeftOut, component))
            {
                component.onDrawLast(drawing);
            }
        };
        const auto showOver = [&drawing](Component& component)
        {
            if (!isLeftOut(drawing.pLeftOut, component))
            {
                component.onDrawOver(drawing);
            }
        };
        forAll(show);
        forAll(showOver);
        drawSprites(drawing);
        drawPlacedCanvases(drawing);
    }

    void World::draw2D() const
    {
        CORE_ASSERT(mIsPlaying);
        forEach([](Component& component) { component.onDraw2D(); });
        drawCanvases();
    }

    std::uint64_t World::findBlocking() const
    {
        constexpr std::uint64_t SPREAD = 0x9E3779B97F4A7C15u;
        std::uint64_t all = 0;
        const auto add = [&all](Component& component)
        {
            const std::uint64_t blocking = component.findBlocking();
            all = blocking != 0 ? (all ^ component.getId().value ^ (blocking << 32)) * SPREAD : all;
        };
        forAll(add);
        return all;
    }

    void World::addBlockers(engine::Blockers& blockers) const
    {
        const auto add = [&blockers](Component& component)
        {
            if (component.findBlocking() != 0)
            {
                component.addBlockers(blockers);
            }
        };
        forAll(add);
    }

    void World::unload()
    {
        clear();
        mpPlainTheme.reset();
        mModels.clear();
        mMeshes.clear();
        mSheets.clear();
        mTileSheets.clear();
        mpGroundPictures.reset();
        mpPainter->unload();
        CORE_ASSERT(mObjects.empty());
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
            engine::logWarning("OBJECTS: there's no model at %s", path.c_str()); // Said once, as it isn't tried again until retryModel()
        }
        const std::unique_ptr<engine::Model>& pKept = mModels[path] = std::move(pModel);
        CORE_ASSERT(pKept != nullptr);
        return pKept->isLoaded() ? pKept.get() : nullptr;
    }

    const engine::Model* World::findModel(const std::string& path) const
    {
        const auto it = mModels.find(path);
        CORE_ASSERT(it == mModels.end() || it->second != nullptr);
        return it != mModels.end() && it->second->isLoaded() ? it->second.get() : nullptr;
    }

    void World::wearSurfaces(const std::string& path, std::span<const engine::SurfaceChoices> surfaces)
    {
        const auto it = mModels.find(path);
        CORE_ASSERT(!path.empty());
        if (it != mModels.end() && it->second->isLoaded())
        {
            it->second->wear(surfaces);
        }
    }

    void World::retryModel(const std::string& path)
    {
        const auto it = mModels.find(path);
        if (it != mModels.end() && !it->second->isLoaded())
        {
            mModels.erase(it);
        }
        CORE_ASSERT(!mModels.contains(path) || mModels.find(path)->second->isLoaded());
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
        else if (shape == "ramp")
        {
            mesh = engine::Mesh(engine::makeRamp());
        }
        else if (shape.starts_with("stairs")) // With how many steps after that
        {
            int steps = 1;
            const bool isRead = std::from_chars(shape.data() + 6, shape.data() + shape.size(), steps).ec == std::errc();
            mesh = engine::Mesh(engine::makeStairs(isRead ? std::max(steps, 1) : 1));
        }
        else if (shape.starts_with("rock")) // With its seed after that
        {
            std::uint32_t seed = 0;
            const bool isRead = std::from_chars(shape.data() + 4, shape.data() + shape.size(), seed).ec == std::errc();
            CORE_ASSERT(isRead);
            mesh = engine::Mesh(engine::makeRock(seed));
        }
        else
        {
            CORE_ASSERT(shape == "box");
            mesh = engine::Mesh::makeCube({ 1.0f, 1.0f, 1.0f });
        }
        return mMeshes.emplace(shape, std::move(mesh)).first->second;
    }
}
