#include "PixelWindow.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <IconsFontAwesome6.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>

#include "Look.h"
#include "Text.h"
#include "editor/Editor.h"
#include "editor/FileGuess.h"
#include "editor/Library.h"

namespace editor
{
    namespace
    {
        constexpr ImVec4 CHOSEN = { 0.20f, 0.42f, 0.74f, 1.0f };
        constexpr std::array<int, 5> SIZES = { 16, 24, 32, 48, 64 };

        [[nodiscard]] bool drawToggle(const char* pLabel, bool isOn, const char* pHelp)
        {
            CORE_ASSERT(pLabel != nullptr);
            ImGui::PushStyleColor(ImGuiCol_Button, isOn ? CHOSEN : ImGui::GetStyleColorVec4(ImGuiCol_FrameBg));
            const bool isPressed = ImGui::Button(pLabel);
            ImGui::PopStyleColor();
            pHelp != nullptr ? ImGui::SetItemTooltip("%s", pHelp) : void();
            return isPressed;
        }

        [[nodiscard]] bool isPressed(ImGuiKeyChord keys, bool isRepeated = false)
        {
            CORE_ASSERT(keys != 0);
            return ImGui::Shortcut(keys, ImGuiInputFlags_RouteFocused | (isRepeated ? ImGuiInputFlags_Repeat : ImGuiInputFlags_None));
        }
    }

    const std::array<PixelWindow::ToolLabel, 10> PixelWindow::TOOLS = { {
        { Tool::PENCIL, ICON_FA_PENCIL, "Pencil", "Draws. Hold Shift for a line from where you were.", ImGuiKey_B },
        { Tool::ERASER, ICON_FA_ERASER, "Eraser", "Rubs out", ImGuiKey_E },
        { Tool::FILL, ICON_FA_FILL_DRIP, "Fill", "Fills everything that's joined and alike", ImGuiKey_G },
        { Tool::PICK, ICON_FA_EYE_DROPPER, "Take a colour", "Goes on with a colour of the drawing. Alt does it with any tool.", ImGuiKey_I },
        { Tool::LINE, ICON_FA_SLASH, "Line", "From where you press to where you let go. Hold Shift for a straight one.", ImGuiKey_L },
        { Tool::BOX, ICON_FA_SQUARE, "Box", "From corner to corner. Hold Shift for a square.", ImGuiKey_U },
        { Tool::OVAL, ICON_FA_CIRCLE, "Oval", "From corner to corner. Hold Shift for a circle.", ImGuiKey_O },
        { Tool::SELECT, ICON_FA_VECTOR_SQUARE, "Select", "What's selected can be dragged, copied or turned, and nothing else is drawn on. Shift adds and Alt takes away.", ImGuiKey_M },
        { Tool::WAND, ICON_FA_WAND_MAGIC_SPARKLES, "Select alike", "Selects everything that's joined and alike. Shift adds and Alt takes away.", ImGuiKey_W },
        { Tool::MOVE, ICON_FA_UP_DOWN_LEFT_RIGHT, "Move", "Drags what's selected, or all of the layer", ImGuiKey_V },
    } };

    PixelWindow::PixelWindow() : Window(TITLE, "Create/Pixel Editor", "For drawing with pixels: characters and how they move, things, and backgrounds.")
    {
        mBeside = "Library";
    }

    Drawings& PixelWindow::getDrawings() const
    {
        return getEditor().getDrawings();
    }

    void PixelWindow::startNew(const std::string& name, const std::string& thing)
    {
        mNewName = name;
        mNewThing = thing;
        mIsNewWanted = true;
        CORE_ASSERT(mNewWidth > 0 && mNewHeight > 0);
    }

    void PixelWindow::useLater(const std::string& command, const std::vector<std::pair<std::string, core::Data>>& values)
    {
        core::Data given = core::Data::makeGroup();
        std::for_each(values.begin(), values.end(), [&given](const std::pair<std::string, core::Data>& value) { given.set(value.first, value.second); });
        CORE_ASSERT(getEditor().getCommands().find(command) != nullptr);
        mLater.emplace_back([this, command, given]() { getEditor().use(command, given); });
    }

    void PixelWindow::tell(const Artwork::Done& done)
    {
        constexpr float SECONDS = 3.0f;
        if (!done.isOk())
        {
            CORE_ASSERT(!done.getError().empty());
            mTold = startLarge(done.getError());
            mToldFor = SECONDS;
        }
    }

    bool PixelWindow::hasKeys(int shortcut) const
    {
        constexpr std::array<int, 13> OWN = { ImGuiMod_Ctrl | ImGuiKey_Z, ImGuiMod_Ctrl | ImGuiKey_Y, ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_Z, ImGuiMod_Ctrl | ImGuiKey_S, ImGuiMod_Ctrl | ImGuiKey_C, ImGuiMod_Ctrl | ImGuiKey_X, ImGuiMod_Ctrl | ImGuiKey_V, ImGuiMod_Ctrl | ImGuiKey_A, ImGuiMod_Ctrl | ImGuiKey_D, ImGuiKey_Delete, ImGuiKey_Enter, ImGuiKey_Escape, ImGuiKey_F };
        const bool isTool = std::any_of(TOOLS.begin(), TOOLS.end(), [shortcut](const ToolLabel& label) { return label.key == shortcut; });
        CORE_ASSERT(shortcut != 0);
        return getDrawings().getShown() != nullptr && (isTool || std::find(OWN.begin(), OWN.end(), shortcut) != OWN.end());
    }

    void PixelWindow::onSave(core::Data& data) const
    {
        CORE_ASSERT(data.isGroup());
        data.set("tool", std::string(TOOLS[(std::size_t)mTool].pLabel));
        data.set("front", engine::writeColor(mFront));
        data.set("back", engine::writeColor(mBack));
        data.set("ghosts", mHasGhosts);
        data.set("grid", mHasGrid);
        data.set("clean", mHasCleanCorners);
        data.set("timeline", (double)mTimelineHeight);
        core::Data open = core::Data::makeList();
        std::for_each(getDrawings().getAll().begin(), getDrawings().getAll().end(), [&open](const std::unique_ptr<Drawings::Drawing>& pDrawing) { open.add(pDrawing->path); });
        data.set("open", std::move(open));
        CORE_ASSERT(data.get("open").getCount() == getDrawings().getAll().size());
    }

    void PixelWindow::onLoad(const core::Data& data)
    {
        constexpr double USUAL = 132.0;
        const std::string tool = data.get("tool").getText();
        const auto it = std::find_if(TOOLS.begin(), TOOLS.end(), [&tool](const ToolLabel& label) { return tool == label.pLabel; });
        mTool = it != TOOLS.end() ? it->tool : Tool::PENCIL;
        mFront = engine::parseColor(data.get("front").getText()).value_or(engine::BLACK);
        mBack = engine::parseColor(data.get("back").getText()).value_or(engine::BLANK);
        mTaken = mFront;
        mHasGhosts = data.get("ghosts").getFlag(true);
        mHasGrid = data.get("grid").getFlag(true);
        mHasCleanCorners = data.get("clean").getFlag(true);
        mTimelineHeight = (float)std::clamp(data.get("timeline").getNumber(USUAL), 80.0, 800.0);
        CORE_ASSERT((std::size_t)mTool < TOOLS.size());
        CORE_ASSERT(mTimelineHeight > 0.0f);
    }

    void PixelWindow::onUpdate(float dt)
    {
        const Drawings::Drawing* pDrawing = getDrawings().getShown();
        mToldFor = std::max(0.0f, mToldFor - dt);
        mSeconds += (double)dt;
        std::erase_if(mSights, [this](const std::pair<const std::string, Sight>& sight) { return getDrawings().find(sight.first) == nullptr; });
        if (pDrawing != nullptr && isSeen())
        {
            updatePictures(*pDrawing, dt);
        }
        CORE_ASSERT(mSights.size() <= getDrawings().getAll().size());
    }

    void PixelWindow::onDraw()
    {
        constexpr float SIDE = 216.0f;
        constexpr float TOOL = 32.0f;
        CORE_ASSERT(mLater.empty());
        mHasFocus = ImGui::IsWindowFocused(ImGuiFocusedFlags_ChildWindows);
        mFocusedFor = mHasFocus ? mFocusedFor + 1 : 0;
        if (getEditor().getProject() == nullptr)
        {
            ImGui::TextDisabled("There's no project open");
            return;
        }
        drawTabs();
        Drawings::Drawing* pDrawing = getDrawings().getShown();
        if (pDrawing == nullptr)
        {
            drawStart();
        }
        else
        {
            const float hints = ImGui::GetTextLineHeightWithSpacing();
            drawElsewhere(*pDrawing);
            drawOptions(pDrawing->artwork);
            const float most = std::max(80.0f, ImGui::GetContentRegionAvail().y - 160.0f);
            const float below = std::min(mTimelineHeight, most) + hints + ImGui::GetStyle().ItemSpacing.y * 2.0f;
            const bool isLow = ImGui::GetContentRegionAvail().y - below < (float)TOOLS.size() * TOOL; // So they go side by side
            if (ImGui::BeginChild("##tools", { isLow ? TOOL * 2.0f + 3.0f : TOOL, -below }, ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar))
            {
                drawTools();
            }
            ImGui::EndChild();
            ImGui::SameLine();
            if (ImGui::BeginChild("##canvas", { -SIDE - ImGui::GetStyle().ItemSpacing.x, -below }, ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse))
            {
                drawCanvas(*pDrawing);
            }
            ImGui::EndChild();
            ImGui::SameLine();
            if (ImGui::BeginChild("##colors", { SIDE, -below }))
            {
                drawMoving(pDrawing->artwork, getSight(*pDrawing));
                drawFitting(*pDrawing, getSight(*pDrawing));
                drawColors(pDrawing->artwork);
            }
            ImGui::EndChild();
            drawTimeline(*pDrawing);
            drawHints(pDrawing->artwork);
            readKeys(*pDrawing);
        }
        for (const std::function<void()>& act : std::exchange(mLater, {}))
        {
            act();
        }
        CORE_ASSERT(mLater.empty());
    }

    void PixelWindow::drawTabs()
    {
        Drawings& drawings = getDrawings();
        Drawings::Drawing* pShown = drawings.getShown();
        const std::string shown = pShown != nullptr ? pShown->path : std::string();
        const bool isMoved = shown != mShownTab; // By something other than the tabs
        const float buttons = pShown != nullptr ? 150.0f : 0.0f;
        ImGui::BeginChild("##tabs", { -buttons, ImGui::GetFrameHeight() + 2.0f });
        if (ImGui::BeginTabBar("##drawings", ImGuiTabBarFlags_AutoSelectNewTabs | ImGuiTabBarFlags_FittingPolicyScroll))
        {
            for (const std::unique_ptr<Drawings::Drawing>& pDrawing : drawings.getAll())
            {
                bool isOpen = true;
                const ImGuiTabItemFlags unsaved = pDrawing->artwork.isSaved() ? ImGuiTabItemFlags_None : ImGuiTabItemFlags_UnsavedDocument;
                const ImGuiTabItemFlags front = isMoved && pDrawing->path == shown ? ImGuiTabItemFlags_SetSelected : ImGuiTabItemFlags_None;
                if (ImGui::BeginTabItem((Drawings::getName(pDrawing->path) + "###" + pDrawing->path).c_str(), &isOpen, unsaved | front))
                {
                    !isMoved && drawings.getShown() != pDrawing.get() ? drawings.show(*pDrawing) : void();
                    ImGui::EndTabItem();
                }
                ImGui::SetItemTooltip("%s", pDrawing->path.c_str());
                if (!isOpen)
                {
                    core::Data given = core::Data::makeGroup();
                    given.set("in", pDrawing->path);
                    given.set("discard", true);
                    const std::string text = Drawings::getName(pDrawing->path) + " has changes that aren't saved.";
                    mLater.emplace_back([this, given, text, isSaved = pDrawing->artwork.isSaved()]()
                    {
                        if (isSaved)
                        {
                            getEditor().use("drawing close", given);
                            return;
                        }
                        getEditor().askFirst("Close it?", text, "Close Without Saving", { { "drawing close", given } });
                    });
                }
            }
            const bool isNew = ImGui::TabItemButton(ICON_FA_PLUS "  New", ImGuiTabItemFlags_Trailing);
            const bool isOther = ImGui::TabItemButton("Open...", ImGuiTabItemFlags_Trailing);
            isNew ? startNew({}, {}) : void();
            ImGui::EndTabBar();
            isOther ? ImGui::OpenPopup("##open") : void();
        }
        drawOpen();
        drawNew();
        ImGui::EndChild();
        mShownTab = drawings.getShown() != nullptr ? drawings.getShown()->path : std::string();
        if (pShown != nullptr)
        {
            ImGui::SameLine();
            drawFileButtons(*pShown);
        }
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void PixelWindow::drawFileButtons(Drawings::Drawing& drawing)
    {
        ImGui::BeginDisabled(drawing.artwork.isSaved());
        if (ImGui::Button("Save"))
        {
            save(drawing, false);
        }
        ImGui::EndDisabled();
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip | ImGuiHoveredFlags_AllowWhenDisabled))
        {
            ImGui::SetTooltip("Ctrl+S. It changes in the game at once, even while you play.");
        }
        ImGui::SameLine();
        if (ImGui::Button(ICON_FA_PLAY "  Try It"))
        {
            save(drawing, true);
        }
        ImGui::SetItemTooltip("Saves it, and puts it on a stage to walk about with");
        CORE_ASSERT(!drawing.path.empty());
    }

    void PixelWindow::save(const Drawings::Drawing& drawing, bool isTried)
    {
        const Artwork::Picture& picture = drawing.artwork.getPicture();
        core::Data in = core::Data::makeGroup();
        in.set("in", drawing.path);
        CORE_ASSERT(!picture.layers.empty());
        if (!Drawings::isLayered(drawing.path) && (picture.layers.size() > 1 || picture.frames.size() > 1 || !picture.tags.empty()))
        {
            const std::string text = "A .png has no room for layers and frames, so " + Drawings::getName(drawing.path) + " has to become an .aseprite file.\nWhatever uses it uses that from then on.";
            mLater.emplace_back([this, in, text]() { getEditor().askFirst("Save it with its layers?", text, "Save", { { "drawing convert", in } }); });
            return;
        }
        if (!drawing.artwork.isSaved())
        {
            useLater("drawing save", { { "in", drawing.path } });
        }
        if (isTried)
        {
            useLater("stage open", { { "with", drawing.path } });
        }
        CORE_ASSERT(isTried || drawing.artwork.isSaved() || !mLater.empty());
    }

    void PixelWindow::drawStart()
    {
        ImGui::Spacing();
        ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * 1.45f);
        ImGui::TextUnformatted("Draw something");
        ImGui::PopFont();
        ImGui::TextDisabled("A character, how it walks, a coin or a wall. It's in the game each time you save.");
        ImGui::Spacing();
        if (ImGui::Button(ICON_FA_PLUS "  New Drawing..."))
        {
            startNew({}, {});
        }
        ImGui::Spacing();
        int count = 0;
        for (const ProjectFiles::Entry& entry : getEditor().getFiles().getAll())
        {
            if (entry.isFolder || !Drawings::isLayered(entry.path))
            {
                continue;
            }
            count++ == 0 ? ImGui::TextDisabled("Or go on with one") : void();
            ImGui::PushID(entry.path.c_str());
            if (ImGui::Selectable(Drawings::getName(entry.path).c_str(), false, ImGuiSelectableFlags_None, { 200.0f, 0.0f }))
            {
                useLater("drawing open", { { "path", entry.path } });
            }
            ImGui::SameLine();
            ImGui::TextDisabled("%s", ProjectFiles::findFolder(entry.path).c_str());
            ImGui::PopID();
        }
        CORE_ASSERT(count >= 0);
        CORE_ASSERT(getDrawings().getShown() == nullptr);
    }

    void PixelWindow::drawOpen()
    {
        ImGui::SetNextWindowSize({ 340.0f, 300.0f });
        if (!ImGui::BeginPopup("##open"))
        {
            return;
        }
        if (ImGui::IsWindowAppearing())
        {
            mSearch.clear();
            ImGui::SetKeyboardFocusHere();
        }
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search the project's drawings", &mSearch);
        ImGui::BeginChild("##files");
        for (const ProjectFiles::Entry& entry : getEditor().getFiles().getAll())
        {
            const bool isWanted = !entry.isFolder && ProjectFiles::isAsset(entry.path) && Drawings::canOpen(entry.path) && hasText(entry.path, mSearch);
            const std::string name = entry.path.substr(std::min(entry.path.size(), std::string_view("assets/").size()));
            if (isWanted && ImGui::Selectable(name.c_str()))
            {
                useLater("drawing open", { { "path", entry.path } });
                ImGui::CloseCurrentPopup();
            }
        }
        ImGui::EndChild();
        ImGui::EndPopup();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void PixelWindow::drawNew()
    {
        if (mIsNewWanted && mFocusedFor > 2) // It would close again while the window is still coming to the front
        {
            mIsNewWanted = false;
            ImGui::OpenPopup("##new");
        }
        const ImVec2 tabs = ImGui::GetWindowPos(); // Rather than wherever the mouse is when a command asks for it
        ImGui::SetNextWindowPos({ tabs.x + 4.0f, tabs.y + ImGui::GetFrameHeight() + 6.0f }, ImGuiCond_Appearing);
        if (!ImGui::BeginPopup("##new"))
        {
            return;
        }
        ImGui::IsWindowAppearing() ? ImGui::SetKeyboardFocusHere() : void();
        ImGui::SetNextItemWidth(260.0f);
        const bool isEntered = ImGui::InputTextWithHint("##name", "Its name, such as Fox", &mNewName, ImGuiInputTextFlags_EnterReturnsTrue);
        if (mNewThing.empty())
        {
            ImGui::TextDisabled("What is it?");
            const std::vector<Category> categories = getEditor().getLibrary().getCategories();
            for (std::size_t i = 0; i < categories.size(); i++)
            {
                i % 3 != 0 ? ImGui::SameLine(0.0f, 5.0f) : void();
                mNewKind = drawToggle(categories[i].label.c_str(), mNewKind == categories[i].name, categories[i].help.c_str()) ? categories[i].name : mNewKind;
            }
        }
        else
        {
            ImGui::TextDisabled("It's what %s looks like from then on", Drawings::getName(mNewThing).c_str());
        }
        ImGui::TextDisabled("How many pixels?");
        for (const int size : SIZES)
        {
            const std::string label = std::to_string(size) + " x " + std::to_string(size);
            if (drawToggle(label.c_str(), mNewWidth == size && mNewHeight == size, nullptr))
            {
                mNewWidth = size;
                mNewHeight = size;
            }
            ImGui::SameLine(0.0f, 5.0f);
        }
        ImGui::NewLine();
        std::array<int, 2> size = { mNewWidth, mNewHeight };
        ImGui::SetNextItemWidth(120.0f);
        ImGui::InputInt2("across and down", size.data());
        mNewWidth = std::clamp(size[0], 1, 4096);
        mNewHeight = std::clamp(size[1], 1, 4096);
        ImGui::Spacing();
        const bool isFine = ProjectFiles::isNameFine(mNewName);
        ImGui::BeginDisabled(!isFine);
        if (ImGui::Button("Make It") || (isEntered && isFine))
        {
            useLater("drawing new", { { "name", mNewName }, { "size", std::to_string(mNewWidth) + "x" + std::to_string(mNewHeight) }, { "as", mNewThing.empty() ? mNewKind : std::string() }, { "for", mNewThing } });
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndDisabled();
        ImGui::EndPopup();
        CORE_ASSERT(mNewWidth > 0 && mNewHeight > 0);
    }

    void PixelWindow::drawElsewhere(Drawings::Drawing& drawing)
    {
        const Originals::Original* pOriginal = getEditor().getImporter().getOriginals().find(drawing.path);
        CORE_ASSERT(!drawing.path.empty());
        if (drawing.isChangedElsewhere)
        {
            ImGui::TextColored(WARNING_COLOR, "Another program saved this too, while you had changes here.");
            ImGui::SameLine();
            if (ImGui::SmallButton("Use That One"))
            {
                mLater.emplace_back([this, path = drawing.path]() { getDrawings().find(path) != nullptr ? tell(getDrawings().takeOther(*getDrawings().find(path))) : void(); });
            }
            ImGui::SameLine();
            if (ImGui::SmallButton("Keep Mine"))
            {
                Drawings::keepOwn(drawing);
            }
        }
        else if (pOriginal != nullptr)
        {
            ImGui::TextDisabled("This follows a file of your own program. Once you save here, it no longer does.");
            ImGui::SetItemTooltip("%s", pOriginal->from.c_str());
        }
    }

    void PixelWindow::drawOptions(Artwork& artwork)
    {
        const bool isDrawn = mTool == Tool::PENCIL || mTool == Tool::ERASER || mTool == Tool::LINE || mTool == Tool::BOX || mTool == Tool::OVAL;
        const auto goOn = []() { ImGui::SameLine(0.0f, 12.0f); };
        CORE_ASSERT((std::size_t)mTool < TOOLS.size());
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(TOOLS[(std::size_t)mTool].pLabel);
        if (isDrawn)
        {
            goOn();
            ImGui::SetNextItemWidth(110.0f);
            ImGui::SliderInt("##size", &mSize, 1, LARGEST_BRUSH, "Size %d", ImGuiSliderFlags_AlwaysClamp | ImGuiSliderFlags_Logarithmic);
            ImGui::SetItemTooltip("[ and ] change it");
            goOn();
            ImGui::TextDisabled("Mirror");
            ImGui::SameLine();
            mIsMirroredAcross ^= drawToggle(ICON_FA_LEFT_RIGHT, mIsMirroredAcross, "What you draw on one side is on the other as well");
            ImGui::SameLine(0.0f, 3.0f);
            mIsMirroredDown ^= drawToggle(ICON_FA_UP_DOWN, mIsMirroredDown, "What you draw at the top is at the bottom as well");
        }
        if (mTool == Tool::PENCIL && mSize == 1)
        {
            goOn();
            ImGui::Checkbox("Clean corners", &mHasCleanCorners);
            ImGui::SetItemTooltip("Leaves out the extra pixel that a line drawn by hand has wherever it bends");
        }
        if (mTool == Tool::BOX || mTool == Tool::OVAL)
        {
            goOn();
            ImGui::Checkbox("Filled", &mIsFilled);
        }
        if (isDrawn && mSize > 2)
        {
            goOn();
            ImGui::Checkbox("Round", &mIsRound);
        }
        if (mTool == Tool::FILL || mTool == Tool::WAND)
        {
            goOn();
            ImGui::Checkbox("Only what's joined", &mIsJoined);
        }
        if (artwork.hasSelected() || mTool == Tool::MOVE)
        {
            for (const std::pair<Turn, const char*>& way : { std::pair{ Turn::FLIP_ACROSS, "Flip" }, std::pair{ Turn::FLIP_DOWN, "Upside Down" }, std::pair{ Turn::LEFT, ICON_FA_ROTATE_LEFT }, std::pair{ Turn::RIGHT, ICON_FA_ROTATE_RIGHT } })
            {
                way.first == Turn::FLIP_ACROSS ? goOn() : ImGui::SameLine(0.0f, 3.0f);
                ImGui::Button(way.second) ? tell(artwork.turn(way.first)) : void();
            }
        }
        drawSight(artwork);
        drawSizing(artwork);
    }

    void PixelWindow::drawSight(Artwork& artwork)
    {
        const Drawings::Drawing* pDrawing = getDrawings().getShown();
        const float wide = 2.0f * (ImGui::GetFontSize() + ImGui::GetStyle().FramePadding.x * 2.0f + 6.0f) + 90.0f;
        ImGui::SameLine(std::max(ImGui::GetItemRectMax().x - ImGui::GetWindowPos().x + 12.0f, ImGui::GetWindowWidth() - wide));
        mHasGrid ^= drawToggle(ICON_FA_BORDER_ALL, mHasGrid, "A line round every pixel, once you're close enough");
        ImGui::SameLine(0.0f, 3.0f);
        if (ImGui::Button(ICON_FA_EXPAND) && pDrawing != nullptr)
        {
            getSight(*pDrawing).zoom = 0.0f;
        }
        ImGui::SetItemTooltip("Shows all of it (F)");
        CORE_ASSERT(artwork.getPicture().width > 0);
        CORE_ASSERT(pDrawing != nullptr);
    }

    void PixelWindow::drawSizing(Artwork& artwork)
    {
        const Artwork::Picture& picture = artwork.getPicture();
        const std::string label = std::to_string(picture.width) + " x " + std::to_string(picture.height);
        const float wide = ImGui::CalcTextSize(label.c_str()).x + ImGui::GetStyle().FramePadding.x * 2.0f;
        ImGui::SameLine(std::max(ImGui::GetItemRectMax().x - ImGui::GetWindowPos().x + 12.0f, ImGui::GetWindowWidth() - wide - ImGui::GetStyle().WindowPadding.x));
        if (ImGui::Button(label.c_str()))
        {
            mSizeWidth = picture.width;
            mSizeHeight = picture.height;
            ImGui::OpenPopup("##sizing");
        }
        ImGui::SetItemTooltip("How large the drawing is. Press to change it, or to turn all of it.");
        if (!ImGui::BeginPopup("##sizing"))
        {
            return;
        }
        std::array<int, 2> size = { mSizeWidth, mSizeHeight };
        ImGui::SetNextItemWidth(120.0f);
        ImGui::InputInt2("across and down", size.data());
        mSizeWidth = std::clamp(size[0], 1, 4096);
        mSizeHeight = std::clamp(size[1], 1, 4096);
        ImGui::Checkbox("Stretch what's there", &mIsStretched);
        if (!mIsStretched)
        {
            ImGui::TextDisabled("What's there stays at");
            for (int i = 0; i < 9; i++)
            {
                ImGui::PushID(i);
                i % 3 != 0 ? ImGui::SameLine(0.0f, 3.0f) : void();
                mAnchor = drawToggle(ICON_FA_SQUARE, mAnchor.x == i % 3 && mAnchor.y == i / 3, nullptr) ? Artwork::Anchor{ .x = i % 3, .y = i / 3 } : mAnchor;
                ImGui::PopID();
            }
        }
        if (ImGui::Button("Change It"))
        {
            tell(mIsStretched ? artwork.stretch(mSizeWidth, mSizeHeight) : artwork.setSize(mSizeWidth, mSizeHeight, mAnchor));
            ImGui::CloseCurrentPopup();
        }
        ImGui::Separator();
        ImGui::MenuItem("Flip all of it") ? tell(artwork.turnAll(Turn::FLIP_ACROSS)) : void();
        ImGui::MenuItem("Turn all of it right") ? tell(artwork.turnAll(Turn::RIGHT)) : void();
        ImGui::MenuItem("Turn all of it left") ? tell(artwork.turnAll(Turn::LEFT)) : void();
        ImGui::EndPopup();
        CORE_ASSERT(mSizeWidth > 0 && mSizeHeight > 0);
    }

    void PixelWindow::drawTools()
    {
        constexpr float SIDE = 32.0f;
        const bool isTwo = ImGui::GetContentRegionAvail().x > SIDE * 1.5f;
        CORE_ASSERT(TOOLS[(std::size_t)mTool].tool == mTool);
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { 3.0f, 3.0f });
        for (const ToolLabel& label : TOOLS)
        {
            isTwo && (std::size_t)label.tool % 2 == 1 ? ImGui::SameLine() : void();
            ImGui::PushStyleColor(ImGuiCol_Button, mTool == label.tool ? CHOSEN : ImGui::GetStyleColorVec4(ImGuiCol_FrameBg));
            if (ImGui::Button(label.pIcon, { SIDE, SIDE * 0.88f }))
            {
                mTool = label.tool;
            }
            ImGui::PopStyleColor();
            ImGui::SetItemTooltip("%s (%s)\n%s", label.pLabel, ImGui::GetKeyName(label.key), label.pHelp);
        }
        ImGui::PopStyleVar();
        CORE_ASSERT((std::size_t)mTool < TOOLS.size());
    }

    void PixelWindow::drawHints(const Artwork& artwork) const
    {
        const bool isSelecting = mTool == Tool::SELECT || mTool == Tool::WAND;
        const std::string first = mTool == Tool::MOVE ? "Drag: move" : isSelecting ? "Drag: select    Shift: more    Alt: less    Ctrl+D: nothing" : "Drag: draw    Right mouse: the other colour    Alt: take a colour";
        const std::string pointed = mPointed.has_value() ? "    " + std::to_string(mPointed->x) + ", " + std::to_string(mPointed->y) : std::string();
        CORE_ASSERT(!first.empty());
        ImGui::TextDisabled("%s    Wheel: closer    Space: move the view    , and .: the frame before and after%s", first.c_str(), pointed.c_str());
        CORE_ASSERT(artwork.getFrame() >= 0);
    }

    void PixelWindow::readKeys(Drawings::Drawing& drawing)
    {
        Artwork& artwork = drawing.artwork;
        if (!mHasFocus || ImGui::GetIO().WantTextInput)
        {
            return;
        }
        if (isPressed(ImGuiMod_Ctrl | ImGuiKey_S) && !drawing.artwork.isSaved())
        {
            save(drawing, false);
        }
        if (mStroke.has_value())
        {
            if (isPressed(ImGuiKey_Escape))
            {
                mStroke.reset();
                artwork.drop();
            }
            return; // Nothing else until it's done
        }
        for (const ToolLabel& label : TOOLS)
        {
            mTool = isPressed(label.key) ? label.tool : mTool;
        }
        mSize = std::clamp(mSize + (isPressed(ImGuiKey_RightBracket, true) ? 1 : 0) - (isPressed(ImGuiKey_LeftBracket, true) ? 1 : 0), 1, LARGEST_BRUSH);
        if (isPressed(ImGuiKey_X))
        {
            std::swap(mFront, mBack);
            mTaken = mFront;
        }
        const int by = (isPressed(ImGuiKey_Period, true) ? 1 : 0) - (isPressed(ImGuiKey_Comma, true) ? 1 : 0);
        const int count = (int)artwork.getPicture().frames.size();
        if (by != 0)
        {
            Sight& sight = getSight(drawing);
            artwork.choose(artwork.getLayer(), (artwork.getFrame() + by + count) % count);
            sight.from = artwork.getFrame();
            sight.to = artwork.getFrame();
        }
        if (isPressed(ImGuiKey_Enter))
        {
            mIsPlaying = !mIsPlaying;
            mSeconds = 0.0;
        }
        if (isPressed(ImGuiKey_F))
        {
            getSight(drawing).zoom = 0.0f;
        }
        readEditingKeys(artwork);
        CORE_ASSERT(mSize > 0);
        CORE_ASSERT(artwork.getFrame() < count);
    }

    void PixelWindow::readEditingKeys(Artwork& artwork)
    {
        const bool isCut = isPressed(ImGuiMod_Ctrl | ImGuiKey_X);
        CORE_ASSERT(!mStroke.has_value());
        if (isPressed(ImGuiMod_Ctrl | ImGuiKey_Z, true))
        {
            (void)artwork.undo();
        }
        if (isPressed(ImGuiMod_Ctrl | ImGuiKey_Y, true) || isPressed(ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_Z, true))
        {
            (void)artwork.redo();
        }
        if (isCut || isPressed(ImGuiMod_Ctrl | ImGuiKey_C))
        {
            mCopied = artwork.copySelected(mCopiedFrom);
        }
        if (isCut || isPressed(ImGuiKey_Delete))
        {
            tell(artwork.clearSelected());
        }
        if (isPressed(ImGuiMod_Ctrl | ImGuiKey_V))
        {
            // Where it was, unless this drawing hasn't room for it there
            const bool hasRoom = mCopiedFrom.x < artwork.getPicture().width && mCopiedFrom.y < artwork.getPicture().height;
            const Artwork::Done pasted = artwork.paste(mCopied, hasRoom ? mCopiedFrom : Dot{});
            tell(pasted);
            mTool = pasted.isOk() ? Tool::MOVE : mTool;
        }
        if (isPressed(ImGuiMod_Ctrl | ImGuiKey_A))
        {
            artwork.selectAll();
        }
        if (isPressed(ImGuiMod_Ctrl | ImGuiKey_D) || isPressed(ImGuiKey_Escape))
        {
            artwork.select({ .width = artwork.getPicture().width, .height = artwork.getPicture().height });
        }
        const bool canNudge = artwork.hasSelected() || mTool == Tool::MOVE;
        const int across = !canNudge ? 0 : (isPressed(ImGuiKey_RightArrow, true) ? 1 : 0) - (isPressed(ImGuiKey_LeftArrow, true) ? 1 : 0);
        const int down = !canNudge ? 0 : (isPressed(ImGuiKey_DownArrow, true) ? 1 : 0) - (isPressed(ImGuiKey_UpArrow, true) ? 1 : 0);
        if (across != 0 || down != 0)
        {
            const Artwork::Done moved = artwork.showMoved(across, down);
            moved.isOk() ? artwork.keep("Move") : tell(moved);
        }
        CORE_ASSERT(artwork.getLayer() >= 0);
    }
}
