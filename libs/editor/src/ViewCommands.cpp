#include <array>
#include <utility>

#include <imgui.h>

#include <core/Assert.h>
#include <objects/Property.h>

#include "SceneWindow.h"
#include "editor/Editor.h"

// Commands for the Scene window: what its handles do, and where it's seen from
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;
        using engine::Vector3;

        struct Side
        {
            const char* pName = nullptr;
            const char* pMenu = nullptr;
            SceneCamera::Facing facing;
        };

        constexpr std::array<Side, 6> SIDES = { {
            { "top", "View/From the Top", { 0.0f, -90.0f } },
            { "bottom", "View/From Below", { 0.0f, 90.0f } },
            { "front", "View/From the Front", { 0.0f, 0.0f } },
            { "back", "View/From Behind", { 180.0f, 0.0f } },
            { "right", "View/From the Right", { -90.0f, 0.0f } },
            { "left", "View/From the Left", { 90.0f, 0.0f } },
        } };

        constexpr std::array<const char*, 4> TOOLS = { "none", "move", "turn", "scale" };

        // The far end of a way that's looked at, for when only where to look from is known
        Vector3 lookOn(const SceneCamera& camera, Vector3 from)
        {
            CORE_ASSERT(camera.getAway() > 0.0f);
            return from + camera.getForward() * camera.getAway();
        }
    }

    void SceneWindow::onCommands(Commands& commands)
    {
        addToolCommands(commands);
        addSnapCommand(commands);
        addViewCommands(commands);
        addSideCommands(commands);
        addPartCommand(commands);
        CORE_ASSERT(commands.find("view get") != nullptr);
        CORE_ASSERT(commands.find("tool move") != nullptr);
    }

    void SceneWindow::addToolCommands(Commands& commands)
    {
        struct Kind
        {
            const char* pHelp;
            const char* pMenu;
            int key;
        };
        constexpr std::array<Kind, 4> KINDS = { { { "Has clicks in the Scene window only choose things", "Tools/Choose", ImGuiKey_Q },
                                                  { "Shows handles in the Scene window to move what's chosen", "Tools/Move", ImGuiKey_W },
                                                  { "Shows handles in the Scene window to turn what's chosen", "Tools/Turn", ImGuiKey_E },
                                                  { "Shows handles in the Scene window to stretch what's chosen", "Tools/Scale", ImGuiKey_R } } };
        const auto isFree = [this]() { return mDoing != Doing::LOOKING; }; // As those keys fly it then
        for (std::size_t i = 0; i < KINDS.size(); i++)
        {
            const Tool tool = (Tool)i;
            const auto use = [this, tool](const core::Data&) -> Outcome
            {
                mTool = tool;
                getEditor().getPainter().setOn(false);
                getEditor().getWorldPainter().setOn(false);
                return core::Data(TOOLS[(std::size_t)mTool]);
            };
            commands.add({ .name = std::string("tool ") + TOOLS[i], .help = KINDS[i].pHelp, .run = use, .menu = KINDS[i].pMenu, .shortcut = KINDS[i].key, .canRun = isFree, .isOn = [this, tool]() { return mTool == tool && !getEditor().getPainter().isOn() && !getEditor().getWorldPainter().isOn(); } });
        }
        const auto addSwitch = [&commands, &isFree](const char* pName, const char* pHelp, const char* pMenu, int key, bool& isOn)
        {
            const auto change = [&isOn](const core::Data& given) -> Outcome
            {
                isOn = given.get("on").getFlag(!isOn);
                return core::Data(isOn);
            };
            const Argument on = { "on", "yes or no, or the other way round from now unless given", false, Argument::Kind::FLAG };
            commands.add({ .name = pName, .help = pHelp, .run = change, .arguments = { on }, .menu = pMenu, .startsSection = key == ImGuiKey_X, .shortcut = key, .canRun = isFree, .isOn = [&isOn]() { return isOn; } });
        };
        addSwitch("tool local", "Whether the handles lie the way the object does, rather than the way the world does", "Tools/The Way the Object Lies", ImGuiKey_X, mIsLocal);
        addSwitch("tool middle", "Whether the handles are in the middle of all that's chosen, rather than where the last one is", "Tools/In the Middle of Them All", ImGuiKey_Z, mIsAtMiddle);
        CORE_ASSERT(commands.find("tool local") != nullptr);
        CORE_ASSERT(commands.find("tool scale") != nullptr);
    }

    void SceneWindow::addSnapCommand(Commands& commands)
    {
        const auto snap = [this](const core::Data& given) -> Outcome
        {
            const std::array<std::pair<const char*, float*>, 3> steps = { { { "move", &mSnap.move }, { "turn", &mSnap.turn }, { "scale", &mSnap.scale } } };
            for (const std::pair<const char*, float*>& step : steps)
            {
                if (given.has(step.first) && given.get(step.first).getNumber() < 0.001)
                {
                    return Outcome::failure(std::string(step.first) + " has to be more than 0");
                }
            }
            bool isSized = false;
            for (const std::pair<const char*, float*>& step : steps)
            {
                isSized = isSized || given.has(step.first);
                *step.second = (float)given.get(step.first).getNumber((double)*step.second);
            }
            mSnap.isOn = given.get("on").getFlag(isSized ? mSnap.isOn : !mSnap.isOn);
            CORE_ASSERT(mSnap.move > 0.0f);
            core::Data data = core::Data::makeGroup();
            data.set("on", mSnap.isOn);
            for (const std::pair<const char*, float*>& step : steps)
            {
                data.set(step.first, objects::writeValue((double)*step.second));
            }
            return data;
        };
        using Kind = Argument::Kind;
        const std::vector<Argument> arguments = { { "on", "yes or no, or the other way round from now when nothing is given", false, Kind::FLAG },
                                                  { "move", "how far things go at once, in metres", false, Kind::NUMBER },
                                                  { "turn", "how far they turn at once, in degrees", false, Kind::NUMBER },
                                                  { "scale", "how much they're stretched at once, such as 0.1", false, Kind::NUMBER } };
        commands.add({ .name = "tool snap", .help = "Has the handles go in steps, and says how large those are", .run = snap, .arguments = arguments, .menu = "Tools/In Steps", .isOn = [this]() { return mSnap.isOn; } });
        CORE_ASSERT(commands.find("tool snap") != nullptr);
    }

    void SceneWindow::addViewCommands(Commands& commands)
    {
        const auto get = [this](const core::Data&) -> Outcome { return describeView(); };
        const auto look = [this](const core::Data& given) -> Outcome
        {
            const core::Result<SceneCamera> camera = findCamera(given);
            if (!camera.isOk())
            {
                return Outcome::failure(camera.getError());
            }
            mCamera = camera.getValue();
            return describeView();
        };
        const auto goTo = [this](const core::Data& given) -> Outcome
        {
            const core::Result<Edits::Ids> ids = getEditor().findNamed(given.get("object").getText());
            return ids.isOk() ? frame(ids.getValue()) : Outcome::failure(ids.getError());
        };
        const auto align = [this](const core::Data&) { return alignChosen(); };
        const auto hasChosen = [this]() { return !getEditor().getChosenEdits().getChosen().empty(); };
        const Argument object = { "object", "its name, a path or an id; what's chosen unless given", false };
        const std::vector<Argument> places = { { "from", "where to look from, such as 3,2,5", false },
                                               { "at", "an object, or a place such as 0,1,0", false },
                                               { "side", "which side to look from", false, Argument::Kind::TEXT, { "top", "bottom", "front", "back", "right", "left" } } };
        commands.add({ .name = "view get", .help = "Says where the Scene window looks from and at, and how its handles are", .run = get });
        commands.add({ .name = "view look", .help = "Moves the Scene window's camera", .run = look, .arguments = places });
        commands.add({ .name = "view frame", .help = "Goes to where an object can be seen whole in the Scene window", .run = goTo, .arguments = { object }, .menu = "View/Go to What's Chosen", .shortcut = ImGuiKey_F });
        commands.add({ .name = "view align", .help = "Puts what's chosen where the Scene window looks from, facing the same way, such as for the game's camera", .run = align, .menu = "View/Put What's Chosen Here", .shortcut = ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_F, .canRun = hasChosen });
        CORE_ASSERT(commands.find("view look") != nullptr);
        CORE_ASSERT(commands.find("view frame") != nullptr);
    }

    void SceneWindow::addSideCommands(Commands& commands)
    {
        const auto turn = [this](const core::Data& given) -> Outcome
        {
            const std::string name = given.get("side").getText();
            for (const Side& side : SIDES)
            {
                if (name == side.pName)
                {
                    mCamera.face(side.facing);
                    return core::Data(name);
                }
            }
            return Outcome::failure("there's no such side");
        };
        for (const Side& side : SIDES)
        {
            const auto turnTo = [turn, pName = side.pName](const core::Data&)
            {
                core::Data given = core::Data::makeGroup();
                given.set("side", pName);
                return turn(given);
            };
            commands.add({ .name = std::string("view ") + side.pName, .help = std::string("Turns the Scene window to look from the ") + side.pName, .run = turnTo, .menu = side.pMenu, .startsSection = &side == SIDES.data() });
        }
        const Argument on = { "on", "yes or no, or the other way round from now unless given", false, Argument::Kind::FLAG };
        const auto flatten = [this](const core::Data& given) -> Outcome
        {
            mCamera.setFlat(given.get("on").getFlag(!mCamera.isFlat()));
            return core::Data(mCamera.isFlat());
        };
        commands.add({ .name = "view flat", .help = "Whether nothing in the Scene window looks smaller further off, as on a map", .run = flatten, .arguments = { on }, .menu = "View/Flat, as on a Map", .startsSection = true, .isOn = [this]() { return mCamera.isFlat(); } });
        const auto go2D = [this](const core::Data& given) -> Outcome
        {
            mCamera.set2D(given.get("on").getFlag(!mCamera.is2D()));
            return core::Data(mCamera.is2D());
        };
        commands.add({ .name = "view 2d", .help = "Whether the Scene window looks straight from the front, for flat games, where things only move across and up", .run = go2D, .arguments = { on }, .menu = "View/2D", .shortcut = ImGuiKey_2, .canRun = [this]() { return mDoing != Doing::LOOKING; }, .isOn = [this]() { return mCamera.is2D(); } });
        const auto showGrid = [this](const core::Data& given) -> Outcome { return core::Data(mHasGrid = given.get("on").getFlag(!mHasGrid)); };
        const auto showSigns = [this](const core::Data& given) -> Outcome { return core::Data(mHasSigns = given.get("on").getFlag(!mHasSigns)); };
        commands.add({ .name = "view grid", .help = "Shows lines a metre apart in the Scene window, over the ground or behind everything in 2D", .run = showGrid, .arguments = { on }, .menu = "View/Grid", .isOn = [this]() { return mHasGrid; } });
        commands.add({ .name = "view signs", .help = "Shows signs for lights, cameras and sounds in the Scene window", .run = showSigns, .arguments = { on }, .menu = "View/Signs", .isOn = [this]() { return mHasSigns; } });
        CORE_ASSERT(commands.find("view flat") != nullptr);
        CORE_ASSERT(commands.find("view top") != nullptr);
    }

    void SceneWindow::addPartCommand(Commands& commands)
    {
        const auto show = [this](const core::Data& given) -> Outcome
        {
            mPart = given.has("what") ? findSurfaceView(given.get("what").getText()) : mPart;
            const SurfacePart& part = describe(mPart);
            core::Data data = core::Data::makeGroup();
            data.set("what", part.pName);
            data.set("means", part.pHelp);
            return data;
        };
        commands.add({ .name = "view show",
                       .help = "Shows one part of what surfaces are like in the Scene window, in place of the light on them, and says what its colours mean",
                       .run = show,
                       .arguments = { { "what", "which part, or light for the usual", false, Argument::Kind::TEXT, nameSurfaceParts() } } });
        CORE_ASSERT(commands.find("view show") != nullptr);
        CORE_ASSERT(describe(mPart).pName != nullptr);
    }

    core::Data SceneWindow::describeView() const
    {
        core::Data data = core::Data::makeGroup();
        data.set("from", objects::writeValue(mCamera.getPosition()));
        data.set("at", objects::writeValue(mCamera.getSpot()));
        data.set("flat", mCamera.isFlat());
        data.set("2d", mCamera.is2D());
        data.set("show", describe(mPart).pName);
        data.set("tool", TOOLS[(std::size_t)mTool]);
        data.set("local", mIsLocal);
        data.set("middle", mIsAtMiddle);
        data.set("snap", mSnap.isOn);
        CORE_ASSERT(data.getCount() == 9);
        return data;
    }

    core::Result<core::Data> SceneWindow::frame(const Edits::Ids& ids)
    {
        const std::optional<Surround> around = findSurround(getEditor().getEditsWith(ids.front()), ids);
        CORE_ASSERT(!ids.empty());
        if (!around.has_value())
        {
            return Outcome::failure("it's no longer there");
        }
        mCamera.frame(around->middle, around->radius);
        CORE_ASSERT(around->radius > 0.0f);
        return objects::writeValue(around->middle);
    }

    core::Result<core::Data> SceneWindow::alignChosen()
    {
        Edits& edits = getEditor().getChosenEdits();
        const Edits::Ids ids = edits.getOutermost(edits.getChosen());
        if (ids.empty())
        {
            return Outcome::failure("nothing is chosen");
        }
        const SceneCamera::Facing facing = mCamera.getFacing();
        const engine::Quaternion tilted = engine::fromAxisAngle({ 1.0f, 0.0f, 0.0f }, engine::toRadians(facing.tilt));
        const engine::Quaternion turned = engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, engine::toRadians(-facing.turn));
        const Edits::Placing placing = { .id = ids.back(), .position = mCamera.getPosition(), .turn = turned * tilted };
        const Edits::Outcome outcome = edits.place({ placing }, "Align");
        CORE_ASSERT(outcome.isOk() || !outcome.getError().empty());
        CORE_ASSERT(edits.find(ids.back()) != nullptr);
        return outcome.isOk() ? Outcome(objects::writeValue(mCamera.getPosition())) : Outcome::failure(outcome.getError());
    }

    std::optional<Vector3> SceneWindow::readPlace(const std::string& text) const
    {
        const objects::World* pWorld = getEditor().getEdits().getWorld();
        if (pWorld == nullptr || text.find(',') == std::string::npos)
        {
            return std::nullopt;
        }
        objects::Property property;
        property.name = "place";
        property.kind = objects::Property::Kind::VECTOR3;
        const Outcome read = objects::readTyped(property, text, *pWorld);
        if (!read.isOk())
        {
            return std::nullopt;
        }
        Vector3 place{};
        objects::readValue(read.getValue(), place);
        CORE_ASSERT(read.getValue().getCount() == 3);
        return place;
    }

    core::Result<SceneCamera> SceneWindow::findCamera(const core::Data& given) const
    {
        using Found = core::Result<SceneCamera>;
        const std::string fromText = given.get("from").getText();
        const std::string atText = given.get("at").getText();
        const std::string sideName = given.get("side").getText();
        const std::optional<Vector3> from = readPlace(fromText);
        std::optional<Vector3> at = readPlace(atText);
        if (!fromText.empty() && (!from.has_value() || !sideName.empty()))
        {
            return Found::failure(from.has_value() ? "give either from or side" : "from has to be three numbers such as 3,2,5, with a scene open");
        }
        SceneCamera camera = mCamera;
        for (const Side& side : SIDES)
        {
            if (sideName == side.pName)
            {
                camera.face(side.facing);
                (void)camera.update(1.0f); // At once
            }
        }
        if (!atText.empty() && !at.has_value())
        {
            const core::Result<Edits::Ids> ids = getEditor().findNamed(atText);
            const std::optional<Surround> around = ids.isOk() ? findSurround(getEditor().getEditsWith(ids.getValue().front()), ids.getValue()) : std::nullopt;
            if (!around.has_value())
            {
                return Found::failure(ids.isOk() ? "it's no longer there" : ids.getError());
            }
            at = around->middle;
            camera.frame(around->middle, around->radius);
            (void)camera.update(1.0f);
        }
        if (from.has_value() || at.has_value())
        {
            const Vector3 eye = from.value_or(at.value_or(Vector3{}) - camera.getForward() * camera.getAway());
            const Vector3 target = at.value_or(lookOn(camera, eye));
            if (distance(eye, target) < 0.001f)
            {
                return Found::failure("from and at can't be the same place");
            }
            camera.place(eye, target);
        }
        CORE_ASSERT(camera.getAway() > 0.0f);
        return camera;
    }
}
