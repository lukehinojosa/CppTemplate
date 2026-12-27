#include "engine/Scene.h"

#include <utility>

#include "core/Assert.h"
#include "engine/Game.h"
#include "engine/Loader.h"
#include "engine/SceneManager.h"

namespace engine
{
    Scene::Scene() = default;
    Scene::~Scene() = default;

    Camera3D& Scene::getCamera() const
    {
        return mpGame->getCamera();
    }

    void Scene::showFlat(std::optional<Color> background) const
    {
        CORE_ASSERT(mpGame != nullptr);
        mpGame->getLook().isExact = background.has_value();
        mpGame->setBackground(background);
    }

    void Scene::showLook(const ScreenLook& look) const
    {
        CORE_ASSERT(mpGame != nullptr);
        mpGame->getLook() = look;
    }

    const View& Scene::getView() const
    {
        return mpGame->getView();
    }

    View Scene::getMainView() const
    {
        return mpGame->getMainView();
    }

    View Scene::getWholeView() const
    {
        return mpGame->getWholeView();
    }

    ViewList Scene::getDrawnViews() const
    {
        return mpGame->getDrawnViews();
    }

    InputSystem& Scene::getInput() const
    {
        return mpGame->getInput();
    }

    Headset& Scene::getHeadset() const
    {
        return mpGame->getHeadset();
    }

    AudioManager& Scene::getAudio() const
    {
        return mpGame->getAudio();
    }

    Gizmos& Scene::getGizmos() const
    {
        return mpGame->getGizmos();
    }

    Bindings& Scene::getBindings() const
    {
        CORE_ASSERT(mpGame != nullptr);
        return mpGame->getBindings();
    }

    core::CallbackManager& Scene::getCallbacks() const
    {
        return mpGame->getCallbacks();
    }

    const GameConfig& Scene::getConfig() const
    {
        return mpGame->getConfig();
    }

    Settings& Scene::getSettings() const
    {
        return mpGame->getSettings();
    }

    SavedValues& Scene::getSavedValues() const
    {
        CORE_ASSERT(mpGame != nullptr);
        return mpGame->getSavedValues();
    }

    const Quality& Scene::getQuality() const
    {
        return mpGame->getQuality();
    }

    void Scene::setQuality(const Quality& quality) const
    {
        mpGame->setQuality(quality);
    }

    double Scene::getTime() const
    {
        return mpGame->getTime();
    }

    double Scene::getFixedDt() const
    {
        return mpGame->getFixedDt();
    }

    void Scene::requestQuit() const
    {
        mpGame->requestQuit();
    }

    void Scene::switchTo(const std::string& name, SceneTransition transition) const
    {
        mpManager->switchTo(name, transition);
    }

    void Scene::switchTo(const std::string& name, std::any value, SceneTransition transition) const
    {
        mpManager->switchTo(name, std::move(value), transition);
    }

    void Scene::push(const std::string& name, std::any value) const
    {
        mpManager->push(name, std::move(value));
    }

    void Scene::pop() const
    {
        mpManager->pop();
    }
}
