#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "AssetDrag.h"
#include "Files.h"
#include "ImportWindow.h"
#include "Look.h"
#include "Text.h"
#include "editor/Editor.h"

// What can be changed about a model in the Import window: how its surfaces look, and what it does
namespace editor
{
    using engine::SurfaceChoices;

    namespace
    {
        constexpr float NARROW = 160.0f;
        constexpr const char* SURFACE = "surface ";
        constexpr const char* MOVE = "move ";

        std::string getName(const std::string& path)
        {
            return std::filesystem::path(path).filename().string();
        }

        [[nodiscard]] bool isDark(const engine::Color& color)
        {
            return color.r == 0 && color.g == 0 && color.b == 0;
        }

        ImVec4 toShown(const engine::Color& color)
        {
            return ImGui::ColorConvertU32ToFloat4(IM_COL32(color.r, color.g, color.b, color.a));
        }

        [[nodiscard]] bool editColor(const char* pLabel, engine::Color& color)
        {
            std::array<float, 3> parts = { (float)color.r / 255.0f, (float)color.g / 255.0f, (float)color.b / 255.0f };
            CORE_ASSERT(pLabel != nullptr);
            ImGui::SetNextItemWidth(NARROW);
            if (!ImGui::ColorEdit3(pLabel, parts.data(), ImGuiColorEditFlags_DisplayHex))
            {
                return false;
            }
            CORE_ASSERT(parts[0] >= 0.0f && parts[1] >= 0.0f && parts[2] >= 0.0f);
            const auto toByte = [](float part) { return (unsigned char)std::lround(std::clamp(part, 0.0f, 1.0f) * 255.0f); };
            color = { toByte(parts[0]), toByte(parts[1]), toByte(parts[2]), color.a };
            return true;
        }

        [[nodiscard]] bool editAmount(const char* pLabel, std::optional<float>& amount, float usual, const char* pHelp)
        {
            float shown = amount.value_or(usual);
            CORE_ASSERT(pLabel != nullptr);
            CORE_ASSERT(pHelp != nullptr);
            ImGui::SetNextItemWidth(NARROW);
            const bool isChanged = ImGui::SliderFloat(pLabel, &shown, 0.0f, 1.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
            ImGui::SetItemTooltip("%s", pHelp);
            if (isChanged)
            {
                amount = shown;
            }
            return isChanged;
        }

        [[nodiscard]] bool editFlag(const char* pLabel, std::optional<bool>& flag, bool usual, const char* pHelp)
        {
            bool isOn = flag.value_or(usual);
            CORE_ASSERT(pLabel != nullptr);
            CORE_ASSERT(pHelp != nullptr);
            const bool isChanged = ImGui::Checkbox(pLabel, &isOn);
            ImGui::SetItemTooltip("%s", pHelp);
            if (isChanged)
            {
                flag = isOn == usual ? std::nullopt : std::optional<bool>(isOn);
            }
            return isChanged;
        }

        // Marks are kept as words with their times, so their names are one word each
        void joinWords(std::string& name)
        {
            std::replace_if(name.begin(), name.end(), [](char letter) { return letter == ' ' || letter == ','; }, '_');
            CORE_ASSERT(name.find(' ') == std::string::npos);
        }
    }

    void ImportWindow::drawModel(const std::string& path, const FileFacts& facts)
    {
        CORE_ASSERT(facts.sort == FileFacts::Sort::MODEL);
        openPressed();
        ImGui::Spacing();
        if (facts.isOnlyMoves)
        {
            drawMoves(path, facts);
            drawGiving(path);
            return;
        }
        drawSurfaces(facts);
        if (facts.hasBones)
        {
            ImGui::Spacing();
            drawMoves(path, facts);
            drawLenders(path, facts);
        }
        mPreview.wear(mChoices.surfaces, mLit);
        CORE_ASSERT(mAt < mPaths.size());
    }

    void ImportWindow::openPressed()
    {
        const std::string pressed = mPreview.takePressed();
        if (!pressed.empty())
        {
            mOpened = SURFACE + pressed;
            mIsPressed = true;
        }
        CORE_ASSERT(pressed.empty() || mOpened.size() > pressed.size());
    }

    void ImportWindow::drawModelRow(const std::string& name, const std::string& about, const char* pButton)
    {
        CORE_ASSERT(!name.empty() && pButton != nullptr);
        const float left = ImGui::GetCursorPosX();
        const float wide = ImGui::CalcTextSize(pButton).x + ImGui::GetStyle().FramePadding.x * 2.0f;
        const float right = left + ImGui::GetContentRegionAvail().x;
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(name.c_str());
        ImGui::SameLine();
        ImGui::TextDisabled("%s", about.c_str());
        ImGui::SameLine(std::max(left, right - wide));
        CORE_ASSERT(wide > 0.0f);
    }

    void ImportWindow::drawSurfaces(const FileFacts& facts)
    {
        ImGui::SeparatorText("Surfaces");
        ImGui::TextDisabled("Press one on the model, or change it here");
        std::string lit;
        for (const engine::SurfaceLook& look : facts.surfaces)
        {
            CORE_ASSERT(!look.name.empty());
            const SurfaceChoices* pChosen = mChoices.findSurface(look.name);
            const std::string line = SURFACE + look.name;
            const bool isOpen = mOpened == line;
            const engine::Color color = pChosen != nullptr ? pChosen->color.value_or(look.color) : look.color;
            ImGui::PushID(line.c_str());
            if (isOpen && std::exchange(mIsPressed, false))
            {
                ImGui::SetScrollHereY(0.0f);
            }
            ImGui::BeginGroup();
            const bool isSwatch = ImGui::ColorButton("##color", toShown(color), ImGuiColorEditFlags_NoTooltip, { ImGui::GetFrameHeight(), ImGui::GetFrameHeight() });
            ImGui::SameLine();
            drawModelRow(look.name, pChosen != nullptr && !pChosen->isUsual() ? "changed" : "", isOpen ? "Close" : "Change");
            const bool isPressed = ImGui::Button(isOpen ? "Close" : "Change");
            ImGui::EndGroup();
            lit = ImGui::IsItemHovered() && !isOpen && facts.surfaces.size() > 1 ? look.name : lit; // To see which one it is
            if (isSwatch || isPressed)
            {
                mOpened = isOpen ? std::string() : line;
            }
            if (isOpen)
            {
                drawSurface(look);
            }
            ImGui::PopID();
        }
        mLit = lit;
        CORE_ASSERT(mLit.empty() || !facts.surfaces.empty());
    }

    void ImportWindow::drawSurface(const engine::SurfaceLook& look)
    {
        constexpr float BRIGHTEST = 10.0f;
        CORE_ASSERT(!look.name.empty());
        const SurfaceChoices* pBefore = mChoices.findSurface(look.name);
        SurfaceChoices chosen = pBefore != nullptr ? *pBefore : SurfaceChoices{ .name = look.name };
        const std::string before = chosen.write().write(false);
        ImGui::Indent();
        engine::Color color = chosen.color.value_or(look.color);
        chosen.color = editColor("Colour", color) ? std::optional<engine::Color>(color) : chosen.color;
        ImGui::SetItemTooltip("Goes over its picture, when it has one. White shows that as it is.");
        drawPicture("Picture", chosen.picture, look.hasPicture);
        drawPicture("Bumps", chosen.bumps, look.hasBumps);
        (void)editAmount("Rough", chosen.roughness, look.surface.roughness, "0 is as shiny as a mirror, and 1 is like chalk");
        (void)editAmount("Metal", chosen.metalness, look.surface.metalness, "0 for nearly everything, and 1 for bare metal");
        engine::Color glow = chosen.glow.value_or(look.surface.glow);
        float strength = isDark(glow) ? 0.0f : chosen.glowStrength.value_or(look.surface.glowStrength);
        ImGui::SetNextItemWidth(NARROW);
        if (ImGui::SliderFloat("Glows", &strength, 0.0f, BRIGHTEST, "%.2f", ImGuiSliderFlags_AlwaysClamp | ImGuiSliderFlags_Logarithmic))
        {
            chosen.glow = isDark(glow) ? color : glow; // Something has to be seen of it
            chosen.glowStrength = strength;
        }
        ImGui::SetItemTooltip("Light of its own, which shows in the dark. Above 1 it dazzles.");
        if (!isDark(glow) && strength > 0.0f && editColor("Glow's colour", glow))
        {
            chosen.glow = glow;
        }
        (void)editFlag("Holes", chosen.hasHoles, look.surface.cutout > 0.0f, "Where its picture can be seen through there's nothing, as with leaves and fences");
        const bool isCrisp = chosen.picture.has_value() ? !chosen.picture->empty() && getEditor().getImporter().getChoices(*chosen.picture).getSmoothing(engine::Smoothing::SMOOTH) == engine::Smoothing::NONE : look.isCrisp;
        (void)editFlag("Crisp pixels", chosen.isCrisp, isCrisp, "For pixel art. Otherwise its picture is smooth from up close.");
        ImGui::BeginDisabled(chosen.isUsual());
        if (ImGui::Button("As in the File"))
        {
            chosen = { .name = look.name };
        }
        ImGui::EndDisabled();
        ImGui::Unindent();
        if (chosen.write().write(false) != before)
        {
            mChoices.changeSurface(look.name) = chosen;
            mIsChanged = true;
        }
        CORE_ASSERT(chosen.name == look.name);
    }

    void ImportWindow::drawPicture(const char* pLabel, std::optional<std::string>& picture, bool hasOwn)
    {
        const std::string shown = picture.has_value() ? (picture->empty() ? "None" : getName(*picture)) : hasOwn ? "From the file" : "None";
        CORE_ASSERT(pLabel != nullptr);
        ImGui::SetNextItemWidth(NARROW);
        if (ImGui::BeginCombo(pLabel, shown.c_str(), ImGuiComboFlags_HeightLarge))
        {
            if (ImGui::Selectable(hasOwn ? "From the file" : "None", !picture.has_value()))
            {
                picture.reset();
            }
            if (hasOwn && ImGui::Selectable("None", picture.has_value() && picture->empty()))
            {
                picture = std::string();
            }
            for (const ProjectFiles::Entry& entry : getEditor().getFiles().getAll())
            {
                if (!entry.isFolder && ProjectFiles::isAsset(entry.path) && FileFacts::findSort(entry.path) == FileFacts::Sort::PICTURE && ImGui::Selectable(entry.path.c_str(), picture == entry.path))
                {
                    picture = entry.path;
                }
            }
            ImGui::EndCombo();
        }
        ImGui::SetItemTooltip("One of the project's pictures. It can also be dropped here from the Project window.");
        const std::vector<std::string> dragged = getDraggedAssets();
        if (dragged.size() == 1 && FileFacts::findSort(dragged.front()) == FileFacts::Sort::PICTURE && ImGui::BeginDragDropTarget())
        {
            if (ImGui::AcceptDragDropPayload(ASSET_PAYLOAD) != nullptr)
            {
                picture = dragged.front();
            }
            ImGui::EndDragDropTarget();
        }
        CORE_ASSERT(!picture.has_value() || picture->find('\\') == std::string::npos);
    }

    void ImportWindow::drawMoves(const std::string& path, const FileFacts& facts)
    {
        const std::vector<FileFacts::Move> chosen = facts.listMoves(mChoices);
        ImGui::SeparatorText("Moves");
        CORE_ASSERT(!path.empty());
        if (chosen.empty())
        {
            ImGui::TextDisabled("It has bones, but nothing to do yet");
        }
        for (std::size_t i = 0; i < chosen.size(); i++)
        {
            const FileFacts::Move& move = chosen[i];
            const std::string line = MOVE + move.from;
            const bool isOpen = mOpened == line;
            const bool isTwice = std::count_if(chosen.begin(), chosen.end(), [&move](const FileFacts::Move& other) { return other.name == move.name; }) > 1;
            std::string name = move.name;
            ImGui::PushID(line.c_str());
            if (isOpen && std::exchange(mIsPressed, false))
            {
                ImGui::SetScrollHereY(0.0f);
            }
            if (ImGui::Button(mPreview.getMove() == move.from ? ICON_FA_ROTATE_LEFT : ICON_FA_PLAY, { ImGui::GetFrameHeight() * 1.3f, 0.0f }))
            {
                mPreview.play(move.from);
            }
            ImGui::SetItemTooltip("See it");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(130.0f);
            if (ImGui::InputText("##name", &name))
            {
                mChoices.changeMove(move.from).name = name;
                mIsChanged = true;
            }
            ImGui::SetItemTooltip(isTwice ? "Two of them have this name, so only the first is ever done" : "What scenes and links call it. In the file it's \"%s\".", move.from.c_str());
            ImGui::SameLine();
            drawModelRow(isTwice ? ICON_FA_TRIANGLE_EXCLAMATION : move.goesRound ? ICON_FA_REPEAT : ICON_FA_ARROW_RIGHT_LONG, engine::format("%.1f s", (double)move.seconds), isOpen ? "Close" : "Change");
            if (ImGui::Button(isOpen ? "Close" : "Change"))
            {
                mOpened = isOpen ? std::string() : line;
                mPreview.play(move.from);
            }
            if (isOpen)
            {
                drawMove(facts.moves[i], move);
            }
            ImGui::PopID();
        }
        CORE_ASSERT(chosen.size() == facts.moves.size());
    }

    void ImportWindow::drawMove(const FileFacts::Move& own, const FileFacts::Move& chosen)
    {
        CORE_ASSERT(own.from == chosen.from);
        const engine::MoveChoices* pBefore = mChoices.findMove(own.from);
        engine::MoveChoices choices = pBefore != nullptr ? *pBefore : engine::MoveChoices{ .from = own.from };
        const std::string before = choices.write().write(false);
        ImGui::Indent();
        (void)editFlag("Again and again", choices.goesRound, own.goesRound, "As a walk is. Otherwise it's done once, as a jump is, and tells of it when it's finished.");
        ImGui::SetNextItemWidth(NARROW);
        (void)ImGui::SliderFloat("Speed", &choices.speed, 0.1f, 5.0f, "%.2f times", ImGuiSliderFlags_AlwaysClamp | ImGuiSliderFlags_Logarithmic);
        if (choices.write().write(false) != before)
        {
            mChoices.changeMove(own.from) = choices;
            mIsChanged = true;
        }
        drawMarks(own, chosen);
        ImGui::BeginDisabled(choices.isUsual());
        if (ImGui::Button("As in the File"))
        {
            mChoices.changeMove(own.from) = { .from = own.from };
            mIsChanged = true;
        }
        ImGui::EndDisabled();
        ImGui::Unindent();
        CORE_ASSERT(choices.speed > 0.0f);
    }

    void ImportWindow::drawMarks(const FileFacts::Move& own, const FileFacts::Move& chosen)
    {
        std::vector<engine::AnimationEvent> marks = chosen.marks;
        const float speed = own.seconds > 0.0f && chosen.seconds > 0.0f ? own.seconds / chosen.seconds : 1.0f;
        bool isChanged = false;
        std::size_t gone = marks.size();
        CORE_ASSERT(speed > 0.0f);
        for (std::size_t i = 0; i < marks.size(); i++)
        {
            ImGui::PushID((int)i);
            ImGui::SetNextItemWidth(100.0f);
            isChanged = ImGui::InputText("##mark", &marks[i].name) || isChanged;
            joinWords(marks[i].name);
            ImGui::SameLine();
            ImGui::SetNextItemWidth(70.0f);
            isChanged = ImGui::DragFloat("##seconds", &marks[i].seconds, 0.005f, 0.0f, chosen.seconds, "%.2f s", ImGuiSliderFlags_AlwaysClamp) || isChanged;
            ImGui::SameLine();
            gone = ImGui::Button(ICON_FA_XMARK) ? i : gone;
            ImGui::PopID();
        }
        if (gone < marks.size())
        {
            marks.erase(marks.begin() + (std::ptrdiff_t)gone);
            isChanged = true;
        }
        if (ImGui::Button(ICON_FA_PLUS "  Mark This Moment"))
        {
            marks.push_back({ std::clamp((float)mPreview.getSeconds(), 0.0f, chosen.seconds), marks.empty() ? "footstep" : marks.back().name });
            isChanged = true;
        }
        ImGui::SetItemTooltip("Tells of it whenever it gets there, such as for a footstep to be heard. Stop it at the right moment first.");
        if (isChanged)
        {
            std::for_each(marks.begin(), marks.end(), [speed](engine::AnimationEvent& mark) { mark.seconds *= speed; }); // Kept as in the file
            mChoices.changeMove(own.from).marks = std::move(marks);
            mIsChanged = true;
        }
        CORE_ASSERT(!isChanged || mIsChanged);
    }

    std::string ImportWindow::pickModel(const char* pLabel, const std::string& path)
    {
        std::string picked;
        CORE_ASSERT(pLabel != nullptr);
        if (ImGui::Button(pLabel))
        {
            mSearch.clear();
            ImGui::OpenPopup("##pick");
        }
        const std::vector<std::string> dragged = getDraggedAssets();
        if (dragged.size() == 1 && dragged.front() != path && FileFacts::findSort(dragged.front()) == FileFacts::Sort::MODEL && ImGui::BeginDragDropTarget())
        {
            picked = ImGui::AcceptDragDropPayload(ASSET_PAYLOAD) != nullptr ? dragged.front() : picked;
            ImGui::EndDragDropTarget();
        }
        if (!ImGui::BeginPopup("##pick"))
        {
            return picked;
        }
        ImGui::SetNextItemWidth(260.0f);
        ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search", &mSearch);
        if (ImGui::BeginChild("##models", { 260.0f, 180.0f }))
        {
            for (const ProjectFiles::Entry& entry : getEditor().getFiles().getAll())
            {
                const bool isModel = !entry.isFolder && entry.path != path && ProjectFiles::isAsset(entry.path) && FileFacts::findSort(entry.path) == FileFacts::Sort::MODEL && !entry.path.ends_with(".obj");
                if (isModel && hasText(entry.path, mSearch) && ImGui::Selectable(entry.path.c_str()))
                {
                    picked = entry.path;
                }
            }
        }
        ImGui::EndChild();
        if (!picked.empty())
        {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
        CORE_ASSERT(picked != path);
        return picked;
    }

    void ImportWindow::drawLenders(const std::string& path, const FileFacts& facts)
    {
        std::string gone;
        CORE_ASSERT(!path.empty());
        CORE_ASSERT(facts.hasBones);
        for (const std::string& from : mChoices.movesFrom)
        {
            const bool isUsed = std::any_of(facts.moves.begin(), facts.moves.end(), [&from](const FileFacts::Move& move) { return move.source == from; });
            ImGui::PushID(from.c_str());
            drawModelRow("From " + getName(from), isUsed ? "" : "nothing it can use", "Remove");
            gone = ImGui::Button("Remove") ? from : gone;
            ImGui::PopID();
        }
        const std::string added = pickModel(ICON_FA_PLUS "  Moves from Another File", path);
        ImGui::SetItemTooltip("Of anyone whose bones have the same names, such as from Mixamo. They fit themselves to its size.");
        if (!gone.empty())
        {
            std::erase(mChoices.movesFrom, gone);
            mIsChanged = true;
        }
        if (!added.empty() && std::find(mChoices.movesFrom.begin(), mChoices.movesFrom.end(), added) == mChoices.movesFrom.end())
        {
            mChoices.movesFrom.push_back(added);
            mIsChanged = true;
        }
        CORE_ASSERT(gone.empty() || mIsChanged);
    }

    void ImportWindow::drawGiving(const std::string& path)
    {
        CORE_ASSERT(mAt < mPaths.size());
        const std::string to = pickModel(ICON_FA_PERSON_RUNNING "  Give These Moves to...", path);
        CORE_ASSERT(!path.empty());
        ImGui::SetItemTooltip("A model whose bones have the same names. It does all of these from then on, along with its own.");
        if (to.empty())
        {
            return;
        }
        const core::Result<bool> given = getEditor().getImporter().giveMoves(path, to);
        CORE_ASSERT(given.isOk() || !given.getError().empty());
        if (!given.isOk())
        {
            engine::logWarning("EDITOR: %s", given.getError().c_str());
            return;
        }
        getEditor().reviewImports({ to });
    }
}
