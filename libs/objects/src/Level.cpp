#include "objects/Level.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <engine/Audio.h>
#include <engine/Lighting.h>
#include <engine/Loader.h>
#include <engine/Tools.h>

#include "objects/World.h"

namespace objects
{
    namespace
    {
        acoustics::Space* findSpace(const World& world)
        {
            engine::AudioManager* pAudio = world.getServices().pAudio;
            return pAudio != nullptr ? &pAudio->getField().getSpace() : nullptr;
        }
    }

    void Level::visit(Properties& values)
    {
        values("file", file, { .help = "Made in Blender. It stays where it was made, wherever its object is.", .files = ".glb .blend .fbx" });
        values("solid", isSolid, { .help = "Off, everything goes through it" });
        values("echoes", hasEchoes, { .help = "Sounds bounce off it and are held back by it" });
    }

    engine::Level* Level::getLevel()
    {
        if (mRead != file)
        {
            CORE_ASSERT(!mIsIn);
            mRead = file;
            mIsGood = !file.empty() && mLevel.load(file);
            mTimesRead++;
            if (!mIsGood)
            {
                mLevel.unload();
            }
            if (!mIsGood && !file.empty())
            {
                engine::logWarning("OBJECTS: there's no level at %s", file.c_str()); // Said once, as it's only tried again when it's saved
                mMissing = {};
                mMissing.add(file);
            }
        }
        CORE_ASSERT(!mIsGood || !mRead.empty());
        return mIsGood ? &mLevel : nullptr;
    }

    void Level::onPrepare(engine::Loader& loader)
    {
        if (!file.empty() && mRead != file)
        {
            CORE_ASSERT(!mIsIn);
            loader.load(mLevel, file);
            mRead = file;
            mIsGood = true; // Or it's empty, which is just as harmless
            mTimesRead++;
        }
    }

    void Level::onStart()
    {
        CORE_ASSERT(!mIsRunning);
        mIsRunning = true;
        getWorld().addSolid(*this);
        putIn();
        CORE_ASSERT(mIsIn);
    }

    void Level::onStop()
    {
        CORE_ASSERT(mIsRunning);
        takeOut();
        getWorld().removeSolid(*this);
        mIsRunning = false;
        CORE_ASSERT(!mIsIn);
    }

    void Level::onChanged()
    {
        if (mIsRunning)
        {
            onStop();
            onStart();
        }
    }

    void Level::onKeep(core::Snapshot& snapshot)
    {
        bool isIn = mIsIn;
        snapshot(isIn);
        if (snapshot.isPuttingBack() && mIsRunning && isIn != mIsIn)
        {
            isIn ? putIn() : takeOut();
        }
        CORE_ASSERT(isIn == mIsIn || !mIsRunning);
        mLevel.keep(snapshot);
    }

    void Level::putIn()
    {
        CORE_ASSERT(!mIsIn);
        engine::Level* pLevel = getLevel();
        mIsIn = true;
        acoustics::Space* pSpace = findSpace(getWorld());
        if (pLevel != nullptr && isSolid)
        {
            pLevel->addTo(getWorld().getPhysics());
        }
        if (pLevel != nullptr && hasEchoes && pSpace != nullptr)
        {
            pLevel->addTo(*pSpace);
        }
    }

    void Level::takeOut()
    {
        if (!mIsIn)
        {
            return;
        }
        for (const engine::LevelObject& object : mLevel.getObjects())
        {
            if (object.pCollider != nullptr)
            {
                CORE_ASSERT(mIsGood);
                getWorld().tellGone(*object.pCollider);
            }
        }
        mLevel.removeFrom(getWorld().getPhysics());
        if (acoustics::Space* pSpace = findSpace(getWorld()))
        {
            mLevel.leave(*pSpace);
        }
        mIsIn = false;
    }

    void Level::beforeStep(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        if (isInUse() != mIsIn)
        {
            mIsIn ? takeOut() : putIn();
        }
    }

    void Level::afterStep()
    {
        if (mIsIn && isSolid)
        {
            CORE_ASSERT(mRead == file);
            mLevel.afterStep();
        }
    }

    void Level::show(float alpha)
    {
        CORE_ASSERT(alpha >= 0.0f && alpha <= 1.0f);
        if (mIsIn && isSolid)
        {
            mLevel.update(alpha);
        }
    }

    void Level::readAgainIfEdited()
    {
        if (mIsGood ? !mLevel.hasBeenEdited() : !mMissing.haveChanged())
        {
            return;
        }
        const bool wasIn = mIsIn;
        takeOut();
        mRead.clear();
        if (wasIn)
        {
            putIn();
        }
        CORE_ASSERT(mIsIn == wasIn);
    }

    void Level::onLight(engine::Lighting& lighting)
    {
        CORE_ASSERT(!lighting.isCasting());
        readAgainIfEdited();
        if (const engine::Level* pLevel = getLevel())
        {
            pLevel->addLights(lighting);
        }
    }

    void Level::onDraw(const Drawing& drawing)
    {
        if (const engine::Level* pLevel = getLevel())
        {
            CORE_ASSERT(mIsGood);
            pLevel->draw(drawing.lighting, drawing.pSeen);
        }
    }

    std::uint64_t Level::findBlocking()
    {
        return getLevel() != nullptr && engine::isWindowOpen() ? mTimesRead : 0;
    }

    void Level::addBlockers(engine::Blockers& blockers)
    {
        if (const engine::Level* pLevel = getLevel())
        {
            CORE_ASSERT(mTimesRead > 0);
            pLevel->addTo(blockers);
        }
    }

    bool Level::findBox(engine::Box& box)
    {
        const engine::Level* pLevel = getLevel();
        if (pLevel == nullptr)
        {
            return false;
        }
        // Where it was made, however its object is placed
        const engine::Vector3 position = getObject().getWorldPosition();
        const engine::Vector3 scale = getObject().getWorldScale();
        const engine::Quaternion back = inverse(getObject().getWorldTurn());
        const auto divide = [](float a, float b) { return std::abs(b) > 1e-6f ? a / b : 0.0f; };
        const engine::Box whole = pLevel->getBox();
        for (int i = 0; i < 8; i++)
        {
            const engine::Vector3 at = { (i & 1) != 0 ? whole.highest.x : whole.lowest.x, (i & 2) != 0 ? whole.highest.y : whole.lowest.y, (i & 4) != 0 ? whole.highest.z : whole.lowest.z };
            const engine::Vector3 own = rotate(at - position, back);
            const engine::Vector3 corner = { divide(own.x, scale.x), divide(own.y, scale.y), divide(own.z, scale.z) };
            box = i == 0 ? engine::Box{ corner, corner } : box;
            box.lowest = { std::min(box.lowest.x, corner.x), std::min(box.lowest.y, corner.y), std::min(box.lowest.z, corner.z) };
            box.highest = { std::max(box.highest.x, corner.x), std::max(box.highest.y, corner.y), std::max(box.highest.z, corner.z) };
        }
        CORE_ASSERT(box.lowest.x <= box.highest.x);
        return true;
    }

    engine::RayHit Level::castRay(const engine::Ray& ray)
    {
        const engine::Level* pLevel = getLevel();
        return pLevel != nullptr ? pLevel->cast(ray) : engine::RayHit{};
    }
}
