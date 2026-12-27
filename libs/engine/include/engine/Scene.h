#pragma once

#include <any>
#include <memory>
#include <optional>
#include <string>
#include <type_traits>

#include "Camera.h"
#include "Color.h"
#include "ScreenLook.h"
#include "View.h"

namespace core
{
    class CallbackManager;
}

namespace objects
{
    class World;
}

namespace engine
{
    class AudioManager;
    class Game;
    class Gizmos;
    class Headset;
    class Bindings;
    class InputSystem;
    class Loader;
    class SavedValues;
    class SceneManager;
    class Settings;
    struct GameConfig;
    struct Quality;

    // How a switch looks: fade to a colour, swap scenes while the screen is covered, then fade back in
    struct SceneTransition
    {
        float fadeOutSeconds = 0.0f;
        float fadeInSeconds = 0.0f;
        Color color = BLACK;

        static SceneTransition fade(float seconds, Color color = BLACK) { return SceneTransition{ seconds / 2, seconds / 2, color }; }
    };

    // One screen of a game, such as a title menu, a level, or a pause menu. Add it to the game's SceneManager, which
    // calls these hooks while the scene is on its stack.
    class Scene
    {
    public:
        Scene();
        virtual ~Scene();

        // Before onLoad(), while whatever came before still shows, or a loading screen: ask for what the scene needs, and it's
        // read in the background. It's all there by the time of onLoad(). Don't play or draw anything yet.
        virtual void onPrepare(Loader& /*loader*/) {}

        // Once, the first time the scene is entered: load textures and models here rather than in the constructor
        virtual void onLoad() {}

        // Once, before the window closes, if the scene was loaded: free anything on the GPU here
        virtual void onUnload() {}

        // The scene file it's made from, empty for those that aren't, and having it be made from another before it's loaded
        virtual std::string getFile() const { return {}; }
        virtual void setFile(const std::string& /*file*/) {}

        // Each time the scene joins or leaves the stack
        virtual void onEnter() {}
        virtual void onExit() {}

        // When another scene is pushed on top of this one, and when that scene is popped
        virtual void onPause() {}
        virtual void onResume() {}

        // Every scene on the stack; see Game::onOriginMoved()
        virtual void onOriginMoved(Vector3 /*by*/) {}

        // Only the scene on top of the stack updates
        virtual void onFixedUpdate(double /*dt*/) {}
        virtual void onUpdate(double /*frameDt*/, double /*alpha*/) {}

        // Called for the top scene, and for the scenes under it while the ones above are overlays
        virtual void onRenderOffscreen() {}

        // The views the 3D scene is drawn into; see Game::onArrangeViews()
        virtual void onArrangeViews(ViewList& /*views*/) {}

        // Once for each view, so only draw here; getView() is the one being drawn
        virtual void onDraw3D() {}
        virtual void onDraw2D() {}

        // Only the top scene draws GUI, so windows from a paused scene can't be clicked
        virtual void onGui() {}

        // An overlay, such as a pause menu, leaves the scenes under it drawn though not updated
        [[nodiscard]] virtual bool isOverlay() const { return false; }

        // The objects it's made of, for the editor to look into, or null when it isn't made of any; see objects::WorldScene
        virtual objects::World* getWorld() { return nullptr; }

        const std::string& getName() const { return mName; }
        [[nodiscard]] bool isLoaded() const { return mLoaded; }

        // The value given to switchTo() or push() the last time this scene was entered, set before onLoad() and
        // onEnter(). Empty when none was given; a new entry replaces it, while resuming after a pop keeps it.
        const std::any& getParameter() const { return mParameter; }
        [[nodiscard]] bool hasParameter() const { return mParameter.has_value(); }

        // The value as a T, or fallback when there is none or it's another type. A string literal reads as std::string.
        template <typename T>
        T getParameter(T fallback) const
        {
            if (const T* pValue = std::any_cast<T>(&mParameter))
            {
                return *pValue;
            }
            if constexpr (std::is_same_v<T, std::string>)
            {
                if (const char* const* pText = std::any_cast<const char*>(&mParameter))
                {
                    return std::string(*pText);
                }
            }
            return fallback;
        }

        // Null when there is no value of that type; for values too large or awkward to copy
        template <typename T>
        [[nodiscard]] const T* findParameter() const
        {
            return std::any_cast<T>(&mParameter);
        }

    protected:
        // Valid once the scene has been added to a SceneManager
        Game& getGame() const { return *mpGame; }
        SceneManager& getScenes() const { return *mpManager; }

        // Shortcuts for the same calls on getScenes(), so a scene can change screens without including SceneManager.h
        void switchTo(const std::string& name, SceneTransition transition = {}) const;
        void switchTo(const std::string& name, std::any value, SceneTransition transition = {}) const;
        void push(const std::string& name, std::any value = {}) const;
        void pop() const;
        Camera3D& getCamera() const;
        // Colours just as they were painted, over this one, as flat games want. Or as they usually are, when it's given none.
        void showFlat(std::optional<Color> background) const;
        // How the picture looks from now on, as Game::getLook()
        void showLook(const ScreenLook& look) const;
        const View& getView() const;
        // See those in Game
        View getMainView() const;
        View getWholeView() const;
        ViewList getDrawnViews() const;
        InputSystem& getInput() const;
        Bindings& getBindings() const;
        Headset& getHeadset() const;
        AudioManager& getAudio() const;
        Gizmos& getGizmos() const;
        core::CallbackManager& getCallbacks() const;
        const GameConfig& getConfig() const;
        Settings& getSettings() const;
        SavedValues& getSavedValues() const;
        const Quality& getQuality() const;
        void setQuality(const Quality& quality) const;
        double getTime() const;
        double getFixedDt() const;
        void requestQuit() const;

    private:
        friend class SceneManager;

        Game* mpGame = nullptr;
        SceneManager* mpManager = nullptr;
        std::string mName;
        std::any mParameter;
        std::unique_ptr<Loader> mpLoader; // From onPrepare() until onLoad()
        bool mLoaded = false;
    };
}
