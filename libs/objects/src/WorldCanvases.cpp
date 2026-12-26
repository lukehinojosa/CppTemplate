#include <algorithm>
#include <cmath>
#include <functional>
#include <utility>

#include <core/Assert.h>
#include <engine/Display.h>
#include <engine/Draw3D.h>
#include <engine/DrawSettings.h>
#include <engine/Headset.h>
#include <engine/Input.h>
#include <engine/InputSystem.h>
#include <engine/SceneManager.h>
#include <engine/Tools.h>
#include <engine/View.h>

#include "objects/Canvas.h"
#include "objects/Character.h"
#include "objects/Control.h"
#include "objects/InputEvents.h"
#include "objects/Theme.h"
#include "objects/UsualEvents.h"
#include "objects/World.h"

// The canvases of every scene that's played, so there's one place that says which of them the player is using
namespace objects
{
    namespace
    {
        constexpr float ARM = 4.0f; // Metres that something can be used from, without a pointer to see
        constexpr float PULLED = 0.5f; // How much of a trigger clicks
        constexpr float LASER = 0.0015f;
        constexpr engine::Color LASER_COLOR = { 120, 190, 255, 160 };

        [[nodiscard]] bool isStartPressed(const engine::InputSystem& input)
        {
            bool isPressed = engine::isKeyPressed(engine::Key::ESCAPE);
            for (int pad = 0; pad < engine::InputSystem::NUM_PADS; pad++)
            {
                isPressed = isPressed || (input.isGamepadConnected(pad) && input.isGamepadButtonPressed(pad, engine::PadButton::START));
            }
            return isPressed && !engine::isTyping();
        }

        void addHands(const engine::Headset& headset, CanvasFrame& frame)
        {
            CORE_ASSERT(headset.isShown());
            for (const engine::Hand each : { engine::Hand::LEFT, engine::Hand::RIGHT })
            {
                const engine::HandController& hand = headset.getHand(each);
                if (hand.isTracked)
                {
                    const engine::Ray ray = { hand.aim.position, rotate({ 0.0f, 0.0f, -1.0f }, hand.aim.orientation) };
                    (void)frame.aims.push({ .ray = ray, .isDown = hand.trigger > PULLED, .scroll = -hand.stick.y * 0.2f, .hand = each }); // There's room for both
                }
            }
        }

        // The mouse, or what's straight ahead while that turns the camera
        void addMouse(const engine::Camera3D& camera, CanvasFrame& frame)
        {
            const bool isLocked = engine::isMouseLocked();
            CORE_ASSERT(frame.aims.empty());
            CORE_ASSERT(frame.pHeadset == nullptr);
            if (isLocked || frame.input.isPointing)
            {
                const engine::Vector2 spot = isLocked ? frame.screen / 2.0f : frame.input.pointer;
                const bool isDown = isLocked ? engine::isMouseDown(engine::MouseButton::LEFT) : frame.input.isPointerDown;
                (void)frame.aims.push({ .ray = makeRay(spot, camera, engine::getWindowArea()), .reach = isLocked ? ARM : 1.0e6f, .isDown = isDown, .scroll = frame.input.scroll }); // There's room for two
            }
            frame.input.isPointing = frame.input.isPointing && !isLocked;
        }

        // Where a canvas is pointed at, by which aim
        struct Pointed
        {
            Canvas* pCanvas = nullptr;
            Canvas::Hit hit;
            const CanvasAim* pAim = nullptr;
        };

        // Whether something solid is in between, though not whoever is pointing
        [[nodiscard]] bool isHidden(const World& world, const CanvasAim& aim, float distance)
        {
            constexpr float CLOSE = 0.02f;
            const engine::Vector3 way = normalize(aim.ray.direction);
            const cyclone::Vector3 from((cyclone::real)aim.ray.origin.x, (cyclone::real)aim.ray.origin.y, (cyclone::real)aim.ray.origin.z);
            const cyclone::Vector3 along((cyclone::real)way.x, (cyclone::real)way.y, (cyclone::real)way.z);
            const cyclone::real furthest = (cyclone::real)std::max(distance - CLOSE, CLOSE);
            CORE_ASSERT(length(way) > 0.5f);
            cyclone::WorldHit hit = world.getPhysics().castRay(from, along, furthest);
            const GameObject* pOwner = hit.isHit() ? world.findOwner(*hit.pCollider) : nullptr;
            if (pOwner != nullptr && pOwner->get<Character>() != nullptr)
            {
                hit = world.getPhysics().castRay(from, along, furthest, { .pIgnore = hit.pCollider->pBody });
            }
            return hit.isHit();
        }

        // The nearest along any of the aims
        Pointed findPointed(const std::vector<Canvas*>& canvases, const CanvasFrame& frame, const World& level)
        {
            Pointed nearest;
            for (Canvas* pCanvas : canvases)
            {
                const std::optional<Board> board = pCanvas->findBoard(frame.eye, frame.pHeadset);
                const bool isThere = board.has_value() && pCanvas->isShown && !pCanvas->isOnScreen(frame.pHeadset != nullptr);
                for (const CanvasAim& aim : frame.aims)
                {
                    const bool isItsOwn = aim.hand.has_value() && pCanvas->place == (*aim.hand == engine::Hand::LEFT ? Canvas::Place::LEFT_WRIST : Canvas::Place::RIGHT_WRIST);
                    const std::optional<Canvas::Hit> hit = isThere && !isItsOwn ? pCanvas->findHit(*board, aim.ray) : std::nullopt;
                    const bool isNearer = hit.has_value() && hit->distance < aim.reach && (nearest.pCanvas == nullptr || hit->distance < nearest.hit.distance);
                    if (isNearer && !isHidden(level, aim, hit->distance))
                    {
                        nearest = { pCanvas, *hit, &aim };
                    }
                }
            }
            CORE_ASSERT(nearest.pCanvas == nullptr || nearest.pAim != nullptr);
            CORE_ASSERT(nearest.hit.distance >= 0.0f);
            return nearest;
        }

        [[nodiscard]] bool canOpen(const Canvas* pCanvas)
        {
            return pCanvas->isMenu && pCanvas->opensWithStart;
        }

        // Those the player can use: the ones over the menu, and that itself
        std::vector<Canvas*> listHeard(const std::vector<Canvas*>& canvases, const Canvas* pMenu, const World* pLevel, const World* pGlobal)
        {
            std::vector<Canvas*> heard;
            for (Canvas* pCanvas : canvases)
            {
                if (&pCanvas->getWorld() == pLevel || &pCanvas->getWorld() == pGlobal)
                {
                    heard.push_back(pCanvas);
                }
                if (pCanvas == pMenu)
                {
                    break;
                }
            }
            CORE_ASSERT(heard.size() <= canvases.size());
            CORE_ASSERT(pGlobal != nullptr);
            return heard;
        }

        // What a frame is like for all of them
        struct Turn
        {
            const CanvasFrame& frame;
            const Canvas* pMenu = nullptr;
            Pointed pointed;
            bool isPointerTaken = false;
        };

        ui::Input findInput(const Canvas& canvas, const Turn& turn)
        {
            ui::Input input = turn.frame.input;
            CORE_ASSERT(canvas.getKit() != nullptr);
            CORE_ASSERT(turn.pointed.pCanvas == nullptr || turn.pointed.pAim != nullptr);
            input.isPointing = input.isPointing && !turn.isPointerTaken;
            if (!canvas.isOnScreen(turn.frame.pHeadset != nullptr))
            {
                const CanvasAim* pAim = turn.pointed.pCanvas == &canvas && !turn.isPointerTaken ? turn.pointed.pAim : nullptr;
                input.pointer = turn.pointed.hit.spot;
                input.isPointing = pAim != nullptr;
                input.scroll = pAim != nullptr ? pAim->scroll : 0.0f;
                // Letting go somewhere else isn't a click
                input.isPointerDown = pAim != nullptr ? pAim->isDown : std::any_of(turn.frame.aims.begin(), turn.frame.aims.end(), [](const CanvasAim& aim) { return aim.isDown; });
            }
            if (turn.frame.pSystem != nullptr && canvas.getKit()->isTyping())
            {
                input.typing = ui::readTyping(*turn.frame.pSystem);
            }
            return input;
        }

        // The object of the button that was clicked, or null
        GameObject* use(Canvas& canvas, bool isHeard, Turn& turn, float dt)
        {
            if (canvas.isGone() || !canvas.isInUse())
            {
                return nullptr;
            }
            canvas.match();
            CORE_ASSERT(canvas.getKit() != nullptr);
            ui::Canvas& kit = *canvas.getKit();
            const bool isOnScreen = canvas.isOnScreen(turn.frame.pHeadset != nullptr);
            kit.setWaiting(!isHeard);
            kit.setUsesKeys(&canvas == turn.pMenu);
            canvas.update(isHeard ? findInput(canvas, turn) : ui::Input(), dt, isOnScreen ? turn.frame.screen : canvas.area, isOnScreen ? turn.frame.scale : 1.0f);
            CORE_ASSERT(canvas.getKit() == &kit);
            if (turn.frame.pSystem != nullptr && isHeard)
            {
                kit.claimInput();
            }
            turn.isPointerTaken = turn.isPointerTaken || kit.isUsingPointer();
            GameObject* pClicked = canvas.tell();
            if (kit.isGoingBack() && canvas.closesWithBack)
            {
                canvas.hide();
            }
            return pClicked;
        }

        // From the furthest, as near ones have to go over those
        struct Placed
        {
            const Canvas* pCanvas = nullptr;
            Board board;
            float away = 0.0f;
        };
    }

    ui::Theme& World::getTheme()
    {
        if (Theme* pTheme = findComponent<Theme>())
        {
            return pTheme->getKit();
        }
        if (mpPlainTheme == nullptr)
        {
            mpPlainTheme = std::make_unique<ui::Theme>();
            if (engine::isWindowOpen())
            {
                mpPlainTheme->loadFiles();
            }
        }
        CORE_ASSERT(mpPlainTheme != nullptr);
        mpPlainTheme->setStill(!mIsPlaying);
        return *mpPlainTheme;
    }

    std::vector<Canvas*> World::listCanvases() const
    {
        std::vector<Canvas*> canvases;
        const auto look = [this, &canvases](Component& component)
        {
            Canvas* pCanvas = component.getCanvas();
            if (pCanvas != nullptr && (component.mHasStarted || !mIsPlaying))
            {
                canvases.push_back(pCanvas);
            }
        };
        forEach(look);
        CORE_ASSERT(canvases.size() <= mObjects.size());
        std::stable_sort(canvases.begin(), canvases.end(), [](const Canvas* pOne, const Canvas* pOther) { return pOne->order < pOther->order; });
        return canvases;
    }

    // As the SceneManager draws them: the lowest that's seen, what's Global, and then what's over both
    std::vector<World*> World::listDrawn()
    {
        const engine::Scene* pTop = mServices.pScenes != nullptr ? mServices.pScenes->getCurrent() : nullptr;
        const bool isOverlay = pTop != nullptr && pTop->isOverlay() && mLevels.size() > 1;
        std::vector<World*> drawn = mLevels;
        if (!isOverlay && !drawn.empty())
        {
            drawn = { mLevels.back() };
        }
        drawn.insert(drawn.empty() ? drawn.end() : drawn.begin() + 1, this);
        CORE_ASSERT(drawn.size() <= mLevels.size() + 1);
        return drawn;
    }

    std::vector<Canvas*> World::listTopmost()
    {
        std::vector<Canvas*> canvases;
        const std::vector<World*> drawn = listDrawn();
        CORE_ASSERT(!drawn.empty());
        for (std::size_t i = drawn.size(); i > 0; i--)
        {
            const std::vector<Canvas*> theirs = drawn[i - 1]->listCanvases();
            canvases.insert(canvases.end(), theirs.rbegin(), theirs.rend());
        }
        return canvases;
    }

    Canvas* World::findOpenMenu()
    {
        const std::vector<Canvas*> canvases = (mpGlobal != nullptr ? *mpGlobal : *this).listTopmost();
        const auto it = std::find_if(canvases.begin(), canvases.end(), [](const Canvas* pCanvas) { return pCanvas->isOpenMenu(); });
        CORE_ASSERT(it == canvases.end() || (*it)->isMenu);
        return it != canvases.end() ? *it : nullptr;
    }

    void World::tellClicked(GameObject& button, const Canvas& canvas)
    {
        CORE_ASSERT(canvas.getObject().holds(button));
        const GameObject* pLast = canvas.getObject().getParent();
        // Bounded: each is further out, up to the canvas
        for (GameObject* pObject = &button; pObject != pLast && pObject != nullptr; pObject = pObject->getParent())
        {
            for (std::size_t i = 0; i < pObject->mComponents.size(); i++) // By number, as they can add more
            {
                Component& component = *pObject->mComponents[i];
                if (component.mHasStarted && component.isInUse())
                {
                    component.onClick(button);
                }
            }
        }
        Button* pButton = button.get<Button>();
        if (pButton != nullptr && pButton->mHasStarted)
        {
            pButton->tell(Clicked{});
        }
    }

    void World::openWithStart()
    {
        const std::vector<Canvas*> canvases = listTopmost();
        const Canvas* pMenu = findOpenMenu();
        CORE_ASSERT(mpGlobal == nullptr);
        CORE_ASSERT(pMenu == nullptr || !canvases.empty());
        const auto it = pMenu == nullptr ? std::find_if(canvases.begin(), canvases.end(), canOpen) : std::find(canvases.begin(), canvases.end(), pMenu);
        if (it != canvases.end() && canOpen(*it))
        {
            (*it)->isShown = pMenu == nullptr;
        }
    }

    void World::useCanvases(const CanvasFrame& frame, float dt)
    {
        CORE_ASSERT(mpGlobal == nullptr);
        CORE_ASSERT(dt >= 0.0f);
        const bool isUnder = isCovered();
        const Canvas* pBefore = findOpenMenu();
        const bool wasPausing = pBefore != nullptr && pBefore->pauses;
        if (frame.isStarting && !isUnder)
        {
            openWithStart();
        }
        World* pLevel = getLevel();
        World& level = pLevel != nullptr ? *pLevel : *this;
        const std::vector<World*> drawn = listDrawn();
        const std::vector<Canvas*> canvases = listTopmost();
        std::for_each(drawn.begin(), drawn.end(), [](World* pWorld) { pWorld->mCalls++; }); // As a click can take anything away
        Turn turn = { .frame = frame, .pMenu = findOpenMenu(), .pointed = {} };
        const std::vector<Canvas*> heard = isUnder ? std::vector<Canvas*>() : listHeard(canvases, turn.pMenu, &level, this);
        turn.pointed = findPointed(heard, frame, level);
        for (const bool isOnScreen : { true, false }) // As the screen is in front of the world
        {
            for (Canvas* pCanvas : canvases)
            {
                if (pCanvas->isOnScreen(frame.pHeadset != nullptr) != isOnScreen)
                {
                    continue;
                }
                if (GameObject* pClicked = use(*pCanvas, std::find(heard.begin(), heard.end(), pCanvas) != heard.end(), turn, dt))
                {
                    tellClicked(*pClicked, *pCanvas);
                }
            }
        }
        const bool isLit = turn.pointed.pCanvas != nullptr && turn.pointed.pAim->hand.has_value() && turn.pointed.pCanvas->getKit() != nullptr && turn.pointed.pCanvas->getKit()->isUsingPointer();
        mLaser = isLit ? std::optional<Laser>({ turn.pointed.pAim->ray, turn.pointed.hit.distance }) : std::nullopt;
        const Canvas* pLeft = findOpenMenu();
        const bool isPausing = wasPausing || (pLeft != nullptr && pLeft->pauses); // Until the next frame, or the level would hear what closed it
        for (World* pWorld : drawn)
        {
            pWorld->mIsPaused = isPausing && (pWorld != this || mLevels.empty());
            pWorld->mCalls--;
            pWorld->sweep();
        }
    }

    bool World::isCovered() const
    {
        CORE_ASSERT(mpGlobal == nullptr);
        engine::Scene* pTop = mServices.pScenes != nullptr ? mServices.pScenes->getCurrent() : nullptr;
        return pTop != nullptr && pTop->isOverlay() && pTop->getWorld() == nullptr;
    }

    void World::readInput(float dt)
    {
        const engine::InputSystem* pInput = mServices.pInput;
        if (mpGlobal != nullptr || pInput == nullptr || !engine::isWindowOpen())
        {
            return;
        }
        CanvasFrame frame;
        frame.input = ui::readInput(*pInput);
        frame.isStarting = isStartPressed(*pInput);
        frame.screen = { (float)engine::getWindowWidth(), (float)engine::getWindowHeight() };
        frame.scale = engine::uiScale();
        frame.pSystem = pInput;
        frame.pHeadset = findWornHeadset();
        CORE_ASSERT(frame.scale > 0.0f);
        if (frame.pHeadset != nullptr)
        {
            frame.eye = frame.pHeadset->getHead().position;
            addHands(*frame.pHeadset, frame);
        }
        else if (mServices.pCamera != nullptr)
        {
            frame.eye = mServices.pCamera->position;
            addMouse(*mServices.pCamera, frame);
        }
        const bool wasMenuOpen = findOpenMenu() != nullptr;
        useCanvases(frame, dt);
        const bool isMenuOpen = findOpenMenu() != nullptr;
        if (isMenuOpen)
        {
            engine::claimMenuPointer(); // Or a click beside it would be for the game
        }
        if (isMenuOpen && engine::isMouseLocked())
        {
            engine::lockMouse(false);
            mHasFreedMouse = true;
        }
        else if (!isMenuOpen && std::exchange(mHasFreedMouse, false))
        {
            engine::lockMouse(true);
        }
        CORE_ASSERT(!isMenuOpen || !engine::isMouseLocked());
        InputFrame pressed;
        pressed.presses = pInput->getPresses();
        pressed.pBindings = mServices.pBindings;
        pressed.isHeld = [pInput](const engine::Press& press) { return pInput->isHeld(press); };
        pressed.isTaken = wasMenuOpen || isMenuOpen || isCovered() || engine::isTyping(); // Before as well, or the game would hear what closed it
        for (int pad = 0; pad < engine::InputSystem::NUM_PADS; pad++)
        {
            if (pInput->isGamepadConnected(pad))
            {
                pressed.gamepads.push_back(pad);
            }
        }
        tellInput(pressed);
    }

    const engine::Headset* World::findWornHeadset() const
    {
        const engine::Headset* pHeadset = mServices.pHeadset;
        return pHeadset != nullptr && pHeadset->isShown() ? pHeadset : nullptr;
    }

    void World::drawCanvases() const
    {
        const bool hasHeadset = findWornHeadset() != nullptr;
        for (const Canvas* pCanvas : listCanvases())
        {
            CORE_ASSERT(pCanvas != nullptr);
            if (pCanvas->isOnScreen(hasHeadset) && !pCanvas->isGone())
            {
                pCanvas->draw();
            }
        }
    }

    void World::settleCanvases(engine::Vector2 screen, float scale) const
    {
        CORE_ASSERT(!mIsPlaying);
        CORE_ASSERT(scale > 0.0f);
        for (Canvas* pCanvas : listCanvases())
        {
            if (pCanvas->isOnScreen(false) && (pCanvas->isSeen() || !pCanvas->isGone()))
            {
                pCanvas->settle(screen, scale);
            }
        }
    }

    void World::drawPlacedCanvases(const Drawing& drawing) const
    {
        if (drawing.pView == nullptr || drawing.isOutline)
        {
            return;
        }
        const engine::Headset* pHeadset = findWornHeadset();
        std::vector<Placed> placed;
        for (const World* pWorld : { static_cast<const World*>(mpGlobal), this })
        {
            if (pWorld == nullptr)
            {
                continue;
            }
            for (Canvas* pCanvas : pWorld->listCanvases())
            {
                const bool isWanted = drawing.pLeftOut == nullptr || !std::invoke(*drawing.pLeftOut, pCanvas->getObject());
                const bool isSeen = isWanted && !pCanvas->isOnScreen(pHeadset != nullptr) && (pCanvas->isSeen() || !pCanvas->isGone());
                const std::optional<Board> board = isSeen ? pCanvas->findBoard(drawing.pView->head, pHeadset) : std::nullopt;
                if (!board.has_value())
                {
                    continue;
                }
                if (!pWorld->isPlaying())
                {
                    pCanvas->settle(pCanvas->area, 1.0f);
                }
                placed.push_back({ pCanvas, *board, distance(board->middle, drawing.pView->head) });
            }
        }
        std::stable_sort(placed.begin(), placed.end(), [](const Placed& one, const Placed& other) { return one.away > other.away; });
        engine::setDepthWrite(false);
        for (const Placed& each : placed)
        {
            CORE_ASSERT(each.away >= 0.0f);
            each.pCanvas->draw(each.board, *drawing.pView);
        }
        engine::setDepthWrite(true);
        const std::optional<Laser>& laser = mpGlobal != nullptr ? mpGlobal->mLaser : mLaser;
        if (laser.has_value())
        {
            const engine::Vector3 end = laser->ray.origin + normalize(laser->ray.direction) * laser->length;
            engine::drawCylinder(laser->ray.origin, end, LASER, LASER, LASER_COLOR);
            engine::drawSphere(end, LASER * 4.0f, engine::WHITE);
        }
        CORE_ASSERT(placed.size() < mObjects.size() + (mpGlobal != nullptr ? mpGlobal->mObjects.size() : 0) + 1);
    }

    GameObject* World::findOnCanvas(engine::Vector2 pixel) const
    {
        const std::vector<Canvas*> canvases = listCanvases();
        CORE_ASSERT(std::isfinite(pixel.x) && std::isfinite(pixel.y));
        for (std::size_t i = canvases.size(); i > 0; i--)
        {
            const Canvas& canvas = *canvases[i - 1];
            GameObject* pFound = canvas.isOnScreen(findWornHeadset() != nullptr) && !canvas.isGone() ? canvas.findSeen(pixel) : nullptr;
            if (pFound != nullptr)
            {
                return pFound;
            }
        }
        return nullptr;
    }

    std::optional<engine::Rectangle> World::findCanvasArea(const GameObject& object) const
    {
        CORE_ASSERT(object.mpWorld == this);
        for (const Canvas* pCanvas : listCanvases())
        {
            const bool isSeen = pCanvas->isOnScreen(findWornHeadset() != nullptr) && !pCanvas->isGone();
            const std::optional<engine::Rectangle> area = isSeen ? pCanvas->findArea(object) : std::nullopt;
            if (area.has_value())
            {
                CORE_ASSERT(area->width >= 0.0f && area->height >= 0.0f);
                return area;
            }
        }
        return std::nullopt;
    }
}
