#include "WorldWindow.h"

#include <algorithm>
#include <array>
#include <cfloat>
#include <cmath>
#include <filesystem>
#include <optional>
#include <span>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <objects/Clouds.h>
#include <objects/Sky.h>
#include <objects/Walker.h>
#include <objects/Water.h>

#include "GroundBrushes.h"
#include "Look.h"
#include "Text.h"
#include "editor/Editor.h"

namespace editor
{
    using objects::Clouds;
    using objects::Ground;
    using Page = WorldPainter::Page;
    using Planting = WorldPainter::Planting;
    using Shaping = WorldPainter::Shaping;

    namespace
    {
        constexpr ImVec4 CHOSEN = { 0.20f, 0.42f, 0.74f, 1.0f };
        constexpr const char* PLANTABLE = ".prefab";

        struct Square
        {
            const char* pLabel = nullptr;
            const char* pIcon = nullptr;
            const char* pHelp = nullptr;
            ImU32 color = IM_COL32(225, 228, 234, 255);
        };

        // An icon with its name under it
        [[nodiscard]] bool drawSquare(const Square& square, float side, bool isOn)
        {
            CORE_ASSERT(square.pLabel != nullptr && square.pIcon != nullptr);
            ImGui::PushID(square.pLabel);
            ImGui::PushStyleColor(ImGuiCol_Button, isOn ? CHOSEN : ImGui::GetStyleColorVec4(ImGuiCol_FrameBg));
            const bool isPressed = ImGui::Button("##square", { side, side * 0.9f });
            ImGui::PopStyleColor();
            ImGui::PopID();
            ImGui::SetItemTooltip("%s", square.pHelp);
            const ImVec2 low = ImGui::GetItemRectMin();
            const ImVec2 high = ImGui::GetItemRectMax();
            ImDrawList& list = *ImGui::GetWindowDrawList();
            ImFont* pFont = ImGui::GetFont();
            const float large = ImGui::GetFontSize() * 1.35f;
            const float small = ImGui::GetFontSize() * 0.88f;
            const ImVec2 icon = pFont->CalcTextSizeA(large, FLT_MAX, 0.0f, square.pIcon);
            const ImVec2 words = pFont->CalcTextSizeA(small, FLT_MAX, 0.0f, square.pLabel);
            const float middle = (low.x + high.x) * 0.5f;
            list.AddText(pFont, large, { middle - icon.x * 0.5f, low.y + side * 0.14f }, square.color, square.pIcon);
            list.AddText(pFont, small, { middle - words.x * 0.5f, high.y - words.y - side * 0.08f }, ImGui::GetColorU32(ImGuiCol_Text), square.pLabel);
            return isPressed;
        }

        // As many beside each other as there's room for. Gives the one that's pressed.
        std::optional<std::size_t> drawSquares(std::span<const Square> squares, std::optional<std::size_t> chosen)
        {
            constexpr float SIDE = 4.3f; // Letters
            const float side = SIDE * ImGui::GetFontSize();
            const float right = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x;
            std::optional<std::size_t> pressed;
            CORE_ASSERT(!squares.empty());
            for (std::size_t i = 0; i < squares.size(); i++)
            {
                pressed = drawSquare(squares[i], side, chosen == i) ? std::optional(i) : pressed;
                const bool hasRoom = ImGui::GetItemRectMax().x + ImGui::GetStyle().ItemSpacing.x + side <= right;
                i + 1 < squares.size() && hasRoom ? ImGui::SameLine() : void();
            }
            ImGui::Spacing();
            CORE_ASSERT(!pressed.has_value() || *pressed < squares.size());
            return pressed;
        }

        void drawSlider(const char* pLabel, float& value, float low, float high, const char* pFormat, const char* pHelp, bool isLogarithmic = false)
        {
            const float column = ImGui::GetFontSize() * 5.6f;
            CORE_ASSERT(low < high);
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(pLabel);
            ImGui::SameLine(column);
            ImGui::SetNextItemWidth(-FLT_MIN);
            ImGui::PushID(pLabel);
            ImGui::SliderFloat("##value", &value, low, high, pFormat, ImGuiSliderFlags_AlwaysClamp | (isLogarithmic ? ImGuiSliderFlags_Logarithmic : ImGuiSliderFlags_None));
            ImGui::PopID();
            ImGui::SetItemTooltip("%s", pHelp);
            CORE_ASSERT(value >= low && value <= high);
        }

        // One that's kept from 0 to 1, but shown out of a hundred
        void drawShare(const char* pLabel, float& value, float low, const char* pHelp)
        {
            float shown = value * 100.0f;
            CORE_ASSERT(low >= 0.0f && low < 1.0f);
            drawSlider(pLabel, shown, low * 100.0f, 100.0f, "%.0f%%", pHelp);
            value = shown / 100.0f;
        }

        void drawHelp(const char* pText)
        {
            CORE_ASSERT(pText != nullptr);
            ImGui::Spacing();
            ImGui::PushTextWrapPos(0.0f);
            ImGui::TextDisabled("%s", pText);
            ImGui::PopTextWrapPos();
        }

        // Of a file of the project, as anyone would say it
        std::string nameFile(const std::string& path)
        {
            CORE_ASSERT(!path.empty());
            return makeLabel(std::filesystem::path(path).stem().string());
        }

        void drawHeading(const char* pText)
        {
            CORE_ASSERT(pText != nullptr);
            ImGui::Spacing();
            ImGui::TextUnformatted(pText);
        }
    }

    WorldWindow::WorldWindow() : Window(TITLE, "Create/World Painter", "For making the ground of a level, what grows on it, its sky, and blocks to try things out with.")
    {
        mBeside = "Inspector";
    }

    bool WorldWindow::isPaintingKey(int shortcut)
    {
        CORE_ASSERT(shortcut != 0);
        return shortcut == ImGuiKey_Escape || shortcut == ImGuiKey_LeftBracket || shortcut == ImGuiKey_RightBracket;
    }

    bool WorldWindow::hasKeys(int shortcut) const
    {
        CORE_ASSERT(shortcut != 0);
        return getEditor().getWorldPainter().isOn() && isPaintingKey(shortcut);
    }

    void WorldWindow::readKeys(WorldPainter& painter, Edits& edits)
    {
        const auto isPressed = [](ImGuiKey key) { return ImGui::Shortcut(key, ImGuiInputFlags_RouteFocused | ImGuiInputFlags_Repeat); };
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
        if (!painter.isOn() || ImGui::GetIO().WantTextInput)
        {
            return;
        }
        const bool isInScene = edits.getWorld() != nullptr;
        isInScene && isPressed(ImGuiKey_LeftBracket) ? painter.grow(edits, -1.0f) : void();
        isInScene && isPressed(ImGuiKey_RightBracket) ? painter.grow(edits, 1.0f) : void();
        if (isPressed(ImGuiKey_Escape))
        {
            const bool hasPath = isInScene && painter.brush.page == Page::PATHS && PathPainter::findPath(edits) != nullptr;
            !painter.isPainting() && hasPath ? edits.choose({}) : painter.isPainting() ? painter.giveUp() : painter.setOn(false);
        }
        CORE_ASSERT(painter.isOn() || !painter.isPainting());
    }

    void WorldWindow::onSave(core::Data& data) const
    {
        const WorldPainter::Brush& brush = getEditor().getWorldPainter().brush;
        CORE_ASSERT(data.isGroup());
        data.set("page", (std::int64_t)brush.page);
        data.set("snap", (double)brush.snap);
        data.set("person", brush.showsPerson);
    }

    void WorldWindow::onLoad(const core::Data& data)
    {
        WorldPainter::Brush& brush = getEditor().getWorldPainter().brush;
        brush.page = (Page)std::clamp<std::int64_t>(data.get("page").getWhole(), 0, (std::int64_t)Page::PATHS);
        brush.snap = std::clamp((float)data.get("snap").getNumber((double)brush.snap), 0.0f, 10.0f);
        brush.showsPerson = data.get("person").getFlag();
        CORE_ASSERT(brush.snap >= 0.0f);
    }

    void WorldWindow::useLater(const std::string& command, const std::vector<std::pair<std::string, core::Data>>& values)
    {
        core::Data given = core::Data::makeGroup();
        std::for_each(values.begin(), values.end(), [&given](const std::pair<std::string, core::Data>& value) { given.set(value.first, value.second); });
        CORE_ASSERT(getEditor().getCommands().find(command) != nullptr);
        mLater.emplace_back([this, command, given]() { getEditor().use(command, given); });
    }

    void WorldWindow::take()
    {
        getEditor().getWorldPainter().setOn(true);
        CORE_ASSERT(getEditor().getEdits().getWorld() != nullptr);
    }

    void WorldWindow::onDraw()
    {
        Editor& editor = getEditor();
        const Page page = editor.getWorldPainter().brush.page;
        CORE_ASSERT(mLater.empty());
        if (editor.getProject() == nullptr || editor.getEdits().getWorld() == nullptr || editor.getScene().isPrefab())
        {
            ImGui::TextDisabled("%s", editor.getProject() == nullptr ? "There's no project open" : "Open a level to paint its world");
            return;
        }
        drawTabs();
        const float below = ImGui::GetFrameHeightWithSpacing() + ImGui::GetStyle().ItemSpacing.y;
        if (ImGui::BeginChild("##all", { 0.0f, -below }))
        {
            const bool isForGround = page == Page::SHAPE || page == Page::SURFACES || page == Page::PATHS;
            if (isForGround && WorldPainter::findGround(editor.getEdits()) == nullptr)
            {
                drawStarts(false);
            }
            else
            {
                page == Page::SHAPE ? drawShape() : page == Page::SURFACES ? drawSurfaces() : page == Page::PLANTS ? drawPlants() : page == Page::SKY ? drawSky() : page == Page::PATHS ? drawPaths() : drawBlocks();
            }
        }
        ImGui::EndChild();
        drawBottom();
        readKeys(editor.getWorldPainter(), editor.getEdits());
        for (const std::function<void()>& act : std::exchange(mLater, {}))
        {
            act();
        }
        CORE_ASSERT(mLater.empty());
    }

    void WorldWindow::drawTabs()
    {
        constexpr std::array<const char*, 6> NAMES = { "Shape", "Surfaces", "Plants", "Sky", "Blocks", "Paths" };
        WorldPainter& painter = getEditor().getWorldPainter();
        const float space = 2.0f;
        const float width = (ImGui::GetContentRegionAvail().x - space * (float)(NAMES.size() - 1)) / (float)NAMES.size();
        for (std::size_t i = 0; i < NAMES.size(); i++)
        {
            const bool isIt = (std::size_t)painter.brush.page == i;
            ImGui::PushStyleColor(ImGuiCol_Button, isIt ? CHOSEN : ImGui::GetStyleColorVec4(ImGuiCol_FrameBg));
            if (ImGui::Button(NAMES[i], { std::max(width, 1.0f), 0.0f }))
            {
                painter.giveUp();
                painter.brush.page = (Page)i;
            }
            ImGui::PopStyleColor();
            i + 1 < NAMES.size() ? ImGui::SameLine(0.0f, space) : void();
        }
        ImGui::Spacing();
        CORE_ASSERT((std::size_t)painter.brush.page < NAMES.size());
    }

    void WorldWindow::drawStarts(bool isAgain)
    {
        constexpr std::array<Square, 6> STARTS = { { { "Flat", ICON_FA_GRIP_LINES, "Level grass, to shape yourself" }, { "Hills", ICON_FA_WATER, "Soft hills all around" }, { "Valley", ICON_FA_ROAD, "A winding path between high sides" }, { "Island", ICON_FA_EARTH_AMERICAS, "Land that goes down to sand on every side" }, { "Mountains", ICON_FA_MOUNTAIN, "Steep ridges with snow, around a place to stand" }, { "Beach", ICON_FA_UMBRELLA_BEACH, "Sand that can be dug and sunk into, from the water's edge up to dunes" } } };
        constexpr std::array<int, 4> SIZES = { 50, 100, 200, 500 };
        if (!isAgain)
        {
            ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * 1.45f);
            ImGui::TextUnformatted("Make some ground");
            ImGui::PopFont();
            drawHelp("Choose how it begins. After that it's raised, dug and painted with the mouse, right in the Scene window.");
        }
        drawHeading("How large is it?");
        for (std::size_t i = 0; i < SIZES.size(); i++)
        {
            i > 0 ? ImGui::SameLine() : void();
            ImGui::RadioButton((std::to_string(SIZES[i]) + " m").c_str(), &mSize, (int)i);
        }
        drawHeading("Start with");
        if (const std::optional<std::size_t> start = drawSquares(STARTS, std::nullopt))
        {
            useLater("ground new", { { "start", std::string(GROUND_STARTS[*start]) }, { "size", (double)SIZES[(std::size_t)mSize] }, { "replace", isAgain } });
            mLater.emplace_back([this]() { take(); });
            isAgain ? ImGui::CloseCurrentPopup() : void();
        }
        CORE_ASSERT(mSize >= 0 && mSize < (int)SIZES.size());
    }

    void WorldWindow::drawShape()
    {
        constexpr std::array<Square, 6> TOOLS = { { { "Raise", ICON_FA_MOUNTAIN, "Hold the mouse button to raise the ground. With Shift it digs." }, { "Dig", ICON_FA_PERSON_DIGGING, "Hold the mouse button to lower the ground" }, { "Smooth", ICON_FA_WATER, "Takes away bumps and edges" }, { "Flatten", ICON_FA_GRIP_LINES, "Makes it as high as where you begin, such as for a house to stand on" }, { "Ramp", ICON_FA_ARROW_TREND_UP, "Drag from one place to another for an even way up or down" }, { "Roughen", ICON_FA_WAVE_SQUARE, "Gives it small bumps" } } };
        WorldPainter::Brush& brush = getEditor().getWorldPainter().brush;
        if (const std::optional<std::size_t> pressed = drawSquares(TOOLS, (std::size_t)brush.shaping))
        {
            brush.shaping = (Shaping)*pressed;
            take();
        }
        drawSlider("Size", brush.shapeSize, WorldPainter::SMALLEST, WorldPainter::LARGEST, "%.1f m", "How wide the brush is. Ctrl and the wheel changes it in the Scene window, and so do [ and ].", true);
        drawShare("Strength", brush.shapeStrength, 0.02f, "How fast it goes");
        drawShare("Soft edge", brush.soft, 0.05f, "How gently it fades out towards the edge");
        drawHelp(TOOLS[(std::size_t)brush.shaping].pHelp);
        ImGui::Spacing();
        ImGui::Button("Start Over...") ? ImGui::OpenPopup("##again") : void();
        ImGui::SetItemTooltip("Other land in place of this. Undo brings it back.");
        if (ImGui::BeginPopup("##again"))
        {
            ImGui::Dummy({ ImGui::GetFontSize() * 24.0f, 0.0f });
            drawStarts(true);
            ImGui::EndPopup();
        }
        CORE_ASSERT((std::size_t)brush.shaping < TOOLS.size());
    }

    void WorldWindow::drawSurfaces()
    {
        constexpr std::array<const char*, engine::GROUND_SURFACES> NAMES = { "Grass", "Soil", "Rock", "Sand", "Snow" };
        const Ground* pGround = WorldPainter::findGround(getEditor().getEdits());
        WorldPainter::Brush& brush = getEditor().getWorldPainter().brush;
        CORE_ASSERT(pGround != nullptr);
        std::array<Square, NAMES.size() + 1> squares{};
        const auto show = [](const char* pName, engine::Color color) { return Square{ pName, ICON_FA_CIRCLE, "Drag in the Scene window to paint with it. With Shift it's grass again.", IM_COL32(color.r, color.g, color.b, 255) }; };
        std::transform(NAMES.begin(), NAMES.end(), pGround->colors.begin(), squares.begin(), show);
        squares.back() = { "Soaking", ICON_FA_DROPLET, "How fast water soaks in there. With Shift it's up to the surface again.", IM_COL32(110, 180, 240, 255) };
        if (const std::optional<std::size_t> pressed = drawSquares(squares, brush.paintsSoaking ? NAMES.size() : (std::size_t)brush.surface))
        {
            brush.paintsSoaking = *pressed == NAMES.size();
            brush.surface = brush.paintsSoaking ? brush.surface : (engine::GroundSurface)*pressed;
            take();
        }
        if (brush.paintsSoaking)
        {
            drawSoaking();
            return;
        }
        drawSlider("Size", brush.paintSize, WorldPainter::SMALLEST, WorldPainter::LARGEST, "%.1f m", "How wide the brush is. Ctrl and the wheel changes it in the Scene window, and so do [ and ].", true);
        drawShare("Strength", brush.paintStrength, 0.02f, "Less of it lets what's under it show through");
        ImGui::Spacing();
        if (ImGui::Button("Paint Steep Places With Rock"))
        {
            useLater("ground paint", { { "surface", "rock" }, { "steep", 35.0 } });
        }
        ImGui::SetItemTooltip("Everywhere at once. Undo takes it back.");
        bool isLoose = pGround->looseSand;
        if (ImGui::Checkbox("Sand can be dug and pushed", &isLoose))
        {
            useLater("ground loose", { { "on", isLoose } });
        }
        ImGui::SetItemTooltip("While the game plays, things sink into it, and feet leave prints. How deep it goes is in the Inspector.");
        drawHelp("Grass thins out where anything else is painted. The colours are in the Inspector, with the ground chosen.");
        CORE_ASSERT((std::size_t)brush.surface < NAMES.size());
    }

    void WorldWindow::drawSoaking()
    {
        struct Usual
        {
            const char* pName = nullptr;
            float speed = 0.0f;
            const char* pHelp = nullptr;
        };
        constexpr std::array<Usual, 3> USUAL = { { { "Sealed", 0.0f, "Nothing soaks in, as in a pond lined with clay" }, { "Slow", 15.0f, "As in soil" }, { "Swallows", 300.0f, "All of it is soon gone, as in a crack in the rock" } } };
        WorldPainter::Brush& brush = getEditor().getWorldPainter().brush;
        drawSlider("Size", brush.paintSize, WorldPainter::SMALLEST, WorldPainter::LARGEST, "%.1f m", "How wide the brush is. Ctrl and the wheel changes it in the Scene window, and so do [ and ].", true);
        ImGui::Checkbox("Water soaks in at its own speed", &brush.soaksOwn);
        ImGui::SetItemTooltip("Off, that's up to the surface, whose speeds are in the Inspector with the ground chosen");
        if (brush.soaksOwn)
        {
            for (const Usual& usual : USUAL)
            {
                brush.soakSpeed = ImGui::Button(usual.pName) ? usual.speed : brush.soakSpeed;
                ImGui::SetItemTooltip("%s", usual.pHelp);
                ImGui::SameLine();
            }
            ImGui::NewLine();
            drawSlider("Speed", brush.soakSpeed, 0.0f, engine::PaintedGround::FASTEST_SOAK, "%.1f cm/min", "How deep a puddle is gone in a minute", true);
        }
        ImGui::Checkbox("Fast water soaks in its own way here", &brush.calmsOwn);
        ImGui::SetItemTooltip("Off, that's as each Water says, with Fast Soaks Less");
        brush.calmsOwn ? drawShare("Soaks less", brush.soakCalms, 0.0f, "How much less of it soaks in where it's fast: 0 for the same as anywhere") : void();
        drawHelp("Drag in the Scene window. Blue places let nothing in, and orange ones drink. Ground that begins under water is full already, so a pond stays where you put it.");
        CORE_ASSERT(brush.soakSpeed >= 0.0f);
    }

    void WorldWindow::drawPlants()
    {
        constexpr std::array<Square, 8> KINDS = { { { "Grass", ICON_FA_WHEAT_AWN, "Grass on the ground, as long as you say", IM_COL32(140, 196, 80, 255) }, { "Pines", ICON_FA_TREE, "Trees with needles", IM_COL32(74, 134, 82, 255) }, { "Trees", ICON_FA_TREE, "Trees with leaves", IM_COL32(120, 172, 74, 255) }, { "Bushes", ICON_FA_LEAF, "Low and round", IM_COL32(104, 152, 80, 255) }, { "Stones", ICON_FA_GEM, "To walk round, or climb on", IM_COL32(160, 162, 166, 255) }, { "Flowers", ICON_FA_FAN, "Small ones in groups", IM_COL32(236, 150, 184, 255) }, { "Reeds", ICON_FA_SEEDLING, "Tall and thin, for beside water", IM_COL32(176, 178, 98, 255) }, { "Yours...", ICON_FA_CUBES_STACKED, "Anything of your project, such as coins or lamps" } } };
        WorldPainter::Brush& brush = getEditor().getWorldPainter().brush;
        if (const std::optional<std::size_t> pressed = drawSquares(KINDS, (std::size_t)brush.planting))
        {
            brush.planting = (Planting)*pressed;
            take();
        }
        const bool isGrass = brush.planting == Planting::GRASS;
        brush.planting == Planting::YOURS ? drawYours() : void();
        drawSlider("Size", brush.plantSize, WorldPainter::SMALLEST, WorldPainter::LARGEST, "%.1f m", "How wide the brush is. Ctrl and the wheel changes it in the Scene window, and so do [ and ].", true);
        if (isGrass)
        {
            float tall = (float)brush.grass;
            drawSlider("Tallness", tall, 1.0f, 150.0f, "%.0f cm", "How long the grass gets");
            brush.grass = (int)tall;
        }
        else
        {
            drawShare("Thickness", brush.thickness, 0.0f, "How close together they are");
            drawSlider("Tallness", brush.tallness, 0.3f, 3.0f, "%.2f times", "Next to how tall they usually are. No two are quite the same.");
        }
        const bool isBare = isGrass && WorldPainter::findGround(getEditor().getEdits()) == nullptr;
        const char* pUsual = brush.planting == WorldPainter::Planting::YOURS ? "Each one is an object of its own, which stays where it's put. Hold Shift to take away." : "Plants stand on the ground, and move along when it's shaped. Trees don't grow where it's too steep. Hold Shift to take away.";
        drawHelp(isBare ? "Grass only grows on ground, which is made under Shape." : pUsual);
        CORE_ASSERT((std::size_t)brush.planting < KINDS.size());
    }

    void WorldWindow::drawYours()
    {
        WorldPainter::Brush& brush = getEditor().getWorldPainter().brush;
        const std::string shown = brush.yours.empty() ? "Choose something..." : nameFile(brush.yours);
        CORE_ASSERT(brush.planting == Planting::YOURS);
        ImGui::SetNextItemWidth(-FLT_MIN);
        if (!ImGui::BeginCombo("##yours", shown.c_str(), ImGuiComboFlags_HeightLarge))
        {
            return;
        }
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputTextWithHint("##search", "Find it", &mSearch);
        const std::vector<std::string> files = getEditor().findFilesFor(PLANTABLE);
        for (const std::string& path : files)
        {
            if (hasText(path, mSearch) && ImGui::Selectable((nameFile(path) + "##" + path).c_str(), path == brush.yours))
            {
                brush.yours = path;
                take();
            }
        }
        files.empty() ? ImGui::TextDisabled("There's nothing in the Library yet") : void();
        ImGui::EndCombo();
        CORE_ASSERT(mLater.size() < 100);
    }

    void WorldWindow::drawSky()
    {
        constexpr std::array<Square, 5> WEATHER = { { { "Clear", ICON_FA_SUN, "Hardly any clouds", IM_COL32(255, 208, 96, 255) }, { "Fair", ICON_FA_CLOUD_SUN, "Small white ones, far apart", IM_COL32(190, 214, 240, 255) }, { "Cloudy", ICON_FA_CLOUD, "Larger ones, with blue between them", IM_COL32(214, 220, 228, 255) }, { "Grey", ICON_FA_SMOG, "All across the sky", IM_COL32(160, 166, 176, 255) }, { "Stormy", ICON_FA_CLOUD_BOLT, "Dark and tall", IM_COL32(128, 134, 156, 255) } } };
        constexpr std::array<Square, 2> BRUSHES = { { { "Add", ICON_FA_CLOUD_ARROW_UP, "Drag across the sky for more clouds there" }, { "Clear up", ICON_FA_WIND, "Drag across the sky to have it clear there" } } };
        Editor& editor = getEditor();
        WorldPainter::Brush& brush = editor.getWorldPainter().brush;
        const Clouds* pClouds = editor.getEdits().getWorld()->findComponent<Clouds>();
        if (editor.getEdits().getWorld()->findComponent<objects::Sky>() == nullptr)
        {
            drawHelp("This level has no Sky for them to be in. Add one in the Hierarchy, and carry on here.");
            return;
        }
        drawHeading("Weather");
        if (const std::optional<std::size_t> weather = drawSquares(WEATHER, pClouds != nullptr ? std::optional((std::size_t)pClouds->weather) : std::nullopt))
        {
            useLater("sky weather", { { "what", std::string(Clouds::getWeatherNames()[*weather]) } });
        }
        drawHeading("Paint the sky");
        if (const std::optional<std::size_t> pressed = drawSquares(BRUSHES, brush.clears ? 1u : 0u))
        {
            brush.clears = *pressed == 1;
            take();
        }
        drawSlider("Size", brush.skySize, 0.5f, 20.0f, "%.1f km", "How wide the brush is, high up where the clouds are", true);
        const bool hasPainted = pClouds != nullptr && !pClouds->getPainted().empty();
        ImGui::BeginDisabled(!hasPainted);
        ImGui::Button("Take All of That Away") ? useLater("sky reset", {}) : void();
        ImGui::EndDisabled();
        drawHelp("What's painted stays where it is, while the wind changes the clouds in it. The time of day is that of the Sun, which can be turned.");
        CORE_ASSERT(WEATHER.size() == Clouds::getWeatherNames().size());
    }

    void WorldWindow::drawBlocks()
    {
        constexpr std::array<Square, 5> KINDS = { { { "Box", ICON_FA_CUBE, "Drag from corner to corner" }, { "Ramp", ICON_FA_ARROW_TREND_UP, "Drag the way it goes up" }, { "Stairs", ICON_FA_STAIRS, "Drag the way they go up. How many steps there are comes from how high it is." }, { "Wall", ICON_FA_TROWEL_BRICKS, "Drag from one end to the other, any way you like" }, { "Pillar", ICON_FA_DATABASE, "Drag for how wide it is, or click" } } };
        WorldPainter::Brush& brush = getEditor().getWorldPainter().brush;
        if (const std::optional<std::size_t> pressed = drawSquares(KINDS, (std::size_t)brush.block))
        {
            brush.block = (BlockPlan::Kind)*pressed;
            take();
        }
        drawSlider("Height", brush.height, 0.1f, 100.0f, "%.2f m", "How tall it is. Ctrl and the wheel changes it in the Scene window, and so do [ and ].", true);
        drawSlider("Snap", brush.snap, 0.0f, 10.0f, brush.snap > 0.0f ? "%.2f m" : "off", "Corners go to the nearest of places this far apart", true);
        ImGui::Checkbox("Show a person for size", &brush.showsPerson);
        drawHelp("Plain and solid at once, for finding out whether a level is fun before anything is drawn for it. Each one is an object of its own, to move and stretch like any other.");
        CORE_ASSERT((std::size_t)brush.block < KINDS.size());
    }

    void WorldWindow::drawPaths()
    {
        constexpr std::array<const char*, PATH_KINDS.size()> ICONS = { ICON_FA_SHOE_PRINTS, ICON_FA_ROAD, ICON_FA_CUBES_STACKED, ICON_FA_UMBRELLA_BEACH, ICON_FA_SEEDLING, ICON_FA_HILL_ROCKSLIDE, ICON_FA_DROPLET, ICON_FA_WATER };
        Edits& edits = getEditor().getEdits();
        PathPainter& paths = getEditor().getWorldPainter().getPaths();
        const objects::Path* pPath = PathPainter::findPath(edits);
        std::array<Square, PATH_KINDS.size()> squares{};
        std::transform(PATH_KINDS.begin(), PATH_KINDS.end(), ICONS.begin(), squares.begin(), [](const PathKind& kind, const char* pIcon) { return Square{ kind.pLabel, pIcon, kind.pHelp }; });
        drawHeading(pPath != nullptr ? "What this path is like" : "What a new path is like");
        if (const std::optional<std::size_t> pressed = drawSquares(squares, pPath != nullptr ? PathPainter::findKind(*pPath) : std::optional(paths.kind)))
        {
            paths.kind = *pressed;
            pPath != nullptr ? useLater("path kind", { { "kind", std::string(PATH_KINDS[*pressed].name) } }) : take();
        }
        if (pPath == nullptr)
        {
            drawHelp("Click in the Scene window where it begins, and go on clicking where it should go. Click one that's there already to change it.");
            return;
        }
        drawPathValues(*pPath);
        ImGui::Spacing();
        ImGui::Button(ICON_FA_PLUS "  Another Path") ? edits.choose({}) : void();
        ImGui::SetItemTooltip("Finishes this one, so that the next click begins another");
        drawHelp("The land and the plants under it are only hidden, so it can be moved as often as you like. Everything else about it is in the Inspector.");
        CORE_ASSERT(paths.kind < PATH_KINDS.size());
    }

    void WorldWindow::drawPathValues(const objects::Path& path)
    {
        struct Value
        {
            const char* pLabel = "";
            const char* pAddress = "";
            float value = 0.0f;
            float low = 0.0f;
            float high = 1.0f;
            const char* pHelp = "";
            bool isLogarithmic = false;
            const char* pFormat = "%.2f m";
        };
        const objects::Water* pWater = path.getObject().get<objects::Water>();
        const std::array<Value, 6> values = { { { "Width", "Path.width", path.width, 0.5f, 20.0f, "Ctrl and the wheel changes it in the Scene window, and so do [ and ].", true },
                                                { "Evens out", "Path.evens", path.evens, 0.0f, 50.0f, "How long the bumps are that it evens out. With more it cuts through hills and fills up dips." },
                                                { "Depth", "Path.depth", path.depth, -1.0f, 3.0f, "How far it's sunk into the land, or less than 0 to have it stand out" },
                                                { "Banks", "Path.banks", path.banks, 0.0f, 15.0f, "How far beside it the land is as it was" },
                                                { "Ragged", "Path.ragged", path.ragged, 0.0f, 2.0f, "How far its edges wander in and out" },
                                                { "Flow", "Water.flow", pWater != nullptr ? pWater->flow : 0.0f, 0.02f, 50.0f, "How much water comes down it. It's deeper with more, and quicker where it's steep.", true, "%.2f m3/s" } } };
        Edits& edits = getEditor().getEdits();
        const Edits::Ids ids = { path.getObject().getId() };
        bool isLoop = path.isLoop;
        CORE_ASSERT(path.hasObject());
        for (const Value& each : std::span(values).first(pWater != nullptr ? values.size() : values.size() - 1))
        {
            const float before = std::clamp(each.value, each.low, each.high);
            float value = before;
            drawSlider(each.pLabel, value, each.low, each.high, each.pFormat, each.pHelp, each.isLogarithmic);
            const bool isLetGo = ImGui::IsItemDeactivated();
            if (value != before)
            {
                const Edits::Outcome done = edits.set(ids, each.pAddress, std::round((double)value * 100.0) / 100.0, true);
                CORE_ASSERT(done.isOk());
            }
            isLetGo ? edits.letGo() : void();
        }
        if (pWater == nullptr && ImGui::Checkbox("The end goes on to where it begins", &isLoop))
        {
            const Edits::Outcome done = edits.set(ids, "Path.isLoop", isLoop, false);
            CORE_ASSERT(done.isOk());
        }
    }

    void WorldWindow::drawBottom()
    {
        const Player& player = getEditor().getPlayer();
        const WorldPainter& painter = getEditor().getWorldPainter();
        if (ImGui::Button(player.isPlaying() ? ICON_FA_STOP "  Stop" : ICON_FA_PLAY "  Play"))
        {
            useLater(player.isPlaying() ? "play stop" : "play start", {});
        }
        ImGui::SameLine();
        if (ImGui::Button(painter.isOn() ? "Done Painting" : ICON_FA_PAINTBRUSH "  Paint"))
        {
            useLater("tool world", { { "on", !painter.isOn() } });
        }
        const objects::World* pWorld = getEditor().getEdits().getWorld();
        if (pWorld != nullptr && !player.isPlaying() && pWorld->findComponent<objects::Walker>() == nullptr)
        {
            ImGui::SameLine();
            ImGui::Button(ICON_FA_PERSON_WALKING "  Add a Player") ? useLater("player add", {}) : void();
            ImGui::SetItemTooltip("Someone plain to walk around as when you press Play, until there's a player of your own");
        }
        CORE_ASSERT(getEditor().getCommands().find("tool world") != nullptr);
        CORE_ASSERT(getEditor().getCommands().find("play start") != nullptr);
    }
}
