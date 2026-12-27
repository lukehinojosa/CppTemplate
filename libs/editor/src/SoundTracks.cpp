#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui_internal.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>

#include "AssetDrag.h"
#include "Look.h"
#include "SoundWindow.h"
#include "Text.h"
#include "editor/Editor.h"

// The tracks of a sound, and cutting and moving what's on them with the mouse
namespace editor
{
    namespace
    {
        constexpr float HEADER = 168.0f; // Pixels
        constexpr float TALL = 98.0f;
        constexpr float BAR = 15.0f; // On top of each piece, to move it by
        constexpr float NEAR = 6.0f;
        constexpr float DOT = 5.0f;
        constexpr float RULER = 20.0f;
        constexpr ImU32 CHOICE = IM_COL32(255, 255, 255, 34);
        constexpr ImU32 LINE = IM_COL32(255, 255, 255, 200);
        constexpr ImU32 PLACE = IM_COL32(255, 196, 64, 255);
        constexpr std::array<ImU32, 5> COLORS = { IM_COL32(92, 168, 255, 255), IM_COL32(120, 214, 140, 255), IM_COL32(240, 158, 92, 255), IM_COL32(206, 134, 240, 255), IM_COL32(238, 118, 146, 255) };

        ImU32 dim(ImU32 color, int alpha)
        {
            CORE_ASSERT(alpha >= 0 && alpha <= 255);
            return (color & ~IM_COL32_A_MASK) | ((ImU32)alpha << IM_COL32_A_SHIFT);
        }

        // Drawn taller the quieter it is, or most sounds would look like nothing at all
        float findTall(float level)
        {
            constexpr float LIFT = 0.6f;
            return std::copysign(std::pow(std::min(std::abs(level), 1.0f), LIFT), level);
        }

        // Which piece is there, or as many as there are when none is
        std::size_t findClip(const SoundMix::Track& track, std::size_t frame, std::size_t reach)
        {
            const auto it = std::find_if(track.clips.begin(), track.clips.end(), [frame, reach](const SoundMix::Clip& clip) { return frame + reach >= clip.at && frame < clip.getEnd() + reach; });
            return (std::size_t)(it - track.clips.begin());
        }
    }

    void SoundWindow::moveView(const SoundDraft& draft)
    {
        constexpr double CLOSEST = 200000.0; // Pixels for each second
        constexpr float ROOM = 0.96f;
        const double seconds = std::max((double)draft.getMix().getSeconds(), 0.25);
        const double all = mView.across * ROOM / seconds;
        CORE_ASSERT(mView.across > 0.0f);
        if (mView.wide <= 0.0 || (mView.isAll && mHeld.what == Hold::NOTHING)) // It stays put under the mouse
        {
            mView.wide = all;
            mView.start = 0.0;
        }
        const ImGuiIO& io = ImGui::GetIO();
        if (ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows) && !io.KeyCtrl && io.MouseWheel != 0.0f && io.MousePos.x > mView.left)
        {
            const double under = mView.findSeconds(io.MousePos.x);
            mView.isAll = false;
            io.KeyShift ? mView.start -= io.MouseWheel * 80.0 / mView.wide : mView.wide *= std::pow(1.25, (double)io.MouseWheel);
            mView.wide = std::clamp(mView.wide, std::min(all * 0.5, CLOSEST), CLOSEST);
            mView.start = io.KeyShift ? mView.start : under - (io.MousePos.x - mView.left) / mView.wide;
        }
        if (isPlaying() && mView.wide > all) // Along with what's heard
        {
            const double heard = (double)mPlayer.getPlace() / draft.getMix().rate;
            const double shown = mView.across / mView.wide;
            mView.start = heard < mView.start || heard > mView.start + shown ? heard : mView.start;
        }
        mView.start = std::clamp(mView.start, 0.0, std::max(0.0, seconds - mView.across * 0.5 / mView.wide));
        CORE_ASSERT(mView.wide > 0.0 && std::isfinite(mView.start));
    }

    void SoundWindow::drawTracks(SoundDraft& draft)
    {
        const Open* pSound = getSounds().getShown();
        const float side = ImGui::GetStyle().ScrollbarSize;
        CORE_ASSERT(pSound != nullptr);
        if (pSound != nullptr && std::exchange(mViewed, pSound->path) != pSound->path)
        {
            mView = {};
        }
        mView.left = ImGui::GetCursorScreenPos().x + HEADER;
        mView.across = std::max(ImGui::GetContentRegionAvail().x - HEADER - side, 40.0f);
        moveView(draft);
        drawRuler(draft);
        const float below = ImGui::GetFrameHeightWithSpacing() + side + 4.0f;
        if (ImGui::BeginChild("##tracks", { 0.0f, -below }, ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollWithMouse))
        {
            for (int i = 0; i < (int)draft.getMix().tracks.size(); i++)
            {
                ImGui::PushID(i);
                drawTrack(draft, i);
                ImGui::PopID();
            }
            isRecording() ? drawRecording() : void();
        }
        ImGui::EndChild();
        takeDropped(draft);
        drawBelow(draft);
        mHeld.what = ImGui::IsMouseDown(ImGuiMouseButton_Left) ? mHeld.what : Hold::NOTHING;
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void SoundWindow::drawRuler(SoundDraft& draft)
    {
        constexpr double APART = 74.0; // Pixels, so that the numbers have room
        const ImVec2 corner = { mView.left, ImGui::GetCursorScreenPos().y };
        const double least = APART / mView.wide;
        const double tens = std::pow(10.0, std::floor(std::log10(least)));
        const double step = tens * (least <= tens ? 1.0 : least <= tens * 2.0 ? 2.0 : least <= tens * 5.0 ? 5.0 : 10.0);
        const int digits = std::clamp((int)std::ceil(-std::log10(step) - 0.001), 0, 5);
        ImDrawList* pList = ImGui::GetWindowDrawList();
        CORE_ASSERT(step >= least * 0.999);
        ImGui::SetCursorScreenPos(corner);
        ImGui::InvisibleButton("##ruler", { mView.across, RULER });
        if (ImGui::IsItemActive())
        {
            const std::size_t frame = (std::size_t)std::max(0.0, mView.findSeconds(ImGui::GetIO().MousePos.x) * draft.getMix().rate);
            draft.choose({ draft.getChosen().first, draft.getChosen().last, frame, frame });
        }
        ImGui::SetItemTooltip("Seconds. Click to begin playing there.");
        pList->PushClipRect(corner, { corner.x + mView.across, corner.y + RULER }, true);
        const int first = (int)std::ceil(mView.start / step);
        for (int i = first; mView.findX(i * step) < corner.x + mView.across; i++)
        {
            const double at = i * step;
            const float x = mView.findX(at);
            std::array<char, 24> text{};
            ImFormatString(text.data(), text.size(), "%.*f", digits, at);
            pList->AddLine({ x, corner.y + RULER - 6.0f }, { x, corner.y + RULER }, ImGui::GetColorU32(ImGuiCol_TextDisabled));
            pList->AddText({ x + 4.0f, corner.y }, ImGui::GetColorU32(ImGuiCol_TextDisabled), text.data());
        }
        pList->PopClipRect();
        CORE_ASSERT(mView.wide > 0.0);
    }

    void SoundWindow::drawTrack(SoundDraft& draft, int track)
    {
        const ImVec2 start = ImGui::GetCursorScreenPos();
        const ImVec2 corner = { mView.left, start.y };
        const bool isChosen = draft.getChosen().has(track);
        ImDrawList* pList = ImGui::GetWindowDrawList();
        CORE_ASSERT(track < (int)draft.getMix().tracks.size());
        pList->AddRectFilled(start, { corner.x + mView.across, start.y + TALL }, ImGui::GetColorU32(isChosen ? ImGuiCol_FrameBgHovered : ImGuiCol_FrameBg, isChosen ? 0.6f : 0.45f), 3.0f);
        ImGui::PushClipRect(corner, { corner.x + mView.across, corner.y + TALL }, true);
        const SoundMix& mix = draft.getMix();
        const SoundMix::Track& shown = mix.tracks[(std::size_t)track];
        for (const SoundMix::Clip& clip : shown.clips)
        {
            drawClip(mix, shown, clip, corner, TALL);
        }
        drawLines(track, draft, corner, TALL);
        ImGui::PopClipRect();
        ImGui::SetCursorScreenPos(corner);
        ImGui::InvisibleButton("##wave", { mView.across, TALL });
        const bool isHeld = ImGui::IsItemActive();
        ImGui::IsItemActivated() ? hold(draft, track, corner) : void();
        if (isHeld && mHeld.what != Hold::NOTHING)
        {
            drag(draft, track);
        }
        else if (ImGui::IsItemHovered())
        {
            const std::size_t frame = (std::size_t)std::max(0.0, mView.findSeconds(ImGui::GetIO().MousePos.x) * mix.rate);
            const bool isOnBar = ImGui::GetIO().MousePos.y < corner.y + BAR && findClip(shown, frame, 0) < shown.clips.size();
            ImGui::SetMouseCursor(isOnBar ? ImGuiMouseCursor_ResizeAll : ImGuiMouseCursor_TextInput);
        }
        ImGui::SetCursorScreenPos(start);
        if (ImGui::BeginChild("##header", { HEADER - 6.0f, TALL }, ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse))
        {
            drawHeader(draft, track);
        }
        ImGui::EndChild();
        ImGui::SetCursorScreenPos({ start.x, start.y + TALL + 4.0f });
        ImGui::Dummy({ 1.0f, 0.0f });
    }

    void SoundWindow::drawHeader(SoundDraft& draft, int track)
    {
        if (track >= (int)draft.getMix().tracks.size())
        {
            return;
        }
        SoundMix::Track settings = draft.getMix().tracks[(std::size_t)track];
        const auto toggle = [](const char* pLabel, bool isOn, const ImVec4& color, const char* pHelp)
        {
            CORE_ASSERT(pLabel != nullptr);
            ImGui::PushStyleColor(ImGuiCol_Button, isOn ? color : ImGui::GetStyleColorVec4(ImGuiCol_FrameBg));
            const bool isClicked = ImGui::SmallButton(pLabel);
            ImGui::PopStyleColor();
            ImGui::SetItemTooltip("%s", pHelp);
            ImGui::SameLine(0.0f, 4.0f);
            return isClicked;
        };
        ImGui::Indent(6.0f);
        ImGui::Dummy({ 0.0f, 1.0f });
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32_BLACK_TRANS);
        ImGui::InputText("##name", &settings.name);
        ImGui::PopStyleColor();
        ImGui::IsItemDeactivatedAfterEdit() && !settings.name.empty() ? draft.setTrack(track, settings, "Rename") : void();
        const bool isOff = toggle("Off", settings.isMuted, FAILURE_COLOR, "It isn't heard, in the game either");
        const bool isAlone = toggle("Alone", settings.isAlone, HAPPENED_COLOR, "Only this is heard, but just here while you work on it");
        const bool isRemoved = draft.getMix().tracks.size() > 1 && toggle(ICON_FA_TRASH, false, WARNING_COLOR, "Take this track out");
        ImGui::NewLine();
        float percent = settings.gain * 100.0f;
        ImGui::SetNextItemWidth(-1.0f);
        if (ImGui::SliderFloat("##gain", &percent, 0.0f, 200.0f, "Volume %.0f%%"))
        {
            settings.gain = percent / 100.0f;
            draft.setTrack(track, settings, "Volume", mGesture);
        }
        ImGui::SetNextItemWidth(-1.0f);
        const char* pSide = settings.side == 0.0f ? "In the middle" : settings.side < 0.0f ? "To the left" : "To the right";
        if (ImGui::SliderFloat("##side", &settings.side, -1.0f, 1.0f, pSide))
        {
            settings.side = std::abs(settings.side) < 0.06f ? 0.0f : settings.side;
            draft.setTrack(track, settings, "Side", mGesture);
        }
        ImGui::SetItemTooltip("Leave it in the middle for sounds that come from somewhere in a level, as the game sees to that itself");
        ImGui::Unindent(6.0f);
        if (isOff)
        {
            settings.isMuted = !settings.isMuted;
            draft.setTrack(track, settings, settings.isMuted ? "Turn Off" : "Turn On");
        }
        isAlone ? draft.setAlone(track, !settings.isAlone) : void();
        isRemoved ? draft.removeTrack(track) : void();
        CORE_ASSERT(!draft.getMix().tracks.empty());
    }

    void SoundWindow::drawClip(const SoundMix& mix, const SoundMix::Track& track, const SoundMix::Clip& clip, ImVec2 corner, float tall)
    {
        ImDrawList* pList = ImGui::GetWindowDrawList();
        const float left = mView.findX((double)clip.at / mix.rate);
        const float right = mView.findX((double)clip.getEnd() / mix.rate);
        const std::ptrdiff_t index = &track - mix.tracks.data();
        const ImU32 color = track.isMuted ? IM_COL32(140, 140, 146, 255) : COLORS[(std::size_t)index % COLORS.size()];
        const float middle = corner.y + BAR + (tall - BAR) * 0.5f;
        const float half = (tall - BAR) * 0.5f - 3.0f;
        CORE_ASSERT(clip.pSamples != nullptr);
        pList->AddRectFilled({ left, corner.y + 1.0f }, { right, corner.y + tall - 1.0f }, dim(color, 26), 3.0f);
        pList->AddRectFilled({ left, corner.y + 1.0f }, { right, corner.y + BAR }, dim(color, 120), 3.0f, ImDrawFlags_RoundCornersTop);
        pList->AddLine({ left, middle }, { right, middle }, dim(color, 90));
        const double each = mix.rate / mView.wide; // Frames for each pixel
        const float level = track.gain * mix.gain;
        const float from = std::max(std::floor(left), corner.x);
        const float to = std::min(right, corner.x + mView.across);
        ImVec2 before = { from, middle };
        const int across = (int)std::ceil(to - from);
        for (int i = 0; i < across; i++)
        {
            const float x = from + (float)i;
            const double place = std::max(0.0, mView.findSeconds(x) * mix.rate - (double)clip.at);
            const std::size_t first = std::min((std::size_t)place, clip.count - 1);
            const std::size_t last = std::clamp((std::size_t)(place + each), first + 1, clip.count);
            const SoundMix::Samples::Reach reach = clip.pSamples->findReach(clip.from + first, clip.from + last);
            const float loud = level * clip.getLevel(first);
            const ImVec2 top = { x, middle - findTall(reach.high * loud) * half };
            const ImVec2 bottom = { x, middle - findTall(reach.low * loud) * half };
            each < 1.0 && i > 0 ? pList->AddLine(before, top, color, 1.5f) : pList->AddRectFilled(top, { x + 1.0f, std::max(bottom.y, top.y + 1.0f) }, color);
            before = top;
        }
        const float in = mView.findX((double)(clip.at + clip.fadeIn) / mix.rate);
        const float out = mView.findX((double)(clip.getEnd() - clip.fadeOut) / mix.rate);
        const float under = corner.y + BAR + DOT;
        clip.fadeIn > 0 ? pList->AddLine({ left, corner.y + tall - 2.0f }, { in, under }, LINE) : void();
        clip.fadeOut > 0 ? pList->AddLine({ out, under }, { right, corner.y + tall - 2.0f }, LINE) : void();
        if (right - left > DOT * 5.0f)
        {
            pList->AddCircleFilled({ std::min(std::max(in, left + DOT), right), under }, DOT - 1.0f, LINE);
            pList->AddCircleFilled({ std::max(std::min(out, right - DOT), left), under }, DOT - 1.0f, LINE);
        }
        CORE_ASSERT(right >= left);
    }

    // What's chosen, and where it's heard
    void SoundWindow::drawLines(int track, const SoundDraft& draft, ImVec2 corner, float tall)
    {
        const SoundDraft::Chosen& chosen = draft.getChosen();
        const float rate = (float)draft.getMix().rate;
        ImDrawList* pList = ImGui::GetWindowDrawList();
        CORE_ASSERT(tall > 0.0f);
        if (chosen.has(track))
        {
            const float from = mView.findX((double)chosen.from / rate);
            const float to = mView.findX((double)chosen.to / rate);
            chosen.isPart() ? pList->AddRectFilled({ from, corner.y }, { to, corner.y + tall }, CHOICE) : void();
            pList->AddLine({ from, corner.y }, { from, corner.y + tall }, LINE);
            chosen.isPart() ? pList->AddLine({ to, corner.y }, { to, corner.y + tall }, LINE) : void();
        }
        if (isPlaying())
        {
            const float x = mView.findX((double)mPlayer.getPlace() / rate);
            pList->AddLine({ x, corner.y }, { x, corner.y + tall }, PLACE, 1.5f);
        }
        CORE_ASSERT(rate > 0.0f);
    }

    // Finds out what the mouse took
    void SoundWindow::hold(SoundDraft& draft, int track, ImVec2 corner)
    {
        const SoundMix& mix = draft.getMix();
        const SoundMix::Track& shown = mix.tracks[(std::size_t)track];
        const ImVec2 mouse = ImGui::GetIO().MouseClickedPos[ImGuiMouseButton_Left];
        const std::size_t frame = (std::size_t)std::max(0.0, mView.findSeconds(mouse.x) * mix.rate);
        const std::size_t clip = findClip(shown, frame, (std::size_t)(NEAR / mView.wide * mix.rate));
        mHeld = { .what = Hold::CHOICE, .track = track, .clip = clip, .from = frame };
        CORE_ASSERT(track < (int)mix.tracks.size());
        if (clip < shown.clips.size())
        {
            const SoundMix::Clip& taken = shown.clips[clip];
            mHeld.at = taken.at;
            const auto isNear = [this, &mix, mouse](std::size_t place, float reach) { return std::abs(mView.findX((double)place / mix.rate) - mouse.x) <= reach; };
            const float dot = corner.y + BAR + DOT;
            if (mouse.y < corner.y + BAR)
            {
                mHeld.what = isNear(taken.at, NEAR) ? Hold::START : isNear(taken.getEnd(), NEAR) ? Hold::END : Hold::CLIP;
                draft.choose({ track, track, taken.at, taken.getEnd() });
                return;
            }
            if (std::abs(mouse.y - dot) <= DOT + 2.0f && (isNear(taken.at + taken.fadeIn, DOT * 2.0f) || isNear(taken.getEnd() - taken.fadeOut, DOT * 2.0f)))
            {
                mHeld.what = isNear(taken.at + taken.fadeIn, DOT * 2.0f) ? Hold::FADE_IN : Hold::FADE_OUT;
                return;
            }
            if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
            {
                draft.choose({ track, track, taken.at, taken.getEnd() });
                mHeld.what = Hold::NOTHING;
                return;
            }
        }
        const SoundDraft::Chosen& chosen = draft.getChosen();
        if (ImGui::GetIO().KeyShift) // From where it was chosen to here
        {
            mHeld.from = frame > (chosen.from + chosen.to) / 2 ? chosen.from : chosen.to;
            mHeld.track = chosen.first;
            return;
        }
        draft.choose({ track, track, frame, frame });
        CORE_ASSERT(!draft.getChosen().isPart());
    }

    void SoundWindow::drag(SoundDraft& draft, int track)
    {
        const SoundMix& mix = draft.getMix();
        const ImVec2 mouse = ImGui::GetIO().MousePos;
        const std::size_t frame = (std::size_t)std::max(0.0, mView.findSeconds(mouse.x) * mix.rate);
        const int over = track + (int)std::floor((mouse.y - ImGui::GetItemRectMin().y) / (TALL + 4.0f));
        const int to = std::clamp(over, 0, (int)mix.tracks.size() - 1);
        const bool isMoved = ImGui::IsMouseDragging(ImGuiMouseButton_Left, 3.0f);
        CORE_ASSERT(mHeld.what != Hold::NOTHING);
        if (mHeld.what == Hold::CHOICE)
        {
            isMoved || ImGui::GetIO().KeyShift ? draft.choose({ mHeld.track, to, mHeld.from, frame }) : void();
            return;
        }
        if (!isMoved || mHeld.track >= (int)mix.tracks.size() || mHeld.clip >= mix.tracks[(std::size_t)mHeld.track].clips.size())
        {
            return;
        }
        const SoundMix::Clip& clip = mix.tracks[(std::size_t)mHeld.track].clips[mHeld.clip];
        const std::size_t inside = std::clamp(frame, clip.at, clip.getEnd());
        switch (mHeld.what)
        {
        case Hold::CLIP:
        {
            const std::size_t place = mHeld.at + frame > mHeld.from ? mHeld.at + frame - mHeld.from : 0;
            mHeld.clip = draft.moveClip(mHeld.track, mHeld.clip, to, place, mGesture);
            mHeld.track = to;
            const SoundMix::Clip& moved = draft.getMix().tracks[(std::size_t)to].clips[mHeld.clip];
            draft.choose({ to, to, moved.at, moved.getEnd() });
            break;
        }
        case Hold::FADE_IN: draft.fadeClip(mHeld.track, mHeld.clip, inside - clip.at, clip.fadeOut, mGesture); break;
        case Hold::FADE_OUT: draft.fadeClip(mHeld.track, mHeld.clip, clip.fadeIn, clip.getEnd() - inside, mGesture); break;
        case Hold::START: draft.trimClip(mHeld.track, mHeld.clip, frame, clip.getEnd(), mGesture); break;
        case Hold::END: draft.trimClip(mHeld.track, mHeld.clip, clip.at, frame, mGesture); break;
        case Hold::CHOICE:
        case Hold::NOTHING: break;
        }
        CORE_ASSERT(!draft.getMix().tracks.empty());
    }

    void SoundWindow::takeDropped(SoundDraft& draft)
    {
        const std::vector<std::string> dragged = getDraggedAssets();
        if (dragged.empty() || !SoundFiles::isOne(dragged.front()) || !ImGui::BeginDragDropTarget())
        {
            return;
        }
        if (ImGui::AcceptDragDropPayload(ASSET_PAYLOAD) != nullptr)
        {
            const double at = std::max(0.0, mView.findSeconds(ImGui::GetIO().MousePos.x));
            useLater("sound add", { { "path", dragged.front() }, { "at", at } });
        }
        ImGui::EndDragDropTarget();
        CORE_ASSERT(!draft.getMix().tracks.empty());
    }

    void SoundWindow::drawBelow(SoundDraft& draft)
    {
        const double rate = draft.getMix().rate;
        const float side = ImGui::GetStyle().ScrollbarSize;
        const ImVec2 at = { mView.left, ImGui::GetCursorScreenPos().y };
        ImS64 scroll = (ImS64)(mView.start * rate);
        const ImS64 shown = std::max<ImS64>((ImS64)(mView.across / mView.wide * rate), 1);
        const ImS64 all = std::max<ImS64>((ImS64)draft.getMix().countFrames(), shown);
        CORE_ASSERT(rate > 0.0);
        ImGui::ScrollbarEx({ at.x, at.y, at.x + mView.across, at.y + side }, ImGui::GetID("##scroll"), ImGuiAxis_X, &scroll, shown, all) ? void(mView.start = (double)scroll / rate) : void();
        ImGui::Dummy({ 1.0f, side });
        if (ImGui::Button(ICON_FA_PLUS "  Add a Sound..."))
        {
            mSearch.clear();
            ImGui::OpenPopup("##add");
        }
        ImGui::SetItemTooltip("Another of the project's, on a track of its own. Or drag one here from the Project window.");
        ImGui::SameLine();
        ImGui::Button("Empty Track") ? draft.addTrack({}, {}, draft.getMix().rate) : void();
        ImGui::SameLine();
        const bool isCloser = ImGui::Button(ICON_FA_MAGNIFYING_GLASS_PLUS);
        ImGui::SameLine(0.0f, 4.0f);
        const bool isFarther = ImGui::Button(ICON_FA_MAGNIFYING_GLASS_MINUS);
        ImGui::SameLine(0.0f, 4.0f);
        const bool isAll = ImGui::Button("See All");
        const double middle = mView.findSeconds(mView.left + mView.across * 0.5f);
        if (isCloser || isFarther)
        {
            mView.isAll = false;
            mView.wide *= isCloser ? 1.6 : 1.0 / 1.6;
            mView.start = std::max(0.0, middle - mView.across * 0.5 / mView.wide);
        }
        mView.isAll = mView.isAll || isAll;
        ImGui::SetNextWindowSize({ 360.0f, 300.0f });
        if (ImGui::BeginPopup("##add"))
        {
            ImGui::IsWindowAppearing() ? ImGui::SetKeyboardFocusHere() : void();
            ImGui::SetNextItemWidth(-1.0f);
            ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search the project's sounds", &mSearch);
            drawOthers("sound add");
            ImGui::EndPopup();
        }
        CORE_ASSERT(mView.wide >= 0.0);
    }
}
