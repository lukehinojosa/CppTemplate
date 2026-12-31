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
        constexpr ImU32 POINTED = IM_COL32(255, 205, 80, 255);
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

        // The curve with where it would go on to
        void drawNext(Overlay& overlay, const objects::Path& path, std::span<const Ground* const> grounds, Vector3 next)
        {
            const Vector3 middle = path.getObject().getWorldPosition();
            std::vector<Vector3> points = path.findShape(middle).points;
            points.push_back({ next.x - middle.x, points.empty() ? 0.0f : points.back().y, next.z - middle.z });
            const std::vector<Vector3> places = engine::walkCurve(points, path.isLoop, 0.5f);
            Vector3 last{};
            for (std::size_t i = 0; i < places.size(); i++)
            {
                Vector3 place = { middle.x + places[i].x, middle.y, middle.z + places[i].z };
                const Ground* pUnder = Ground::findUnder(grounds, place);
                place.y = (pUnder != nullptr ? pUnder->getHeight(place) : middle.y) + 0.05f;
                i > 0 ? overlay.line(last, place, INSIDE, 1.5f) : void();
                last = place;
            }
            CORE_ASSERT(!places.empty());
        }

        void drawPathMarks(Overlay& overlay, const Edits& edits, const WorldPainter& painter, bool isOther)
        {
            const objects::Path* pChosen = PathPainter::findPath(edits);
            const PathPainter& paths = painter.getPaths();
            const std::vector<const Ground*> grounds = Ground::listAll(*edits.getWorld());
            CORE_ASSERT(edits.getWorld() != nullptr);
            for (const objects::GameObject* pObject : edits.getWorld()->list())
            {
                const objects::Path* pPath = pObject->get<objects::Path>();
                pPath != nullptr && pPath->isInUse() ? drawPath(overlay, *pPath, pPath == pChosen) : void();
            }
            if (pChosen == nullptr)
            {
                const std::optional<Vector3> at = paths.getStart().has_value() ? paths.getStart() : painter.getPointed();
                at.has_value() ? drawRing(overlay, grounds, *at, PATH_KINDS[paths.kind].width * 0.5f, EDGE, 2.5f) : void();
                return;
            }
            const std::optional<PathPainter::Spot>& spot = paths.getSpot();
            for (std::size_t i = 0; i < pChosen->points.size(); i++)
            {
                const bool isIt = spot.has_value() && spot->isThere && spot->point == i;
                overlay.square(pChosen->findPlace(i), isIt ? 13.0f : 9.0f, isIt ? isOther ? AWAY : POINTED : EDGE);
            }
            if (spot.has_value() && !spot->isThere && !isOther)
            {
                overlay.square(spot->place, 9.0f, POINTED);
            }
            else if (!spot.has_value() && painter.getPointed().has_value() && !isOther)
            {
                drawNext(overlay, *pChosen, grounds, *painter.getPointed());
            }
        }

        // Where it's been said how water soaks in, around what's pointed at
        void drawSoaked(Overlay& overlay, const Ground& ground, Vector3 middle)
        {
            constexpr int REACH = 48; // Marks each way
            constexpr float WIDEST = 40.0f; // Metres that they reach
            const engine::Vector2 from = ground.toSquares(middle);
            const int apart = std::max((int)std::floor(WIDEST / ground.detail / (float)REACH), 1);
            const engine::PaintedGround& painted = ground.getPainted();
            CORE_ASSERT(ground.detail > 0.0f);
            for (int i = 0; i < (2 * REACH + 1) * (2 * REACH + 1); i++)
            {
                const engine::GroundPoint cell = { i % (2 * REACH + 1) - REACH, i / (2 * REACH + 1) - REACH };
                const engine::GroundPoint point = { ((int)std::lround(from.x) / apart + cell.x) * apart, ((int)std::lround(from.y) / apart + cell.z) * apart };
                const engine::PaintedGround::Soaking soaking = painted.getArea().has(point) ? painted.getSoaking(point) : engine::PaintedGround::Soaking{};
                if (soaking == engine::PaintedGround::Soaking{})
                {
                    continue;
                }
                const float share = std::clamp(std::sqrt(soaking.speed.value_or(0.0f) / 100.0f), 0.0f, 1.0f);
                const ImU32 drinks = IM_COL32(255, (int)std::lround(std::lerp(215.0f, 120.0f, share)), (int)std::lround(std::lerp(130.0f, 40.0f, share)), 220);
                const ImU32 color = !soaking.speed.has_value() ? IM_COL32(200, 160, 255, 220) : *soaking.speed > 0.0f ? drinks : IM_COL32(90, 170, 255, 220);
                overlay.square(ground.findPlace(point) + Vector3{ 0.0f, 0.05f, 0.0f }, 4.0f, color);
            }
        }

        [[nodiscard]] bool needsGround(const WorldPainter& painter)
        {
            const WorldPainter::Brush& brush = painter.brush;
            CORE_ASSERT((int)brush.page <= (int)Page::PATHS);
            return brush.page == Page::PATHS || brush.page == Page::SHAPE || brush.page == Page::SURFACES || (brush.page == Page::PLANTS && brush.planting == WorldPainter::Planting::GRASS);
        }
    }

    void drawPath(Overlay& overlay, const objects::Path& path, bool isChosen)
    {
        constexpr float OVER = 0.05f;
        const std::vector<Vector3> places = path.walk(isChosen ? 0.5f : 1.0f);
        const std::vector<const Ground*> grounds = Ground::listAll(path.getObject().getWorld());
        const auto findSide = [&grounds, &path](Vector3 place, Vector3 along, float side)
        {
            const float length = std::hypot(along.x, along.z);
            const float by = length > 1.0e-5f ? side * path.width * 0.5f / length : 0.0f;
            const Vector3 at = { place.x + along.z * by, place.y, place.z - along.x * by };
            const Ground* pUnder = Ground::findUnder(grounds, at);
            return Vector3{ at.x, (pUnder != nullptr ? pUnder->getHeight(at) : place.y) + OVER, at.z };
        };
        CORE_ASSERT(path.width > 0.0f);
        for (std::size_t i = 1; i < places.size(); i++)
        {
            const Vector3 over = { 0.0f, OVER, 0.0f };
            overlay.line(places[i - 1] + over, places[i] + over, isChosen ? EDGE : INSIDE, isChosen ? 2.5f : 1.5f);
            if (isChosen)
            {
                const Vector3 before = i > 1 ? places[i - 1] - places[i - 2] : places[i] - places[i - 1];
                const Vector3 along = places[i] - places[i - 1];
                overlay.line(findSide(places[i - 1], before, 1.0f), findSide(places[i], along, 1.0f), INSIDE, 1.5f);
                overlay.line(findSide(places[i - 1], before, -1.0f), findSide(places[i], along, -1.0f), INSIDE, 1.5f);
            }
        }
        CORE_ASSERT(path.points.empty() || !places.empty());
    }

    void drawWorldMarks(Overlay& overlay, const Edits& edits, const WorldPainter& painter, bool isOther)
    {
        const WorldPainter::Brush& brush = painter.brush;
        CORE_ASSERT(painter.isOn());
        CORE_ASSERT(edits.getWorld() != nullptr);
        if (brush.page == Page::PATHS)
        {
            drawPathMarks(overlay, edits, painter, isOther);
            const std::optional<PathPainter::Spot>& spot = painter.getPaths().getSpot();
            spot.has_value() ? drawLabel(overlay, spot->place, painter.describe(edits)) : void();
            return;
        }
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
            const Ground* pUnder = brush.page == Page::SURFACES && brush.paintsSoaking ? WorldPainter::findGround(edits) : nullptr;
            pUnder != nullptr ? drawSoaked(overlay, *pUnder, at) : void();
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
        case Page::SURFACES: return std::string(brush.paintsSoaking ? "Drag: change how water soaks in    Shift: up to the surface again" : "Drag: paint    Shift: back to grass") + REST;
        case Page::PLANTS:
            if (brush.planting == WorldPainter::Planting::YOURS && brush.yours.empty())
            {
                return "Choose what to plant in the World Painter first    Esc: done";
            }
            return std::string(brush.planting == WorldPainter::Planting::GRASS ? "Drag: grow grass    Shift: cut it" : "Drag: plant    Shift: take away") + REST;
        case Page::SKY: return std::string("Drag across the sky    Shift: the other way round") + REST;
        case Page::PATHS: return PathPainter::findPath(edits) == nullptr ? "Click where a path begins, or one that's there    Esc: done" : "Click: go on, or a point between    Drag a point: move it, with Ctrl up and down    Shift: take it away    Ctrl and the wheel: wider    Esc: finish this one";
        case Page::BLOCKS: return "Drag from corner to corner, or click    Ctrl and the wheel: taller    Esc: done";
        }
        return {};
    }
}
