#include "GameWindow.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <optional>

#include <IconsFontAwesome6.h>
#include <imgui.h>

#include <core/Assert.h>
#include <engine/Display.h>
#include <engine/Input.h>
#include <engine/Tools.h>
#include <objects/Element.h>
#include <objects/World.h>

#include "Look.h"
#include "RewindStrip.h"
#include "StageWindow.h"
#include "editor/Editor.h"

namespace editor
{
    using objects::GameObject;
    using objects::World;

    namespace
    {
        constexpr float SHARP_ROWS = 1080.0f; // Menus in the headset have as many as the game's window, so at least these
        constexpr std::array<const char*, 3> EYES = { "Left eye", "Right eye", "Both eyes" }; // In ShownEyes' order
        constexpr std::array<std::string_view, 3> EYE_NAMES = { "left", "right", "both" };

        struct Shape
        {
            const char* pName;
            int width; // 0 for whatever there's room for
            int height;
            bool isExact; // So many pixels, rather than as large as fits
        };

        constexpr std::array<Shape, 9> SHAPES = { {
            { "Fill the window", 0, 0, false },
            { "16:9", 16, 9, false },
            { "16:10", 16, 10, false },
            { "4:3", 4, 3, false },
            { "Phone upright, 9:16", 9, 16, false },
            { "1280x720", 1280, 720, true },
            { "1920x1080", 1920, 1080, true },
            { "2560x1440", 2560, 1440, true },
            { "3840x2160", 3840, 2160, true },
        } };

        int findShape(const std::string& name)
        {
            const auto it = std::find_if(SHAPES.begin(), SHAPES.end(), [&name](const Shape& shape) { return shape.pName == name; });
            return it != SHAPES.end() ? (int)(it - SHAPES.begin()) : -1;
        }

        void writeMiddle(const char* pText, ImVec2 corner, ImVec2 size)
        {
            CORE_ASSERT(pText != nullptr);
            CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
            const ImVec2 text = ImGui::CalcTextSize(pText);
            const ImVec2 place = { corner.x + (size.x - text.x) / 2.0f, corner.y + (size.y - text.y) / 2.0f };
            ImGui::GetWindowDrawList()->AddText(place, ImGui::GetColorU32(ImGuiCol_TextDisabled), pText);
        }
    }

    GameWindow::GameWindow() : Window("Game", "Game", "The game itself, once Play is pressed.")
    {
        mIsEdgeless = true;
    }

    void GameWindow::onCommands(Commands& commands)
    {
        using Outcome = core::Result<core::Data>;
        const auto setShape = [this](const core::Data& given) -> Outcome
        {
            const int shape = findShape(given.get("shape").getText());
            if (shape < 0)
            {
                return Outcome::failure("there's no such shape; \"game list_shapes\" lists them");
            }
            mShape = shape;
            return core::Data(SHAPES[(std::size_t)shape].pName);
        };
        const auto listShapes = [](const core::Data&) -> Outcome
        {
            core::Data names = core::Data::makeList();
            for (const Shape& shape : SHAPES)
            {
                names.add(shape.pName);
            }
            return names;
        };
        const auto mute = [this](const core::Data& given) -> Outcome
        {
            Player& player = getEditor().getPlayer();
            player.setMuted(given.get("on").getFlag(!player.isMuted()));
            return core::Data(player.isMuted());
        };
        commands.add({ .name = "game set_shape", .help = "Sets the size or shape of the game's picture", .run = setShape, .arguments = { { "shape", "such as 16:9 or 1920x1080" } } });
        commands.add({ .name = "game list_shapes", .help = "Lists the sizes and shapes the game's picture can have", .run = listShapes });
        commands.add({ .name = "game mute", .help = "Turns the game's sound off, or on again", .run = mute, .arguments = { { "on", "whether to silence it, or the other way round from now unless given", false, Argument::Kind::FLAG } } });
        const auto showFacts = [this](const core::Data& given) -> Outcome { return core::Data(mShowsFacts = given.get("on").getFlag(!mShowsFacts)); };
        commands.add({ .name = "game facts", .help = "Shows how fast the game runs over its picture", .run = showFacts, .arguments = { { "on", "yes or no, or the other way round from now unless given", false, Argument::Kind::FLAG } } });
        addEyeCommands(commands);
        CORE_ASSERT(commands.find("game mute") != nullptr);
    }

    void GameWindow::addEyeCommands(Commands& commands)
    {
        const auto show = [this](const core::Data& given) -> core::Result<core::Data>
        {
            const auto it = std::find(EYE_NAMES.begin(), EYE_NAMES.end(), given.get("eyes").getText());
            if (it == EYE_NAMES.end())
            {
                return core::Result<core::Data>::failure("it can be left, right or both");
            }
            getEditor().getPlayer().setShownEyes((engine::ShownEyes)(it - EYE_NAMES.begin()));
            return core::Data(std::string(*it));
        };
        commands.add({ .name = "game show_eyes", .help = "Chooses which eyes' pictures are shown for a game that's in the headset", .run = show, .arguments = { { "eyes", "left, right or both" } } });
        CORE_ASSERT(commands.find("game show_eyes") != nullptr);
        CORE_ASSERT(EYES.size() == EYE_NAMES.size());
    }

    void GameWindow::onSave(core::Data& data) const
    {
        data.set("shape", SHAPES[(std::size_t)mShape].pName);
        data.set("facts", mShowsFacts);
        const Player& player = getEditor().getPlayer();
        data.set("muted", player.isMuted());
        data.set("vr", player.isVrOn());
        data.set("eyes", std::string(EYE_NAMES[(std::size_t)player.getShownEyes()]));
    }

    void GameWindow::onLoad(const core::Data& data)
    {
        mShape = std::max(0, findShape(data.get("shape").getText()));
        mShowsFacts = data.get("facts").getFlag();
        Player& player = getEditor().getPlayer();
        player.setMuted(data.get("muted").getFlag());
        player.setVr(data.get("vr").getFlag() && engine::Headset::isBuiltIn());
        const auto it = std::find(EYE_NAMES.begin(), EYE_NAMES.end(), data.get("eyes").getText());
        player.setShownEyes(it != EYE_NAMES.end() ? (engine::ShownEyes)(it - EYE_NAMES.begin()) : engine::ShownEyes::LEFT);
        CORE_ASSERT((std::size_t)mShape < SHAPES.size());
    }

    void GameWindow::takeInput()
    {
        mIsReleased = false;
        getEditor().show(*this);
    }

    void GameWindow::releaseInput()
    {
        mIsReleased = true;
        forgetInput();
    }

    void GameWindow::forgetInput()
    {
        mArea.hasKeys = false;
        mArea.hasMouse = false;
    }

    void GameWindow::setAskedSize(int width, int height)
    {
        CORE_ASSERT(width >= 0 && height >= 0);
        CORE_ASSERT((width > 0) == (height > 0));
        mAskedWidth = width;
        mAskedHeight = height;
        if (width > 0) // Even while another tab covers it
        {
            mArea.width = width;
            mArea.height = height;
        }
    }

    void GameWindow::fitPicture(float width, float height)
    {
        CORE_ASSERT(width > 0.0f && height > 0.0f);
        const Shape shape = mAskedWidth > 0 ? Shape{ nullptr, mAskedWidth, mAskedHeight, true } : SHAPES[(std::size_t)mShape];
        if (shape.isExact)
        {
            mArea.width = shape.width;
            mArea.height = shape.height;
        }
        else
        {
            const float ratio = shape.width > 0 ? (float)shape.width / (float)shape.height : width / height;
            const bool hasHeadset = getEditor().getPlayer().getGame().hasHeadset();
            const float finer = hasHeadset ? std::max(1.0f, SHARP_ROWS / std::min(height, width / ratio)) : 1.0f;
            mArea.width = std::max(1, (int)std::floor(std::min(width, height * ratio) * finer + 0.01f));
            mArea.height = std::max(1, (int)std::floor(std::min(height, width / ratio) * finer + 0.01f));
        }
        // A fixed size is shown smaller when there isn't room, but never larger, which would only blur it
        mArea.scale = std::max({ 1.0f, (float)mArea.width / width, (float)mArea.height / height });
        CORE_ASSERT(mArea.width > 0 && mArea.height > 0);
    }

    void GameWindow::onDraw()
    {
        Player& player = getEditor().getPlayer();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
        CORE_ASSERT(getEditor().getProject() != nullptr || !player.isPlaying());
        drawBar(player);
        if (getEditor().getStage().isOpen())
        {
            drawStageRow(getEditor());
        }
        if (getEditor().getProject() != nullptr)
        {
            drawPicture(player);
        }
        else
        {
            drawChoices();
        }
    }

    void GameWindow::drawChoices()
    {
        const std::vector<Project>& projects = getEditor().getProjects();
        CORE_ASSERT(getEditor().getProject() == nullptr);
        CORE_ASSERT(ImGui::GetWindowWidth() > 0.0f);
        const float width = 260.0f;
        const float edge = std::max(8.0f, (ImGui::GetWindowWidth() - width) / 2.0f);
        ImGui::SetCursorPos({ edge, ImGui::GetCursorPosY() + 24.0f });
        if (ImGui::BeginChild("##projects", { width, std::max(1.0f, ImGui::GetContentRegionAvail().y - 8.0f) }))
        {
            ImGui::TextDisabled("%s", projects.empty() ? "There are no projects here" : "Choose a project to open");
            ImGui::Spacing();
            for (const Project& project : projects)
            {
                if (ImGui::Button(project.name.c_str(), { ImGui::GetContentRegionAvail().x, 0.0f }))
                {
                    core::Data given = core::Data::makeGroup();
                    given.set("name", project.target);
                    getEditor().use("project open", given);
                }
            }
        }
        ImGui::EndChild();
    }

    void GameWindow::drawEyeChoice(const Player& player)
    {
        const std::size_t shown = (std::size_t)player.getShownEyes();
        CORE_ASSERT(shown < EYES.size());
        if (!player.getGame().hasHeadset()) // There'd be no eyes to choose from
        {
            return;
        }
        ImGui::SameLine();
        ImGui::SetNextItemWidth(110.0f);
        if (ImGui::BeginCombo("##eyes", EYES[shown]))
        {
            for (std::size_t i = 0; i < EYES.size(); i++)
            {
                if (ImGui::Selectable(EYES[i], i == shown))
                {
                    core::Data given = core::Data::makeGroup();
                    given.set("eyes", std::string(EYE_NAMES[i]));
                    getEditor().use("game show_eyes", given);
                }
            }
            ImGui::EndCombo();
        }
        ImGui::SetItemTooltip("Which of the headset's pictures to show");
        CORE_ASSERT(!player.isRemote());
    }

    void GameWindow::drawShapeChoice()
    {
        const bool isAsked = mAskedWidth > 0;
        CORE_ASSERT((std::size_t)mShape < SHAPES.size());
        CORE_ASSERT(!isAsked || mAskedHeight > 0);
        ImGui::BeginDisabled(isAsked);
        ImGui::SetNextItemWidth(170.0f);
        if (ImGui::BeginCombo("##shape", isAsked ? "The phone's shape" : SHAPES[(std::size_t)mShape].pName))
        {
            for (std::size_t i = 0; i < SHAPES.size(); i++)
            {
                if (ImGui::Selectable(SHAPES[i].pName, (int)i == mShape))
                {
                    mShape = (int)i;
                }
            }
            ImGui::EndCombo();
        }
        ImGui::EndDisabled();
        if (isAsked && ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip | ImGuiHoveredFlags_AllowWhenDisabled))
        {
            ImGui::SetTooltip("The phone that's connected decides. The Phone window can turn that off.");
        }
    }

    void GameWindow::drawBar(Player& player)
    {
        const ImGuiStyle& style = ImGui::GetStyle();
        CORE_ASSERT((std::size_t)mShape < SHAPES.size());
        ImGui::SetCursorPos({ ImGui::GetCursorPosX() + style.WindowPadding.x, ImGui::GetCursorPosY() + 3.0f });
        drawShapeChoice();
        drawEyeChoice(player);
        ImGui::SameLine();
        ImGui::AlignTextToFramePadding();
        if (mArea.scale > 1.001f)
        {
            ImGui::TextDisabled("%dx%d, shown at %.0f%%", mArea.width, mArea.height, (double)(100.0f / mArea.scale));
        }
        else
        {
            ImGui::TextDisabled("%dx%d", mArea.width, mArea.height);
        }
        const float button = ImGui::GetFrameHeight() + 6.0f;
        ImGui::SameLine(std::max(ImGui::GetCursorPosX(), ImGui::GetWindowWidth() - (button + style.ItemSpacing.x) * 3.0f - style.WindowPadding.x));
        ImGui::BeginDisabled(player.getGame().getPicture().id == 0 || player.isRemote());
        if (ImGui::Button(ICON_FA_CAMERA "##capture", { button, 0.0f }))
        {
            getEditor().use("capture game");
        }
        ImGui::EndDisabled();
        ImGui::SetItemTooltip("Save a picture of the game in .editor/captures");
        ImGui::SameLine();
        if (ImGui::Button(player.isMuted() ? ICON_FA_VOLUME_XMARK "##mute" : ICON_FA_VOLUME_HIGH "##mute", { button, 0.0f }))
        {
            getEditor().use("game mute");
        }
        ImGui::SetItemTooltip("%s", player.isMuted() ? "Turn the game's sound back on" : "Turn the game's sound off");
        ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(mShowsFacts ? ImGuiCol_ButtonActive : ImGuiCol_Button));
        if (ImGui::Button(ICON_FA_CHART_SIMPLE "##facts", { button, 0.0f }))
        {
            getEditor().use("game facts");
        }
        ImGui::PopStyleColor();
        ImGui::SetItemTooltip("How fast the game runs");
    }

    std::string GameWindow::describeNothing(const Player& player)
    {
        const bool isStarting = player.getState() == Player::State::STARTING;
        CORE_ASSERT(!isStarting || player.isPlaying());
        if (player.isRemote())
        {
            return isStarting ? "Waiting for the game to answer..." : "The game draws on its own screen. The Scene window shows its objects.";
        }
        const Builder& builder = getEditor().getBuilder();
        if (player.isPlaying())
        {
            return "Starting...";
        }
        CORE_ASSERT(!player.isPaused());
        return builder.isBuilding() ? "Building... " + builder.getProgress() : "Press Play to start the game";
    }

    void GameWindow::drawPicture(const Player& player)
    {
        CORE_ASSERT((std::size_t)mShape < SHAPES.size());
        const float unit = std::max(ImGui::GetIO().DisplayFramebufferScale.x, 0.01f); // The window's pixels for each of ImGui's
        ImVec2 start = ImGui::GetCursorScreenPos();
        start = { std::round(start.x * unit), std::round(start.y * unit) };
        const ImVec2 room = ImGui::GetContentRegionAvail();
        const float width = std::max(1.0f, std::floor(room.x * unit));
        const float height = std::max(1.0f, std::floor(room.y * unit));
        fitPicture(width, height);
        const ImVec2 shown = { (float)mArea.width / mArea.scale, (float)mArea.height / mArea.scale };
        mArea.x = (int)(start.x + std::floor((width - shown.x) / 2.0f));
        mArea.y = (int)(start.y + std::floor((height - shown.y) / 2.0f));

        const ImVec2 corner = { start.x / unit, start.y / unit };
        const ImVec2 end = { corner.x + width / unit, corner.y + height / unit };
        ImDrawList* pDrawList = ImGui::GetWindowDrawList();
        pDrawList->AddRectFilled(corner, end, IM_COL32(12, 12, 13, 255));
        const engine::TextureHandle& picture = player.getGame().getPicture();
        const ImVec2 from = { (float)mArea.x / unit, (float)mArea.y / unit };
        const ImVec2 to = { from.x + shown.x / unit, from.y + shown.y / unit };
        if (player.getGame().isStarted() && picture.id != 0 && player.getState() != Player::State::STARTING && !player.isRemote())
        {
            pDrawList->AddImage((ImTextureID)picture.id, from, to, { 0.0f, 1.0f }, { 1.0f, 0.0f });
        }
        else
        {
            writeMiddle(describeNothing(player).c_str(), corner, { width / unit, height / unit });
        }
        CORE_ASSERT(mArea.scale >= 1.0f);
        ImGui::SetCursorScreenPos(from);
        const ImGuiButtonFlags anyButton = ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight | ImGuiButtonFlags_MouseButtonMiddle;
        ImGui::SetNextItemAllowOverlap(); // For the strip
        ImGui::InvisibleButton("##game", { std::max(1.0f, to.x - from.x), std::max(1.0f, to.y - from.y) }, anyButton);
        const bool isUsed = ImGui::IsItemHovered() || ImGui::IsItemActive();
        if (ImGui::IsItemActivated())
        {
            mIsReleased = false;
        }
        const bool isTaken = ImGui::IsWindowFocused() && !mIsReleased && player.getState() == Player::State::PLAYING;
        mArea.hasKeys = isTaken && !player.isRemote();
        mArea.hasMouse = !player.isRemote() && player.getState() == Player::State::PLAYING && (isUsed || (isTaken && engine::isMouseLocked())) && !(mIsReleased && !ImGui::IsItemActive());
        if (!player.isPlaying() && player.getGame().isStarted() && picture.id != 0)
        {
            useCanvases(from, to);
        }
        if (getEditor().getStage().isOpen() && player.isPlaying())
        {
            drawStageNotes(getEditor(), from, to);
        }
        if (mShowsFacts && player.isPlaying() && player.getGame().isStarted())
        {
            drawFacts(player, from);
        }
        if (player.isPaused() && player.canRewind())
        {
            useStrip(player, from, to);
        }
    }

    void GameWindow::useStrip(const Player& player, const ImVec2& from, const ImVec2& to)
    {
        CORE_ASSERT(player.canRewind());
        const std::optional<std::size_t> moment = drawRewindStrip(player.getRewinder(), from, to);
        if (moment.has_value())
        {
            CORE_ASSERT(*moment < player.getRewinder().getCount());
            core::Data given = core::Data::makeGroup();
            given.set("to", player.getRewinder().getSecondsBack(*moment));
            getEditor().use("play rewind", given);
        }
    }

    void GameWindow::useCanvases(const ImVec2& from, const ImVec2& to)
    {
        const World* pLevel = getEditor().getEdits().getWorld();
        if (pLevel == nullptr || to.x <= from.x || mArea.width <= 0)
        {
            return;
        }
        const float unit = (to.x - from.x) / (float)mArea.width; // ImGui's for each of the game's pixels
        const ImVec2 mouse = ImGui::GetIO().MousePos;
        CORE_ASSERT(unit > 0.0f);
        if (ImGui::IsItemClicked(ImGuiMouseButton_Left))
        {
            const engine::Vector2 pixel = { (mouse.x - from.x) / unit, (mouse.y - from.y) / unit };
            const GameObject* pFound = pLevel->getGlobal() != nullptr ? pLevel->getGlobal()->findOnCanvas(pixel) : nullptr;
            pFound = pFound == nullptr ? pLevel->findOnCanvas(pixel) : pFound;
            getEditor().choose(pFound != nullptr ? Edits::Ids{ pFound->getId() } : Edits::Ids());
        }
        Edits& edits = getEditor().getChosenEdits();
        for (const objects::Id id : Edits::Ids(edits.getChosen()))
        {
            const GameObject* pObject = edits.find(id);
            const std::optional<engine::Rectangle> area = pObject != nullptr ? edits.getWorld()->findCanvasArea(*pObject) : std::nullopt;
            if (area.has_value() && area->width > 0.0f)
            {
                const ImVec2 start = { from.x + area->x * unit, from.y + area->y * unit };
                ImGui::GetWindowDrawList()->AddRect(start, { start.x + area->width * unit, start.y + area->height * unit }, IM_COL32(255, 150, 40, 255), 0.0f, 0, 1.5f);
            }
        }
        const GameObject* pChosen = edits.getChosen().size() == 1 ? edits.find(edits.getChosen().front()) : nullptr;
        if (pChosen != nullptr && ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left))
        {
            const ImVec2 moved = ImGui::GetIO().MouseDelta;
            const float scale = engine::uiScaleFor(mArea.width, mArea.height, engine::Pointer::MOUSE);
            dragElement(*pChosen, engine::Vector2{ moved.x, moved.y } / (unit * scale));
        }
        if (ImGui::IsItemDeactivated())
        {
            edits.letGo();
        }
    }

    void GameWindow::dragElement(const GameObject& chosen, engine::Vector2 by)
    {
        Edits& edits = getEditor().getChosenEdits();
        objects::Element* pFree = nullptr;
        // Bounded: each is further out. What's in a row or column goes where that goes.
        for (const GameObject* pObject = &chosen; pObject != nullptr && pFree == nullptr; pObject = pObject->getParent())
        {
            for (const std::unique_ptr<objects::Component>& pComponent : pObject->getComponents())
            {
                objects::Element* pElement = pComponent->getElement();
                pFree = pElement != nullptr && pElement->isFree() ? pElement : pFree;
            }
        }
        if (pFree == nullptr || (by.x == 0.0f && by.y == 0.0f))
        {
            return;
        }
        using ui::Anchor;
        const Anchor anchor = pFree->anchor;
        const bool isRight = anchor == Anchor::TOP_RIGHT || anchor == Anchor::RIGHT || anchor == Anchor::BOTTOM_RIGHT;
        const bool isBottom = anchor == Anchor::BOTTOM_LEFT || anchor == Anchor::BOTTOM || anchor == Anchor::BOTTOM_RIGHT;
        const engine::Vector2 offset = { pFree->offset.x + (isRight ? -by.x : by.x), pFree->offset.y + (isBottom ? -by.y : by.y) }; // Which is counted inwards
        const Edits::Outcome outcome = edits.set({ pFree->getObject().getId() }, pFree->getType() + ".offset", objects::writeValue(offset), true);
        CORE_ASSERT(outcome.isOk());
    }

    void GameWindow::drawFacts(const Player& player, const ImVec2& corner) const
    {
        const engine::HostedGame& game = player.getGame();
        CORE_ASSERT(game.isStarted());
        const float seconds = ImGui::GetIO().Framerate > 0.0f ? 1.0f / ImGui::GetIO().Framerate : 0.0f;
        std::string text = engine::format("%.0f frames a second, %.1f ms each\nThe game's own share: %.1f ms\n%dx%d", (double)ImGui::GetIO().Framerate, (double)seconds * 1000.0,
                                          game.getSeconds() * 1000.0, mArea.width, mArea.height);
        const std::string scene = game.getSceneName();
        text += scene.empty() ? std::string() : "\nScene: " + scene;
        CORE_ASSERT(!text.empty());
        const ImVec2 size = ImGui::CalcTextSize(text.c_str());
        const ImVec2 start = { corner.x + 8.0f, corner.y + 8.0f };
        ImDrawList* pDrawList = ImGui::GetWindowDrawList();
        pDrawList->AddRectFilled(start, { start.x + size.x + 16.0f, start.y + size.y + 12.0f }, IM_COL32(0, 0, 0, 170), 4.0f);
        pDrawList->AddText({ start.x + 8.0f, start.y + 6.0f }, IM_COL32_WHITE, text.c_str());
    }
}
