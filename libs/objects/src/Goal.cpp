#include "objects/Goal.h"

#include <core/Assert.h>
#include <engine/SceneManager.h>

#include "objects/Canvas.h"
#include "objects/Control.h"
#include "objects/Element.h"
#include "objects/UsualEvents.h"
#include "objects/World.h"

namespace objects
{
    Goal::Goal()
    {
        reach = 0.0f;
        word = "Finish";
        CORE_ASSERT(!mIsWon);
    }

    void Goal::visit(Properties& values)
    {
        values("wins", starts, { .help = "When someone is there, when they use it, or only when it's told to", .choices = { STARTS.begin(), STARTS.end() } });
        need.visit(values, "needs", "What someone has to have to win, such as coins. It's a name that a Pickup counts.", *this);
        values("reach", reach, { .help = "How near they have to come", .unit = "m", .least = 0.0, .most = 1000.0, .isUsed = starts != Starts::TOLD });
        values("shown", isShown, { .help = "Has a menu come up, with the next level or this one again. Off, only what's done about Won happens." });
        values("says", says, { .help = "On that menu", .isUsed = isShown });
        values("goesTo", goesTo, { .help = "The scene that comes next, or none", .isUsed = isShown });
        values("word", word, { .help = "Shown beside the key to press", .isUsed = starts == Starts::USED });
        CORE_ASSERT(reach >= 0.0f);
    }

    void Goal::connect(Events& events)
    {
        Usable::connect(events);
        events.tells<Won>("Once");
        events.can("win", [this]() { win(); }, "Whatever it needs");
        CORE_ASSERT(events.getAll().size() < 100);
    }

    void Goal::onKeep(core::Snapshot& snapshot)
    {
        Usable::onKeep(snapshot);
        snapshot(mIsWon);
        CORE_ASSERT(hasObject());
    }

    void Goal::begin()
    {
        CORE_ASSERT(!mIsWon);
        if (pay())
        {
            win();
        }
    }

    void Goal::onFixedUpdate(float dt)
    {
        Usable::onFixedUpdate(dt);
        CORE_ASSERT(dt > 0.0f);
        if (starts == Starts::NEARBY && isNear() && !mIsWon)
        {
            begin();
        }
    }

    void Goal::win()
    {
        if (mIsWon)
        {
            return;
        }
        mIsWon = true;
        tell(Won{});
        isShown ? showMenu() : void();
        CORE_ASSERT(isWon());
    }

    void Goal::showMenu()
    {
        World& world = getWorld();
        const engine::SceneManager* pScenes = world.getServices().pScenes;
        const engine::Scene* pScene = pScenes != nullptr ? pScenes->getCurrent() : nullptr;
        GameObject& board = world.add("Won");
        Canvas& canvas = board.add<Canvas>();
        canvas.isMenu = true;
        canvas.pauses = true;
        canvas.closesWithBack = false;
        canvas.order = 100;
        GameObject& panel = world.add("Panel", &board);
        panel.add<Panel>().anchor = ui::Anchor::MIDDLE;
        Text& title = world.add("Title", &panel).add<Text>();
        title.text = says;
        title.style = "title";
        const auto addButton = [&world, &panel](const char* pLabel, const std::string& scene, const char* pStyle)
        {
            Button& button = world.add(pLabel, &panel).add<Button>();
            button.label = pLabel;
            button.goesTo = scene;
            button.style = pStyle;
        };
        if (!goesTo.empty())
        {
            addButton("Next", goesTo, "primary");
        }
        if (pScene != nullptr)
        {
            addButton("Play Again", pScene->getName(), goesTo.empty() ? "primary" : "button");
        }
        CORE_ASSERT(!panel.getChildren().empty());
        CORE_ASSERT(canvas.isOpenMenu());
    }
}
