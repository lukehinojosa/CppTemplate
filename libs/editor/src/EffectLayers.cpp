#include <algorithm>
#include <array>
#include <cmath>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <engine/Effects.h>
#include <engine/Tools.h>

#include "EffectWindow.h"
#include "StarterEffects.h"

// What an effect is made of, and when each part of it is there
namespace editor
{
    using engine::EffectDesign;
    using engine::ParticleSettings;

    namespace
    {
        // Halfway through its life, whatever it is by then
        ImU32 findColor(const ParticleSettings& layer, float solid)
        {
            engine::Color color = layer.findColor(0.4f);
            CORE_ASSERT(solid >= 0.0f && solid <= 1.0f);
            return IM_COL32(color.r, color.g, color.b, (int)(solid * 255.0f));
        }

        ImU32 findColor(const EffectDesign& design, int layer, float solid)
        {
            const engine::Color light = design.light.color;
            CORE_ASSERT(layer < (int)design.layers.size());
            return layer == EffectDraft::LIGHT ? IM_COL32(light.r, light.g, light.b, (int)(solid * 255.0f)) : findColor(design.layers[(std::size_t)layer], solid);
        }
    }

    void EffectWindow::drawLayers(EffectDraft& draft)
    {
        const int count = (int)draft.getDesign().layers.size();
        ImGui::SeparatorText("Layers");
        for (int i = 0; i < count && i < (int)draft.getDesign().layers.size(); i++)
        {
            drawLayer(draft, i);
        }
        if (draft.getDesign().light.strength > 0.0f)
        {
            drawLayer(draft, EffectDraft::LIGHT);
        }
        if (ImGui::Button(ICON_FA_PLUS "  Add..."))
        {
            ImGui::OpenPopup("##adding");
        }
        drawAdding(draft);
        ImGui::Spacing();
        drawWhole(draft);
        CORE_ASSERT(draft.getChosen() < (int)draft.getDesign().layers.size());
    }

    void EffectWindow::drawLayer(EffectDraft& draft, int layer)
    {
        const EffectDesign& design = draft.getDesign();
        const bool isLight = layer == EffectDraft::LIGHT;
        const bool isShown = isLight || design.layers[(std::size_t)layer].isShown;
        const std::string name = draft.getName(layer);
        const float high = ImGui::GetFrameHeight();
        ImGui::PushID(layer);
        if (isLight)
        {
            ImGui::Dummy({ high, high });
        }
        else if (ImGui::Button(isShown ? ICON_FA_EYE : ICON_FA_EYE_SLASH, { high, high }))
        {
            tell(draft.set(layer, "shown", !isShown));
        }
        isLight ? void() : ImGui::SetItemTooltip("%s", isShown ? "Leave it out" : "Have it again");
        ImGui::SameLine(0.0f, 4.0f);
        if (mRenamed == layer)
        {
            ImGui::SetNextItemWidth(-1.0f);
            const bool isEntered = ImGui::InputText("##name", &mName, ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AutoSelectAll);
            const bool isLeft = ImGui::IsItemDeactivated();
            isEntered && !mName.empty() ? tell(draft.set(layer, "name", mName)) : void();
            isEntered || isLeft ? (void)(mRenamed = NOT_ONE) : void();
            !isEntered && !isLeft && !ImGui::IsItemActive() ? ImGui::SetKeyboardFocusHere(-1) : void(); // Until it has the keys
            ImGui::PopID();
            return;
        }
        const ImVec2 corner = ImGui::GetCursorScreenPos();
        if (ImGui::Selectable("##layer", draft.getChosen() == layer, ImGuiSelectableFlags_AllowDoubleClick, { 0.0f, high }))
        {
            CORE_ASSERT(layer < (int)design.layers.size());
            (void)draft.choose(layer);
            if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left) && !isLight)
            {
                mRenamed = layer;
                mName = name;
            }
        }
        drawLayerMenu(draft, layer);
        ImDrawList& list = *ImGui::GetWindowDrawList();
        const ImVec2 middle = { corner.x + high * 0.5f, corner.y + high * 0.5f };
        const float half = high * 0.42f;
        const engine::Rectangle part = engine::findUsualPicture(isLight || !isShown ? "glow" : draft.getDesign().layers.size() > (std::size_t)layer ? design.layers[(std::size_t)layer].picture : "glow");
        list.AddRectFilled({ middle.x - half, middle.y - half }, { middle.x + half, middle.y + half }, IM_COL32(24, 26, 30, 255), 3.0f);
        if (isLight)
        {
            list.AddText({ middle.x - ImGui::CalcTextSize(ICON_FA_LIGHTBULB).x * 0.5f, middle.y - ImGui::GetTextLineHeight() * 0.5f }, findColor(design, layer, 1.0f), ICON_FA_LIGHTBULB);
        }
        else if (mPictures.isLoaded() && layer < (int)design.layers.size())
        {
            list.AddImage((ImTextureID)mPictures.getHandle().id, { middle.x - half, middle.y - half }, { middle.x + half, middle.y + half }, { part.x, part.y }, { part.x + part.width, part.y + part.height }, findColor(design, layer, isShown ? 1.0f : 0.3f));
        }
        list.AddText({ corner.x + high + 6.0f, corner.y + (high - ImGui::GetTextLineHeight()) * 0.5f }, ImGui::GetColorU32(isShown ? ImGuiCol_Text : ImGuiCol_TextDisabled), name.c_str());
        ImGui::PopID();
    }

    void EffectWindow::drawLayerMenu(EffectDraft& draft, int layer)
    {
        if (!ImGui::BeginPopupContextItem("##menu"))
        {
            return;
        }
        CORE_ASSERT(layer >= EffectDraft::LIGHT);
        const bool isLight = layer == EffectDraft::LIGHT;
        if (!isLight && ImGui::MenuItem("Rename"))
        {
            mRenamed = layer;
            mName = draft.getName(layer);
        }
        if (!isLight && ImGui::MenuItem("Another Like It", "Ctrl+D"))
        {
            mLater.emplace_back([this, &draft, layer]() { tell(draft.copyLayer(layer)); });
        }
        if (ImGui::MenuItem("Remove", "Delete"))
        {
            mLater.emplace_back([&draft, layer]() { draft.removeLayer(layer); });
        }
        ImGui::EndPopup();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void EffectWindow::drawAdding(EffectDraft& draft)
    {
        if (!ImGui::BeginPopup("##adding"))
        {
            return;
        }
        const bool isFull = draft.getDesign().layers.size() >= engine::Effects::MOST_LAYERS;
        isFull ? ImGui::TextDisabled("There's room for %zu layers", engine::Effects::MOST_LAYERS) : ImGui::TextDisabled("What should there be more of?");
        ImGui::BeginDisabled(isFull);
        for (const StarterLayer& each : listStarterLayers())
        {
            if (ImGui::MenuItem(each.pLabel))
            {
                tell(draft.addLayer(readStarter(each)));
            }
        }
        ImGui::EndDisabled();
        ImGui::Separator();
        if (ImGui::MenuItem("Light on what's around it", nullptr, false, draft.getDesign().light.strength <= 0.0f))
        {
            tell(draft.set(EffectDraft::LIGHT, "strength", 3.0));
            (void)draft.choose(EffectDraft::LIGHT);
        }
        ImGui::EndPopup();
        CORE_ASSERT(draft.getDesign().layers.size() <= engine::Effects::MOST_LAYERS);
    }

    void EffectWindow::drawWhole(EffectDraft& draft)
    {
        constexpr float LEAST = 0.2f;
        constexpr float MOST = 5.0f;
        ImGui::SeparatorText("All of it");
        const EffectDraft::Whole before = mWhole;
        bool isHeld = false;
        const auto slide = [&isHeld](const char* pLabel, float& value, float least, float most, const char* pFormat, const char* pHelp)
        {
            ImGui::PushID(pLabel);
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(pLabel);
            ImGui::SameLine(72.0f);
            ImGui::SetNextItemWidth(-1.0f);
            ImGui::SliderFloat("##value", &value, least, most, pFormat, (least > 0.0f ? ImGuiSliderFlags_Logarithmic : ImGuiSliderFlags_None) | ImGuiSliderFlags_NoInput);
            isHeld = isHeld || ImGui::IsItemActive();
            ImGui::SetItemTooltip("%s", pHelp);
            ImGui::PopID();
        };
        slide("Size", mWhole.size, LEAST, MOST, "%.2f x", "How large all of it is, and how far it goes");
        slide("Speed", mWhole.speed, LEAST, MOST, "%.2f x", "How quickly all of it happens");
        slide("Many", mWhole.many, LEAST, MOST, "%.2f x", "How many there are of everything");
        slide("Colour", mWhole.hue, -180.0f, 180.0f, "%.0f", "Turns every colour, from red over yellow and green to blue");
        const bool isChanged = before.size != mWhole.size || before.speed != mWhole.speed || before.many != mWhole.many || before.hue != mWhole.hue;
        if (isChanged)
        {
            mBase = mBase.has_value() ? mBase : std::optional(draft.getDesign());
            draft.change(EffectDraft::resize(*mBase, mWhole), "All of It", mGesture);
        }
        if (!isHeld && !isChanged)
        {
            mBase.reset();
            mWhole = {}; // Back to the middle, to go on from what there is now
        }
        bool isFull = draft.getDesign().startsFull;
        if (draft.getDesign().isLasting() && ImGui::Checkbox("There from the start", &isFull))
        {
            EffectDesign next = draft.getDesign();
            next.startsFull = isFull;
            draft.change(std::move(next), "There From the Start");
        }
        draft.getDesign().isLasting() ? ImGui::SetItemTooltip("As if it had been going for a while already, such as rain") : void();
        CORE_ASSERT(mWhole.size > 0.0f);
    }

    void EffectWindow::dragTime(EffectDraft& draft, int layer, float seconds)
    {
        constexpr float LEAST = 0.05f;
        const float now = std::max(mHeld.from + seconds, mHeld.isEnd ? LEAST : 0.0f);
        const double tidy = std::round((double)now * 100.0) / 100.0;
        CORE_ASSERT(layer >= EffectDraft::LIGHT);
        tell(draft.set(layer, mHeld.isEnd ? "seconds" : "delay", tidy, mGesture));
        CORE_ASSERT(tidy >= 0.0);
    }

    void EffectWindow::drawTime(EffectDraft& draft, int layer, float left, float wide, float whole)
    {
        constexpr float EDGE = 7.0f; // Pixels at the end of a bar that change how long it is
        constexpr float DOT = 5.0f;
        const EffectDesign& design = draft.getDesign();
        const bool isLight = layer == EffectDraft::LIGHT;
        const ParticleSettings* pLayer = isLight ? nullptr : &design.layers[(std::size_t)layer];
        const float delay = isLight ? design.light.delay : pLayer->delay;
        const bool goesOn = !mPreview.way.isOnce && design.isLasting() && (isLight || pLayer->rate > 0.0f);
        const bool hasEnd = !goesOn && (isLight || pLayer->rate > 0.0f);
        const float seconds = goesOn ? whole : isLight ? design.light.seconds : pLayer->rate > 0.0f ? pLayer->seconds : 0.0f;
        const float scale = wide / whole;
        const float high = ImGui::GetFrameHeight();
        const ImVec2 row = { left, ImGui::GetCursorScreenPos().y };
        const float from = left + delay * scale;
        const float to = std::min(from + seconds * scale, left + wide);
        const float gone = std::min(to + (isLight ? 0.0f : pLayer->life.high * scale), left + wide);
        CORE_ASSERT(whole > 0.0f && wide > 0.0f);
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(draft.getName(layer).c_str());
        ImGui::SetCursorScreenPos({ std::max(from - DOT, left), row.y });
        ImGui::PushID(layer);
        ImGui::InvisibleButton("##bar", { std::max(to - from, 0.0f) + DOT * 2.0f, high });
        const bool isAtEnd = hasEnd && ImGui::GetIO().MousePos.x > to - EDGE;
        if (ImGui::IsItemActivated())
        {
            mHeld = { .layer = layer, .isEnd = isAtEnd, .from = isAtEnd ? seconds : delay };
            (void)draft.choose(layer);
        }
        const bool isEnd = ImGui::IsItemActive() ? mHeld.isEnd : isAtEnd;
        if (ImGui::IsItemHovered() || ImGui::IsItemActive())
        {
            ImGui::SetMouseCursor(isEnd ? ImGuiMouseCursor_ResizeEW : ImGuiMouseCursor_Hand);
        }
        ImGui::IsItemActive() ? void() : ImGui::SetItemTooltip("%s", hasEnd ? "Drag it to begin later, or its end for it to go on longer" : "Drag it to begin later");
        if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left, 1.0f))
        {
            dragTime(draft, layer, ImGui::GetMouseDragDelta(ImGuiMouseButton_Left, 1.0f).x / scale);
        }
        ImGui::PopID();
        ImDrawList& list = *ImGui::GetWindowDrawList();
        const float top = row.y + 3.0f;
        const float bottom = row.y + high - 3.0f;
        list.AddRectFilled({ left, top }, { left + wide, bottom }, ImGui::GetColorU32(ImGuiCol_FrameBg, 0.5f), 3.0f);
        list.AddRectFilledMultiColor({ to, top }, { gone, bottom }, findColor(design, layer, 0.4f), findColor(design, layer, 0.0f), findColor(design, layer, 0.0f), findColor(design, layer, 0.4f));
        to > from ? list.AddRectFilled({ from, top }, { to, bottom }, findColor(design, layer, 0.75f), 3.0f) : void();
        if (pLayer != nullptr && pLayer->burst > 0)
        {
            const ImVec2 middle = { std::max(from, left + DOT), (top + bottom) * 0.5f };
            list.AddCircleFilled(middle, DOT, findColor(design, layer, 1.0f));
            list.AddCircle(middle, DOT, IM_COL32(20, 20, 20, 200));
        }
        ImGui::SetCursorScreenPos({ ImGui::GetWindowPos().x - ImGui::GetScrollX(), row.y + ImGui::GetFrameHeightWithSpacing() });
    }

    void EffectWindow::drawTimes(EffectDraft& draft)
    {
        constexpr float NAMES = 92.0f;
        constexpr float ROOM = 1.15f;
        const EffectDesign& design = draft.getDesign();
        const float left = ImGui::GetCursorScreenPos().x + NAMES;
        const float wide = std::max(40.0f, ImGui::GetContentRegionAvail().x - NAMES - 6.0f);
        const float top = ImGui::GetCursorScreenPos().y;
        const bool isHeld = ImGui::IsMouseDown(ImGuiMouseButton_Left) && mHeld.top > 0.0f && mHeld.stop < 0;
        const float whole = isHeld ? mHeld.top : std::max(design.getSeconds() * ROOM, 0.25f); // Not while it's dragged, as it would run away from the mouse
        const bool goesOn = !mPreview.way.isOnce && design.isLasting();
        ImGui::AlignTextToFramePadding();
        ImGui::TextDisabled("When");
        const float line = ImGui::GetFrameHeightWithSpacing();
        ImDrawList& list = *ImGui::GetWindowDrawList();
        const float step = whole > 8.0f ? 2.0f : whole > 3.0f ? 1.0f : whole > 1.2f ? 0.5f : whole > 0.5f ? 0.2f : 0.1f;
        for (int i = 0; (float)i * step <= whole; i++) // Bounded: the steps are larger when it's longer
        {
            const float at = left + (float)i * step / whole * wide;
            const std::string text = engine::format(step < 1.0f ? "%.1f" : "%.0f", (double)((float)i * step)) + (i == 0 ? " s" : "");
            list.AddText({ at + 2.0f, top + 3.0f }, ImGui::GetColorU32(ImGuiCol_TextDisabled), text.c_str());
        }
        ImGui::SetCursorScreenPos({ ImGui::GetWindowPos().x, top + line });
        const float before = mHeld.top;
        for (int i = 0; i < (int)design.layers.size(); i++)
        {
            drawTime(draft, i, left, wide, whole);
        }
        design.light.strength > 0.0f ? drawTime(draft, EffectDraft::LIGHT, left, wide, whole) : void();
        mHeld.top = isHeld ? before : ImGui::IsMouseDown(ImGuiMouseButton_Left) && ImGui::IsAnyItemActive() ? whole : 0.0f;
        const float age = goesOn ? std::fmod(mPreview.getAge(), whole) : std::min(mPreview.getAge(), whole);
        const float at = left + age / whole * wide;
        list.AddLine({ at, top + line - 4.0f }, { at, ImGui::GetCursorScreenPos().y - 2.0f }, ImGui::GetColorU32(ImGuiCol_Text, 0.6f));
        ImGui::Dummy({ 1.0f, 1.0f });
        CORE_ASSERT(whole > 0.0f);
    }
}
