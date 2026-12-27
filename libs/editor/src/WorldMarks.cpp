#include "WorldMarks.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <span>

#include <core/Assert.h>
#include <engine/Conversions.h>

namespace editor
{
    using engine::Vector3;
    using objects::Ground;
    using Page = WorldPainter::Page;

    namespace
    {
        constexpr ImU32 EDGE = IM_COL32(255, 255, 255, 235);
        constexpr ImU32 INSIDE = IM_COL32(255, 255, 255, 110);
        constexpr ImU32 AWAY = IM_COL32(255, 120, 105, 240);
        constexpr ImU32 BLOCK = IM_COL32(120, 190, 255, 240);
        constexpr float TURN = 2.0f * std::numbers::pi_v<float>;

        // Along the ground where there is some, just over it
        void drawRing(Overlay& overlay, std::span<const Ground* const> grounds, Vector3 middle, float radius, ImU32 color, float width)
        {
            constexpr int SIDES = 56;
            constexpr float OVER = 0.05f;
            Vector3 last{};
            CORE_ASSERT(radius > 0.0f);
            for (int i = 0; i <= SIDES; i++)
            {
                const float angle = (float)i / SIDES * TURN;
                Vector3 place = middle + Vector3{ std::cos(angle) * radius, 0.0f, std::sin(angle) * radius };
                const Ground* pUnder = Ground::findUnder(grounds, place);
                place.y = (pUnder != nullptr ? pUnder->getHeight(place) : middle.y) + OVER;
                i > 0 ? overlay.line(last, place, color, width) : void();
                last = place;
            }
            CORE_ASSERT(std::isfinite(last.y));
        }

        void drawBlock(Overlay& overlay, const BlockPlan& plan)
        {
            using Kind = BlockPlan::Kind;
            const engine::Quaternion turn = engine::fromEuler(0.0f, engine::toRadians(plan.turn), 0.0f);
            const auto find = [&plan, turn](float x, float y, float z) { return plan.middle + rotate(multiply({ x - 0.5f, y - 0.5f, z - 0.5f }, plan.size), turn); };
            CORE_ASSERT(plan.size.y > 0.0f);
            if (plan.kind == Kind::PILLAR)
            {
                const float radius = std::max(plan.size.x, plan.size.z) * 0.5f;
                overlay.circle(find(0.5f, 0.0f, 0.5f), { 0.0f, 1.0f, 0.0f }, radius, BLOCK, 2.0f);
                overlay.circle(find(0.5f, 1.0f, 0.5f), { 0.0f, 1.0f, 0.0f }, radius, BLOCK, 2.0f);
                return;
            }
            const bool isWalked = plan.kind == Kind::RAMP || plan.kind == Kind::STAIRS;
            const float front = isWalked ? 0.0f : 1.0f; // How high it is where it begins
            overlay.patch({ find(0, 0, 0), find(1, 0, 0), find(1, 0, 1), find(0, 0, 1) }, IM_COL32(120, 190, 255, 40), BLOCK);
            for (const float side : { 0.0f, 1.0f })
            {
                overlay.line(find(side, 0, 0), find(side, 1, 0), BLOCK, 2.0f);
                overlay.line(find(side, 1, 0), find(side, front, 1), BLOCK, 2.0f);
                front > 0.0f ? overlay.line(find(side, 0, 1), find(side, 1, 1), BLOCK, 2.0f) : void();
            }
            overlay.line(find(0, 1, 0), find(1, 1, 0), BLOCK, 2.0f);
            front > 0.0f ? overlay.line(find(0, 1, 1), find(1, 1, 1), BLOCK, 2.0f) : void();
            isWalked ? overlay.arrow(find(0.5f, 0, 1), find(0.5f, 1, 0), EDGE, 2.0f, 10.0f) : void();
            CORE_ASSERT(plan.size.x > 0.0f);
        }

        // As tall as most people are, for seeing how large things around are
        void drawPerson(Overlay& overlay, Vector3 feet)
        {
            constexpr ImU32 COLOR = IM_COL32(255, 205, 110, 255);
            const auto at = [feet](float x, float y) { return feet + Vector3{ x, y, 0.0f }; };
            CORE_ASSERT(std::isfinite(feet.x));
            overlay.sphere(at(0.0f, 1.62f), 0.13f, COLOR, 2.0f);
            overlay.line(at(0.0f, 1.48f), at(0.0f, 0.85f), COLOR, 3.0f);
            overlay.line(at(-0.12f, 0.0f), at(0.0f, 0.85f), COLOR, 3.0f);
            overlay.line(at(0.12f, 0.0f), at(0.0f, 0.85f), COLOR, 3.0f);
            overlay.line(at(-0.28f, 0.95f), at(0.0f, 1.4f), COLOR, 3.0f);
            overlay.line(at(0.28f, 0.95f), at(0.0f, 1.4f), COLOR, 3.0f);
            CORE_ASSERT(COLOR != EDGE);
        }

        void drawLabel(Overlay& overlay, Vector3 place, const std::string& text)
        {
            const std::optional<engine::Vector2> spot = overlay.getSight().find(place);
            if (!spot.has_value() || text.empty())
            {
                return;
            }
            const ImVec2 words = ImGui::CalcTextSize(text.c_str());
            const ImVec2 low = { spot->x + 18.0f, spot->y - words.y - 18.0f };
            CORE_ASSERT(words.x > 0.0f);
            overlay.getList().AddRectFilled({ low.x - 7.0f, low.y - 4.0f }, { low.x + words.x + 7.0f, low.y + words.y + 4.0f }, IM_COL32(18, 19, 22, 215), 5.0f);
            overlay.getList().AddText(low, IM_COL32(235, 238, 244, 255), text.c_str());
        }

        [[nodiscard]] bool needsGround(const WorldPainter& painter)
        {
            const WorldPainter::Brush& brush = painter.brush;
            CORE_ASSERT((int)brush.page <= (int)Page::BLOCKS);
            return brush.page == Page::SHAPE || brush.page == Page::SURFACES || (brush.page == Page::PLANTS && brush.planting == WorldPainter::Planting::GRASS);
        }
    }

    void drawWorldMarks(Overlay& overlay, const Edits& edits, const WorldPainter& painter, bool isOther)
    {
        const WorldPainter::Brush& brush = painter.brush;
        CORE_ASSERT(painter.isOn());
        CORE_ASSERT(edits.getWorld() != nullptr);
        if (!painter.getPointed().has_value())
        {
            return;
        }
        const Vector3 at = *painter.getPointed();
        const std::optional<BlockPlan> plan = painter.findPlan(edits);
        const float radius = brush.getSize() * 0.5f;
        const ImU32 color = isOther ? AWAY : EDGE;
        if (plan.has_value())
        {
            drawBlock(overlay, *plan);
            brush.showsPerson ? drawPerson(overlay, at + Vector3{ 1.0f, 0.0f, 0.0f }) : void();
        }
        else if (brush.page == Page::SKY)
        {
            overlay.circle(at, { 0.0f, 1.0f, 0.0f }, radius, isOther != brush.clears ? AWAY : EDGE, 2.5f);
        }
        else
        {
            const std::vector<const Ground*> grounds = Ground::listAll(*edits.getWorld());
            drawRing(overlay, grounds, at, radius, color, 2.5f);
            brush.page == Page::SHAPE && brush.soft < 0.95f ? drawRing(overlay, grounds, at, radius * (1.0f - brush.soft), INSIDE, 1.5f) : void();
        }
        drawLabel(overlay, at, painter.describe(edits));
    }

    std::string describeMouse(const Edits& edits, const WorldPainter& painter)
    {
        constexpr const char* REST = "    Ctrl and the wheel: larger    Esc: done";
        const WorldPainter::Brush& brush = painter.brush;
        CORE_ASSERT(edits.getWorld() != nullptr);
        CORE_ASSERT(painter.isOn());
        if (needsGround(painter) && WorldPainter::findGround(edits) == nullptr)
        {
            return "There's no ground here yet. Make some in the World Painter.    Esc: done";
        }
        switch (brush.page)
        {
        case Page::SHAPE:
        {
            constexpr std::array<const char*, 6> DOES = { "Hold: raise the ground    Shift: dig", "Hold: dig    Shift: raise the ground", "Drag: smooth it out", "Drag: make it as high as where you began", "Drag from where it begins to where it ends", "Hold: make it bumpy" };
            return std::string(DOES[(std::size_t)brush.shaping]) + REST;
        }
        case Page::SURFACES: return std::string("Drag: paint    Shift: back to grass") + REST;
        case Page::PLANTS:
            if (brush.planting == WorldPainter::Planting::YOURS && brush.yours.empty())
            {
                return "Choose what to plant in the World Painter first    Esc: done";
            }
            return std::string(brush.planting == WorldPainter::Planting::GRASS ? "Drag: grow grass    Shift: cut it" : "Drag: plant    Shift: take away") + REST;
        case Page::SKY: return std::string("Drag across the sky    Shift: the other way round") + REST;
        case Page::BLOCKS: return "Drag from corner to corner, or click    Ctrl and the wheel: taller    Esc: done";
        }
        return {};
    }
}
