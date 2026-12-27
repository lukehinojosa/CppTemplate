#include "ConsoleWindow.h"

#include <algorithm>
#include <unordered_map>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>

#include "Look.h"
#include "Text.h"
#include "editor/CodePlace.h"
#include "editor/Editor.h"

namespace editor
{
    namespace
    {
        constexpr std::array<const char*, LogKeeper::LEVELS> NAMES = { "detail", "info", "warning", "error" };
        constexpr std::array<const char*, LogKeeper::LEVELS> ICONS = { ICON_FA_TERMINAL, ICON_FA_CIRCLE_INFO, ICON_FA_TRIANGLE_EXCLAMATION, ICON_FA_CIRCLE_XMARK };
        constexpr float CHOSEN_LINES = 4.5f; // Tall enough for a long line and where it's from

        ImVec4 getColor(engine::LogLevel level)
        {
            CORE_ASSERT((std::size_t)level < LogKeeper::LEVELS);
            switch (level)
            {
                case engine::LogLevel::WARNING: return WARNING_COLOR;
                case engine::LogLevel::FAILURE: return FAILURE_COLOR;
                case engine::LogLevel::INFO: return ImGui::GetStyleColorVec4(ImGuiCol_Text);
                case engine::LogLevel::DETAIL: break;
            }
            return ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled);
        }
    }

    ConsoleWindow::ConsoleWindow() : Window("Console", "Console", "What the game and the editor have to say, and what went wrong.")
    {
        mIsEdgeless = true;
    }

    void ConsoleWindow::onCommands(Commands& commands)
    {
        using Outcome = core::Result<core::Data>;
        const auto clear = [this](const core::Data&) -> Outcome
        {
            getEditor().getLog().clear();
            return core::Data();
        };
        const auto get = [this](const core::Data& given) -> Outcome { return listLines(given); };
        commands.add({ .name = "console clear", .help = "Empties the Console", .run = clear });
        commands.add({ .name = "console get",
                       .help = "Lists what's in the log, the latest last",
                       .run = get,
                       .arguments = { { "level", "the least serious to list, info unless given", false, Argument::Kind::TEXT, { NAMES.begin(), NAMES.end() } },
                                      { "count", "how many at most, 100 unless given", false, Argument::Kind::WHOLE } } });
        CORE_ASSERT(commands.find("console get") != nullptr);
    }

    core::Data ConsoleWindow::listLines(const core::Data& given) const
    {
        const std::deque<LogKeeper::Line>& lines = getEditor().getLog().getLines();
        const std::string wanted = given.get("level").getText(NAMES[1]);
        const auto it = std::find(NAMES.begin(), NAMES.end(), wanted);
        const std::size_t least = it != NAMES.end() ? (std::size_t)(it - NAMES.begin()) : 1;
        const std::size_t most = (std::size_t)std::max<std::int64_t>(0, given.get("count").getWhole(100));
        std::vector<const LogKeeper::Line*> found;
        for (std::size_t i = lines.size(); i > 0 && found.size() < most; i--)
        {
            if ((std::size_t)lines[i - 1].level >= least)
            {
                found.push_back(&lines[i - 1]);
            }
        }
        core::Data list = core::Data::makeList();
        for (std::size_t i = found.size(); i > 0; i--)
        {
            const LogKeeper::Line& line = *found[i - 1];
            core::Data item = core::Data::makeGroup();
            item.set("time", line.time);
            item.set("level", NAMES[(std::size_t)line.level]);
            item.set("text", line.text);
            list.add(std::move(item));
        }
        CORE_ASSERT(list.getCount() == found.size());
        return list;
    }

    void ConsoleWindow::onSave(core::Data& data) const
    {
        for (std::size_t i = 0; i < mShows.size(); i++)
        {
            data.set(NAMES[i], mShows[i]);
        }
        data.set("together", mIsTogether);
        data.set("clears_on_play", mClearsOnPlay);
        CORE_ASSERT(data.getCount() >= mShows.size());
    }

    void ConsoleWindow::onLoad(const core::Data& data)
    {
        CORE_ASSERT(data.isGroup() || data.isNothing());
        for (std::size_t i = 0; i < mShows.size(); i++)
        {
            mShows[i] = data.get(NAMES[i]).getFlag(mShows[i]);
        }
        mIsTogether = data.get("together").getFlag(mIsTogether);
        mClearsOnPlay = data.get("clears_on_play").getFlag(mClearsOnPlay);
        mNeedsRows = true;
    }

    void ConsoleWindow::onUpdate(float)
    {
        const bool isPlaying = getEditor().getPlayer().isPlaying();
        CORE_ASSERT(mChosen >= -1);
        if (isPlaying && !mWasPlaying && mClearsOnPlay)
        {
            getEditor().getLog().clear();
        }
        mWasPlaying = isPlaying;
    }

    void ConsoleWindow::findRows(const LogKeeper& log)
    {
        if (!mNeedsRows && mSeenVersion == log.getVersion())
        {
            return;
        }
        mNeedsRows = false;
        mSeenVersion = log.getVersion();
        CORE_ASSERT(mSeenVersion >= 0);
        mRows.clear();
        std::unordered_map<std::string_view, std::size_t> places; // Of rows, by what they say
        const std::deque<LogKeeper::Line>& lines = log.getLines();
        for (std::size_t i = 0; i < lines.size(); i++)
        {
            const LogKeeper::Line& line = lines[i];
            if (!mShows[(std::size_t)line.level] || (!mSearch.empty() && !hasText(line.text, mSearch)))
            {
                continue;
            }
            const auto it = mIsTogether ? places.find(line.text) : places.end();
            if (it != places.end())
            {
                mRows[it->second].count++;
                continue;
            }
            if (mIsTogether)
            {
                places.emplace(line.text, mRows.size());
            }
            mRows.push_back({ i, 1 });
        }
        CORE_ASSERT(mRows.size() <= lines.size());
    }

    void ConsoleWindow::onDraw()
    {
        LogKeeper& log = getEditor().getLog();
        drawBar(log);
        findRows(log);
        const std::int64_t index = mChosen - log.getDropped();
        const bool hasChosen = mChosen >= 0 && index >= 0 && index < (std::int64_t)log.getLines().size();
        mChosen = hasChosen ? mChosen : -1;
        const float below = hasChosen ? ImGui::GetTextLineHeightWithSpacing() * CHOSEN_LINES : 0.0f;
        CORE_ASSERT(below >= 0.0f);
        if (ImGui::BeginChild("##rows", { 0.0f, -below }))
        {
            drawRows(log);
        }
        ImGui::EndChild();
        if (hasChosen)
        {
            ImGui::Separator();
            if (ImGui::BeginChild("##chosen", {}, ImGuiChildFlags_AlwaysUseWindowPadding))
            {
                drawChosen(log);
            }
            ImGui::EndChild();
        }
    }

    void ConsoleWindow::drawBar(LogKeeper& log)
    {
        const ImGuiStyle& style = ImGui::GetStyle();
        CORE_ASSERT(style.WindowPadding.x >= 0.0f);
        ImGui::SetCursorPos({ ImGui::GetCursorPosX() + style.WindowPadding.x, ImGui::GetCursorPosY() + 3.0f });
        if (ImGui::Button("Clear"))
        {
            getEditor().use("console clear");
        }
        ImGui::SameLine();
        if (ImGui::Button("Options"))
        {
            ImGui::OpenPopup("##options");
        }
        if (ImGui::BeginPopup("##options"))
        {
            mNeedsRows = ImGui::Checkbox("Put lines that say the same together", &mIsTogether) || mNeedsRows;
            ImGui::Checkbox("Clear when the game starts", &mClearsOnPlay);
            mNeedsRows = ImGui::Checkbox("Show details", &mShows[0]) || mNeedsRows;
            ImGui::EndPopup();
        }
        for (const engine::LogLevel level : { engine::LogLevel::INFO, engine::LogLevel::WARNING, engine::LogLevel::FAILURE })
        {
            drawLevel(log, level);
        }
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + style.WindowPadding.x);
        ImGui::SetNextItemWidth(-style.WindowPadding.x);
        mNeedsRows = ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search", &mSearch) || mNeedsRows;
    }

    void ConsoleWindow::drawLevel(LogKeeper& log, engine::LogLevel level)
    {
        const std::size_t index = (std::size_t)level;
        CORE_ASSERT(index < mShows.size());
        CORE_ASSERT(log.getCount(level) >= 0);
        const std::string label = std::string(ICONS[index]) + " " + std::to_string(log.getCount(level)) + "##" + NAMES[index];
        const bool isShown = mShows[index];
        const ImGuiStyle& style = ImGui::GetStyle();
        const float width = ImGui::CalcTextSize(label.c_str(), nullptr, true).x + style.FramePadding.x * 2.0f;
        ImGui::SameLine();
        if (ImGui::GetContentRegionAvail().x < width + style.WindowPadding.x)
        {
            ImGui::NewLine();
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + style.WindowPadding.x);
        }
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(isShown ? ImGuiCol_Button : ImGuiCol_FrameBg));
        ImGui::PushStyleColor(ImGuiCol_Text, isShown ? getColor(level) : ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
        if (ImGui::Button(label.c_str()))
        {
            mShows[index] = !isShown;
            mNeedsRows = true;
        }
        ImGui::PopStyleColor(2);
        ImGui::SetItemTooltip(isShown ? "Hide each %s" : "Show each %s", index == 1 ? "line of information" : NAMES[index]);
    }

    void ConsoleWindow::drawRows(const LogKeeper& log)
    {
        const bool isAtEnd = ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - 1.0f;
        CORE_ASSERT(mRows.size() <= LogKeeper::MOST_LINES);
        ImGuiListClipper clipper;
        clipper.Begin((int)mRows.size());
        // Bounded: ImGui goes through the rows that can be seen
        while (clipper.Step())
        {
            for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++)
            {
                CORE_ASSERT((std::size_t)i < mRows.size());
                ImGui::PushID(i);
                drawRow(log, mRows[(std::size_t)i]);
                ImGui::PopID();
            }
        }
        if (isAtEnd)
        {
            ImGui::SetScrollHereY(1.0f);
        }
    }

    void ConsoleWindow::drawRow(const LogKeeper& log, const Row& row)
    {
        if (!CORE_ASSERT(row.line < log.getLines().size()))
        {
            return;
        }
        const LogKeeper::Line& line = log.getLines()[row.line];
        const std::int64_t number = (std::int64_t)row.line + log.getDropped();
        const std::string_view first = std::string_view(line.text).substr(0, line.text.find('\n'));
        if (ImGui::Selectable("##row", number == mChosen, ImGuiSelectableFlags_AllowOverlap))
        {
            mChosen = number == mChosen ? -1 : number;
        }
        if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
        {
            const CodePlace place = findCodePlace(line.text);
            mChosen = number;
            if (!place.path.empty())
            {
                getEditor().openCode(place.path, place.line);
            }
        }
        ImGui::SameLine(ImGui::GetStyle().WindowPadding.x);
        if (row.count > 1)
        {
            ImGui::TextDisabled("%d", row.count);
        }
        else
        {
            ImGui::TextDisabled("%s", line.time.c_str());
        }
        ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Text, getColor(line.level));
        ImGui::TextUnformatted(first.data(), first.data() + first.size());
        ImGui::PopStyleColor();
        CORE_ASSERT(row.count >= 1);
    }

    void ConsoleWindow::drawChosen(const LogKeeper& log)
    {
        const std::size_t index = (std::size_t)(mChosen - log.getDropped());
        if (!CORE_ASSERT(index < log.getLines().size()))
        {
            return;
        }
        const LogKeeper::Line& line = log.getLines()[index];
        ImGui::PushStyleColor(ImGuiCol_Text, getColor(line.level));
        ImGui::TextWrapped("%s", line.text.c_str());
        ImGui::PopStyleColor();
        const CodePlace place = findCodePlace(line.text);
        if (!place.path.empty())
        {
            const std::string label = "Open " + place.path + (place.line > 0 ? " at line " + std::to_string(place.line) : "");
            if (ImGui::SmallButton(label.c_str()))
            {
                getEditor().openCode(place.path, place.line);
            }
            ImGui::SameLine();
        }
        if (ImGui::SmallButton("Copy"))
        {
            ImGui::SetClipboardText(line.text.c_str());
        }
        CORE_ASSERT(mChosen >= 0);
    }
}
