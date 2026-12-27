#include "StartWindow.h"

#include <algorithm>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>

#include <core/Assert.h>

#include "Look.h"

namespace editor
{
    namespace
    {
        constexpr std::size_t MOST_WAITING = 4; // Before the rest is only counted
        constexpr float LARGE = 1.45f; // How much larger a heading is
        constexpr float SECONDS_POINTED = 1.6f;
        constexpr ImVec4 MAIN = { 0.20f, 0.42f, 0.74f, 1.0f }; // The button to press first
        constexpr ImVec4 MAIN_POINTED = { 0.25f, 0.50f, 0.86f, 1.0f };

        void drawLarge(const char* pText)
        {
            CORE_ASSERT(pText != nullptr);
            ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * LARGE);
            ImGui::TextUnformatted(pText);
            ImGui::PopFont();
        }

        void drawFaint(const std::string& text)
        {
            CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
            ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
            ImGui::TextWrapped("%s", text.c_str());
            ImGui::PopStyleColor();
        }

        // A large button with something under its name
        [[nodiscard]] bool drawChoice(const RoleLabel& role)
        {
            const float line = ImGui::GetTextLineHeight();
            const ImVec2 from = ImGui::GetCursorScreenPos();
            const ImVec2 size = { std::max(1.0f, ImGui::GetContentRegionAvail().x), line * 3.6f };
            const ImVec2 to = { from.x + size.x, from.y + size.y };
            CORE_ASSERT(role.pHelp != nullptr);
            const bool isPressed = ImGui::InvisibleButton(role.pLabel, size);
            ImDrawList& list = *ImGui::GetWindowDrawList();
            list.AddRectFilled(from, to, ImGui::GetColorU32(ImGui::IsItemHovered() ? ImGuiCol_ButtonHovered : ImGuiCol_Button), 5.0f);
            list.AddText(nullptr, ImGui::GetFontSize() * 1.2f, { from.x + line, from.y + line * 0.6f }, ImGui::GetColorU32(ImGuiCol_Text), role.pLabel);
            list.PushClipRect(from, to, true);
            list.AddText({ from.x + line, from.y + line * 2.0f }, ImGui::GetColorU32(ImGuiCol_Text, 0.7f), role.pHelp);
            list.PopClipRect();
            return isPressed;
        }
    }

    StartWindow::StartWindow() : Window("Start", "Start", "Where to begin: what waits for you, and how things are done.")
    {
        mBeside = "Scene";
    }

    void StartWindow::onSave(core::Data& data) const
    {
        CORE_ASSERT(data.isGroup());
        data.set("task", mTask);
    }

    void StartWindow::onLoad(const core::Data& data)
    {
        const std::string task = data.get("task").getText();
        mTask = findTask(task) != nullptr ? task : std::string();
        CORE_ASSERT(mLater.empty());
    }

    void StartWindow::openTask(const std::string& name)
    {
        CORE_ASSERT(findTask(name) != nullptr);
        mTask = name;
        mIsSought = true;
    }

    void StartWindow::useLater(const std::string& command, const std::vector<std::pair<std::string, std::string>>& values)
    {
        core::Data given = core::Data::makeGroup();
        std::for_each(values.begin(), values.end(), [&given](const std::pair<std::string, std::string>& value) { given.set(value.first, value.second); });
        CORE_ASSERT(!command.empty());
        mLater.emplace_back([this, command, given]() { getEditor().use(command, given); });
    }

    void StartWindow::onDraw()
    {
        const std::optional<Role> role = getEditor().getWorkspace();
        CORE_ASSERT(mLater.empty());
        if (!role.has_value())
        {
            drawQuestion();
        }
        else
        {
            drawLarge(getLabel(*role).pLabel);
            drawFaint(getLabel(*role).pHelp);
            ImGui::Spacing();
            drawWaiting(*role);
            drawTasks(*role);
            drawWindows();
        }
        for (const std::function<void()>& act : std::exchange(mLater, {}))
        {
            act();
        }
        CORE_ASSERT(mLater.empty());
    }

    void StartWindow::drawQuestion()
    {
        drawLarge("What do you do here?");
        drawFaint("The windows are set out for it. You can go to another whenever you like, at the top right, and each stays as you leave it.");
        ImGui::Spacing();
        CORE_ASSERT(!getEditor().getWorkspace().has_value());
        for (const RoleLabel& role : getRoles())
        {
            if (drawChoice(role))
            {
                useLater("workspace open", { { "name", std::string(role.name) } });
            }
        }
        CORE_ASSERT(!getRoles().empty());
    }

    void StartWindow::drawWaiting(Role role)
    {
        const Library& library = getEditor().getLibrary();
        if (getEditor().getProject() == nullptr)
        {
            return;
        }
        if (mWaitingVersion != library.getVersion() || mWaitingFor != role)
        {
            mWaiting = getEditor().listWaiting(role);
            mWaitingVersion = library.getVersion();
            mWaitingFor = role;
        }
        ImGui::SeparatorText("Waiting for you");
        if (mWaiting.empty())
        {
            drawFaint("Nothing right now.");
        }
        for (std::size_t i = 0; i < std::min(mWaiting.size(), MOST_WAITING); i++)
        {
            const Editor::Waiting& waiting = mWaiting[i];
            ImGui::PushID((int)i);
            const bool isPressed = ImGui::Selectable("##waiting");
            ImGui::SetItemTooltip("%s\n%s", waiting.what.c_str(), waiting.path.empty() ? "Click to see it in the Library" : "Click for its card");
            ImGui::SameLine(0.0f, 0.0f);
            ImGui::TextColored(WARNING_COLOR, "%s", waiting.isAsked ? ICON_FA_COMMENT : ICON_FA_CIRCLE_EXCLAMATION);
            ImGui::SameLine(ImGui::GetFontSize() * 1.6f + ImGui::GetStyle().WindowPadding.x);
            ImGui::TextUnformatted(waiting.name.c_str());
            ImGui::SameLine();
            ImGui::TextDisabled("%s", waiting.what.substr(0, waiting.what.find('\n')).c_str());
            ImGui::PopID();
            if (isPressed)
            {
                waiting.path.empty() ? useLater("library show", { { "needs", std::string(getLabel(role).name) } }) : useLater("thing open", { { "name", waiting.path } });
            }
        }
        if (mWaiting.size() > MOST_WAITING && ImGui::SmallButton(("Show All " + std::to_string(mWaiting.size())).c_str()))
        {
            useLater("library show", { { "needs", std::string(getLabel(role).name) } });
        }
        CORE_ASSERT(mWaitingFor == role);
    }

    void StartWindow::drawTasks(Role role)
    {
        const bool isNew = std::exchange(mShownFor, role) != role;
        const Task* pOpen = findTask(mTask);
        if (isNew && !mIsSought && pOpen != nullptr && pOpen->role.has_value() && pOpen->role != role)
        {
            mTask.clear(); // It belongs to the workspace that was left
            pOpen = nullptr;
        }
        const bool isOthers = pOpen != nullptr && pOpen->role.has_value() && pOpen->role != role;
        ImGui::Spacing();
        ImGui::SeparatorText("What would you like to do?");
        if (isOthers) // It was looked for, so it's here as well
        {
            drawTask(*pOpen);
        }
        for (const Task& task : getTasks())
        {
            if (!task.role.has_value() || task.role == role)
            {
                drawTask(task);
            }
        }
        CORE_ASSERT(!getTasks().empty());
        CORE_ASSERT(!isOthers || pOpen != nullptr);
    }

    void StartWindow::drawTask(const Task& task)
    {
        const std::string name(task.name);
        const bool wasOpen = mTask == name;
        CORE_ASSERT(task.pTitle != nullptr);
        ImGui::PushID(name.c_str());
        ImGui::SetNextItemOpen(wasOpen);
        const bool isOpen = ImGui::TreeNodeEx("##task", ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_FramePadding, "%s", task.pTitle);
        if (ImGui::IsItemToggledOpen())
        {
            mTask = wasOpen ? std::string() : name;
        }
        if (wasOpen && std::exchange(mIsSought, false))
        {
            ImGui::SetScrollHereY(0.2f);
        }
        if (isOpen)
        {
            for (std::size_t i = 0; i < task.steps.size() && task.steps[i] != nullptr; i++)
            {
                ImGui::TextDisabled("%d", (int)i + 1);
                ImGui::SameLine();
                ImGui::TextWrapped("%s", task.steps[i]);
            }
            drawButton(task);
            ImGui::Spacing();
            ImGui::TreePop();
        }
        ImGui::PopID();
        CORE_ASSERT(mTask.empty() || findTask(mTask) != nullptr);
    }

    void StartWindow::drawButton(const Task& task)
    {
        const Task::Button& button = task.button;
        CORE_ASSERT((button.pLabel == nullptr) == (button.pCommand == nullptr));
        CORE_ASSERT((button.pValue == nullptr) == (button.pTo == nullptr));
        if (button.pLabel == nullptr)
        {
            return;
        }
        const Command* pCommand = getEditor().getCommands().find(button.pCommand);
        ImGui::PushStyleColor(ImGuiCol_Button, MAIN);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, MAIN_POINTED);
        ImGui::BeginDisabled(!CORE_ASSERT(pCommand != nullptr) || !Commands::canRun(*pCommand));
        const bool isPressed = ImGui::Button(button.pLabel);
        ImGui::EndDisabled();
        ImGui::PopStyleColor(2);
        if (!isPressed)
        {
            return;
        }
        if (button.isNamed)
        {
            core::Data given = core::Data::makeGroup();
            button.pValue != nullptr ? given.set(button.pValue, core::Data(std::string(button.pTo) == "yes")) : void();
            mLater.emplace_back([this, title = std::string(task.pTitle), command = std::string(button.pCommand), given]() { getEditor().askName(title, command, {}, given); });
        }
        else
        {
            button.pValue != nullptr ? useLater(button.pCommand, { { button.pValue, button.pTo } }) : useLater(button.pCommand);
        }
        if (task.pWindow != nullptr)
        {
            mLater.emplace_back([this, title = std::string(task.pWindow)]() { getEditor().pointOut(title, SECONDS_POINTED); });
        }
    }

    void StartWindow::drawWindows()
    {
        ImGui::Spacing();
        ImGui::SeparatorText("What the windows are for");
        for (const std::unique_ptr<Window>& pWindow : getEditor().getWindows())
        {
            if (pWindow.get() == this || !pWindow->isOpen() || pWindow->getHelp().empty())
            {
                continue;
            }
            CORE_ASSERT(!pWindow->getTitle().empty());
            ImGui::PushID(pWindow->getTitle().c_str());
            ImGui::BeginGroup();
            const bool isPressed = ImGui::Selectable(pWindow->getTitle().c_str());
            drawFaint(pWindow->getHelp());
            ImGui::EndGroup();
            if (ImGui::IsItemHovered())
            {
                getEditor().pointOut(pWindow->getTitle());
            }
            if (isPressed)
            {
                useLater("window open", { { "title", pWindow->getTitle() } });
            }
            ImGui::PopID();
        }
        ImGui::Spacing();
        ImGui::SeparatorText("Can't find something?");
        drawFaint("Press Ctrl+K and type it as you'd say it. What other programs call it often works too.");
        CORE_ASSERT(!getEditor().getWindows().empty());
    }
}
