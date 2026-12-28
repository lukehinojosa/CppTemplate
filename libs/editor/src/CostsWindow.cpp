#include "CostsWindow.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <string_view>
#include <vector>

#include <imgui.h>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "editor/Editor.h"

namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;
        using engine::FrameCosts;

        constexpr ImU32 PROCESSOR_COLOR = IM_COL32(74, 144, 226, 255);
        constexpr ImU32 GRAPHICS_COLOR = IM_COL32(230, 150, 56, 255);
        constexpr float ASKED_SECONDS = 5.0f; // Far longer than it takes
        constexpr int SETTLED = 2; // Summaries until none of it is from while the game was starting or the card was catching up
        constexpr double LEAST_MILLISECONDS = 0.01;
        constexpr float HISTORY_HEIGHT = 90.0f;
        constexpr double MILLISECONDS = 1000.0;
        constexpr std::string_view PATCHES = "Light patches"; // As the engine counts them
        constexpr std::string_view NEW_PATCHES = "New light patches";

        [[nodiscard]] bool isWorthShowing(const FrameCosts::Cost& cost, double leastMilliseconds)
        {
            CORE_ASSERT(cost.processor >= 0.0);
            CORE_ASSERT(cost.graphics >= 0.0);
            return cost.depth == 0 || std::max(cost.processor, cost.graphics) * MILLISECONDS >= leastMilliseconds;
        }

        core::Data writeCosts(const FrameCosts::Summary& summary, double leastMilliseconds)
        {
            core::Data list = core::Data::makeList();
            std::vector<std::string> path;
            const auto write = [](double seconds) { return core::Data(std::round(seconds * MILLISECONDS * 1000.0) / 1000.0); };
            for (const FrameCosts::Cost& cost : summary.costs)
            {
                CORE_ASSERT((std::size_t)cost.depth <= path.size());
                path.resize((std::size_t)cost.depth);
                path.push_back(cost.depth > 1 ? path.back() + "/" + cost.name : cost.name);
                if (!isWorthShowing(cost, leastMilliseconds))
                {
                    continue;
                }
                core::Data row = core::Data::makeGroup();
                row.set("part", path.back());
                row.set("processor", write(cost.processor));
                row.set("graphics", cost.depth == 0 ? (summary.hasGraphics ? write(cost.graphics) : core::Data()) : (summary.hasGraphicsParts ? write(cost.graphics) : core::Data()));
                list.add(std::move(row));
            }
            CORE_ASSERT(!list.isNothing());
            return list;
        }

        // How much light in patches there is to work out, and how long that takes
        Outcome writeLight(const FrameCosts::Summary& summary)
        {
            core::Data light = core::Data::makeGroup();
            const auto round = [](double value) { return std::round(value * 1000.0) / 1000.0; };
            for (const FrameCosts::Tally& tally : summary.tallies)
            {
                if (tally.name == PATCHES || tally.name == NEW_PATCHES)
                {
                    light.set(tally.name == PATCHES ? "patches" : "new", std::round(tally.count));
                }
            }
            if (!light.has("patches"))
            {
                return Outcome::failure("the game keeps no bounced light in patches. That takes a graphics card that can trace rays, and graphics.bounced_light as quick or fine. Left as automatic, it also takes high quality and no baked light.");
            }
            for (const FrameCosts::Cost& cost : summary.costs)
            {
                if (summary.hasGraphicsParts && cost.name == "Bounced light")
                {
                    light.set("milliseconds", round(cost.graphics * MILLISECONDS));
                }
            }
            CORE_ASSERT(light.getCount() > 0);
            return light;
        }
    }

    CostsWindow::CostsWindow() : Window("Costs", "Costs", "Where the time of each frame goes while the game plays.")
    {
        mBeside = "Console";
    }

    void CostsWindow::onCommands(Commands& commands)
    {
        const auto ask = [this](const core::Data& given)
        {
            core::Data started = core::Data::makeGroup();
            started.set("least", given.get("least").getNumber(LEAST_MILLISECONDS));
            return startMeasuring(std::move(started));
        };
        const auto askLight = [this](const core::Data& /*given*/)
        {
            core::Data started = core::Data::makeGroup();
            started.set("light", true);
            return startMeasuring(std::move(started));
        };
        commands.add({ .name = "play costs",
                       .help = "Says where the time of each of the game's frames goes: each part, then milliseconds for the processor, then for the graphics card. What's inside a part counts for it too.",
                       .run = ask,
                       .arguments = { { "least", "leave out parts that take fewer milliseconds than this, 0.01 unless given", false, Argument::Kind::NUMBER } },
                       .finish = [this](const core::Data& started) { return finishCosts(started); },
                       .canRun = [this]() { return getEditor().getPlayer().isPlaying(); } });
        commands.add({ .name = "play light",
                       .help = "Says how many small patches the game's bounced light is kept in, how many of them are new each frame, and the milliseconds that light takes the graphics card.",
                       .run = askLight,
                       .finish = [this](const core::Data& started) { return finishCosts(started); },
                       .canRun = [this]() { return getEditor().getPlayer().isPlaying(); } });
        CORE_ASSERT(commands.find("play costs") != nullptr);
        CORE_ASSERT(mAskedFor == 0.0f);
    }

    Outcome CostsWindow::startMeasuring(core::Data started)
    {
        CORE_ASSERT(started.isGroup());
        if (!getEditor().getPlayer().isPlaying())
        {
            return Outcome::failure("only a game that's playing has costs");
        }
        mAskedFor = ASKED_SECONDS;
        CORE_ASSERT(mAskedFor > 0.0f);
        return started;
    }

    std::optional<Outcome> CostsWindow::finishCosts(const core::Data& started)
    {
        const Player& player = getEditor().getPlayer();
        CORE_ASSERT(started.isGroup());
        if (!player.isPlaying())
        {
            return Outcome::failure("the game stopped first");
        }
        if (!player.isMeasuring() || player.getCosts().getSummary().number < SETTLED)
        {
            if (mAskedFor > 0.0f)
            {
                return std::nullopt;
            }
            return Outcome::failure("the game drew too few frames to tell");
        }
        CORE_ASSERT(!player.getCosts().getSummary().costs.empty());
        if (started.get("light").getFlag())
        {
            return writeLight(player.getCosts().getSummary());
        }
        return writeCosts(player.getCosts().getSummary(), started.get("least").getNumber());
    }

    void CostsWindow::onUpdate(float dt)
    {
        Player& player = getEditor().getPlayer();
        CORE_ASSERT(dt >= 0.0f);
        player.setMeasuring(isSeen() || mAskedFor > 0.0f);
        mAskedFor = std::max(mAskedFor - dt, 0.0f);
        const FrameCosts& costs = player.getCosts();
        if (player.isPlaying() && costs.getSummary().number > 0)
        {
            mShown = costs.getSummary();
            mProcessor = costs.getProcessorHistory();
            mGraphics = costs.getGraphicsHistory();
        }
        CORE_ASSERT(mShown.number == 0 || !mShown.costs.empty());
    }

    void CostsWindow::onDraw()
    {
        if (mShown.costs.empty())
        {
            const bool isPlaying = getEditor().getPlayer().isPlaying();
            ImGui::TextDisabled("%s", isPlaying ? "Measuring..." : "Nothing is playing");
            ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
            ImGui::TextWrapped("This shows where the time of each frame goes while the game plays.");
            ImGui::PopStyleColor();
            return;
        }
        drawTop();
        drawHistory();
        drawTallies();
        drawParts();
        CORE_ASSERT(mShown.costs.front().depth == 0);
        CORE_ASSERT(mShown.number > 0);
    }

    void CostsWindow::drawTop() const
    {
        const FrameCosts::Cost& frame = mShown.costs.front();
        CORE_ASSERT(frame.depth == 0);
        CORE_ASSERT(frame.processor >= 0.0);
        ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(PROCESSOR_COLOR), "Processor %.2f ms", frame.processor * MILLISECONDS);
        ImGui::SameLine(0.0f, 16.0f);
        if (mShown.hasGraphics)
        {
            ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(GRAPHICS_COLOR), "Graphics card %.2f ms", frame.graphics * MILLISECONDS);
            ImGui::SetItemTooltip("Of the game's own picture. A card with little to do slows down to save power, and then takes longer.");
        }
        else
        {
            ImGui::TextDisabled("Graphics card unknown");
        }
        if (!mShown.hasGraphicsParts && mShown.hasGraphics)
        {
            ImGui::TextDisabled("This build can only time the graphics card for whole frames");
        }
    }

    void CostsWindow::drawTallies() const
    {
        CORE_ASSERT(!mShown.costs.empty());
        for (std::size_t i = 0; i < mShown.tallies.size(); i++)
        {
            const FrameCosts::Tally& tally = mShown.tallies[i];
            CORE_ASSERT(tally.count >= 0.0);
            if (i % 2 == 1)
            {
                ImGui::SameLine(0.0f, 16.0f);
            }
            ImGui::TextDisabled("%s: %.0f", tally.name.c_str(), tally.count);
        }
    }

    void CostsWindow::drawHistory() const
    {
        const ImVec2 start = ImGui::GetCursorScreenPos();
        const float width = std::max(ImGui::GetContentRegionAvail().x, 1.0f);
        ImDrawList* pDrawList = ImGui::GetWindowDrawList();
        float most = 1.0f / 60.0f;
        for (const FrameCosts::History* pHistory : { &mProcessor, &mGraphics })
        {
            most = pHistory->empty() ? most : std::max(most, *std::max_element(pHistory->begin(), pHistory->end()));
        }
        most *= 1.1f;
        CORE_ASSERT(most > 0.0f);
        ImGui::InvisibleButton("##history", { width, HISTORY_HEIGHT });
        ImGui::SetItemTooltip("The last %d frames, newest on the right", (int)mProcessor.size());
        const ImVec2 end = { start.x + width, start.y + HISTORY_HEIGHT };
        pDrawList->AddRectFilled(start, end, ImGui::GetColorU32(ImGuiCol_FrameBg), 3.0f);
        float above = HISTORY_HEIGHT;
        for (const int rate : { 5, 10, 30, 60, 120 })
        {
            const float height = 1.0f / (float)rate / most * HISTORY_HEIGHT;
            const float room = ImGui::GetTextLineHeight();
            if (height < HISTORY_HEIGHT && height >= room && (above == HISTORY_HEIGHT || above - height >= room))
            {
                above = height;
                pDrawList->AddLine({ start.x, end.y - height }, { end.x, end.y - height }, ImGui::GetColorU32(ImGuiCol_Border));
                pDrawList->AddText({ start.x + 4.0f, end.y - height }, ImGui::GetColorU32(ImGuiCol_TextDisabled), engine::format("%d a second", rate).c_str());
            }
        }
        const auto drawLine = [&start, &end, width, most, pDrawList](const FrameCosts::History& history, ImU32 color)
        {
            std::vector<ImVec2> points;
            points.reserve(history.size());
            for (std::size_t i = 0; i < history.size(); i++)
            {
                points.push_back({ start.x + width * (float)i / (float)std::max<std::size_t>(history.size() - 1, 1), end.y - history[i] / most * HISTORY_HEIGHT });
            }
            pDrawList->AddPolyline(points.data(), (int)points.size(), color, ImDrawFlags_None, 1.5f);
        };
        drawLine(mProcessor, PROCESSOR_COLOR);
        drawLine(mGraphics, GRAPHICS_COLOR);
        CORE_ASSERT(end.y > start.y);
    }

    void CostsWindow::drawCost(double seconds, double whole, unsigned int color) const
    {
        CORE_ASSERT(seconds >= 0.0);
        CORE_ASSERT(whole >= 0.0);
        const float width = ImGui::GetContentRegionAvail().x;
        const float share = whole > 0.0 ? (float)std::clamp(seconds / whole, 0.0, 1.0) : 0.0f;
        const ImVec2 start = ImGui::GetCursorScreenPos();
        const ImU32 faint = (color & ~IM_COL32_A_MASK) | IM_COL32(0, 0, 0, 90);
        ImGui::GetWindowDrawList()->AddRectFilled(start, { start.x + width * share, start.y + ImGui::GetTextLineHeight() }, faint, 2.0f);
        ImGui::Text("%.2f ms", seconds * MILLISECONDS);
    }

    void CostsWindow::drawParts() const
    {
        const ImGuiTableFlags flags = ImGuiTableFlags_RowBg | ImGuiTableFlags_Resizable | ImGuiTableFlags_ScrollY | ImGuiTableFlags_BordersInnerV;
        if (!ImGui::BeginTable("##parts", 3, flags))
        {
            return;
        }
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("Part", ImGuiTableColumnFlags_WidthStretch, 2.0f);
        ImGui::TableSetupColumn("Processor", ImGuiTableColumnFlags_WidthStretch, 1.0f);
        ImGui::TableSetupColumn("Card", ImGuiTableColumnFlags_WidthStretch, 1.0f);
        ImGui::TableHeadersRow();
        const FrameCosts::Cost& frame = mShown.costs.front();
        for (const FrameCosts::Cost& cost : mShown.costs)
        {
            if (!isWorthShowing(cost, LEAST_MILLISECONDS))
            {
                continue;
            }
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Indent((float)cost.depth * 12.0f + 0.01f); // Never 0, which means the usual amount
            ImGui::TextUnformatted(cost.name.c_str());
            ImGui::Unindent((float)cost.depth * 12.0f + 0.01f);
            ImGui::TableNextColumn();
            drawCost(cost.processor, frame.processor, PROCESSOR_COLOR);
            ImGui::TableNextColumn();
            const bool hasTime = cost.depth == 0 ? mShown.hasGraphics : mShown.hasGraphicsParts && cost.graphics > 0.0;
            if (hasTime)
            {
                drawCost(cost.graphics, frame.graphics, GRAPHICS_COLOR);
            }
        }
        ImGui::EndTable();
        CORE_ASSERT(frame.depth == 0);
        CORE_ASSERT(!mShown.costs.empty());
    }
}
