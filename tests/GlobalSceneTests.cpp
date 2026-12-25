#include <doctest/doctest.h>

#include <memory>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <engine/Game.h>
#include <engine/Lighting.h>
#include <engine/SceneManager.h>
#include <engine/Storage.h>
#include <objects/GlobalScene.h>
#include <objects/Light.h>
#include <objects/World.h>

// What's there whichever scene is played
using objects::GameObject;
using objects::World;

namespace
{
    constexpr float STEP = 0.02f;
    constexpr const char* GLOBAL_FILE = "global_test.scene";

    // In the Global scene: keeps count, and hears of the others
    class Score : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "TestScore";

        int coins = 0;
        std::vector<std::string> told;

        void visit(objects::Properties& values) override { values("coins", coins); }
        void onStart() override { told.emplace_back("start"); }
        void onStop() override { told.emplace_back("stop"); }
        void onUpdate(float) override { told.emplace_back("update"); }
        void onLevelStart(World& level) override { told.push_back("level " + level.list().front()->getName()); }
        void onLevelEnd(World& level) override { told.push_back("end " + level.list().front()->getName()); }

        std::vector<std::string> take()
        {
            std::vector<std::string> taken = std::move(told);
            told.clear();
            return taken;
        }
    };
    const objects::AddComponent<Score> SCORE;

    // In a level: adds to it as it starts and as it goes
    class Coin : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "TestCoin";

        objects::Reference<Score> score;

        void visit(objects::Properties& values) override { values("score", score); }
        void onStart() override
        {
            if (Score* pScore = score.get(getWorld()))
            {
                pScore->coins++;
                pScore->told.emplace_back("coin");
            }
        }
        void onStop() override
        {
            if (Score* pScore = getWorld().findComponent<Score>())
            {
                pScore->told.emplace_back("coin gone");
            }
        }
    };
    const objects::AddComponent<Coin> COIN;

    using Log = std::vector<std::string>;

    [[nodiscard]] bool isSame(const Log& log, const Log& other)
    {
        std::string all;
        for (const std::string& line : log)
        {
            all += line + ", ";
        }
        INFO(all);
        CHECK(log.size() == other.size());
        return log == other;
    }

    struct Levels
    {
        World global;
        World level;
        Score& score = global.add("Score").add<Score>();

        Levels()
        {
            level.add("Cave").add<Coin>().score = score;
            level.setGlobal(&global);
        }
    };

    // A scene of objects without anything to draw them with
    class PlainScene : public engine::Scene
    {
    public:
        World world;

        World* getWorld() override { return &world; }
        void onEnter() override
        {
            world.setGlobal(getScenes().getGlobal()->getWorld());
            world.start();
        }
        void onExit() override { world.stop(); }
        void onUpdate(double dt, double alpha) override { world.update((float)dt, (float)alpha); }
    };
}

TEST_CASE("a level reaches what's Global, and not the other way round")
{
    Levels f;
    GameObject& cave = *f.level.getRoots().front();
    CHECK(cave.get<Coin>()->score.get(f.level) == &f.score);
    CHECK(f.level.findComponent<Score>() == &f.score);
    CHECK(f.global.findComponent<Coin>() == nullptr);
    CHECK(objects::findIn(f.global, cave.getId()) == nullptr);
    // Its own come first
    Score& own = cave.add<Score>();
    CHECK(f.level.findComponent<Score>() == &own);
    // One that isn't linked has nothing
    f.level.setGlobal(nullptr);
    CHECK(cave.get<Coin>()->score.get(f.level) == nullptr);
}

TEST_CASE("the Global scene is told of a level before anything in it starts, and before it goes")
{
    Levels f;
    f.global.start();
    f.global.update(STEP, 0.0f);
    CHECK(isSame(f.score.take(), Log{ "start", "update" }));
    CHECK(f.global.getLevel() == nullptr);
    f.level.start();
    f.level.update(STEP, 0.0f);
    CHECK(isSame(f.score.take(), Log{ "level Cave", "coin" }));
    CHECK(f.global.getLevel() == &f.level);
    f.level.update(STEP, 0.0f);
    CHECK(f.score.take().empty());
    f.level.stop();
    CHECK(isSame(f.score.take(), Log{ "end Cave", "coin gone" }));
    CHECK(f.global.getLevel() == nullptr);
    // What it counted is still there for the next
    f.level.start();
    f.level.update(STEP, 0.0f);
    CHECK(f.score.coins == 2);
    f.level.stop();
    f.global.stop();
    CHECK(f.score.told.back() == "stop");
}

TEST_CASE("what's Global has started by the time a level hears of it, even when both begin at once")
{
    Levels f;
    f.global.start();
    f.level.start();
    f.level.update(STEP, 0.0f);
    CHECK(isSame(f.score.take(), Log{ "start", "level Cave", "coin" }));
    f.level.stop();
    f.global.stop();
}

TEST_CASE("a level's own sun wins over the Global one")
{
    Levels f;
    objects::Light& weak = f.global.add("Sun").add<objects::Light>();
    weak.kind = objects::Light::Kind::SUN;
    weak.intensity = 0.25f;
    engine::Lighting lighting;
    f.level.light(lighting, {});
    const float dim = lighting.sun.intensity;
    objects::Light& sun = f.level.add("Sun").add<objects::Light>();
    sun.kind = objects::Light::Kind::SUN;
    sun.intensity = 0.75f;
    f.level.light(lighting, {});
    CHECK(lighting.sun.intensity > dim);
}

TEST_CASE("a Global scene is made from its file, and lasts from one scene to the next")
{
    World file;
    Score& kept = file.add("Score").add<Score>();
    kept.coins = 5;
    const objects::Id id = kept.getId();
    REQUIRE(engine::writeText(GLOBAL_FILE, file.save().write()));

    engine::Game game;
    engine::SceneManager scenes(game);
    PlainScene& cave = *scenes.add<PlainScene>("cave");
    PlainScene& hill = *scenes.add<PlainScene>("hill");
    for (PlainScene* pScene : { &cave, &hill })
    {
        pScene->world.add(pScene == &cave ? "Cave" : "Hill").add<Coin>().score.id = id;
    }
    objects::GlobalScene::bring(scenes, "");
    CHECK(scenes.getGlobal() == nullptr);
    objects::GlobalScene::bring(scenes, GLOBAL_FILE);
    engine::Scene* pGlobal = scenes.getGlobal();
    REQUIRE(pGlobal != nullptr);
    objects::GlobalScene::bring(scenes, GLOBAL_FILE);
    CHECK(scenes.getGlobal() == pGlobal);

    const auto run = [&scenes]()
    {
        scenes.beginFrame(STEP);
        scenes.fixedUpdate(STEP);
        scenes.update(STEP, 0.0);
    };
    scenes.switchTo("cave");
    run();
    Score* pScore = pGlobal->getWorld()->findComponent<Score>();
    REQUIRE(pScore != nullptr);
    CHECK(pScore->coins == 6);
    scenes.switchTo("hill");
    run();
    CHECK(pScore->coins == 7);
    CHECK(pGlobal->getWorld()->getLevel() == &hill.world);
    scenes.unloadAll();
    CHECK(pGlobal->getWorld()->getCount() == 0);
    CHECK(pGlobal->getWorld()->getLevel() == nullptr);
}
