#include "CardWindow.h"

#include <algorithm>
#include <filesystem>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/Character.h>
#include <objects/Cue.h>
#include <objects/Walker.h>

#include "AssetDrag.h"
#include "Look.h"
#include "Text.h"
#include "ThingEdits.h"
#include "editor/Editor.h"
#include "editor/FileFacts.h"
#include "editor/FileGuess.h"

namespace editor
{
    namespace
    {
        constexpr const char* PICKER = "##pick";
        constexpr const char* HEARD = "heard";
        constexpr float NAMES = 60.0f; // How wide the short ones are, so that what's said of them lines up
        constexpr ImVec4 CHOSEN = { 0.20f, 0.42f, 0.74f, 1.0f };

        // What a file that's dropped on a card is for
        Part findPartOf(const std::string& file)
        {
            CORE_ASSERT(!file.empty());
            return engine::EffectDesign::isOne(file) ? Part::EFFECTS : FileFacts::findSort(file) == FileFacts::Sort::SOUND ? Part::SOUNDS : Part::LOOKS;
        }

        // Whether a button with that on it still fits on this line, which it's put on then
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

    CardWindow::CardWindow() : Window("Card", "Library", "All that one thing is made of: how it looks, moves and sounds, and what it does."), mValues([this](std::string_view endings) { return getEditor().findFilesFor(endings); })
    {
        mBeside = "Inspector";
    }

    bool CardWindow::hasKeys(int shortcut) const
    {
        CORE_ASSERT(shortcut != 0);
        return shortcut == (ImGuiMod_Ctrl | ImGuiKey_Z) && !getEditor().getLibrary().getUndoName().empty();
    }

    void CardWindow::onSave(core::Data& data) const
    {
        CORE_ASSERT(data.isGroup());
        data.set("thing", mPath);
    }

    void CardWindow::onLoad(const core::Data& data)
    {
        setThing(data.get("thing").getText());
        CORE_ASSERT(mSearch.empty());
    }

    void CardWindow::setThing(const std::string& path)
    {
        CORE_ASSERT(path.size() < 10000);
        mPath = path;
        mSearch.clear();
    }

    void CardWindow::noteMoved(const std::string& from, const std::string& to)
    {
        CORE_ASSERT(!to.empty());
        mPath = mPath == from ? to : mPath;
    }

    bool CardWindow::take(const std::vector<std::string>& files)
    {
        const Thing* pThing = getEditor().getLibrary().find(mPath);
        CORE_ASSERT(!files.empty());
        for (const std::string& file : pThing != nullptr ? files : std::vector<std::string>())
        {
            add({ .part = findPartOf(file) }, file);
        }
        return pThing != nullptr;
    }

    void CardWindow::useLater(const std::string& command, const std::vector<std::pair<std::string, std::string>>& values)
    {
        core::Data given = core::Data::makeGroup();
        for (const std::pair<std::string, std::string>& value : values)
        {
            value.second.empty() ? void() : given.set(value.first, value.second);
        }
        CORE_ASSERT(!command.empty());
        mLater.emplace_back([this, command, given]() { getEditor().use(command, given); });
    }

    void CardWindow::add(const Picking& picking, const std::string& what)
    {
        CORE_ASSERT(!what.empty());
        useLater("thing add", { { "name", mPath }, { "part", std::string(getLabel(picking.part).name) }, { "what", what }, { "replaces", picking.replaced }, { "request", picking.request }, { "at", picking.at.find(':') != std::string::npos ? picking.at : "" }, { "when", picking.at.find(':') == std::string::npos ? picking.at : "" } });
    }

    void CardWindow::onDraw()
    {
        CORE_ASSERT(mSearch.size() < 10000);
        const Thing* pThing = getEditor().getLibrary().find(mPath);
        if (pThing == nullptr)
        {
            ImGui::TextWrapped("%s", mPath.empty() ? "Choose something in the Library window, and all that it's made of is here: how it looks, what it does and what it's heard doing." : (mPath + " is no longer there.").c_str());
            if (ImGui::Button("Show the Library"))
            {
                getEditor().show(*getEditor().find("Library"));
            }
        }
        else
        {
            const Thing thing = *pThing; // As it can be read again meanwhile
            const float bottom = ImGui::GetTextLineHeightWithSpacing() * 3.0f + ImGui::GetStyle().ItemSpacing.y * 2.0f;
            if (ImGui::BeginChild("##parts", { 0.0f, -bottom }))
            {
                drawTop(thing);
                for (const PartLabel& label : getParts())
                {
                    ImGui::PushID((int)label.part);
                    drawPart(thing, label);
                    ImGui::PopID();
                }
                drawPicker();
            }
            ImGui::EndChild();
            takeFiles({});
            drawBottom(thing);
        }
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

    void CardWindow::drawTop(const Thing& thing)
    {
        CORE_ASSERT(!thing.path.empty());
        constexpr const char* TRY = ICON_FA_PLAY "  Try It";
        ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * 1.35f);
        ImGui::TextUnformatted(thing.name.c_str());
        ImGui::PopFont();
        ImGui::SetItemTooltip("%s", thing.path.c_str());
        drawKinds(thing);
        ImGui::PushStyleColor(ImGuiCol_Button, CHOSEN);
        if (ImGui::Button(TRY))
        {
            useLater("stage open", { { "with", thing.path } });
        }
        ImGui::PopStyleColor();
        ImGui::SetItemTooltip("On a stage, playing as it if it's somebody");
        goOn("Put It in the Scene");
        ImGui::BeginDisabled(getEditor().getEdits().getWorld() == nullptr);
        if (ImGui::Button("Put It in the Scene"))
        {
            mLater.emplace_back([this, path = thing.path]() { getEditor().placeInView(path); });
        }
        ImGui::EndDisabled();
        if (!thing.isWhole)
        {
            ImGui::TextDisabled(ICON_FA_HOURGLASS "  Still looking at its files");
        }
        CORE_ASSERT(!thing.name.empty());
    }

    void CardWindow::drawKinds(const Thing& thing)
    {
        CORE_ASSERT(!thing.path.empty());
        const Library& library = getEditor().getLibrary();
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 9.0f);
        for (const std::string& kind : thing.kinds)
        {
            const Category* pCategory = library.findCategory(kind);
            const std::string label = pCategory != nullptr ? pCategory->label : startLarge(kind);
            ImGui::Button(label.c_str()) ? ImGui::OpenPopup("##kinds") : void();
            ImGui::SetItemTooltip("%s", thing.isGuessed ? "A guess. Click to choose another." : "Click to choose another");
            goOn(label.c_str());
        }
        const FileLabel* pView = findLabel(getFileViews(), thing.view);
        if (pView != nullptr)
        {
            ImGui::BeginDisabled();
            ImGui::Button(pView->pLabel);
            ImGui::EndDisabled();
            goOn(ICON_FA_PLUS);
        }
        ImGui::Button(ICON_FA_PLUS) ? ImGui::OpenPopup("##kinds") : void();
        ImGui::PopStyleVar();
        ImGui::SetItemTooltip("It can be several things");
        drawKindMenu(thing);
        CORE_ASSERT(!thing.kinds.empty());
    }

    void CardWindow::drawKindMenu(const Thing& thing)
    {
        if (!ImGui::BeginPopup("##kinds"))
        {
            return;
        }
        ImGui::TextDisabled("Hold Ctrl for several");
        for (const Category& category : getEditor().getLibrary().getCategories())
        {
            const bool isOn = std::find(thing.kinds.begin(), thing.kinds.end(), category.name) != thing.kinds.end();
            if (ImGui::MenuItem(category.label.c_str(), nullptr, isOn))
            {
                std::string kinds = category.name;
                for (const std::string& kind : ImGui::GetIO().KeyCtrl ? thing.kinds : std::vector<std::string>())
                {
                    kinds += kind != category.name ? "," + kind : "";
                }
                useLater("thing sort", { { "name", thing.path }, { "as", kinds } });
            }
            ImGui::SetItemTooltip("%s", category.help.c_str());
        }
        ImGui::EndPopup();
        CORE_ASSERT(!thing.path.empty());
    }

    void CardWindow::drawPart(const Thing& thing, const PartLabel& label)
    {
        CORE_ASSERT(thing.lines.size() < 100000);
        const Thing::State state = thing.states[(std::size_t)label.part];
        const bool isWanted = thing.isWanted[(std::size_t)label.part];
        const std::string who = label.role.has_value() ? std::string("By ") + getLabel(*label.role).pLabel : std::string("Worked out");
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::TextColored(isWanted ? WARNING_COLOR : state == Thing::State::NONE ? ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled) : HAPPENED_COLOR, "%s", isWanted ? ICON_FA_CIRCLE_EXCLAMATION : state == Thing::State::NONE ? ICON_FA_CIRCLE_MINUS : ICON_FA_CIRCLE_CHECK);
        ImGui::SameLine();
        ImGui::TextUnformatted(label.pLabel);
        ImGui::SetItemTooltip("%s", label.pHelp);
        ImGui::SameLine();
        ImGui::TextDisabled("%s", who.c_str());
        ImGui::Indent();
        bool isAny = false;
        for (const ThingLine& line : thing.lines)
        {
            if (line.part == label.part)
            {
                ImGui::PushID(line.name.c_str());
                ImGui::PushID((int)(line.component.value & 0x7fffffffu));
                drawLine(thing, line);
                ImGui::PopID();
                ImGui::PopID();
                isAny = true;
            }
        }
        if (!isAny)
        {
            ImGui::TextDisabled("%s", label.pNone);
        }
        drawRequests(thing, label);
        drawButtons(thing, label);
        ImGui::Unindent();
        CORE_ASSERT(isAny == (state != Thing::State::NONE));
    }

    void CardWindow::drawFileButton(const ThingLine& line)
    {
        CORE_ASSERT(!line.name.empty());
        if (line.part == Part::SOUNDS && !line.file.empty())
        {
            if (ImGui::SmallButton(ICON_FA_VOLUME_HIGH))
            {
                hear(line.file);
            }
            ImGui::SetItemTooltip("Hear it");
            ImGui::SameLine();
            if (ImGui::SmallButton(ICON_FA_PENCIL))
            {
                useLater("asset open", { { "path", line.file } });
            }
            ImGui::SetItemTooltip("Change it in the Sound Editor, or in your own program if it follows a file of that");
            ImGui::SameLine();
        }
        if (line.part == Part::EFFECTS && !line.file.empty())
        {
            if (ImGui::SmallButton(ICON_FA_PENCIL))
            {
                useLater("effect open", { { "path", line.file } });
            }
            ImGui::SetItemTooltip("Change it in the Effect Editor");
            ImGui::SameLine();
        }
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void CardWindow::drawLine(const Thing& thing, const ThingLine& line)
    {
        CORE_ASSERT(!thing.path.empty());
        const bool isMoment = line.part == Part::SOUNDS || line.part == Part::EFFECTS;
        const bool canDrop = !line.component.isNone() && line.part != Part::CONTROLS && line.part != Part::LOOKS;
        CORE_ASSERT(!line.name.empty());
        if (line.part == Part::BEHAVIOURS && !thing.isFile())
        {
            drawBehaviour(thing, line);
            return;
        }
        drawFileButton(line);
        ImGui::AlignTextToFramePadding();
        ImGui::PushTextWrapPos(0.0f);
        ImGui::TextUnformatted(line.name.c_str());
        ImGui::PopTextWrapPos();
        const std::string from = (line.inside.empty() ? std::string() : "On " + line.inside + " inside it. ") + line.file;
        from.empty() ? void() : ImGui::SetItemTooltip("%s", from.c_str());
        if (isMoment)
        {
            takeFiles({ .part = line.part, .replaced = line.address });
        }
        if (canDrop)
        {
            ImGui::SameLine();
            if (ImGui::SmallButton(ICON_FA_XMARK))
            {
                useLater("thing drop", { { "name", thing.path }, { "what", objects::writeId(line.component) } });
            }
            ImGui::SetItemTooltip("Take it away. Ctrl+Z puts it back.");
        }
        if (isMoment && !line.about.empty())
        {
            drawWhen(thing, line);
            drawMore(thing, line);
        }
        else if (!line.about.empty())
        {
            drawAbout(line, !canDrop);
        }
        if (line.part == Part::MOVES && line.isStandIn)
        {
            ImGui::SameLine();
            if (ImGui::SmallButton("Ask for One"))
            {
                mLater.emplace_back([this, path = thing.path, move = line.name]() { getEditor().startAsking(path, Part::MOVES, move); });
            }
        }
    }

    void CardWindow::drawAbout(const ThingLine& line, bool isBesideName)
    {
        CORE_ASSERT(!line.about.empty());
        const float taken = !isBesideName ? 0.0f : ImGui::GetItemRectMax().x - ImGui::GetCursorScreenPos().x;
        const float room = ImGui::GetContentRegionAvail().x - std::max(taken, NAMES) - (line.part == Part::MOVES && line.isStandIn ? ImGui::CalcTextSize("Ask for One").x + 24.0f : 12.0f);
        if (isBesideName && ImGui::CalcTextSize(line.about.c_str()).x < room) // Next to its name when there's room
        {
            ImGui::SameLine(0.0f, std::max(12.0f, NAMES - taken));
        }
        ImGui::PushStyleColor(ImGuiCol_Text, line.isStandIn ? WARNING_COLOR : ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
        ImGui::TextWrapped("%s", line.about.c_str());
        ImGui::PopStyleColor();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void CardWindow::drawWhen(const Thing& thing, const ThingLine& line)
    {
        CORE_ASSERT(!line.component.isNone());
        ImGui::SetNextItemWidth(std::min(210.0f, ImGui::GetContentRegionAvail().x));
        if (!ImGui::BeginCombo("##when", line.about.c_str()))
        {
            return;
        }
        for (const std::pair<std::string, std::string>& moment : listMoments(thing))
        {
            if (ImGui::Selectable(moment.first.c_str(), objects::isSameName(line.when, moment.second)))
            {
                useLater("thing when", { { "name", thing.path }, { "what", objects::writeId(line.component) }, { "when", moment.second } });
            }
        }
        ImGui::TextDisabled("Or the name of any move");
        if (ImGui::InputTextWithHint("##other", "such as wave", &mSearch, ImGuiInputTextFlags_EnterReturnsTrue) && !mSearch.empty())
        {
            useLater("thing when", { { "name", thing.path }, { "what", objects::writeId(line.component) }, { "when", std::exchange(mSearch, {}) } });
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndCombo();
        CORE_ASSERT(!thing.path.empty());
    }

    void CardWindow::drawRequests(const Thing& thing, const PartLabel& label)
    {
        const std::vector<const Request*> asked = getEditor().getLibrary().getRequests().list(thing.path, label.part);
        const std::string button = "Add " + std::string(label.part == Part::LOOKS || label.part == Part::MOVES ? "Art" : label.part == Part::SOUNDS ? "a Sound" : "It");
        for (const Request* pRequest : asked)
        {
            const Request request = *pRequest;
            ImGui::PushID(request.id.c_str());
            ImGui::PushStyleColor(ImGuiCol_Text, WARNING_COLOR);
            ImGui::TextWrapped("%s", (request.text.empty() ? std::string("Asked for") : startLarge(request.text)).c_str());
            ImGui::PopStyleColor();
            const Picking picking = { .part = label.part, .request = request.id, .at = request.at };
            takeFiles(picking);
            const std::string by = request.by.has_value() ? std::string("Asked by ") + getLabel(*request.by).pLabel : std::string("Asked for");
            ImGui::TextDisabled("%s%s", by.c_str(), request.at.empty() ? "" : (", at " + request.at).c_str());
            if (label.part != Part::EVENTS && ImGui::SmallButton(button.c_str()))
            {
                pick(picking);
            }
            label.part != Part::EVENTS ? ImGui::SameLine() : void();
            if (ImGui::SmallButton("Done"))
            {
                useLater("request done", { { "request", request.id } });
            }
            ImGui::PopID();
        }
        CORE_ASSERT(asked.size() <= getEditor().getLibrary().getRequests().getAll().size());
    }

    void CardWindow::drawButtons(const Thing& thing, const PartLabel& label)
    {
        CORE_ASSERT(!thing.path.empty());
        const Thing::State state = thing.states[(std::size_t)label.part];
        const bool hasMoves = std::any_of(thing.lines.begin(), thing.lines.end(), [](const ThingLine& line) { return line.part == Part::MOVES && !line.file.empty(); });
        const bool isMoved = state != Thing::State::NONE;
        switch (label.part)
        {
            case Part::LOOKS:
                ImGui::SmallButton(state == Thing::State::THERE ? "Swap" : "Add") ? pick({ .part = Part::LOOKS }) : void();
                drawOpen(thing, Part::LOOKS);
                drawDrawing(thing);
                break;
            case Part::MOVES:
                drawOpen(thing, Part::MOVES);
                break;
            case Part::BODY: ImGui::SmallButton("Change") ? pick({ .part = Part::BODY }) : void(); break;
            case Part::SOUNDS:
            case Part::EFFECTS:
            case Part::BEHAVIOURS: ImGui::SmallButton("Add") ? pick({ .part = label.part }) : void(); break;
            case Part::CONTROLS:
                if (ImGui::SmallButton(isMoved ? "Take Them Away" : "Let the Player Move It"))
                {
                    add({ .part = Part::CONTROLS }, isMoved ? "no" : "yes");
                }
                if (isMoved)
                {
                    goOn("Change the Keys");
                    ImGui::SmallButton("Change the Keys") ? getEditor().show(*getEditor().find("Project Settings")) : void();
                }
                break;
            case Part::EVENTS:
                if (!thing.isFile() && ImGui::SmallButton("Open"))
                {
                    useLater("scene open", { { "name", thing.path } });
                    mLater.emplace_back([this]() { getEditor().show(*getEditor().find("Event System")); });
                }
                break;
        }
        const bool isFirst = (label.part == Part::MOVES && !hasMoves) || (label.part == Part::EVENTS && thing.isFile());
        isFirst ? void() : goOn("Ask for It");
        if (ImGui::SmallButton("Ask for It"))
        {
            mLater.emplace_back([this, path = thing.path, part = label.part]() { getEditor().startAsking(path, part); });
        }
        ImGui::SetItemTooltip("Lets whoever sees to that know what's needed");
        CORE_ASSERT((std::size_t)label.part < PART_COUNT);
    }

    void CardWindow::drawOpen(const Thing& thing, Part part)
    {
        CORE_ASSERT(part == Part::LOOKS || part == Part::MOVES);
        const auto it = std::find_if(thing.lines.begin(), thing.lines.end(), [part](const ThingLine& line) { return line.part == part && !line.file.empty(); });
        if (it == thing.lines.end())
        {
            return;
        }
        part == Part::LOOKS ? goOn("Open") : void();
        ImGui::PushID((int)part);
        if (ImGui::SmallButton("Open"))
        {
            CORE_ASSERT(!it->file.empty());
            mLater.emplace_back([this, file = it->file]() { getEditor().reviewImports({ file }); });
        }
        ImGui::PopID();
        ImGui::SetItemTooltip("%s", part == Part::LOOKS ? "Its size, its surfaces and the like" : "What each move is called, and how fast it goes");
    }

    void CardWindow::drawDrawing(const Thing& thing)
    {
        const auto it = std::find_if(thing.lines.begin(), thing.lines.end(), [](const ThingLine& line) { return line.part == Part::LOOKS && !line.file.empty(); });
        const std::string file = it != thing.lines.end() ? it->file : std::string();
        CORE_ASSERT(!thing.path.empty());
        if (!file.empty() && !Drawings::canOpen(file))
        {
            return; // Such as a model
        }
        goOn("Draw It");
        if (ImGui::SmallButton("Draw It"))
        {
            file.empty() ? useLater("drawing start", { { "name", thing.name }, { "for", thing.path } }) : useLater("drawing open", { { "path", file } });
        }
        ImGui::SetItemTooltip("%s", file.empty() ? "Makes its art here, with pixels" : "Goes on drawing it here");
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void CardWindow::drawBottom(const Thing& thing)
    {
        CORE_ASSERT(!thing.path.empty());
        const std::string command = "engine thing add " + quote(thing.name) + (thing.needs(Role::ART) ? " looks art.png" : " sound step.wav --at walk:2,6");
        CORE_ASSERT(!thing.name.empty());
        ImGui::Separator();
        if (!thing.isFile() && ImGui::SmallButton("Open It in the Scene Window"))
        {
            useLater("scene open", { { "name", thing.path } });
        }
        ImGui::SetItemTooltip("For all that isn't here, such as where each part of it is");
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
        ImGui::TextWrapped("%s", command.c_str());
        ImGui::PopStyleColor();
        ImGui::IsItemClicked() ? ImGui::SetClipboardText(command.c_str()) : void();
        ImGui::SetItemTooltip("Such as this, from a terminal. Click to copy.");
    }

    void CardWindow::takeFiles(const Picking& picking)
    {
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
        if (!ImGui::BeginDragDropTarget())
        {
            return;
        }
        const ImGuiPayload* pPayload = ImGui::AcceptDragDropPayload(ASSET_PAYLOAD);
        for (const std::string& path : pPayload != nullptr ? readDraggedAssets(*pPayload) : std::vector<std::string>())
        {
            Picking fitting = picking;
            const Part part = findPartOf(path);
            fitting = part == picking.part || (part == Part::LOOKS && picking.part == Part::MOVES) ? fitting : Picking{ .part = part };
            add(fitting, path);
        }
        ImGui::EndDragDropTarget();
    }

    void CardWindow::pick(const Picking& picking)
    {
        CORE_ASSERT(!mPath.empty());
        CORE_ASSERT(picking.part != Part::EVENTS);
        mPicking = picking;
        mPicking.isNew = true;
        mSearch.clear();
        mOptions = listOptions(picking.part);
    }

    std::vector<CardWindow::Option> CardWindow::listFiles(bool isSound)
    {
        CORE_ASSERT(getEditor().getProject() != nullptr);
        std::vector<Option> options;
        for (const ProjectFiles::Entry& entry : getEditor().getFiles().getAll())
        {
            const FileFacts::Sort sort = FileFacts::findSort(entry.path);
            const bool isArt = sort == FileFacts::Sort::PICTURE || sort == FileFacts::Sort::MODEL;
            if (!entry.isFolder && ProjectFiles::isAsset(entry.path) && (isSound ? sort == FileFacts::Sort::SOUND : isArt))
            {
                options.push_back({ entry.path, std::filesystem::path(entry.path).filename().string(), entry.path });
            }
        }
        std::stable_sort(options.begin(), options.end(), [](const Option& one, const Option& other) { return one.label < other.label; });
        CORE_ASSERT(options.size() <= getEditor().getFiles().getAll().size());
        return options;
    }

    std::vector<CardWindow::Option> CardWindow::listFromSettings(const std::string& section)
    {
        CORE_ASSERT(section.find('.') == std::string::npos);
        std::vector<Option> options;
        const ProjectSettings& settings = getEditor().getSettings();
        const std::string start = section + ".";
        for (const std::string& file : settings.getFiles())
        {
            for (const ProjectSettings::Value& value : settings.getValues(file))
            {
                const std::size_t end = value.key.find('.', start.size());
                const std::string name = value.key.starts_with(start) && end != std::string::npos ? value.key.substr(start.size(), end - start.size()) : std::string();
                if (!name.empty() && std::none_of(options.begin(), options.end(), [&name](const Option& option) { return option.what == name; }))
                {
                    options.push_back({ name, startLarge(name), "From the game's settings" });
                }
            }
        }
        CORE_ASSERT(!section.empty());
        return options;
    }

    std::vector<CardWindow::Option> CardWindow::listOptions(Part part)
    {
        std::vector<Option> options;
        CORE_ASSERT((std::size_t)part < PART_COUNT);
        if (part == Part::LOOKS || part == Part::MOVES || part == Part::SOUNDS)
        {
            return listFiles(part == Part::SOUNDS);
        }
        if (part == Part::EFFECTS)
        {
            for (const ProjectFiles::Entry& entry : getEditor().getFiles().getAll())
            {
                const bool isOne = !entry.isFolder && ProjectFiles::isAsset(entry.path) && engine::EffectDesign::isOne(entry.path);
                isOne ? options.push_back({ entry.path, EffectFiles::getName(entry.path), entry.path }) : void();
            }
            const std::vector<Option> others = listFromSettings("effects");
            options.insert(options.end(), others.begin(), others.end());
            for (const std::string& name : engine::listUsualEffects())
            {
                options.push_back({ .what = name, .label = startLarge(name), .heading = "Always there" });
            }
        }
        if (part == Part::BODY)
        {
            std::for_each(getFileBodies().begin(), getFileBodies().end(), [&options](const FileLabel& body) { options.push_back({ std::string(body.name), body.pLabel, body.pHelp }); });
        }
        if (part == Part::BEHAVIOURS)
        {
            for (const Behaviour& behaviour : listBehaviours())
            {
                options.push_back({ .what = behaviour.name, .label = behaviour.label, .help = behaviour.help, .heading = behaviour.isOwn ? "Your game's own" : "", .isHelpShown = true });
            }
        }
        CORE_ASSERT(options.size() < 100000);
        return options;
    }

    bool CardWindow::drawOption(const Option& option)
    {
        CORE_ASSERT(!option.label.empty());
        ImGui::PushID(option.what.c_str());
        if (mPicking.part == Part::SOUNDS)
        {
            ImGui::SmallButton(ICON_FA_VOLUME_HIGH) ? hear(option.what) : void();
            ImGui::SameLine();
        }
        const bool isClicked = ImGui::Selectable(option.label.c_str());
        if (option.isHelpShown && !option.help.empty())
        {
            ImGui::Indent();
            ImGui::TextDisabled("%s", option.help.c_str());
            ImGui::Unindent();
        }
        else if (!option.help.empty())
        {
            ImGui::SetItemTooltip("%s", option.help.c_str());
        }
        ImGui::PopID();
        return isClicked;
    }

    void CardWindow::drawPicker()
    {
        CORE_ASSERT(mOptions.size() < 100000);
        if (std::exchange(mPicking.isNew, false))
        {
            ImGui::OpenPopup(PICKER);
        }
        ImGui::SetNextWindowSizeConstraints({ 240.0f, 0.0f }, { 440.0f, 460.0f });
        if (!ImGui::BeginPopup(PICKER))
        {
            return;
        }
        const bool isFile = mPicking.part == Part::LOOKS || mPicking.part == Part::MOVES || mPicking.part == Part::SOUNDS;
        ImGui::IsWindowAppearing() ? ImGui::SetKeyboardFocusHere() : void();
        ImGui::SetNextItemWidth(230.0f);
        const bool isEntered = ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search", &mSearch, ImGuiInputTextFlags_EnterReturnsTrue);
        std::string chosen;
        std::string heading;
        bool isAny = false;
        if (mPicking.part == Part::EFFECTS && ImGui::Selectable(ICON_FA_FIRE "  Make a new one..."))
        {
            const Thing* pThing = getEditor().getLibrary().find(mPath);
            useLater("effect start", { { "name", pThing != nullptr ? pThing->name + " Effect" : std::string() }, { "for", mPath } });
        }
        if (mPicking.part == Part::SOUNDS && ImGui::Selectable(ICON_FA_MICROPHONE "  Record or make a new one..."))
        {
            useLater("sound start", { { "for", mPath } });
        }
        for (const Option& option : mOptions)
        {
            if (!hasText(option.label, mSearch) && !(option.isHelpShown && hasText(option.help, mSearch)))
            {
                continue;
            }
            if (option.heading != heading)
            {
                heading = option.heading;
                ImGui::SeparatorText(heading.c_str());
            }
            const bool isClicked = drawOption(option);
            chosen = isClicked || (isEntered && !isAny) ? option.what : chosen;
            isAny = true;
        }
        if (isFile)
        {
            ImGui::TextDisabled("%s", isAny ? "Or drop a file from anywhere on the card" : "None here. Drop a file from anywhere on the card.");
        }
        if (!chosen.empty())
        {
            add(mPicking, chosen);
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
        CORE_ASSERT(!mPicking.isNew);
    }

    void CardWindow::hear(const std::string& file)
    {
        CORE_ASSERT(getEditor().getProject() != nullptr);
        const std::string whole = getEditor().getFiles().getFolder() + "/" + file;
        CORE_ASSERT(!file.empty());
        mAudio.setKeepsDevice(true); // The game that plays may be using it
        if (!mAudio.init())
        {
            engine::logWarning("EDITOR: there's nothing to hear sounds with on this computer");
            return;
        }
        mAudio.stopSound(HEARD);
        if (mAudio.addSound(HEARD, engine::readSound(whole), 1))
        {
            mAudio.playSound(HEARD);
            mHeard = file;
        }
    }
}
