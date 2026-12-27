#include <algorithm>
#include <cmath>

#include <IconsFontAwesome6.h>
#include <imgui.h>

#include <core/Assert.h>

#include "PixelWindow.h"

// The colours in the Pixel Editor, and the small picture of how it moves
namespace editor
{
    namespace
    {
        [[nodiscard]] bool isSame(engine::Color a, engine::Color b)
        {
            return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
        }

        ImVec4 show(engine::Color color)
        {
            constexpr float MOST = 255.0f;
            return { (float)color.r / MOST, (float)color.g / MOST, (float)color.b / MOST, (float)color.a / MOST };
        }

        [[nodiscard]] bool drawSwatch(const char* pId, engine::Color color, ImVec2 size, bool isChosen)
        {
            CORE_ASSERT(pId != nullptr);
            const bool isPressed = ImGui::ColorButton(pId, show(color), ImGuiColorEditFlags_AlphaPreviewHalf | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoBorder | ImGuiColorEditFlags_NoDragDrop, size);
            const ImVec2 low = ImGui::GetItemRectMin();
            const ImVec2 high = ImGui::GetItemRectMax();
            isChosen ? ImGui::GetWindowDrawList()->AddRect({ low.x, low.y }, { high.x, high.y }, IM_COL32(20, 20, 20, 255), 0.0f, 0, 3.0f) : void();
            isChosen ? ImGui::GetWindowDrawList()->AddRect(low, high, IM_COL32_WHITE) : void();
            CORE_ASSERT(low.x <= high.x);
            return isPressed;
        }
    }

    void PixelWindow::takeColor(engine::Color color, bool isOther)
    {
        (isOther ? mBack : mFront) = color;
        mTaken = isOther ? mTaken : color;
        CORE_ASSERT(isSame(isOther ? mBack : mFront, color));
    }

    void PixelWindow::drawSwatches()
    {
        const float side = ImGui::GetFrameHeight() * 1.3f;
        if (drawSwatch("##front", mFront, { side * 1.6f, side }, true))
        {
            mTaken = mFront;
        }
        ImGui::SetItemTooltip("What the left mouse button draws with: %s", mFront.a == 0 ? "nothing" : engine::writeColor(mFront).c_str());
        ImGui::SameLine(0.0f, 4.0f);
        if (ImGui::Button(ICON_FA_RIGHT_LEFT, { 0.0f, side }))
        {
            std::swap(mFront, mBack);
            mTaken = mFront;
        }
        ImGui::SetItemTooltip("Swaps the two (X)");
        ImGui::SameLine(0.0f, 4.0f);
        if (drawSwatch("##back", mBack, { side * 1.6f, side }, false))
        {
            std::swap(mFront, mBack);
            mTaken = mFront;
        }
        ImGui::SetItemTooltip("What the right one draws with: %s", mBack.a == 0 ? "nothing, so it rubs out" : engine::writeColor(mBack).c_str());
        CORE_ASSERT(side > 0.0f);
    }

    void PixelWindow::drawColors(Artwork& artwork)
    {
        constexpr float MOST = 255.0f;
        std::array<float, 4> color = { (float)mFront.r / MOST, (float)mFront.g / MOST, (float)mFront.b / MOST, (float)mFront.a / MOST };
        drawSwatches();
        drawPalette(artwork);
        const float wide = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(wide);
        const bool isTurned = ImGui::ColorPicker4("##color", color.data(), ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_NoSmallPreview | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_DisplayHex | ImGuiColorEditFlags_NoOptions);
        if (isTurned)
        {
            const auto read = [](float share) { return (unsigned char)std::lround(std::clamp(share, 0.0f, 1.0f) * MOST); };
            const bool wasClear = mFront.a == 0 && color[3] == 0.0f; // A colour from nothing is meant to be seen
            mFront = { read(color[0]), read(color[1]), read(color[2]), wasClear ? (unsigned char)255 : read(color[3]) };
        }
        CORE_ASSERT(wide > 0.0f);
        CORE_ASSERT(!artwork.getPicture().frames.empty());
    }

    void PixelWindow::drawPalette(Artwork& artwork)
    {
        constexpr float SIDE = 20.0f;
        const std::vector<Artwork::Picture::PaletteColor> palette = artwork.getPalette();
        const engine::Color front = mFront;
        const bool isNumbered = artwork.getPicture().kind == Artwork::Picture::Kind::NUMBERS;
        const auto place = std::find_if(palette.begin(), palette.end(), [front](const Artwork::Picture::PaletteColor& each) { return isSame(each.color, front); });
        const int across = std::max(1, (int)(ImGui::GetContentRegionAvail().x / SIDE));
        CORE_ASSERT(across > 0);
        ImGui::BeginDisabled(place != palette.end());
        if (ImGui::SmallButton(ICON_FA_PLUS " Add It"))
        {
            artwork.setPaletteColor(palette.size(), mFront);
        }
        ImGui::EndDisabled();
        ImGui::SetItemTooltip("Keeps this colour in the palette below");
        ImGui::SameLine();
        ImGui::BeginDisabled(isSame(mFront, mTaken) || mTaken.a == 0);
        if (ImGui::SmallButton("Change It Everywhere"))
        {
            artwork.recolor(mTaken, mFront) == 0 ? tell(Artwork::Done::failure("nothing in the drawing has the colour it was before")) : void();
            mTaken = mFront;
        }
        ImGui::EndDisabled();
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip | ImGuiHoveredFlags_AllowWhenDisabled))
        {
            ImGui::SetTooltip("Click a colour in the palette, change it above, and press this:\nit's changed in every layer and frame.");
        }
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { 0.0f, 0.0f });
        for (std::size_t i = 0; i < palette.size(); i++)
        {
            ImGui::PushID((int)i);
            i % (std::size_t)across != 0 ? ImGui::SameLine() : void();
            const engine::Color color = isNumbered && i == artwork.getPicture().clear ? engine::BLANK : palette[i].color;
            drawSwatch("##color", color, { SIDE, SIDE }, isSame(color, mFront)) ? takeColor(color, false) : void();
            ImGui::IsItemClicked(ImGuiMouseButton_Right) ? takeColor(color, true) : void();
            ImGui::SetItemTooltip("%s%s%s", palette[i].name.c_str(), palette[i].name.empty() ? "" : "  ", engine::writeColor(color).c_str());
            ImGui::PopID();
        }
        ImGui::PopStyleVar(2);
        ImGui::Dummy({ 1.0f, 4.0f });
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void PixelWindow::drawMoving(const Artwork& artwork, const Sight& sight)
    {
        constexpr float HIGH = 110.0f;
        const Artwork::Picture& picture = artwork.getPicture();
        const Artwork::Picture::Tag move = findShownMove(artwork);
        const ImVec2 low = ImGui::GetCursorScreenPos();
        const float wide = std::max(1.0f, ImGui::GetContentRegionAvail().x);
        if (picture.frames.size() < 2)
        {
            return; // It doesn't move yet
        }
        const float fitting = std::min(wide / (float)picture.width, HIGH / (float)picture.height);
        const float scale = fitting >= 1.0f ? std::floor(fitting) : fitting;
        const ImVec2 size = { (float)picture.width * scale, (float)picture.height * scale };
        const ImVec2 from = { std::floor(low.x + (wide - size.x) * 0.5f), std::floor(low.y + (HIGH - size.y) * 0.5f) };
        ImDrawList& list = *ImGui::GetWindowDrawList();
        list.AddRectFilled(low, { low.x + wide, low.y + HIGH }, IM_COL32(58, 60, 65, 255), 4.0f);
        if (sight.small.isLoaded())
        {
            list.AddImage((ImTextureID)sight.small.getHandle().id, from, { from.x + size.x, from.y + size.y });
        }
        ImGui::Dummy({ wide, HIGH });
        ImGui::SetItemTooltip("As it moves in the game");
        ImGui::TextDisabled("%s", move.name.empty() ? "All of its frames" : move.name.c_str());
        CORE_ASSERT(scale > 0.0f);
        CORE_ASSERT(size.x > 0.0f);
    }
}
