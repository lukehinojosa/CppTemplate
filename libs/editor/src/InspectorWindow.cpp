#include "InspectorWindow.h"

#include <algorithm>
#include <array>
#include <cfloat>
#include <filesystem>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/CameraShader.h>
#include <objects/ComputeShader.h>

#include "Files.h"
#include "Look.h"
#include "Text.h"
#include "editor/Address.h"
#include "editor/Editor.h"
#include "editor/NewComponent.h"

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
        Window(title, title, detail == Detail::ALL ? "The same as the Inspector, with what's usually hidden." : "What's chosen in the scene, with all that it can be set to."), mDetail(detail), mValues([this](std::string_view endings) { return getEditor().findFilesFor(endings); })
    {
    }

    void InspectorWindow::onDraw()
    {
        Edits& edits = getEditor().getChosenEdits();
        GameObject* pObject = !edits.getChosen().empty() ? edits.find(edits.getChosen().back()) : nullptr;
        const std::string event = getEditor().getChosenEvent();
        linkPicked();
        if (pObject == nullptr)
        {
            event.empty() ? ImGui::TextDisabled("Nothing is chosen") : drawChosenEvent(event);
            return;
        }
        ImGui::PushID(objects::writeId(pObject->getId()).c_str()); // So that what's being typed doesn't end up in another
        readOriginal(edits, *pObject);
        drawHeader(edits, *pObject);
        drawPrefab(*pObject);
        drawValues(edits, *pObject, {});
        for (const std::unique_ptr<objects::Component>& pComponent : pObject->getComponents())
        {
            drawComponent(edits, *pObject, *pComponent);
        }
        drawEvents(edits, *pObject);
        drawAdding(edits);
        if (mDetail == Detail::ALL)
        {
            drawFacts(*pObject);
        }
        ImGui::PopID();
        if (!mCommand.empty())
        {
            getEditor().use(std::exchange(mCommand, std::string()), mGiven);
            return; // As those it's from may be other ones now
        }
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

    void InspectorWindow::readOriginal(const Edits& edits, GameObject& object)
    {
        const objects::World& world = object.getWorld();
        if (mOriginal.id == object.getId() && mOriginal.pWorld == &world && mOriginal.version == world.getVersion())
        {
            return;
        }
        mOriginal = { .id = object.getId(), .pWorld = &world, .version = world.getVersion(), .data = {}, .isChanged = false };
        GameObject* pInstance = edits.getChosen().size() == 1 && !getEditor().getPlayer().isPlaying() ? world.findInstance(object) : nullptr;
        if (pInstance != nullptr && !pInstance->isPrefabMissing())
        {
            mOriginal.data = world.findOriginal(object);
            mOriginal.isChanged = world.isChanged(*pInstance);
        }
        CORE_ASSERT(mOriginal.pWorld != nullptr);
    }

    void InspectorWindow::drawPrefab(GameObject& object)
    {
        const GameObject* pInstance = object.getWorld().findInstance(object);
        if (pInstance == nullptr || getEditor().getChosenEdits().getChosen().size() != 1)
        {
            return;
        }
        const std::string path = pInstance->getPrefab();
        const bool isMissing = pInstance->isPrefabMissing();
        CORE_ASSERT(!path.empty());
        const std::string name = std::filesystem::path(path).stem().string();
        const std::string text = isMissing ? path + " is missing" : (pInstance == &object ? "From " : "Part of ") + name;
        ImGui::AlignTextToFramePadding();
        ImGui::PushStyleColor(ImGuiCol_Text, isMissing ? WARNING_COLOR : PREFAB_COLOR);
        ImGui::TextUnformatted(text.c_str());
        ImGui::PopStyleColor();
        ImGui::SetItemTooltip("%s", path.c_str());
        const bool isStill = !getEditor().getPlayer().isPlaying();
        struct Button
        {
            const char* pName;
            const char* pCommand;
            const char* pTip;
            bool isEnabled;
        };
        const std::array<Button, 5> buttons = { {
            { "Card", "thing open", "All that it's made of, to add sounds, effects and the rest", !isMissing },
            { "Open", "prefab open", "Work on the prefab itself", isStill && !isMissing },
            { "Show", "asset show", "Show it in the Project window", !isMissing },
            { "Revert", "prefab revert", "Put all of it back to how the prefab has it, but for its name and where it is", mOriginal.isChanged },
            { "Apply", "prefab apply", "Put what's changed here in the prefab, and so in all others from it", mOriginal.isChanged },
        } };
        for (const Button& button : buttons)
        {
            const float width = ImGui::CalcTextSize(button.pName).x + ImGui::GetStyle().FramePadding.x * 2.0f;
            ImGui::SameLine(0.0f, 4.0f);
            if (ImGui::GetContentRegionAvail().x < width)
            {
                ImGui::NewLine();
            }
            ImGui::BeginDisabled(!button.isEnabled);
            if (ImGui::Button(button.pName))
            {
                mCommand = button.pCommand;
                mGiven = core::Data::makeGroup();
                const bool isOfFile = mCommand == "asset show" || mCommand == "thing open";
                mGiven.set(mCommand == "thing open" ? "name" : isOfFile ? "path" : "object", isOfFile ? path : "#" + objects::writeId(object.getId()));
            }
            ImGui::EndDisabled();
            ImGui::SetItemTooltip("%s", button.pTip);
        }
    }

    void InspectorWindow::drawChangeMenu(const Address& address)
    {
        if (!ImGui::BeginPopupContextItem("##change"))
        {
            return;
        }
        const bool isReverted = ImGui::MenuItem("Revert to the prefab's");
        const bool isApplied = ImGui::MenuItem("Put in the prefab");
        ImGui::EndPopup();
        CORE_ASSERT(!address.value.empty());
        if (isReverted || isApplied)
        {
            mCommand = isReverted ? "prefab revert" : "prefab apply";
            mGiven = core::Data::makeGroup();
            mGiven.set("object", "#" + objects::writeId(mOriginal.id));
            mGiven.set("value", writeAddress(address));
        }
        CORE_ASSERT(!mOriginal.id.isNone());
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
        std::string heading;
        for (const objects::Property& property : values.getAll())
        {
            const bool isInHeader = component.empty() ? property.name == "name" || property.name == "active" : property.name == "on";
            if (!isInHeader && (isShown(*pListed, property) || mDetail == Detail::ALL))
            {
                if (heading != property.hints.heading)
                {
                    heading = property.hints.heading;
                    ImGui::SeparatorText(heading.c_str());
                }
                drawValue(edits, property, { component, std::string(property.name), -1 }, object);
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

    void InspectorWindow::drawValue(Edits& edits, const objects::Property& property, const Address& address, GameObject& object)
    {
        CORE_ASSERT(!address.value.empty());
        ImGui::PushID(property.name.data(), property.name.data() + property.name.size());
        const bool isSame = isSameForAll(edits, address, property.read());
        const float start = ImGui::GetCursorPosX();
        const float labels = ImGui::GetContentRegionAvail().x * LABELS;
        const std::string label = makeLabel(property.name);
        const core::Data original = !mOriginal.data.isNothing() ? findOriginalValue(object, mOriginal.data, address) : core::Data();
        const bool isChanged = !original.isNothing() && original.write(false) != property.read().write(false);
        ImGui::AlignTextToFramePadding();
        ImGui::PushClipRect(ImGui::GetCursorScreenPos(), { ImGui::GetCursorScreenPos().x + labels - 4.0f, ImGui::GetCursorScreenPos().y + ImGui::GetFrameHeight() }, true);
        ImGui::PushStyleColor(ImGuiCol_Text, isChanged ? PREFAB_COLOR : isSame && property.hints.isUsed ? ImGui::GetStyleColorVec4(ImGuiCol_Text) : ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
        ImGui::TextUnformatted(label.c_str());
        ImGui::PopStyleColor();
        ImGui::PopClipRect();
        const char* pNote = isChanged ? "Not what the prefab has. Right click to change that." : isSame ? "" : "Not the same in all of them";
        const std::string help = std::string(property.hints.help) + (property.hints.help.empty() || pNote[0] == '\0' ? "" : "\n") + pNote;
        if (!help.empty() && ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip))
        {
            ImGui::SetTooltip("%s", help.c_str());
        }
        if (isChanged)
        {
            drawChangeMenu(address);
        }
        ImGui::SameLine(start + labels);
        const ValueEditor::Answer answer = mValues.draw(property, object.getWorld());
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
        const objects::Link* pLink = component.as<objects::Link>();
        const std::string title = "        " + (component.isMissing() ? component.getType() + " (its code is missing)" : pLink != nullptr ? nameLink(*pLink) : makeLabel(component.getType())) + "###header";
        if (getEditor().takeShownComponent(component.getId()))
        {
            ImGui::SetNextItemOpen(true);
            ImGui::SetScrollHereY(0.0f);
        }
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
        if (pLink != nullptr)
        {
            drawLink(*pLink);
        }
        if (isOpen)
        {
            drawValues(edits, object, name);
            drawShader(component, name);
        }
        ImGui::PopID();
    }

    void InspectorWindow::drawShader(objects::Component& component, const std::string& name)
    {
        const objects::CameraShader* pOnCamera = component.as<objects::CameraShader>();
        const objects::ComputeShader* pInScene = component.as<objects::ComputeShader>();
        if (pOnCamera == nullptr && pInScene == nullptr)
        {
            return;
        }
        CORE_ASSERT(!name.empty());
        if ((pOnCamera != nullptr ? pOnCamera->file : pInScene->file).empty())
        {
            getEditor().drawShaderStart(pOnCamera != nullptr, name);
        }
        const std::string problem = pInScene != nullptr ? pInScene->getProblem() : std::string();
        if (!problem.empty())
        {
            ImGui::PushStyleColor(ImGuiCol_Text, FAILURE_COLOR);
            ImGui::TextWrapped("Nothing to see yet: %s.", problem.c_str());
            ImGui::PopStyleColor();
        }
        CORE_ASSERT(pOnCamera == nullptr || pInScene == nullptr);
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
        if (chosen.empty() && isComponentName(mSearch))
        {
            const std::string label = std::string(ICON_FA_PLUS "  Write ") + mSearch;
            if (ImGui::Selectable(label.c_str()) || isEntered)
            {
                core::Data given = core::Data::makeGroup();
                given.set("name", mSearch);
                getEditor().use("component new", given);
                ImGui::CloseCurrentPopup();
            }
            ImGui::SetItemTooltip("A new component of that name, in the project's src folder");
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
