#include "EffectWindow.h"

#include <algorithm>
#include <array>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui_internal.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "Look.h"
#include "StarterEffects.h"
#include "Text.h"
#include "editor/Editor.h"
#include "editor/FileGuess.h"
#include "editor/Library.h"

namespace editor
{
    namespace
    {
        constexpr ImVec4 CHOSEN = { 0.20f, 0.42f, 0.74f, 1.0f };
        constexpr float LAYERS_WIDE = 196.0f;
        constexpr float PANEL_WIDE = 300.0f;
        constexpr float TO_FILE = 282.0f; // As wide as the buttons beside the tabs

        void drawToggle(const char* pLabel, bool& isOn, const char* pHelp)
        {
            const float wide = ImGui::CalcTextSize(pLabel).x + ImGui::GetStyle().FramePadding.x * 2.0f + 4.0f;
            CORE_ASSERT(pLabel != nullptr && pHelp != nullptr);
            ImGui::GetItemRectMax().x + wide < ImGui::GetWindowPos().x + ImGui::GetWindowWidth() ? ImGui::SameLine(0.0f, 4.0f) : void(); // Or on a line below
            ImGui::PushStyleColor(ImGuiCol_Button, isOn ? CHOSEN : ImGui::GetStyleColorVec4(ImGuiCol_FrameBg));
            const bool isPressed = ImGui::Button(pLabel);
            ImGui::PopStyleColor();
            ImGui::SetItemTooltip("%s", pHelp);
            isOn ^= isPressed;
        }

        [[nodiscard]] bool isPressed(ImGuiKeyChord keys, bool isRepeated = false)
        {
            CORE_ASSERT(keys != 0);
            return ImGui::Shortcut(keys, ImGuiInputFlags_RouteFocused | (isRepeated ? ImGuiInputFlags_Repeat : ImGuiInputFlags_None));
        }
    }

    EffectWindow::EffectWindow() : Window(TITLE, "Create/Effect Editor", "For making sparks, smoke, magic and weather, and seeing them as they play.")
    {
        mBeside = "Library";
    }

    EffectFiles& EffectWindow::getEffects() const
    {
        return getEditor().getEffects();
    }

    void EffectWindow::useLater(const std::string& command, const std::vector<std::pair<std::string, core::Data>>& values)
    {
        core::Data given = core::Data::makeGroup();
        std::for_each(values.begin(), values.end(), [&given](const std::pair<std::string, core::Data>& value) { given.set(value.first, value.second); });
        CORE_ASSERT(getEditor().getCommands().find(command) != nullptr);
        mLater.emplace_back([this, command, given]() { getEditor().use(command, given); });
    }

    void EffectWindow::tell(const EffectDraft::Done& done)
    {
        constexpr float SECONDS = 3.0f;
        if (!done.isOk())
        {
            CORE_ASSERT(!done.getError().empty());
            mTold = startLarge(done.getError());
            mToldFor = SECONDS;
        }
    }

    void EffectWindow::startNew(const std::string& name, const std::string& thing)
    {
        mIsStarting = true;
        mNewName = name;
        mNewThing = thing;
        mNewFrom.clear();
        CORE_ASSERT(mIsStarting);
    }

    bool EffectWindow::hasKeys(int shortcut) const
    {
        constexpr std::array<int, 7> OWN = { ImGuiMod_Ctrl | ImGuiKey_Z, ImGuiMod_Ctrl | ImGuiKey_Y, ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_Z, ImGuiMod_Ctrl | ImGuiKey_S, ImGuiMod_Ctrl | ImGuiKey_D, ImGuiKey_Delete, ImGuiKey_F };
        CORE_ASSERT(shortcut != 0);
        return getEffects().getShown() != nullptr && !mIsStarting && std::find(OWN.begin(), OWN.end(), shortcut) != OWN.end();
    }

    void EffectWindow::onSave(core::Data& data) const
    {
        CORE_ASSERT(data.isGroup());
        core::Data open = core::Data::makeList();
        std::for_each(getEffects().getAll().begin(), getEffects().getAll().end(), [&open](const std::unique_ptr<Open>& pEffect) { open.add(pEffect->path); });
        data.set("open", std::move(open));
        data.set("person", mPreview.way.hasPerson);
        data.set("2d", mPreview.way.is2D);
        CORE_ASSERT(data.get("open").getCount() == getEffects().getAll().size());
    }

    void EffectWindow::onLoad(const core::Data& data)
    {
        mPreview.way.hasPerson = data.get("person").getFlag(true);
        mPreview.way.is2D = data.get("2d").getFlag(false);
        CORE_ASSERT(!mPreview.way.isSlow);
    }

    void EffectWindow::onUpdate(float dt)
    {
        const Open* pEffect = getEffects().getShown();
        mToldFor = std::max(0.0f, mToldFor - dt);
        mIsStarting = mIsStarting && getEditor().getProject() != nullptr;
        const bool isPicking = pEffect == nullptr || mIsStarting;
        if (isSeen() && isPicking && getEditor().getProject() != nullptr)
        {
            mGallery.isEmpty() ? fillGallery() : void();
            mGallery.update(dt);
        }
        else if (!mGallery.isEmpty())
        {
            mGallery.clear();
        }
        if (isSeen() && !isPicking)
        {
            if (mPreview.getName() != pEffect->path)
            {
                mPreview.show(pEffect->path, pEffect->draft.getDesign());
            }
            mPreview.update(pEffect->draft.getDesign(), pEffect->draft.getVersion(), dt);
        }
        CORE_ASSERT(dt >= 0.0f);
    }

    void EffectWindow::fillGallery()
    {
        std::vector<EffectGallery::Shown> all;
        all.reserve(listStarterEffects().size());
        for (const StarterEffect& starter : listStarterEffects())
        {
            all.push_back({ .name = std::string(starter.name), .label = starter.pLabel, .help = starter.pHelp, .design = readStarter(starter), .isOnce = starter.isOnce, .isMoving = starter.name == "trail" });
        }
        CORE_ASSERT(!all.empty());
        mGallery.fill(std::move(all));
    }

    void EffectWindow::onDraw()
    {
        CORE_ASSERT(mLater.empty());
        mHasFocus = ImGui::IsWindowFocused(ImGuiFocusedFlags_ChildWindows);
        mGesture += ImGui::GetActiveID() == 0 ? 1 : 0;
        if (getEditor().getProject() == nullptr)
        {
            ImGui::TextDisabled("There's no project open");
            return;
        }
        if (!mPictures.isLoaded() && engine::isWindowOpen())
        {
            mPictures = engine::Texture(engine::drawUsualPictures());
            mPictures.setSmoothing(engine::Smoothing::MIPMAPS);
        }
        drawTabs();
        Open* pEffect = getEffects().getShown();
        if (pEffect == nullptr || mIsStarting)
        {
            drawStart();
        }
        else
        {
            drawWork(*pEffect);
            readKeys(*pEffect);
        }
        for (const std::function<void()>& act : std::exchange(mLater, {}))
        {
            act();
        }
        CORE_ASSERT(mLater.empty());
    }

    void EffectWindow::drawWork(Open& effect)
    {
        const EffectDraft& draft = effect.draft;
        drawElsewhere(effect);
        const std::size_t rows = draft.getDesign().layers.size() + (draft.getDesign().light.strength > 0.0f ? 1 : 0);
        const float below = std::min((float)(rows + 1) * ImGui::GetFrameHeightWithSpacing() + 10.0f, ImGui::GetContentRegionAvail().y * 0.4f);
        CORE_ASSERT(below > 0.0f);
        if (ImGui::BeginChild("##layers", { LAYERS_WIDE, 0.0f }))
        {
            drawLayers(effect.draft);
        }
        ImGui::EndChild();
        ImGui::SameLine();
        const float wide = std::max(160.0f, ImGui::GetContentRegionAvail().x - PANEL_WIDE - ImGui::GetStyle().ItemSpacing.x);
        ImGui::BeginChild("##middle", { wide, 0.0f }, ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        drawWays();
        const float hint = ImGui::GetTextLineHeightWithSpacing();
        const ImVec2 corner = ImGui::GetCursorScreenPos();
        mPreview.draw({ ImGui::GetContentRegionAvail().x, std::max(80.0f, ImGui::GetContentRegionAvail().y - below - hint) });
        if (mToldFor > 0.0f)
        {
            const ImVec2 size = ImGui::CalcTextSize(mTold.c_str());
            ImGui::GetWindowDrawList()->AddRectFilled({ corner.x + 6.0f, corner.y + 6.0f }, { corner.x + size.x + 22.0f, corner.y + size.y + 18.0f }, IM_COL32(20, 20, 22, 230), 4.0f);
            ImGui::GetWindowDrawList()->AddText({ corner.x + 14.0f, corner.y + 12.0f }, ImGui::GetColorU32(WARNING_COLOR), mTold.c_str());
        }
        ImGui::TextDisabled("%s    Wheel: closer    F: see all of it    %zu in the air", mPreview.way.is2D ? "Drag: move the view" : "Drag: look round it    Right mouse: move the view", mPreview.countParticles());
        if (ImGui::BeginChild("##times"))
        {
            drawTimes(effect.draft);
        }
        ImGui::EndChild();
        ImGui::EndChild();
        ImGui::SameLine();
        if (ImGui::BeginChild("##panel"))
        {
            drawPanel(effect.draft);
        }
        ImGui::EndChild();
    }

    void EffectWindow::drawWays()
    {
        EffectPreview::Way& way = mPreview.way;
        const Open* pEffect = getEffects().getShown();
        CORE_ASSERT(pEffect != nullptr);
        ImGui::Button(ICON_FA_ROTATE_RIGHT "  Again") ? mPreview.again() : void();
        ImGui::SetItemTooltip("Plays it from its start (R)");
        if (pEffect != nullptr && pEffect->draft.getDesign().isLasting())
        {
            bool isGoing = !way.isOnce;
            drawToggle("Goes on", isGoing, "Off, it's played once, again and again. In the game that's up to whatever plays it.");
            way.isOnce = !isGoing;
        }
        drawToggle("Slowly", way.isSlow, "A fifth as fast, to see what happens");
        drawToggle("Moves about", way.isMoving, "As if it were on something that moves");
        drawToggle("Wind", way.isWindy, "As if a wind blew from the left");
        drawToggle("Dark", way.isDark, "At night, or by day");
        drawToggle("In the air", way.isHigh, "Rather than on the ground, as a torch on a wall or a firework is");
        drawToggle("Person", way.hasPerson, "1.8 metres tall, to see how large it is");
        drawToggle("2D", way.is2D, "As a flat game shows it, from the front");
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void EffectWindow::drawTab(Open& effect, bool isMoved, const std::string& shown)
    {
        bool isOpen = true;
        const ImGuiTabItemFlags unsaved = effect.draft.isSaved() ? ImGuiTabItemFlags_None : ImGuiTabItemFlags_UnsavedDocument;
        const ImGuiTabItemFlags front = isMoved && effect.path == shown ? ImGuiTabItemFlags_SetSelected : ImGuiTabItemFlags_None;
        CORE_ASSERT(!effect.path.empty());
        if (ImGui::BeginTabItem((EffectFiles::getName(effect.path) + "###" + effect.path).c_str(), &isOpen, unsaved | front))
        {
            !isMoved && getEffects().getShown() != &effect ? getEffects().show(effect) : void();
            ImGui::EndTabItem();
        }
        ImGui::SetItemTooltip("%s", effect.path.c_str());
        mIsStarting = mIsStarting && !ImGui::IsItemClicked();
        if (isOpen)
        {
            return;
        }
        core::Data given = core::Data::makeGroup();
        given.set("in", effect.path);
        given.set("discard", true);
        const std::string text = EffectFiles::getName(effect.path) + " has changes that aren't saved.";
        mLater.emplace_back([this, given, text, isSaved = effect.draft.isSaved()]()
        {
            if (isSaved)
            {
                getEditor().use("effect close", given);
                return;
            }
            getEditor().askFirst("Close it?", text, "Close Without Saving", { { "effect close", given } });
        });
    }

    void EffectWindow::drawTabs()
    {
        EffectFiles& effects = getEffects();
        const Open* pShown = effects.getShown();
        const std::string shown = pShown != nullptr ? pShown->path : std::string();
        const bool isMoved = shown != mShownTab; // By something other than the tabs
        ImGui::BeginChild("##tabs", { pShown != nullptr && !mIsStarting ? -TO_FILE : 0.0f, ImGui::GetFrameHeight() + 2.0f });
        if (ImGui::BeginTabBar("##effects", ImGuiTabBarFlags_AutoSelectNewTabs | ImGuiTabBarFlags_FittingPolicyScroll))
        {
            for (const std::unique_ptr<Open>& pEffect : effects.getAll())
            {
                drawTab(*pEffect, isMoved, shown);
            }
            const bool isNew = ImGui::TabItemButton(ICON_FA_PLUS "  New", ImGuiTabItemFlags_Trailing);
            const bool isOther = ImGui::TabItemButton("Open...", ImGuiTabItemFlags_Trailing);
            isNew ? startNew({}, {}) : void();
            ImGui::EndTabBar();
            isOther ? ImGui::OpenPopup("##open") : void();
        }
        drawOpen();
        ImGui::EndChild();
        mIsStarting = mIsStarting && !isMoved; // Something else was opened
        mShownTab = effects.getShown() != nullptr ? effects.getShown()->path : std::string();
        if (pShown != nullptr && !mIsStarting)
        {
            ImGui::SameLine();
            drawFileButtons(*pShown);
        }
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void EffectWindow::drawFileButtons(const Open& effect)
    {
        const bool isSaved = effect.draft.isSaved();
        CORE_ASSERT(!effect.path.empty());
        ImGui::BeginDisabled(isSaved);
        if (ImGui::Button("Save"))
        {
            useLater("effect save", { { "in", effect.path } });
        }
        ImGui::EndDisabled();
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip | ImGuiHoveredFlags_AllowWhenDisabled))
        {
            ImGui::SetTooltip("Ctrl+S. It changes in the game at once, even while you play.");
        }
        ImGui::SameLine();
        if (ImGui::Button(ICON_FA_PLAY "  Try It"))
        {
            isSaved ? void() : useLater("effect save", { { "in", effect.path } });
            useLater("stage open", { { "with", effect.path } });
        }
        ImGui::SetItemTooltip("Plays it by itself in the Game window. Change it here meanwhile, and save to see it there.");
        ImGui::SameLine();
        const bool canPut = getEditor().getScene().isOpen() && !getEditor().getPlayer().isPlaying();
        ImGui::BeginDisabled(!canPut);
        if (ImGui::Button("Put It in the Scene"))
        {
            isSaved ? void() : useLater("effect save", { { "in", effect.path } });
            useLater("asset place", { { "path", effect.path } });
            mLater.emplace_back([this]() { getEditor().show(*getEditor().find("Scene")); });
        }
        ImGui::EndDisabled();
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip | ImGuiHoveredFlags_AllowWhenDisabled))
        {
            ImGui::SetTooltip("%s", canPut ? "Where the Scene window looks. Or drop its file from the Project window anywhere.\nFor a character or a thing, add it on its card in the Library." : "Open a scene first, and stop the game");
        }
    }

    void EffectWindow::drawOpen()
    {
        ImGui::SetNextWindowSize({ 340.0f, 300.0f });
        if (!ImGui::BeginPopup("##open"))
        {
            return;
        }
        if (ImGui::IsWindowAppearing())
        {
            mSearch.clear();
            ImGui::SetKeyboardFocusHere();
        }
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search the project's effects", &mSearch);
        ImGui::BeginChild("##files");
        drawOthers();
        ImGui::EndChild();
        ImGui::EndPopup();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void EffectWindow::drawOthers()
    {
        bool isAny = false;
        for (const ProjectFiles::Entry& entry : getEditor().getFiles().getAll())
        {
            if (entry.isFolder || !engine::EffectDesign::isOne(entry.path) || !ProjectFiles::isAsset(entry.path) || !hasText(entry.path, mSearch))
            {
                continue;
            }
            isAny = true;
            ImGui::PushID(entry.path.c_str());
            if (ImGui::Selectable(EffectFiles::getName(entry.path).c_str(), false, ImGuiSelectableFlags_None, { 180.0f, 0.0f }))
            {
                useLater("effect open", { { "path", entry.path } });
                mIsStarting = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine();
            ImGui::TextDisabled("%s", ProjectFiles::findFolder(entry.path).c_str());
            ImGui::PopID();
        }
        isAny ? void() : ImGui::TextDisabled("There are none yet");
        CORE_ASSERT(getEditor().getProject() != nullptr);
    }

    void EffectWindow::drawStart()
    {
        ImGui::BeginChild("##start");
        ImGui::Spacing();
        ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * 1.45f);
        ImGui::TextUnformatted("Make an effect");
        ImGui::PopFont();
        mNewThing.empty() ? ImGui::TextDisabled("Click the one that's nearest to what you have in mind, and change it from there.") : ImGui::TextDisabled("Click one to begin with. It's added to %s.", startLarge(EffectFiles::getName(mNewThing)).c_str());
        if (ImGui::Button("Start With Nothing"))
        {
            mNewFrom.clear();
            mIsNewWanted = true;
        }
        if (getEffects().getShown() != nullptr)
        {
            ImGui::SameLine();
            mIsStarting = !ImGui::Button("Back") && mIsStarting;
        }
        ImGui::Spacing();
        if (const EffectGallery::Shown* pClicked = mGallery.draw())
        {
            mNewFrom = pClicked->name;
            mNewName = mNewName.empty() || findStarterEffect(mNewName) != nullptr ? pClicked->label : mNewName;
            mIsNewWanted = true;
        }
        if (getEffects().getAll().empty())
        {
            ImGui::Spacing();
            ImGui::TextDisabled("Or go on with one of yours");
            mSearch.clear();
            drawOthers();
        }
        drawNew();
        ImGui::EndChild();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void EffectWindow::drawNew()
    {
        if (std::exchange(mIsNewWanted, false))
        {
            ImGui::OpenPopup("##new");
        }
        if (!ImGui::BeginPopup("##new"))
        {
            return;
        }
        ImGui::TextUnformatted("What's it called?");
        ImGui::IsWindowAppearing() ? ImGui::SetKeyboardFocusHere() : void();
        ImGui::SetNextItemWidth(260.0f);
        const bool isEntered = ImGui::InputTextWithHint("##name", "Its name, such as Dragon Fire", &mNewName, ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AutoSelectAll);
        const bool isFine = ProjectFiles::isNameFine(mNewName);
        ImGui::BeginDisabled(!isFine);
        if (ImGui::Button("Make It") || (isEntered && isFine))
        {
            useLater("effect new", { { "name", mNewName }, { "from", mNewFrom }, { "for", mNewThing } });
            mNewThing.clear();
            mIsStarting = false;
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndDisabled();
        ImGui::EndPopup();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void EffectWindow::drawElsewhere(Open& effect)
    {
        CORE_ASSERT(!effect.path.empty());
        if (!effect.isChangedElsewhere)
        {
            return;
        }
        ImGui::TextColored(WARNING_COLOR, "Another program saved this too, while you had changes here.");
        ImGui::SameLine();
        if (ImGui::SmallButton("Use That One"))
        {
            tell(getEffects().takeOther(effect));
        }
        ImGui::SameLine();
        if (ImGui::SmallButton("Keep Mine") && effect.isChangedElsewhere)
        {
            EffectFiles::keepOwn(effect);
        }
        CORE_ASSERT(getEffects().find(effect.path) == &effect);
    }

    void EffectWindow::readKeys(Open& effect)
    {
        EffectDraft& draft = effect.draft;
        if (!mHasFocus || ImGui::GetIO().WantTextInput || ImGui::GetActiveID() != 0)
        {
            return;
        }
        if (isPressed(ImGuiMod_Ctrl | ImGuiKey_S) && !draft.isSaved())
        {
            useLater("effect save", { { "in", effect.path } });
        }
        if (isPressed(ImGuiMod_Ctrl | ImGuiKey_Z, true) && !draft.undo())
        {
            tell(EffectDraft::Done::failure("there's nothing to undo"));
        }
        if ((isPressed(ImGuiMod_Ctrl | ImGuiKey_Y, true) || isPressed(ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_Z, true)) && !draft.redo())
        {
            tell(EffectDraft::Done::failure("there's nothing to do again"));
        }
        isPressed(ImGuiMod_Ctrl | ImGuiKey_D) ? tell(draft.copyLayer(draft.getChosen())) : void();
        isPressed(ImGuiKey_Delete) ? draft.removeLayer(draft.getChosen()) : void();
        isPressed(ImGuiKey_F) ? mPreview.lookAtAll() : void();
        isPressed(ImGuiKey_R) ? mPreview.again() : void();
        CORE_ASSERT(getEffects().find(effect.path) == &effect);
    }
}
