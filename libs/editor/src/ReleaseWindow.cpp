#include "ReleaseWindow.h"

#include <filesystem>

#include <IconsFontAwesome6.h>
#include <imgui.h>

#include <core/Assert.h>
#include <engine/HostWindow.h>

#include "Look.h"
#include "editor/Editor.h"

namespace editor
{
    ReleaseWindow::ReleaseWindow() : Window("Build for Players", "Build for Players", "Makes the game into one file to give to players."), mPlatform(ReleaseMaker::getPlatforms().front().name)
    {
        CORE_ASSERT(!mPlatform.empty());
    }

    void ReleaseWindow::onSave(core::Data& data) const
    {
        data.set("platform", mPlatform);
    }

    void ReleaseWindow::onLoad(const core::Data& data)
    {
        const std::string platform = data.get("platform").getText();
        mPlatform = ReleaseMaker::find(platform) != nullptr ? platform : mPlatform;
        CORE_ASSERT(ReleaseMaker::find(mPlatform) != nullptr);
    }

    void ReleaseWindow::onDraw()
    {
        const Project* pProject = getEditor().getProject();
        if (pProject == nullptr)
        {
            ImGui::TextDisabled("No project is open");
            return;
        }
        ImGui::AlignTextToFramePadding();
        ImGui::Text("%s %s", pProject->name.c_str(), pProject->version.c_str());
        ImGui::SameLine();
        if (ImGui::SmallButton("Change"))
        {
            getEditor().show(*getEditor().find("Project Settings"));
        }
        ImGui::Separator();
        drawPlatforms();
        drawButtons();
        drawOutcome();
        CORE_ASSERT(ReleaseMaker::find(mPlatform) != nullptr);
    }

    void ReleaseWindow::drawPlatforms()
    {
        ImGui::BeginDisabled(getEditor().getReleaseMaker().isBusy());
        for (const ReleaseMaker::Platform& platform : ReleaseMaker::getPlatforms())
        {
            const std::string label(platform.label);
            CORE_ASSERT(!label.empty());
            if (ImGui::RadioButton(label.c_str(), mPlatform == platform.name))
            {
                mPlatform = platform.name;
            }
            ImGui::SetItemTooltip("%s", std::string(platform.help).c_str());
        }
        ImGui::EndDisabled();
        const ReleaseMaker::Platform* pChosen = ReleaseMaker::find(mPlatform);
        if (CORE_ASSERT(pChosen != nullptr) && !ReleaseMaker::isReady(getEditor().getWorkplace(), *pChosen))
        {
            ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
            ImGui::TextWrapped("The first for this takes several minutes, as the whole engine is built for it. After that it's quick.");
            ImGui::PopStyleColor();
        }
    }

    void ReleaseWindow::drawButtons()
    {
        const ReleaseMaker& maker = getEditor().getReleaseMaker();
        ImGui::Spacing();
        if (!maker.isBusy())
        {
            if (ImGui::Button(ICON_FA_BOX "  Make It"))
            {
                core::Data given = core::Data::makeGroup();
                given.set("platform", mPlatform);
                getEditor().use("release make", given);
            }
            return;
        }
        CORE_ASSERT(maker.getPlatform() != nullptr);
        if (ImGui::Button("Stop"))
        {
            getEditor().use("release stop");
        }
        const std::string progress = maker.getProgress();
        ImGui::SameLine();
        ImGui::AlignTextToFramePadding();
        ImGui::Text("%s  %s", std::string(maker.getPlatform()->label).c_str(), progress.empty() ? "is getting ready" : progress.c_str());
        CORE_ASSERT(!mPlatform.empty());
    }

    void ReleaseWindow::drawOutcome()
    {
        const ReleaseMaker& maker = getEditor().getReleaseMaker();
        if (maker.isBusy() || maker.getPlatform() == nullptr)
        {
            return;
        }
        ImGui::Spacing();
        for (const std::string& mistake : maker.getMistakes())
        {
            ImGui::PushStyleColor(ImGuiCol_Text, FAILURE_COLOR);
            ImGui::TextWrapped("%s", mistake.c_str());
            ImGui::PopStyleColor();
        }
        if (maker.getMade().empty())
        {
            return;
        }
        const std::filesystem::path made(maker.getMade());
        CORE_ASSERT(made.has_filename());
        ImGui::TextWrapped("Made %s", made.filename().string().c_str());
        if (ImGui::Button(ICON_FA_FOLDER_OPEN "  Show in Folder"))
        {
            getEditor().use("release show");
        }
        CORE_ASSERT(made.has_parent_path());
    }
}
