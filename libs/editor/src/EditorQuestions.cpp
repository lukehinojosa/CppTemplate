#include <algorithm>
#include <utility>

#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>

#include "editor/Editor.h"

// What the editor asks before it goes on: what to call something, and whether to save
namespace editor
{
    namespace
    {
        // In the middle. End it with EndPopup() if it's true.
        bool beginQuestion(const std::string& title, bool& isNew)
        {
            CORE_ASSERT(!title.empty() || !isNew);
            if (title.empty())
            {
                return false;
            }
            if (std::exchange(isNew, false))
            {
                ImGui::OpenPopup(title.c_str());
            }
            ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, { 0.5f, 0.5f });
            return ImGui::BeginPopupModal(title.c_str(), nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings);
        }
    }

    void Editor::askName(const std::string& title, const std::string& command, const std::string& start)
    {
        CORE_ASSERT(!title.empty());
        CORE_ASSERT(mCommands.find(command) != nullptr);
        mNaming = { .title = title, .command = command, .name = {}, .isNew = true, .start = start };
    }

    void Editor::drawQuestions()
    {
        drawNaming();
        drawUnsaved();
        drawDoubt();
    }

    void Editor::askFirst(const std::string& title, const std::string& text, const std::string& button, std::vector<Planned> orders)
    {
        CORE_ASSERT(!title.empty() && !button.empty());
        CORE_ASSERT(!orders.empty());
        mDoubt = { title, text, button, std::move(orders), true };
    }

    void Editor::askToDelete(const std::vector<std::string>& paths)
    {
        constexpr std::size_t MOST_SHOWN = 8;
        if (paths.empty())
        {
            return;
        }
        const std::vector<ProjectFiles::Use> uses = mFiles.findUses(paths, describeOpen());
        std::string text = (paths.size() == 1 ? paths.front() : std::to_string(paths.size()) + " files") + (paths.size() == 1 ? " goes to .editor/trash." : " go to .editor/trash.");
        for (std::size_t i = 0; i < std::min(uses.size(), MOST_SHOWN); i++)
        {
            text += (i == 0 ? "\n\nStill used by:\n" : "\n") + uses[i].path + ", line " + std::to_string(uses[i].line);
        }
        text += uses.size() > MOST_SHOWN ? "\nand " + std::to_string(uses.size() - MOST_SHOWN) + " more" : "";
        std::vector<Planned> orders;
        for (const std::string& path : paths)
        {
            Planned order = { "asset delete", core::Data::makeGroup() };
            order.given.set("path", path);
            order.given.set("anyway", true);
            orders.push_back(std::move(order));
        }
        askFirst("Delete", text, uses.empty() ? "Delete" : "Delete anyway", std::move(orders));
        CORE_ASSERT(mDoubt.isNew);
    }

    void Editor::drawDoubt()
    {
        if (!beginQuestion(mDoubt.title, mDoubt.isNew))
        {
            return;
        }
        ImGui::TextUnformatted(mDoubt.text.c_str());
        ImGui::Spacing();
        const bool isSure = ImGui::Button(mDoubt.button.c_str()) || ImGui::IsKeyPressed(ImGuiKey_Enter, false);
        ImGui::SameLine();
        const bool isLeft = ImGui::Button("Cancel") || ImGui::IsKeyPressed(ImGuiKey_Escape);
        if (isSure || isLeft)
        {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
        if (!isSure)
        {
            return;
        }
        const std::vector<Planned> orders = std::exchange(mDoubt.orders, {});
        CORE_ASSERT(!orders.empty());
        for (const Planned& order : orders)
        {
            CORE_ASSERT(mCommands.find(order.command) != nullptr);
            use(order.command, order.given);
        }
    }

    void Editor::drawNaming()
    {
        if (!beginQuestion(mNaming.title, mNaming.isNew))
        {
            return;
        }
        if (ImGui::IsWindowAppearing())
        {
            ImGui::SetKeyboardFocusHere();
        }
        ImGui::SetNextItemWidth(260.0f);
        const bool isEntered = ImGui::InputTextWithHint("##name", "Its name", &mNaming.name, ImGuiInputTextFlags_EnterReturnsTrue);
        if (mNaming.command == "scene new")
        {
            bool isFlat = mNaming.given.get("flat").getFlag();
            if (ImGui::Checkbox("For a 2D game", &isFlat))
            {
                mNaming.given.set("flat", isFlat);
            }
            ImGui::SetItemTooltip("It starts with a floor, seen straight from the front. The same scene can still have things with depth.");
        }
        const bool isFine = Layouts::isNameFine(mNaming.name);
        ImGui::BeginDisabled(!isFine);
        const bool isSaved = ImGui::Button("Save") || (isEntered && isFine);
        ImGui::EndDisabled();
        ImGui::SameLine();
        const bool isLeft = ImGui::Button("Cancel") || ImGui::IsKeyPressed(ImGuiKey_Escape);
        if (isSaved || isLeft)
        {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
        if (isSaved)
        {
            CORE_ASSERT(isFine);
            mNaming.given.set("name", mNaming.start + mNaming.name);
            use(mNaming.command, mNaming.given);
        }
        CORE_ASSERT(!mNaming.command.empty());
    }

    void Editor::drawUnsaved()
    {
        if (!beginQuestion(mUnsaved.title, mUnsaved.isNew))
        {
            return;
        }
        const Command* pCommand = mCommands.find(mUnsaved.command);
        const std::string lost = pCommand != nullptr ? findLosses(*pCommand, mUnsaved.given) : std::string();
        ImGui::Text("%s.", lost.c_str());
        ImGui::Spacing();
        const bool isSaved = ImGui::Button("Save");
        ImGui::SetItemDefaultFocus();
        ImGui::SameLine();
        const bool isGivenUp = ImGui::Button("Don't save");
        ImGui::SameLine();
        const bool isLeft = ImGui::Button("Cancel") || ImGui::IsKeyPressed(ImGuiKey_Escape);
        if (isSaved || isGivenUp || isLeft)
        {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
        if (isSaved)
        {
            use("scene save");
        }
        if (isGivenUp || (isSaved && isAllSaved()))
        {
            CORE_ASSERT(!mUnsaved.command.empty());
            mUnsaved.given.set("discard", true);
            use(mUnsaved.command, mUnsaved.given);
        }
        CORE_ASSERT(!mUnsaved.isNew);
    }
}
