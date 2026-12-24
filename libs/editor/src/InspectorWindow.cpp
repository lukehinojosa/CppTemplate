#include "InspectorWindow.h"

#include <algorithm>
#include <cfloat>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "Files.h"
#include "Look.h"
#include "Text.h"
#include "editor/Address.h"
#include "editor/Editor.h"

namespace editor
{
    using objects::GameObject;

    namespace
    {
        constexpr float LABELS = 0.36f; // Of the width
        constexpr std::size_t MOST_COMPARED = 200; // Of those chosen, when looking at whether they're all the same

        void warn(const Edits::Outcome& outcome)
        {
            if (!outcome.isOk())
            {
                CORE_ASSERT(!outcome.getError().empty());
                engine::logWarning("EDITOR: %s", outcome.getError().c_str());
            }
        }
    }

    InspectorWindow::InspectorWindow(const std::string& title, Detail detail) :
        Window(title, title), mDetail(detail), mValues([this](std::string_view endings) { return findFilesFor(endings); })
    {
    }

    // What the project has itself, and what's beside the built games, which can be from any of them
    std::vector<std::string> InspectorWindow::findFilesFor(std::string_view endings) const
    {
        constexpr const char* ASSETS = "assets/";
        const Project* pProject = getEditor().getProject();
        std::vector<std::string> paths;
        for (const std::string& folder : { pProject != nullptr ? pProject->folder + "/" + ASSETS : std::string(ASSETS), std::string(ASSETS) })
        {
            for (const std::string& file : findFiles(folder, endings))
            {
                const std::string path = ASSETS + file;
                if (std::find(paths.begin(), paths.end(), path) == paths.end())
                {
                    paths.push_back(path);
                }
            }
        }
        CORE_ASSERT(!endings.empty());
        return paths;
    }

    void InspectorWindow::onDraw()
    {
        Edits& edits = getEditor().getEdits();
        GameObject* pObject = !edits.getChosen().empty() ? edits.find(edits.getChosen().back()) : nullptr;
        if (pObject == nullptr)
        {
            ImGui::TextDisabled("Nothing is chosen");
            return;
        }
        ImGui::PushID(objects::writeId(pObject->getId()).c_str()); // So that what's being typed doesn't end up in another
        drawHeader(edits, *pObject);
        drawValues(edits, *pObject, {});
        for (const std::unique_ptr<objects::Component>& pComponent : pObject->getComponents())
        {
            drawComponent(edits, *pObject, *pComponent);
        }
        drawAdding(edits);
        if (mDetail == Detail::ALL)
        {
            drawFacts(*pObject);
        }
        ImGui::PopID();
        if (!mRemoved.empty())
        {
            warn(edits.removeComponent(edits.getChosen(), std::exchange(mRemoved, std::string())));
        }
        if (!mShifted.empty())
        {
            warn(edits.shiftComponent(edits.getChosen().back(), std::exchange(mShifted, std::string()), mShiftedBy));
        }
        CORE_ASSERT(mRemoved.empty());
        CORE_ASSERT(mShifted.empty());
    }

    void InspectorWindow::drawHeader(Edits& edits, GameObject& object)
    {
        const std::size_t count = edits.getChosen().size();
        CORE_ASSERT(count > 0);
        if (getEditor().getPlayer().isPlaying())
        {
            ImGui::TextColored(PLAYING_COLOR, "Changes last until the game stops");
        }
        bool isActive = object.isActive();
        if (ImGui::Checkbox("##active", &isActive))
        {
            warn(edits.set(edits.getChosen(), "active", core::Data(isActive)));
        }
        ImGui::SetItemTooltip("Off, neither it nor anything inside it does or shows anything");
        ImGui::SameLine();
        if (count > 1)
        {
            ImGui::TextDisabled("%d objects. What's changed here changes in all of them.", (int)count);
            return;
        }
        const objects::Properties values = listValues(object);
        const objects::Property* pName = values.find("name");
        if (!CORE_ASSERT(pName != nullptr))
        {
            return;
        }
        ImGui::PushID("name");
        const ValueEditor::Answer answer = mValues.draw(*pName, object.getWorld());
        ImGui::PopID();
        if (answer.value.has_value())
        {
            warn(edits.set(edits.getChosen(), "name", *answer.value));
        }
    }

    void InspectorWindow::drawValues(Edits& edits, GameObject& object, const std::string& component)
    {
        objects::Object* pListed = component.empty() ? static_cast<objects::Object*>(&object) : findComponent(object, component);
        if (!CORE_ASSERT(pListed != nullptr))
        {
            return;
        }
        const objects::Properties values = listValues(*pListed);
        for (const objects::Property& property : values.getAll())
        {
            const bool isInHeader = component.empty() ? property.name == "name" || property.name == "active" : property.name == "on";
            if (!isInHeader && (property.hints.isUsed || mDetail == Detail::ALL))
            {
                drawValue(edits, property, { component, std::string(property.name), -1 }, object.getWorld());
            }
        }
        CORE_ASSERT(edits.getWorld() == &object.getWorld());
    }

    bool InspectorWindow::isSameForAll(const Edits& edits, const Address& address, const core::Data& value)
    {
        const Edits::Ids& ids = edits.getChosen();
        const std::string text = value.write(false);
        CORE_ASSERT(!ids.empty());
        const auto isSame = [&edits, &address, &text](objects::Id id)
        {
            GameObject* pObject = edits.find(id);
            CORE_ASSERT(pObject != nullptr);
            const core::Result<Place> place = pObject != nullptr ? findPlace(*pObject, address) : core::Result<Place>::failure("gone");
            return !place.isOk() || place.getValue().property.read().write(false) == text;
        };
        return ids.size() < 2 || std::all_of(ids.begin(), ids.begin() + (std::ptrdiff_t)std::min(ids.size(), MOST_COMPARED), isSame);
    }

    void InspectorWindow::drawValue(Edits& edits, const objects::Property& property, const Address& address, const objects::World& world)
    {
        CORE_ASSERT(!address.value.empty());
        ImGui::PushID(property.name.data(), property.name.data() + property.name.size());
        const bool isSame = isSameForAll(edits, address, property.read());
        const float start = ImGui::GetCursorPosX();
        const float labels = ImGui::GetContentRegionAvail().x * LABELS;
        const std::string label = makeLabel(property.name);
        ImGui::AlignTextToFramePadding();
        ImGui::PushClipRect(ImGui::GetCursorScreenPos(), { ImGui::GetCursorScreenPos().x + labels - 4.0f, ImGui::GetCursorScreenPos().y + ImGui::GetFrameHeight() }, true);
        ImGui::PushStyleColor(ImGuiCol_Text, isSame && property.hints.isUsed ? ImGui::GetStyleColorVec4(ImGuiCol_Text) : ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
        ImGui::TextUnformatted(label.c_str());
        ImGui::PopStyleColor();
        ImGui::PopClipRect();
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip) && (!property.hints.help.empty() || !isSame))
        {
            const std::string help = std::string(property.hints.help) + (isSame ? "" : property.hints.help.empty() ? "Not the same in all of them" : "\nNot the same in all of them");
            ImGui::SetTooltip("%s", help.c_str());
        }
        ImGui::SameLine(start + labels);
        const ValueEditor::Answer answer = mValues.draw(property, world);
        ImGui::PopID();
        if (answer.value.has_value())
        {
            Address changed = address;
            changed.axis = answer.axis;
            warn(edits.set(edits.getChosen(), writeAddress(changed), *answer.value, true));
        }
        if (answer.isLetGo)
        {
            edits.letGo();
        }
        CORE_ASSERT(answer.axis < 3);
    }

    void InspectorWindow::drawComponent(Edits& edits, GameObject& object, objects::Component& component)
    {
        const std::string name = nameComponent(component);
        CORE_ASSERT(!name.empty());
        CORE_ASSERT(&component.getObject() == &object);
        ImGui::PushID(objects::writeId(component.getId()).c_str());
        ImGui::Spacing();
        const float button = ImGui::GetFrameHeight();
        const float right = ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x;
        const std::string title = "        " + (component.isMissing() ? component.getType() + " (its code is missing)" : makeLabel(component.getType()));
        ImGui::PushStyleColor(ImGuiCol_Text, component.isMissing() ? WARNING_COLOR : ImGui::GetStyleColorVec4(component.isOn() ? ImGuiCol_Text : ImGuiCol_TextDisabled));
        const float place = ImGui::GetCursorPosX() + ImGui::GetTreeNodeToLabelSpacing();
        const bool isOpen = ImGui::CollapsingHeader(title.c_str(), ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_AllowOverlap);
        ImGui::PopStyleColor();
        if (ImGui::BeginPopupContextItem("##menu"))
        {
            drawComponentMenu(component, name);
            ImGui::EndPopup();
        }
        bool isOn = component.isOn();
        ImGui::SameLine(place);
        if (ImGui::Checkbox("##on", &isOn))
        {
            warn(edits.set(edits.getChosen(), name + ".on", core::Data(isOn)));
        }
        ImGui::SameLine(right - button);
        if (ImGui::Button(ICON_FA_ELLIPSIS_VERTICAL, { button, 0.0f }))
        {
            ImGui::OpenPopup("##menu");
        }
        if (isOpen)
        {
            drawValues(edits, object, name);
        }
        ImGui::PopID();
    }

    void InspectorWindow::drawComponentMenu(const objects::Component& component, const std::string& name)
    {
        const GameObject& object = component.getObject();
        CORE_ASSERT(!object.getComponents().empty());
        CORE_ASSERT(!name.empty());
        const bool isFirst = object.getComponents().front().get() == &component;
        const bool isLast = object.getComponents().back().get() == &component;
        if (ImGui::MenuItem("Move up", nullptr, false, !isFirst))
        {
            mShifted = name;
            mShiftedBy = -1;
        }
        if (ImGui::MenuItem("Move down", nullptr, false, !isLast))
        {
            mShifted = name;
            mShiftedBy = 1;
        }
        ImGui::Separator();
        if (ImGui::MenuItem("Remove"))
        {
            mRemoved = name;
        }
    }

    void InspectorWindow::drawAdding(Edits& edits)
    {
        constexpr const char* POPUP = "##components";
        const float width = std::min(220.0f, ImGui::GetContentRegionAvail().x);
        CORE_ASSERT(!edits.getChosen().empty());
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (ImGui::GetContentRegionAvail().x - width) / 2.0f);
        if (ImGui::Button("Add Component", { width, 0.0f }))
        {
            mSearch.clear();
            ImGui::OpenPopup(POPUP);
        }
        if (!ImGui::BeginPopup(POPUP))
        {
            return;
        }
        if (ImGui::IsWindowAppearing())
        {
            ImGui::SetKeyboardFocusHere();
        }
        ImGui::SetNextItemWidth(width);
        const bool isEntered = ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search", &mSearch, ImGuiInputTextFlags_EnterReturnsTrue);
        std::string chosen;
        for (const objects::ComponentType& type : objects::getComponentTypes())
        {
            if (hasText(makeLabel(type.name), mSearch) || hasText(type.name, mSearch))
            {
                const bool isClicked = ImGui::Selectable(makeLabel(type.name).c_str());
                chosen = isClicked || (isEntered && chosen.empty()) ? type.name : chosen;
            }
        }
        if (!chosen.empty())
        {
            warn(edits.addComponent(edits.getChosen(), chosen));
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
        CORE_ASSERT(edits.getWorld() != nullptr);
    }

    void InspectorWindow::drawFacts(GameObject& object) const
    {
        CORE_ASSERT(mDetail == Detail::ALL);
        ImGui::Spacing();
        if (!ImGui::CollapsingHeader("Everything", ImGuiTreeNodeFlags_DefaultOpen))
        {
            return;
        }
        const engine::Vector3 position = object.getWorldPosition();
        ImGui::Text("Path: %s", object.getPath().c_str());
        ImGui::Text("In the world: %.3f, %.3f, %.3f", (double)position.x, (double)position.y, (double)position.z);
        engine::Box box;
        if (object.findBox(box))
        {
            const engine::Vector3 size = box.highest - box.lowest;
            ImGui::Text("Size before its scale: %.3f x %.3f x %.3f", (double)size.x, (double)size.y, (double)size.z);
        }
        std::string text = objects::World::describe(object).write();
        CORE_ASSERT(!text.empty());
        const float lines = (float)std::count(text.begin(), text.end(), '\n') + 2.0f;
        ImGui::InputTextMultiline("##saved", &text, { -FLT_MIN, lines * ImGui::GetTextLineHeight() }, ImGuiInputTextFlags_ReadOnly);
    }
}
