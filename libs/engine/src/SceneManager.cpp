#include "engine/SceneManager.h"

#include <algorithm>
#include <utility>

#include <raylib.h>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int MAX_REQUESTS_PER_FRAME = 64;
    }

    Scene* SceneManager::add(const std::string& name, std::unique_ptr<Scene> pScene)
    {
        if (!CORE_ASSERT(pScene != nullptr) || !CORE_ASSERT(!has(name)))
        {
            return nullptr;
        }
        pScene->mpGame = &mGame;
        pScene->mpManager = this;
        pScene->mName = name;
        Scene* pAdded = pScene.get();
        mScenes.emplace(name, std::move(pScene));
        return pAdded;
    }

    Scene* SceneManager::find(const std::string& name) const
    {
        const auto it = mScenes.find(name);
        return it == mScenes.end() ? nullptr : it->second.get();
    }

    bool SceneManager::known(const std::string& name, const char* pAction) const
    {
        if (!CORE_ASSERT(pAction != nullptr))
        {
            return false;
        }
        if (has(name))
        {
            return true;
        }
        TraceLog(LOG_WARNING, "SCENE: can't %s '%s': no scene by that name was added", pAction, name.c_str());
        return false;
    }

    void SceneManager::switchTo(const std::string& name, SceneTransition transition)
    {
        switchTo(name, std::any(), transition);
    }

    void SceneManager::switchTo(const std::string& name, std::any value, SceneTransition transition)
    {
        if (known(name, "switch to"))
        {
            mRequests.push_back(Request{ RequestType::Switch, name, transition, std::move(value) });
        }
    }

    void SceneManager::push(const std::string& name, std::any value)
    {
        if (known(name, "push"))
        {
            mRequests.push_back(Request{ RequestType::Push, name, {}, std::move(value) });
        }
    }

    void SceneManager::pop()
    {
        mRequests.push_back(Request{ RequestType::Pop, {}, {}, {} });
    }

    float SceneManager::getFadeAmount() const
    {
        if (mFade == FadeState::None || mFadeDuration <= 0.0f)
        {
            return 0.0f;
        }
        const float progress = std::clamp(mFadeTime / mFadeDuration, 0.0f, 1.0f);
        return mFade == FadeState::Out ? progress : 1.0f - progress;
    }

    void SceneManager::startFadeIn(const SceneTransition& transition)
    {
        CORE_ASSERT(transition.fadeOutSeconds >= 0.0f);
        CORE_ASSERT(transition.fadeInSeconds >= 0.0f);
        mFadeTime = 0.0f;
        mFadeDuration = transition.fadeInSeconds;
        mFadeColor = transition.color;
        mFade = transition.fadeInSeconds > 0.0f ? FadeState::In : FadeState::None;
    }

    void SceneManager::startFadeOut(const Request& request)
    {
        if (!CORE_ASSERT(!mStack.empty()))
        {
            return;
        }
        CORE_ASSERT(request.type == RequestType::Switch);
        CORE_ASSERT(request.transition.fadeOutSeconds > 0.0f);
        // Picks up from however dark a fade-in still running has left the screen
        const float covered = getFadeAmount();
        mFadingSwitch = request;
        mFade = FadeState::Out;
        mFadeDuration = request.transition.fadeOutSeconds;
        mFadeTime = covered * mFadeDuration;
        mFadeColor = request.transition.color;
    }

    void SceneManager::applyRequests()
    {
        // A fading switch holds back everything asked for after it until the screen is covered. Scenes may ask for more
        // as these are applied, so this stops after a frame's worth and leaves the rest for the next.
        for (int i = 0; i < MAX_REQUESTS_PER_FRAME && !mRequests.empty() && mFade != FadeState::Out; i++)
        {
            const Request request = mRequests.front();
            mRequests.pop_front();
            if (request.type == RequestType::Switch && request.transition.fadeOutSeconds > 0.0f && !mStack.empty())
            {
                startFadeOut(request);
                return;
            }
            apply(request);
            if (request.type == RequestType::Switch)
            {
                startFadeIn(request.transition);
            }
        }
    }

    void SceneManager::enter(Scene& scene, const std::any& value)
    {
        if (!CORE_ASSERT(std::find(mStack.begin(), mStack.end(), &scene) == mStack.end()))
        {
            return;
        }
        if (!CORE_ASSERT(scene.mpManager == this))
        {
            return;
        }
        scene.mParameter = value;
        if (!scene.mLoaded)
        {
            scene.onLoad();
            scene.mLoaded = true;
        }
        mStack.push_back(&scene);
        scene.onEnter();
    }

    void SceneManager::apply(const Request& request)
    {
        switch (request.type)
        {
        case RequestType::Switch:
            applySwitch(request);
            break;
        case RequestType::Push:
            applyPush(request);
            break;
        case RequestType::Pop:
            applyPop();
            break;
        }
    }

    void SceneManager::applySwitch(const Request& request)
    {
        if (!CORE_ASSERT(request.type == RequestType::Switch))
        {
            return;
        }
        Scene* pScene = find(request.name);
        if (!CORE_ASSERT(pScene != nullptr))
        {
            return;
        }
        exitAll();
        enter(*pScene, request.value);
        CORE_ASSERT(!mStack.empty());
    }

    void SceneManager::applyPush(const Request& request)
    {
        if (!CORE_ASSERT(request.type == RequestType::Push))
        {
            return;
        }

        Scene* pScene = find(request.name);
        if (!CORE_ASSERT(pScene != nullptr))
        {
            return;
        }
        if (std::find(mStack.begin(), mStack.end(), pScene) != mStack.end())
        {
            TraceLog(LOG_WARNING, "SCENE: can't push '%s': it's already on the stack", request.name.c_str());
            return;
        }
        if (!mStack.empty())
        {
            mStack.back()->onPause();
        }
        enter(*pScene, request.value);
    }

    void SceneManager::applyPop()
    {
        if (mStack.empty())
        {
            TraceLog(LOG_WARNING, "SCENE: can't pop: the stack is empty");
            return;
        }
        Scene* pTop = mStack.back();
        mStack.pop_back();
        pTop->onExit();
        if (!mStack.empty())
        {
            mStack.back()->onResume();
        }
        CORE_ASSERT(std::find(mStack.begin(), mStack.end(), pTop) == mStack.end());
    }

    void SceneManager::exitAll()
    {
        for (std::size_t left = mStack.size(); left > 0; left--)
        {
            Scene* pTop = mStack.back();
            mStack.pop_back();
            pTop->onExit();
        }
        CORE_ASSERT(mStack.empty());
    }

    std::size_t SceneManager::firstVisible() const
    {
        if (!CORE_ASSERT(!mStack.empty()))
        {
            return 0;
        }
        std::size_t index = mStack.size() - 1;
        for (; index > 0 && mStack[index]->isOverlay(); index--)
        {
        }
        return index;
    }

    void SceneManager::fixedUpdate(double dt)
    {
        if (!CORE_ASSERT(dt > 0.0))
        {
            return;
        }
        if (Scene* pTop = getCurrent())
        {
            pTop->onFixedUpdate(dt);
        }
    }

    void SceneManager::beginFrame(double frameDt)
    {
        if (!CORE_ASSERT(frameDt >= 0.0) || !CORE_ASSERT(mFadeDuration >= 0.0f))
        {
            return;
        }

        // Requests first, so a fade starts moving on the frame it was asked for
        applyRequests();
        if (mFade == FadeState::None)
        {
            return;
        }
        mFadeTime += (float)frameDt;
        if (mFadeTime < mFadeDuration)
        {
            return;
        }
        if (mFade == FadeState::Out)
        {
            // Swapped while the screen is fully covered, which this frame then draws
            apply(mFadingSwitch);
            startFadeIn(mFadingSwitch.transition);
            applyRequests();
        }
        else
        {
            mFade = FadeState::None;
        }
    }

    void SceneManager::update(double frameDt, double alpha)
    {
        if (!CORE_ASSERT(frameDt >= 0.0) || !CORE_ASSERT(alpha >= 0.0 && alpha <= 1.0))
        {
            return;
        }
        if (Scene* pTop = getCurrent())
        {
            pTop->onUpdate(frameDt, alpha);
        }
    }

    void SceneManager::renderOffscreen()
    {
        if (mStack.empty())
        {
            return;
        }
        for (std::size_t i = firstVisible(); i < mStack.size(); i++)
        {
            mStack[i]->onRenderOffscreen();
        }
    }

    void SceneManager::arrangeViews(ViewList& views)
    {
        if (mStack.empty())
        {
            return;
        }
        for (std::size_t i = firstVisible(); i < mStack.size(); i++)
        {
            mStack[i]->onArrangeViews(views);
        }
    }

    void SceneManager::draw3D()
    {
        if (mStack.empty())
        {
            return;
        }
        for (std::size_t i = firstVisible(); i < mStack.size(); i++)
        {
            mStack[i]->onDraw3D();
        }
    }

    void SceneManager::draw2D()
    {
        if (mStack.empty())
        {
            return;
        }
        for (std::size_t i = firstVisible(); i < mStack.size(); i++)
        {
            mStack[i]->onDraw2D();
        }
    }

    void SceneManager::gui()
    {
        if (Scene* pTop = getCurrent())
        {
            pTop->onGui();
        }
    }

    Color SceneManager::getFadeColor() const
    {
        return ColorAlpha(mFadeColor, getFadeAmount());
    }

    void SceneManager::drawTransition() const
    {
        if (!CORE_ASSERT(getFadeAmount() >= 0.0f && getFadeAmount() <= 1.0f))
        {
            return;
        }
        const float amount = getFadeAmount();
        if (amount > 0.0f)
        {
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), getFadeColor());
        }
    }

    void SceneManager::unloadAll()
    {
        CORE_ASSERT(mFadeDuration >= 0.0f);
        exitAll();
        mRequests.clear();
        mFade = FadeState::None;
        for (const std::pair<const std::string, std::unique_ptr<Scene>>& entry : mScenes)
        {
            Scene& scene = *entry.second;
            if (scene.mLoaded)
            {
                scene.onUnload();
                scene.mLoaded = false;
            }
        }
    }
}
