#include <algorithm>
#include <filesystem>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>

#include "Look.h"
#include "PackagesWindow.h"
#include "ProjectWindow.h"
#include "Text.h"
#include "editor/Editor.h"

// Making a package out of what's in the project, in the Packages window
namespace editor
{
    namespace
    {
        std::string joinPaths(const std::vector<std::string>& paths)
        {
            std::string text;
            std::for_each(paths.begin(), paths.end(), [&text](const std::string& path) { text += (text.empty() ? "" : ", ") + path; });
            CORE_ASSERT(text.empty() == paths.empty());
            return text;
        }

        void drawField(const char* pLabel, const char* pHint, std::string& text)
        {
            constexpr float LABEL = 78.0f;
            CORE_ASSERT(pLabel != nullptr);
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(pLabel);
            ImGui::SameLine(LABEL);
            ImGui::SetNextItemWidth(-1.0f);
            ImGui::PushID(pLabel);
            ImGui::InputTextWithHint("##text", pHint, &text);
            ImGui::PopID();
        }
    }

    void PackagesWindow::startMaking(const std::vector<std::string>& paths)
    {
        mNextTab = Tab::MAKE;
        for (const std::string& path : paths)
        {
            CORE_ASSERT(!path.empty());
            std::find(mChosen.begin(), mChosen.end(), path) == mChosen.end() ? mChosen.push_back(path) : void();
        }
        mGatheredVersion = -1;
        CORE_ASSERT(mNextTab.has_value());
    }

    void PackagesWindow::gather()
    {
        const ProjectFiles& files = getEditor().getFiles();
        if (mGatheredVersion == files.getVersion())
        {
            return;
        }
        std::erase_if(mChosen, [&files](const std::string& path) { return files.find(path) == nullptr; });
        mGathered = mChosen.empty() ? PackageMaker::Gathered() : PackageMaker::gather(files, getEditor().getPackages().getAdded(), mChosen);
        mGatheredVersion = files.getVersion();
        CORE_ASSERT(mGathered.assets.size() + mGathered.code.size() + mGathered.needs.size() >= (std::size_t)!mChosen.empty());
    }

    void PackagesWindow::drawMaking()
    {
        gather();
        const float wide = ImGui::GetContentRegionAvail().x;
        const bool isWide = wide > 560.0f;
        const float half = isWide ? wide * 0.55f : 0.0f;
        ImGui::BeginChild("##choices", { half, isWide ? 0.0f : ImGui::GetContentRegionAvail().y * 0.5f });
        drawChoices();
        drawGathered();
        ImGui::EndChild();
        isWide ? ImGui::SameLine() : void();
        ImGui::BeginChild("##about", { 0.0f, 0.0f }, ImGuiChildFlags_Borders);
        drawAbout();
        drawInto();
        drawMade();
        ImGui::EndChild();
        CORE_ASSERT(mGatheredVersion == getEditor().getFiles().getVersion() || mGatheredVersion == -1);
    }

    void PackagesWindow::drawChoices()
    {
        const float picture = ImGui::GetTextLineHeight() * 1.6f;
        const std::vector<Thing>& things = getEditor().getLibrary().getThings();
        ProjectWindow& project = static_cast<ProjectWindow&>(*getEditor().find("Project"));
        ImGui::TextUnformatted("What goes in?");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search", &mChoiceSearch);
        ImGui::BeginChild("##things", { 0.0f, std::max(90.0f, ImGui::GetContentRegionAvail().y * 0.5f) }, ImGuiChildFlags_Borders);
        things.empty() ? ImGui::TextDisabled("There's nothing in the Library yet") : void();
        for (const Thing& thing : things)
        {
            if (thing.path.starts_with("assets/packages/") || !hasText(thing.name, mChoiceSearch))
            {
                continue;
            }
            const auto it = std::find(mChosen.begin(), mChosen.end(), thing.path);
            bool isOn = it != mChosen.end();
            ImGui::PushID(thing.path.c_str());
            if (ImGui::Checkbox("##on", &isOn))
            {
                isOn ? mChosen.push_back(thing.path) : (void)mChosen.erase(it);
                mGatheredVersion = -1;
            }
            ImGui::SameLine();
            const ImVec2 at = ImGui::GetCursorScreenPos();
            project.drawPicture(thing.path, { at.x, at.y, picture, picture });
            ImGui::Dummy({ picture, picture });
            ImGui::SameLine();
            ImGui::TextUnformatted(thing.name.c_str());
            ImGui::SetItemTooltip("%s", thing.path.c_str());
            ImGui::PopID();
        }
        for (const std::string& path : std::vector<std::string>(mChosen)) // Such as a scene, or a folder
        {
            const bool isListed = std::any_of(things.begin(), things.end(), [&path](const Thing& thing) { return thing.path == path; });
            bool isOn = true;
            if (!isListed && ImGui::Checkbox(path.c_str(), &isOn))
            {
                std::erase(mChosen, path);
                mGatheredVersion = -1;
            }
        }
        ImGui::EndChild();
        drawWords("Anything else, such as a scene, can be chosen in the Project window, with a right click.", ImGui::GetColorU32(ImGuiCol_TextDisabled));
        CORE_ASSERT(picture > 0.0f);
    }

    void PackagesWindow::drawGathered()
    {
        ImGui::BeginChild("##along");
        const auto drawPart = [](const PackageMaker::Part& part, ImU32 color)
        {
            drawWords(part.path, color);
            part.by.empty() ? void() : ImGui::SetItemTooltip("%s uses it", part.by.c_str());
        };
        const bool isAlone = mGathered.code.empty() && std::all_of(mGathered.assets.begin(), mGathered.assets.end(), [](const PackageMaker::Part& part) { return part.by.empty(); });
        mChosen.empty() ? drawWords("Whatever they use comes along by itself.", ImGui::GetColorU32(ImGuiCol_TextDisabled)) : isAlone ? void() : ImGui::TextUnformatted("Comes along, as they use it");
        for (const PackageMaker::Part& part : mGathered.assets)
        {
            part.by.empty() ? void() : drawPart(part, ImGui::GetColorU32(ImGuiCol_TextDisabled));
        }
        for (const PackageMaker::Part& part : mGathered.code)
        {
            drawPart(part, ImGui::GetColorU32(WARNING_COLOR));
        }
        for (const PackageNeed& need : mGathered.needs)
        {
            drawWords("Needs the package " + need.id + " " + need.version, ImGui::GetColorU32(PREFAB_COLOR));
        }
        mGathered.code.empty() ? void() : drawWords("Code comes along too, so whoever adds this is asked whether they trust you.", ImGui::GetColorU32(ImGuiCol_Text));
        for (const std::string& note : mGathered.notes)
        {
            drawWords(note, ImGui::GetColorU32(FAILURE_COLOR));
        }
        ImGui::EndChild();
        CORE_ASSERT(mGathered.assets.size() <= getEditor().getFiles().getAll().size());
    }

    void PackagesWindow::drawAbout()
    {
        drawField("Name", "Such as Oak Trees", mNew.name);
        drawField("Made by", "You, or your studio", mNew.maker);
        drawField("Version", "1.0", mNew.version);
        drawField("About", "What it is, in a few words", mNew.about);
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted("Licence");
        ImGui::SameLine(78.0f);
        ImGui::SetNextItemWidth(-1.0f);
        const char* pHelp = "";
        if (ImGui::BeginCombo("##license", mNew.license.c_str()))
        {
            for (const PackageLicense& license : getPackageLicenses())
            {
                mNew.license = ImGui::Selectable(license.pName, mNew.license == license.pName) ? license.pName : mNew.license;
                ImGui::SetItemTooltip("%s", license.pHelp);
            }
            ImGui::EndCombo();
        }
        for (const PackageLicense& license : getPackageLicenses())
        {
            pHelp = mNew.license == license.pName ? license.pHelp : pHelp;
        }
        drawWords(pHelp, ImGui::GetColorU32(ImGuiCol_TextDisabled));
        CORE_ASSERT(!mNew.license.empty());
    }

    void PackagesWindow::drawInto()
    {
        const std::vector<PackageSource>& sources = getEditor().getPackages().getShelf().getSources();
        const auto isFolder = [this](const PackageSource& source)
        {
            const core::Result<PackageAddress> address = PackageAddress::read(source.place, getEditor().getFiles().getFolder());
            return address.isOk() && address.getValue().kind == PackageAddress::Kind::FOLDER;
        };
        CORE_ASSERT(!sources.empty());
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted("Put it in");
        ImGui::SameLine(78.0f);
        ImGui::SetNextItemWidth(-1.0f);
        if (ImGui::BeginCombo("##into", mInto.empty() ? "A .zip to send" : mInto.c_str()))
        {
            mInto = ImGui::Selectable("A .zip to send", mInto.empty()) ? std::string() : mInto;
            for (const PackageSource& source : sources)
            {
                mInto = isFolder(source) && ImGui::Selectable(source.name.c_str(), mInto == source.name) ? source.name : mInto;
                ImGui::SetItemTooltip("%s", source.place.c_str());
            }
            ImGui::EndCombo();
        }
        const auto it = std::find_if(sources.begin(), sources.end(), [this](const PackageSource& source) { return source.name == mInto; });
        mInto = it == sources.end() ? std::string() : mInto;
        const std::string id = makePackageId(mNew.name);
        const bool isVersionFine = isVersion(mNew.version);
        const bool isMain = std::any_of(mGathered.notes.begin(), mGathered.notes.end(), [](const std::string& note) { return note.find("where the game starts") != std::string::npos; });
        ImGui::Spacing();
        ImGui::BeginDisabled(id.empty() || !isVersionFine || mChosen.empty() || isMain || getEditor().getMadePackage().packer.isBusy());
        ImGui::Button(ICON_FA_BOX "  Make Package") ? make() : void();
        ImGui::EndDisabled();
        const char* pMissing = mChosen.empty() ? "Tick something first" : id.empty() ? "It needs a name" : !isVersionFine ? "A version is like 1.0 or 1.4.2" : nullptr;
        pMissing != nullptr ? ImGui::TextDisabled("%s", pMissing) : void();
    }

    void PackagesWindow::make()
    {
        const std::vector<PackageSource>& sources = getEditor().getPackages().getShelf().getSources();
        const auto it = std::find_if(sources.begin(), sources.end(), [this](const PackageSource& source) { return source.name == mInto; });
        std::vector<std::pair<std::string, std::string>> given = { { "name", mNew.name }, { "things", joinPaths(mChosen) }, { "about", mNew.about }, { "version", mNew.version }, { "maker", mNew.maker }, { "license", mNew.license } };
        CORE_ASSERT(!mChosen.empty());
        if (!mInto.empty() && it != sources.end())
        {
            const core::Result<PackageAddress> address = PackageAddress::read(it->place, getEditor().getFiles().getFolder());
            given.emplace_back("into", address.isOk() ? address.getValue().place : it->place);
            given.emplace_back("as", "folder");
        }
        useLater("package make", given);
        CORE_ASSERT(!mLater.empty());
    }

    void PackagesWindow::drawMade()
    {
        const Editor::MadePackage& made = getEditor().getMadePackage();
        ImGui::Spacing();
        if (made.packer.isBusy())
        {
            ImGui::TextUnformatted("Making it...");
        }
        else if (!made.problem.empty())
        {
            drawWords(made.problem, ImGui::GetColorU32(FAILURE_COLOR));
        }
        else if (!made.place.empty())
        {
            drawWords("Made " + std::filesystem::path(made.place).filename().string(), ImGui::GetColorU32(HAPPENED_COLOR));
            ImGui::Button("Show It") ? useLater("package show") : void();
            ImGui::SetItemTooltip("%s", made.place.c_str());
        }
        CORE_ASSERT(made.place.empty() || made.problem.empty());
        CORE_ASSERT(mTab <= Tab::MAKE);
    }
}
