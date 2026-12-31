#include <algorithm>
#include <array>
#include <cmath>
#include <optional>
#include <span>

#include <imgui.h>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "AssetDrag.h"
#include "SceneWindow.h"
#include "editor/Editor.h"

// What the mouse and keys do in the Scene window
namespace editor
{
    using engine::Vector2;
    using engine::Vector3;
    using objects::GameObject;

    namespace
    {
        constexpr float LOOK_SPEED = 0.16f; // Degrees for each unit the mouse moves
        constexpr float ORBIT_SPEED = 0.32f;
        constexpr float DRAG_ZOOM_SPEED = 0.03f; // Notches
        constexpr float START_OF_DRAG = 4.0f; // How far the mouse goes before it isn't a click

        // For looking along x, y, z, and then back along them
        constexpr std::array<SceneCamera::Facing, 6> SIDES = { { { -90.0f, 0.0f }, { 0.0f, -90.0f }, { 0.0f, 0.0f }, { 90.0f, 0.0f }, { 0.0f, 90.0f }, { 180.0f, 0.0f } } };

        Vector2 getMouse()
        {
            const ImVec2 mouse = ImGui::GetIO().MousePos;
            return { mouse.x, mouse.y };
        }

        // Whether any of a box, moved and turned, is in part of the picture. It isn't when it goes all around that part, as the
        // ground does, or when some of it is behind the eye.
        [[nodiscard]] bool isInPart(const engine::Box& box, const engine::Matrix& place, engine::Rectangle part, const SceneSight& sight)
        {
            std::array<Vector2, 8> spots{};
            Vector2 low = { 1.0e9f, 1.0e9f };
            Vector2 high = { -1.0e9f, -1.0e9f };
            for (std::size_t i = 0; i < spots.size(); i++)
            {
                const Vector3 corner = { (i & 1) != 0 ? box.highest.x : box.lowest.x, (i & 2) != 0 ? box.highest.y : box.lowest.y, (i & 4) != 0 ? box.highest.z : box.lowest.z };
                const std::optional<Vector2> spot = sight.find(engine::transform(corner, place));
                if (!spot.has_value())
                {
                    return false;
                }
                spots[i] = *spot;
                low = { std::min(low.x, spot->x), std::min(low.y, spot->y) };
                high = { std::max(high.x, spot->x), std::max(high.y, spot->y) };
            }
            const std::array<Vector2, 4> corners = { { { part.x, part.y }, { part.x + part.width, part.y }, { part.x + part.width, part.y + part.height }, { part.x, part.y + part.height } } };
            const bool isAround = low.x < part.x && low.y < part.y && high.x > corners[2].x && high.y > corners[2].y;
            if (isAround || high.x < part.x || high.y < part.y || low.x > corners[2].x || low.y > corners[2].y)
            {
                return false;
            }
            // Something long that lies across the picture can still pass by it, so look along each edge
            for (std::size_t i = 0; i < spots.size(); i++)
            {
                for (const std::size_t bit : { std::size_t{ 1 }, std::size_t{ 2 }, std::size_t{ 4 } })
                {
                    const Vector2 edge = spots[i | bit] - spots[i & ~bit];
                    const Vector2 aside = { -edge.y, edge.x };
                    const auto spread = [aside](std::span<const Vector2> all)
                    {
                        Vector2 reach = { 1.0e30f, -1.0e30f };
                        for (const Vector2 each : all)
                        {
                            reach = { std::min(reach.x, dot(each, aside)), std::max(reach.y, dot(each, aside)) };
                        }
                        return reach;
                    };
                    const Vector2 ofBox = spread(spots);
                    const Vector2 ofPart = spread(corners);
                    if (length(edge) > 0.01f && (ofBox.y < ofPart.x || ofPart.y < ofBox.x))
                    {
                        return false;
                    }
                }
            }
            return true;
        }
    }

    void SceneWindow::putHandles(const SceneSight& sight)
    {
        const Edits& edits = getEditor().getChosenEdits();
        const Edits::Ids ids = getEditor().getPainter().isOn() || getEditor().getWorldPainter().isOn() ? Edits::Ids() : edits.getOutermost(edits.getChosen());
        const GameObject* pLast = !ids.empty() ? edits.find(ids.back()) : nullptr;
        if (pLast == nullptr)
        {
            mHandles.letGo();
            mHandles.put(Tool::NONE, {}, sight);
            return;
        }
        const std::optional<Surround> around = mIsAtMiddle ? findSurround(edits, ids) : std::nullopt;
        CORE_ASSERT(!mIsAtMiddle || around.has_value());
        const bool isLocal = mIsLocal || mTool == Tool::SCALE; // As things only stretch along their own axes
        mHandles.put(mTool, { around.has_value() ? around->middle : pLast->getWorldPosition(), isLocal ? pLast->getWorldTurn() : engine::identity() }, sight, mCamera.is2D());
        CORE_ASSERT(mHandles.getSize() > 0.0f);
    }

    void SceneWindow::dragFiles(Edits& edits, const SceneSight& sight)
    {
        const std::vector<std::string> paths = getDraggedAssets();
        CORE_ASSERT(edits.getWorld() != nullptr);
        if (paths.empty() || !ImGui::BeginDragDropTarget())
        {
            if (mIsShowingFile)
            {
                edits.hideFile();
                mIsShowingFile = false;
            }
            return;
        }
        Vector3 ground = findGround(sight.makeRay(getMouse()));
        if (mSnap.isOn != ImGui::GetIO().KeyCtrl)
        {
            float& along = mCamera.is2D() ? ground.y : ground.z;
            ground.x = std::round(ground.x / mSnap.move) * mSnap.move;
            along = std::round(along / mSnap.move) * mSnap.move;
        }
        if (paths.size() == 1 && !getEditor().getPlayer().isPlaying())
        {
            mIsShowingFile = true;
            const Edits::Outcome shown = edits.showFile(paths.front(), ground);
            CORE_ASSERT(shown.isOk() || !shown.getError().empty()); // Said once it's let go
        }
        if (ImGui::AcceptDragDropPayload(ASSET_PAYLOAD) != nullptr)
        {
            mIsShowingFile = false;
            edits.hideFile();
            for (const std::string& path : paths)
            {
                const core::Result<objects::Id> added = edits.addFile(path, {}, objects::World::AT_END, ground);
                added.isOk() ? getEditor().noteAdded(added.getValue()) : engine::logWarning("EDITOR: %s", added.getError().c_str());
            }
            ImGui::SetWindowFocus();
        }
        ImGui::EndDragDropTarget();
    }

    void SceneWindow::settlePainters()
    {
        TilePainter& tiles = getEditor().getPainter();
        WorldPainter& world = getEditor().getWorldPainter();
        if (tiles.isOn() && world.isOn())
        {
            mWasTiling ? tiles.setOn(false) : world.setOn(false);
        }
        mWasTiling = tiles.isOn();
        world.isOn() && getEditor().getScene().isPrefab() ? world.setOn(false) : void();
        CORE_ASSERT(!tiles.isOn() || !world.isOn());
    }

    void SceneWindow::pointAtWorld(const SceneSight& sight, bool isPointedAt)
    {
        WorldPainter& painter = getEditor().getWorldPainter();
        const bool isFree = isPointedAt && mCompass < 0 && mDoing == Doing::NOTHING;
        CORE_ASSERT(mSpots.width > 0.0f);
        if (painter.isOn())
        {
            isFree || mDoing == Doing::SHAPING ? painter.point(getEditor().getEdits(), sight.makeRay(getMouse())) : painter.leave();
        }
        CORE_ASSERT(painter.isOn() || !painter.isPainting());
    }

    void SceneWindow::useMouse(Edits& edits, const SceneSight& sight)
    {
        const bool isPointedAt = ImGui::IsItemHovered();
        const ImGuiIO& io = ImGui::GetIO();
        CORE_ASSERT(edits.getWorld() != nullptr);
        mCell = (isPointedAt && mCompass < 0) || mDoing == Doing::PAINTING ? findCell(sight) : std::nullopt;
        pointAtWorld(sight, isPointedAt);
        if (mDoing == Doing::NOTHING)
        {
            mPointed = isPointedAt && !io.KeyAlt && mCompass < 0 ? mHandles.find(getMouse(), sight) : Handles::Grip::NONE;
            if (ImGui::IsItemActivated())
            {
                press(sight);
            }
        }
        else if (!ImGui::IsItemActive())
        {
            finish(edits, sight);
        }
        else if ((mDoing == Doing::PAINTING && !getEditor().getPainter().isPainting()) || (mDoing == Doing::SHAPING && !getEditor().getWorldPainter().isPainting())) // It was given up
        {
            mDoing = Doing::NOTHING;
        }
        else if (mDoing == Doing::DRAGGING && (ImGui::IsKeyPressed(ImGuiKey_Escape) || mpHeldWorld != getEditor().getChosenEdits().getWorld()))
        {
            giveUp();
        }
        else
        {
            dragOn(sight);
        }
        const bool isForBrush = getEditor().getWorldPainter().isOn() && io.KeyCtrl && mDoing != Doing::LOOKING;
        if (isPointedAt && isForBrush && io.MouseWheel != 0.0f)
        {
            getEditor().getWorldPainter().grow(getEditor().getEdits(), io.MouseWheel);
        }
        else if ((isPointedAt || mDoing == Doing::LOOKING) && io.MouseWheel != 0.0f)
        {
            mDoing == Doing::LOOKING ? mCamera.changeSpeed(io.MouseWheel) : mCamera.zoom(io.MouseWheel, mCamera.is2D() ? std::optional(findGround(sight.makeRay(getMouse()))) : std::nullopt);
        }
        const bool isCameras = mDoing >= Doing::LOOKING && mDoing <= Doing::ZOOMING;
        getEditor().getHost().holdMouse(isCameras);
        CORE_ASSERT(mDoing != Doing::DRAGGING || mHandles.getHeld() != Handles::Grip::NONE);
    }

    void SceneWindow::press(const SceneSight& sight)
    {
        const ImGuiIO& io = ImGui::GetIO();
        mPressed = getMouse();
        mHasDragged = false;
        CORE_ASSERT(mDoing == Doing::NOTHING);
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Right))
        {
            mDoing = io.KeyAlt ? Doing::ZOOMING : mCamera.is2D() ? Doing::SLIDING : Doing::LOOKING;
        }
        else if (ImGui::IsMouseClicked(ImGuiMouseButton_Middle))
        {
            mDoing = Doing::SLIDING;
        }
        else if (io.KeyAlt)
        {
            mDoing = mCamera.is2D() ? Doing::SLIDING : Doing::ORBITING;
        }
        else if (mCompass >= 0)
        {
            mCompass < (int)SIDES.size() ? mCamera.face(SIDES[(std::size_t)mCompass]) : mCamera.setFlat(!mCamera.isFlat());
        }
        else if (objects::Tiles* pPainted = findPainted())
        {
            mDoing = mCell.has_value() ? Doing::PAINTING : Doing::NOTHING;
            mCell.has_value() ? getEditor().getPainter().press(*pPainted, *mCell, io.KeyShift) : void();
        }
        else if (getEditor().getWorldPainter().isOn())
        {
            WorldPainter& painter = getEditor().getWorldPainter();
            painter.press(getEditor().getEdits(), io.KeyShift);
            mDoing = painter.isPainting() ? Doing::SHAPING : Doing::NOTHING;
        }
        else if (mPointed != Handles::Grip::NONE)
        {
            mDoing = Doing::DRAGGING;
            mHandles.grab(mPointed, mPressed, sight);
            holdChosen();
        }
        else
        {
            mDoing = Doing::PRESSING;
        }
        CORE_ASSERT(mCompass < 7);
    }

    void SceneWindow::moveCamera()
    {
        const engine::HostWindow& host = getEditor().getHost();
        const ImGuiIO& io = ImGui::GetIO();
        const Vector2 by = host.isMouseHeld() ? host.getHeldMovement() : Vector2{ io.MouseDelta.x, io.MouseDelta.y };
        CORE_ASSERT(std::isfinite(by.x) && std::isfinite(by.y));
        CORE_ASSERT(mSpots.height > 0.0f);
        const bool isStill = by.x == 0.0f && by.y == 0.0f;
        if (mDoing == Doing::LOOKING)
        {
            flyCamera();
        }
        if (isStill)
        {
            return; // A glide can go on until it's moved
        }
        switch (mDoing)
        {
        case Doing::LOOKING: mCamera.look(by.x * LOOK_SPEED, -by.y * LOOK_SPEED); break;
        case Doing::ORBITING: mCamera.orbit(by.x * ORBIT_SPEED, -by.y * ORBIT_SPEED); break;
        case Doing::SLIDING: mCamera.slide(by, mSpots.height); break;
        case Doing::ZOOMING: mCamera.zoom((by.x - by.y) * DRAG_ZOOM_SPEED); break;
        default: break;
        }
    }

    void SceneWindow::flyCamera()
    {
        const auto press = [](ImGuiKey forwards, ImGuiKey back) { return (ImGui::IsKeyDown(forwards) ? 1.0f : 0.0f) - (ImGui::IsKeyDown(back) ? 1.0f : 0.0f); };
        const Vector3 way = { press(ImGuiKey_D, ImGuiKey_A), press(ImGuiKey_E, ImGuiKey_Q), press(ImGuiKey_W, ImGuiKey_S) };
        CORE_ASSERT(mDoing == Doing::LOOKING);
        if (length(way) > 0.0f)
        {
            mCamera.fly(way, ImGui::GetIO().KeyShift);
        }
        CORE_ASSERT(mCamera.getSpeed() > 0.0f);
    }

    void SceneWindow::dragOn(const SceneSight& sight)
    {
        const Vector2 mouse = getMouse();
        CORE_ASSERT(mDoing != Doing::NOTHING);
        if (mDoing == Doing::PRESSING && distance(mouse, mPressed) > START_OF_DRAG)
        {
            mDoing = Doing::BOXING;
        }
        if (mDoing == Doing::DRAGGING)
        {
            mHasDragged = mHasDragged || distance(mouse, mPressed) > 1.0f;
            if (mHasDragged)
            {
                Snap snap = mSnap;
                snap.isOn = mSnap.isOn != ImGui::GetIO().KeyCtrl;
                placeHeld(mHandles.drag(mouse, sight, snap));
            }
            CORE_ASSERT(!mHeld.empty());
        }
        else if (mDoing == Doing::PAINTING)
        {
            mCell.has_value() ? getEditor().getPainter().drag(*mCell) : void();
        }
        else if (mDoing == Doing::SHAPING)
        {
            constexpr float LONGEST = 0.1f; // Seconds, for after a hiccup
            getEditor().getWorldPainter().drag(std::min(ImGui::GetIO().DeltaTime, LONGEST), ImGui::GetIO().KeyCtrl);
        }
        else if (mDoing < Doing::PRESSING)
        {
            mHasDragged = mHasDragged || distance(mouse, mPressed) > START_OF_DRAG;
            moveCamera();
        }
    }

    void SceneWindow::finish(Edits& edits, const SceneSight& sight)
    {
        const Doing done = mDoing;
        mDoing = Doing::NOTHING;
        CORE_ASSERT(done != Doing::NOTHING);
        TilePainter& painter = getEditor().getPainter();
        done == Doing::PAINTING ? painter.letGo() : void();
        if (done == Doing::SHAPING)
        {
            const Edits::Outcome kept = getEditor().getWorldPainter().letGo();
            kept.isOk() ? void() : engine::logWarning("EDITOR: %s", kept.getError().c_str());
        }
        const bool isRight = done == Doing::SLIDING || done == Doing::LOOKING;
        const objects::Tiles* pPainted = isRight && !mHasDragged && ImGui::IsMouseReleased(ImGuiMouseButton_Right) ? findPainted() : nullptr;
        if (pPainted != nullptr && mCell.has_value() && !pPainted->getTile(*mCell).empty())
        {
            painter.setStamp(TileStamp::make(pPainted->getTile(*mCell)));
        }
        const bool isClick = done == Doing::PRESSING || (done == Doing::DRAGGING && !mHasDragged);
        if (done == Doing::DRAGGING)
        {
            mHandles.letGo();
            getEditor().getChosenEdits().letGo();
            mHeld.clear();
        }
        if (isClick) // The handles are in the way of what they move, so a click goes through them
        {
            chooseUnder(mPressed, sight);
        }
        else if (done == Doing::BOXING)
        {
            chooseInBox(edits, sight);
        }
        CORE_ASSERT(mHandles.getHeld() == Handles::Grip::NONE);
    }

    void SceneWindow::giveUp()
    {
        Edits& edits = getEditor().getChosenEdits();
        const bool isDragging = mDoing == Doing::DRAGGING;
        getEditor().getPainter().giveUp();
        getEditor().getWorldPainter().giveUp();
        mDoing = Doing::NOTHING;
        mHandles.letGo();
        mHeld.clear();
        getEditor().getHost().holdMouse(false);
        if (isDragging && mHasDragged && mpHeldWorld == edits.getWorld())
        {
            edits.letGo();
            const std::string undone = edits.undo();
            CORE_ASSERT(!undone.empty());
        }
        mHasDragged = false;
        CORE_ASSERT(mHeld.empty());
    }

    void SceneWindow::holdChosen()
    {
        const Edits& edits = getEditor().getChosenEdits();
        mHeld.clear();
        mHasDragged = false;
        mpHeldWorld = edits.getWorld();
        for (const objects::Id id : edits.getOutermost(edits.getChosen()))
        {
            const GameObject* pObject = edits.find(id);
            if (CORE_ASSERT(pObject != nullptr))
            {
                mHeld.push_back({ id, pObject->getWorldPosition(), pObject->getWorldTurn(), pObject->getScale() });
            }
        }
        CORE_ASSERT(!mHeld.empty());
    }

    void SceneWindow::placeHeld(const Handles::Change& change)
    {
        Edits& edits = getEditor().getChosenEdits();
        const Handles::Place& handles = mHandles.getPlace();
        const Tool tool = mHandles.getTool();
        std::vector<Edits::Placing> placings;
        CORE_ASSERT(tool != Tool::NONE);
        for (const Held& held : mHeld)
        {
            Edits::Placing placing = { .id = held.id };
            const Vector3 away = held.position - handles.middle;
            if (tool == Tool::MOVE)
            {
                placing.position = held.position + change.moved;
            }
            else if (tool == Tool::TURN)
            {
                placing.position = handles.middle + rotate(away, change.turned);
                placing.turn = change.turned * held.turn;
            }
            else
            {
                placing.position = handles.middle + rotate(multiply(rotate(away, inverse(handles.turn)), change.scaled), handles.turn);
                placing.scale = multiply(held.scale, change.scaled);
            }
            placings.push_back(placing);
        }
        const char* pName = tool == Tool::MOVE ? "Move" : tool == Tool::TURN ? "Turn" : "Scale";
        const Edits::Outcome outcome = edits.place(placings, pName, true);
        if (!outcome.isOk()) // Such as when the game has taken one of them away
        {
            engine::logWarning("EDITOR: %s", outcome.getError().c_str());
            mHasDragged = false;
            giveUp();
        }
        CORE_ASSERT(placings.size() >= mHeld.size());
    }

    objects::Tiles* SceneWindow::findPainted() const
    {
        TilePainter& painter = getEditor().getPainter();
        CORE_ASSERT(painter.isOn() || !painter.isPainting());
        return painter.isOn() ? painter.findLayer(getEditor().listEdits()) : nullptr;
    }

    std::optional<engine::TileCell> SceneWindow::findCell(const SceneSight& sight) const
    {
        const objects::Tiles* pPainted = findPainted();
        CORE_ASSERT(mSpots.width > 0.0f);
        return pPainted != nullptr ? pPainted->findCell(sight.makeRay(getMouse())) : std::nullopt;
    }

    std::vector<objects::Id> SceneWindow::findUnder(Vector2 spot, const SceneSight& sight) const
    {
        std::vector<objects::Id> found;
        std::vector<objects::World::Met> met;
        CORE_ASSERT(mSpots.width > 0.0f);
        for (const Edits* pEdits : getEditor().listEdits())
        {
            const std::vector<Sign> signs = mHasSigns ? findSigns(*pEdits->getWorld(), sight) : std::vector<Sign>();
            for (std::size_t i = signs.size(); i > 0; i--) // The nearest first
            {
                if (distance(signs[i - 1].spot, spot) < SIGN_SIZE * 0.6f)
                {
                    found.push_back(signs[i - 1].pObject->getId());
                }
            }
            const std::vector<objects::World::Met> its = pEdits->getWorld()->castRay(sight.makeRay(spot));
            met.insert(met.end(), its.begin(), its.end());
        }
        std::stable_sort(met.begin(), met.end(), [](const objects::World::Met& one, const objects::World::Met& other) { return one.hit.distance < other.hit.distance; });
        for (const objects::World::Met& each : met)
        {
            if (std::find(found.begin(), found.end(), each.pObject->getId()) == found.end())
            {
                found.push_back(each.pObject->getId());
            }
        }
        CORE_ASSERT(found.size() >= std::min<std::size_t>(met.size(), 1));
        return found;
    }

    void SceneWindow::chooseUnder(Vector2 spot, const SceneSight& sight)
    {
        const std::vector<objects::Id> under = findUnder(spot, sight);
        const bool isAgain = distance(spot, mLastSpot) < START_OF_DRAG && under == mLastUnder;
        mLastSpot = spot;
        mLastUnder = under;
        Editor& editor = getEditor();
        Edits::Ids chosen = editor.getChosenEdits().getChosen();
        CORE_ASSERT(editor.getEdits().getWorld() != nullptr);
        if (ImGui::GetIO().KeyCtrl || ImGui::GetIO().KeyShift)
        {
            if (!under.empty())
            {
                editor.getChosenEdits().isChosen(under.front()) ? (void)std::erase(chosen, under.front()) : chosen.push_back(under.front());
                editor.choose(chosen);
            }
            return;
        }
        if (under.empty())
        {
            editor.choose({});
            return;
        }
        const auto now = chosen.size() == 1 ? std::find(under.begin(), under.end(), chosen.front()) : under.end();
        const bool isNext = isAgain && now != under.end();
        editor.choose({ isNext ? under[(std::size_t)(now - under.begin() + 1) % under.size()] : under.front() });
        CORE_ASSERT(editor.getChosenEdits().getChosen().size() == 1);
    }

    void SceneWindow::chooseInBox(Edits& edits, const SceneSight& sight)
    {
        const Vector2 mouse = getMouse();
        const engine::Rectangle part = { std::min(mPressed.x, mouse.x), std::min(mPressed.y, mouse.y), std::abs(mPressed.x - mouse.x), std::abs(mPressed.y - mouse.y) };
        const bool isMore = ImGui::GetIO().KeyShift || ImGui::GetIO().KeyCtrl;
        Edits::Ids chosen = isMore ? edits.getChosen() : Edits::Ids();
        CORE_ASSERT(edits.getWorld() != nullptr);
        for (const GameObject* pObject : edits.getWorld()->list())
        {
            engine::Box box;
            const bool isIn = pObject->isInUse() && pObject->findBox(box) && isInPart(box, pObject->getPlace(), part, sight);
            if (isIn && std::find(chosen.begin(), chosen.end(), pObject->getId()) == chosen.end())
            {
                chosen.push_back(pObject->getId());
            }
        }
        for (const Sign& sign : mHasSigns ? findSigns(*edits.getWorld(), sight) : std::vector<Sign>())
        {
            if (contains(part, sign.spot) && std::find(chosen.begin(), chosen.end(), sign.pObject->getId()) == chosen.end())
            {
                chosen.push_back(sign.pObject->getId());
            }
        }
        CORE_ASSERT(chosen.size() <= edits.getWorld()->getCount());
        edits.choose(chosen);
    }
}
