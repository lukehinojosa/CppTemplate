#include "TileWindow.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <utility>

#include <IconsFontAwesome6.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>

#include "Look.h"
#include "Text.h"
#include "TileMarks.h"
#include "editor/Editor.h"

namespace editor
{
    using engine::TileName;
    using engine::TilePlace;
    using engine::TileSheet;
    using objects::Tiles;
    using Tool = TilePainter::Tool;

    namespace
    {
        constexpr ImVec4 CHOSEN = { 0.20f, 0.42f, 0.74f, 1.0f };
        constexpr ImU32 EDGE = IM_COL32(120, 190, 255, 255);

        [[nodiscard]] bool drawToggle(const char* pLabel, bool isOn, const char* pHelp)
        {
            CORE_ASSERT(pLabel != nullptr);
            ImGui::PushStyleColor(ImGuiCol_Button, isOn ? CHOSEN : ImGui::GetStyleColorVec4(ImGuiCol_FrameBg));
            const bool isPressed = ImGui::Button(pLabel);
            ImGui::PopStyleColor();
            pHelp != nullptr ? ImGui::SetItemTooltip("%s", pHelp) : void();
            return isPressed;
        }

        void drawHeading(const char* pText, const char* pHelp)
        {
            CORE_ASSERT(pText != nullptr);
            ImGui::Spacing();
            ImGui::TextUnformatted(pText);
            if (pHelp != nullptr)
            {
                ImGui::SameLine();
                ImGui::TextDisabled("%s", pHelp);
            }
        }

        std::array<ImVec2, 4> findCorners(ImVec2 low, ImVec2 high)
        {
            CORE_ASSERT(low.x <= high.x);
            CORE_ASSERT(low.y <= high.y);
            return { low, ImVec2{ high.x, low.y }, high, ImVec2{ low.x, high.y } };
        }

        // Which of the words for it a shape goes by
        const char* describeShape(const engine::TileShape& shape)
        {
            CORE_ASSERT(shape.left >= 0.0f && shape.right >= 0.0f);
            return shape.isPlatform ? "Platform" : !shape.isSolid ? "Only looks" : shape.isSlope() ? "Slope" : "Wall";
        }
    }

    const std::array<TileWindow::ToolLabel, 5> TileWindow::TOOLS = { {
        { TilePainter::Tool::BRUSH, "brush", ICON_FA_PAINTBRUSH, "Brush (B). Hold Shift for a line from where you were.", ImGuiKey_B },
        { TilePainter::Tool::BOX, "box", ICON_FA_VECTOR_SQUARE, "Box (U), from corner to corner", ImGuiKey_U },
        { TilePainter::Tool::FILL, "fill", ICON_FA_FILL_DRIP, "Fill (G) everything alike that's joined, inside of what's painted", ImGuiKey_G },
        { TilePainter::Tool::ERASER, "eraser", ICON_FA_ERASER, "Eraser (E)", ImGuiKey_E },
        { TilePainter::Tool::TAKE, "take", ICON_FA_EYE_DROPPER, "Take (I) what's painted, to paint more of it. A click with the right mouse button does it with any tool.", ImGuiKey_I },
    } };

    TileWindow::TileWindow() : Window(TITLE, "Create/Tile Painter", "For painting levels with tiles, which are parts of a drawing.")
    {
        mBeside = "Inspector";
    }

    bool TileWindow::isPaintingKey(int shortcut)
    {
        constexpr std::array<int, 4> OTHERS = { ImGuiKey_X, ImGuiKey_Y, ImGuiKey_Z, ImGuiKey_Escape };
        CORE_ASSERT(shortcut != 0);
        const bool isTool = std::any_of(TOOLS.begin(), TOOLS.end(), [shortcut](const ToolLabel& tool) { return tool.key == shortcut; });
        return isTool || std::find(OTHERS.begin(), OTHERS.end(), shortcut) != OTHERS.end();
    }

    bool TileWindow::hasKeys(int shortcut) const
    {
        CORE_ASSERT(shortcut != 0);
        return getEditor().getPainter().isOn() && isPaintingKey(shortcut);
    }

    void TileWindow::readKeys(TilePainter& painter)
    {
        const auto isPressed = [](ImGuiKey key) { return ImGui::Shortcut(key, ImGuiInputFlags_RouteFocused); };
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
        if (!painter.isOn() || ImGui::GetIO().WantTextInput)
        {
            return;
        }
        for (const ToolLabel& tool : TOOLS)
        {
            isPressed((ImGuiKey)tool.key) ? painter.setTool(tool.tool) : void();
        }
        constexpr std::array<std::pair<ImGuiKey, TileStamp::Turn>, 3> TURNS = { { { ImGuiKey_X, TileStamp::Turn::FLIP_X }, { ImGuiKey_Y, TileStamp::Turn::FLIP_Y }, { ImGuiKey_Z, TileStamp::Turn::RIGHT } } };
        for (const std::pair<ImGuiKey, TileStamp::Turn>& turn : TURNS)
        {
            isPressed(turn.first) ? painter.setStamp(painter.getStamp().turned(turn.second)) : void();
        }
        if (isPressed(ImGuiKey_Escape))
        {
            painter.isPainting() ? painter.giveUp() : painter.setOn(false);
        }
        CORE_ASSERT(painter.isOn() || !painter.isPainting());
    }

    void TileWindow::useLater(const std::string& command, const std::vector<std::pair<std::string, core::Data>>& values)
    {
        core::Data given = core::Data::makeGroup();
        std::for_each(values.begin(), values.end(), [&given](const std::pair<std::string, core::Data>& value) { given.set(value.first, value.second); });
        CORE_ASSERT(getEditor().getCommands().find(command) != nullptr);
        mLater.emplace_back([this, command, given]() { getEditor().use(command, given); });
    }

    void TileWindow::onDraw()
    {
        Editor& editor = getEditor();
        CORE_ASSERT(mLater.empty());
        if (editor.getProject() == nullptr || editor.getEdits().getWorld() == nullptr)
        {
            ImGui::TextDisabled("%s", editor.getProject() == nullptr ? "There's no project open" : "Open a level to paint in it");
            return;
        }
        Tiles* pLayer = editor.getPainter().findLayer(editor.listEdits());
        const TileSheet* pSheet = pLayer != nullptr && !pLayer->file.empty() ? editor.getPainter().findSheet(pLayer->file) : nullptr;
        if (!mCutting.empty())
        {
            drawCutting(mCutting);
        }
        else if (pLayer == nullptr || pLayer->file.empty())
        {
            drawStart();
        }
        else if (pSheet == nullptr || !pSheet->isRead())
        {
            pSheet != nullptr ? drawCutting(pLayer->file) : ImGui::TextWrapped("%s isn't there any more. Choose another drawing for this layer in the Inspector.", pLayer->file.c_str());
            pSheet == nullptr ? drawLayers(*pLayer) : void();
        }
        else
        {
            drawPainting(*pLayer, *pSheet);
            readKeys(editor.getPainter());
        }
        for (const std::function<void()>& act : std::exchange(mLater, {}))
        {
            act();
        }
        CORE_ASSERT(mLater.empty());
    }

    void TileWindow::drawStart()
    {
        ImGui::Spacing();
        ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * 1.45f);
        ImGui::TextUnformatted("Paint a level");
        ImGui::PopFont();
        ImGui::PushTextWrapPos(0.0f);
        ImGui::TextDisabled("Ground, walls and platforms, drawn with the mouse right in the Scene window. There are simple tiles to begin with, and anyone can draw over them later.");
        ImGui::PopTextWrapPos();
        ImGui::Spacing();
        for (const bool isFromAbove : { false, true })
        {
            const std::string path = isFromAbove ? "assets/tiles/simple-tiles-from-above.aseprite" : "assets/tiles/simple-tiles.aseprite";
            if (ImGui::Button(isFromAbove ? "Simple Tiles, From Above" : "Simple Tiles, From the Side", { -FLT_MIN, 0.0f }))
            {
                const bool isThere = getEditor().getFiles().find(path) != nullptr;
                isThere ? useLater("tiles use", { { "path", path } }) : useLater("tiles new", { { "view", isFromAbove ? "top-down" : "side" } });
            }
            CORE_ASSERT(!path.empty());
        }
        drawHeading("Or a drawing of yours", nullptr);
        drawDrawings();
        CORE_ASSERT(getEditor().getProject() != nullptr);
    }

    void TileWindow::drawDrawings()
    {
        Editor& editor = getEditor();
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputTextWithHint("##search", "Find a drawing", &mSearch);
        int count = 0;
        for (const ProjectFiles::Entry& entry : editor.getFiles().getAll())
        {
            if (entry.isFolder || !Drawings::canOpen(entry.path) || !ProjectFiles::isAsset(entry.path) || !hasText(entry.path, mSearch))
            {
                continue;
            }
            const bool isCut = editor.getImporter().getChoices(entry.path).tiles.isAny();
            count++;
            ImGui::PushID(entry.path.c_str());
            if (ImGui::Selectable(Drawings::getName(entry.path).c_str()))
            {
                isCut ? useLater("tiles use", { { "path", entry.path } }) : (void)(mCutting = entry.path);
            }
            ImGui::SetItemTooltip("%s", entry.path.c_str());
            if (isCut)
            {
                ImGui::SameLine();
                ImGui::TextDisabled("tiles");
            }
            ImGui::PopID();
        }
        if (count == 0)
        {
            ImGui::TextDisabled("%s", mSearch.empty() ? "There are none yet. Drop one on the editor to bring it in." : "Nothing is called that");
        }
        CORE_ASSERT(count >= 0);
        CORE_ASSERT(count <= (int)editor.getFiles().getAll().size());
    }

    void TileWindow::drawCutting(const std::string& path)
    {
        Editor& editor = getEditor();
        ImGui::Spacing();
        ImGui::TextWrapped("How large is each tile in %s?", Drawings::getName(path).c_str());
        for (const int side : { 8, 16, 24, 32, 64 })
        {
            const bool isIt = mWidth == side && mHeight == side;
            if (drawToggle(std::to_string(side).c_str(), isIt, nullptr))
            {
                mWidth = side;
                mHeight = side;
            }
            ImGui::SameLine();
        }
        ImGui::NewLine();
        std::array<int, 2> size = { mWidth, mHeight };
        ImGui::SetNextItemWidth(120.0f);
        ImGui::InputInt2("across and down, in pixels", size.data());
        mWidth = std::clamp(size[0], 2, 1024);
        mHeight = std::clamp(size[1], 2, 1024);
        if (ImGui::TreeNode("There are gaps between them"))
        {
            ImGui::SetNextItemWidth(120.0f);
            ImGui::InputInt("pixels between tiles", &mSpacing);
            ImGui::SetNextItemWidth(120.0f);
            ImGui::InputInt("pixels round them all", &mMargin);
            mSpacing = std::clamp(mSpacing, 0, 1024);
            mMargin = std::clamp(mMargin, 0, 1024);
            ImGui::TreePop();
        }
        ImGui::Spacing();
        if (ImGui::Button("Paint With Them"))
        {
            const Tiles* pLayer = editor.getPainter().findLayer(editor.listEdits());
            useLater("tiles cut", { { "path", path }, { "size", std::to_string(mWidth) + "x" + std::to_string(mHeight) }, { "margin", (std::int64_t)mMargin }, { "spacing", (std::int64_t)mSpacing } });
            pLayer == nullptr || pLayer->file != path ? useLater("tiles use", { { "path", path } }) : void();
            mCutting.clear();
        }
        ImGui::SameLine();
        ImGui::Button("Cancel") ? mCutting.clear() : void();
        CORE_ASSERT(mWidth > 1 && mHeight > 1);
        CORE_ASSERT(mMargin >= 0 && mSpacing >= 0);
    }

    void TileWindow::drawPainting(Tiles& layer, const TileSheet& sheet)
    {
        const std::string path = layer.file;
        CORE_ASSERT(sheet.isRead());
        drawFile(layer, sheet);
        drawTools();
        const float below = ImGui::GetFrameHeightWithSpacing() + ImGui::GetStyle().ItemSpacing.y;
        if (ImGui::BeginChild("##all", { 0.0f, -below }))
        {
            drawJoins(sheet, path);
            drawSheet(sheet);
            drawJoining(sheet, path);
            drawShape(sheet, path);
            drawLayers(layer);
        }
        ImGui::EndChild();
        drawBottom();
        CORE_ASSERT(!path.empty());
    }

    void TileWindow::drawFile(const Tiles& layer, const TileSheet& sheet)
    {
        const engine::TileChoices& choices = sheet.getChoices();
        CORE_ASSERT(!layer.file.empty());
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(Drawings::getName(layer.file).c_str());
        ImGui::SetItemTooltip("%s\nEach tile is %d by %d pixels", layer.file.c_str(), choices.width, choices.height);
        ImGui::SameLine();
        if (ImGui::Button(ICON_FA_PENCIL "  Draw on It"))
        {
            useLater("drawing open", { { "path", layer.file } });
        }
        ImGui::SetItemTooltip("Opens it in the Pixel Editor. The level changes each time you save it.");
        ImGui::SameLine();
        ImGui::Button(ICON_FA_ELLIPSIS) ? ImGui::OpenPopup("##more") : void();
        if (ImGui::BeginPopup("##more"))
        {
            if (ImGui::MenuItem("Change How It's Cut..."))
            {
                mCutting = layer.file;
                mWidth = choices.width;
                mHeight = choices.height;
                mMargin = choices.margin;
                mSpacing = choices.spacing;
            }
            if (ImGui::BeginMenu("A Layer With Another Drawing"))
            {
                drawDrawings();
                ImGui::EndMenu();
            }
            ImGui::EndPopup();
        }
        CORE_ASSERT(choices.isAny());
    }

    void TileWindow::drawTools()
    {
        TilePainter& painter = getEditor().getPainter();
        for (const ToolLabel& tool : TOOLS)
        {
            if (drawToggle(tool.pIcon, painter.isOn() && painter.getTool() == tool.tool, tool.pHelp))
            {
                painter.setTool(tool.tool);
                painter.setOn(true);
            }
            ImGui::SameLine(0.0f, 2.0f);
        }
        ImGui::Dummy({ 6.0f, 1.0f });
        ImGui::SameLine(0.0f, 2.0f);
        struct Turning
        {
            const char* pIcon;
            const char* pHelp;
            TileStamp::Turn turn;
        };
        constexpr std::array<Turning, 3> TURNS = { { { ICON_FA_LEFT_RIGHT, "Flip it across (X)", TileStamp::Turn::FLIP_X }, { ICON_FA_UP_DOWN, "Flip it up and down (Y)", TileStamp::Turn::FLIP_Y }, { ICON_FA_ROTATE_RIGHT, "Turn it (Z)", TileStamp::Turn::RIGHT } } };
        for (const Turning& turning : TURNS)
        {
            drawToggle(turning.pIcon, false, turning.pHelp) ? painter.setStamp(painter.getStamp().turned(turning.turn)) : void();
            ImGui::SameLine(0.0f, 2.0f);
        }
        ImGui::NewLine();
        CORE_ASSERT((std::size_t)painter.getTool() < TOOLS.size());
        CORE_ASSERT(TOOLS[(std::size_t)painter.getTool()].tool == painter.getTool());
    }

    void TileWindow::drawJoins(const TileSheet& sheet, const std::string& path)
    {
        const std::vector<engine::TileJoin>& joins = sheet.getChoices().joins;
        drawHeading("Joins itself", joins.empty() ? nullptr : "to what's beside it");
        const float right = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x;
        for (std::size_t i = 0; i < joins.size(); i++)
        {
            drawJoinTile(sheet, joins[i], path);
            const float next = ImGui::GetItemRectMax().x + ImGui::GetStyle().ItemSpacing.x + ImGui::GetItemRectSize().x;
            i + 1 < joins.size() && next < right ? ImGui::SameLine() : void();
        }
        if (joins.empty())
        {
            ImGui::PushTextWrapPos(0.0f);
            ImGui::TextDisabled("Drag over 3 by 3 tiles below that are the corners, edges and middle of something, and they'll fit themselves together wherever you paint.");
            ImGui::PopTextWrapPos();
        }
        CORE_ASSERT(right > 0.0f);
        CORE_ASSERT(!path.empty());
    }

    void TileWindow::drawJoinTile(const TileSheet& sheet, const engine::TileJoin& join, const std::string& path)
    {
        constexpr float SIDE = 18.0f; // Of each of the 3 by 3 that it's shown with
        TilePainter& painter = getEditor().getPainter();
        const bool isChosen = painter.getStamp() == TileStamp::make(join.name);
        ImGui::PushID(join.name.c_str());
        ImGui::BeginGroup();
        const ImVec2 low = ImGui::GetCursorScreenPos();
        ImGui::InvisibleButton("##join", { SIDE * 3.0f, SIDE * 3.0f });
        const bool isPressed = ImGui::IsItemClicked();
        if (ImGui::BeginPopupContextItem())
        {
            ImGui::MenuItem("Separate Them") ? useLater("tiles join", { { "name", join.name }, { "remove", true }, { "in", path } }) : void();
            ImGui::SetItemTooltip("Has them be single tiles again. What's painted with them isn't shown any more.");
            ImGui::EndPopup();
        }
        ImDrawList& list = *ImGui::GetWindowDrawList();
        list.AddRectFilled(low, { low.x + SIDE * 3.0f, low.y + SIDE * 3.0f }, IM_COL32(40, 42, 46, 255), 3.0f);
        for (int i = 0; i < 9; i++)
        {
            const int x = i % 3;
            const int y = i / 3;
            const auto has = [x, y](int across, int down) { return x + across >= 0 && x + across < 3 && y + down >= 0 && y + down < 3; };
            const unsigned int around = (has(0, -1) ? TileSheet::UP : 0u) | (has(1, 0) ? TileSheet::RIGHT : 0u) | (has(0, 1) ? TileSheet::DOWN : 0u) | (has(-1, 0) ? TileSheet::LEFT : 0u) | (has(-1, -1) ? TileSheet::UP_LEFT : 0u) | (has(1, -1) ? TileSheet::UP_RIGHT : 0u) | (has(1, 1) ? TileSheet::DOWN_RIGHT : 0u) | (has(-1, 1) ? TileSheet::DOWN_LEFT : 0u);
            const ImVec2 corner = { low.x + (float)x * SIDE, low.y + (float)y * SIDE };
            drawTile(list, sheet, { .join = join.name }, around, findCorners(corner, { corner.x + SIDE, corner.y + SIDE }), IM_COL32_WHITE);
        }
        isChosen ? list.AddRect({ low.x - 2.0f, low.y - 2.0f }, { low.x + SIDE * 3.0f + 2.0f, low.y + SIDE * 3.0f + 2.0f }, EDGE, 3.0f, ImDrawFlags_None, 2.0f) : void();
        ImGui::TextUnformatted(join.name.c_str());
        ImGui::EndGroup();
        ImGui::PopID();
        if (isPressed)
        {
            painter.setStamp(TileStamp::make(join.name));
            painter.setOn(true);
            mPicked.reset();
        }
        CORE_ASSERT(!join.name.empty());
        CORE_ASSERT(sheet.isRead());
    }

    void TileWindow::pickTiles(const TileSheet& sheet, TilePlace pointed, bool isPressed)
    {
        TilePainter& painter = getEditor().getPainter();
        CORE_ASSERT(pointed.column >= 0 && pointed.row >= 0);
        if (isPressed)
        {
            mPicked = Picked{ pointed, pointed };
            mJoinName.clear();
        }
        if (!mPicked.has_value())
        {
            return;
        }
        mPicked->last = pointed;
        const TilePlace low = { std::min(mPicked->first.column, pointed.column), std::min(mPicked->first.row, pointed.row) };
        const TilePlace high = { std::max(mPicked->first.column, pointed.column), std::max(mPicked->first.row, pointed.row) };
        TileStamp stamp = { high.column - low.column + 1, high.row - low.row + 1, {} };
        for (int i = 0; i < stamp.width * stamp.height; i++)
        {
            const TilePlace place = { low.column + i % stamp.width, low.row + i / stamp.width };
            stamp.tiles.push_back(sheet.isDrawn(place) ? place.write() : std::string());
        }
        if (!stamp.isEmpty())
        {
            painter.setStamp(std::move(stamp));
            painter.setOn(true);
        }
        CORE_ASSERT(low.column <= high.column);
    }

    void TileWindow::drawSheet(const TileSheet& sheet)
    {
        const int columns = sheet.getColumns();
        const int rows = sheet.getRows();
        const TilePainter& painter = getEditor().getPainter();
        drawHeading("Single tiles", "Drag over several for a stamp");
        const float shape = (float)sheet.getChoices().height / (float)sheet.getChoices().width;
        const float side = std::clamp(std::floor(ImGui::GetContentRegionAvail().x / (float)columns), 12.0f, 44.0f);
        const ImVec2 size = { side * (float)columns, side * shape * (float)rows };
        CORE_ASSERT(columns > 0 && rows > 0);
        if (ImGui::BeginChild("##sheet", { 0.0f, std::min(size.y, 340.0f) + 4.0f }, ImGuiChildFlags_None, ImGuiWindowFlags_HorizontalScrollbar))
        {
            const ImVec2 low = ImGui::GetCursorScreenPos();
            const ImVec2 mouse = ImGui::GetMousePos();
            ImDrawList& list = *ImGui::GetWindowDrawList();
            ImGui::InvisibleButton("##tiles", size);
            const TilePlace pointed = { std::clamp((int)((mouse.x - low.x) / side), 0, columns - 1), std::clamp((int)((mouse.y - low.y) / (side * shape)), 0, rows - 1) };
            const bool isHovered = ImGui::IsItemHovered();
            mSheetCorner = low;
            mTileSide = side;
            ImGui::IsItemActive() ? pickTiles(sheet, pointed, ImGui::IsItemActivated()) : void();
            list.AddRectFilled(low, { low.x + size.x, low.y + size.y }, IM_COL32(40, 42, 46, 255));
            for (int i = 0; i < columns * rows; i++)
            {
                const TilePlace place = { i % columns, i / columns };
                const ImVec2 corner = { low.x + (float)place.column * side, low.y + (float)place.row * side * shape };
                const ImVec2 end = { corner.x + side, corner.y + side * shape };
                const std::string name = place.write();
                sheet.isDrawn(place) && ImGui::IsRectVisible(corner, end) ? drawTile(list, sheet, { .place = place }, 0, findCorners(corner, end), IM_COL32_WHITE) : void();
                list.AddRect(corner, end, IM_COL32(0, 0, 0, 60));
                const std::vector<std::string>& chosen = painter.getStamp().tiles;
                std::any_of(chosen.begin(), chosen.end(), [&name](const std::string& tile) { return TileSheet::findShapeName(TileName::read(tile).value_or(TileName{ .join = "-" })) == name; }) ? list.AddRect(corner, end, EDGE, 0.0f, ImDrawFlags_None, 2.0f) : void();
            }
            if (isHovered && sheet.isDrawn(pointed) && !ImGui::IsItemActive())
            {
                ImGui::SetTooltip("%s: %s", pointed.write().c_str(), describeShape(sheet.getShape({ .place = pointed })));
            }
        }
        ImGui::EndChild();
        CORE_ASSERT(side > 0.0f);
    }

    void TileWindow::drawJoining(const TileSheet& sheet, const std::string& path)
    {
        const TileStamp& stamp = getEditor().getPainter().getStamp();
        const bool isBlock = (stamp.width == 3 || stamp.width == 1) && (stamp.height == 3 || stamp.height == 1) && stamp.width + stamp.height > 2;
        const bool isRound = stamp.width == 2 && stamp.height == 2;
        const std::optional<TileName> first = mPicked.has_value() && !stamp.isEmpty() ? TileName::read(stamp.get(0, 0)) : std::nullopt;
        const std::vector<engine::TileJoin>& joins = sheet.getChoices().joins;
        CORE_ASSERT(!path.empty());
        if (!first.has_value() || first->isJoin() || (!isBlock && !isRound))
        {
            return;
        }
        const auto isKnown = [&first](const engine::TileJoin& join) { return join.first == first->place || join.corners == first->place; };
        if (std::any_of(joins.begin(), joins.end(), isKnown))
        {
            return;
        }
        if (isBlock)
        {
            ImGui::SetNextItemWidth(130.0f);
            ImGui::InputTextWithHint("##name", "such as ground", &mJoinName);
            ImGui::SameLine();
            ImGui::BeginDisabled(TileName::tidy(mJoinName).empty());
            if (ImGui::Button("Join Them"))
            {
                const std::string name = TileName::tidy(mJoinName);
                useLater("tiles join", { { "name", name }, { "first", first->place.write() }, { "size", std::to_string(stamp.width) + "x" + std::to_string(stamp.height) }, { "in", path } });
                useLater("tiles brush", { { "tiles", name } });
                mPicked.reset();
            }
            ImGui::EndDisabled();
            ImGui::SetItemTooltip("They're the corners, edges and middle of one thing, and fit themselves together wherever you paint it");
            return;
        }
        for (const engine::TileJoin& join : joins)
        {
            const std::string label = "Inner corners of " + join.name;
            if (!join.corners.has_value() && ImGui::Button(label.c_str()))
            {
                useLater("tiles join", { { "name", join.name }, { "corners", first->place.write() }, { "in", path } });
            }
        }
        CORE_ASSERT(isRound);
    }

    void TileWindow::drawShape(const TileSheet& sheet, const std::string& path)
    {
        constexpr float SIDE = 64.0f;
        const TileStamp stamp = getEditor().getPainter().getStamp();
        const auto it = std::find_if(stamp.tiles.begin(), stamp.tiles.end(), [](const std::string& tile) { return !tile.empty(); });
        const std::optional<TileName> name = it != stamp.tiles.end() ? TileName::read(*it) : std::nullopt;
        if (!name.has_value() || !sheet.has(*name))
        {
            return;
        }
        const engine::TileShape shape = sheet.getShape({ .join = name->join, .place = name->place });
        const std::string tiles = stamp.write();
        std::string row = tiles;
        std::replace(row.begin(), row.end(), '/', ' ');
        const bool isOne = stamp.width * stamp.height == 1;
        drawHeading("What it is to stand on", sheet.isShapeChosen(*name) ? nullptr : "guessed from the drawing");
        const ImVec2 low = ImGui::GetCursorScreenPos();
        const ImVec2 high = { low.x + SIDE, low.y + SIDE };
        ImDrawList& list = *ImGui::GetWindowDrawList();
        ImGui::Dummy({ SIDE, SIDE });
        list.AddRectFilled(low, high, IM_COL32(40, 42, 46, 255), 3.0f);
        drawTile(list, sheet, { .join = name->join, .place = name->place }, 0, findCorners(low, high), IM_COL32_WHITE);
        drawTileShape(list, shape, low, high, 2.0f);
        ImGui::SameLine();
        ImGui::BeginGroup();
        ImGui::TextDisabled("%s", isOne ? engine::TileSheet::findShapeName(*name).c_str() : ("All " + std::to_string(stamp.width) + " by " + std::to_string(stamp.height)).c_str());
        struct Choice
        {
            const char* pLabel;
            const char* pShape;
            const char* pHelp;
        };
        constexpr std::array<Choice, 4> CHOICES = { { { "Wall", "wall", "Stops things from every side" }, { "Platform", "platform", "Can be jumped up through, and stood on. Down and jump drops through it." }, { "Slope", "0 1", "Can be walked up" }, { "Only looks", "none", "Things go past it" } } };
        for (std::size_t i = 0; i < CHOICES.size(); i++)
        {
            const bool isIt = std::string_view(describeShape(shape)) == CHOICES[i].pLabel;
            drawToggle(CHOICES[i].pLabel, isIt, CHOICES[i].pHelp) && !isIt ? useLater("tiles shape", { { "tiles", row }, { "shape", CHOICES[i].pShape }, { "in", path } }) : void();
            i % 2 == 0 ? ImGui::SameLine() : void();
        }
        ImGui::EndGroup();
        shape.isSolid ? drawSlope(shape, row, path) : void();
        if (sheet.isShapeChosen(*name) && ImGui::SmallButton("Guess again from the drawing"))
        {
            useLater("tiles shape", { { "tiles", row }, { "shape", "guess" }, { "in", path } });
        }
        CORE_ASSERT(!tiles.empty());
        CORE_ASSERT(shape.left >= 0.0f);
    }

    void TileWindow::drawSlope(const engine::TileShape& shape, const std::string& tiles, const std::string& path)
    {
        constexpr std::array<const char*, 5> HEIGHTS = { "Bottom", "A quarter", "Half", "Three quarters", "Top" };
        const auto findStep = [](float height) { return std::clamp((int)std::lround(height * 4.0f), 0, 4); };
        std::array<int, 2> steps = { findStep(shape.left), findStep(shape.right) };
        CORE_ASSERT(shape.isSolid);
        for (std::size_t i = 0; i < steps.size(); i++)
        {
            ImGui::SetNextItemWidth(120.0f);
            if (ImGui::Combo(i == 0 ? "Left side" : "Right side", &steps[i], HEIGHTS.data(), (int)HEIGHTS.size()))
            {
                const engine::TileShape wanted = { .isSolid = true, .left = (float)steps[0] * 0.25f, .right = (float)steps[1] * 0.25f };
                steps[0] + steps[1] > 0 ? useLater("tiles shape", { { "tiles", tiles }, { "shape", wanted.write() }, { "in", path } }) : void();
            }
        }
        CORE_ASSERT(steps[0] >= 0 && steps[1] >= 0);
    }

    void TileWindow::drawLayers(const Tiles& shown)
    {
        drawHeading("Layers", "from the front to the back");
        const std::vector<Tiles*> layers = TilePainter::listLayers(getEditor().listEdits());
        CORE_ASSERT(!layers.empty());
        for (Tiles* pLayer : layers)
        {
            drawLayer(*pLayer, pLayer == &shown);
        }
        ImGui::Button(ICON_FA_PLUS "  Layer") ? ImGui::OpenPopup("##layer") : void();
        if (ImGui::BeginPopup("##layer"))
        {
            ImGui::MenuItem("Behind, Only to Look At") ? useLater("tiles use", { { "as", "behind" } }) : void();
            ImGui::MenuItem("In Front, Only to Look At") ? useLater("tiles use", { { "as", "front" } }) : void();
            ImGui::MenuItem("Another to Stand On") ? useLater("tiles use", { { "as", "ground" } }) : void();
            ImGui::EndPopup();
        }
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void TileWindow::drawLayer(Tiles& layer, bool isShown)
    {
        Editor& editor = getEditor();
        const objects::GameObject& object = layer.getObject();
        const objects::Id id = object.getId();
        const auto set = [&editor, id](const char* pValue, bool isOn)
        {
            const Edits::Outcome done = editor.getEditsWith(id).set({ id }, pValue, isOn);
            CORE_ASSERT(done.isOk());
        };
        const float right = ImGui::GetContentRegionMax().x;
        ImGui::PushID(object.getPath().c_str());
        if (ImGui::SmallButton(object.isActive() ? ICON_FA_EYE : ICON_FA_EYE_SLASH))
        {
            mLater.emplace_back([set, isOn = !object.isActive()]() { set("active", isOn); });
        }
        ImGui::SetItemTooltip("Whether it's in the level at all");
        ImGui::SameLine(34.0f);
        if (ImGui::Selectable(object.getName().c_str(), isShown, ImGuiSelectableFlags_None, { std::max(40.0f, right - 140.0f), 0.0f }))
        {
            mLater.emplace_back([&editor, id]() { editor.choose({ id }); });
        }
        ImGui::SameLine(right - 98.0f);
        if (ImGui::SmallButton(layer.canStand ? "Bumped into" : "Only looks"))
        {
            mLater.emplace_back([set, isOn = !layer.canStand]() { set("Tiles.canStand", isOn); });
        }
        ImGui::SetItemTooltip("Whether anything is stopped by it. Press for the other.");
        ImGui::PopID();
        CORE_ASSERT(!id.isNone());
        CORE_ASSERT(right > 0.0f);
    }

    void TileWindow::drawBottom()
    {
        const Player& player = getEditor().getPlayer();
        TilePainter& painter = getEditor().getPainter();
        if (ImGui::Button(player.isPlaying() ? ICON_FA_STOP "  Stop" : ICON_FA_PLAY "  Play"))
        {
            useLater(player.isPlaying() ? "play stop" : "play start", {});
        }
        ImGui::SameLine();
        if (ImGui::Button(painter.isOn() ? "Done Painting" : ICON_FA_PAINTBRUSH "  Paint"))
        {
            useLater("tool paint", { { "on", !painter.isOn() } });
        }
        CORE_ASSERT(getEditor().getCommands().find("tool paint") != nullptr);
        CORE_ASSERT(getEditor().getCommands().find("play start") != nullptr);
    }
}
