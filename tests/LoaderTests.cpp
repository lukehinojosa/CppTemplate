#include <doctest/doctest.h>

#include <atomic>
#include <chrono>
#include <thread>

#include <core/Threads.h>
#include <engine/Game.h>
#include <engine/Level.h>
#include <engine/Loader.h>
#include <engine/SceneManager.h>

namespace
{
    void sleepFor(int milliseconds)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
    }

    // Waits for a gate before it's loaded
    class SlowScene : public engine::Scene
    {
    public:
        void onPrepare(engine::Loader& loader) override
        {
            prepared++;
            const auto wait = [this]
            {
                for (int i = 0; i < 5000 && !isOpen; i++)
                {
                    sleepFor(1);
                }
                return true;
            };
            loader.run("gate", wait);
        }
        void onLoad() override { wasReady = isOpen; }
        void onUpdate(double, double) override { updates++; }

        std::atomic<bool> isOpen = false;
        bool wasReady = false;
        int prepared = 0;
        int updates = 0;
    };

    class PlainScene : public engine::Scene
    {
    public:
        void onEnter() override { entered++; }
        void onUpdate(double, double) override { progress = getScenes().getLoadingProgress(); }
        int entered = 0;
        float progress = -1.0f;
    };

    struct Fixture
    {
        Fixture() { scenes.switchTo("title"); }

        engine::Game game;
        engine::SceneManager scenes{ game };
        PlainScene& title = *scenes.add<PlainScene>("title");
        PlainScene& loading = *scenes.add<PlainScene>("loading");
        SlowScene& level = *scenes.add<SlowScene>("level");

        void run(int frames)
        {
            for (int i = 0; i < frames; i++)
            {
                scenes.beginFrame(0.05);
                scenes.update(0.05, 0.0);
            }
        }

        // Until the scene is on, with time for its file to be read
        [[nodiscard]] bool waitFor(const engine::Scene& scene)
        {
            for (int i = 0; i < 2000 && scenes.getCurrent() != &scene; i++)
            {
                run(1);
                sleepFor(1);
            }
            return scenes.getCurrent() == &scene;
        }
    };
}

TEST_CASE("A loader works on other threads, then finishes on this one a piece at a time")
{
    engine::Loader loader;
    CHECK(loader.isDone());
    CHECK(loader.getProgress() == 1.0f);
    std::atomic<int> worked = 0;
    std::atomic<bool> wasOnMain = false;
    int finished = 0;
    for (int i = 0; i < 12; i++)
    {
        const auto work = [&worked, &wasOnMain]
        {
            wasOnMain = wasOnMain || core::isMainThread();
            worked++;
            return true;
        };
        const auto finish = [&finished]
        {
            finished++;
            return finished % 3 == 0;
        };
        loader.run("job", work, finish);
    }
    CHECK_FALSE(loader.isDone());
    float last = 0.0f;
    for (int i = 0; i < 5000 && !loader.isDone(); i++)
    {
        loader.update(0.0);
        CHECK(loader.getProgress() >= last);
        last = loader.getProgress();
        sleepFor(1);
    }
    CHECK(loader.isDone());
    CHECK(worked == 12);
    CHECK(finished == 36);
    CHECK_FALSE(wasOnMain);
    CHECK(loader.getMissing().empty());
}

TEST_CASE("A loader says what it couldn't read and carries on")
{
    engine::Loader loader;
    engine::Level level;
    engine::Level missing;
    engine::Image image;
    loader.load(missing, "nowhere.glb");
    loader.load(image, "nowhere.png");
    loader.load(level, PLAYGROUND_LEVEL);
    loader.finishAll();
    CHECK(loader.isDone());
    CHECK(loader.getMissing().size() == 2);
    CHECK(image.isEmpty());
    CHECK_FALSE(level.getObjects().empty());
    CHECK(missing.getObjects().empty());
}

TEST_CASE("Letting go of a loader early leaves the rest unread")
{
    std::atomic<int> started = 0;
    {
        engine::Loader loader;
        for (int i = 0; i < 100; i++)
        {
            const auto work = [&started]
            {
                started++;
                sleepFor(5);
                return true;
            };
            loader.run("slow", work);
        }
        sleepFor(5);
    }
    CHECK(started < 100);
}

TEST_CASE("Without a loading scene the one before carries on until the next is ready")
{
    Fixture f;
    f.run(2);
    f.scenes.switchTo("level", engine::SceneTransition::fade(0.2f));
    f.run(20);
    CHECK(f.scenes.getCurrent() == &f.title);
    CHECK(f.scenes.getFadeAmount() == 0.0f);
    CHECK(f.scenes.isTransitioning());
    CHECK(f.title.progress < 1.0f);
    f.level.isOpen = true;
    CHECK(f.waitFor(f.level));
    CHECK(f.level.wasReady);
    CHECK(f.level.prepared == 1);
}

TEST_CASE("A loading scene shows until the next one is ready, and not only for a moment")
{
    Fixture f;
    f.scenes.setLoadingScene("loading", 0.5f);
    f.run(2);
    f.scenes.switchTo("level", engine::SceneTransition::fade(0.2f));
    CHECK(f.waitFor(f.loading));
    f.level.isOpen = true;
    sleepFor(20);
    f.run(6);
    CHECK(f.scenes.getCurrent() == &f.loading);
    CHECK(f.waitFor(f.level));
    f.run(5);
    CHECK_FALSE(f.scenes.isTransitioning());
    // It stays loaded, so the next time there's nothing to wait for
    f.scenes.switchTo("title");
    f.run(1);
    f.scenes.switchTo("level");
    f.run(1);
    CHECK(f.scenes.getCurrent() == &f.level);
    CHECK(f.loading.entered == 1);
}

TEST_CASE("A scene prepared early needs no loading scene")
{
    Fixture f;
    f.scenes.setLoadingScene("loading");
    f.level.isOpen = true;
    f.scenes.prepare("level");
    for (int i = 0; i < 50; i++)
    {
        f.run(1);
        sleepFor(1);
    }
    f.scenes.switchTo("level");
    f.run(1);
    CHECK(f.scenes.getCurrent() == &f.level);
    CHECK(f.loading.entered == 0);
    CHECK(f.level.prepared == 1);
}
