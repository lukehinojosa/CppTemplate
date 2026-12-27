#include <algorithm>
#include <array>
#include <cmath>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>

#include "AssetDrag.h"
#include "EffectWindow.h"
#include "Files.h"
#include "Text.h"
#include "editor/Editor.h"
#include "editor/FileFacts.h"

// The settings of the layer that's chosen in the Effect Editor
namespace editor
{
    using engine::ParticlePlace;
    using engine::ParticleSettings;

    namespace
    {
        constexpr ImVec4 CHOSEN = { 0.20f, 0.42f, 0.74f, 1.0f };
        constexpr float NAMES = 88.0f; // Where the settings begin, after what they're called
        constexpr std::size_t MOST_STOPS = 12;

        void startRow(const char* pLabel)
        {
            CORE_ASSERT(pLabel != nullptr);
            ImGui::PushID(pLabel);
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(pLabel);
            ImGui::SameLine(NAMES);
            ImGui::SetNextItemWidth(-1.0f);
        }

        // With what it's for, as the commands say it
        void endRow(const char* pHelp)
        {
            CORE_ASSERT(pHelp != nullptr);
            ImGui::SetItemTooltip("%s", pHelp);
            ImGui::PopID();
        }

        const char* findHelp(const char* pName, bool isLight)
        {
            const engine::EffectValue<ParticleSettings>* pValue = isLight ? nullptr : engine::findParticleValue(pName);
            const engine::EffectValue<engine::EffectLight>* pLit = isLight ? engine::findLightValue(pName) : nullptr;
            CORE_ASSERT(pValue != nullptr || pLit != nullptr);
            return pValue != nullptr ? pValue->pHelp : pLit != nullptr ? pLit->pHelp : "";
        }

        double tidy(float number)
        {
            constexpr double PLACES = 1000.0;
            CORE_ASSERT(std::isfinite(number));
            return std::round((double)number * PLACES) / PLACES;
        }

        ImVec4 show(engine::Color color)
        {
            constexpr float MOST = 255.0f;
            return { (float)color.r / MOST, (float)color.g / MOST, (float)color.b / MOST, (float)color.a / MOST };
        }

        engine::Color read(const std::array<float, 4>& color)
        {
            const auto part = [](float share) { return (unsigned char)std::lround(std::clamp(share, 0.0f, 1.0f) * 255.0f); };
            return { part(color[0]), part(color[1]), part(color[2]), part(color[3]) };
        }

        core::Data write(const std::vector<engine::ParticleColor>& colors)
        {
            core::Data list = core::Data::makeList();
            for (const engine::ParticleColor& stop : colors)
            {
                core::Data& written = list.add(core::Data::makeGroup());
                written.set("at", tidy(stop.at));
                written.set("color", engine::writeColor(stop.color));
            }
            CORE_ASSERT(list.getCount() == colors.size());
            return list;
        }

        core::Data write(const std::vector<engine::ParticleGrowth>& sizes)
        {
            core::Data list = core::Data::makeList();
            for (const engine::ParticleGrowth& stop : sizes)
            {
                core::Data& written = list.add(core::Data::makeGroup());
                written.set("at", tidy(stop.at));
                written.set("times", tidy(stop.times));
            }
            CORE_ASSERT(list.getCount() == sizes.size());
            return list;
        }

        // Between its neighbours, so that they stay in the order they come
        template<typename T> float keepBetween(const std::vector<T>& stops, std::size_t which, float at)
        {
            constexpr float GAP = 0.01f;
            const float low = which == 0 ? 0.0f : stops[which - 1].at + GAP;
            const float high = which + 1 >= stops.size() ? 1.0f : stops[which + 1].at - GAP;
            CORE_ASSERT(which < stops.size());
            return std::clamp(at, std::min(low, high), std::max(low, high));
        }
    }

    void EffectWindow::set(EffectDraft& draft, const char* pName, const core::Data& given)
    {
        CORE_ASSERT(pName != nullptr);
        tell(draft.set(draft.getChosen(), pName, given, mGesture));
    }

    void EffectWindow::editNumber(EffectDraft& draft, const char* pName, const char* pLabel, float value, float low, float high, const char* pFormat)
    {
        const bool isTurn = high >= 180.0f || low < 0.0f;
        const bool isWhole = pFormat[1] == 'd';
        int whole = (int)std::lround(value);
        bool isChanged = false;
        CORE_ASSERT(low < high);
        startRow(pLabel);
        if (isWhole)
        {
            isChanged = ImGui::SliderInt("##value", &whole, (int)low, (int)high, pFormat, ImGuiSliderFlags_Logarithmic);
        }
        else
        {
            isChanged = ImGui::SliderFloat("##value", &value, low, high, pFormat, isTurn || high <= 1.0f ? ImGuiSliderFlags_None : ImGuiSliderFlags_Logarithmic); // Typed ones can go past the ends
        }
        endRow(findHelp(pName, draft.getChosen() == EffectDraft::LIGHT));
        isChanged ? set(draft, pName, isWhole ? core::Data((double)whole) : core::Data(tidy(value))) : void();
    }

    void EffectWindow::editRange(EffectDraft& draft, const char* pName, const char* pLabel, engine::ParticleRange value, float step, const char* pFormat)
    {
        constexpr float QUICKER = 0.02f; // Of what it is, so that small ones can be changed as well
        const float speed = std::max(step, value.high * QUICKER);
        CORE_ASSERT(value.low <= value.high);
        startRow(pLabel);
        const std::string last = std::string("to ") + pFormat;
        const bool isChanged = ImGui::DragFloatRange2("##value", &value.low, &value.high, speed * 0.25f, 0.0f, 100000.0f, pFormat, last.c_str(), ImGuiSliderFlags_NoRoundToFormat);
        endRow((std::string(findHelp(pName, false)) + ". Each has its own, from the one to the other. Drag them, or double-click to type.").c_str());
        if (isChanged)
        {
            core::Data range = core::Data::makeList();
            range.add(tidy(std::min(value.low, value.high)));
            range.add(tidy(std::max(value.low, value.high)));
            set(draft, pName, range);
        }
    }

    void EffectWindow::editFlag(EffectDraft& draft, const char* pName, const char* pLabel, bool isOn)
    {
        CORE_ASSERT(pLabel != nullptr);
        if (ImGui::Checkbox(pLabel, &isOn))
        {
            set(draft, pName, isOn);
        }
        ImGui::SetItemTooltip("%s", findHelp(pName, false));
    }

    void EffectWindow::editChoice(EffectDraft& draft, const char* pName, const char* pLabel, std::size_t chosen, std::initializer_list<std::pair<const char*, const char*>> choices)
    {
        std::size_t index = 0;
        CORE_ASSERT(chosen < choices.size());
        startRow(pLabel);
        ImGui::BeginGroup();
        const float wide = (ImGui::GetContentRegionAvail().x - 3.0f * (float)(choices.size() - 1)) / (float)choices.size();
        for (const std::pair<const char*, const char*>& choice : choices)
        {
            index > 0 ? ImGui::SameLine(0.0f, 3.0f) : void();
            ImGui::PushStyleColor(ImGuiCol_Button, index == chosen ? CHOSEN : ImGui::GetStyleColorVec4(ImGuiCol_FrameBg));
            const bool isPressed = ImGui::Button(choice.first, { wide, 0.0f });
            ImGui::PopStyleColor();
            isPressed ? set(draft, pName, std::string(choice.second)) : void();
            index++;
        }
        ImGui::EndGroup();
        endRow(findHelp(pName, false));
    }

    void EffectWindow::drawPanel(EffectDraft& draft)
    {
        const int chosen = draft.getChosen();
        if (chosen == EffectDraft::LIGHT)
        {
            draft.getDesign().light.strength > 0.0f || !draft.getDesign().layers.empty() ? drawLight(draft) : ImGui::TextDisabled("Press Add... for something to see");
            return;
        }
        const Layer layer = draft.getDesign().layers[(std::size_t)chosen]; // As it was before this frame's changes
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { ImGui::GetStyle().ItemSpacing.x, 4.0f });
        ImGui::PushID(chosen);
        ImGui::SeparatorText("How it looks");
        drawLooks(draft, layer);
        ImGui::SeparatorText("How many, and how long");
        drawMany(draft, layer);
        ImGui::SeparatorText("Where from");
        drawPlace(draft, layer);
        ImGui::SeparatorText("How it moves");
        drawMovement(draft, layer);
        ImGui::PopID();
        ImGui::PopStyleVar();
        CORE_ASSERT(chosen >= 0);
    }

    void EffectWindow::drawLight(EffectDraft& draft)
    {
        const engine::EffectLight light = draft.getDesign().light;
        std::array<float, 3> color = { (float)light.color.r / 255.0f, (float)light.color.g / 255.0f, (float)light.color.b / 255.0f };
        ImGui::SeparatorText("What it shines on");
        editNumber(draft, "strength", "Strength", light.strength, 0.0f, 100.0f, "%.1f");
        startRow("Colour");
        if (ImGui::ColorEdit3("##value", color.data(), ImGuiColorEditFlags_NoInputs))
        {
            set(draft, "color", engine::writeColor(read({ color[0], color[1], color[2], 1.0f })));
        }
        endRow("What colour it shines in");
        editNumber(draft, "reach", "Reaches", light.reach, 0.1f, 50.0f, "%.1f m");
        editNumber(draft, "height", "Height", light.height, -2.0f, 5.0f, "%.2f m");
        editNumber(draft, "flicker", "Flickers", light.flicker, 0.0f, 1.0f, "%.2f");
        if (mPreview.way.isOnce || !draft.getDesign().isLasting())
        {
            editNumber(draft, "seconds", "Fades over", light.seconds, 0.01f, 10.0f, "%.2f s");
        }
        ImGui::Spacing();
        if (!mPreview.way.isDark)
        {
            ImGui::TextDisabled("Press Dark to see more of it");
        }
        CORE_ASSERT(light.reach > 0.0f);
    }

    void EffectWindow::drawLooks(EffectDraft& draft, const Layer& layer)
    {
        CORE_ASSERT(!layer.colors.empty() && !layer.sizes.empty());
        drawPictures(draft, layer);
        editChoice(draft, "glowing", "It", layer.isGlowing ? 0 : 1, { { "Shines", "true" }, { "Covers", "false" } });
        drawColors(draft, layer);
        drawSizes(draft, layer);
        editNumber(draft, "fadeIn", "Fades in", layer.fadeIn, 0.0f, 1.0f, "%.2f of its life");
        editNumber(draft, "fadeOut", "Fades out", layer.fadeOut, 0.0f, 1.0f, "%.2f of its life");
        editNumber(draft, "shade", "In the shade", layer.shade, 0.0f, 1.0f, "%.2f darker");
    }

    void EffectWindow::drawPictures(EffectDraft& draft, const Layer& layer)
    {
        constexpr float SIDE = 34.0f;
        constexpr float GAP = 3.0f;
        const float right = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x;
        const std::span<const std::string_view> usual = engine::listUsualPictures();
        bool isOwn = true;
        for (const std::string_view name : usual)
        {
            const engine::Rectangle part = engine::findUsualPicture(name);
            const bool isChosen = layer.picture == name;
            isOwn = isOwn && !isChosen;
            ImGui::PushID(name.data(), name.data() + name.size());
            ImGui::PushStyleColor(ImGuiCol_Button, isChosen ? CHOSEN : ImVec4{ 0.09f, 0.10f, 0.12f, 1.0f });
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, { 2.0f, 2.0f });
            const bool isPressed = ImGui::ImageButton("##picture", (ImTextureID)mPictures.getHandle().id, { SIDE - 4.0f, SIDE - 4.0f }, { part.x, part.y }, { part.x + part.width, part.y + part.height });
            ImGui::PopStyleVar();
            ImGui::PopStyleColor();
            ImGui::SetItemTooltip("%s", startLarge(std::string(name)).c_str());
            ImGui::PopID();
            isPressed ? set(draft, "picture", std::string(name)) : void();
            ImGui::GetItemRectMax().x + GAP + SIDE < right ? ImGui::SameLine(0.0f, GAP) : void();
        }
        ImGui::NewLine();
        const std::string label = isOwn && !layer.picture.empty() ? EffectFiles::getName(layer.picture) + "###own" : std::string("Use a Drawing...###own");
        ImGui::PushStyleColor(ImGuiCol_Button, isOwn ? CHOSEN : ImGui::GetStyleColorVec4(ImGuiCol_Button));
        ImGui::Button(label.c_str()) ? ImGui::OpenPopup("##drawings") : void();
        ImGui::PopStyleColor();
        ImGui::SetItemTooltip("%s", isOwn ? layer.picture.c_str() : "One of the project's, or drop one here");
        const std::vector<std::string> dragged = getDraggedAssets();
        if (dragged.size() == 1 && FileFacts::findSort(dragged.front()) == FileFacts::Sort::PICTURE && ImGui::BeginDragDropTarget())
        {
            ImGui::AcceptDragDropPayload(ASSET_PAYLOAD) != nullptr ? set(draft, "picture", dragged.front()) : void();
            ImGui::EndDragDropTarget();
        }
        drawChoosing(draft);
        if (isOwn && Drawings::canOpen(layer.picture))
        {
            ImGui::SameLine();
            ImGui::Button("Draw on It") ? useLater("drawing open", { { "path", layer.picture } }) : void();
        }
        if (isOwn)
        {
            editChoice(draft, "frames", "Its frames", (std::size_t)layer.frames, { { "Once", "life" }, { "Round", "speed" }, { "One each", "any" } });
        }
        CORE_ASSERT(!usual.empty());
    }

    void EffectWindow::drawChoosing(EffectDraft& draft)
    {
        ImGui::SetNextWindowSize({ 320.0f, 300.0f });
        if (!ImGui::BeginPopup("##drawings"))
        {
            return;
        }
        if (ImGui::IsWindowAppearing())
        {
            mSearch.clear();
            ImGui::SetKeyboardFocusHere();
        }
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search the project's drawings", &mSearch);
        if (ImGui::Selectable(ICON_FA_PENCIL "  Draw a new one..."))
        {
            useLater("drawing start", {});
        }
        ImGui::BeginChild("##files");
        for (const ProjectFiles::Entry& entry : getEditor().getFiles().getAll())
        {
            const bool isWanted = !entry.isFolder && ProjectFiles::isAsset(entry.path) && FileFacts::findSort(entry.path) == FileFacts::Sort::PICTURE && hasText(entry.path, mSearch);
            if (isWanted && ImGui::Selectable(entry.path.substr(std::string_view(ProjectFiles::ASSETS).size() + 1).c_str()))
            {
                set(draft, "picture", entry.path);
                ImGui::CloseCurrentPopup();
            }
        }
        ImGui::EndChild();
        ImGui::EndPopup();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    bool EffectWindow::drawColorStops(std::vector<engine::ParticleColor>& colors, ImVec2 corner, float wide)
    {
        constexpr float HALF = 6.0f;
        const std::vector<engine::ParticleColor> shown = colors;
        const float pointed = std::clamp((ImGui::GetIO().MousePos.x - corner.x) / wide, 0.0f, 1.0f);
        ImDrawList& list = *ImGui::GetWindowDrawList();
        bool isChanged = false;
        CORE_ASSERT(!shown.empty() && wide > 0.0f);
        for (int i = 0; i < (int)shown.size() && !isChanged; i++)
        {
            const float at = corner.x + shown[(std::size_t)i].at * wide;
            ImGui::PushID(i);
            ImGui::SetCursorScreenPos({ at - HALF, corner.y });
            ImGui::InvisibleButton("##stop", { HALF * 2.0f, HALF * 2.2f });
            ImGui::IsItemActive() ? void() : ImGui::SetItemTooltip("Click to change it below, and drag it for when that is. Right-click takes it away.");
            mColor = ImGui::IsItemActivated() ? i : mColor;
            if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left, 2.0f))
            {
                colors[(std::size_t)i].at = keepBetween(colors, (std::size_t)i, pointed);
                isChanged = true;
            }
            else if (ImGui::IsItemClicked(ImGuiMouseButton_Right) && colors.size() > 1)
            {
                colors.erase(colors.begin() + i);
                mColor = std::max(0, mColor - (mColor >= i ? 1 : 0));
                isChanged = true;
            }
            engine::Color solid = shown[(std::size_t)i].color;
            solid.a = 255;
            const std::array<ImVec2, 5> shape = { { { at, corner.y }, { at + HALF, corner.y + HALF }, { at + HALF, corner.y + HALF * 2.2f }, { at - HALF, corner.y + HALF * 2.2f }, { at - HALF, corner.y + HALF } } };
            list.AddConvexPolyFilled(shape.data(), (int)shape.size(), ImGui::ColorConvertFloat4ToU32(show(solid)));
            list.AddPolyline(shape.data(), (int)shape.size(), mColor == i ? IM_COL32_WHITE : IM_COL32(110, 114, 120, 255), ImDrawFlags_Closed, mColor == i ? 2.0f : 1.0f);
            ImGui::PopID();
        }
        CORE_ASSERT(!colors.empty());
        return isChanged;
    }

    void EffectWindow::drawColors(EffectDraft& draft, const Layer& layer)
    {
        constexpr float HIGH = 20.0f;
        constexpr float HALF = 6.0f; // Of what's dragged
        constexpr int STEPS = 48;
        std::vector<engine::ParticleColor> colors = layer.colors;
        const ImVec2 low = ImGui::GetCursorScreenPos();
        const float wide = std::max(20.0f, ImGui::GetContentRegionAvail().x - HALF * 2.0f);
        const float left = low.x + HALF;
        ImDrawList& list = *ImGui::GetWindowDrawList();
        CORE_ASSERT(!colors.empty());
        list.AddRectFilled({ left, low.y }, { left + wide, low.y + HIGH }, IM_COL32(24, 26, 30, 255));
        for (int i = 0; i < STEPS; i++)
        {
            const ImU32 from = ImGui::ColorConvertFloat4ToU32(show(layer.findColor((float)i / (float)STEPS)));
            const ImU32 to = ImGui::ColorConvertFloat4ToU32(show(layer.findColor((float)(i + 1) / (float)STEPS)));
            list.AddRectFilledMultiColor({ left + wide * (float)i / (float)STEPS, low.y }, { left + wide * (float)(i + 1) / (float)STEPS, low.y + HIGH }, from, to, to, from);
        }
        mColor = std::clamp(mColor, 0, (int)colors.size() - 1);
        const float pointed = std::clamp((ImGui::GetIO().MousePos.x - left) / wide, 0.0f, 1.0f);
        bool isChanged = false;
        if (ImGui::InvisibleButton("##colors", { wide + HALF * 2.0f, HIGH }) && colors.size() < MOST_STOPS)
        {
            const auto it = std::find_if(colors.begin(), colors.end(), [pointed](const engine::ParticleColor& stop) { return stop.at > pointed; });
            mColor = (int)(it - colors.begin());
            colors.insert(it, { pointed, layer.findColor(pointed) });
            isChanged = true;
        }
        ImGui::SetItemTooltip("Its colours from when it starts to when it's gone. Click for another one.");
        isChanged = isChanged || drawColorStops(colors, { left, low.y + HIGH }, wide);
        ImGui::SetCursorScreenPos({ low.x, low.y + HIGH + HALF * 2.2f + 4.0f });
        const ImVec4 shown = show(colors[(std::size_t)mColor].color);
        std::array<float, 4> color = { shown.x, shown.y, shown.z, shown.w };
        startRow("Colour");
        if (ImGui::ColorEdit4("##value", color.data(), ImGuiColorEditFlags_DisplayHex | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_AlphaPreviewHalf))
        {
            colors[(std::size_t)mColor].color = read(color);
            isChanged = true;
        }
        endRow("The one that's lit up above, and how solid it is");
        isChanged ? set(draft, "colors", write(colors)) : void();
    }

    bool EffectWindow::drawSizeDots(std::vector<engine::ParticleGrowth>& sizes, const engine::Rectangle& graph, float top)
    {
        constexpr float HALF = 6.0f;
        const std::vector<engine::ParticleGrowth> shown = sizes;
        const float bottom = graph.y + graph.height;
        const float at = std::clamp((ImGui::GetIO().MousePos.x - graph.x) / graph.width, 0.0f, 1.0f);
        const float times = std::max((bottom - ImGui::GetIO().MousePos.y) / graph.height * top, 0.0f);
        ImDrawList& list = *ImGui::GetWindowDrawList();
        bool isChanged = false;
        CORE_ASSERT(!shown.empty() && top > 0.0f);
        for (int i = 0; i < (int)shown.size() && !isChanged; i++)
        {
            const ImVec2 dot = ImVec2{ graph.x + shown[(std::size_t)i].at * graph.width, bottom - std::min(shown[(std::size_t)i].times / top, 1.0f) * graph.height };
            ImGui::PushID(i);
            ImGui::SetCursorScreenPos({ dot.x - HALF, dot.y - HALF });
            ImGui::InvisibleButton("##dot", { HALF * 2.0f, HALF * 2.0f });
            ImGui::IsItemActive() ? void() : ImGui::SetItemTooltip("%.2f times its size. Drag it, or right-click to take it away.", (double)shown[(std::size_t)i].times);
            if (ImGui::IsItemActivated())
            {
                mHeld = { .stop = i, .top = top };
            }
            if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left, 2.0f))
            {
                sizes[(std::size_t)i] = { keepBetween(sizes, (std::size_t)i, at), times };
                isChanged = true;
            }
            else if (ImGui::IsItemClicked(ImGuiMouseButton_Right) && sizes.size() > 1)
            {
                sizes.erase(sizes.begin() + i);
                isChanged = true;
            }
            list.AddCircleFilled(dot, ImGui::IsItemHovered() || ImGui::IsItemActive() ? HALF : HALF - 2.0f, IM_COL32(200, 220, 255, 255));
            ImGui::PopID();
        }
        CORE_ASSERT(!sizes.empty());
        return isChanged;
    }

    void EffectWindow::drawSizes(EffectDraft& draft, const Layer& layer)
    {
        constexpr float HIGH = 58.0f;
        constexpr float HALF = 6.0f;
        constexpr float LEAST_TOP = 1.5f;
        std::vector<engine::ParticleGrowth> sizes = layer.sizes;
        const auto larger = [](const engine::ParticleGrowth& a, const engine::ParticleGrowth& b) { return a.times < b.times; };
        const bool isHeld = mHeld.stop >= 0 && ImGui::IsMouseDown(ImGuiMouseButton_Left);
        const float top = isHeld ? mHeld.top : std::max(LEAST_TOP, std::max_element(sizes.begin(), sizes.end(), larger)->times * 1.15f);
        mHeld.stop = isHeld ? mHeld.stop : -1;
        const ImVec2 low = ImGui::GetCursorScreenPos();
        const float wide = std::max(20.0f, ImGui::GetContentRegionAvail().x - HALF * 2.0f);
        const float left = low.x + HALF;
        const float bottom = low.y + HIGH - 4.0f;
        const float tall = HIGH - 10.0f;
        const auto place = [left, wide, bottom, tall, top](float at, float times) { return ImVec2{ left + at * wide, bottom - std::min(times / top, 1.0f) * tall }; };
        const float at = std::clamp((ImGui::GetIO().MousePos.x - left) / wide, 0.0f, 1.0f);
        const float times = std::max((bottom - ImGui::GetIO().MousePos.y) / tall * top, 0.0f);
        ImDrawList& list = *ImGui::GetWindowDrawList();
        bool isChanged = false;
        CORE_ASSERT(top > 0.0f);
        ImGui::SetNextItemAllowOverlap();
        if (ImGui::InvisibleButton("##sizes", { wide + HALF * 2.0f, HIGH }) && sizes.size() < MOST_STOPS)
        {
            const auto it = std::find_if(sizes.begin(), sizes.end(), [at](const engine::ParticleGrowth& stop) { return stop.at > at; });
            sizes.insert(it, { at, times });
            isChanged = true;
        }
        ImGui::SetItemTooltip("How large it is from when it starts to when it's gone. Click for another dot.");
        list.AddRectFilled({ left, low.y }, { left + wide, low.y + HIGH }, IM_COL32(24, 26, 30, 255), 3.0f);
        list.AddLine(place(0.0f, 1.0f), place(1.0f, 1.0f), IM_COL32(70, 74, 82, 255));
        list.AddLine(place(0.0f, layer.sizes.front().times), place(layer.sizes.front().at, layer.sizes.front().times), IM_COL32(140, 180, 240, 255), 2.0f);
        for (std::size_t i = 1; i < layer.sizes.size(); i++)
        {
            list.AddLine(place(layer.sizes[i - 1].at, layer.sizes[i - 1].times), place(layer.sizes[i].at, layer.sizes[i].times), IM_COL32(140, 180, 240, 255), 2.0f);
        }
        list.AddLine(place(layer.sizes.back().at, layer.sizes.back().times), place(1.0f, layer.sizes.back().times), IM_COL32(140, 180, 240, 255), 2.0f);
        isChanged = isChanged || drawSizeDots(sizes, { left, bottom - tall, wide, tall }, top);
        ImGui::SetCursorScreenPos({ low.x, low.y + HIGH + 4.0f });
        isChanged ? set(draft, "sizes", write(sizes)) : void();
    }

    void EffectWindow::drawMany(EffectDraft& draft, const Layer& layer)
    {
        CORE_ASSERT(layer.burst >= 0);
        editNumber(draft, "burst", "At once", (float)layer.burst, 0.0f, 200.0f, "%d");
        editNumber(draft, "rate", "A second", layer.rate, 0.0f, 500.0f, "%.1f");
        if (layer.rate <= 0.0f && layer.burst == 0)
        {
            ImGui::TextDisabled("There are none, until one of these is more");
        }
        editRange(draft, "life", "Each lasts", layer.life, 0.02f, "%.2f s");
        editRange(draft, "size", "Each is", layer.size, 0.004f, "%.3f m");
    }

    void EffectWindow::drawPlace(EffectDraft& draft, const Layer& layer)
    {
        editChoice(draft, "place", "Within a", (std::size_t)layer.place, { { "Ball", "ball" }, { "Ring", "ring" }, { "Disc", "disc" }, { "Box", "box" } });
        const auto edit = [this, &draft](const char* pName, const char* pLabel, engine::Vector3 now, float least)
        {
            std::array<float, 3> shown = { now.x, now.y, now.z };
            CORE_ASSERT(pName != nullptr);
            startRow(pLabel);
            const bool isChanged = ImGui::DragFloat3("##value", shown.data(), 0.01f, least, 1000.0f, "%.2f m");
            endRow(findHelp(pName, false));
            core::Data list = core::Data::makeList();
            std::for_each(shown.begin(), shown.end(), [&list](float part) { list.add(tidy(part)); });
            isChanged ? set(draft, pName, list) : void();
        };
        if (layer.place == ParticlePlace::BOX)
        {
            edit("box", "Its size", layer.box, 0.0f);
        }
        else
        {
            editNumber(draft, "radius", "How far out", layer.radius, 0.0f, 10.0f, "%.2f m");
        }
        if (layer.place == ParticlePlace::RING || layer.place == ParticlePlace::DISC)
        {
            editFlag(draft, "upright", "Stands up, like a doorway", layer.isUpright);
        }
        edit("offset", "Moved by", layer.offset, -1000.0f);
        CORE_ASSERT((int)layer.place <= (int)ParticlePlace::BOX);
    }

    void EffectWindow::drawMovement(EffectDraft& draft, const Layer& layer)
    {
        CORE_ASSERT(layer.speed.low <= layer.speed.high);
        editRange(draft, "speed", "Sets off at", layer.speed, 0.02f, "%.2f m/s");
        if (layer.speed.high > 0.0f)
        {
            editChoice(draft, "way", "Going", (std::size_t)layer.way, { { "Up", "up" }, { "Down", "down" }, { "Outwards", "out" } });
            editNumber(draft, "spread", "Give or take", layer.spread, 0.0f, 180.0f, "%.0f degrees");
        }
        editNumber(draft, "lift", "Rises, falls", layer.lift, -15.0f, 15.0f, "%.2f");
        editNumber(draft, "drag", "Slows down", layer.drag, 0.0f, 10.0f, "%.2f");
        editNumber(draft, "swirl", "Wanders", layer.swirl, 0.0f, 5.0f, "%.2f m/s");
        editNumber(draft, "orbit", "Goes round", layer.orbit, -360.0f, 360.0f, "%.0f degrees/s");
        editNumber(draft, "pull", "Drawn in", layer.pull, -15.0f, 15.0f, "%.2f");
        editNumber(draft, "wind", "In the wind", layer.wind, 0.0f, 1.0f, "%.2f");
        if (layer.stretch <= 0.0f)
        {
            editNumber(draft, "spin", "Turns", layer.spin, 0.0f, 720.0f, "%.0f degrees/s");
        }
        editNumber(draft, "stretch", "Drawn out", layer.stretch, 0.0f, 1.0f, "%.3f s");
        bool isLanding = layer.bounce >= 0.0f;
        if (ImGui::Checkbox("Lands on the ground", &isLanding))
        {
            set(draft, "bounce", isLanding ? 0.3 : -1.0);
        }
        ImGui::SetItemTooltip("Off, it falls through it");
        if (layer.bounce >= 0.0f)
        {
            editNumber(draft, "bounce", "Bounces", layer.bounce, 0.0f, 1.0f, "%.2f");
        }
        editFlag(draft, "carried", "Goes along with what it's on", layer.isCarried);
    }
}
