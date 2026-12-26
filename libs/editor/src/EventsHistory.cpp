#include "EventsWindow.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/InputEvents.h>

#include "Look.h"

// What has happened while the game played, below the chart in the Event System window
namespace editor
{
    using objects::EventHistory;
    using Entry = EventHistory::Entry;

    namespace
    {
        constexpr double SHOWN_SECONDS = 20.0; // Along the top
        constexpr float ROWS_SECONDS = 0.1f; // Between looking for new ones
        constexpr float EDGE = 5.0f; // To drag it taller by
        constexpr float LEAST_HEIGHT = 90.0f;
        constexpr ImU32 TOLD_COLOR = IM_COL32(169, 124, 250, 255);

        ImU32 findColor(const Entry& entry)
        {
            CORE_ASSERT(entry.kind <= Entry::Kind::HELD);
            return entry.kind == Entry::Kind::TOLD ? TOLD_COLOR : ImGui::GetColorU32(entry.kind == Entry::Kind::DID ? HAPPENED_COLOR : WARNING_COLOR);
        }

        // In the next column, cut off where that ends but with all of it in its tip
        void drawCell(const std::string& text, bool isQuiet)
        {
            const bool isNext = ImGui::TableNextColumn();
            CORE_ASSERT(ImGui::GetColumnWidth() >= 0.0f);
            if (!isNext || text.empty())
            {
                return;
            }
            isQuiet ? ImGui::TextDisabled("%s", text.c_str()) : ImGui::TextUnformatted(text.c_str());
            if (ImGui::GetItemRectSize().x > ImGui::GetColumnWidth())
            {
                ImGui::SetItemTooltip("%s", text.c_str());
            }
        }
    }

    bool EventsWindow::isHistoryShown() const
    {
        CORE_ASSERT(mHistoryHeight > 0.0f);
        return mHasHistory && mIsCounting && !getEditor().listEdits().empty();
    }

    void EventsWindow::drawHistory()
    {
        const EventHistory& history = getEditor().getPlayer().getHistory();
        const ImVec2 corner = ImGui::GetCursorScreenPos();
        const float width = ImGui::GetContentRegionAvail().x;
        CORE_ASSERT(mHistoryHeight >= LEAST_HEIGHT);
        ImGui::InvisibleButton("##edge", { width, EDGE });
        if (ImGui::IsItemHovered() || ImGui::IsItemActive())
        {
            ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeNS);
        }
        if (ImGui::IsItemActive())
        {
            mHistoryHeight = std::max(LEAST_HEIGHT, mHistoryHeight - ImGui::GetIO().MouseDelta.y);
        }
        ImGui::GetWindowDrawList()->AddLine(corner, { corner.x + width, corner.y }, ImGui::GetColorU32(ImGui::IsItemActive() ? ImGuiCol_SeparatorActive : ImGuiCol_Separator));
        ImGui::SetCursorScreenPos({ corner.x, corner.y + EDGE });
        if (ImGui::BeginChild("##history", { width, 0.0f }, ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse))
        {
            refreshRows(history);
            drawTimeline(history);
            drawRows(history);
        }
        ImGui::EndChild();
        CORE_ASSERT(mRows.size() <= EventHistory::MOST);
    }

    void EventsWindow::refreshRows(const EventHistory& history)
    {
        const std::size_t count = history.getEntries().size();
        const bool isOut = !mRows.empty() && mRows.back().start + mRows.back().count > count;
        const bool isFull = count >= EventHistory::MOST; // So the places of all of them move
        mRowsAge += ImGui::GetIO().DeltaTime;
        if (mRowsVersion == history.getVersion() && mRowsSearch == mSearch)
        {
            return;
        }
        if (!isOut && !isFull && mRowsAge < ROWS_SECONDS && mRowsSearch == mSearch)
        {
            return;
        }
        mIsRowWanted = mIsRowWanted || (history.getShown() < count && mRowsVersion != history.getVersion());
        mRows = listHistoryRows(history, mSearch);
        mRowsVersion = history.getVersion();
        mRowsSearch = mSearch;
        mRowsAge = 0.0f;
        CORE_ASSERT(mRows.size() <= count);
        CORE_ASSERT(mRowsVersion == history.getVersion());
    }

    void EventsWindow::drawMarks(ImDrawList& list, const EventHistory& history, ImVec2 low, ImVec2 high, double start) const
    {
        const std::deque<Entry>& all = history.getEntries();
        const float width = high.x - low.x;
        const auto findX = [low, width, start](double seconds) { return low.x + (float)((seconds - start) / SHOWN_SECONDS) * width; };
        std::array<float, 3> last = { -1.0f, -1.0f, -1.0f }; // Where each kind was drawn, as there can be very many
        CORE_ASSERT(width > 0.0f);
        const std::int64_t first = (std::int64_t)std::ceil(start);
        for (std::int64_t second = first; second < first + (std::int64_t)SHOWN_SECONDS; second++)
        {
            const float x = findX((double)second);
            const bool isFifth = second % 5 == 0;
            list.AddLine({ x, isFifth ? low.y : high.y - 4.0f }, { x, high.y }, IM_COL32(255, 255, 255, isFifth ? 36 : 22));
            if (isFifth)
            {
                list.AddText({ x + 3.0f, low.y }, ImGui::GetColorU32(ImGuiCol_TextDisabled), engine::format("%lld s", (long long)second).c_str());
            }
        }
        for (std::size_t i = all.size(); i > 0 && all[i - 1].seconds >= start; i--)
        {
            const Entry& entry = all[i - 1];
            const float x = std::round(findX(entry.seconds));
            float& before = last[(std::size_t)entry.kind];
            CORE_ASSERT((std::size_t)entry.kind < last.size());
            if (x == before)
            {
                continue;
            }
            before = x;
            const float down = entry.kind == Entry::Kind::TOLD ? 0.35f : 0.68f;
            const float top = low.y + (high.y - low.y) * down;
            const bool isLater = i > history.getShown();
            const ImU32 color = findColor(entry);
            list.AddRectFilled({ x - 1.0f, top }, { x + 1.0f, top + (high.y - low.y) * 0.28f }, isLater ? (color & ~IM_COL32_A_MASK) | ((ImU32)90 << IM_COL32_A_SHIFT) : color);
        }
    }

    void EventsWindow::drawTimeline(const EventHistory& history)
    {
        const Player& player = getEditor().getPlayer();
        const float height = ImGui::GetFontSize() * 2.0f;
        const ImVec2 low = { ImGui::GetCursorScreenPos().x + 6.0f, ImGui::GetCursorScreenPos().y };
        const ImVec2 high = { low.x + std::max(1.0f, ImGui::GetContentRegionAvail().x - 12.0f), low.y + height };
        const double end = history.getEnd();
        const double start = std::max(0.0, end - SHOWN_SECONDS);
        ImGui::SetCursorScreenPos(low);
        ImGui::InvisibleButton("##time", { high.x - low.x, height });
        CORE_ASSERT(end >= start);
        const bool canGo = player.canRewind();
        if (ImGui::IsItemActive() && canGo && (ImGui::IsItemActivated() || ImGui::GetIO().MouseDelta.x != 0.0f))
        {
            const double share = std::clamp((ImGui::GetIO().MousePos.x - low.x) / (high.x - low.x), 0.0f, 1.0f);
            core::Data given = core::Data::makeGroup();
            given.set("to", std::max(0.0, end - (start + share * SHOWN_SECONDS)));
            getEditor().use("play rewind", given);
        }
        if (canGo)
        {
            ImGui::SetItemTooltip("Drag to go back to what happened. The game plays on from what's shown.");
        }
        ImDrawList& list = *ImGui::GetWindowDrawList();
        list.AddRectFilled(low, high, IM_COL32(28, 28, 30, 255), 3.0f);
        list.PushClipRect(low, high, true);
        drawMarks(list, history, low, high, start);
        const float x = low.x + (float)((history.getSeconds() - start) / SHOWN_SECONDS) * (high.x - low.x);
        const ImU32 color = ImGui::GetColorU32(PLAYING_COLOR);
        list.AddLine({ x, low.y }, { x, high.y }, color, 2.0f);
        list.AddTriangleFilled({ x - 5.0f, low.y }, { x + 5.0f, low.y }, { x, low.y + 6.0f }, color);
        list.PopClipRect();
        CORE_ASSERT(high.x > low.x);
    }

    void EventsWindow::drawRows(const EventHistory& history)
    {
        constexpr ImGuiTableFlags FLAGS = ImGuiTableFlags_Resizable | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY | ImGuiTableFlags_BordersInnerV;
        CORE_ASSERT(mRows.size() <= history.getEntries().size());
        if (mRows.empty())
        {
            ImGui::TextDisabled("  %s", history.getEntries().empty() ? "Nothing has happened yet" : "Nothing that happened has that in it");
            return;
        }
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 6.0f);
        if (!ImGui::BeginTable("##rows", 5, FLAGS))
        {
            return;
        }
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("Time", ImGuiTableColumnFlags_WidthFixed, ImGui::CalcTextSize("0000.00 s").x);
        ImGui::TableSetupColumn("Event", ImGuiTableColumnFlags_WidthStretch, 2.0f);
        ImGui::TableSetupColumn("From", ImGuiTableColumnFlags_WidthStretch, 1.4f);
        ImGui::TableSetupColumn("Carried", ImGuiTableColumnFlags_WidthStretch, 1.6f);
        ImGui::TableSetupColumn("What Came of It", ImGuiTableColumnFlags_WidthStretch, 4.0f);
        ImGui::TableHeadersRow();
        const bool isAtEnd = ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - 1.0f && history.getShown() == history.getEntries().size();
        ImGuiListClipper clipper;
        clipper.Begin((int)mRows.size());
        const float top = ImGui::GetCursorPosY();
        // Bounded: ImGui goes through the rows that can be seen
        while (clipper.Step())
        {
            for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++)
            {
                CORE_ASSERT((std::size_t)i < mRows.size());
                ImGui::PushID(i);
                drawRow(history, mRows[(std::size_t)i]);
                ImGui::PopID();
            }
        }
        if (mIsRowWanted)
        {
            const auto later = std::find_if(mRows.begin(), mRows.end(), [](const HistoryRow& row) { return row.isLater; });
            ImGui::SetScrollFromPosY(top - ImGui::GetScrollY() + (float)(later - mRows.begin()) * clipper.ItemsHeight, 0.5f);
            mIsRowWanted = false;
        }
        else if (isAtEnd)
        {
            ImGui::SetScrollHereY(1.0f);
        }
        ImGui::EndTable();
    }

    void EventsWindow::drawRow(const EventHistory& history, const HistoryRow& row)
    {
        if (row.start + row.count > history.getEntries().size()) // It has been forgotten since
        {
            return;
        }
        const Entry& entry = history.getEntries()[row.start];
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, ImGui::GetStyle().Alpha * (row.isLater ? 0.45f : 1.0f));
        const bool isClicked = ImGui::Selectable(engine::format("%.2f s", entry.seconds).c_str(), false, ImGuiSelectableFlags_SpanAllColumns | ImGuiSelectableFlags_AllowDoubleClick);
        const bool isTwice = isClicked && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left);
        if (getEditor().getPlayer().canRewind())
        {
            ImGui::SetItemTooltip("Double-click to go back to right after it");
        }
        if (ImGui::BeginPopupContextItem("##row"))
        {
            drawRowMenu(history, row);
            ImGui::EndPopup();
        }
        CORE_ASSERT(row.times > 0);
        const bool isTold = entry.kind == Entry::Kind::TOLD;
        const std::string event = (entry.event.empty() ? "By hand" : entry.event) + (row.times > 1 ? "  \xC3\x97 " + std::to_string(row.times) : "") + (entry.isAside ? "  (while looking back)" : "");
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertU32ToFloat4(findColor(entry)));
        drawCell(event, false);
        ImGui::PopStyleColor();
        const char* pNobody = objects::isInputEvent(entry.event) ? "The player" : "Nobody in particular";
        drawCell(entry.who.empty() ? pNobody : entry.who + (isTold ? "" : ", a link"), entry.who.empty());
        drawCell(objects::describeCarried(entry.carried, [this](objects::Id id) { return getEditor().nameId(id); }), true);
        drawCell(describeOutcome(history, row), false);
        ImGui::PopStyleVar();
        if (isTwice && getEditor().getPlayer().canRewind())
        {
            core::Data given = core::Data::makeGroup();
            given.set("number", (std::int64_t)entry.number);
            getEditor().use("event rewind", given);
        }
        else if (isClicked)
        {
            chooseRow(history, row);
        }
    }

    void EventsWindow::drawRowMenu(const EventHistory& history, const HistoryRow& row)
    {
        CORE_ASSERT(row.start < history.getEntries().size());
        const Entry entry = history.getEntries()[row.start]; // As having it happen adds to them
        if (entry.kind != Entry::Kind::TOLD)
        {
            drawPlayItems({ { .of = entry.component } }, "Try It");
            return;
        }
        CORE_ASSERT(!entry.event.empty());
        ImGui::TextDisabled("%s", (entry.event + (entry.who.empty() ? "" : " from " + entry.who)).c_str());
        drawPlayItems({ { .of = entry.object, .event = entry.event } }, "Make It Happen");
    }

    void EventsWindow::chooseRow(const EventHistory& history, const HistoryRow& row)
    {
        Links links;
        CORE_ASSERT(row.start + row.count <= history.getEntries().size());
        for (std::size_t i = row.start; i < row.start + row.count; i++)
        {
            const Entry& entry = history.getEntries()[i];
            const EventChart::Part part = { .object = entry.object, .component = entry.component };
            if (entry.kind != Entry::Kind::TOLD && getEditor().describeSteps(part).getCount() > 0)
            {
                links.push_back(part);
            }
        }
        const Entry& first = history.getEntries()[row.start];
        CORE_ASSERT(first.number > 0);
        mChosenLinks.clear();
        mChosenText.clear();
        if (!links.empty())
        {
            chooseLinks(links);
        }
        else if (!first.object.isNone() && !getEditor().nameId(first.object).empty())
        {
            getEditor().choose({ first.object });
            mOwnChoice = getEditor().getChosenEdits().getChosen();
        }
        else if (!first.event.empty())
        {
            getEditor().chooseEvent(first.event);
            mOwnChoice = Edits::Ids();
        }
        lookAtChosen(true);
    }
}
