#include <doctest/doctest.h>

#include <cmath>
#include <optional>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <objects/Canvas.h>
#include <objects/Control.h>
#include <objects/Element.h>
#include <objects/Link.h>
#include <objects/Theme.h>
#include <objects/Value.h>
#include <objects/World.h>

// Menus and on-screen displays made of objects
using core::Data;
using objects::Canvas;
using objects::CanvasFrame;
using objects::GameObject;
using objects::Value;
using objects::World;

namespace
{
    constexpr float STEP = 0.02f;
    constexpr engine::Vector2 SCREEN = { 2560.0f, 1440.0f };
    constexpr float SCALE = 2.0f;

    // Hears of buttons, and counts how often it's updated
    class Listener : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "TestListener";

        std::vector<std::string> clicked;
        int updates = 0;
        bool removesIt = false;

        void onClick(GameObject& button) override
        {
            clicked.push_back(button.getName());
            if (removesIt)
            {
                getWorld().remove(button);
            }
        }
        void onUpdate(float) override { updates++; }
    };
    const objects::AddComponent<Listener> LISTENER;

    template<typename T> T& addOne(World& world, const std::string& name, GameObject* pParent = nullptr)
    {
        return *static_cast<T*>(world.add(name, pParent).add(T::TYPE));
    }

    Canvas& addCanvas(World& world, const std::string& name)
    {
        if (world.findComponent<objects::Theme>() == nullptr)
        {
            addOne<objects::Theme>(world, "Theme").isStill = true;
        }
        return addOne<Canvas>(world, name);
    }

    CanvasFrame makeFrame() { return { .input = {}, .screen = SCREEN, .scale = SCALE }; }

    // A step of everything, with nothing asked of the canvases or something
    void step(World& world, const CanvasFrame& frame = makeFrame())
    {
        World* pGlobal = world.getGlobal();
        for (World* pWorld : { pGlobal, &world })
        {
            if (pWorld != nullptr)
            {
                pWorld->fixedUpdate(STEP);
            }
        }
        (pGlobal != nullptr ? *pGlobal : world).useCanvases(frame, STEP);
        for (World* pWorld : { pGlobal, &world })
        {
            if (pWorld != nullptr)
            {
                pWorld->update(STEP, 1.0f);
            }
        }
    }

    CanvasFrame pointAt(engine::Vector2 pixel, bool isDown)
    {
        CanvasFrame frame = makeFrame();
        frame.input.pointer = pixel;
        frame.input.isPointing = true;
        frame.input.isPointerDown = isDown;
        return frame;
    }

    engine::Rectangle areaOf(const Canvas& canvas, const objects::Component& element)
    {
        return canvas.findArea(element.getObject()).value_or(engine::Rectangle{});
    }

    engine::Vector2 middleOf(const Canvas& canvas, const objects::Component& element)
    {
        return ui::getCenter(areaOf(canvas, element));
    }

    void click(World& world, const Canvas& canvas, const objects::Component& button)
    {
        step(world, pointAt(middleOf(canvas, button), true));
        step(world, pointAt(middleOf(canvas, button), false));
    }

    const std::string& textOf(const Canvas& canvas, const objects::Element& element)
    {
        static const std::string NONE;
        return canvas.getKit() != nullptr && element.getNumber() != ui::ROOT ? canvas.getKit()->getText(element.getNumber()) : NONE;
    }
}

TEST_CASE("a canvas shows the objects inside it as they are by now")
{
    core::resetFailedAsserts();
    World world;
    Canvas& canvas = addCanvas(world, "HUD");
    objects::Panel& panel = addOne<objects::Panel>(world, "Panel", &canvas.getObject());
    panel.anchor = ui::Anchor::BOTTOM_RIGHT;
    panel.offset = { 20.0f, 10.0f };
    GameObject& group = world.add("Only a folder", &panel.getObject());
    objects::Text& coins = addOne<objects::Text>(world, "Coins", &group);
    coins.text = "{coins} of {coins.full}";
    objects::Bar& bar = addOne<objects::Bar>(world, "Bar", &panel.getObject());
    bar.value = "coins";
    Value& value = addOne<Value>(world, "Value");
    value.name = "coins";
    value.number = 3;
    value.full = 12;
    world.start();
    step(world);
    CHECK(textOf(canvas, coins) == "3 of 12");
    CHECK(canvas.getKit()->getValue(bar.getNumber()) == doctest::Approx(0.25f));
    const engine::Rectangle area = areaOf(canvas, panel);
    CHECK(area.x + area.width == doctest::Approx(SCREEN.x - 40.0f));
    CHECK(area.y + area.height == doctest::Approx(SCREEN.y - 20.0f));
    CHECK(areaOf(canvas, bar).y > areaOf(canvas, coins).y);
    CHECK(world.findOnCanvas(middleOf(canvas, coins)) == &coins.getObject());

    // Another between them, and then the first gone
    objects::Text& between = addOne<objects::Text>(world, "Between", &panel.getObject());
    REQUIRE(world.move(between.getObject(), &panel.getObject(), World::Keep::OWN_PLACE, 1));
    CHECK(world.setValue("coins", Data(6)));
    step(world);
    CHECK(textOf(canvas, coins) == "6 of 12");
    CHECK(areaOf(canvas, between).y > areaOf(canvas, coins).y);
    CHECK(areaOf(canvas, between).y < areaOf(canvas, bar).y);
    world.remove(group);
    step(world);
    CHECK(areaOf(canvas, between).y < areaOf(canvas, bar).y);
    CHECK(textOf(canvas, between) == "Text");

    // What has nothing to say isn't there
    world.remove(value.getObject());
    step(world);
    step(world);
    CHECK(areaOf(canvas, bar).width == 0.0f);
    canvas.getObject().setActive(false);
    step(world);
    canvas.getObject().setActive(true);
    canvas.hide();
    step(world);
    CHECK(canvas.isGone());
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("elements are only there while a value says so")
{
    core::resetFailedAsserts();
    World world;
    Canvas& canvas = addCanvas(world, "HUD");
    objects::Text& help = addOne<objects::Text>(world, "Help", &canvas.getObject());
    help.shownWhile = "lost";
    objects::Text& other = addOne<objects::Text>(world, "Other", &canvas.getObject());
    other.shownWhile = "!lost";
    Value& lost = addOne<Value>(world, "Lost");
    lost.name = "lost";
    lost.kind = Value::Kind::FLAG;
    world.start();
    step(world);
    CHECK(areaOf(canvas, help).width == 0.0f);
    CHECK(areaOf(canvas, other).width > 0.0f);
    CHECK(world.setValue("lost", Data(true)));
    step(world);
    step(world);
    CHECK(areaOf(canvas, help).width > 0.0f);
    CHECK(areaOf(canvas, other).width == 0.0f);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a button is heard of up to its canvas, and can take itself away")
{
    core::resetFailedAsserts();
    World world;
    Listener& outside = addOne<Listener>(world, "Outside");
    Canvas& canvas = addCanvas(world, "Menu");
    REQUIRE(world.move(canvas.getObject(), &outside.getObject()));
    canvas.getObject().add<Listener>();
    objects::Button& play = addOne<objects::Button>(world, "Play", &canvas.getObject());
    objects::Button& quit = addOne<objects::Button>(world, "Quit", &canvas.getObject());
    quit.anchor = ui::Anchor::MIDDLE;
    quit.usableWhile = "can_quit";
    Listener& beside = play.getObject().add<Listener>();
    Value& presses = addOne<Value>(world, "Presses");
    objects::Link& link = play.getObject().add<objects::Link>(); // Without any code
    link.event = "Clicked";
    link.to = presses.getObject();
    link.does = "Value.add";
    link.with = "1";
    world.start();
    step(world);
    click(world, canvas, play);
    CHECK(play.isClicked());
    CHECK(presses.number == 1.0);
    CHECK(beside.clicked == std::vector<std::string>{ "Play" });
    Listener& onCanvas = *canvas.getObject().get<Listener>();
    CHECK(onCanvas.clicked.size() == 1);
    CHECK(outside.clicked.empty());
    step(world);
    CHECK_FALSE(play.isClicked());
    click(world, canvas, quit); // Which can't be used
    CHECK(onCanvas.clicked.size() == 1);
    onCanvas.removesIt = true;
    click(world, canvas, play);
    CHECK(world.find("Play") == nullptr);
    CHECK(onCanvas.clicked.size() == 2);
    step(world);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("only the topmost open menu gets the keys, and what's under it nothing")
{
    core::resetFailedAsserts();
    World world;
    Canvas& hud = addCanvas(world, "HUD");
    objects::Button& below = addOne<objects::Button>(world, "Below", &hud.getObject());
    below.anchor = ui::Anchor::BOTTOM;
    Canvas& pause = addCanvas(world, "Pause");
    pause.isShown = false;
    pause.isMenu = true;
    pause.pauses = true;
    pause.opensWithStart = true;
    pause.order = 1;
    objects::Button& more = addOne<objects::Button>(world, "More", &pause.getObject());
    Canvas& settings = addCanvas(world, "Settings");
    settings.isShown = false;
    settings.isMenu = true;
    settings.order = 2;
    objects::Button& done = addOne<objects::Button>(world, "Done", &settings.getObject());
    done.closes = true;
    done.anchor = ui::Anchor::MIDDLE;
    more.opens = settings;
    Listener& listener = addOne<Listener>(world, "Listener");
    world.start();
    step(world);
    CHECK(world.findOpenMenu() == nullptr);
    click(world, hud, below);
    CHECK(below.isClicked());

    CanvasFrame start = makeFrame();
    start.isStarting = true;
    start.input.isGoingBack = true; // As Escape is both
    step(world, start);
    CHECK(world.findOpenMenu() == &pause);
    CHECK(world.isPaused());
    const int updates = listener.updates;
    step(world);
    CHECK(listener.updates == updates);
    click(world, hud, below);
    CHECK_FALSE(below.isClicked());
    click(world, pause, more);
    CHECK(world.findOpenMenu() == &settings);
    step(world);
    CHECK_FALSE(world.isPaused()); // As that one doesn't
    step(world);
    click(world, pause, more);
    CHECK_FALSE(more.isClicked());
    step(world, start); // Back out of the topmost only
    CHECK(world.findOpenMenu() == &pause);
    click(world, pause, more);
    step(world);
    click(world, settings, done);
    CHECK(world.findOpenMenu() == &pause);
    step(world, start);
    CHECK(world.findOpenMenu() == nullptr);
    CHECK(world.isPaused()); // Still, so that nothing else hears what closed it
    step(world);
    CHECK_FALSE(world.isPaused());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("settings show and change the value they're tied to")
{
    core::resetFailedAsserts();
    World world;
    Canvas& canvas = addCanvas(world, "Settings");
    canvas.isMenu = true;
    GameObject& panel = addOne<objects::Panel>(world, "Panel", &canvas.getObject()).getObject();
    objects::Slider& slider = addOne<objects::Slider>(world, "Volume", &panel);
    slider.range = { 0.0f, 10.0f, 1.0f };
    slider.size = { 300.0f, 0.0f };
    slider.tiedTo = "volume";
    objects::Switch& wind = addOne<objects::Switch>(world, "Wind", &panel);
    wind.tiedTo = "wind";
    objects::Picker& level = addOne<objects::Picker>(world, "Level", &panel);
    level.options = { "Easy", "Hard" };
    level.tiedTo = "level";
    objects::Switch& free = addOne<objects::Switch>(world, "Free", &panel);
    Value& volume = addOne<Value>(world, "Volume value");
    volume.name = "volume";
    volume.number = 4;
    Value& windy = addOne<Value>(world, "Wind value");
    windy.name = "wind";
    windy.kind = Value::Kind::FLAG;
    Value& chosen = addOne<Value>(world, "Level value");
    chosen.name = "level";
    chosen.kind = Value::Kind::TEXT;
    chosen.text = "Hard";
    world.start();
    step(world);
    CHECK(canvas.getKit()->getValue(slider.getNumber()) == 4.0f);
    CHECK(level.choice == 1);
    click(world, canvas, wind);
    CHECK(windy.isYes);
    CHECK(wind.isChanged());
    click(world, canvas, level); // Round to the first
    CHECK(chosen.text == "Easy");
    click(world, canvas, free);
    CHECK(free.isYes);
    CHECK(volume.number == 4.0);
    const engine::Rectangle track = areaOf(canvas, slider);
    step(world, pointAt({ track.x + track.width - 4.0f, track.y + track.height - 10.0f }, true));
    CHECK(volume.number == 10.0);
    CHECK(world.setValue("volume", Data(2.0)));
    step(world);
    step(world);
    CHECK(canvas.getKit()->getValue(slider.getNumber()) == 2.0f);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a canvas in the world is used from where it's seen")
{
    core::resetFailedAsserts();
    World world;
    Canvas& sign = addCanvas(world, "Sign");
    sign.place = Canvas::Place::WORLD;
    sign.area = { 200.0f, 100.0f };
    sign.width = 2.0f;
    sign.getObject().setPosition({ 0.0f, 1.0f, -3.0f });
    objects::Button& button = addOne<objects::Button>(world, "Button", &sign.getObject());
    button.anchor = ui::Anchor::TOP_RIGHT;
    button.size = { 100.0f, 50.0f }; // The quarter at the top right
    world.start();
    const auto aimAt = [](engine::Vector3 from, engine::Vector3 to, bool isDown)
    {
        CanvasFrame frame = makeFrame();
        frame.eye = from;
        CHECK(frame.aims.push({ .ray = { from, to - from }, .isDown = isDown }));
        return frame;
    };
    const auto press = [&world, &aimAt](engine::Vector3 from, engine::Vector3 to)
    {
        step(world, aimAt(from, to, true));
        step(world, aimAt(from, to, false));
    };
    step(world);
    press({ 0.0f, 1.0f, 0.0f }, { 0.5f, 1.25f, -3.0f });
    CHECK(button.isClicked());
    press({ 0.0f, 1.0f, 0.0f }, { -0.5f, 1.25f, -3.0f });
    CHECK_FALSE(button.isClicked());
    press({ 0.0f, 1.0f, -6.0f }, { 0.5f, 1.25f, -3.0f }); // From behind
    CHECK_FALSE(button.isClicked());
    step(world, aimAt({ 0.0f, 1.0f, 0.0f }, { 0.5f, 1.25f, -3.0f }, true));
    step(world, aimAt({ 0.0f, 1.0f, 0.0f }, { 5.0f, 1.25f, -3.0f }, true));
    step(world, aimAt({ 0.0f, 1.0f, 0.0f }, { 5.0f, 1.25f, -3.0f }, false)); // Let go somewhere else
    CHECK_FALSE(button.isClicked());

    // Turned a quarter, and then towards whoever looks
    sign.getObject().setAngles({ 0.0f, 90.0f, 0.0f });
    press({ 3.0f, 1.0f, -3.0f }, { 0.0f, 1.25f, -3.5f });
    CHECK(button.isClicked());
    press({ 0.0f, 1.0f, 0.0f }, { 0.5f, 1.25f, -3.0f });
    CHECK_FALSE(button.isClicked());
    sign.facesPlayer = true;
    press({ 0.0f, 1.0f, 0.0f }, { 0.5f, 1.25f, -3.0f });
    CHECK(button.isClicked());
    engine::Box box;
    CHECK(sign.findBox(box));
    CHECK(box.highest.y == doctest::Approx(0.5f));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("levels use the Global scene's theme and canvases, and say which they want")
{
    core::resetFailedAsserts();
    World global;
    Canvas& hud = addCanvas(global, "HUD");
    objects::Text& score = addOne<objects::Text>(global, "Score", &hud.getObject());
    score.text = "{score}";
    Canvas& map = addCanvas(global, "Map");
    map.isShown = false;
    Canvas& pause = addCanvas(global, "Pause");
    pause.isShown = false;
    pause.isMenu = true;
    pause.pauses = true;
    Listener& always = addOne<Listener>(global, "Always");
    World level;
    level.setGlobal(&global);
    Value& points = addOne<Value>(level, "Points");
    points.name = "score";
    points.number = 7;
    objects::Canvases& wants = addOne<objects::Canvases>(level, "Wants");
    wants.shown = { map };
    wants.hidden = { hud };
    Canvas& sign = addOne<Canvas>(level, "Sign");
    addOne<objects::Text>(level, "Text", &sign.getObject());
    Listener& listener = addOne<Listener>(level, "Listener");
    global.start();
    level.start();
    step(level);
    step(level);
    CHECK(&level.getTheme() == &global.getTheme());
    CHECK(sign.getKit() != nullptr);
    CHECK(map.isShown);
    CHECK_FALSE(hud.isShown);
    hud.show();
    step(level);
    CHECK(textOf(hud, score) == "7");
    pause.show();
    step(level);
    CHECK(level.isPaused());
    CHECK_FALSE(global.isPaused());
    CHECK(level.findOpenMenu() == &pause);
    const int updates = listener.updates;
    const int others = always.updates;
    step(level);
    CHECK(listener.updates == updates);
    CHECK(always.updates == others + 1);
    pause.hide();
    step(level);
    CHECK(listener.updates > updates);
    level.stop();
    CHECK_FALSE(map.isShown);
    CHECK(hud.isShown);
    global.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("before anything plays a canvas is seen as it will start")
{
    core::resetFailedAsserts();
    World world;
    Canvas& canvas = addOne<Canvas>(world, "HUD"); // Without a theme
    objects::Text& text = addOne<objects::Text>(world, "Text", &canvas.getObject());
    text.text = "{coins} of {none}";
    text.shownWhile = "never";
    Value& value = addOne<Value>(world, "Value");
    value.name = "coins";
    value.number = 3;
    world.settleCanvases(SCREEN, SCALE);
    CHECK(textOf(canvas, text) == "3 of {none}");
    CHECK(areaOf(canvas, text).width > 0.0f);
    CHECK(world.findOnCanvas(middleOf(canvas, text)) == &text.getObject());
    CHECK(world.findOnCanvas({ SCREEN.x - 10.0f, SCREEN.y - 10.0f }) == nullptr);
    text.getObject().setActive(false);
    world.settleCanvases(SCREEN, SCALE);
    CHECK(areaOf(canvas, text).width == 0.0f);

    // Where it is decides nothing, so that isn't shown, and all of it is kept in files
    objects::Properties values;
    text.getObject().visit(values);
    CHECK_FALSE(values.find("position")->hints.isUsed);
    objects::Properties own;
    text.visit(own);
    CHECK(own.find("anchor")->hints.isUsed);
    CHECK_FALSE(own.find("share")->hints.isUsed);
    canvas.place = Canvas::Place::WORLD;
    canvas.order = 4;
    World copy;
    REQUIRE(copy.load(world.save()).isOk());
    const Canvas* pCopy = copy.findComponent<Canvas>();
    REQUIRE(pCopy != nullptr);
    CHECK(pCopy->place == Canvas::Place::WORLD);
    CHECK(pCopy->order == 4);
    CHECK(core::getNumFailedAsserts() == 0);
}
