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

    void Editor::askName(const std::string& title, const std::string& command)
    {
        CORE_ASSERT(!title.empty());
        CORE_ASSERT(mCommands.find(command) != nullptr);
        mNaming = { .title = title, .command = command, .name = {}, .isNew = true };
    }

    bool Editor::losesChanges(const Command& command, const core::Data& given) const
    {
        return command.losesChanges && mScene.isOpen() && !mScene.isSaved() && !given.get("discard").getFlag();
    }

    void Editor::drawQuestions()
    {
        drawNaming();
        drawUnsaved();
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
            mNaming.given.set("name", mNaming.name);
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
        ImGui::Text("%s has changes that aren't saved.", mScene.getName().c_str());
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
        if (isGivenUp || (isSaved && mScene.isSaved()))
        {
            CORE_ASSERT(!mUnsaved.command.empty());
            mUnsaved.given.set("discard", true);
            use(mUnsaved.command, mUnsaved.given);
        }
        CORE_ASSERT(!mUnsaved.isNew);
    }
}
