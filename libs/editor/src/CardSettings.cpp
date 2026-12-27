#include <algorithm>
#include <array>
#include <string_view>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/Character.h>
#include <objects/Cue.h>
#include <objects/HandChange.h>
#include <objects/MoveNames.h>
#include <objects/UsualEvents.h>
#include <objects/Walker.h>
#include <objects/World.h>

#include "CardWindow.h"
#include "Text.h"
#include "ThingEdits.h"
#include "editor/Editor.h"

// What a thing's behaviours are set to, changed right on its card
namespace editor
{
    namespace
    {
        constexpr std::array<std::string_view, 4> ON_ITS_LINE = { "file", "effect", "when", "playsAtStart" }; // Of a sound or an effect
    }

    objects::GameObject* CardWindow::findShown(const Thing& thing)
    {
        const Library& library = getEditor().getLibrary();
        CORE_ASSERT(!thing.path.empty());
        if (thing.isFile())
        {
            return nullptr; // It has nothing yet that could be set
        }
        if (mpShown == nullptr || mShownPath != thing.path || mShownVersion != library.getVersion())
        {
            mpShown = std::make_unique<objects::World>();
            mShownPath = thing.path;
            mShownVersion = library.getVersion();
            mIsChanged = false;
            if (!library.fill(*mpShown, thing).isOk())
            {
                mpShown = std::make_unique<objects::World>();
            }
        }
        return !mpShown->getRoots().empty() ? mpShown->getRoots().front() : nullptr;
    }

    void CardWindow::drawBehaviour(const Thing& thing, const ThingLine& line)
    {
        const bool isWhole = findShown(thing) != nullptr && !line.component.isNone();
        objects::Object* pFound = isWhole ? mpShown->find(line.component) : nullptr;
        CORE_ASSERT(line.part == Part::BEHAVIOURS);
        const bool isLong = line.address == objects::Walker::TYPE; // Which has more than most want to know
        const float button = ImGui::GetFrameHeight();
        ImGui::SetNextItemAllowOverlap();
        const bool isOpen = pFound != nullptr && ImGui::TreeNodeEx("##settings", (isLong ? 0 : ImGuiTreeNodeFlags_DefaultOpen) | ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_FramePadding, "%s", line.name.c_str());
        const std::string help = describeBehaviour(line.address);
        help.empty() ? void() : ImGui::SetItemTooltip("%s", help.c_str());
        ImGui::SameLine(ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x - button);
        if (ImGui::SmallButton(ICON_FA_XMARK))
        {
            useLater("thing drop", { { "name", thing.path }, { "what", objects::writeId(line.component) } });
        }
        ImGui::SetItemTooltip("Take it away. Ctrl+Z puts it back.");
        if (isOpen)
        {
            CORE_ASSERT(pFound != nullptr);
            drawSettings(thing, line, *pFound);
            ImGui::TreePop();
        }
        else if (!line.about.empty())
        {
            ImGui::TextDisabled("%s", line.about.c_str());
        }
    }

    void CardWindow::drawMore(const Thing& thing, const ThingLine& line)
    {
        objects::Object* pFound = !thing.isFile() && findShown(thing) != nullptr ? mpShown->find(line.component) : nullptr;
        CORE_ASSERT(line.part == Part::SOUNDS || line.part == Part::EFFECTS);
        if (pFound != nullptr && ImGui::TreeNode("##more", "%s", line.part == Part::SOUNDS ? "Volume and Distance" : "Size"))
        {
            CORE_ASSERT(!line.component.isNone());
            drawSettings(thing, line, *pFound);
            ImGui::TreePop();
        }
    }

    void CardWindow::drawSettings(const Thing& thing, const ThingLine& line, objects::Object& component)
    {
        constexpr float LABELS = 0.4f;
        const objects::Properties values = objects::listValues(component);
        CORE_ASSERT(mpShown != nullptr);
        for (const objects::Property& property : values.getAll())
        {
            const bool isElsewhere = line.part != Part::BEHAVIOURS && std::find(ON_ITS_LINE.begin(), ON_ITS_LINE.end(), property.name) != ON_ITS_LINE.end();
            if (property.name == "on" || !property.hints.isUsed || isElsewhere)
            {
                continue;
            }
            ImGui::PushID(property.name.data(), property.name.data() + property.name.size());
            const float start = ImGui::GetCursorPosX();
            const float labels = ImGui::GetContentRegionAvail().x * LABELS;
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(makeLabel(property.name).c_str());
            property.hints.help.empty() ? void() : ImGui::SetItemTooltip("%s", std::string(property.hints.help).c_str());
            const bool isLong = property.isList && property.kind == objects::Property::Kind::TEXT; // What someone says needs all the room
            isLong ? ImGui::Indent() : ImGui::SameLine(start + labels);
            const ValueEditor::Answer answer = mValues.draw(property, *mpShown);
            isLong ? ImGui::Unindent() : void();
            ImGui::PopID();
            if (answer.value.has_value())
            {
                write(property, answer);
                mIsChanged = true;
            }
            if (answer.isLetGo && std::exchange(mIsChanged, false)) // Not while it's being dragged, as that's a file each time
            {
                const Library::Setting setting = { .component = line.component, .value = std::string(property.name), .to = property.read() };
                mLater.emplace_back([this, path = thing.path, setting]() { keepSetting(path, setting); });
            }
        }
        CORE_ASSERT(!line.address.empty());
    }

    void CardWindow::keepSetting(const std::string& path, const Library::Setting& setting)
    {
        const Library::Changed changed = getEditor().getLibrary().set(path, setting);
        CORE_ASSERT(!path.empty());
        changed.isOk() ? void() : engine::logWarning("EDITOR: %s", changed.getError().c_str());
    }

    void CardWindow::write(const objects::Property& property, const ValueEditor::Answer& answer)
    {
        CORE_ASSERT(answer.value.has_value());
        core::Data whole = *answer.value;
        if (answer.axis >= 0) // Only one part of it was changed
        {
            const core::Data now = property.read();
            whole = core::Data::makeList();
            for (std::size_t i = 0; i < now.getCount(); i++)
            {
                whole.add((int)i == answer.axis ? *answer.value : now.at(i));
            }
        }
        if (property.findProblem(whole).empty())
        {
            property.write(whole);
        }
        CORE_ASSERT(!property.name.empty());
    }

    std::vector<std::pair<std::string, std::string>> CardWindow::listMoments(const Thing& thing)
    {
        std::vector<std::pair<std::string, std::string>> moments = { { "All the time", ALWAYS }, { "Once, when it appears", AT_START }, { "When it's told to", WHEN_TOLD } };
        const auto addAll = [&moments](const std::vector<std::string>& cues)
        {
            for (const std::string& cue : cues)
            {
                const auto isSame = [&cue](const std::pair<std::string, std::string>& moment) { return objects::isSameName(moment.second, cue); };
                std::none_of(moments.begin(), moments.end(), isSame) ? (void)moments.emplace_back(describeWhen(cue), cue) : void();
            }
        };
        objects::GameObject* pRoot = findShown(thing);
        std::vector<std::string> cues = pRoot != nullptr ? objects::listCues(*pRoot) : std::vector<std::string>();
        std::stable_sort(cues.begin(), cues.end(), [](const std::string& one, const std::string& other) { return objects::isBehaviourEvent(one) && !objects::isBehaviourEvent(other); });
        addAll(cues);
        if (pRoot != nullptr && pRoot->getInside<objects::Character>() != nullptr)
        {
            addAll({ "footstep", "land" });
            addAll({ objects::getUsualMoves().begin(), objects::getUsualMoves().end() });
        }
        CORE_ASSERT(moments.size() >= 3);
        return moments;
    }
}
