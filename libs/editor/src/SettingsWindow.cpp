#include "SettingsWindow.h"

#include <algorithm>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>

#include "Look.h"
#include "Text.h"
#include "editor/Editor.h"

namespace editor
{
    namespace
    {
        using objects::Property;

        constexpr float LABELS = 0.4f; // Of the width

        std::string getSection(const std::string& key)
        {
            const std::size_t dot = key.find('.');
            CORE_ASSERT(!key.empty());
            return dot != std::string::npos ? key.substr(0, dot) : std::string();
        }

        // What's between the section and the name, such as "step" in "sounds.step.volume"
        std::string getGroup(const std::string& key)
        {
            const std::size_t first = key.find('.');
            const std::size_t last = key.rfind('.');
            CORE_ASSERT(!key.empty());
            return first != last ? key.substr(first + 1, last - first - 1) : std::string();
        }

        std::string nameSetting(const std::string& name)
        {
            std::string label = makeLabel(name);
            std::replace(label.begin(), label.end(), '_', ' ');
            CORE_ASSERT(!label.empty());
            return label;
        }
    }

    SettingsWindow::SettingsWindow() : Window("Project Settings", "Project Settings", "The keys, the sounds, the first scene and the rest that goes for the whole game."), mValues([](std::string_view /*endings*/) { return std::vector<std::string>(); }) {}

    void SettingsWindow::onDraw()
    {
        if (getEditor().getProject() == nullptr)
        {
            ImGui::TextDisabled("No project is open");
            return;
        }
        if (getEditor().getPlayer().isPlaying())
        {
            ImGui::TextColored(PLAYING_COLOR, "The game has changes made here once it starts again");
        }
        drawDetails();
        drawFiles();
        drawValues();
        drawAdding();
        CORE_ASSERT(mChanged.empty() == mPending.isNothing());
    }

    void SettingsWindow::drawLabel(const std::string& label, const std::string& help) const
    {
        CORE_ASSERT(!label.empty());
        const ImVec2 corner = ImGui::GetCursorScreenPos();
        const float start = ImGui::GetCursorPosX();
        const float width = (ImGui::GetWindowContentRegionMax().x - ImGui::GetWindowContentRegionMin().x) * LABELS;
        ImGui::AlignTextToFramePadding();
        ImGui::PushClipRect(corner, { corner.x + std::max(width - start, 1.0f), corner.y + ImGui::GetFrameHeight() }, true);
        ImGui::TextUnformatted(label.c_str());
        ImGui::PopClipRect();
        if (!help.empty() && ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip) && ImGui::BeginTooltip())
        {
            constexpr float WIDEST = 24.0f; // Letters
            ImGui::PushTextWrapPos(ImGui::GetFontSize() * WIDEST);
            ImGui::TextUnformatted(help.c_str());
            ImGui::PopTextWrapPos();
            ImGui::EndTooltip();
        }
        ImGui::SameLine(width + ImGui::GetStyle().WindowPadding.x);
    }

    void SettingsWindow::change(const std::string& key, const ValueEditor::Answer& answer)
    {
        CORE_ASSERT(!key.empty());
        if (answer.value.has_value())
        {
            mChanged = key;
            mPending = *answer.value;
        }
        if (mChanged == key && (answer.isLetGo || !ImGui::IsAnyItemActive()))
        {
            core::Data given = core::Data::makeGroup();
            given.set("name", std::exchange(mChanged, std::string()));
            given.set("value", mPending.getKind() == core::Data::Kind::TEXT ? mPending.getText() : mPending.write(false));
            given.set("file", mFile);
            mPending = core::Data();
            getEditor().use("settings set", given);
        }
        CORE_ASSERT(mChanged.empty() == mPending.isNothing());
    }

    void SettingsWindow::drawDetails()
    {
        const Project* pProject = getEditor().getProject();
        CORE_ASSERT(pProject != nullptr);
        if (ImGui::CollapsingHeader("What it is", ImGuiTreeNodeFlags_DefaultOpen))
        {
            drawDetail("Name", "project.name", pProject->name, "What it's called when it's given to players, and here");
            drawDetail("Version", "project.version", pProject->version, "In the names of packages, and what Windows and Android say about it");
            drawDetail("Made by", "project.maker", pProject->maker, "You or your studio. A game that gives this to its GameConfig keeps its players' saves under it, so don't change it once there are any.");
        }
    }

    void SettingsWindow::drawDetail(const char* pLabel, const char* pKey, const std::string& now, const char* pHelp)
    {
        CORE_ASSERT(pLabel != nullptr);
        CORE_ASSERT(pKey != nullptr);
        const Property property = { .name = pKey, .read = [&now]() { return core::Data(now); } };
        ImGui::PushID(pKey);
        drawLabel(pLabel, pHelp);
        change(pKey, mValues.draw(property, getEditor().getScene().getWorld()));
        ImGui::PopID();
    }

    void SettingsWindow::drawFiles()
    {
        const std::vector<std::string>& files = getEditor().getSettings().getFiles();
        ImGui::Spacing();
        if (files.empty())
        {
            ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
            ImGui::TextWrapped("This project has no settings file. The README says how a game gets one.");
            ImGui::PopStyleColor();
            mFile.clear();
            return;
        }
        if (std::find(files.begin(), files.end(), mFile) == files.end())
        {
            mFile = files.front();
        }
        const float button = ImGui::GetFrameHeight();
        const float room = ImGui::GetContentRegionAvail().x - button - ImGui::GetStyle().ItemSpacing.x;
        ImGui::SetNextItemWidth(files.size() > 1 ? room * LABELS : 0.0f);
        if (files.size() > 1 && ImGui::BeginCombo("##file", mFile.c_str()))
        {
            for (const std::string& file : files)
            {
                mFile = ImGui::Selectable(file.c_str(), file == mFile) ? file : mFile;
            }
            ImGui::EndCombo();
        }
        if (files.size() > 1)
        {
            ImGui::SameLine();
        }
        ImGui::SetNextItemWidth(-button - ImGui::GetStyle().ItemSpacing.x);
        ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search", &mSearch);
        ImGui::SameLine();
        if (ImGui::Button(ICON_FA_FILE_PEN, { button, 0.0f }))
        {
            getEditor().openText("config/" + mFile);
        }
        ImGui::SetItemTooltip("Open config/%s", mFile.c_str());
        CORE_ASSERT(!mFile.empty());
    }

    void SettingsWindow::drawValues()
    {
        std::vector<ProjectSettings::Value> values = getEditor().getSettings().getValues(mFile);
        std::erase_if(values, [this](const ProjectSettings::Value& value) { return !hasText(value.key, mSearch) && !hasText(nameSetting(value.key), mSearch) && !hasText(value.help, mSearch); });
        std::size_t from = 0;
        // Bounded: by how many there are
        while (from < values.size())
        {
            const std::string section = getSection(values[from].key);
            const auto isOther = [&section](const ProjectSettings::Value& value) { return getSection(value.key) != section; };
            const std::size_t to = (std::size_t)(std::find_if(values.begin() + (std::ptrdiff_t)from, values.end(), isOther) - values.begin());
            const std::string title = (section.empty() ? "General" : section == "vr" ? "VR" : nameSetting(section)) + "###" + std::to_string(from) + section;
            if (ImGui::CollapsingHeader(title.c_str(), ImGuiTreeNodeFlags_DefaultOpen))
            {
                drawSection(values, from, to);
            }
            CORE_ASSERT(to > from);
            from = to;
        }
        if (values.empty() && !mSearch.empty())
        {
            ImGui::TextDisabled("Nothing has that in it");
        }
        CORE_ASSERT(from == values.size());
    }

    void SettingsWindow::drawSection(const std::vector<ProjectSettings::Value>& values, std::size_t from, std::size_t to)
    {
        CORE_ASSERT(from < to);
        CORE_ASSERT(to <= values.size());
        std::string group;
        bool isOpen = true;
        for (std::size_t i = from; i < to; i++)
        {
            const std::string its = getGroup(values[i].key);
            if (its != group)
            {
                if (!group.empty() && isOpen)
                {
                    ImGui::TreePop();
                }
                if (!mSearch.empty())
                {
                    ImGui::SetNextItemOpen(true);
                }
                group = its;
                isOpen = its.empty() || ImGui::TreeNodeEx(its.c_str(), ImGuiTreeNodeFlags_SpanAvailWidth, "%s", nameSetting(its).c_str());
            }
            if (isOpen)
            {
                drawValue(values[i]);
            }
        }
        if (!group.empty() && isOpen)
        {
            ImGui::TreePop();
        }
    }

    void SettingsWindow::drawValue(const ProjectSettings::Value& value)
    {
        CORE_ASSERT(!value.key.empty());
        const std::string name = value.key.substr(value.key.rfind('.') + 1); // All of it without a dot
        const bool isChanging = mChanged == value.key;
        const Property property = { .name = value.key, .kind = value.kind, .hints = value.hints, .read = [this, &value, isChanging]() { return isChanging ? mPending : value.value; } };
        ImGui::PushID(value.key.c_str());
        drawLabel(nameSetting(name), value.key + (value.help.empty() ? "" : "\n\n" + value.help) + (value.isControl && value.canGo ? "\n\nRight click to take it out" : value.canGo ? "\n\nRight click to put it back to its default" : ""));
        if (value.canGo && ImGui::BeginPopupContextItem("##menu"))
        {
            if (ImGui::MenuItem(value.isControl ? "Take it out" : "Back to its default"))
            {
                core::Data given = core::Data::makeGroup();
                given.set("name", value.key);
                getEditor().use("settings remove", given);
            }
            ImGui::EndPopup();
        }
        change(value.key, mValues.draw(property, getEditor().getScene().getWorld()));
        ImGui::PopID();
        CORE_ASSERT(property.read != nullptr);
    }

    void SettingsWindow::drawAdding()
    {
        constexpr const char* POPUP = "##settings";
        const std::vector<ProjectSettings::Value> missing = getEditor().getSettings().getMissing(mFile);
        if (missing.empty())
        {
            return;
        }
        const float width = std::min(220.0f, ImGui::GetContentRegionAvail().x);
        ImGui::Spacing();
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (ImGui::GetContentRegionAvail().x - width) / 2.0f);
        if (ImGui::Button("Add Setting", { width, 0.0f }))
        {
            mSearchToAdd.clear();
            ImGui::OpenPopup(POPUP);
        }
        if (!ImGui::BeginPopup(POPUP))
        {
            return;
        }
        if (ImGui::IsWindowAppearing())
        {
            ImGui::SetKeyboardFocusHere();
        }
        ImGui::SetNextItemWidth(width * 1.5f);
        ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search, or name a new control", &mSearchToAdd);
        for (const ProjectSettings::Value& value : missing)
        {
            const bool isWanted = hasText(value.key, mSearchToAdd) || hasText(value.help, mSearchToAdd);
            if (isWanted && ImGui::Selectable(value.key.c_str()))
            {
                core::Data given = core::Data::makeGroup();
                given.set("name", value.key);
                given.set("value", value.value.getKind() == core::Data::Kind::TEXT ? value.value.getText() : value.value.write(false));
                getEditor().use("settings set", given);
            }
            if (isWanted)
            {
                ImGui::SetItemTooltip("%s", value.help.c_str());
            }
        }
        const std::string control = "Add a control called \"" + mSearchToAdd + "\"";
        if (!mSearchToAdd.empty() && mFile == getEditor().getSettings().getFiles().front() && ImGui::Selectable(control.c_str()))
        {
            core::Data given = core::Data::makeGroup();
            given.set("name", mSearchToAdd);
            getEditor().use("settings addControl", given);
        }
        ImGui::EndPopup();
        CORE_ASSERT(width > 0.0f);
    }
}
