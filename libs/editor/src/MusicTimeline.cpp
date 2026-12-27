#include <algorithm>
#include <cmath>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui_internal.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>

#include "Look.h"
#include "MusicLook.h"
#include "MusicWindow.h"

// The song along the bottom: which patterns are played when, and the parts that a game can ask for
namespace editor
{
    namespace
    {
        constexpr float PARTS_TALL = 24.0f;
        constexpr float NUMBERS_TALL = 16.0f;
        constexpr float ROW_TALL = 26.0f;
        constexpr float EDGE = 7.0f;
        constexpr int LEAST_BARS = 16; // That are always there to put things on

        int countRows(const music::Song& song)
        {
            int rows = 2;
            std::for_each(song.blocks.begin(), song.blocks.end(), [&rows](const music::Block& block) { rows = std::max(rows, block.row + 1); });
            CORE_ASSERT(rows >= 2);
            return std::min(rows + 1, 64); // One more, to start another
        }
    }

    void MusicWindow::drawTimeline(SongDraft& draft)
    {
        const music::Song& song = draft.getSong();
        const int bars = std::max(song.countBars() + 4, LEAST_BARS);
        const float wide = std::clamp(ImGui::GetContentRegionAvail().x / (float)bars, 26.0f, 90.0f);
        const ImVec2 corner = ImGui::GetCursorScreenPos();
        const int rows = countRows(song);
        const float all = wide * (float)bars;
        const float tall = PARTS_TALL + NUMBERS_TALL + ROW_TALL * (float)rows;
        ImDrawList* pList = ImGui::GetWindowDrawList();
        ImGui::InvisibleButton("##timeline", { all, tall }, ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight);
        const bool isHovered = ImGui::IsItemHovered();
        ImGui::IsItemClicked(ImGuiMouseButton_Left) || ImGui::IsItemClicked(ImGuiMouseButton_Right) ? clickTimeline(draft, corner, wide) : void();
        ImGui::IsItemActive() && ImGui::IsMouseDown(ImGuiMouseButton_Left) ? dragTimeline(draft, corner, wide) : void();
        const float top = corner.y + PARTS_TALL + NUMBERS_TALL;
        pList->AddRectFilled(corner, { corner.x + all, corner.y + tall }, ImGui::GetColorU32(ImGuiCol_FrameBg), 3.0f);
        for (int bar = 0; bar < bars; bar++)
        {
            const float x = corner.x + (float)bar * wide;
            pList->AddLine({ x, corner.y + PARTS_TALL }, { x, corner.y + tall }, bar % 4 == 0 ? IM_COL32(255, 255, 255, 60) : IM_COL32(255, 255, 255, 20));
            bar % (wide < 34.0f ? 2 : 1) == 0 ? pList->AddText({ x + 4.0f, corner.y + PARTS_TALL }, ImGui::GetColorU32(ImGuiCol_TextDisabled), std::to_string(bar + 1).c_str()) : void();
        }
        drawParts(draft, corner, wide, bars);
        for (std::size_t i = 0; i < draft.getSong().blocks.size(); i++)
        {
            drawBlock(draft, i, { corner.x, top }, wide);
        }
        const music::Place place = mPlayer.get().getPlace();
        if (place.isPlaying && !mIsPattern && mpHeard == nullptr && place.tick >= 0.0)
        {
            const float x = corner.x + (float)(place.tick / song.meter.getBar()) * wide;
            pList->AddLine({ x, corner.y + PARTS_TALL }, { x, corner.y + tall }, ImGui::GetColorU32(PLAYING_COLOR), 2.0f);
        }
        const ImVec2 mouse = ImGui::GetIO().MousePos;
        if (isHovered && !ImGui::IsItemActive())
        {
            mouse.y < corner.y + PARTS_TALL ? ImGui::SetTooltip("Parts that the game can ask for by name. Drag where there's none to make one, and right-click one to change it.") : mouse.y < top ? ImGui::SetTooltip("Click to hear the song from there") : void();
        }
        finishPart(draft);
        drawPartMenu(draft);
        CORE_ASSERT(wide > 0.0f);
        CORE_ASSERT(rows > 0);
    }

    void MusicWindow::drawBlock(const SongDraft& draft, std::size_t which, ImVec2 corner, float wide)
    {
        const music::Song& song = draft.getSong();
        const music::Block& block = song.blocks[which];
        const music::Pattern& pattern = song.patterns[(std::size_t)block.pattern];
        const bool isChosen = block.pattern == draft.getPattern();
        const ImVec2 at = { corner.x + (float)block.bar * wide + 1.0f, corner.y + (float)block.row * ROW_TALL + 1.0f };
        const ImVec2 to = { at.x + (float)block.bars * wide - 2.0f, at.y + ROW_TALL - 3.0f };
        ImDrawList* pList = ImGui::GetWindowDrawList();
        pList->AddRectFilled(at, to, getInstrumentColor(block.pattern + 3, isChosen ? 0.55f : 0.3f), 3.0f);
        isChosen ? pList->AddRect(at, to, IM_COL32(255, 255, 255, 170), 3.0f) : void();
        pList->PushClipRect(at, to, true);
        int low = 127;
        int high = 0;
        for (const music::Note& note : pattern.notes)
        {
            low = std::min(low, note.key);
            high = std::max(high, note.key);
        }
        const double perTick = (double)wide / song.meter.getBar();
        for (int round = 0; round * pattern.bars < block.bars; round++)
        {
            const float left = at.x + (float)(round * pattern.bars) * wide;
            for (const music::Note& note : pattern.notes) // So that it can be told from the others
            {
                const float y = to.y - 4.0f - (float)(note.key - low) / (float)std::max(high - low, 1) * (ROW_TALL - 10.0f);
                const float x = left + (float)(note.start * perTick);
                pList->AddRectFilled({ x, y }, { x + std::max((float)(note.length * perTick), 1.5f), y + 1.5f }, IM_COL32(255, 255, 255, 70));
            }
            round > 0 ? pList->AddLine({ left, at.y }, { left, to.y }, IM_COL32(0, 0, 0, 120)) : void();
        }
        pList->AddText({ at.x + 6.0f, at.y + 3.0f }, ImGui::GetColorU32(ImGuiCol_Text), pattern.name.c_str());
        pList->PopClipRect();
        CORE_ASSERT(pattern.bars > 0);
        CORE_ASSERT(perTick > 0.0);
    }

    void MusicWindow::drawParts(SongDraft& draft, ImVec2 corner, float wide, int bars)
    {
        const music::Song& song = draft.getSong();
        ImDrawList* pList = ImGui::GetWindowDrawList();
        const music::Place place = mPlayer.get().getPlace();
        const bool isHeard = place.isPlaying && !mIsPattern && mpHeard == nullptr;
        for (int i = 0; i < (int)song.parts.size(); i++)
        {
            const music::Part& part = song.parts[(std::size_t)i];
            const ImVec2 at = { corner.x + (float)part.bar * wide + 1.0f, corner.y + 1.0f };
            const ImVec2 to = { corner.x + (float)part.getEnd() * wide - 1.0f, corner.y + PARTS_TALL - 2.0f };
            const char* pNext = part.next == music::Next::ROUND ? "goes round until told" : part.next == music::Next::STOP ? "then stops" : "then goes on";
            pList->AddRectFilled(at, to, isHeard && place.part == i ? ImGui::GetColorU32(PRESSED_COLOR) : IM_COL32(74, 80, 92, 255), 3.0f);
            pList->PushClipRect(at, to, true);
            pList->AddText({ at.x + 6.0f, at.y + 3.0f }, ImGui::GetColorU32(ImGuiCol_Text), part.name.c_str());
            pList->AddText({ at.x + 14.0f + ImGui::CalcTextSize(part.name.c_str()).x, at.y + 3.0f }, IM_COL32(200, 205, 214, 160), pNext);
            pList->PopClipRect();
        }
        song.parts.empty() ? pList->AddText({ corner.x + 6.0f, corner.y + 4.0f }, ImGui::GetColorU32(ImGuiCol_TextDisabled), "Drag here to make a part that the game can ask for, such as Calm or Fight") : void();
        if (mHeld.what == Hold::PART && mHeld.part.empty())
        {
            const float from = corner.x + (float)mHeld.partWas.bar * wide;
            pList->AddRect({ from, corner.y + 1.0f }, { from + (float)mHeld.partWas.bars * wide, corner.y + PARTS_TALL - 2.0f }, IM_COL32(92, 168, 255, 255), 3.0f);
        }
        CORE_ASSERT(bars > 0);
        CORE_ASSERT(wide > 0.0f);
    }

    void MusicWindow::drawPartMenu(SongDraft& draft)
    {
        if (!ImGui::BeginPopup("##part"))
        {
            return;
        }
        const int which = draft.getSong().findPart(mPartMenu);
        if (which < 0)
        {
            ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
            return;
        }
        music::Part part = draft.getSong().parts[(std::size_t)which];
        CORE_ASSERT(part.bars > 0);
        ImGui::IsWindowAppearing() ? ImGui::SetKeyboardFocusHere() : void();
        ImGui::SetNextItemWidth(180.0f);
        ImGui::InputText("##name", &mPartName, ImGuiInputTextFlags_AutoSelectAll);
        const bool isNamed = ImGui::IsItemDeactivatedAfterEdit() && mPartName != part.name;
        ImGui::TextDisabled("When it's over:");
        const music::Part before = part;
        part.next = ImGui::RadioButton("Goes round until the game asks for another", part.next == music::Next::ROUND) ? music::Next::ROUND : part.next;
        const std::string on = part.to.empty() ? "Goes on to the next###on" : "Goes on to " + part.to + "###on";
        part.next = ImGui::RadioButton(on.c_str(), part.next == music::Next::ON) ? music::Next::ON : part.next;
        part.next = ImGui::RadioButton("Stops", part.next == music::Next::STOP) ? music::Next::STOP : part.next;
        if (part.next == music::Next::ON && ImGui::BeginCombo("##to", part.to.empty() ? "The next one" : part.to.c_str()))
        {
            part.to = ImGui::Selectable("The next one", part.to.empty()) ? std::string() : part.to;
            for (const music::Part& other : draft.getSong().parts)
            {
                part.to = ImGui::Selectable(other.name.c_str(), other.name == part.to) ? other.name : part.to;
            }
            ImGui::EndCombo();
        }
        ImGui::Separator();
        const bool isWanted = ImGui::MenuItem("Hear It Go There");
        drawHelp("As when the game asks for it: at the next bar, if the song is playing");
        const bool isGone = ImGui::MenuItem("Take It Away");
        part.name = isNamed ? mPartName : part.name;
        const Done done = part != before ? draft.setPart(mPartMenu, part) : Done(true);
        mPartMenu = done.isOk() ? part.name : mPartMenu;
        tell(done);
        if (isWanted)
        {
            isPlaying() && !mIsPattern ? mPlayer.get().go(draft.getSong().findPart(mPartMenu)) : tell(play(false, part.bar));
        }
        isGone ? tell(draft.removePart(mPartMenu)) : void();
        ImGui::EndPopup();
        CORE_ASSERT(isGone || draft.getSong().findPart(mPartMenu) >= 0);
    }

    void MusicWindow::clickTimeline(SongDraft& draft, ImVec2 corner, float wide)
    {
        const ImVec2 mouse = ImGui::GetIO().MousePos;
        const music::Song& song = draft.getSong();
        const float along = (mouse.x - corner.x) / wide;
        const int bar = std::max((int)std::floor(along), 0);
        const bool isRight = ImGui::IsMouseClicked(ImGuiMouseButton_Right);
        mHeld = {};
        mHeld.from = mouse;
        CORE_ASSERT(wide > 0.0f);
        if (mouse.y < corner.y + PARTS_TALL)
        {
            const auto it = std::find_if(song.parts.begin(), song.parts.end(), [bar](const music::Part& part) { return bar >= part.bar && bar < part.getEnd(); });
            if (it != song.parts.end())
            {
                mPartMenu = it->name;
                mPartName = it->name;
                mHeld.part = it->name;
                mHeld.partWas = *it;
                const bool isEnd = mouse.x > corner.x + (float)it->getEnd() * wide - EDGE;
                mHeld.what = isRight ? Hold::NOTHING : isEnd ? Hold::PART_END : Hold::PART;
                isRight || ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left) ? ImGui::OpenPopup("##part") : void();
                return;
            }
            mHeld.what = isRight ? Hold::NOTHING : Hold::PART;
            mHeld.partWas = { .bar = bar, .bars = 1 };
            return;
        }
        if (mouse.y < corner.y + PARTS_TALL + NUMBERS_TALL)
        {
            tell(play(false, std::min(bar, std::max(song.countBars() - 1, 0))));
            return;
        }
        const int row = (int)((mouse.y - corner.y - PARTS_TALL - NUMBERS_TALL) / ROW_TALL);
        const auto it = std::find_if(song.blocks.begin(), song.blocks.end(), [bar, row](const music::Block& block) { return block.row == row && bar >= block.bar && bar < block.getEnd(); });
        if (it == song.blocks.end())
        {
            const int pattern = draft.getPattern();
            pattern >= 0 && !isRight ? tell(draft.putBlock({ .pattern = pattern, .bar = bar, .bars = song.patterns[(std::size_t)pattern].bars, .row = row })) : void();
            return;
        }
        const std::size_t which = (std::size_t)(it - song.blocks.begin());
        if (isRight)
        {
            tell(draft.removeBlock(which));
            return;
        }
        mHeld.block = which;
        mHeld.blockWas = *it;
        mHeld.what = mouse.x > corner.x + (float)it->getEnd() * wide - EDGE ? Hold::BLOCK_END : Hold::BLOCK;
        draft.choosePattern(mHeld.blockWas.pattern);
        CORE_ASSERT(mHeld.block < draft.getSong().blocks.size());
    }

    void MusicWindow::dragTimeline(SongDraft& draft, ImVec2 corner, float wide)
    {
        const ImVec2 mouse = ImGui::GetIO().MousePos;
        const int along = (int)std::round((mouse.x - mHeld.from.x) / wide);
        const int row = std::clamp((int)std::floor((mouse.y - corner.y - PARTS_TALL - NUMBERS_TALL) / ROW_TALL), 0, countRows(draft.getSong()) - 1);
        CORE_ASSERT(wide > 0.0f);
        if (mHeld.what == Hold::BLOCK || mHeld.what == Hold::BLOCK_END)
        {
            const bool isEnd = mHeld.what == Hold::BLOCK_END;
            music::Block block = mHeld.blockWas;
            block.bar = std::max(block.bar + (isEnd ? 0 : along), 0);
            block.bars = std::max(block.bars + (isEnd ? along : 0), 1);
            block.row = isEnd ? block.row : row;
            (void)draft.moveBlock(mHeld.block, block, mGesture).isOk(); // It waits where there's room
        }
        if (mHeld.what != Hold::PART && mHeld.what != Hold::PART_END)
        {
            return;
        }
        if (!mHeld.part.empty())
        {
            const bool isEnd = mHeld.what == Hold::PART_END;
            music::Part part = mHeld.partWas;
            part.bar = std::max(part.bar + (isEnd ? 0 : along), 0);
            part.bars = std::max(part.bars + (isEnd ? along : 0), 1);
            const int which = draft.getSong().findPart(mHeld.part);
            which >= 0 && draft.getSong().parts[(std::size_t)which] != part ? (void)draft.setPart(mHeld.part, part, mGesture).isOk() : void();
            return;
        }
        const int first = std::max((int)std::floor((mHeld.from.x - corner.x) / wide), 0);
        const int last = std::max((int)std::floor((mouse.x - corner.x) / wide), 0);
        mHeld.partWas.bar = std::min(first, last);
        mHeld.partWas.bars = std::abs(last - first) + 1;
        CORE_ASSERT(mHeld.partWas.bars > 0);
    }

    // What was dragged out where there was none becomes a part once the mouse is let go
    void MusicWindow::finishPart(SongDraft& draft)
    {
        if (mHeld.what != Hold::PART || !mHeld.part.empty() || ImGui::IsMouseDown(ImGuiMouseButton_Left))
        {
            return;
        }
        music::Part part = std::exchange(mHeld, {}).partWas;
        const music::Song& song = draft.getSong();
        CORE_ASSERT(part.bars > 0);
        // Bounded: one of so many names is free
        for (std::size_t i = 1; part.name.empty() && i < song.parts.size() + 2; i++)
        {
            const std::string name = "Part " + std::to_string(i);
            part.name = song.findPart(name) < 0 ? name : part.name;
        }
        const Done done = draft.setPart(part.name, part);
        tell(done);
        if (done.isOk())
        {
            mPartMenu = part.name;
            mPartName = part.name;
            ImGui::OpenPopup("##part");
        }
        CORE_ASSERT(!part.name.empty());
    }
}
