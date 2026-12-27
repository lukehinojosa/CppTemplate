#include "PackagesWindow.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cfloat>
#include <filesystem>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <imgui_internal.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <engine/HostWindow.h>

#include "Look.h"
#include "editor/Editor.h"

namespace editor
{
    namespace
    {
        constexpr float CARD = 150.0f; // How wide each one is
        constexpr float PICTURE = 96.0f; // How high its picture is
        constexpr float GAP = 8.0f;
        constexpr float DETAILS = 280.0f;
        constexpr ImVec4 CHOSEN = { 0.20f, 0.42f, 0.74f, 1.0f };
        constexpr std::size_t MOST_PICTURES = 200;

        void drawShort(ImVec2 from, float width, const std::string& text, ImU32 color)
        {
            const ImVec2 size = ImGui::CalcTextSize(text.c_str());
            CORE_ASSERT(width > 0.0f);
            ImGui::PushStyleColor(ImGuiCol_Text, color);
            ImGui::RenderTextEllipsis(ImGui::GetWindowDrawList(), from, { from.x + width, from.y + size.y }, from.x + width, text.c_str(), nullptr, &size);
            ImGui::PopStyleColor();
        }

        // Such as "1.2 by Ada"
        std::string describeMaker(const PackageInfo& info)
        {
            CORE_ASSERT(!info.version.empty());
            return info.version + (info.maker.empty() ? "" : " by " + info.maker);
        }
    }

    PackagesWindow::PackagesWindow() : Window("Packages", "Packages", "Art, sounds, scenes and things that others made, ready to add. Make your own to share.")
    {
        mBeside = "Library";
        mNew.license = getPackageLicenses().front().pName;
        CORE_ASSERT(!mNew.license.empty());
    }

    void PackagesWindow::onSave(core::Data& data) const
    {
        data.set("tab", (int)mTab);
        CORE_ASSERT(data.has("tab"));
    }

    void PackagesWindow::onLoad(const core::Data& data)
    {
        const int tab = (int)data.get("tab").getNumber();
        mNextTab = tab >= 0 && tab <= (int)Tab::MAKE ? std::optional((Tab)tab) : std::nullopt;
        CORE_ASSERT(!mNextTab.has_value() || *mNextTab <= Tab::MAKE);
    }

    void PackagesWindow::useLater(const std::string& command, const std::vector<std::pair<std::string, std::string>>& values, bool isAsking)
    {
        core::Data given = core::Data::makeGroup();
        for (const std::pair<std::string, std::string>& value : values)
        {
            const bool isFlag = value.second == "yes";
            isFlag ? given.set(value.first, true) : given.set(value.first, value.second);
        }
        isAsking ? given.set("ask", true) : void();
        CORE_ASSERT(!command.empty());
        mLater.emplace_back([this, command, given]() { getEditor().use(command, given); });
    }

    void PackagesWindow::onUpdate(float /*dt*/)
    {
        const std::vector<std::function<void()>> later = std::exchange(mLater, {});
        std::for_each(later.begin(), later.end(), [](const std::function<void()>& act) { act(); });
        const std::string& folder = getEditor().getFiles().getFolder();
        if (folder != mProject)
        {
            mProject = folder;
            mChosen.clear();
            mGatheredVersion = -1;
            mMineVersion = -1;
            mHasAsked = false;
            mPictures.clear();
            mNew.maker = getEditor().getProject() != nullptr ? getEditor().getProject()->maker : std::string();
        }
        if (isSeen() && !mHasAsked && !folder.empty()) // So what's shown isn't from last month
        {
            mHasAsked = true;
            useLater("package refresh");
        }
        const Packages& packages = getEditor().getPackages();
        const int version = getEditor().getFiles().getVersion();
        const bool isBusy = packages.getShelf().isBusy();
        if (isSeen() && (version != mMineVersion || packages.getShelf().getOffers().size() != mMineOffers || isBusy != mWasBusy))
        {
            mMineVersion = version;
            mMineOffers = packages.getShelf().getOffers().size();
            mWasBusy = isBusy;
            mMine.clear();
            for (const AddedPackage& added : packages.getAdded().getAll())
            {
                mMine[added.info.id] = { packages.getAdded().listChanged(added).size(), packages.getShelf().findNewer(added) };
            }
        }
        mPictures.size() > MOST_PICTURES ? mPictures.clear() : void();
        CORE_ASSERT(mPictures.size() <= MOST_PICTURES);
    }

    void PackagesWindow::onDraw()
    {
        if (getEditor().getProject() == nullptr)
        {
            ImGui::TextDisabled("No project is open");
            return;
        }
        drawTabs();
        drawState();
        switch (mTab)
        {
            case Tab::FIND: drawFind(); break;
            case Tab::MINE: drawMine(); break;
            case Tab::MAKE: drawMaking(); break;
        }
        CORE_ASSERT(mTab <= Tab::MAKE);
    }

    void PackagesWindow::drawTabs()
    {
        const std::size_t count = getEditor().getPackages().getAdded().getAll().size();
        const std::string mine = "In This Project" + (count == 0 ? std::string() : " (" + std::to_string(count) + ")") + "###mine";
        const std::array<std::pair<const char*, Tab>, 3> tabs = { { { "Find", Tab::FIND }, { mine.c_str(), Tab::MINE }, { "Make One", Tab::MAKE } } };
        mTab = std::exchange(mNextTab, std::nullopt).value_or(mTab);
        for (const std::pair<const char*, Tab>& tab : tabs)
        {
            ImGui::PushStyleColor(ImGuiCol_Button, mTab == tab.second ? CHOSEN : ImGui::GetStyleColorVec4(ImGuiCol_FrameBg));
            if (ImGui::Button(tab.first))
            {
                mNextTab = tab.second;
            }
            ImGui::PopStyleColor();
            ImGui::SameLine(0.0f, 2.0f);
        }
        ImGui::SameLine(0.0f, GAP * 2.0f);
        if (ImGui::Button(ICON_FA_PLUS " Add From..."))
        {
            ImGui::OpenPopup("##adding");
        }
        ImGui::SetItemTooltip("A .zip, a folder, or a web address");
        ImGui::SameLine();
        if (ImGui::Button("Sources"))
        {
            ImGui::OpenPopup("##sources");
        }
        ImGui::SetItemTooltip("Where packages are found");
        drawAdding();
        drawSources();
        CORE_ASSERT(mTab <= Tab::MAKE);
    }

    void PackagesWindow::drawAdding()
    {
        if (!ImGui::BeginPopup("##adding"))
        {
            return;
        }
        ImGui::TextUnformatted("Where is it?");
        ImGui::SetNextItemWidth(380.0f);
        ImGui::IsWindowAppearing() ? ImGui::SetKeyboardFocusHere() : void();
        const bool isEntered = ImGui::InputTextWithHint("##address", "https://github.com/ada/oak-trees, or a folder", &mAddress, ImGuiInputTextFlags_EnterReturnsTrue);
        ImGui::SameLine();
        ImGui::BeginDisabled(mAddress.empty());
        if (ImGui::Button("Add") || (isEntered && !mAddress.empty()))
        {
            useLater("package add", { { "what", std::exchange(mAddress, {}) } }, true);
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndDisabled();
        if (ImGui::Button("Choose a .zip..."))
        {
            useLater("package browse");
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        ImGui::TextDisabled("or drop one anywhere on the editor");
        ImGui::TextDisabled("Art packs work too, even if nobody made them for this engine.");
        ImGui::EndPopup();
        CORE_ASSERT(mLater.size() < 100);
    }

    void PackagesWindow::drawSources()
    {
        if (!ImGui::BeginPopup("##sources"))
        {
            return;
        }
        for (const PackageSource& source : getEditor().getPackages().getShelf().getSources())
        {
            ImGui::PushID(source.place.c_str());
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(source.name.c_str());
            ImGui::SetItemTooltip("%s", source.place.c_str());
            if (!source.isUsual)
            {
                ImGui::SameLine(380.0f);
                if (ImGui::SmallButton("Remove"))
                {
                    useLater("package source remove", { { "name", source.place } });
                }
            }
            source.problem.empty() ? void() : drawWords(source.problem, ImGui::GetColorU32(WARNING_COLOR));
            ImGui::PopID();
        }
        ImGui::Separator();
        ImGui::SetNextItemWidth(380.0f);
        const bool isEntered = ImGui::InputTextWithHint("##source", "A shared folder, or a web address", &mSourceAddress, ImGuiInputTextFlags_EnterReturnsTrue);
        ImGui::SameLine();
        ImGui::BeginDisabled(mSourceAddress.empty());
        if (ImGui::Button("Add") || (isEntered && !mSourceAddress.empty()))
        {
            useLater("package source add", { { "place", std::exchange(mSourceAddress, {}) } });
        }
        ImGui::EndDisabled();
        ImGui::TextDisabled("Everyone who works on this project gets the same sources.");
        ImGui::EndPopup();
        CORE_ASSERT(!getEditor().getPackages().getShelf().getSources().empty());
    }

    void PackagesWindow::drawWords(const std::string& text, unsigned int color)
    {
        CORE_ASSERT(!text.empty());
        ImGui::PushStyleColor(ImGuiCol_Text, color);
        ImGui::PushTextWrapPos(0.0f);
        ImGui::TextUnformatted(text.c_str());
        ImGui::PopTextWrapPos();
        ImGui::PopStyleColor();
    }

    const engine::Texture* PackagesWindow::findPicture(const std::string& file)
    {
        if (file.empty())
        {
            return nullptr;
        }
        auto it = mPictures.find(file);
        if (it == mPictures.end())
        {
            it = mPictures.emplace(file, engine::Texture(file)).first;
            it->second.setSmoothing(engine::Smoothing::MIPMAPS);
        }
        CORE_ASSERT(it != mPictures.end());
        return it->second.isLoaded() ? &it->second : nullptr;
    }

    void PackagesWindow::drawPicture(const std::string& file, const std::string& name, ImVec2 from, ImVec2 size)
    {
        ImDrawList& list = *ImGui::GetWindowDrawList();
        const ImVec2 middle = { from.x + size.x * 0.5f, from.y + size.y * 0.5f };
        const engine::Texture* pPicture = ImGui::IsRectVisible(from, { from.x + size.x, from.y + size.y }) ? findPicture(file) : nullptr;
        CORE_ASSERT(!name.empty());
        CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
        list.AddRectFilled(from, { from.x + size.x, from.y + size.y }, ImGui::GetColorU32(ImGuiCol_WindowBg), 4.0f);
        if (pPicture != nullptr)
        {
            const float scale = std::min(size.x / (float)pPicture->getWidth(), size.y / (float)pPicture->getHeight());
            const ImVec2 half = { (float)pPicture->getWidth() * scale * 0.5f, (float)pPicture->getHeight() * scale * 0.5f };
            list.AddImageRounded((ImTextureID)pPicture->getHandle().id, { middle.x - half.x, middle.y - half.y }, { middle.x + half.x, middle.y + half.y }, { 0.0f, 0.0f }, { 1.0f, 1.0f }, IM_COL32_WHITE, 4.0f);
            return;
        }
        const std::string letter(1, (char)std::toupper((unsigned char)name.front()));
        const float high = size.y * 0.5f;
        const ImVec2 wide = ImGui::GetFont()->CalcTextSizeA(high, FLT_MAX, 0.0f, letter.c_str());
        list.AddText(ImGui::GetFont(), high, { middle.x - wide.x * 0.5f, middle.y - wide.y * 0.5f }, ImGui::GetColorU32(ImGuiCol_TextDisabled), letter.c_str());
    }

    void PackagesWindow::drawFind()
    {
        const PackageShelf& shelf = getEditor().getPackages().getShelf();
        ImGui::SetNextItemWidth(std::min(320.0f, ImGui::GetContentRegionAvail().x));
        ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search", &mSearch);
        if (shelf.isBusy())
        {
            ImGui::SameLine();
            ImGui::TextDisabled("Asking the sources...");
        }
        const PackageOffer* pShown = shelf.find(mShown);
        const float room = ImGui::GetContentRegionAvail().x;
        const bool isWide = room > DETAILS + CARD * 2.0f;
        const std::vector<const PackageOffer*> offers = shelf.search(mSearch);
        if (pShown == nullptr || isWide)
        {
            ImGui::BeginChild("##cards", { pShown != nullptr ? room - DETAILS - GAP : 0.0f, 0.0f });
            drawCards(offers);
            ImGui::EndChild();
        }
        if (pShown != nullptr)
        {
            isWide ? ImGui::SameLine(0.0f, GAP) : void();
            ImGui::BeginChild("##details", { 0.0f, 0.0f }, ImGuiChildFlags_Borders);
            drawDetails(*pShown);
            ImGui::EndChild();
        }
        CORE_ASSERT(offers.size() <= shelf.getOffers().size());
    }

    void PackagesWindow::drawCards(const std::vector<const PackageOffer*>& offers)
    {
        const int columns = std::max(1, (int)((ImGui::GetContentRegionAvail().x + GAP) / (CARD + GAP)));
        std::string last;
        int drawn = 0;
        CORE_ASSERT(columns > 0);
        if (offers.empty())
        {
            const std::string text = mSearch.empty() ? "Nothing to add yet. Choose Sources to say where packages are, or Add From... for one of them." : "No package like that. Choose Sources to look in more places.";
            drawWords(text, ImGui::GetColorU32(ImGuiCol_TextDisabled));
            return;
        }
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { GAP, GAP });
        for (const PackageOffer* pOffer : offers)
        {
            CORE_ASSERT(pOffer != nullptr);
            if (pOffer->info.id != last) // The newest of each comes first
            {
                drawn % columns != 0 ? ImGui::SameLine() : void();
                drawCard(*pOffer);
                drawn++;
            }
            last = pOffer->info.id;
        }
        ImGui::PopStyleVar();
    }

    void PackagesWindow::drawCard(const PackageOffer& offer)
    {
        const float line = ImGui::GetTextLineHeight();
        const ImVec2 size = { CARD, PICTURE + line * 3.0f + GAP * 2.0f };
        const ImVec2 from = ImGui::GetCursorScreenPos();
        const auto it = mMine.find(offer.info.id);
        const std::string newer = findNewer(offer.info.id);
        const std::string state = !newer.empty() ? newer + " is out" : it != mMine.end() ? "In this project" : offer.hasCode ? "Has code" : "";
        CORE_ASSERT(!offer.info.id.empty());
        ImGui::PushID(offer.info.id.c_str());
        if (ImGui::InvisibleButton("##card", size))
        {
            mShown = mShown == offer.info.id ? std::string() : offer.info.id;
        }
        const bool isShown = mShown == offer.info.id;
        ImGui::GetWindowDrawList()->AddRectFilled(from, { from.x + size.x, from.y + size.y }, ImGui::GetColorU32(isShown ? ImGuiCol_Header : ImGui::IsItemHovered() ? ImGuiCol_HeaderHovered : ImGuiCol_FrameBg, isShown ? 1.0f : 0.6f), 5.0f);
        ImGui::PopID();
        drawPicture(offer.picture, offer.info.name, { from.x + 4.0f, from.y + 4.0f }, { CARD - 8.0f, PICTURE - 4.0f });
        const float top = from.y + PICTURE + GAP * 0.5f;
        const float room = CARD - GAP * 2.0f;
        drawShort({ from.x + GAP, top }, room, offer.info.name, ImGui::GetColorU32(ImGuiCol_Text));
        drawShort({ from.x + GAP, top + line }, room, offer.info.maker.empty() ? offer.source : offer.info.maker, ImGui::GetColorU32(ImGuiCol_TextDisabled));
        drawShort({ from.x + GAP, top + line * 2.0f }, room, state, ImGui::GetColorU32(it != mMine.end() && newer.empty() ? HAPPENED_COLOR : WARNING_COLOR));
        CORE_ASSERT(room > 0.0f);
    }

    void PackagesWindow::drawFacts(const PackageInfo& info, const std::string& inside)
    {
        const ImU32 plain = ImGui::GetColorU32(ImGuiCol_Text);
        CORE_ASSERT(!info.name.empty());
        info.about.empty() ? void() : drawWords(info.about, plain);
        ImGui::Spacing();
        inside.empty() ? void() : drawWords("Inside: " + inside, plain);
        drawWords("Licence: " + (info.license.empty() ? "it doesn't say, so ask before giving a game with it to anyone" : info.license), info.license.empty() ? ImGui::GetColorU32(WARNING_COLOR) : plain);
        for (const PackageLicense& license : getPackageLicenses())
        {
            info.license == license.pName ? drawWords(license.pHelp, ImGui::GetColorU32(ImGuiCol_TextDisabled)) : void();
        }
        std::string needs;
        std::for_each(info.needs.begin(), info.needs.end(), [&needs](const PackageNeed& need) { needs += (needs.empty() ? "" : ", ") + need.id + " " + need.version; });
        needs.empty() ? void() : drawWords("Needs: " + needs + ", which comes along", plain);
        ImGui::Spacing();
        CORE_ASSERT(!info.version.empty());
    }

    void PackagesWindow::drawDetails(const PackageOffer& offer)
    {
        const ImVec2 from = ImGui::GetCursorScreenPos();
        const ImVec2 room = ImGui::GetContentRegionAvail();
        const float tall = std::clamp(room.y * 0.4f, 60.0f, 160.0f); // So that the button to add it is in sight
        CORE_ASSERT(!offer.info.id.empty());
        drawPicture(offer.picture, offer.info.name, from, { std::max(1.0f, room.x), tall });
        ImGui::Dummy({ room.x, tall });
        ImGui::TextUnformatted(offer.info.name.c_str());
        ImGui::SameLine();
        ImGui::TextDisabled("%s", describeMaker(offer.info).c_str());
        drawDoings(offer);
        ImGui::Spacing();
        drawFacts(offer.info, offer.inside);
        offer.hasCode && !mMine.contains(offer.info.id) ? drawWords("It has code in it, so you're asked before it's added.", ImGui::GetColorU32(WARNING_COLOR)) : void();
        ImGui::Spacing();
        ImGui::TextDisabled("Found in: %s", offer.source.c_str());
        ImGui::SetItemTooltip("%s", offer.address.write().c_str());
        CORE_ASSERT(tall > 0.0f);
    }

    std::string PackagesWindow::findNewer(const std::string& id) const
    {
        const auto it = mMine.find(id);
        CORE_ASSERT(!id.empty());
        if (it == mMine.end())
        {
            return {};
        }
        const std::optional<PackageShelf::Newer>& newer = it->second.newer;
        return newer.has_value() ? newer->version : std::string();
    }

    void PackagesWindow::drawDoings(const PackageOffer& offer)
    {
        const std::string id = offer.info.id;
        const std::string engineProblem = Packages::findEngineProblem(offer.info);
        const auto it = mMine.find(id);
        CORE_ASSERT(!id.empty());
        engineProblem.empty() ? void() : drawWords(engineProblem, ImGui::GetColorU32(FAILURE_COLOR));
        ImGui::BeginDisabled(getEditor().getPackages().isBusy() || !engineProblem.empty());
        ImGui::PushStyleColor(ImGuiCol_Button, CHOSEN);
        if (it == mMine.end() && ImGui::Button(ICON_FA_PLUS "  Add to Project"))
        {
            useLater("package add", { { "what", id } }, true);
        }
        const std::string newer = findNewer(id);
        if (!newer.empty() && ImGui::Button(("Update to " + newer).c_str()))
        {
            useLater("package update", { { "what", id } }, true);
        }
        ImGui::PopStyleColor();
        ImGui::EndDisabled();
        if (it != mMine.end())
        {
            newer.empty() ? void() : ImGui::SameLine();
            mNextTab = ImGui::Button("Show in Project") ? std::optional(Tab::MINE) : mNextTab;
        }
        if (!offer.info.page.empty())
        {
            ImGui::SameLine();
            const std::string page = offer.info.page;
            if (ImGui::Button("Read More"))
            {
                mLater.emplace_back([page]() { (void)engine::HostWindow::openOutside(page); });
            }
            ImGui::SetItemTooltip("Opens %s", page.c_str());
        }
        CORE_ASSERT(it == mMine.end() || it->first == id);
    }

    void PackagesWindow::drawState()
    {
        const Packages& packages = getEditor().getPackages();
        const std::string work = packages.describeWork();
        if (packages.getQuestion() != Packages::Question::NONE)
        {
            packages.getQuestion() == Packages::Question::CODE ? drawCodeQuestion() : drawChangesQuestion();
            ImGui::Separator();
        }
        else if (!work.empty())
        {
            ImGui::AlignTextToFramePadding();
            ImGui::Text("%s...", work.c_str());
            ImGui::SameLine();
            ImGui::SmallButton("Stop") ? useLater("package stop") : void();
        }
        else if (!packages.getProblem().empty())
        {
            drawWords(packages.getProblem(), ImGui::GetColorU32(FAILURE_COLOR));
        }
        for (const std::string& lost : packages.getLost())
        {
            drawWords(lost + " isn't in it any more, though something still uses it", ImGui::GetColorU32(WARNING_COLOR));
        }
        CORE_ASSERT(packages.getQuestion() <= Packages::Question::CHANGES);
    }

    void PackagesWindow::drawCodeQuestion()
    {
        const std::vector<Packages::Coming>& coming = getEditor().getPackages().getComing();
        std::string names;
        std::string first;
        int count = 0;
        for (const Packages::Coming& each : coming)
        {
            names += each.bringsCode ? (names.empty() ? "" : ", ") + each.info.name + (each.info.maker.empty() ? "" : " by " + each.info.maker) : std::string();
            first = first.empty() && each.bringsCode ? each.info.id : first;
            count += (int)each.bringsCode;
        }
        CORE_ASSERT(count > 0);
        drawWords(names + (count > 1 ? " have code in them" : " has code in it"), ImGui::GetColorU32(WARNING_COLOR));
        drawWords(std::string("Code can do anything on this computer that you can. Add it only if you trust whoever made it. ") + (count > 1 ? "They'll" : "It'll") + " be built with the game, which takes a moment.", ImGui::GetColorU32(ImGuiCol_Text));
        if (ImGui::Button(ICON_FA_PLUS "  Add It"))
        {
            useLater("package answer", { { "trust", "yes" } }, true);
        }
        ImGui::SameLine();
        ImGui::Button("Look at the Code") ? useLater("package look", { { "name", first } }) : void();
        ImGui::SameLine();
        ImGui::Button("Cancel") ? useLater("package stop") : void();
        CORE_ASSERT(!first.empty());
    }

    void PackagesWindow::drawChangesQuestion()
    {
        constexpr std::size_t MOST = 6;
        std::vector<std::string> files;
        for (const Packages::Coming& each : getEditor().getPackages().getComing())
        {
            files.insert(files.end(), each.changed.begin(), each.changed.end());
        }
        CORE_ASSERT(!files.empty());
        drawWords((files.size() == 1 ? "A file" : std::to_string(files.size()) + " files") + " of " + getEditor().getPackages().getComing().front().info.name + (files.size() == 1 ? " was" : " were") + " changed in this project", ImGui::GetColorU32(WARNING_COLOR));
        for (std::size_t i = 0; i < files.size() && i < MOST; i++)
        {
            ImGui::BulletText("%s", files[i].c_str());
        }
        files.size() > MOST ? ImGui::TextDisabled("and %d more", (int)(files.size() - MOST)) : void();
        ImGui::Button("Keep Mine") ? useLater("package answer", { { "changed", "keep" } }, true) : void();
        ImGui::SameLine();
        ImGui::Button("Take the New Ones") ? useLater("package answer", { { "changed", "replace" } }, true) : void();
        ImGui::SameLine();
        ImGui::Button("Cancel") ? useLater("package stop") : void();
        ImGui::TextDisabled("What's replaced goes to the trash folder.");
        CORE_ASSERT(mLater.size() < 100);
    }
}
