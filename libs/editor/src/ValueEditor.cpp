#include "ValueEditor.h"

#include <algorithm>
#include <array>
#include <cfloat>
#include <cmath>
#include <cstdint>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/World.h>

#include "AssetDrag.h"
#include "Files.h"
#include "Look.h"
#include "Text.h"

namespace editor
{
    using objects::GameObject;
    using objects::Property;

    namespace
    {
        constexpr const char* CHOOSER = "##chooser";
        constexpr double WIDEST_SLIDER = 100.0; // Between its ends. Anything with more has to be dragged to be exact.
        constexpr float NUMBER_SPEED = 0.02f; // For each of the mouse's pixels

        // Such as "%.2f m"
        std::string makeFormat(const Property& property, const char* pNumber)
        {
            CORE_ASSERT(pNumber != nullptr);
            CORE_ASSERT(property.hints.unit.find('%') == std::string_view::npos);
            return property.hints.unit.empty() ? pNumber : std::string(pNumber) + " " + std::string(property.hints.unit);
        }

        bool hasSlider(const Property& property)
        {
            return std::isfinite(property.hints.least) && std::isfinite(property.hints.most) && property.hints.most - property.hints.least <= WIDEST_SLIDER;
        }

        std::string describeTarget(const objects::World& world, const std::string& text, std::string_view none, bool& isGone)
        {
            const objects::Object* pTarget = objects::findIn(world, objects::readId(text));
            isGone = pTarget == nullptr && !text.empty();
            const std::string start = pTarget != nullptr && &pTarget->getWorld() != &world ? std::string(objects::World::GLOBAL_NAME) : std::string();
            return pTarget != nullptr ? start + pTarget->getName() : isGone ? "Gone" : std::string(none);
        }

        // What of an object a reference to that type would be to, or null when it has none
        objects::Object* findWanted(GameObject& object, std::string_view type)
        {
            return type == GameObject::TYPE ? static_cast<objects::Object*>(&object) : object.find(type);
        }

        // Everything in a world that a reference to that type could be to
        void addTargets(const objects::World& world, std::string_view type, const std::string& start, std::vector<std::pair<std::string, std::string>>& options)
        {
            CORE_ASSERT(!type.empty());
            for (GameObject* pObject : world.list())
            {
                if (const objects::Object* pWanted = findWanted(*pObject, type))
                {
                    options.emplace_back(start + pObject->getPath(), objects::writeId(pWanted->getId()));
                }
            }
        }

        // What a list starts with
        core::Data makeFirst(const Property& property)
        {
            using Kind = Property::Kind;
            switch (property.kind)
            {
                case Kind::FLAG: return core::Data(false);
                case Kind::WHOLE: return core::Data(0);
                case Kind::NUMBER: return core::Data(0.0);
                case Kind::CHOICE: return core::Data(std::string(property.hints.choices.front()));
                case Kind::VECTOR2: return objects::writeValue(engine::Vector2{});
                case Kind::VECTOR3: return objects::writeValue(engine::Vector3{});
                case Kind::COLOR: return objects::writeValue(engine::WHITE);
                case Kind::TEXT:
                case Kind::FILE:
                case Kind::REFERENCE:
                case Kind::CELLS: break;
            }
            CORE_ASSERT(property.isList);
            return core::Data(std::string());
        }
    }

    ValueEditor::ValueEditor(FileFinder findFiles) : mFindFiles(std::move(findFiles))
    {
        CORE_ASSERT(mFindFiles != nullptr);
    }

    ValueEditor::Answer ValueEditor::draw(const Property& property, const objects::World& world)
    {
        CORE_ASSERT(property.read != nullptr);
        const core::Data now = property.read();
        return property.isList ? drawList(property, now, world) : drawOne(property, now, world);
    }

    ValueEditor::Answer ValueEditor::drawOne(const Property& property, const core::Data& now, const objects::World& world)
    {
        using Kind = Property::Kind;
        ImGui::SetNextItemWidth(-FLT_MIN);
        switch (property.kind)
        {
            case Kind::FLAG:
            {
                bool isOn = now.getFlag();
                const bool isChanged = ImGui::Checkbox("##value", &isOn);
                return { .value = isChanged ? std::optional<core::Data>(isOn) : std::nullopt, .isLetGo = isChanged };
            }
            case Kind::WHOLE:
            case Kind::NUMBER: return drawNumber(property, now);
            case Kind::VECTOR2:
            case Kind::VECTOR3: return drawVector(property, now);
            case Kind::TEXT: return property.hints.suggest != nullptr ? drawChoosable(now, ICON_FA_CARET_DOWN, property.hints.suggest) : drawText(now);
            case Kind::CHOICE: return drawChoice(property, now);
            case Kind::FILE: return drawFile(property, now);
            case Kind::COLOR: return drawColor(now);
            case Kind::REFERENCE: return drawReference(property, now, world);
            case Kind::CELLS: return {}; // The Tile Painter is for those
        }
        CORE_ASSERT(false);
        return {};
    }

    ValueEditor::Answer ValueEditor::drawNumber(const Property& property, const core::Data& now)
    {
        const bool isWhole = property.kind == Property::Kind::WHOLE;
        const std::string format = makeFormat(property, isWhole ? "%d" : "%.3f");
        const ImGuiSliderFlags flags = ImGuiSliderFlags_AlwaysClamp | ImGuiSliderFlags_NoRoundToFormat;
        CORE_ASSERT(!format.empty());
        CORE_ASSERT(property.hints.least <= property.hints.most);
        Answer answer;
        if (isWhole)
        {
            constexpr double FURTHEST = 1e9;
            int number = (int)now.getWhole();
            const int least = (int)std::max(property.hints.least, -FURTHEST);
            const int most = (int)std::min(property.hints.most, FURTHEST);
            const bool isChanged = hasSlider(property) ? ImGui::SliderInt("##value", &number, least, most, format.c_str(), flags) : ImGui::DragInt("##value", &number, 0.1f, least, most, format.c_str(), flags);
            answer.value = isChanged ? std::optional<core::Data>(number) : std::nullopt;
        }
        else
        {
            float number = (float)now.getNumber();
            const float least = (float)std::max(property.hints.least, (double)-FLT_MAX);
            const float most = (float)std::min(property.hints.most, (double)FLT_MAX);
            const float speed = std::max(NUMBER_SPEED, std::abs(number) * NUMBER_SPEED / 4.0f); // Quicker for larger ones
            const bool isChanged = hasSlider(property) ? ImGui::SliderFloat("##value", &number, least, most, format.c_str(), flags) : ImGui::DragFloat("##value", &number, speed, least, most, format.c_str(), flags);
            answer.value = isChanged ? std::optional<core::Data>(objects::writeValue((double)number)) : std::nullopt;
        }
        answer.isLetGo = ImGui::IsItemDeactivated();
        return answer;
    }

    ValueEditor::Answer ValueEditor::drawVector(const Property& property, const core::Data& now)
    {
        constexpr std::array<const char*, 3> NAMES = { "X", "Y", "Z" };
        const int count = property.kind == Property::Kind::VECTOR2 ? 2 : 3;
        CORE_ASSERT((int)now.getCount() == count);
        const float gap = 4.0f;
        const float letter = ImGui::CalcTextSize("X").x + gap;
        const float width = std::max(8.0f, (ImGui::GetContentRegionAvail().x - gap * (float)(count - 1)) / (float)count - letter);
        CORE_ASSERT(width > 0.0f);
        const float speed = property.hints.unit == "degrees" ? 0.5f : NUMBER_SPEED;
        Answer answer;
        for (int i = 0; i < count; i++)
        {
            ImGui::PushID(i);
            float number = (float)now.at((std::size_t)i).getNumber();
            ImGui::AlignTextToFramePadding();
            ImGui::TextDisabled("%s", NAMES[(std::size_t)i]);
            ImGui::SameLine(0.0f, gap);
            ImGui::SetNextItemWidth(width);
            if (ImGui::DragFloat("##value", &number, speed, 0.0f, 0.0f, "%.3f", ImGuiSliderFlags_NoRoundToFormat))
            {
                answer.value = objects::writeValue((double)number);
                answer.axis = i;
            }
            answer.isLetGo = answer.isLetGo || ImGui::IsItemDeactivated();
            ImGui::PopID();
            if (i + 1 < count)
            {
                ImGui::SameLine(0.0f, gap);
            }
        }
        return answer;
    }

    ValueEditor::Answer ValueEditor::drawChoice(const Property& property, const core::Data& now)
    {
        const std::string text = now.getText();
        CORE_ASSERT(!property.hints.choices.empty());
        Answer answer;
        if (!ImGui::BeginCombo("##value", makeLabel(text).c_str()))
        {
            return answer;
        }
        for (const std::string_view choice : property.hints.choices)
        {
            CORE_ASSERT(!choice.empty());
            if (ImGui::Selectable(makeLabel(choice).c_str(), choice == text))
            {
                answer = { .value = core::Data(std::string(choice)), .isLetGo = true };
            }
        }
        ImGui::EndCombo();
        return answer;
    }

    ValueEditor::Answer ValueEditor::drawColor(const core::Data& now)
    {
        engine::Color color = engine::WHITE;
        CORE_ASSERT(now.getKind() == core::Data::Kind::TEXT);
        objects::readValue(now, color);
        constexpr float MOST = 255.0f;
        std::array<float, 4> parts = { (float)color.r / MOST, (float)color.g / MOST, (float)color.b / MOST, (float)color.a / MOST };
        const ImGuiColorEditFlags flags = ImGuiColorEditFlags_DisplayHex | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_AlphaPreviewHalf;
        Answer answer;
        if (ImGui::ColorEdit4("##value", parts.data(), flags))
        {
            const auto toByte = [](float part) { return (unsigned char)std::lround(std::clamp(part, 0.0f, 1.0f) * MOST); };
            answer.value = objects::writeValue(engine::Color{ toByte(parts[0]), toByte(parts[1]), toByte(parts[2]), toByte(parts[3]) });
        }
        answer.isLetGo = ImGui::IsItemDeactivated();
        CORE_ASSERT(!answer.value.has_value() || !answer.value->getText().empty());
        return answer;
    }

    // Only taken once it has been typed, as half of a file's name isn't one
    ValueEditor::Answer ValueEditor::drawText(const core::Data& now)
    {
        const unsigned int id = ImGui::GetID("##value");
        CORE_ASSERT(id != 0);
        std::string text = mTypedIn == id ? mTyped : now.getText();
        ImGui::InputText("##value", &text);
        Answer answer;
        if (ImGui::IsItemActive())
        {
            mTypedIn = id;
            mTyped = text;
        }
        else if (mTypedIn == id)
        {
            mTypedIn = 0;
            answer.value = text != now.getText() ? std::optional<core::Data>(text) : std::nullopt;
            answer.isLetGo = true;
        }
        CORE_ASSERT(!answer.value.has_value() || answer.isLetGo);
        return answer;
    }

    std::optional<std::string> ValueEditor::drawChooser(const std::vector<std::pair<std::string, std::string>>& options, std::string_view none)
    {
        std::optional<std::string> chosen;
        if (ImGui::IsWindowAppearing())
        {
            mSearch.clear();
            ImGui::SetKeyboardFocusHere();
        }
        ImGui::SetNextItemWidth(300.0f);
        const bool isEntered = ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search", &mSearch, ImGuiInputTextFlags_EnterReturnsTrue);
        if (ImGui::BeginChild("##options", { 300.0f, 240.0f }))
        {
            if (mSearch.empty() && ImGui::Selectable(std::string(none).c_str()))
            {
                chosen = std::string();
            }
            bool isFirst = true;
            for (std::size_t i = 0; i < options.size(); i++)
            {
                if (!hasText(options[i].first, mSearch))
                {
                    continue;
                }
                ImGui::PushID((int)i);
                if (ImGui::Selectable(options[i].first.c_str()) || (isEntered && isFirst))
                {
                    chosen = options[i].second;
                }
                ImGui::PopID();
                isFirst = false;
            }
        }
        ImGui::EndChild();
        if (chosen.has_value())
        {
            ImGui::CloseCurrentPopup();
        }
        CORE_ASSERT(!chosen.has_value() || chosen->empty() || !options.empty());
        return chosen;
    }

    ValueEditor::Answer ValueEditor::drawChoosable(const core::Data& now, const char* pIcon, const std::function<std::vector<std::string>()>& list)
    {
        const float button = ImGui::GetFrameHeight();
        CORE_ASSERT(list != nullptr && pIcon != nullptr);
        ImGui::BeginGroup();
        ImGui::SetNextItemWidth(std::max(8.0f, ImGui::GetContentRegionAvail().x - button - 4.0f));
        Answer answer = drawText(now);
        ImGui::SameLine(0.0f, 4.0f);
        if (ImGui::Button(pIcon, { button, 0.0f }))
        {
            mOptions.clear();
            for (const std::string& option : list())
            {
                mOptions.emplace_back(option, option);
            }
            ImGui::OpenPopup(CHOOSER);
        }
        const bool isOpen = ImGui::BeginPopup(CHOOSER);
        if (isOpen)
        {
            if (const std::optional<std::string> chosen = drawChooser(mOptions, "None"))
            {
                answer = { .value = core::Data(*chosen), .isLetGo = true };
            }
            ImGui::EndPopup();
        }
        ImGui::EndGroup();
        CORE_ASSERT(answer.axis < 0);
        return answer;
    }

    ValueEditor::Answer ValueEditor::drawFile(const Property& property, const core::Data& now)
    {
        CORE_ASSERT(!property.hints.files.empty());
        Answer answer = drawChoosable(now, ICON_FA_FOLDER_OPEN, [this, &property]()
        {
            std::vector<std::string> all = mFindFiles(property.hints.files);
            const std::vector<std::string> others = property.hints.suggest ? property.hints.suggest() : std::vector<std::string>();
            all.insert(all.end(), others.begin(), others.end());
            return all;
        });
        const std::vector<std::string> dragged = getDraggedAssets();
        if (dragged.size() == 1 && hasEnding(dragged.front(), property.hints.files) && ImGui::BeginDragDropTarget())
        {
            if (ImGui::AcceptDragDropPayload(ASSET_PAYLOAD) != nullptr)
            {
                answer = { .value = core::Data(dragged.front()), .isLetGo = true };
            }
            ImGui::EndDragDropTarget();
        }
        CORE_ASSERT(answer.axis < 0);
        return answer;
    }

    ValueEditor::Answer ValueEditor::drawReference(const Property& property, const core::Data& now, const objects::World& world)
    {
        CORE_ASSERT(!property.wants.empty());
        CORE_ASSERT(property.kind == Property::Kind::REFERENCE);
        Answer answer;
        bool isGone = false;
        const std::string label = describeTarget(world, now.getText(), property.hints.none, isGone) + "  (" + std::string(property.wants) + ")";
        ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, { 0.0f, 0.5f });
        ImGui::PushStyleColor(ImGuiCol_Text, isGone ? WARNING_COLOR : ImGui::GetStyleColorVec4(now.getText().empty() ? ImGuiCol_TextDisabled : ImGuiCol_Text));
        const bool isClicked = ImGui::Button((label + "###target").c_str(), { -FLT_MIN, 0.0f });
        ImGui::PopStyleColor();
        ImGui::PopStyleVar();
        if (ImGui::BeginDragDropTarget())
        {
            if (const ImGuiPayload* pPayload = ImGui::AcceptDragDropPayload(OBJECT_PAYLOAD))
            {
                objects::Object* pDropped = objects::findIn(world, objects::Id{ *static_cast<const std::uint64_t*>(pPayload->Data) });
                GameObject* pObject = pDropped != nullptr ? pDropped->as<GameObject>() : nullptr;
                const objects::Object* pWanted = pObject != nullptr ? findWanted(*pObject, property.wants) : nullptr;
                if (pDropped == nullptr)
                {
                    engine::logWarning("EDITOR: something Global can't point at what's in a scene, as that comes and goes");
                }
                answer = { .value = pWanted != nullptr ? std::optional<core::Data>(objects::writeId(pWanted->getId())) : std::nullopt, .isLetGo = true };
            }
            ImGui::EndDragDropTarget();
        }
        if (isClicked)
        {
            mOptions.clear();
            addTargets(world, property.wants, {}, mOptions);
            if (world.getGlobal() != nullptr)
            {
                addTargets(*world.getGlobal(), property.wants, std::string(objects::World::GLOBAL_NAME), mOptions);
            }
            ImGui::OpenPopup(CHOOSER);
        }
        if (ImGui::BeginPopup(CHOOSER))
        {
            if (const std::optional<std::string> chosen = drawChooser(mOptions, property.hints.none))
            {
                answer = { .value = core::Data(*chosen), .isLetGo = true };
            }
            ImGui::EndPopup();
        }
        return answer;
    }

    ValueEditor::Answer ValueEditor::drawList(const Property& property, const core::Data& now, const objects::World& world)
    {
        CORE_ASSERT(property.isList);
        Property one = property;
        one.isList = false;
        core::Data next = core::Data::makeList();
        Answer answer;
        bool isChanged = false;
        const float button = ImGui::GetFrameHeight();
        ImGui::BeginGroup();
        for (std::size_t i = 0; i < now.getCount(); i++)
        {
            ImGui::PushID((int)i);
            const bool isRemoved = ImGui::Button(ICON_FA_MINUS, { button, 0.0f });
            ImGui::SameLine(0.0f, 4.0f);
            const Answer item = drawOne(one, now.at(i), world);
            core::Data value = item.value.has_value() ? *item.value : now.at(i);
            if (item.value.has_value() && item.axis >= 0) // Only one part of it was given
            {
                value = core::Data::makeList();
                for (std::size_t j = 0; j < now.at(i).getCount(); j++)
                {
                    value.add((int)j == item.axis ? *item.value : now.at(i).at(j));
                }
            }
            if (!isRemoved)
            {
                next.add(std::move(value));
            }
            isChanged = isChanged || isRemoved || item.value.has_value();
            answer.isLetGo = answer.isLetGo || isRemoved || item.isLetGo;
            ImGui::PopID();
        }
        if (ImGui::Button(ICON_FA_PLUS, { button, 0.0f }))
        {
            next.add(now.getCount() > 0 ? now.at(now.getCount() - 1) : makeFirst(property));
            isChanged = true;
            answer.isLetGo = true;
        }
        ImGui::EndGroup();
        answer.value = isChanged ? std::optional<core::Data>(std::move(next)) : std::nullopt;
        CORE_ASSERT(answer.axis < 0);
        return answer;
    }
}
