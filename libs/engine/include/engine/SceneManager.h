#pragma once

#include <any>
#include <deque>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Color.h"
#include "Scene.h"

namespace engine
{
    // Owns a game's scenes by name and runs a stack of them: the top one updates, and overlays let the ones under
    // them show. Changes wait for the start of the next frame, so a scene is never swapped out halfway through its
    // own hooks. Game calls the per-frame functions; games only add scenes and ask for changes.
    class SceneManager
    {
    public:
        explicit SceneManager(Game& game) : mGame(game) {}
        SceneManager(const SceneManager&) = delete;
        SceneManager& operator=(const SceneManager&) = delete;

        // Names must be unique: adding one twice, or a null scene, is refused and gives null
        Scene* add(const std::string& name, std::unique_ptr<Scene> pScene);

        template <typename T, typename... Args>
        T* add(const std::string& name, Args&&... args)
        {
            return static_cast<T*>(add(name, std::make_unique<T>(std::forward<Args>(args)...)));
        }

        [[nodiscard]] bool has(const std::string& name) const { return mScenes.count(name) > 0; }
        [[nodiscard]] Scene* find(const std::string& name) const;

        // Replaces the whole stack with this scene. The value, of any type, reaches it through Scene::getParameter().
        void switchTo(const std::string& name, SceneTransition transition = {});
        void switchTo(const std::string& name, std::any value, SceneTransition transition = {});

        // Before the first frame: has the game start with a scene file, whatever it was going to start with. Uses the scene
        // that's made from it, or else has one of the others be. False when none of them come from files.
        [[nodiscard]] bool startWith(const std::string& file);

        // Puts a scene on top, pausing the one below, and takes it off again
        void push(const std::string& name, std::any value = {});
        void pop();

        // Shows this scene while another one's files are read, if that takes any longer than fading out. It's entered each
        // time, for at least this long so it doesn't just flash by, and it mustn't need much loading itself. Without one,
        // the scene that's leaving carries on until the next is ready. ui::LoadingScreen is a ready-made one.
        void setLoadingScene(const std::string& name, float leastSeconds = 0.6f);
        // Starts reading a scene's files early, such as the first level's during the title screen
        void prepare(const std::string& name);
        // From 0 to 1, for what the loading scene is waiting for
        float getLoadingProgress() const;

        // One that's there alongside whichever is on the stack: entered before the next of them, and then updated every frame,
        // also while others load or are paused. What it draws goes over the lowest scene that shows and under those on top of it.
        void setGlobal(std::unique_ptr<Scene> pScene);
        // Null when there's none
        [[nodiscard]] Scene* getGlobal() const { return mpGlobal.get(); }

        [[nodiscard]] Scene* getCurrent() const { return mStack.empty() ? nullptr : mStack.back(); }
        std::size_t getDepth() const { return mStack.size(); }
        [[nodiscard]] bool isTransitioning() const { return mFade != FadeState::None || !mRequests.empty() || mIsWaiting; }

        // How much of the screen the fade covers, from 0 to 1
        float getFadeAmount() const;
        // The fade's colour, as see-through as it is right now
        Color getFadeColor() const;

        // Advances any fade and applies the changes asked for since last frame, before any scene hook runs
        void beginFrame(double frameDt);
        void fixedUpdate(double dt);
        void update(double frameDt, double alpha);
        void moveOrigin(Vector3 by);
        void renderOffscreen();
        void arrangeViews(ViewList& views);
        void draw3D();
        void draw2D();
        void gui();
        void drawTransition() const;

        // Exits every scene on the stack and unloads every loaded one; Game calls this before closing the window
        void unloadAll();

    private:
        enum class RequestType
        {
            Switch,
            Push,
            Pop
        };

        struct Request
        {
            RequestType type = RequestType::Switch;
            std::string name;
            SceneTransition transition;
            std::any value;
        };

        enum class FadeState
        {
            None,
            Out,
            In
        };

        void applyRequests();
        void start(const Request& request);
        // The same for the scene and the global one, which has to be there first
        [[nodiscard]] bool isPrepared(Scene& scene);
        // Asks the scene what it needs, unless that has been done. False while there's some of it left to read.
        [[nodiscard]] bool isRead(Scene& scene);
        void load(Scene& scene);
        void enterGlobal();
        void unloadGlobal();
        // Until the scene that mWaitingFor wants can be shown
        void startWaiting(const Request& request);
        void keepWaiting();
        void updateLoaders();
        void showLoadingScene();
        void updateFade(float seconds);
        void startFadeOut(const Request& request);
        void apply(const Request& request);
        void applySwitch(const Request& request);
        void applyPush(const Request& request);
        void applyPop();
        void exitAll();
        void enter(Scene& scene, const std::any& value);
        void startFadeIn(const SceneTransition& transition);
        [[nodiscard]] bool known(const std::string& name, const char* pAction) const;

        // The lowest scene that's drawn: the top one, or further down while the ones above are overlays
        std::size_t firstVisible() const;
        // Those that are, from the lowest up, with the global one after that
        std::vector<Scene*> listVisible() const;

        Game& mGame;
        std::unique_ptr<Scene> mpGlobal; // Before the others, as they can still need it when they go
        std::map<std::string, std::unique_ptr<Scene>> mScenes;
        std::vector<Scene*> mStack;
        bool mIsGlobalIn = false;
        std::deque<Request> mRequests;

        FadeState mFade = FadeState::None;
        float mFadeTime = 0.0f;
        float mFadeDuration = 0.0f;
        Color mFadeColor = BLACK;
        Request mFadingSwitch;

        std::string mLoadingScene; // Empty when there's none
        float mLeastLoadingSeconds = 0.0f;
        float mLoadingSeconds = 0.0f; // How long it has been shown
        Request mWaitingFor;
        bool mIsWaiting = false;
    };
}
