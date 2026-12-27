#include "LibraryWindow.h"

#include <algorithm>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <imgui_internal.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>

#include "AssetDrag.h"
#include "CardWindow.h"
#include "Look.h"
#include "ProjectWindow.h"
#include "Text.h"
#include "editor/Editor.h"
#include "editor/FileGuess.h"
#include "editor/ReadyMades.h"

namespace editor
{
    namespace
    {
        constexpr float CARD = 118.0f; // How wide each one is
        constexpr float GAP = 6.0f;
        constexpr float DOTS = 14.0f; // How high their row is
        constexpr ImVec4 CHOSEN = { 0.20f, 0.42f, 0.74f, 1.0f };

        void drawMiddle(ImVec2 from, float width, const std::string& text, ImU32 color)
        {
            const ImVec2 size = ImGui::CalcTextSize(text.c_str());
            const float start = from.x + std::max(0.0f, (width - size.x) * 0.5f);
            CORE_ASSERT(width > 0.0f);
            ImGui::PushStyleColor(ImGuiCol_Text, color);
            ImGui::RenderTextEllipsis(ImGui::GetWindowDrawList(), { start, from.y }, { from.x + width, from.y + size.y }, from.x + width, text.c_str(), nullptr, &size);
            ImGui::PopStyleColor();
        }

        // Such as "Stand-in, needs art"
        std::string describeState(const Thing& thing)
        {
            std::string needs;
            for (const RoleLabel& role : getRoles())
            {
                needs += !thing.needs(role.role) ? std::string() : (needs.empty() ? "needs " : ", ") + std::string(role.name);
            }
            const bool isStandIn = thing.states[(std::size_t)Part::LOOKS] == Thing::State::STOOD_IN;
            CORE_ASSERT(!thing.path.empty());
            return isStandIn ? "Stand-in" + (needs.empty() ? needs : ", " + needs) : startLarge(needs);
        }

        [[nodiscard]] bool drawToggle(const char* pLabel, bool isOn)
        {
            CORE_ASSERT(pLabel != nullptr);
            ImGui::PushStyleColor(ImGuiCol_Button, isOn ? CHOSEN : ImGui::GetStyleColorVec4(ImGuiCol_FrameBg));
            const bool isPressed = ImGui::Button(pLabel);
            ImGui::PopStyleColor();
            return isPressed;
        }

        // For all of a category: those that everyone has are called after one of them
        std::string labelMany(const Category& category)
        {
            const bool isCounted = category.name == "character" || category.name == "player" || category.name == "interactable" || category.name == "effect";
            CORE_ASSERT(!category.label.empty());
            return !category.isOwn && isCounted ? category.label + "s" : category.label;
        }

        // On the same line if there's room for that text, and otherwise on the next
        void goOn(const char* pNext)
        {
            const float right = ImGui::GetWindowPos().x + ImGui::GetWindowWidth() - ImGui::GetStyle().WindowPadding.x;
            const float wide = ImGui::CalcTextSize(pNext).x + ImGui::GetStyle().FramePadding.x * 2.0f;
            CORE_ASSERT(wide > 0.0f);
            if (ImGui::GetItemRectMax().x + 5.0f + wide < right)
            {
                ImGui::SameLine(0.0f, 5.0f);
            }
        }
    }

    LibraryWindow::LibraryWindow() : Window("Library", "Library", "What the game is made of, by kind, and what each still needs.")
    {
        mBeside = "Scene";
    }

    bool LibraryWindow::hasKeys(int shortcut) const
    {
        CORE_ASSERT(shortcut != 0);
        return shortcut == (ImGuiMod_Ctrl | ImGuiKey_Z) && !getEditor().getLibrary().getUndoName().empty();
    }

    void LibraryWindow::onSave(core::Data& data) const
    {
        CORE_ASSERT(data.isGroup());
        data.set("category", mCategory);
        data.set("needing", mIsOnlyNeeding);
        data.set("role", mRole.has_value() ? std::string(getLabel(*mRole).name) : std::string());
    }

    void LibraryWindow::onLoad(const core::Data& data)
    {
        mCategory = data.get("category").getText();
        mIsOnlyNeeding = data.get("needing").getFlag();
        mRole = findRole(data.get("role").getText());
        CORE_ASSERT(mSearch.empty() || !mCategory.empty() || !mRole.has_value() || mIsOnlyNeeding);
    }

    void LibraryWindow::showNeeds(std::optional<Role> role)
    {
        mRole = role;
        mIsOnlyNeeding = role.has_value();
        mCategory.clear();
        mSearch.clear();
        CORE_ASSERT(mIsOnlyNeeding == mRole.has_value());
    }

    void LibraryWindow::startNew(const std::string& from)
    {
        CORE_ASSERT(from.empty() || findReadyMade(from) != nullptr);
        mNewFrom = from;
        mIsNewWanted = true;
    }

    void LibraryWindow::useLater(const std::string& command, const std::vector<std::pair<std::string, std::string>>& values)
    {
        core::Data given = core::Data::makeGroup();
        std::for_each(values.begin(), values.end(), [&given](const std::pair<std::string, std::string>& value) { given.set(value.first, value.second); });
        CORE_ASSERT(!command.empty());
        mLater.emplace_back([this, command, given]() { getEditor().use(command, given); });
    }

    bool LibraryWindow::isIn(const Thing& thing, const std::string& category) const
    {
        CORE_ASSERT(!thing.kinds.empty());
        const Library& library = getEditor().getLibrary();
        const bool isKnown = std::any_of(thing.kinds.begin(), thing.kinds.end(), [&library](const std::string& kind) { return library.findCategory(kind) != nullptr; });
        return category.empty() || std::find(thing.kinds.begin(), thing.kinds.end(), category) != thing.kinds.end() || (!isKnown && category == "other");
    }

    void LibraryWindow::findShown()
    {
        CORE_ASSERT(getEditor().getProject() != nullptr);
        const std::vector<Thing>& all = getEditor().getLibrary().getThings();
        mShown.clear();
        for (const Thing& thing : all)
        {
            const bool isNeeding = !mIsOnlyNeeding || (mRole.has_value() ? thing.needs(*mRole) : !thing.listNeeds().empty());
            if (isIn(thing, mCategory) && isNeeding && (mSearch.empty() || hasText(thing.name, mSearch) || hasText(thing.path, mSearch)))
            {
                mShown.push_back(thing);
            }
        }
        CORE_ASSERT(mShown.size() <= all.size());
    }

    void LibraryWindow::onDraw()
    {
        CORE_ASSERT(mLater.empty());
        constexpr float SIDE = 150.0f;
        if (getEditor().getProject() == nullptr)
        {
            ImGui::TextDisabled("There's no project open");
            return;
        }
        findShown();
        const float status = ImGui::GetTextLineHeightWithSpacing() + ImGui::GetStyle().ItemSpacing.y;
        if (ImGui::BeginChild("##categories", { SIDE, -status }, ImGuiChildFlags_ResizeX))
        {
            drawCategories();
        }
        ImGui::EndChild();
        ImGui::SameLine();
        if (ImGui::BeginChild("##things", { 0.0f, -status }))
        {
            drawBar();
            const std::size_t asked = getEditor().getLibrary().getRequests().getAll().size();
            const float room = ImGui::GetContentRegionAvail().y;
            const float requests = asked == 0 ? 0.0f : std::min(room * 0.4f, ImGui::GetFrameHeightWithSpacing() * ((float)asked * 1.6f + 1.4f));
            if (ImGui::BeginChild("##cards", { 0.0f, std::max(1.0f, room - requests) }))
            {
                drawCards();
            }
            ImGui::EndChild();
            if (asked > 0 && ImGui::BeginChild("##asked", { 0.0f, 0.0f }))
            {
                drawRequests();
            }
            asked > 0 ? ImGui::EndChild() : void();
        }
        ImGui::EndChild();
        ImGui::TextDisabled("%d of %d things, %d asked for", (int)mShown.size(), (int)getEditor().getLibrary().getThings().size(), (int)getEditor().getLibrary().getRequests().getAll().size());
        if (hasKeys(ImGuiMod_Ctrl | ImGuiKey_Z) && ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_Z, ImGuiInputFlags_RouteFocused))
        {
            useLater("library undo", {});
        }
        for (const std::function<void()>& act : std::exchange(mLater, {}))
        {
            act();
        }
        CORE_ASSERT(mLater.empty());
    }

    void LibraryWindow::drawCategories()
    {
        const Library& library = getEditor().getLibrary();
        const std::vector<Category> categories = library.getCategories();
        CORE_ASSERT(!categories.empty());
        drawCategory("", "Everything", "All the things there are", library.getThings().size());
        for (const Category& category : categories)
        {
            const std::ptrdiff_t count = std::count_if(library.getThings().begin(), library.getThings().end(), [this, &category](const Thing& thing) { return isIn(thing, category.name); });
            drawCategory(category.name, labelMany(category), category.help, (std::size_t)count);
        }
        if (ImGui::Selectable(ICON_FA_PLUS "  New category", false, ImGuiSelectableFlags_NoAutoClosePopups))
        {
            mNewCategory = { .name = {}, .label = {}, .help = {}, .parts = { Part::LOOKS } };
            ImGui::OpenPopup("##category");
        }
        if (std::exchange(mIsCategoryWanted, false)) // Out here, as a menu can't open another where it is
        {
            ImGui::OpenPopup("##category");
        }
        drawNewCategory();
        CORE_ASSERT(ImGui::GetWindowWidth() > 0.0f);
    }

    void LibraryWindow::drawCategory(const std::string& name, const std::string& label, const std::string& help, std::size_t count)
    {
        const std::string number = std::to_string(count);
        CORE_ASSERT(!label.empty());
        ImGui::PushID(name.c_str());
        if (ImGui::Selectable("##category", mCategory == name))
        {
            mCategory = name;
        }
        if (!help.empty())
        {
            ImGui::SetItemTooltip("%s", help.c_str());
        }
        const ImVec2 from = ImGui::GetItemRectMin();
        const ImVec2 to = ImGui::GetItemRectMax();
        const float top = from.y + ImGui::GetStyle().ItemSpacing.y * 0.5f;
        if (!name.empty() && ImGui::BeginDragDropTarget())
        {
            const ImGuiPayload* pPayload = ImGui::AcceptDragDropPayload(ASSET_PAYLOAD);
            for (const std::string& path : pPayload != nullptr ? readDraggedAssets(*pPayload) : std::vector<std::string>())
            {
                useLater("thing sort", { { "name", path }, { "as", name } });
            }
            ImGui::EndDragDropTarget();
        }
        const Category* pCategory = name.empty() ? nullptr : getEditor().getLibrary().findCategory(name);
        if (pCategory != nullptr && ImGui::BeginPopupContextItem("##menu"))
        {
            if (ImGui::MenuItem("What it usually has..."))
            {
                mNewCategory = *pCategory;
                mIsCategoryWanted = true;
            }
            if (ImGui::MenuItem("Take it away", nullptr, false, pCategory->isOwn))
            {
                useLater("library category", { { "name", name }, { "remove", "yes" } });
            }
            ImGui::EndPopup();
        }
        ImGui::PopID();
        ImGui::GetWindowDrawList()->AddText({ from.x + 4.0f, top }, ImGui::GetColorU32(ImGuiCol_Text), label.c_str());
        ImGui::GetWindowDrawList()->AddText({ to.x - ImGui::CalcTextSize(number.c_str()).x - 4.0f, top }, ImGui::GetColorU32(ImGuiCol_TextDisabled), number.c_str());
        CORE_ASSERT(from.x <= to.x);
    }

    void LibraryWindow::drawNewCategory()
    {
        if (!ImGui::BeginPopup("##category"))
        {
            return;
        }
        ImGui::IsWindowAppearing() ? ImGui::SetKeyboardFocusHere() : void();
        ImGui::SetNextItemWidth(220.0f);
        const bool isEntered = ImGui::InputTextWithHint("##name", "Such as Vehicles", &mNewCategory.label, ImGuiInputTextFlags_EnterReturnsTrue);
        ImGui::TextDisabled("What each of them usually has");
        std::string parts;
        for (const PartLabel& part : getParts())
        {
            bool isOn = mNewCategory.wants(part.part);
            if (ImGui::Checkbox(part.pLabel, &isOn))
            {
                isOn ? mNewCategory.parts.push_back(part.part) : (void)std::erase(mNewCategory.parts, part.part);
            }
            ImGui::SetItemTooltip("%s", part.pHelp);
            parts += isOn ? (parts.empty() ? "" : ",") + std::string(part.name) : std::string();
        }
        CORE_ASSERT(mNewCategory.parts.size() <= PART_COUNT);
        ImGui::BeginDisabled(mNewCategory.label.empty());
        if (ImGui::Button("Add It") || (isEntered && !mNewCategory.label.empty()))
        {
            useLater("library category", { { "name", mNewCategory.label }, { "parts", parts } });
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndDisabled();
        ImGui::EndPopup();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void LibraryWindow::drawBar()
    {
        CORE_ASSERT(getEditor().find("Card") != nullptr);
        const bool isPressed = ImGui::Button(ICON_FA_PLUS "  New");
        if (std::exchange(mIsNewWanted, false) || isPressed)
        {
            mNewName.clear();
            mNewKinds = { mCategory.empty() ? "character" : mCategory };
            ImGui::OpenPopup("##new");
        }
        ImGui::SetItemTooltip("Something new for the game. It's grey until there's art of it.");
        drawNewThing();
        ImGui::SameLine();
        if (ImGui::Button(ICON_FA_COMMENT "  Ask"))
        {
            mLater.emplace_back([this]() { getEditor().startAsking({}, std::nullopt); });
        }
        ImGui::SetItemTooltip("Let everyone know what's needed, whatever it is");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(std::max(60.0f, ImGui::GetContentRegionAvail().x));
        ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search the Library", &mSearch);
        ImGui::Checkbox("Show what needs", &mIsOnlyNeeding);
        ImGui::SetItemTooltip("Only what still waits for something, from anyone or from one of these");
        for (const RoleLabel& role : getRoles())
        {
            goOn(role.pLabel);
            const bool isOn = mIsOnlyNeeding && mRole == role.role;
            if (drawToggle(role.pLabel, isOn))
            {
                mRole = isOn ? std::nullopt : std::optional(role.role);
                mIsOnlyNeeding = !isOn;
            }
        }
        CORE_ASSERT(!getRoles().empty());
        ImGui::Spacing();
    }

    void LibraryWindow::drawNewThing()
    {
        const ImVec2 above = ImGui::GetItemRectMin(); // Of the button, wherever else it was asked for
        const bool isLow = above.y > ImGui::GetMainViewport()->GetCenter().y;
        ImGui::SetNextWindowPos({ above.x, isLow ? above.y - 4.0f : ImGui::GetItemRectMax().y + 4.0f }, ImGuiCond_Appearing, { 0.0f, isLow ? 1.0f : 0.0f });
        if (!ImGui::BeginPopup("##new"))
        {
            return;
        }
        ImGui::IsWindowAppearing() ? ImGui::SetKeyboardFocusHere() : void();
        ImGui::SetNextItemWidth(260.0f);
        const ReadyMade* pFrom = findReadyMade(mNewFrom);
        const std::string hint = pFrom != nullptr ? "Its name, or " + std::string(pFrom->pLabel) : "Its name, such as Shopkeeper";
        const bool isEntered = ImGui::InputTextWithHint("##name", hint.c_str(), &mNewName, ImGuiInputTextFlags_EnterReturnsTrue);
        drawStarts();
        if (mNewFrom.empty())
        {
            ImGui::TextDisabled("What is it?");
            const std::vector<Category> categories = getEditor().getLibrary().getCategories();
            for (std::size_t i = 0; i < categories.size(); i++)
            {
                i % 3 != 0 ? ImGui::SameLine(0.0f, 5.0f) : void();
                if (drawToggle(categories[i].label.c_str(), mNewKinds.front() == categories[i].name))
                {
                    mNewKinds = { categories[i].name };
                }
                ImGui::SetItemTooltip("%s", categories[i].help.c_str());
            }
        }
        ImGui::TextDisabled("Where will it be seen?");
        for (std::size_t i = 0; i < getFileViews().size(); i++)
        {
            const FileLabel& view = getFileViews()[i];
            i % 4 != 0 ? ImGui::SameLine(0.0f, 5.0f) : void();
            if (drawToggle(view.pLabel, mNewView == view.name))
            {
                mNewView = std::string(view.name);
            }
            ImGui::SetItemTooltip("%s", view.pHelp);
        }
        CORE_ASSERT(!mNewKinds.empty());
        ImGui::Spacing();
        const std::string name = mNewName.empty() && pFrom != nullptr ? pFrom->pLabel : mNewName;
        ImGui::BeginDisabled(!ProjectFiles::isNameFine(name));
        if (ImGui::Button("Make It") || (isEntered && ProjectFiles::isNameFine(name)))
        {
            useLater("thing new", { { "name", name }, { "as", pFrom != nullptr ? "" : mNewKinds.front() }, { "view", mNewView }, { "from", mNewFrom } });
            mNewFrom.clear();
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndDisabled();
        ImGui::EndPopup();
        CORE_ASSERT(!mNewView.empty());
    }

    void LibraryWindow::drawStarts()
    {
        constexpr std::size_t IN_A_ROW = 4;
        const std::span<const ReadyMade> all = getReadyMades();
        ImGui::TextDisabled("Start from something that works");
        if (drawToggle("Nothing", mNewFrom.empty()))
        {
            mNewFrom.clear();
        }
        ImGui::SetItemTooltip("Something plain, to add to");
        for (std::size_t i = 0; i < all.size(); i++)
        {
            (i + 1) % IN_A_ROW != 0 ? ImGui::SameLine(0.0f, 5.0f) : void();
            if (drawToggle(all[i].pLabel, mNewFrom == all[i].name))
            {
                mNewFrom = std::string(all[i].name);
            }
            ImGui::SetItemTooltip("%s", all[i].pHelp);
        }
        const ReadyMade* pFrom = findReadyMade(mNewFrom);
        CORE_ASSERT(mNewFrom.empty() || pFrom != nullptr);
        if (pFrom != nullptr)
        {
            ImGui::TextDisabled("%s. It's plain until there's art of it.", pFrom->pHelp);
        }
    }

    void LibraryWindow::drawCards()
    {
        const int columns = std::max(1, (int)((ImGui::GetContentRegionAvail().x + GAP) / (CARD + GAP)));
        CORE_ASSERT(columns > 0);
        if (mShown.empty())
        {
            const bool isAll = getEditor().getLibrary().getThings().empty();
            ImGui::TextWrapped("%s", isAll ? "Nothing yet. Drop a drawing or a model anywhere on the editor, or choose New for something that has no art yet." : mIsOnlyNeeding ? "Nothing here waits for that." : "Nothing here.");
            return;
        }
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { GAP, GAP });
        for (std::size_t i = 0; i < mShown.size(); i++)
        {
            i % (std::size_t)columns != 0 ? ImGui::SameLine() : void();
            drawCard(mShown[i]);
        }
        ImGui::PopStyleVar();
        CORE_ASSERT(ImGui::GetStyle().ItemSpacing.x >= 0.0f);
    }

    void LibraryWindow::drawCard(const Thing& thing)
    {
        CORE_ASSERT(!thing.path.empty());
        const float line = ImGui::GetTextLineHeight();
        const float picture = CARD * 0.72f;
        const ImVec2 size = { CARD, picture + line * 3.0f + DOTS + GAP * 2.0f };
        const ImVec2 from = ImGui::GetCursorScreenPos();
        const ImVec2 to = { from.x + size.x, from.y + size.y };
        const std::string kinds = describeChoices({ .kinds = thing.kinds });
        const std::string state = describeState(thing);
        ImGui::PushID(thing.path.c_str());
        if (ImGui::InvisibleButton("##card", size))
        {
            useLater("thing open", { { "name", thing.path } });
        }
        const bool isChosen = static_cast<CardWindow&>(*getEditor().find("Card")).getThing() == thing.path;
        ImDrawList& list = *ImGui::GetWindowDrawList();
        list.AddRectFilled(from, to, ImGui::GetColorU32(isChosen ? ImGuiCol_Header : ImGui::IsItemHovered() ? ImGuiCol_HeaderHovered : ImGuiCol_FrameBg, isChosen ? 1.0f : 0.6f), 5.0f);
        if (!state.empty())
        {
            ImGui::SetItemTooltip("%s\n%s", thing.name.c_str(), state.c_str());
        }
        if (ImGui::BeginDragDropSource())
        {
            setDraggedAssets({ thing.path });
            ImGui::TextUnformatted(thing.name.c_str());
            ImGui::EndDragDropSource();
        }
        if (ImGui::BeginDragDropTarget())
        {
            const ImGuiPayload* pPayload = ImGui::AcceptDragDropPayload(ASSET_PAYLOAD);
            for (const std::string& path : pPayload != nullptr ? readDraggedAssets(*pPayload) : std::vector<std::string>())
            {
                const bool isSound = FileFacts::findSort(path) == FileFacts::Sort::SOUND;
                useLater("thing add", { { "name", thing.path }, { "part", isSound ? "sounds" : "looks" }, { "what", path } });
            }
            ImGui::EndDragDropTarget();
        }
        drawMenu(thing);
        ImGui::PopID();
        const float room = (CARD - picture) * 0.5f;
        static_cast<ProjectWindow&>(*getEditor().find("Project")).drawPicture(thing.path, { from.x + room, from.y + 2.0f, picture, picture });
        const float top = from.y + picture + GAP;
        drawMiddle({ from.x + 4.0f, top }, CARD - 8.0f, thing.name, ImGui::GetColorU32(ImGuiCol_Text));
        drawMiddle({ from.x + 4.0f, top + line }, CARD - 8.0f, kinds, ImGui::GetColorU32(ImGuiCol_TextDisabled));
        drawMiddle({ from.x + 4.0f, top + line * 2.0f }, CARD - 8.0f, state, ImGui::GetColorU32(WARNING_COLOR));
        drawDots(thing, { (from.x + to.x) * 0.5f, to.y - DOTS * 0.5f - 2.0f });
        CORE_ASSERT(to.x > from.x);
    }

    void LibraryWindow::drawDots(const Thing& thing, ImVec2 middle)
    {
        constexpr float APART = 11.0f;
        constexpr float ROUND = 3.0f;
        ImDrawList& list = *ImGui::GetWindowDrawList();
        CORE_ASSERT(middle.x >= 0.0f || middle.x < 0.0f);
        for (std::size_t i = 0; i < PART_COUNT; i++)
        {
            const ImVec2 at = { middle.x + ((float)i - (float)(PART_COUNT - 1) * 0.5f) * APART, middle.y };
            const Thing::State state = thing.states[i];
            if (thing.isWanted[i])
            {
                list.AddCircle(at, ROUND + 0.5f, ImGui::GetColorU32(WARNING_COLOR), 0, 1.5f);
            }
            else
            {
                list.AddCircleFilled(at, ROUND, state == Thing::State::NONE ? ImGui::GetColorU32(ImGuiCol_TextDisabled, 0.35f) : ImGui::GetColorU32(HAPPENED_COLOR));
            }
            if (ImGui::IsMouseHoveringRect({ at.x - APART * 0.5f, at.y - DOTS * 0.5f }, { at.x + APART * 0.5f, at.y + DOTS * 0.5f }) && ImGui::IsWindowHovered())
            {
                const PartLabel& label = getParts()[i];
                ImGui::SetTooltip("%s: %s", label.pLabel, thing.isWanted[i] ? "still needed" : state == Thing::State::NONE ? label.pNone : "there");
            }
        }
        CORE_ASSERT(thing.states.size() == thing.isWanted.size());
    }

    void LibraryWindow::drawMenu(const Thing& thing)
    {
        if (!ImGui::BeginPopupContextItem("##menu"))
        {
            return;
        }
        const std::string path = thing.path;
        CORE_ASSERT(!path.empty());
        if (ImGui::MenuItem("Open its card"))
        {
            useLater("thing open", { { "name", path } });
        }
        if (ImGui::MenuItem("Try it"))
        {
            useLater("stage open", { { "with", path } });
        }
        if (ImGui::MenuItem("Put it in the scene", nullptr, false, getEditor().getEdits().getWorld() != nullptr))
        {
            mLater.emplace_back([this, path]() { getEditor().placeInView(path); });
        }
        if (ImGui::BeginMenu("Its category"))
        {
            for (const Category& category : getEditor().getLibrary().getCategories())
            {
                const bool isOn = std::find(thing.kinds.begin(), thing.kinds.end(), category.name) != thing.kinds.end();
                if (ImGui::MenuItem(category.label.c_str(), nullptr, isOn))
                {
                    useLater("thing sort", { { "name", path }, { "as", category.name } });
                }
            }
            ImGui::EndMenu();
        }
        if (ImGui::MenuItem("Ask for something..."))
        {
            mLater.emplace_back([this, path]() { getEditor().startAsking(path, std::nullopt); });
        }
        ImGui::Separator();
        if (ImGui::MenuItem("Make a Package of It...", nullptr, false, !path.starts_with("assets/packages/")))
        {
            useLater("package choose", { { "things", path } });
        }
        if (ImGui::MenuItem("Show it in the Project window"))
        {
            useLater("asset show", { { "path", path } });
        }
        if (ImGui::MenuItem("Delete"))
        {
            mLater.emplace_back([this, path]() { getEditor().askToDelete({ path }); });
        }
        ImGui::EndPopup();
        CORE_ASSERT(!thing.kinds.empty());
    }

    void LibraryWindow::drawRequests()
    {
        CORE_ASSERT(getEditor().getProject() != nullptr);
        const std::vector<Request> all = getEditor().getLibrary().getRequests().getAll();
        ImGui::SeparatorText("Asked for");
        for (const Request& request : all)
        {
            const bool isTheirs = !mRole.has_value() || !request.part.has_value() || getLabel(*request.part).role == mRole;
            if (isTheirs || !mIsOnlyNeeding)
            {
                ImGui::PushID(request.id.c_str());
                drawRequest(request);
                ImGui::PopID();
            }
        }
        CORE_ASSERT(!all.empty());
    }

    void LibraryWindow::drawRequest(const Request& request)
    {
        const std::string by = request.by.has_value() ? std::string("Asked by ") + getLabel(*request.by).pLabel : std::string("Asked for");
        const std::string at = request.at.empty() ? std::string() : ", at " + request.at;
        CORE_ASSERT(!request.id.empty());
        ImGui::TextWrapped("%s", request.describe().c_str());
        ImGui::TextDisabled("%s%s%s", by.c_str(), at.c_str(), request.part.has_value() ? "" : ", something else");
        if (!request.answer.empty())
        {
            ImGui::TextWrapped(ICON_FA_REPLY "  %s", request.answer.c_str());
        }
        const bool canOpen = getEditor().getLibrary().find(request.thing) != nullptr;
        if (canOpen)
        {
            goOn("Open");
            if (ImGui::SmallButton("Open"))
            {
                useLater("thing open", { { "name", request.thing } });
            }
            ImGui::SetItemTooltip("Its card, where it can be added");
        }
        goOn("Answer");
        if (ImGui::SmallButton("Answer"))
        {
            mLater.emplace_back([this, request]() { getEditor().startAnswering(request); });
        }
        goOn("Done");
        if (ImGui::SmallButton("Done"))
        {
            useLater("request done", { { "request", request.id } });
        }
        ImGui::SetItemTooltip("Takes it off the list. That happens by itself when it's added.");
        ImGui::Spacing();
        CORE_ASSERT(!by.empty());
    }
}
