#include "SceneWindow.h"

#include <algorithm>
#include <cmath>

#include <IconsFontAwesome6.h>
#include <imgui.h>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/Camera.h>

#include "AssetDrag.h"
#include "Look.h"
#include "TileMarks.h"
#include "TileWindow.h"
#include "WorldMarks.h"
#include "WorldWindow.h"
#include "editor/Editor.h"

namespace editor
{
    using engine::Vector3;
    using objects::GameObject;

    namespace
    {
        constexpr float COMPASS_EDGE = 58.0f; // From the corner to its middle
        constexpr int MOST_SKIPPED = 3; // Frames in a row while a game is in the headset, which is what has to be smooth
        constexpr float NOTHING_SEEN = 0.5f; // How large something is taken to be when it can't be seen, in metres

        void include(engine::Box& box, bool& isStarted, Vector3 place)
        {
            CORE_ASSERT(std::isfinite(place.x) && std::isfinite(place.y) && std::isfinite(place.z));
            box.lowest = isStarted ? Vector3{ std::min(box.lowest.x, place.x), std::min(box.lowest.y, place.y), std::min(box.lowest.z, place.z) } : place;
            box.highest = isStarted ? Vector3{ std::max(box.highest.x, place.x), std::max(box.highest.y, place.y), std::max(box.highest.z, place.z) } : place;
            isStarted = true;
            CORE_ASSERT(box.lowest.x <= box.highest.x);
        }
    }

    std::optional<Surround> findSurround(const Edits& edits, const Edits::Ids& ids)
    {
        std::vector<GameObject*> objects;
        for (const objects::Id id : ids)
        {
            GameObject* pChosen = edits.find(id);
            const std::vector<GameObject*> inside = pChosen != nullptr ? objects::World::list(*pChosen) : std::vector<GameObject*>();
            objects.insert(objects.end(), inside.begin(), inside.end());
        }
        CORE_ASSERT(objects.empty() || !ids.empty());
        return findSurround(objects);
    }

    std::optional<Surround> findSurround(const std::vector<GameObject*>& objects)
    {
        engine::Box around;
        bool isStarted = false;
        for (const GameObject* pObject : objects)
        {
            CORE_ASSERT(pObject != nullptr);
            engine::Box box;
            if (!pObject->findBox(box))
            {
                include(around, isStarted, pObject->getWorldPosition());
                continue;
            }
            for (int i = 0; i < 8; i++)
            {
                const Vector3 corner = { (i & 1) != 0 ? box.highest.x : box.lowest.x, (i & 2) != 0 ? box.highest.y : box.lowest.y, (i & 4) != 0 ? box.highest.z : box.lowest.z };
                include(around, isStarted, engine::transform(corner, pObject->getPlace()));
            }
        }
        CORE_ASSERT(isStarted == !objects.empty());
        return isStarted ? std::optional<Surround>({ (around.lowest + around.highest) * 0.5f, std::max(distance(around.lowest, around.highest) * 0.5f, NOTHING_SEEN) }) : std::nullopt;
    }

    SceneWindow::SceneWindow() : Window("Scene", "Scene", "The level or the prefab being built, to put things in and move them.")
    {
        mIsEdgeless = true;
        mShown = mCamera.get();
    }

    SceneWindow::~SceneWindow()
    {
        mRenderer.unload();
        mEffects.unload();
    }

    void SceneWindow::onSave(core::Data& data) const
    {
        core::Data cameras = core::Data::makeGroup();
        for (const std::pair<const std::string, core::Data>& each : mCameras)
        {
            cameras.set(each.first, each.second);
        }
        if (!mScene.empty())
        {
            cameras.set(mScene, mCamera.save());
        }
        data.set("cameras", std::move(cameras));
        data.set("tool", (std::int64_t)mTool);
        data.set("local", mIsLocal);
        data.set("middle", mIsAtMiddle);
        data.set("snaps", mSnap.isOn);
        data.set("snapMove", (double)mSnap.move);
        data.set("snapTurn", (double)mSnap.turn);
        data.set("snapScale", (double)mSnap.scale);
        data.set("grid", mHasGrid);
        data.set("signs", mHasSigns);
        CORE_ASSERT(data.has("signs"));
    }

    void SceneWindow::onLoad(const core::Data& data)
    {
        const core::Data& cameras = data.get("cameras");
        mCameras.clear();
        for (std::size_t i = 0; i < cameras.getCount() && cameras.isGroup(); i++)
        {
            mCameras[cameras.getName(i)] = cameras.at(i);
        }
        const Snap usual;
        const auto readStep = [&data](const char* pName, float fallback)
        {
            const float step = (float)data.get(pName).getNumber((double)fallback);
            return step > 0.0f ? step : fallback;
        };
        mTool = (Tool)std::clamp<std::int64_t>(data.get("tool").getWhole((std::int64_t)Tool::MOVE), 0, (std::int64_t)Tool::SCALE);
        mIsLocal = data.get("local").getFlag();
        mIsAtMiddle = data.get("middle").getFlag();
        mSnap = { data.get("snaps").getFlag(), readStep("snapMove", usual.move), readStep("snapTurn", usual.turn), readStep("snapScale", usual.scale) };
        mHasGrid = data.get("grid").getFlag(true);
        mHasSigns = data.get("signs").getFlag(true);
        mScene.clear();
        CORE_ASSERT(mSnap.move > 0.0f && mSnap.turn > 0.0f && mSnap.scale > 0.0f);
    }

    bool SceneWindow::hasKeys(int shortcut) const
    {
        CORE_ASSERT(shortcut != 0);
        const bool isTiling = getEditor().getPainter().isOn() && TileWindow::isPaintingKey(shortcut);
        return mDoing != Doing::LOOKING && (isTiling || (getEditor().getWorldPainter().isOn() && WorldWindow::isPaintingKey(shortcut)));
    }

    void SceneWindow::followScene()
    {
        const Project* pProject = getEditor().getProject();
        const OpenScene& scene = getEditor().getScene();
        const std::string name = pProject != nullptr ? pProject->target + ":" + scene.getPath() : std::string();
        CORE_ASSERT(pProject != nullptr || name.empty());
        if (name == mScene)
        {
            return;
        }
        if (!mScene.empty())
        {
            mCameras[mScene] = mCamera.save();
        }
        mScene = name;
        const auto it = mCameras.find(name);
        mCamera.load(it != mCameras.end() ? it->second : core::Data());
        const objects::World* pWorld = scene.isOpen() ? &scene.getWorld() : nullptr;
        const objects::Camera* pCamera = pWorld != nullptr && it == mCameras.end() ? pWorld->findComponent<objects::Camera>() : nullptr;
        if (pCamera != nullptr && pCamera->isFlat)
        {
            const Vector3 middle = pCamera->getObject().getWorldPosition();
            mCamera.show2D({ middle.x, middle.y, 0.0f }, pCamera->height * 1.25f);
        }
        mDrawn = {};
        mEffects.clear();
    }

    void SceneWindow::onUpdate(float dt)
    {
        followScene();
        const bool isMoving = mCamera.update(std::min(dt, 0.1f));
        Edits& edits = getEditor().getEdits();
        const objects::World* pWorld = edits.getWorld();
        if (mIsShowingFile && (!isSeen() || getDraggedAssets().empty()))
        {
            edits.hideFile();
            mIsShowingFile = false;
        }
        if (!isSeen() || pWorld == nullptr || mArea.width <= 0)
        {
            if (mDoing != Doing::NOTHING && !isSeen())
            {
                giveUp();
            }
            return;
        }
        const Player& player = getEditor().getPlayer();
        const bool isLive = player.getState() == Player::State::PLAYING || player.isStepping();
        const Edits& chosen = getEditor().getChosenEdits();
        const int globalVersion = pWorld->getGlobal() != nullptr ? pWorld->getGlobal()->getVersion() : 0;
        const int files = getEditor().getHost().countReloads() + getEditor().getFiles().getVersion();
        const bool isPainting = getEditor().getPainter().isOn() || getEditor().getWorldPainter().isOn(); // An outline would be in the way of it
        const WorldPainter& painter = getEditor().getWorldPainter();
        const bool hidesGrid = painter.isOn() && painter.brush.page != WorldPainter::Page::BLOCKS;
        Drawn wanted = { pWorld, pWorld->getVersion() + globalVersion, files, mArea.width, mArea.height, mHasGrid && !hidesGrid, mPart, isPainting ? Edits::Ids() : chosen.getChosen(), getEditor().getSettings().getBounces() };
        playEffects(*pWorld, edits, std::min(dt, 0.1f));
        const engine::Camera3D camera = mCamera.get();
        const bool hasMoved = distance(camera.position, mShown.position) + distance(camera.target, mShown.target) > 0.0f || camera.fovy != mShown.fovy || camera.projection != mShown.projection;
        if (isMoving || isLive || hasMoved || mHasEffects || wanted != mDrawn)
        {
            mFramesDue = SceneRenderer::FRAMES_TO_SETTLE;
        }
        CORE_ASSERT(mFramesDue >= 0);
        const bool canSkip = player.getGame().isPacedByHeadset() && !isMoving && !hasMoved && mFramesSkipped < MOST_SKIPPED;
        mFramesSkipped = canSkip ? mFramesSkipped + 1 : 0;
        if (mFramesDue > 0 && !canSkip)
        {
            mFramesDue--;
            mDrawn = std::move(wanted);
            render(*pWorld, chosen);
        }
    }

    void SceneWindow::playEffects(const objects::World& world, const Edits& edits, float dt)
    {
        const std::vector<std::string>& files = getEditor().getSettings().getFiles();
        const bool isPlaying = getEditor().getPlayer().isPlaying(); // The game shows its own
        CORE_ASSERT(dt >= 0.0f);
        if (isPlaying)
        {
            mHasEffects ? mEffects.clear() : void();
            mHasEffects = false;
            return;
        }
        files.empty() ? void() : mEffects.setSettings(getEditor().getFiles().getFolder() + "/config/" + files.front(), getEditor().getFiles().getVersion());
        const bool hadSome = mHasEffects;
        mHasEffects = mEffects.update(world, edits, edits.getChosen(), dt);
        mFramesDue = hadSome && !mHasEffects ? SceneRenderer::FRAMES_TO_SETTLE : mFramesDue; // Without them again
    }

    void SceneWindow::render(const objects::World& world, const Edits& edits)
    {
        SceneRenderer::Shot shot;
        shot.camera = mCamera.get();
        shot.width = mArea.width;
        shot.height = mArea.height;
        shot.hasGrid = mDrawn.hasGrid;
        shot.is2D = mCamera.is2D();
        shot.part = mPart;
        shot.bounces = mDrawn.bounces;
        shot.isInStudio = getEditor().getScene().isPrefab() && &world == &getEditor().getScene().getWorld();
        shot.lineWidth = std::max(2.0f, 2.0f * (float)mArea.height / std::max(mSpots.height, 1.0f));
        CORE_ASSERT(shot.width > 0 && shot.height > 0);
        for (const objects::Id id : edits.getOutermost(mDrawn.chosen))
        {
            for (const GameObject* pObject : objects::World::list(*edits.find(id)))
            {
                shot.outlined.push_back(pObject);
            }
        }
        shot.pEffects = mHasEffects ? &mEffects.get() : nullptr;
        mShown = shot.camera;
        if (!engine::isWindowOpen()) // In a test
        {
            return;
        }
        if (!mRenderer.draw(world, shot))
        {
            engine::logWarning("EDITOR: there's no room on the graphics card for the Scene window's picture");
            mFramesDue = 0;
        }
        CORE_ASSERT(mShown.fovy > 0.0f);
    }

    void SceneWindow::onDraw()
    {
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
        drawBar();
        fitPicture();
        Edits& edits = getEditor().getEdits();
        if (edits.getWorld() != nullptr)
        {
            drawPicture(edits);
            return;
        }
        const Player& player = getEditor().getPlayer();
        const char* pText = player.getState() == Player::State::STARTING ? "Starting..." : player.isPlaying() ? "This scene of the game isn't made of objects" : getEditor().getProject() != nullptr ? "There's no scene open" : "There's no project open";
        const ImVec2 size = ImGui::CalcTextSize(pText);
        CORE_ASSERT(mSpots.width > 0.0f);
        ImGui::GetWindowDrawList()->AddText({ mSpots.x + (mSpots.width - size.x) * 0.5f, mSpots.y + (mSpots.height - size.y) * 0.5f }, ImGui::GetColorU32(ImGuiCol_TextDisabled), pText);
        if (mDoing != Doing::NOTHING)
        {
            giveUp();
        }
    }

    bool SceneWindow::drawButton(const char* pIcon, const char* pTip, bool isOn, const char* pCommand)
    {
        CORE_ASSERT(pIcon != nullptr && pTip != nullptr);
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(isOn ? ImGuiCol_ButtonActive : ImGuiCol_Button));
        ImGui::PushID(pTip);
        const bool isPressed = ImGui::Button(pIcon, { ImGui::GetFrameHeight() + 6.0f, 0.0f });
        ImGui::PopID();
        ImGui::PopStyleColor();
        ImGui::SetItemTooltip("%s", pTip);
        if (isPressed && pCommand != nullptr)
        {
            getEditor().use(pCommand);
        }
        ImGui::SameLine(0.0f, 2.0f);
        CORE_ASSERT(pCommand == nullptr || getEditor().getCommands().find(pCommand) != nullptr);
        return isPressed;
    }

    void SceneWindow::drawToolButtons()
    {
        const bool isTiling = getEditor().getPainter().isOn();
        const bool isShaping = getEditor().getWorldPainter().isOn();
        const bool isPainting = isTiling || isShaping;
        (void)drawButton(ICON_FA_ARROW_POINTER, "Only choose things (Q)", mTool == Tool::NONE && !isPainting, "tool none");
        (void)drawButton(ICON_FA_UP_DOWN_LEFT_RIGHT, "Move what's chosen (W)", mTool == Tool::MOVE && !isPainting, "tool move");
        (void)drawButton(ICON_FA_ROTATE, "Turn what's chosen (E)", mTool == Tool::TURN && !isPainting, "tool turn");
        (void)drawButton(ICON_FA_UP_RIGHT_AND_DOWN_LEFT_FROM_CENTER, "Stretch what's chosen (R)", mTool == Tool::SCALE && !isPainting, "tool scale");
        (void)drawButton(ICON_FA_PAINTBRUSH, "Paint with tiles (T)", isTiling, "tool paint");
        (void)drawButton(ICON_FA_MOUNTAIN_SUN, "Shape and paint the world (G)", isShaping, "tool world");
        ImGui::Dummy({ 6.0f, 1.0f });
        ImGui::SameLine(0.0f, 2.0f);
        (void)drawButton(mIsLocal ? ICON_FA_CUBE : ICON_FA_GLOBE, mIsLocal ? "Handles lie the way the object does (X)" : "Handles lie the way the world does (X)", false, "tool local");
        (void)drawButton(mIsAtMiddle ? ICON_FA_BULLSEYE : ICON_FA_LOCATION_DOT, mIsAtMiddle ? "Handles are in the middle of all that's chosen (Z)" : "Handles are where the last one chosen is (Z)", false, "tool middle");
        const bool isSnapping = mSnap.isOn != ImGui::GetIO().KeyCtrl;
        CORE_ASSERT(mSnap.move > 0.0f);
        (void)drawButton(ICON_FA_MAGNET, "Move in steps, or hold Ctrl. Right click for how large they are.", isSnapping, "tool snap");
        if (ImGui::IsItemClicked(ImGuiMouseButton_Right))
        {
            ImGui::OpenPopup("##steps");
        }
        drawSnapMenu();
        CORE_ASSERT(mSnap.turn > 0.0f);
    }

    void SceneWindow::drawSnapMenu()
    {
        if (!ImGui::BeginPopup("##steps"))
        {
            return;
        }
        ImGui::PushItemWidth(110.0f);
        ImGui::DragFloat("Metres", &mSnap.move, 0.01f, 0.01f, 100.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
        ImGui::DragFloat("Degrees", &mSnap.turn, 0.5f, 0.1f, 180.0f, "%.1f", ImGuiSliderFlags_AlwaysClamp);
        ImGui::DragFloat("Times as large", &mSnap.scale, 0.01f, 0.01f, 10.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
        ImGui::PopItemWidth();
        ImGui::EndPopup();
        CORE_ASSERT(mSnap.move > 0.0f && mSnap.turn > 0.0f);
        CORE_ASSERT(mSnap.scale > 0.0f);
    }

    void SceneWindow::drawCameraMenu()
    {
        if (!ImGui::BeginPopup("##camera"))
        {
            return;
        }
        float speed = mCamera.getSpeed();
        ImGui::PushItemWidth(130.0f);
        if (ImGui::SliderFloat("Speed", &speed, 0.1f, 200.0f, "%.1f m/s", ImGuiSliderFlags_Logarithmic))
        {
            mCamera.setSpeed(speed);
        }
        ImGui::SliderFloat("Field of view", &mCamera.fieldOfView, 20.0f, 110.0f, "%.0f degrees", ImGuiSliderFlags_AlwaysClamp);
        ImGui::PopItemWidth();
        CORE_ASSERT(mCamera.fieldOfView > 0.0f);
        CORE_ASSERT(mCamera.getSpeed() > 0.0f);
        ImGui::Separator();
        ImGui::TextDisabled("Hold the right button and use W, A, S, D, Q and E to fly.\nThe wheel changes the speed then, and Shift goes faster.\nAlt and the left button goes around, and the middle one slides.\nF goes to what's chosen.");
        ImGui::EndPopup();
    }

    void SceneWindow::drawPartMenu()
    {
        if (!ImGui::BeginPopup("##part"))
        {
            return;
        }
        for (const SurfacePart& part : getSurfaceParts())
        {
            if (ImGui::MenuItem(part.pLabel, nullptr, part.view == mPart))
            {
                core::Data given = core::Data::makeGroup();
                given.set("what", part.pName);
                getEditor().use("view show", given);
            }
            ImGui::SetItemTooltip("%s", part.pHelp);
        }
        ImGui::EndPopup();
        CORE_ASSERT(getEditor().getCommands().find("view show") != nullptr);
    }

    void SceneWindow::drawLegend() const
    {
        constexpr float EDGE = 10.0f;
        constexpr float PAD = 8.0f;
        // The same as in shown.hlsli
        static constexpr std::array<ImU32, 8> FINENESS = { IM_COL32(51, 107, 242, 255), IM_COL32(38, 191, 230, 255), IM_COL32(38, 184, 107, 255), IM_COL32(158, 204, 51, 255),
                                                           IM_COL32(245, 209, 46, 255), IM_COL32(245, 140, 36, 255), IM_COL32(230, 61, 51, 255), IM_COL32(204, 64, 179, 255) };
        if (mPart == engine::SurfaceView::LIT)
        {
            return;
        }
        const SurfacePart& part = describe(mPart);
        const std::string text = std::string(part.pLabel) + "\n" + part.pHelp;
        const bool hasLevels = mPart == engine::SurfaceView::SUN_SHADOWS || mPart == engine::SurfaceView::LAMP_SHADOWS || mPart == engine::SurfaceView::PATCHES;
        const float line = ImGui::GetTextLineHeight();
        const ImVec2 words = ImGui::CalcTextSize(text.c_str());
        const float height = words.y + (hasLevels ? line + 4.0f : 0.0f) + PAD * 2.0f;
        const ImVec2 start = { mSpots.x + EDGE, mSpots.y + mSpots.height - height - EDGE };
        ImDrawList* pDrawList = ImGui::GetWindowDrawList();
        pDrawList->AddRectFilled(start, { start.x + words.x + PAD * 2.0f, start.y + height }, IM_COL32(0, 0, 0, 180), 4.0f);
        pDrawList->AddText({ start.x + PAD, start.y + PAD }, IM_COL32_WHITE, text.c_str());
        if (hasLevels)
        {
            const float top = start.y + PAD + words.y + 4.0f;
            const float fine = ImGui::CalcTextSize("Fine ").x;
            pDrawList->AddText({ start.x + PAD, top }, IM_COL32_WHITE, "Fine");
            for (std::size_t i = 0; i < FINENESS.size(); i++)
            {
                const float left = start.x + PAD + fine + (float)i * line;
                pDrawList->AddRectFilled({ left, top }, { left + line, top + line }, FINENESS[i]);
            }
            pDrawList->AddText({ start.x + PAD + fine + (float)FINENESS.size() * line + 5.0f, top }, IM_COL32_WHITE, "Coarse");
        }
        CORE_ASSERT(!text.empty());
        CORE_ASSERT(height > 0.0f);
    }

    void SceneWindow::drawBar()
    {
        const ImGuiStyle& style = ImGui::GetStyle();
        ImGui::SetCursorPos({ ImGui::GetCursorPosX() + style.WindowPadding.x, ImGui::GetCursorPosY() + 3.0f });
        drawToolButtons();
        const float button = ImGui::GetFrameHeight() + 8.0f;
        ImGui::SameLine(std::max(ImGui::GetCursorPosX() + 6.0f, ImGui::GetWindowWidth() - button * 6.0f - style.WindowPadding.x));
        (void)drawButton("2D", "Straight from the front, for flat games: the mouse only slides and zooms, and things only move across and up", mCamera.is2D(), "view 2d");
        if (drawButton(ICON_FA_LAYER_GROUP, "What to show of surfaces, such as which way they face", mPart != engine::SurfaceView::LIT, nullptr))
        {
            ImGui::OpenPopup("##part");
        }
        drawPartMenu();
        (void)drawButton(ICON_FA_BORDER_ALL, mCamera.is2D() ? "Lines a metre apart, behind everything" : "Lines a metre apart over the ground", mHasGrid, "view grid");
        (void)drawButton(ICON_FA_LIGHTBULB, "Signs for lights, cameras and sounds", mHasSigns, "view signs");
        if (drawButton(ICON_FA_VIDEO, "The camera this is seen with", false, nullptr))
        {
            ImGui::OpenPopup("##camera");
        }
        drawCameraMenu();
        ImGui::BeginDisabled(getEditor().getEdits().getWorld() == nullptr);
        (void)drawButton(ICON_FA_CAMERA, "Save a picture of the scene in .editor/captures", false, "capture scene");
        ImGui::EndDisabled();
        ImGui::NewLine();
        CORE_ASSERT(button > 0.0f);
    }

    void SceneWindow::fitPicture()
    {
        const float unit = std::max(ImGui::GetIO().DisplayFramebufferScale.x, 0.01f); // The window's pixels for each of ImGui's
        const ImVec2 start = ImGui::GetCursorScreenPos();
        const ImVec2 room = ImGui::GetContentRegionAvail();
        mArea.x = (int)std::round(start.x * unit);
        mArea.y = (int)std::round(start.y * unit);
        mArea.width = std::max(1, (int)std::floor(room.x * unit));
        mArea.height = std::max(1, (int)std::floor(room.y * unit));
        mSpots = { (float)mArea.x / unit, (float)mArea.y / unit, (float)mArea.width / unit, (float)mArea.height / unit };
        CORE_ASSERT(mSpots.width > 0.0f);
        CORE_ASSERT(mSpots.height > 0.0f);
    }

    void SceneWindow::drawPicture(Edits& edits)
    {
        ImDrawList* pDrawList = ImGui::GetWindowDrawList();
        const ImVec2 from = { mSpots.x, mSpots.y };
        const ImVec2 to = { mSpots.x + mSpots.width, mSpots.y + mSpots.height };
        const engine::TextureHandle& picture = mRenderer.getPicture().get();
        pDrawList->AddRectFilled(from, to, IM_COL32(12, 12, 13, 255));
        if (picture.id != 0)
        {
            pDrawList->AddImage((ImTextureID)picture.id, from, to, { 0.0f, 1.0f }, { 1.0f, 0.0f });
        }
        const SceneSight sight(mShown, mSpots);
        ImGui::SetCursorScreenPos(from);
        ImGui::SetNextItemAllowOverlap();
        const ImGuiButtonFlags anyButton = ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight | ImGuiButtonFlags_MouseButtonMiddle;
        ImGui::InvisibleButton("##scene", { mSpots.width, mSpots.height }, anyButton);
        dragFiles(edits, sight);
        settlePainters();
        putHandles(sight);
        useMouse(edits, sight);
        mDoing != Doing::LOOKING ? TileWindow::readKeys(getEditor().getPainter()) : void();
        mDoing != Doing::LOOKING ? WorldWindow::readKeys(getEditor().getWorldPainter(), edits) : void();
        CORE_ASSERT(edits.getWorld() != nullptr);
        Overlay overlay(*pDrawList, sight);
        drawMarks(overlay);
        drawLegend();
        if (getEditor().getPlayer().isPlaying())
        {
            pDrawList->AddRect(from, to, ImGui::GetColorU32(PLAYING_COLOR), 0.0f, ImDrawFlags_None, 2.0f);
        }
        CORE_ASSERT(mShown.fovy > 0.0f);
    }

    void SceneWindow::drawMarks(Overlay& overlay)
    {
        const ImVec2 mouse = ImGui::GetIO().MousePos;
        CORE_ASSERT(getEditor().getEdits().getWorld() != nullptr);
        const Edits& chosen = getEditor().getChosenEdits();
        for (const objects::Id id : getEditor().getWorldPainter().isOn() ? Edits::Ids() : chosen.getChosen())
        {
            if (GameObject* pObject = chosen.find(id))
            {
                drawReach(overlay, *pObject);
            }
        }
        for (const Edits* pEdits : mHasSigns ? getEditor().listEdits() : std::vector<Edits*>())
        {
            drawSigns(overlay, findSigns(*pEdits->getWorld(), overlay.getSight()), *pEdits);
        }
        const Player& player = getEditor().getPlayer();
        const bool isElsewhere = player.isRemote() && player.getState() != Player::State::STARTING;
        if (isElsewhere || player.getGame().isInHeadset()) // There's no other way to tell where its player is
        {
            const engine::RunningGame::Eye eye = isElsewhere ? player.getRemote().getStatus().eye : player.getGame().getEye();
            engine::Camera3D seen{};
            seen.position = eye.position;
            seen.target = eye.position + eye.forward;
            seen.up = eye.up;
            seen.fovy = std::max(eye.fieldOfView, 1.0f);
            drawEye(overlay, seen, ImGui::GetColorU32(PLAYING_COLOR));
        }
        drawPainting(overlay);
        drawWorldPainting(overlay);
        drawHandles(overlay, mHandles, mPointed);
        const bool canPoint = ImGui::IsItemHovered() && mDoing == Doing::NOTHING;
        mCompass = drawCompass(overlay, { mSpots.x + mSpots.width - COMPASS_EDGE, mSpots.y + COMPASS_EDGE }, canPoint ? engine::Vector2{ mouse.x, mouse.y } : engine::Vector2{ -1.0e6f, -1.0e6f });
        if (mDoing == Doing::BOXING)
        {
            const ImVec2 low = { std::min(mPressed.x, mouse.x), std::min(mPressed.y, mouse.y) };
            const ImVec2 high = { std::max(mPressed.x, mouse.x), std::max(mPressed.y, mouse.y) };
            overlay.getList().AddRectFilled(low, high, IM_COL32(120, 170, 255, 40));
            overlay.getList().AddRect(low, high, IM_COL32(140, 185, 255, 220));
        }
        CORE_ASSERT(mCompass >= -1);
    }

    void SceneWindow::drawPainting(Overlay& overlay)
    {
        const objects::Tiles* pLayer = findPainted();
        TilePainter& painter = getEditor().getPainter();
        CORE_ASSERT(mSpots.width > 0.0f);
        if (pLayer == nullptr)
        {
            return;
        }
        const char* pFirst = painter.getTool() == TilePainter::Tool::ERASER ? "Drag: rub out" : painter.getTool() == TilePainter::Tool::TAKE ? "Drag: take what's there" : painter.getTool() == TilePainter::Tool::FILL ? "Click: fill" : "Drag: paint";
        std::string text = "On " + pLayer->getObject().getName();
        if (mCell.has_value())
        {
            drawTileMarks(overlay, *pLayer, painter.findSheet(pLayer->file), painter, *mCell);
            text += ", at " + std::to_string(mCell->x) + ", " + std::to_string(mCell->y);
        }
        drawHint(text + "      " + pFirst + "    Right click: take what's there    Shift: a line    X and Y: flip it    Esc: done");
        CORE_ASSERT(pFirst != nullptr);
    }

    void SceneWindow::drawWorldPainting(Overlay& overlay)
    {
        const WorldPainter& painter = getEditor().getWorldPainter();
        const Edits& edits = getEditor().getEdits();
        CORE_ASSERT(edits.getWorld() != nullptr);
        if (painter.isOn())
        {
            drawWorldMarks(overlay, edits, painter, ImGui::GetIO().KeyShift);
            drawHint(describeMouse(edits, painter));
        }
        CORE_ASSERT(mSpots.width > 0.0f);
    }

    void SceneWindow::drawHint(const std::string& text) const
    {
        constexpr float PAD = 8.0f;
        const ImVec2 words = ImGui::CalcTextSize(text.c_str());
        const ImVec2 low = { mSpots.x + std::max(6.0f, (mSpots.width - words.x) * 0.5f - PAD), mSpots.y + mSpots.height - words.y - PAD * 2.5f };
        ImDrawList& list = *ImGui::GetWindowDrawList();
        CORE_ASSERT(!text.empty());
        CORE_ASSERT(mSpots.height > 0.0f);
        list.AddRectFilled(low, { low.x + words.x + PAD * 2.0f, low.y + words.y + PAD }, IM_COL32(18, 19, 22, 215), 5.0f);
        list.AddText({ low.x + PAD, low.y + PAD * 0.5f }, IM_COL32(225, 228, 234, 255), text.c_str());
    }

    Vector3 SceneWindow::findGround() const
    {
        return findGround(engine::Ray{ mCamera.getPosition(), mCamera.getForward() });
    }

    Vector3 SceneWindow::findOnFlat(const engine::Ray& ray)
    {
        CORE_ASSERT(std::abs(ray.direction.z) > 0.001f);
        const Vector3 place = ray.origin - ray.direction * (ray.origin.z / ray.direction.z);
        CORE_ASSERT(std::isfinite(place.x) && std::isfinite(place.y));
        return { place.x, place.y, 0.0f };
    }

    Vector3 SceneWindow::findGround(const engine::Ray& ray) const
    {
        constexpr float FURTHEST = 200.0f; // Metres
        if (mCamera.is2D() && std::abs(ray.direction.z) > 0.5f) // It can still be turning that way
        {
            return findOnFlat(ray);
        }
        const Edits& edits = getEditor().getEdits();
        std::vector<objects::World::Met> met = edits.getWorld() != nullptr ? edits.getWorld()->castRay(ray) : std::vector<objects::World::Met>();
        std::erase_if(met, [&edits](const objects::World::Met& each) { return edits.isShownFile(*each.pObject); });
        CORE_ASSERT(mCamera.getAway() > 0.0f);
        if (!met.empty() && met.front().hit.distance < FURTHEST)
        {
            return met.front().hit.point;
        }
        const float away = ray.direction.y != 0.0f ? -ray.origin.y / ray.direction.y : 0.0f;
        const Vector3 place = away > 0.0f && away < FURTHEST ? ray.origin + ray.direction * away : ray.origin + ray.direction * mCamera.getAway();
        CORE_ASSERT(std::isfinite(place.x));
        return place;
    }
}
