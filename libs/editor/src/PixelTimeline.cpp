#include <algorithm>
#include <cmath>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <engine/ModelChoices.h>
#include <objects/MoveNames.h>

#include "PixelWindow.h"
#include "Text.h"

// The layers, frames and moves of a drawing, below it
namespace editor
{
    using Picture = Artwork::Picture;
    using Layer = Picture::Layer;
    using Tag = Picture::Tag;

    namespace
    {
        constexpr float NAMES = 190.0f; // How wide the layers' are
        constexpr float CELL = 27.0f;
        constexpr ImU32 BACK = IM_COL32(37, 39, 43, 255);
        constexpr ImU32 CHOSEN = IM_COL32(51, 107, 189, 255);
        constexpr ImU32 NEAR = IM_COL32(51, 107, 189, 80); // In the same frame or layer

        float getRow()
        {
            return ImGui::GetTextLineHeight() + 7.0f;
        }

        // Layers from the top one down, with each group before what's in it
        std::vector<int> listRows(const Picture& picture)
        {
            const std::vector<Layer>& layers = picture.layers;
            std::vector<int> rows;
            std::vector<int> waiting;
            const auto addInside = [&layers, &waiting](int from, int depth)
            {
                for (int i = from; i < (int)layers.size() && layers[(std::size_t)i].depth >= depth; i++)
                {
                    layers[(std::size_t)i].depth == depth ? waiting.push_back(i) : void();
                }
            };
            addInside(0, 0);
            // Bounded: each layer waits once
            while (!waiting.empty())
            {
                const int layer = waiting.back();
                waiting.pop_back();
                rows.push_back(layer);
                layers[(std::size_t)layer].sort == Layer::Sort::GROUP ? addInside(layer + 1, layers[(std::size_t)layer].depth + 1) : void();
            }
            CORE_ASSERT(rows.size() <= layers.size());
            return rows;
        }

        [[nodiscard]] bool drawIcon(const char* pIcon, const char* pId, bool isOn, const char* pHelp)
        {
            CORE_ASSERT(pIcon != nullptr && pId != nullptr);
            const float side = getRow();
            const ImVec2 at = ImGui::GetCursorScreenPos();
            const bool isPressed = ImGui::InvisibleButton(pId, { side, side });
            const ImVec2 text = ImGui::CalcTextSize(pIcon);
            ImGui::GetWindowDrawList()->AddText({ at.x + (side - text.x) * 0.5f, at.y + (side - text.y) * 0.5f }, ImGui::GetColorU32(ImGuiCol_Text, isOn ? 0.9f : 0.28f), pIcon);
            ImGui::SetItemTooltip("%s", pHelp);
            return isPressed;
        }
    }

    int PixelWindow::findFrame(const Picture& picture, const Tag& move, double seconds)
    {
        const bool isBackward = move.direction == Tag::Direction::REVERSE || move.direction == Tag::Direction::PINGPONG_REVERSE;
        const bool isReturning = move.direction == Tag::Direction::PINGPONG || move.direction == Tag::Direction::PINGPONG_REVERSE;
        std::vector<int> order;
        for (int i = move.from; i <= move.to; i++)
        {
            order.push_back(isBackward ? move.to - (i - move.from) : i);
        }
        for (int i = (int)order.size() - 2; isReturning && i > 0; i--)
        {
            order.push_back(order[(std::size_t)i]);
        }
        double whole = 0.0;
        std::for_each(order.begin(), order.end(), [&picture, &whole](int frame) { whole += (double)picture.frames[(std::size_t)frame].milliseconds; });
        CORE_ASSERT(!order.empty());
        CORE_ASSERT(whole > 0.0);
        double left = std::fmod(std::max(0.0, seconds) * 1000.0, std::max(whole, 1.0));
        for (const int frame : order)
        {
            left -= (double)picture.frames[(std::size_t)frame].milliseconds;
            if (left < 0.0)
            {
                return frame;
            }
        }
        return order.back();
    }

    Tag PixelWindow::findShownMove(const Artwork& artwork) const
    {
        const Picture& picture = artwork.getPicture();
        Tag shown = { .from = 0, .to = (int)picture.frames.size() - 1 };
        bool isFound = false;
        for (const Tag& tag : picture.tags)
        {
            const bool isIn = artwork.getFrame() >= tag.from && artwork.getFrame() <= tag.to;
            if (isIn && (!isFound || tag.to - tag.from < shown.to - shown.from))
            {
                shown = tag;
                isFound = true;
            }
        }
        CORE_ASSERT(shown.from <= shown.to);
        CORE_ASSERT(shown.to < (int)picture.frames.size());
        return shown;
    }

    void PixelWindow::drawTimeline(Drawings::Drawing& drawing)
    {
        Artwork& artwork = drawing.artwork;
        Sight& sight = getSight(drawing);
        const int count = (int)artwork.getPicture().frames.size();
        const float hints = ImGui::GetTextLineHeightWithSpacing();
        sight.from = std::clamp(sight.from, 0, count - 1);
        sight.to = std::clamp(sight.to, sight.from, count - 1);
        ImGui::InvisibleButton("##height", { std::max(1.0f, ImGui::GetContentRegionAvail().x), 4.0f });
        ImGui::IsItemHovered() || ImGui::IsItemActive() ? ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeNS) : void();
        mTimelineHeight = std::clamp(mTimelineHeight - (ImGui::IsItemActive() ? ImGui::GetIO().MouseDelta.y : 0.0f), 80.0f, 800.0f);
        drawFrameButtons(artwork, sight);
        const float high = std::max(1.0f, ImGui::GetContentRegionAvail().y - hints);
        const ImVec2 spacing = ImGui::GetStyle().ItemSpacing;
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { 0.0f, 0.0f });
        if (ImGui::BeginChild("##names", { NAMES, high }, ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse))
        {
            ImGui::SetScrollY(mScrolled);
            ImGui::Dummy({ NAMES, getRow() * 2.0f });
            const std::vector<int> rows = listRows(artwork.getPicture());
            for (const int layer : rows)
            {
                layer < (int)artwork.getPicture().layers.size() ? drawLayerName(artwork, layer, ImGui::GetWindowPos().x) : void(); // One before it may have gone
            }
            ImGui::Dummy({ NAMES, getRow() * 2.0f });
        }
        ImGui::EndChild();
        ImGui::SameLine();
        if (ImGui::BeginChild("##frames", { 0.0f, high }, ImGuiChildFlags_None, ImGuiWindowFlags_HorizontalScrollbar))
        {
            const float left = ImGui::GetCursorScreenPos().x;
            drawMoveBar(artwork, sight, left, CELL);
            drawNumbers(artwork, sight, left, CELL);
            const std::vector<int> rows = listRows(artwork.getPicture());
            std::for_each(rows.begin(), rows.end(), [this, &artwork, &sight, left](int layer) { layer < (int)artwork.getPicture().layers.size() ? drawLayerRow(artwork, sight, layer, left, CELL) : void(); });
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, spacing);
            drawMovePopup(artwork, sight);
            ImGui::PopStyleVar();
            mScrolled = ImGui::GetScrollY();
        }
        ImGui::EndChild();
        ImGui::PopStyleVar();
        CORE_ASSERT(mTimelineHeight > 0.0f);
    }

    void PixelWindow::drawFrameButtons(Artwork& artwork, Sight& sight)
    {
        const int before = artwork.getFrame();
        if (ImGui::Button(mIsPlaying ? ICON_FA_STOP : ICON_FA_PLAY))
        {
            mIsPlaying = !mIsPlaying;
            mSeconds = 0.0;
        }
        ImGui::SetItemTooltip("Plays the move that this frame is in (Enter)");
        ImGui::SameLine();
        ImGui::Button(ICON_FA_PLUS "  Frame") ? tell(artwork.addFrame(false)) : void();
        ImGui::SetItemTooltip("An empty one after this");
        ImGui::SameLine();
        ImGui::Button("Copy") ? tell(artwork.addFrame(true)) : void();
        ImGui::SetItemTooltip("Another like this one after it, to change what moves");
        ImGui::SameLine();
        ImGui::BeginDisabled(artwork.getPicture().frames.size() == 1);
        ImGui::Button("Remove") ? tell(artwork.removeFrames(sight.from, sight.to)) : void();
        ImGui::EndDisabled();
        ImGui::SameLine();
        if (ImGui::Checkbox("Ghosts", &mHasGhosts))
        {
            sight.around = -1;
        }
        ImGui::SetItemTooltip("Shows the frame before faintly in red, and the one after in blue");
        ImGui::SameLine();
        int time = artwork.getPicture().frames[(std::size_t)artwork.getFrame()].milliseconds;
        ImGui::SetNextItemWidth(90.0f);
        ImGui::InputInt("ms", &time, 10, 50);
        ImGui::SetItemTooltip("How long %s shown, in thousandths of a second", sight.from == sight.to ? "this frame is" : "each of the frames that are chosen is");
        const bool isTyped = ImGui::IsItemDeactivatedAfterEdit();
        if (isTyped && time > 0)
        {
            artwork.setMilliseconds(sight.from, sight.to, time);
        }
        ImGui::SameLine();
        if (ImGui::Button(ICON_FA_PLUS "  Layer"))
        {
            artwork.addLayer({});
        }
        ImGui::SetItemTooltip("A sheet to draw on over the others, such as for a hat");
        ImGui::SameLine();
        if (ImGui::Button(ICON_FA_TAG "  Name a Move..."))
        {
            startMove(artwork, sight, -1);
        }
        ImGui::SetItemTooltip("Drag over the numbers of some frames, and call them walk. The game then plays them whenever it walks.");
        if (artwork.getFrame() != before)
        {
            sight.from = artwork.getFrame();
            sight.to = artwork.getFrame();
        }
        CORE_ASSERT(artwork.getFrame() >= 0);
    }

    void PixelWindow::startMove(const Artwork& artwork, const Sight& sight, int move)
    {
        const std::vector<Tag>& tags = artwork.getPicture().tags;
        CORE_ASSERT(move < (int)tags.size());
        mMove = move;
        mTag = move >= 0 ? tags[(std::size_t)move] : Tag{ .from = sight.from, .to = sight.to };
        mIsMoveWanted = true;
        CORE_ASSERT(mTag.from <= mTag.to);
    }

    void PixelWindow::drawMoveBar(Artwork& artwork, Sight& sight, float left, float wide)
    {
        const float row = getRow();
        const std::vector<Tag> tags = artwork.getPicture().tags;
        const float top = ImGui::GetCursorScreenPos().y;
        for (std::size_t i = 0; i < tags.size(); i++)
        {
            const Tag& tag = tags[i];
            const ImVec2 low = { left + (float)tag.from * wide, top };
            const ImVec2 high = { left + (float)(tag.to + 1) * wide - 2.0f, top + row - 2.0f };
            ImGui::PushID((int)i);
            ImGui::SetCursorScreenPos(low);
            if (ImGui::InvisibleButton("##move", { high.x - low.x, high.y - low.y }))
            {
                artwork.choose(artwork.getLayer(), tag.from);
                sight.from = tag.from;
                sight.to = tag.to;
                mSeconds = 0.0;
            }
            if (ImGui::IsItemHovered() && (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left) || ImGui::IsMouseReleased(ImGuiMouseButton_Right)))
            {
                startMove(artwork, sight, (int)i);
            }
            ImGui::SetItemTooltip("%s: frames %d to %d\nDouble-click to change it", tag.name.c_str(), tag.from + 1, tag.to + 1);
            const ImU32 color = IM_COL32(std::max<int>(tag.color.r, 40), std::max<int>(tag.color.g, 40), std::max<int>(tag.color.b, 40), 255);
            ImGui::GetWindowDrawList()->AddRectFilled(low, high, color, 3.0f);
            ImGui::PushClipRect(low, high, true);
            ImGui::GetWindowDrawList()->AddText({ low.x + 5.0f, low.y + 2.0f }, IM_COL32_WHITE, tag.name.c_str());
            ImGui::PopClipRect();
            ImGui::PopID();
        }
        ImGui::SetCursorScreenPos({ left, top });
        ImGui::Dummy({ (float)artwork.getPicture().frames.size() * wide + wide, row });
        CORE_ASSERT(wide > 0.0f);
        CORE_ASSERT(row > 0.0f);
    }

    void PixelWindow::drawNumbers(Artwork& artwork, Sight& sight, float left, float wide)
    {
        const float row = getRow();
        const float top = ImGui::GetCursorScreenPos().y;
        const int count = (int)artwork.getPicture().frames.size();
        const int shown = mIsPlaying ? sight.frame : artwork.getFrame();
        for (int i = 0; i < count; i++)
        {
            const ImVec2 low = { left + (float)i * wide, top };
            const std::string number = std::to_string(i + 1);
            ImGui::PushID(i);
            ImGui::SetCursorScreenPos(low);
            ImGui::InvisibleButton("##number", { wide, row }, ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight);
            if (ImGui::IsItemActivated())
            {
                const bool isInside = ImGui::IsMouseDown(ImGuiMouseButton_Right) && i >= sight.from && i <= sight.to;
                sight.from = isInside ? sight.from : ImGui::GetIO().KeyShift ? std::min(sight.from, i) : i;
                sight.to = isInside ? sight.to : ImGui::GetIO().KeyShift ? std::max(sight.to, i) : i;
                artwork.choose(artwork.getLayer(), i);
                mIsPlaying = false;
            }
            if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left)) // From here to where the mouse is
            {
                const int other = std::clamp((int)std::floor((ImGui::GetMousePos().x - left) / wide), 0, count - 1);
                sight.from = std::min(i, other);
                sight.to = std::max(i, other);
            }
            if (ImGui::BeginPopupContextItem("##menu"))
            {
                drawFrameMenu(artwork, sight);
                ImGui::EndPopup();
            }
            const bool isIn = i >= sight.from && i <= sight.to;
            const ImVec2 text = ImGui::CalcTextSize(number.c_str());
            ImGui::GetWindowDrawList()->AddRectFilled(low, { low.x + wide - 1.0f, low.y + row - 1.0f }, i == shown ? CHOSEN : isIn ? NEAR : BACK);
            ImGui::GetWindowDrawList()->AddText({ low.x + (wide - text.x) * 0.5f, low.y + 3.0f }, ImGui::GetColorU32(i == shown || isIn ? ImGuiCol_Text : ImGuiCol_TextDisabled), number.c_str());
            ImGui::PopID();
            if (count != (int)artwork.getPicture().frames.size())
            {
                break; // One was added or removed just now
            }
        }
        ImGui::SetCursorScreenPos({ left, top + row });
        CORE_ASSERT(count > 0);
        CORE_ASSERT(sight.from <= sight.to);
    }

    void PixelWindow::drawFrameMenu(Artwork& artwork, Sight& sight)
    {
        const int frame = artwork.getFrame();
        const int count = (int)artwork.getPicture().frames.size();
        const bool isOne = sight.from == sight.to;
        CORE_ASSERT(frame < count);
        ImGui::MenuItem("Add an Empty One After It") ? tell(artwork.addFrame(false)) : void();
        ImGui::MenuItem("Copy It") ? tell(artwork.addFrame(true)) : void();
        ImGui::MenuItem("Move It Forward", nullptr, false, isOne && frame > 0) ? tell(artwork.moveFrame(frame, frame - 1)) : void();
        ImGui::MenuItem("Move It Back", nullptr, false, isOne && frame + 1 < count) ? tell(artwork.moveFrame(frame, frame + 1)) : void();
        if (ImGui::MenuItem("Name a Move..."))
        {
            startMove(artwork, sight, -1);
        }
        ImGui::Separator();
        ImGui::MenuItem(isOne ? "Remove It" : "Remove Them", nullptr, false, sight.to - sight.from + 1 < count) ? tell(artwork.removeFrames(sight.from, sight.to)) : void();
        if (artwork.getFrame() != frame || (int)artwork.getPicture().frames.size() != count)
        {
            sight.from = artwork.getFrame();
            sight.to = artwork.getFrame();
        }
        CORE_ASSERT(sight.from <= sight.to);
    }

    void PixelWindow::drawLayerRow(Artwork& artwork, Sight& sight, int layer, float left, float wide)
    {
        const float row = getRow();
        const float top = ImGui::GetCursorScreenPos().y;
        const int count = (int)artwork.getPicture().frames.size();
        ImDrawList& list = *ImGui::GetWindowDrawList();
        ImGui::PushID(layer);
        for (int i = 0; i < count && i < (int)artwork.getPicture().frames.size(); i++)
        {
            const ImVec2 low = { left + (float)i * wide, top };
            const ImVec2 middle = { low.x + (wide - 1.0f) * 0.5f, low.y + (row - 1.0f) * 0.5f };
            ImGui::PushID(i);
            ImGui::SetCursorScreenPos(low);
            ImGui::InvisibleButton("##cel", { wide, row }, ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight);
            if (ImGui::IsItemActivated())
            {
                sight.from = ImGui::GetIO().KeyShift ? std::min(sight.from, i) : i;
                sight.to = ImGui::GetIO().KeyShift ? std::max(sight.to, i) : i;
                artwork.choose(layer, i);
                mIsPlaying = false;
            }
            if (ImGui::BeginPopupContextItem("##menu"))
            {
                drawCelMenu(artwork, layer, i);
                ImGui::EndPopup();
            }
            const bool isRow = layer == artwork.getLayer();
            const bool isColumn = i == artwork.getFrame();
            list.AddRectFilled(low, { low.x + wide - 1.0f, low.y + row - 1.0f }, isRow && isColumn ? CHOSEN : isRow || isColumn || (i >= sight.from && i <= sight.to) ? NEAR : BACK);
            const Picture::Cel* pCel = i < (int)artwork.getPicture().frames.size() ? artwork.getPicture().findCel((std::size_t)i, layer) : nullptr;
            const Picture::Cel* pBefore = i > 0 ? artwork.getPicture().findCel((std::size_t)i - 1, layer) : nullptr;
            const bool isLinked = pCel != nullptr && pBefore != nullptr && pCel->pPixels == pBefore->pPixels;
            const ImU32 color = ImGui::GetColorU32(ImGuiCol_Text, 0.8f);
            isLinked ? list.AddLine({ middle.x - wide, middle.y }, middle, color, 2.0f) : void();
            pCel != nullptr ? list.AddCircleFilled(middle, 4.0f, color) : list.AddCircle(middle, 3.0f, ImGui::GetColorU32(ImGuiCol_TextDisabled, 0.5f));
            ImGui::PopID();
        }
        ImGui::PopID();
        ImGui::SetCursorScreenPos({ left, top });
        ImGui::Dummy({ (float)count * wide + wide, row });
        CORE_ASSERT(count > 0);
        CORE_ASSERT(wide > 0.0f);
    }

    void PixelWindow::drawCelMenu(Artwork& artwork, int layer, int frame)
    {
        const Picture::Cel* pCel = artwork.getPicture().findCel((std::size_t)frame, layer);
        const Picture::Cel* pBefore = frame > 0 ? artwork.getPicture().findCel((std::size_t)frame - 1, layer) : nullptr;
        const bool isLinked = pCel != nullptr && std::any_of(artwork.getPicture().frames.begin(), artwork.getPicture().frames.end(), [pCel](const Picture::Frame& other) { return std::any_of(other.cels.begin(), other.cels.end(), [pCel](const Picture::Cel& cel) { return &cel != pCel && cel.layer == pCel->layer && cel.pPixels == pCel->pPixels; }); });
        CORE_ASSERT(artwork.getLayer() == layer);
        if (ImGui::MenuItem("Keep It the Same as the One Before", nullptr, false, pBefore != nullptr))
        {
            tell(artwork.linkCel(frame - 1, frame));
        }
        ImGui::SetItemTooltip("They change together from then on, such as a body that stays still while the arms move");
        if (ImGui::MenuItem("Let It Change by Itself", nullptr, false, isLinked))
        {
            tell(artwork.unlinkCel());
        }
        ImGui::Separator();
        if (ImGui::MenuItem("Clear It", nullptr, false, pCel != nullptr))
        {
            artwork.select({ .width = artwork.getPicture().width, .height = artwork.getPicture().height });
            tell(artwork.clearSelected());
        }
        CORE_ASSERT(artwork.getFrame() == frame);
    }

    void PixelWindow::drawLayerName(Artwork& artwork, int layer, float left)
    {
        constexpr float INDENT = 12.0f;
        const Layer shown = artwork.getPicture().layers[(std::size_t)layer];
        const float row = getRow();
        const ImVec2 at = { left, ImGui::GetCursorScreenPos().y };
        const bool isChosen = layer == artwork.getLayer();
        CORE_ASSERT(shown.depth >= 0);
        ImGui::PushID(layer);
        ImGui::GetWindowDrawList()->AddRectFilled(at, { at.x + NAMES - 1.0f, at.y + row - 1.0f }, isChosen ? CHOSEN : BACK);
        if (drawIcon(shown.has(Layer::SHOWN) ? ICON_FA_EYE : ICON_FA_EYE_SLASH, "##eye", shown.has(Layer::SHOWN), "Whether it's seen, here and in the game"))
        {
            artwork.setLayerFlag(layer, Layer::SHOWN, !shown.has(Layer::SHOWN));
        }
        ImGui::SameLine();
        if (drawIcon(shown.has(Layer::CHANGEABLE) ? ICON_FA_LOCK_OPEN : ICON_FA_LOCK, "##lock", !shown.has(Layer::CHANGEABLE), "Whether it can't be drawn on by mistake"))
        {
            artwork.setLayerFlag(layer, Layer::CHANGEABLE, !shown.has(Layer::CHANGEABLE));
        }
        ImGui::SameLine(0.0f, 2.0f + INDENT * (float)shown.depth);
        const float wide = std::max(1.0f, ImGui::GetContentRegionAvail().x);
        if (mRenamed == layer)
        {
            ImGui::IsWindowFocused() && !ImGui::IsAnyItemActive() ? ImGui::SetKeyboardFocusHere() : void();
            ImGui::SetNextItemWidth(wide);
            const bool isEntered = ImGui::InputText("##name", &mLayerName, ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AutoSelectAll);
            const bool isDone = isEntered || ImGui::IsItemDeactivated();
            isDone && !mLayerName.empty() && mLayerName != shown.name && !ImGui::IsKeyPressed(ImGuiKey_Escape) ? artwork.renameLayer(layer, mLayerName) : void();
            mRenamed = isDone ? -1 : mRenamed;
        }
        else
        {
            const ImVec2 text = ImGui::GetCursorScreenPos();
            ImGui::InvisibleButton("##layer", { wide, row }, ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight);
            ImGui::IsItemActivated() ? artwork.choose(layer, artwork.getFrame()) : void();
            const bool isTwice = ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left);
            mLayerName = isTwice ? shown.name : mLayerName;
            mRenamed = isTwice ? layer : mRenamed;
            const std::string label = (shown.sort == Layer::Sort::GROUP ? ICON_FA_FOLDER "  " : shown.sort == Layer::Sort::TILES ? ICON_FA_TABLE_CELLS "  " : "") + shown.name;
            ImGui::PushClipRect(text, { text.x + wide, text.y + row }, true);
            ImGui::GetWindowDrawList()->AddText({ text.x, text.y + 3.0f }, ImGui::GetColorU32(ImGuiCol_Text), label.c_str());
            ImGui::PopClipRect();
            if (ImGui::BeginPopupContextItem("##menu"))
            {
                drawLayerMenu(artwork, layer);
                ImGui::EndPopup();
            }
        }
        ImGui::PopID();
        CORE_ASSERT(wide > 0.0f);
    }

    void PixelWindow::drawLayerMenu(Artwork& artwork, int layer)
    {
        const Layer& shown = artwork.getPicture().layers[(std::size_t)layer];
        const bool isPicture = shown.sort == Layer::Sort::PICTURE;
        int strength = shown.strength * 100 / 255;
        CORE_ASSERT(artwork.getLayer() == layer);
        ImGui::SetNextItemWidth(140.0f);
        ImGui::SliderInt("##strength", &strength, 0, 100, "%d%% solid");
        if (ImGui::IsItemDeactivatedAfterEdit())
        {
            artwork.setLayerLook(layer, (strength * 255 + 50) / 100, shown.mixing);
        }
        if (ImGui::MenuItem("Rename"))
        {
            mLayerName = shown.name;
            mRenamed = layer;
        }
        ImGui::MenuItem("Copy It", nullptr, false, shown.sort != Layer::Sort::GROUP) ? artwork.copyLayer() : void();
        ImGui::MenuItem("Move It Up") ? tell(artwork.moveLayer(true)) : void();
        ImGui::MenuItem("Move It Down") ? tell(artwork.moveLayer(false)) : void();
        ImGui::MenuItem("Join It to the One Below", nullptr, false, isPicture) ? tell(artwork.joinLayer()) : void();
        ImGui::Separator();
        ImGui::MenuItem("Remove It", nullptr, false, artwork.getPicture().layers.size() > 1) ? tell(artwork.removeLayer()) : void();
        CORE_ASSERT(artwork.getLayer() >= 0);
    }

    void PixelWindow::drawUsualMoves(const Artwork& artwork)
    {
        ImGui::TextDisabled("The game plays these by itself");
        for (const std::string_view name : objects::getUsualMoves())
        {
            const std::string text(name);
            ImGui::BeginDisabled(artwork.findMove(text) >= 0);
            if (ImGui::SmallButton(text.c_str()))
            {
                mTag.name = text;
            }
            ImGui::EndDisabled();
            ImGui::SameLine(0.0f, 5.0f);
        }
        ImGui::NewLine();
        CORE_ASSERT(!objects::getUsualMoves().empty());
    }

    void PixelWindow::drawMovePopup(Artwork& artwork, const Sight& sight)
    {
        std::exchange(mIsMoveWanted, false) ? ImGui::OpenPopup("##move") : void();
        if (!ImGui::BeginPopup("##move"))
        {
            return;
        }
        const int count = (int)artwork.getPicture().frames.size();
        ImGui::IsWindowAppearing() ? ImGui::SetKeyboardFocusHere() : void();
        ImGui::SetNextItemWidth(230.0f);
        const bool isEntered = ImGui::InputTextWithHint("##name", "Its name, such as walk", &mTag.name, ImGuiInputTextFlags_EnterReturnsTrue);
        drawUsualMoves(artwork);
        std::array<int, 2> range = { mTag.from + 1, mTag.to + 1 };
        ImGui::SetNextItemWidth(120.0f);
        ImGui::InputInt2("first and last frame", range.data());
        mTag.from = std::clamp(range[0], 1, count) - 1;
        mTag.to = std::clamp(range[1], mTag.from + 1, count) - 1;
        ImGui::SetNextItemWidth(140.0f);
        if (ImGui::BeginCombo("##direction", DIRECTIONS[(std::size_t)mTag.direction].pLabel))
        {
            for (std::size_t i = 0; i < DIRECTIONS.size(); i++)
            {
                mTag.direction = ImGui::Selectable(DIRECTIONS[i].pLabel, (std::size_t)mTag.direction == i) ? (Tag::Direction)i : mTag.direction;
            }
            ImGui::EndCombo();
        }
        const bool isOnceAnyway = !mTag.name.empty() && !engine::seemsToGoRound(mTag.name);
        bool isOnce = isOnceAnyway || mTag.repeats == 1;
        ImGui::BeginDisabled(isOnceAnyway);
        if (ImGui::Checkbox("Only once", &isOnce))
        {
            mTag.repeats = isOnce ? 1 : 0;
        }
        ImGui::EndDisabled();
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip | ImGuiHoveredFlags_AllowWhenDisabled))
        {
            ImGui::SetTooltip("%s", isOnceAnyway ? "Something with this name is only done once anyway" : "It stops at the end instead of going round");
        }
        ImGui::BeginDisabled(mTag.name.empty());
        if (ImGui::Button(mMove >= 0 ? "Change It" : "Name It") || (isEntered && !mTag.name.empty()))
        {
            tell(mMove >= 0 ? artwork.changeMove((std::size_t)mMove, mTag) : artwork.addMove(mTag.name, mTag.from, mTag.to, mTag.direction, mTag.repeats));
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndDisabled();
        ImGui::SameLine();
        if (mMove >= 0 && mMove < (int)artwork.getPicture().tags.size() && ImGui::Button("Take the Name Away"))
        {
            artwork.removeMove((std::size_t)mMove);
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
        CORE_ASSERT(sight.from <= sight.to);
        CORE_ASSERT(mTag.from <= mTag.to);
    }
}
