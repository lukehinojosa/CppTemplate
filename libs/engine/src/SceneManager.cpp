#include "engine/SceneManager.h"

#include <algorithm>
#include <utility>

#include <raylib.h>

#include "core/Assert.h"
#include "engine/CrashReports.h"
#include "engine/Loader.h"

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

    void SceneManager::setGlobal(std::unique_ptr<Scene> pScene)
    {
        if (!CORE_ASSERT(pScene != nullptr) || !CORE_ASSERT(mpGlobal == nullptr))
        {
            return;
        }
        pScene->mpGame = &mGame;
        pScene->mpManager = this;
        pScene->mName = "Global";
        mpGlobal = std::move(pScene);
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

    bool SceneManager::startWith(const std::string& file)
    {
        const Scene* pFirst = mRequests.empty() ? nullptr : find(mRequests.front().name);
        if (!CORE_ASSERT(!file.empty()) || !CORE_ASSERT(mStack.empty()))
        {
            return false;
        }
        if (pFirst != nullptr && pFirst->getFile() == file)
        {
            return true;
        }
        Scene* pFound = nullptr;
        for (const std::pair<const std::string, std::unique_ptr<Scene>>& entry : mScenes)
        {
            Scene* pScene = entry.second.get();
            const bool isBetter = pFound == nullptr || pScene->getFile() == file || (pScene == pFirst && pFound->getFile() != file);
            pFound = !pScene->getFile().empty() && !pScene->isLoaded() && isBetter ? pScene : pFound;
        }
        if (pFound == nullptr)
        {
            return false;
        }
        if (pFound->getFile() != file)
        {
            pFound->setFile(file);
        }
        mRequests.clear();
        switchTo(pFound->getName());
        return true;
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
        // A fading switch holds back everything asked for after it until the screen is covered, and so does a scene that
        // isn't loaded yet. Scenes may ask for more as these are applied, so this stops after a frame's worth.
        for (int i = 0; i < MAX_REQUESTS_PER_FRAME && !mRequests.empty() && mFade != FadeState::Out && !mIsWaiting; i++)
        {
            const Request request = mRequests.front();
            mRequests.pop_front();
            Scene* pScene = request.type != RequestType::Pop ? find(request.name) : nullptr;
            if (pScene != nullptr && !isPrepared(*pScene))
            {
                startWaiting(request);
                return;
            }
            start(request);
        }
    }

    void SceneManager::start(const Request& request)
    {
        CORE_ASSERT(mFade != FadeState::Out);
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

    bool SceneManager::isPrepared(Scene& scene)
    {
        const bool isDone = isRead(scene); // First, as it can be what gives the global one
        const bool isGlobalDone = mpGlobal == nullptr || isRead(*mpGlobal);
        return isDone && isGlobalDone;
    }

    bool SceneManager::isRead(Scene& scene)
    {
        CORE_ASSERT(scene.mpManager == this);
        if (!scene.mLoaded && scene.mpLoader == nullptr)
        {
            scene.mpLoader = std::make_unique<Loader>();
            scene.onPrepare(*scene.mpLoader);
        }
        return scene.mLoaded || scene.mpLoader->isDone();
    }

    void SceneManager::prepare(const std::string& name)
    {
        if (known(name, "prepare"))
        {
            (void)isPrepared(*find(name)); // It's only asked for here
        }
    }

    void SceneManager::setLoadingScene(const std::string& name, float leastSeconds)
    {
        CORE_ASSERT(leastSeconds >= 0.0f);
        if (known(name, "load with"))
        {
            mLoadingScene = name;
            mLeastLoadingSeconds = leastSeconds;
        }
    }

    float SceneManager::getLoadingProgress() const
    {
        const Scene* pScene = mIsWaiting ? find(mWaitingFor.name) : nullptr;
        const float progress = pScene != nullptr && pScene->mpLoader != nullptr ? pScene->mpLoader->getProgress() : 1.0f;
        CORE_ASSERT(progress >= 0.0f && progress <= 1.0f);
        return progress;
    }

    void SceneManager::startWaiting(const Request& request)
    {
        CORE_ASSERT(!mIsWaiting);
        mWaitingFor = request;
        mIsWaiting = true;
        const bool isShowing = request.type == RequestType::Switch && !mLoadingScene.empty() && request.name != mLoadingScene;
        if (!isShowing)
        {
            return;
        }
        if (request.transition.fadeOutSeconds > 0.0f && !mStack.empty())
        {
            startFadeOut(request); // It may well be ready by the end of it
            return;
        }
        showLoadingScene();
    }

    void SceneManager::showLoadingScene()
    {
        Request loading = mWaitingFor;
        loading.name = mLoadingScene;
        loading.value.reset();
        CORE_ASSERT(loading.type == RequestType::Switch);
        applySwitch(loading);
        startFadeIn(loading.transition);
        mLoadingSeconds = 0.0f;
    }

    void SceneManager::keepWaiting()
    {
        Scene* pScene = find(mWaitingFor.name);
        if (!CORE_ASSERT(mIsWaiting) || !CORE_ASSERT(pScene != nullptr))
        {
            mIsWaiting = false;
            return;
        }
        const Scene* pCurrent = getCurrent();
        const bool isShowing = pCurrent != nullptr && pCurrent->getName() == mLoadingScene;
        if (mFade != FadeState::None || !isPrepared(*pScene) || (isShowing && mLoadingSeconds < mLeastLoadingSeconds))
        {
            return;
        }
        mIsWaiting = false;
        start(mWaitingFor);
    }

    void SceneManager::updateLoaders()
    {
        if (mpGlobal != nullptr && mpGlobal->mpLoader != nullptr)
        {
            mpGlobal->mpLoader->update();
        }
        for (const std::pair<const std::string, std::unique_ptr<Scene>>& entry : mScenes)
        {
            if (entry.second->mpLoader != nullptr)
            {
                entry.second->mpLoader->update();
            }
        }
    }

    void SceneManager::load(Scene& scene)
    {
        CORE_ASSERT(!scene.mLoaded);
        CORE_ASSERT(scene.mpLoader != nullptr);
        scene.onLoad();
        scene.mLoaded = true;
        scene.mpLoader.reset();
    }

    void SceneManager::enterGlobal()
    {
        if (mpGlobal == nullptr || mIsGlobalIn || !isRead(*mpGlobal))
        {
            return; // Not yet, which is only when a loading scene comes before it
        }
        load(*mpGlobal);
        mIsGlobalIn = true;
        mpGlobal->onEnter();
        CORE_ASSERT(mpGlobal->isLoaded());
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
        if (!isRead(scene))
        {
            scene.mpLoader->finishAll(); // Only a loading scene with files of its own
        }
        enterGlobal();
        if (!scene.mLoaded)
        {
            load(scene);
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
        noteForCrash("Scene", request.name);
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
        noteForCrash("Scene on top", request.name);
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
        noteForCrash("Scene on top", "none");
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
        if (mIsGlobalIn)
        {
            mpGlobal->onFixedUpdate(dt);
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

        updateLoaders();
        mLoadingSeconds += (float)frameDt;
        if (mIsWaiting)
        {
            keepWaiting();
        }
        // Requests first, so a fade starts moving on the frame it was asked for
        applyRequests();
        updateFade((float)frameDt);
    }

    void SceneManager::updateFade(float seconds)
    {
        if (mFade == FadeState::None)
        {
            return;
        }
        mFadeTime += seconds;
        if (mFadeTime < mFadeDuration)
        {
            return;
        }
        if (mFade == FadeState::In)
        {
            mFade = FadeState::None;
            return;
        }
        CORE_ASSERT(mFade == FadeState::Out);
        // Swapped while the screen is fully covered, which this frame then draws
        Scene* pNext = find(mFadingSwitch.name);
        if (mIsWaiting && CORE_ASSERT(pNext != nullptr) && !isPrepared(*pNext))
        {
            showLoadingScene();
            return;
        }
        mIsWaiting = false;
        apply(mFadingSwitch);
        startFadeIn(mFadingSwitch.transition);
        applyRequests();
    }

    void SceneManager::update(double frameDt, double alpha)
    {
        if (!CORE_ASSERT(frameDt >= 0.0) || !CORE_ASSERT(alpha >= 0.0 && alpha <= 1.0))
        {
            return;
        }
        if (mIsGlobalIn)
        {
            mpGlobal->onUpdate(frameDt, alpha);
        }
        if (Scene* pTop = getCurrent())
        {
            pTop->onUpdate(frameDt, alpha);
        }
    }

    void SceneManager::moveOrigin(Vector3 by)
    {
        if (mIsGlobalIn)
        {
            mpGlobal->onOriginMoved(by);
        }
        for (Scene* pScene : mStack)
        {
            pScene->onOriginMoved(by);
        }
    }

    std::vector<Scene*> SceneManager::listVisible() const
    {
        std::vector<Scene*> visible;
        if (!mStack.empty())
        {
            visible.assign(mStack.begin() + (std::ptrdiff_t)firstVisible(), mStack.end());
        }
        if (mIsGlobalIn)
        {
            visible.insert(visible.empty() ? visible.end() : visible.begin() + 1, mpGlobal.get());
        }
        CORE_ASSERT(visible.size() <= mStack.size() + 1);
        return visible;
    }

    void SceneManager::renderOffscreen()
    {
        for (Scene* pScene : listVisible())
        {
            pScene->onRenderOffscreen();
        }
    }

    void SceneManager::arrangeViews(ViewList& views)
    {
        for (Scene* pScene : listVisible())
        {
            pScene->onArrangeViews(views);
        }
    }

    void SceneManager::draw3D()
    {
        for (Scene* pScene : listVisible())
        {
            pScene->onDraw3D();
        }
    }

    void SceneManager::draw2D()
    {
        for (Scene* pScene : listVisible())
        {
            pScene->onDraw2D();
        }
    }

    void SceneManager::gui()
    {
        if (mIsGlobalIn)
        {
            mpGlobal->onGui();
        }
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

    void SceneManager::unloadGlobal()
    {
        CORE_ASSERT(mStack.empty()); // As they can still need it
        if (std::exchange(mIsGlobalIn, false))
        {
            mpGlobal->onExit();
            mpGlobal->onUnload();
            mpGlobal->mLoaded = false;
        }
        if (mpGlobal != nullptr)
        {
            mpGlobal->mpLoader.reset();
        }
        CORE_ASSERT(mpGlobal == nullptr || !mpGlobal->isLoaded());
    }

    void SceneManager::unloadAll()
    {
        CORE_ASSERT(mFadeDuration >= 0.0f);
        exitAll();
        mRequests.clear();
        mFade = FadeState::None;
        mIsWaiting = false;
        for (const std::pair<const std::string, std::unique_ptr<Scene>>& entry : mScenes)
        {
            Scene& scene = *entry.second;
            scene.mpLoader.reset();
            if (scene.mLoaded)
            {
                scene.onUnload();
                scene.mLoaded = false;
            }
        }
        unloadGlobal();
    }
}
