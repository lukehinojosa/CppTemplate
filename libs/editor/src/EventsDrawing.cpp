#include <algorithm>
#include <cmath>

#include <IconsFontAwesome6.h>

#include <core/Assert.h>

#include "EventsWindow.h"
#include "Look.h"

// How the Event System window looks
namespace editor
{
    using engine::Vector2;

    namespace
    {
        constexpr float LETTER_SIZE = 15.0f; // That the chart is laid out for
        constexpr float PORT = 4.5f; // Half as wide as it is
        constexpr float SMALLEST_TEXT = 5.0f; // In pixels, as less can't be read
        constexpr float PILL = 22.0f;
        constexpr float BESIDE = 30.0f; // Between lines that go the same way
        constexpr float GRID = 24.0f;
        constexpr int POINTS = 20; // Of each curve
        constexpr float FADED = 0.22f;
        constexpr ImU32 LINK_COLOR = IM_COL32(174, 187, 204, 255);
        constexpr ImU32 CODE_COLOR = IM_COL32(138, 138, 142, 255);
        constexpr ImU32 EVENT_COLOR = IM_COL32(169, 124, 250, 255);
        constexpr ImU32 EVENT_FILL = IM_COL32(47, 42, 58, 255);
        constexpr ImU32 BOX_FILL = IM_COL32(48, 48, 51, 255);
        constexpr ImU32 HEAD_FILL = IM_COL32(64, 64, 68, 255);
        constexpr ImU32 BOX_EDGE = IM_COL32(82, 82, 87, 255);
        constexpr ImU32 PILL_FILL = IM_COL32(58, 58, 62, 255);

        ImU32 fade(ImU32 color, float alpha)
        {
            const ImU32 opacity = (color >> IM_COL32_A_SHIFT) & 0xFF;
            CORE_ASSERT(alpha >= 0.0f && alpha <= 1.0f);
            return (color & ~IM_COL32_A_MASK) | ((ImU32)((float)opacity * alpha) << IM_COL32_A_SHIFT);
        }

        ImU32 mix(ImU32 from, const ImVec4& to, float share)
        {
            const ImVec4 start = ImGui::ColorConvertU32ToFloat4(from);
            const auto blend = [share](float a, float b) { return a + (b - a) * share; };
            CORE_ASSERT(share >= 0.0f && share <= 1.0f);
            return ImGui::ColorConvertFloat4ToU32({ blend(start.x, to.x), blend(start.y, to.y), blend(start.z, to.z), start.w });
        }

        // What's that far along it, from 0 to 1
        ImVec2 findAlong(const std::vector<ImVec2>& points, float share)
        {
            const float at = share * (float)(points.size() - 1);
            const std::size_t before = std::min((std::size_t)at, points.size() - 2);
            const float rest = at - (float)before;
            CORE_ASSERT(points.size() > 1);
            CORE_ASSERT(share >= 0.0f && share <= 1.0f);
            return { points[before].x + (points[before + 1].x - points[before].x) * rest, points[before].y + (points[before + 1].y - points[before].y) * rest };
        }

        void addCurve(std::vector<ImVec2>& points, ImVec2 from, ImVec2 fromPull, ImVec2 toPull, ImVec2 to)
        {
            CORE_ASSERT(POINTS > 1);
            for (int i = points.empty() ? 0 : 1; i <= POINTS; i++)
            {
                const float t = (float)i / (float)POINTS;
                const float u = 1.0f - t;
                const float a = u * u * u;
                const float b = 3.0f * u * u * t;
                const float c = 3.0f * u * t * t;
                const float d = t * t * t;
                points.push_back({ a * from.x + b * fromPull.x + c * toPull.x + d * to.x, a * from.y + b * fromPull.y + c * toPull.y + d * to.y });
            }
        }

        void drawDashes(ImDrawList& list, const std::vector<ImVec2>& points, ImU32 color, float width, float dash)
        {
            float along = 0.0f; // Since the last dash started
            CORE_ASSERT(dash > 0.0f);
            for (std::size_t i = 1; i < points.size(); i++)
            {
                const ImVec2 from = points[i - 1];
                const ImVec2 way = { points[i].x - from.x, points[i].y - from.y };
                const float length = std::sqrt(way.x * way.x + way.y * way.y);
                float done = 0.0f;
                // Bounded: each round goes on by a part of a dash, along a line that's no longer than the chart
                while (done < length)
                {
                    const bool isDrawn = along < dash;
                    const float step = std::min(length - done, (isDrawn ? dash : dash * 1.7f) - along + 0.01f);
                    if (isDrawn)
                    {
                        list.AddLine({ from.x + way.x * done / length, from.y + way.y * done / length }, { from.x + way.x * (done + step) / length, from.y + way.y * (done + step) / length }, color, width);
                    }
                    done += step;
                    along = along + step >= dash * 1.7f ? 0.0f : along + step;
                }
            }
            CORE_ASSERT(along >= 0.0f);
        }

        void drawArrow(ImDrawList& list, ImVec2 at, float size, ImU32 color, bool isFull)
        {
            CORE_ASSERT(size > 0.0f);
            const ImVec2 high = { at.x - size, at.y - size };
            const ImVec2 low = { at.x - size, at.y + size };
            const ImVec2 tip = { at.x + size, at.y };
            isFull ? list.AddTriangleFilled(high, tip, low, color) : list.AddTriangle(high, tip, low, color, 1.2f);
        }
    }

    float EventsWindow::measure(std::string_view text)
    {
        const ImGuiIO& io = ImGui::GetIO();
        CORE_ASSERT(io.Fonts != nullptr);
        if (io.FontDefault == nullptr || !io.Fonts->TexIsBuilt) // As when nothing has been drawn yet
        {
            return (float)text.size() * LETTER_SIZE * 0.5f;
        }
        return io.FontDefault->CalcTextSizeA(LETTER_SIZE, FLT_MAX, 0.0f, text.data(), text.data() + text.size()).x;
    }

    bool EventsWindow::isChosen(const EventChart::Box& box) const
    {
        if (!mChosenLinks.empty() || !mChosenText.empty()) // Their objects are chosen too, for the Inspector
        {
            return false;
        }
        if (box.kind == EventChart::Box::Kind::EVENT)
        {
            return "event:" + getEditor().getChosenEvent() == box.key;
        }
        const Edits::Ids& chosen = getEditor().getChosenEdits().getChosen();
        CORE_ASSERT(!box.key.empty());
        return std::any_of(box.objects.begin(), box.objects.end(), [&chosen](objects::Id id) { return std::find(chosen.begin(), chosen.end(), id) != chosen.end(); });
    }

    bool EventsWindow::isChosen(const EventChart::Line& line) const
    {
        CORE_ASSERT(!line.text.empty());
        const auto isIt = [this](const EventChart::Part& part) { return std::find(mChosenLinks.begin(), mChosenLinks.end(), part) != mChosenLinks.end(); };
        return line.isCode() ? line.text == mChosenText : std::any_of(line.links.begin(), line.links.end(), isIt);
    }

    ImVec2 EventsWindow::findPort(std::size_t box, std::size_t port, bool isOut) const
    {
        const EventChart::Box& shown = mChart.getBoxes()[box];
        const Vector2 place = getPlace(box);
        CORE_ASSERT(port < (isOut ? shown.outs : shown.ins).size() || shown.kind != EventChart::Box::Kind::OBJECT);
        const float width = isOut ? ChartShape::findSize(shown, measure).x : 0.0f;
        const float down = shown.kind == EventChart::Box::Kind::OBJECT ? ChartShape::findPort(shown, port) : ChartShape::EVENT_HEIGHT * 0.5f;
        return mSight.show({ place.x + width, place.y + down });
    }

    EventsWindow::Path EventsWindow::makePath(const EventChart::Line& line) const
    {
        const ImVec2 from = findPort(line.from.box, line.from.port, true);
        const ImVec2 to = findPort(line.to.box, line.to.port, false);
        const float scale = mSight.scale;
        const float across = to.x - from.x;
        const bool isBack = across < 20.0f * scale;
        const float pull = isBack ? 70.0f * scale : std::clamp(across * 0.5f, 20.0f * scale, 160.0f * scale);
        Path path;
        path.middle = { (from.x + to.x) * 0.5f, (from.y + to.y) * 0.5f + (float)line.beside * BESIDE * scale };
        CORE_ASSERT(line.from.box < mChart.getBoxes().size() && line.to.box < mChart.getBoxes().size());
        if (isBack)
        {
            const EventChart::Box& start = mChart.getBoxes()[line.from.box];
            const float bottom = mSight.show({ 0.0f, getPlace(line.from.box).y + ChartShape::findSize(start, measure).y }).y;
            const bool isLevel = std::abs(to.y - from.y) < 90.0f * scale;
            path.middle.y = isLevel ? std::max(bottom, std::max(from.y, to.y)) + (20.0f + 12.0f * (float)line.from.port + BESIDE * (float)line.beside) * scale : path.middle.y; // Round below it
        }
        if (!isBack && line.steps.empty() && line.beside == 0)
        {
            addCurve(path.points, from, { from.x + pull, from.y }, { to.x - pull, to.y }, to);
            path.middle = path.points[path.points.size() / 2];
            return path;
        }
        const float half = isBack ? -std::max(40.0f * scale, -across * 0.25f) : pull * 0.5f;
        const float ends = isBack ? pull : pull * 0.5f;
        addCurve(path.points, from, { from.x + ends, from.y }, { path.middle.x - half, path.middle.y }, path.middle);
        addCurve(path.points, path.middle, { path.middle.x + half, path.middle.y }, { to.x - ends, to.y }, to);
        CORE_ASSERT(path.points.size() > 2);
        return path;
    }

    void EventsWindow::drawText(ImDrawList& list, ImVec2 at, float width, ImU32 color, const std::string& text, float size) const
    {
        ImFont* pFont = ImGui::GetFont();
        const float height = std::round(LETTER_SIZE * mSight.scale * size);
        if (height < SMALLEST_TEXT || text.empty() || width <= 0.0f)
        {
            return;
        }
        const char* pEnd = text.c_str() + text.size();
        const char* pRest = nullptr;
        const float needed = pFont->CalcTextSizeA(height, FLT_MAX, 0.0f, text.c_str(), pEnd).x;
        const ImVec2 place = { std::round(at.x), std::round(at.y - height * 0.5f) };
        if (needed <= width + 2.0f)
        {
            list.AddText(pFont, height, place, color, text.c_str(), pEnd);
            return;
        }
        const float dots = pFont->CalcTextSizeA(height, FLT_MAX, 0.0f, "...").x;
        const float shown = pFont->CalcTextSizeA(height, std::max(1.0f, width - dots), 0.0f, text.c_str(), pEnd, &pRest).x;
        CORE_ASSERT(pRest != nullptr && pRest <= pEnd);
        list.AddText(pFont, height, place, color, text.c_str(), pRest);
        list.AddText(pFont, height, { place.x + shown, place.y }, color, "...");
    }

    void EventsWindow::drawGrid(ImDrawList& list) const
    {
        const ImVec2 end = { mSight.corner.x + mSight.size.x, mSight.corner.y + mSight.size.y };
        list.AddRectFilled(mSight.corner, end, IM_COL32(34, 34, 36, 255));
        const float gap = GRID * (mSight.scale < 0.5f ? 5.0f : 1.0f);
        CORE_ASSERT(mSight.scale > 0.0f);
        const Vector2 first = mSight.find(mSight.corner);
        const int columns = (int)(mSight.size.x / (gap * mSight.scale)) + 2;
        const int rows = (int)(mSight.size.y / (gap * mSight.scale)) + 2;
        for (int i = 0; i < columns; i++)
        {
            const float number = std::floor(first.x / gap) + (float)i;
            const float x = std::round(mSight.show({ number * gap, 0.0f }).x);
            list.AddLine({ x, mSight.corner.y }, { x, end.y }, std::fmod(number, 5.0f) == 0.0f ? IM_COL32(255, 255, 255, 13) : IM_COL32(255, 255, 255, 6));
        }
        for (int i = 0; i < rows; i++)
        {
            const float number = std::floor(first.y / gap) + (float)i;
            const float y = std::round(mSight.show({ 0.0f, number * gap }).y);
            list.AddLine({ mSight.corner.x, y }, { end.x, y }, std::fmod(number, 5.0f) == 0.0f ? IM_COL32(255, 255, 255, 13) : IM_COL32(255, 255, 255, 6));
        }
        CORE_ASSERT(columns > 0 && rows > 0);
    }

    void EventsWindow::drawLine(ImDrawList& list, const EventChart::Line& line) const
    {
        const Path path = makePath(line);
        const EventChart::Box& from = mChart.getBoxes()[line.from.box];
        const EventChart::Box& to = mChart.getBoxes()[line.to.box];
        const bool isIt = isChosen(line);
        const std::size_t which = (std::size_t)(&line - mChart.getLines().data());
        const bool isHovered = mHovered.kind == Hit::Kind::LINE && mHovered.line == which;
        const float alpha = isFound(from) || isFound(to) ? (line.isOff ? 0.45f : 1.0f) : FADED;
        const ImU32 usual = !line.problem.empty() ? ImGui::GetColorU32(FAILURE_COLOR) : line.isCode() ? CODE_COLOR : LINK_COLOR;
        const ChartCounts::Count count = hasCounts() ? mCounts.getLine(which) : ChartCounts::Count();
        const float glow = ChartCounts::findGlow(count, getEditor().getPlayer().getHistory().getSeconds());
        const ImU32 color = fade(mix(isIt ? ImGui::GetColorU32(PLAYING_COLOR) : usual, HAPPENED_COLOR, glow), alpha);
        const float width = std::max(1.0f, (isIt || isHovered ? 2.6f : 1.6f + glow) * std::min(1.0f, mSight.scale));
        CORE_ASSERT(path.points.size() > 1);
        if (glow > 0.0f)
        {
            list.AddPolyline(path.points.data(), (int)path.points.size(), fade(ImGui::GetColorU32(HAPPENED_COLOR), glow * 0.25f * alpha), ImDrawFlags_None, width + 7.0f * mSight.scale);
        }
        if (line.isCode() || !line.problem.empty() || line.isOff)
        {
            drawDashes(list, path.points, color, width, (line.isCode() ? 6.0f : 3.0f) * mSight.scale);
        }
        else
        {
            list.AddPolyline(path.points.data(), (int)path.points.size(), color, ImDrawFlags_None, width);
        }
        const float size = PORT * mSight.scale;
        list.AddCircleFilled(path.points.front(), size, color);
        drawArrow(list, path.points.back(), size, color, true);
        drawSteps(list, line, path.middle, alpha);
        drawHappened(list, line, path);
        if (isIt && !line.isCode()) // To take hold of either end by
        {
            CORE_ASSERT(path.points.size() > 5);
            list.AddCircleFilled(path.points[3], size, ImGui::GetColorU32(PLAYING_COLOR));
            list.AddCircleFilled(path.points[path.points.size() - 4], size, ImGui::GetColorU32(PLAYING_COLOR));
        }
    }

    void EventsWindow::drawHappened(ImDrawList& list, const EventChart::Line& line, const Path& path) const
    {
        const std::size_t which = (std::size_t)(&line - mChart.getLines().data());
        CORE_ASSERT(path.points.size() > 5);
        if (hasStop(listStops(line)))
        {
            drawStop(list, path.points[path.points.size() / 5]);
        }
        if (!hasCounts())
        {
            return;
        }
        const ChartCounts::Count& count = mCounts.getLine(which);
        const double now = getEditor().getPlayer().getHistory().getSeconds();
        const std::optional<float> way = ChartCounts::findWay(count, now);
        if (way.has_value())
        {
            list.AddCircleFilled(findAlong(path.points, *way), PORT * mSight.scale * 1.5f, ImGui::GetColorU32(HAPPENED_COLOR));
        }
        const float held = ChartCounts::findHeldGlow(count, now);
        if (held > 0.0f && line.steps.empty()) // Or its steps show it
        {
            list.AddCircleFilled(path.middle, PORT * mSight.scale * 1.5f, fade(ImGui::GetColorU32(WARNING_COLOR), held));
        }
        if (count.times > 0)
        {
            const float half = line.steps.empty() ? 0.0f : 0.5f * mSight.scale; // On the corner of the last of its steps
            drawCount(list, { path.middle.x + (measureSteps(line) + 4.0f) * half, path.middle.y - PILL * half }, count.times, ChartCounts::findGlow(count, now));
        }
        CORE_ASSERT(count.times >= 0);
    }

    void EventsWindow::drawCount(ImDrawList& list, ImVec2 middle, int times, float glow) const
    {
        constexpr float SIZE = 0.82f; // Of the letters
        const std::string text = "\xC3\x97 " + std::to_string(times);
        const float scale = mSight.scale;
        const float width = measure(text) * SIZE * scale;
        const ImVec2 half = { width * 0.5f + 6.0f * scale, 8.0f * scale };
        const ImU32 color = ImGui::GetColorU32(HAPPENED_COLOR);
        CORE_ASSERT(times > 0);
        CORE_ASSERT(glow >= 0.0f && glow <= 1.0f);
        const ImVec2 low = { middle.x - half.x, middle.y - half.y };
        const ImVec2 high = { middle.x + half.x, middle.y + half.y };
        list.AddRectFilled(low, high, mix(IM_COL32(30, 40, 33, 255), HAPPENED_COLOR, glow * 0.6f), half.y);
        list.AddRect(low, high, fade(color, 0.45f + 0.55f * glow), half.y);
        drawText(list, { middle.x - width * 0.5f, middle.y }, width + 4.0f, glow > 0.4f ? IM_COL32_WHITE : color, text, SIZE);
    }

    void EventsWindow::drawStop(ImDrawList& list, ImVec2 at) const
    {
        const float size = std::max(3.0f, 5.5f * mSight.scale);
        CORE_ASSERT(mSight.scale > 0.0f);
        list.AddCircleFilled(at, size, ImGui::GetColorU32(FAILURE_COLOR));
        list.AddCircle(at, size, IM_COL32(34, 34, 36, 255), 0, 1.5f);
    }

    float EventsWindow::measureSteps(const EventChart::Line& line)
    {
        float whole = 0.0f;
        for (const std::string& step : line.steps)
        {
            whole += ChartShape::findStepWidth(step, measure) + 4.0f;
        }
        CORE_ASSERT(whole >= 0.0f);
        return whole;
    }

    void EventsWindow::drawSteps(ImDrawList& list, const EventChart::Line& line, ImVec2 middle, float alpha) const
    {
        const float whole = measureSteps(line);
        const float scale = mSight.scale;
        const std::size_t which = (std::size_t)(&line - mChart.getLines().data());
        const float held = hasCounts() ? ChartCounts::findHeldGlow(mCounts.getLine(which), getEditor().getPlayer().getHistory().getSeconds()) : 0.0f;
        const ImU32 edge = mix(isChosen(line) ? ImGui::GetColorU32(PLAYING_COLOR) : IM_COL32(104, 104, 110, 255), WARNING_COLOR, held);
        float x = middle.x - (whole - 4.0f) * scale * 0.5f;
        CORE_ASSERT(whole >= 0.0f);
        for (const std::string& step : line.steps)
        {
            const float width = ChartShape::findStepWidth(step, measure) * scale;
            const ImVec2 low = { x, middle.y - PILL * scale * 0.5f };
            const ImVec2 high = { x + width, middle.y + PILL * scale * 0.5f };
            list.AddRectFilled(low, high, fade(mix(PILL_FILL, WARNING_COLOR, held * 0.3f), std::max(alpha, 0.6f)), PILL * scale * 0.5f);
            list.AddRect(low, high, fade(edge, alpha), PILL * scale * 0.5f, ImDrawFlags_None, 1.0f + held);
            drawText(list, { x + 10.0f * scale, middle.y }, width - 18.0f * scale, fade(ImGui::GetColorU32(ImGuiCol_Text), alpha), step);
            x += width + 4.0f * scale;
        }
        CORE_ASSERT(scale > 0.0f);
    }

    void EventsWindow::drawEvent(ImDrawList& list, std::size_t which, float alpha) const
    {
        const EventChart::Box& box = mChart.getBoxes()[which];
        const Vector2 size = ChartShape::findSize(box, measure);
        const float scale = mSight.scale;
        const ImVec2 low = mSight.show(getPlace(which));
        const ImVec2 high = { low.x + size.x * scale, low.y + size.y * scale };
        const bool isGone = box.kind == EventChart::Box::Kind::GONE;
        const bool isIt = isChosen(box);
        const ImU32 usual = isGone ? ImGui::GetColorU32(FAILURE_COLOR) : EVENT_COLOR;
        const ChartCounts::Count count = hasCounts() ? mCounts.getBox(which) : ChartCounts::Count();
        const float glow = ChartCounts::findGlow(count, getEditor().getPlayer().getHistory().getSeconds());
        const ImU32 color = fade(mix(isIt ? ImGui::GetColorU32(PLAYING_COLOR) : usual, HAPPENED_COLOR, glow), alpha);
        CORE_ASSERT(box.pIcon != nullptr);
        list.AddRectFilled(low, high, fade(isGone ? BOX_FILL : EVENT_FILL, alpha), size.y * scale * 0.5f);
        list.AddRect(low, high, color, size.y * scale * 0.5f, ImDrawFlags_None, isIt || (mHovered.kind == Hit::Kind::BOX && mHovered.box == which) ? 2.4f : 1.5f);
        const float middle = (low.y + high.y) * 0.5f;
        const float room = (size.x - 54.0f) * scale;
        drawText(list, { low.x + 16.0f * scale, middle }, 24.0f * scale, color, box.pIcon);
        drawText(list, { low.x + 38.0f * scale, middle - (box.note.empty() ? 0.0f : 7.0f * scale) }, room, fade(ImGui::GetColorU32(ImGuiCol_Text), alpha), box.title);
        drawText(list, { low.x + 38.0f * scale, middle + 9.0f * scale }, room, fade(ImGui::GetColorU32(ImGuiCol_TextDisabled), alpha), box.note, 0.86f);
        if (!isGone)
        {
            drawArrow(list, { low.x, middle }, PORT * scale, color, true);
            list.AddCircleFilled({ high.x, middle }, PORT * scale, color);
        }
        if (count.times > 0)
        {
            drawCount(list, { high.x - 26.0f * scale, low.y }, count.times, glow);
        }
        if (hasStop(listStops(box, {})))
        {
            drawStop(list, { low.x + 14.0f * scale, low.y + 1.0f * scale });
        }
        CORE_ASSERT(high.x > low.x);
    }

    void EventsWindow::drawBox(ImDrawList& list, std::size_t which) const
    {
        const EventChart::Box& box = mChart.getBoxes()[which];
        const float alpha = isFound(box) ? 1.0f : FADED;
        const Vector2 size = ChartShape::findSize(box, measure);
        const float scale = mSight.scale;
        const ImVec2 low = mSight.show(getPlace(which));
        const ImVec2 high = { low.x + size.x * scale, low.y + size.y * scale };
        if (high.x < mSight.corner.x - 20.0f || high.y < mSight.corner.y - 20.0f || low.x > mSight.corner.x + mSight.size.x + 20.0f || low.y > mSight.corner.y + mSight.size.y + 20.0f)
        {
            return;
        }
        if (box.kind != EventChart::Box::Kind::OBJECT)
        {
            drawEvent(list, which, alpha);
            return;
        }
        const bool isHovered = mHovered.kind == Hit::Kind::BOX && mHovered.box == which;
        const bool isIt = isChosen(box);
        const float round = 4.0f * scale;
        const float head = low.y + ChartShape::HEAD * scale;
        list.AddRectFilled(low, high, fade(BOX_FILL, alpha), round);
        list.AddRectFilled(low, { high.x, head }, fade(HEAD_FILL, alpha), round, size.y > ChartShape::HEAD ? ImDrawFlags_RoundCornersTop : ImDrawFlags_RoundCornersAll);
        list.AddRect(low, high, fade(isIt ? ImGui::GetColorU32(PLAYING_COLOR) : isHovered ? IM_COL32(130, 130, 138, 255) : BOX_EDGE, alpha), round, ImDrawFlags_None, isIt ? 2.0f : 1.0f);
        const ImU32 color = fade(box.isOff ? ImGui::GetColorU32(ImGuiCol_TextDisabled) : ImGui::GetColorU32(box.isPrefab ? PREFAB_COLOR : ImGui::GetStyleColorVec4(ImGuiCol_Text)), alpha);
        const float middle = (low.y + head) * 0.5f;
        const std::string count = box.objects.size() > 1 ? "\xC3\x97 " + std::to_string(box.objects.size()) : std::string();
        const std::string mark = count + (box.isGlobal ? std::string(count.empty() ? "" : "  ") + ICON_FA_GLOBE : std::string());
        const float markWidth = mark.empty() ? 0.0f : measure(mark) + 12.0f;
        CORE_ASSERT(box.pIcon != nullptr);
        drawText(list, { low.x + 9.0f * scale, middle }, 24.0f * scale, color, box.pIcon);
        drawText(list, { low.x + 32.0f * scale, middle }, (size.x - 38.0f - markWidth) * scale, color, box.title);
        drawText(list, { high.x - (markWidth - 2.0f) * scale, middle }, markWidth * scale, fade(ImGui::GetColorU32(ImGuiCol_TextDisabled), alpha), mark);
        drawPorts(list, which, alpha);
        CORE_ASSERT(high.y > low.y);
    }

    void EventsWindow::drawPorts(ImDrawList& list, std::size_t which, float alpha) const
    {
        const EventChart::Box& box = mChart.getBoxes()[which];
        const float scale = mSight.scale;
        const float width = ChartShape::findSize(box, measure).x;
        const ImU32 text = fade(ImGui::GetColorU32(box.isOff ? ImGuiCol_TextDisabled : ImGuiCol_Text), alpha);
        const double now = getEditor().getPlayer().getHistory().getSeconds();
        CORE_ASSERT(box.kind == EventChart::Box::Kind::OBJECT);
        for (const bool isOut : { false, true })
        {
            const std::vector<EventChart::Port>& ports = isOut ? box.outs : box.ins;
            for (std::size_t i = 0; i < ports.size(); i++)
            {
                const EventChart::Port& port = ports[i];
                const ImVec2 at = findPort(which, i, isOut);
                const Hit::Kind kind = isOut ? Hit::Kind::OUT : Hit::Kind::IN;
                const bool isHovered = mHovered.kind == kind && mHovered.box == which && mHovered.port == i;
                const float size = PORT * scale * (isHovered ? 1.5f : 1.0f);
                const float glow = isOut && hasCounts() ? ChartCounts::findGlow(mCounts.getOut(which, i), now) : 0.0f;
                const ImU32 color = fade(mix(isHovered ? ImGui::GetColorU32(PLAYING_COLOR) : port.isHearing ? CODE_COLOR : LINK_COLOR, HAPPENED_COLOR, glow), alpha);
                const std::vector<EventChart::Port>& others = isOut ? box.ins : box.outs;
                const float label = measure(port.label);
                const float other = i < others.size() ? measure(others[i].label) + 20.0f : 0.0f;
                const float room = std::min(label, std::max(width - 24.0f - other, (width - 40.0f) * 0.5f));
                if (isOut)
                {
                    list.AddCircleFilled(at, size, fade(BOX_FILL, alpha));
                    port.isLinked || isHovered || glow > 0.0f ? list.AddCircleFilled(at, size, color) : list.AddCircle(at, size, color, 0, 1.2f);
                }
                else
                {
                    drawArrow(list, at, size, color, port.isLinked || isHovered);
                }
                CORE_ASSERT(room > 0.0f || port.label.empty());
                drawText(list, { isOut ? at.x - (room + 12.0f) * scale : at.x + 12.0f * scale, at.y }, room * scale, mix(text, HAPPENED_COLOR, glow), port.label);
                if (isOut && hasStop(listStops(box, i)))
                {
                    drawStop(list, { at.x + 11.0f * scale, at.y - 8.0f * scale });
                }
            }
        }
    }

    void EventsWindow::drawDrag(ImDrawList& list) const
    {
        const ImVec2 mouse = ImGui::GetIO().MousePos;
        const ImU32 color = ImGui::GetColorU32(PLAYING_COLOR);
        if (mDrag.kind == Drag::Kind::AREA && mDrag.hasMoved)
        {
            const ImVec2 low = { std::min(mDrag.start.x, mouse.x), std::min(mDrag.start.y, mouse.y) };
            const ImVec2 high = { std::max(mDrag.start.x, mouse.x), std::max(mDrag.start.y, mouse.y) };
            list.AddRectFilled(low, high, fade(color, 0.15f));
            list.AddRect(low, high, color);
            return;
        }
        const std::vector<EventChart::Box>& boxes = mChart.getBoxes();
        const bool isPicking = mPicker.isOpen() && mPickedFrom.box < boxes.size() && mPickedFrom.port < boxes[mPickedFrom.box].outs.size();
        if (mDrag.kind != Drag::Kind::TO && mDrag.kind != Drag::Kind::FROM && !isPicking)
        {
            return;
        }
        const bool isTo = isPicking || mDrag.kind == Drag::Kind::TO;
        const Hit& hit = isPicking ? mPickedFrom : mDrag.hit;
        const ImVec2 fixed = findPort(hit.box, hit.port, isTo);
        const ImVec2 from = isTo ? fixed : mouse;
        const ImVec2 to = isPicking ? mSight.show(mPending.at) : isTo ? mouse : fixed;
        const float pull = std::clamp(std::abs(to.x - from.x) * 0.5f, 20.0f * mSight.scale, 160.0f * mSight.scale);
        CORE_ASSERT(hit.box < boxes.size());
        std::vector<ImVec2> points;
        addCurve(points, from, { from.x + pull, from.y }, { to.x - pull, to.y }, to);
        list.AddPolyline(points.data(), (int)points.size(), color, ImDrawFlags_None, 2.4f);
        list.AddCircleFilled(from, PORT * mSight.scale, color);
        drawArrow(list, to, PORT * mSight.scale, color, true);
        CORE_ASSERT(points.size() > 1);
    }

    void EventsWindow::drawLegend(ImDrawList& list) const
    {
        const ImU32 text = ImGui::GetColorU32(ImGuiCol_TextDisabled);
        const float height = ImGui::GetFontSize();
        const float y = mSight.corner.y + mSight.size.y - height * 1.4f;
        const char* pMade = "Made here";
        const char* pCode = "Written in C++";
        float x = mSight.corner.x + mSight.size.x - 16.0f - ImGui::CalcTextSize(pCode).x;
        CORE_ASSERT(height > 0.0f);
        list.AddText({ x, y }, text, pCode);
        drawDashes(list, { { x - 34.0f, y + height * 0.5f }, { x - 8.0f, y + height * 0.5f } }, CODE_COLOR, 1.6f, 5.0f);
        x -= 54.0f + ImGui::CalcTextSize(pMade).x;
        if (x - 40.0f > mSight.corner.x)
        {
            list.AddText({ x, y }, text, pMade);
            list.AddLine({ x - 34.0f, y + height * 0.5f }, { x - 8.0f, y + height * 0.5f }, LINK_COLOR, 1.6f);
        }
        const char* pJust = "Just happened";
        x -= 54.0f + ImGui::CalcTextSize(pJust).x;
        if (mIsCounting && x - 40.0f > mSight.corner.x)
        {
            list.AddText({ x, y }, text, pJust);
            list.AddLine({ x - 34.0f, y + height * 0.5f }, { x - 8.0f, y + height * 0.5f }, ImGui::GetColorU32(HAPPENED_COLOR), 2.6f);
        }
    }

    void EventsWindow::drawChart(ImDrawList& list) const
    {
        drawGrid(list);
        for (const bool isLast : { false, true })
        {
            for (const EventChart::Line& line : mChart.getLines())
            {
                if (isChosen(line) == isLast)
                {
                    drawLine(list, line);
                }
            }
        }
        for (std::size_t i = 0; i < mChart.getBoxes().size(); i++)
        {
            drawBox(list, i);
        }
        drawDrag(list);
        drawLegend(list);
        CORE_ASSERT(mSight.size.x > 0.0f);
        if (mChart.getBoxes().empty())
        {
            const char* pText = mWish.show == EventChart::Show::CHOSEN ? "What's chosen has nothing to do with any event yet" : "Nothing is linked yet. Drag an object in from the Hierarchy, or add one with +.";
            const ImVec2 size = ImGui::CalcTextSize(pText);
            list.AddText({ mSight.corner.x + (mSight.size.x - size.x) * 0.5f, mSight.corner.y + mSight.size.y * 0.45f }, ImGui::GetColorU32(ImGuiCol_TextDisabled), pText);
        }
    }

    std::string EventsWindow::describeHovered() const
    {
        const bool isCounted = hasCounts();
        CORE_ASSERT(mHovered.box < mChart.getBoxes().size() || mHovered.kind == Hit::Kind::NONE || mHovered.kind == Hit::Kind::LINE);
        if (isCounted && mHovered.kind == Hit::Kind::LINE)
        {
            CORE_ASSERT(mHovered.line < mChart.getLines().size());
            return describeCount(mCounts.getLine(mHovered.line), mChart.getLines()[mHovered.line].isCode() ? "Happened" : "Done");
        }
        if (isCounted && mHovered.kind == Hit::Kind::OUT && mChart.getBoxes()[mHovered.box].kind == EventChart::Box::Kind::OBJECT)
        {
            return describeCount(mCounts.getOut(mHovered.box, mHovered.port), "Happened");
        }
        return isCounted && mHovered.kind != Hit::Kind::NONE && mHovered.kind != Hit::Kind::LINE ? describeCount(mCounts.getBox(mHovered.box), "Happened") : std::string();
    }

    void EventsWindow::drawTip() const
    {
        const std::vector<EventChart::Box>& boxes = mChart.getBoxes();
        std::string text;
        if (mHovered.kind == Hit::Kind::LINE)
        {
            const EventChart::Line& line = mChart.getLines()[mHovered.line];
            text = line.text + (line.links.size() > 1 ? "\nThe same for " + std::to_string(line.links.size()) + " of them" : "") + (line.problem.empty() ? "" : "\n" + line.problem) + (line.isCode() ? "\nDouble-click to open the code" : "");
        }
        else if (mHovered.kind == Hit::Kind::OUT)
        {
            CORE_ASSERT(mHovered.box < boxes.size());
            const EventChart::Box& box = boxes[mHovered.box];
            const std::string help = mHovered.port < box.outs.size() ? box.outs[mHovered.port].help : std::string();
            text = help + (help.empty() ? "" : "\n") + "Drag from here to what's to be done";
        }
        else if (mHovered.kind == Hit::Kind::IN && mHovered.port < boxes[mHovered.box].ins.size())
        {
            const EventChart::Port& port = boxes[mHovered.box].ins[mHovered.port];
            text = port.isHearing ? "Written in the code of " + port.component : port.help;
        }
        else if (mHovered.kind == Hit::Kind::BOX && !boxes[mHovered.box].objects.empty())
        {
            const objects::Id id = boxes[mHovered.box].objects.front();
            const objects::GameObject* pObject = getEditor().getEditsWith(id).find(id);
            text = pObject != nullptr ? getEditor().namePath(*pObject) : std::string();
        }
        const std::string happened = describeHovered();
        text += (text.empty() || happened.empty() ? "" : "\n") + happened;
        CORE_ASSERT(mHovered.kind == Hit::Kind::NONE || !boxes.empty());
        if (!text.empty() && ImGui::BeginTooltip())
        {
            ImGui::PushTextWrapPos(ImGui::GetFontSize() * 26.0f);
            ImGui::TextUnformatted(text.c_str());
            ImGui::PopTextWrapPos();
            ImGui::EndTooltip();
        }
    }
}
