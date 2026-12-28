#include "SceneEffects.h"

#include <algorithm>

#include <core/Assert.h>
#include <core/Config.h>
#include <engine/Tools.h>
#include <objects/ComputeShader.h>
#include <objects/Effect.h>

namespace editor
{
    namespace
    {
        [[nodiscard]] bool isShown(const objects::GameObject& object)
        {
            constexpr int DEEPEST = 1000;
            const objects::GameObject* pObject = &object;
            for (int i = 0; i < DEEPEST && pObject != nullptr && pObject->isActive(); i++)
            {
                pObject = pObject->getParent();
            }
            CORE_ASSERT(pObject == nullptr || !pObject->isActive());
            return pObject == nullptr;
        }
    }

    void SceneEffects::setSettings(const std::string& file, int version)
    {
        if (file == mFile && version == mVersion)
        {
            return;
        }
        core::Config config;
        CORE_ASSERT(!file.empty());
        if (config.load(file))
        {
            mEffects.readSettings(config);
        }
        mFile = file;
        mVersion = version;
        CORE_ASSERT(mVersion == version);
    }

    void SceneEffects::clear()
    {
        mPlaying.clear();
        mEffects.clear();
        CORE_ASSERT(mEffects.countParticles() == 0);
    }

    void SceneEffects::unload()
    {
        clear();
        mEffects.unload();
        mIsLoaded = false;
        CORE_ASSERT(mPlaying.empty());
    }

    bool SceneEffects::update(const objects::World& world, const Edits& edits, const Edits::Ids& chosen, float dt)
    {
        constexpr float REST = 1.0f;
        CORE_ASSERT(dt >= 0.0f);
        bool isComputing = false;
        for (std::pair<const std::uint64_t, Playing>& each : mPlaying)
        {
            each.second.isWanted = false;
        }
        for (const objects::Id id : edits.getOutermost(chosen))
        {
            if (world.find(id) == nullptr || edits.find(id) == nullptr)
            {
                continue;
            }
            for (const objects::GameObject* pObject : objects::World::list(*edits.find(id)))
            {
                objects::ComputeShader* pShader = engine::isWindowOpen() && isShown(*pObject) ? pObject->get<objects::ComputeShader>() : nullptr;
                if (pShader != nullptr && pShader->isInUse())
                {
                    pShader->advance(dt);
                    isComputing = true;
                }
                const objects::Effect* pEffect = isShown(*pObject) ? pObject->get<objects::Effect>() : nullptr;
                if (pEffect == nullptr || pEffect->effect.empty() || !mEffects.prepare(pEffect->effect))
                {
                    continue;
                }
                Playing& playing = mPlaying[pEffect->getId().value];
                const engine::Vector3 place = pObject->getWorldPosition();
                const engine::Quaternion turn = pObject->getWorldTurn();
                const bool isOther = playing.effect != pEffect->effect || playing.scale != pEffect->scale;
                const bool isOver = playing.handle.id == 0 || mEffects.isOver(playing.handle);
                playing.rested += isOver ? dt : 0.0f;
                if (isOther || playing.rested > REST)
                {
                    mEffects.stop(playing.handle);
                    playing.handle = mEffects.isLasting(pEffect->effect) ? mEffects.startTurned(pEffect->effect, place, turn, pEffect->scale) : mEffects.playTurned(pEffect->effect, place, turn, pEffect->scale);
                    playing.effect = pEffect->effect;
                    playing.scale = pEffect->scale;
                    playing.rested = 0.0f;
                }
                playing.isWanted = true;
                mEffects.moveTurned(playing.handle, place, turn);
            }
        }
        for (const std::pair<const std::uint64_t, Playing>& each : mPlaying)
        {
            each.second.isWanted ? void() : mEffects.stop(each.second.handle);
        }
        std::erase_if(mPlaying, [](const std::pair<const std::uint64_t, Playing>& each) { return !each.second.isWanted; });
        if (!mIsLoaded && !mPlaying.empty() && engine::isWindowOpen())
        {
            mEffects.load();
            mIsLoaded = true;
        }
        const bool isAny = !mPlaying.empty() || mEffects.countParticles() + mEffects.countOnCard() > 0;
        isAny ? mEffects.update(dt) : void();
        return isAny || isComputing;
    }
}
