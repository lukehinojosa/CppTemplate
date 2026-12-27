#include "PackageWindow.h"

#include <filesystem>

#include <IconsFontAwesome6.h>
#include <imgui.h>

#include <core/Assert.h>
#include <engine/HostWindow.h>

#include "Look.h"
#include "editor/Editor.h"

namespace editor
{
    PackageWindow::PackageWindow() : Window("Package", "Package", "Makes the game into one file to give to players."), mPlatform(Packager::getPlatforms().front().name)
    {
        CORE_ASSERT(!mPlatform.empty());
    }

    void PackageWindow::onSave(core::Data& data) const
    {
        data.set("platform", mPlatform);
    }

    void PackageWindow::onLoad(const core::Data& data)
    {
        const std::string platform = data.get("platform").getText();
        mPlatform = Packager::find(platform) != nullptr ? platform : mPlatform;
        CORE_ASSERT(Packager::find(mPlatform) != nullptr);
    }

    void PackageWindow::onDraw()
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
        CORE_ASSERT(Packager::find(mPlatform) != nullptr);
    }

    void PackageWindow::drawPlatforms()
    {
        ImGui::BeginDisabled(getEditor().getPackager().isBusy());
        for (const Packager::Platform& platform : Packager::getPlatforms())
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
        const Packager::Platform* pChosen = Packager::find(mPlatform);
        if (CORE_ASSERT(pChosen != nullptr) && !Packager::isReady(getEditor().getWorkplace(), *pChosen))
        {
            ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
            ImGui::TextWrapped("The first for this takes several minutes, as the whole engine is built for it. After that it's quick.");
            ImGui::PopStyleColor();
        }
    }

    void PackageWindow::drawButtons()
    {
        const Packager& packager = getEditor().getPackager();
        ImGui::Spacing();
        if (!packager.isBusy())
        {
            if (ImGui::Button(ICON_FA_BOX "  Make Package"))
            {
                core::Data given = core::Data::makeGroup();
                given.set("platform", mPlatform);
                getEditor().use("package make", given);
            }
            return;
        }
        CORE_ASSERT(packager.getPlatform() != nullptr);
        if (ImGui::Button("Stop"))
        {
            getEditor().use("package stop");
        }
        const std::string progress = packager.getProgress();
        ImGui::SameLine();
        ImGui::AlignTextToFramePadding();
        ImGui::Text("%s  %s", std::string(packager.getPlatform()->label).c_str(), progress.empty() ? "is getting ready" : progress.c_str());
        CORE_ASSERT(!mPlatform.empty());
    }

    void PackageWindow::drawOutcome()
    {
        const Packager& packager = getEditor().getPackager();
        if (packager.isBusy() || packager.getPlatform() == nullptr)
        {
            return;
        }
        ImGui::Spacing();
        for (const std::string& mistake : packager.getMistakes())
        {
            ImGui::PushStyleColor(ImGuiCol_Text, FAILURE_COLOR);
            ImGui::TextWrapped("%s", mistake.c_str());
            ImGui::PopStyleColor();
        }
        if (packager.getMade().empty())
        {
            return;
        }
        const std::filesystem::path made(packager.getMade());
        CORE_ASSERT(made.has_filename());
        ImGui::TextWrapped("Made %s", made.filename().string().c_str());
        if (ImGui::Button(ICON_FA_FOLDER_OPEN "  Show in Folder"))
        {
            getEditor().use("package show");
        }
        CORE_ASSERT(made.has_parent_path());
    }
}
