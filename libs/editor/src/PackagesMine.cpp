#include <algorithm>

#include <IconsFontAwesome6.h>
#include <imgui.h>

#include <core/Assert.h>

#include "Look.h"
#include "PackagesWindow.h"
#include "editor/Editor.h"

// The packages that are in the project, in the Packages window
namespace editor
{
    void PackagesWindow::drawMine()
    {
        const Packages& packages = getEditor().getPackages();
        const std::vector<AddedPackage>& all = packages.getAdded().getAll();
        const bool hasNewer = std::any_of(mMine.begin(), mMine.end(), [](const std::pair<const std::string, Mine>& mine) { return mine.second.newer.has_value(); });
        if (all.empty())
        {
            drawWords("No packages yet. Those that you add are here, to update them or take them out again.", ImGui::GetColorU32(ImGuiCol_TextDisabled));
            return;
        }
        ImGui::BeginDisabled(packages.isBusy() || packages.getShelf().isBusy());
        ImGui::Button("Look for Updates") ? useLater("package refresh") : void();
        if (hasNewer)
        {
            ImGui::SameLine();
            ImGui::Button("Update All") ? useLater("package update", {}, true) : void();
        }
        ImGui::EndDisabled();
        if (packages.getShelf().isBusy())
        {
            ImGui::SameLine();
            ImGui::TextDisabled("Asking...");
        }
        ImGui::BeginChild("##mine");
        std::for_each(all.begin(), all.end(), [this](const AddedPackage& added) { drawRow(added); });
        ImGui::EndChild();
        CORE_ASSERT(!all.empty());
    }

    void PackagesWindow::drawRow(const AddedPackage& added)
    {
        constexpr float PICTURE = 56.0f;
        const std::string id = added.info.id;
        const std::string folder = getEditor().getFiles().getFolder() + "/" + AddedPackages::getFolder(id) + "/";
        const Mine mine = mMine.contains(id) ? mMine[id] : Mine();
        CORE_ASSERT(!id.empty());
        ImGui::PushID(id.c_str());
        ImGui::Separator();
        const ImVec2 from = ImGui::GetCursorScreenPos();
        drawPicture(added.info.picture.empty() ? std::string() : folder + added.info.picture, added.info.name, from, { PICTURE, PICTURE });
        ImGui::Dummy({ PICTURE, PICTURE });
        ImGui::SameLine();
        ImGui::BeginGroup();
        ImGui::TextUnformatted(added.info.name.c_str());
        ImGui::SameLine();
        ImGui::TextDisabled("%s%s", added.info.version.c_str(), added.info.maker.empty() ? "" : (" by " + added.info.maker).c_str());
        added.info.about.empty() ? void() : ImGui::SetItemTooltip("%s", added.info.about.c_str());
        const std::string license = added.info.license.empty() ? "no licence known" : added.info.license;
        drawWords(added.contents.describe() + "  -  " + license + (added.isAskedFor ? "" : "  -  came along with another"), ImGui::GetColorU32(ImGuiCol_TextDisabled));
        mine.changed > 0 ? drawWords(std::to_string(mine.changed) + (mine.changed == 1 ? " file" : " files") + " changed here", ImGui::GetColorU32(PREFAB_COLOR)) : void();
        ImGui::BeginDisabled(getEditor().getPackages().isBusy());
        if (mine.newer.has_value())
        {
            ImGui::SmallButton(("Update to " + mine.newer->version).c_str()) ? useLater("package update", { { "what", id } }, true) : void();
            ImGui::SameLine();
        }
        if (ImGui::SmallButton("Show"))
        {
            const bool hasAssets = getEditor().getFiles().find(AddedPackages::getAssets(id)) != nullptr;
            hasAssets ? useLater("asset show", { { "path", AddedPackages::getAssets(id) } }) : useLater("package look", { { "name", id } });
        }
        ImGui::SetItemTooltip("Its files, in the Project window. Its things are in the Library as well.");
        ImGui::SameLine();
        if (ImGui::SmallButton("Remove"))
        {
            mLater.emplace_back([this, id]()
            {
                const AddedPackage* pAdded = getEditor().getPackages().getAdded().find(id);
                pAdded != nullptr ? askToRemove(*pAdded) : void();
            });
        }
        ImGui::EndDisabled();
        ImGui::EndGroup();
        ImGui::PopID();
        CORE_ASSERT(!folder.empty());
    }

    void PackagesWindow::askToRemove(const AddedPackage& added)
    {
        const AddedPackages& all = getEditor().getPackages().getAdded();
        std::string text = "Its files go to the trash folder.";
        for (const std::string& id : all.listLeftOver(added.info.id))
        {
            text += "\n" + all.find(id)->info.name + " goes too, as nothing else needs it.";
        }
        for (const AddedPackage* pOther : all.listNeeding(added.info.id))
        {
            text += "\n" + pOther->info.name + " needs it, and may not work without it.";
        }
        const std::vector<std::string> used = getEditor().findPackageUsers(added);
        std::for_each(used.begin(), used.end(), [&text](const std::string& path) { text += "\n" + path + " still uses it."; });
        core::Data given = core::Data::makeGroup();
        given.set("name", added.info.id);
        given.set("anyway", true);
        getEditor().askFirst("Remove " + added.info.name + "?", text, "Remove", { { "package remove", given } });
        CORE_ASSERT(!text.empty());
        CORE_ASSERT(given.has("name"));
    }
}
