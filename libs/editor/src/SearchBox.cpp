#include "editor/SearchBox.h"

#include <algorithm>
#include <array>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>

#include "Look.h"
#include "editor/Editor.h"

namespace editor
{
    namespace
    {
        constexpr const char* TITLE = "###search";
        constexpr float WIDTH = 640.0f;
        constexpr float DOWN = 0.14f; // Of the window's height, to its top
        constexpr std::size_t MOST_ROWS = 12; // Seen at once
        constexpr std::size_t MOST_FOUND = 200;

        struct Shown
        {
            const char* pName = nullptr;
            std::optional<Found::Kind> kind;
        };

        const std::array<Shown, 4>& getShown()
        {
            static const std::array<Shown, 4> SHOWN = { { { "All", std::nullopt }, { "Commands", Found::Kind::COMMAND }, { "Objects", Found::Kind::OBJECT }, { "Files", Found::Kind::FILE } } };
            return SHOWN;
        }
    }

    void SearchBox::open(const std::string& text)
    {
        mIsNew = true;
        mPutIn = mIsOpen ? std::optional<std::string>(text) : std::nullopt;
        mText = text;
        mFor.clear();
        mAnswer.clear();
        mKind = 0;
        CORE_ASSERT(mKind < getShown().size());
    }

    void SearchBox::draw(Editor& editor)
    {
        if (std::exchange(mIsNew, false))
        {
            ImGui::OpenPopup(TITLE);
            mNeedsKeys = true;
        }
        const ImGuiViewport& viewport = *ImGui::GetMainViewport();
        const float width = std::min(WIDTH, viewport.WorkSize.x - 40.0f);
        ImGui::SetNextWindowPos({ viewport.WorkPos.x + viewport.WorkSize.x / 2.0f, viewport.WorkPos.y + viewport.WorkSize.y * DOWN }, ImGuiCond_Always, { 0.5f, 0.0f });
        ImGui::SetNextWindowSize({ std::max(width, 100.0f), 0.0f });
        mIsOpen = ImGui::BeginPopup(TITLE, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
        if (!mIsOpen)
        {
            return;
        }
        CORE_ASSERT(mKind < getShown().size());
        drawText();
        drawKinds();
        find(editor);
        useKeys(editor);
        drawFound(editor);
        drawAnswer();
        drawHint();
        const std::optional<Found> wanted = std::exchange(mWanted, std::nullopt);
        const bool isDone = wanted.has_value() && use(editor, *wanted, ImGui::GetIO().KeyCtrl);
        if (isDone || ImGui::IsKeyPressed(ImGuiKey_Escape, false))
        {
            ImGui::CloseCurrentPopup();
            mIsOpen = false;
        }
        ImGui::EndPopup();
        CORE_ASSERT(!mWanted.has_value());
    }

    void SearchBox::drawText()
    {
        const auto edit = [](ImGuiInputTextCallbackData* pData) -> int
        {
            SearchBox& box = *static_cast<SearchBox*>(pData->UserData);
            if (pData->EventFlag == ImGuiInputTextFlags_CallbackCompletion)
            {
                box.setKind((box.mKind + (ImGui::GetIO().KeyShift ? getShown().size() - 1 : 1)) % getShown().size());
            }
            else if (box.mPutIn.has_value()) // As the field has text of its own while it has the keys
            {
                const std::string text = *std::exchange(box.mPutIn, std::nullopt);
                pData->DeleteChars(0, pData->BufTextLen);
                pData->InsertChars(0, text.c_str());
            }
            else if (std::exchange(box.mNeedsKeys, false)) // Rather than all of it being chosen, and typed over
            {
                pData->CursorPos = pData->BufTextLen;
                pData->SelectionStart = pData->SelectionEnd = pData->CursorPos;
            }
            CORE_ASSERT(box.mKind < getShown().size());
            return 0;
        };
        if (mNeedsKeys)
        {
            ImGui::SetKeyboardFocusHere();
        }
        CORE_ASSERT(ImGui::GetContentRegionAvail().x > 0.0f);
        ImGui::SetNextItemWidth(-1.0f);
        const ImGuiInputTextFlags flags = ImGuiInputTextFlags_CallbackCompletion | ImGuiInputTextFlags_CallbackAlways;
        ImGui::InputTextWithHint("##text", ICON_FA_MAGNIFYING_GLASS "  Find a command, an object or a file", &mText, flags, edit, this);
    }

    void SearchBox::setKind(std::size_t which)
    {
        CORE_ASSERT(which < getShown().size());
        mKind = which;
        mFor.clear();
        CORE_ASSERT(mFor.empty());
    }

    void SearchBox::drawKinds()
    {
        for (std::size_t i = 0; i < getShown().size(); i++)
        {
            CORE_ASSERT(getShown()[i].pName != nullptr);
            ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(i == mKind ? ImGuiCol_ButtonActive : ImGuiCol_Button));
            if (ImGui::SmallButton(getShown()[i].pName))
            {
                setKind(i);
                mNeedsKeys = true;
            }
            ImGui::PopStyleColor();
            ImGui::SameLine();
        }
        ImGui::TextDisabled("%s", "Tab");
        CORE_ASSERT(mKind < getShown().size());
    }

    void SearchBox::find(Editor& editor)
    {
        const std::string wanted = std::to_string(mKind) + "|" + mText + "|" + editor.describeSearched();
        if (wanted == mFor)
        {
            return;
        }
        const bool isSameText = mFor.find("|" + mText + "|") == 1; // Something else has changed, such as an object being added
        mFor = wanted;
        const std::string chosen = isSameText && mPlace < mFound.size() ? mFound[mPlace].getKey() : std::string();
        mFound = editor.search(mText, getShown()[mKind].kind);
        mFound.resize(std::min(mFound.size(), MOST_FOUND));
        const auto it = std::find_if(mFound.begin(), mFound.end(), [&chosen](const Found& found) { return found.getKey() == chosen; });
        mPlace = it != mFound.end() ? (std::size_t)(it - mFound.begin()) : 0;
        mIsMoved = true;
        if (!isSameText)
        {
            mAnswer.clear();
        }
        CORE_ASSERT(mPlace == 0 || mPlace < mFound.size());
        CORE_ASSERT(mFound.size() <= MOST_FOUND);
    }

    void SearchBox::useKeys(Editor& editor)
    {
        const std::size_t count = mFound.size();
        const int by = (ImGui::IsKeyPressed(ImGuiKey_DownArrow) ? 1 : 0) - (ImGui::IsKeyPressed(ImGuiKey_UpArrow) ? 1 : 0);
        CORE_ASSERT(editor.getWindows().size() > 0);
        if (by != 0 && count > 0)
        {
            mPlace = (mPlace + count + (std::size_t)(by + (int)count)) % count;
            mIsMoved = true;
        }
        if (ImGui::IsKeyPressed(ImGuiKey_Enter, false) || ImGui::IsKeyPressed(ImGuiKey_KeypadEnter, false))
        {
            mNeedsKeys = true; // As the text lets go of them then
            mWanted = mPlace < count ? std::optional<Found>(mFound[mPlace]) : std::nullopt;
        }
        CORE_ASSERT(count == 0 || mPlace < count);
    }

    void SearchBox::drawFound(const Editor& editor)
    {
        if (mFound.empty())
        {
            ImGui::TextDisabled("%s", mText.empty() ? "What you used last is here" : "There's nothing like that");
            return;
        }
        const float row = ImGui::GetFrameHeight();
        const float height = row * (float)std::min(mFound.size(), MOST_ROWS);
        CORE_ASSERT(height > 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { ImGui::GetStyle().ItemSpacing.x, 0.0f });
        if (ImGui::BeginChild("##found", { 0.0f, height }))
        {
            ImGuiListClipper clipper;
            clipper.Begin((int)mFound.size(), row);
            clipper.IncludeItemByIndex((int)mPlace);
            while (clipper.Step()) // Bounded: the clipper goes through the rows once
            {
                for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++)
                {
                    drawRow(editor, (std::size_t)i);
                }
            }
        }
        ImGui::EndChild();
        ImGui::PopStyleVar();
        CORE_ASSERT(mPlace < mFound.size());
    }

    void SearchBox::drawRow(const Editor& editor, std::size_t which)
    {
        CORE_ASSERT(which < mFound.size());
        const Found& found = mFound[which];
        const float height = ImGui::GetFrameHeight();
        const ImVec2 start = ImGui::GetCursorScreenPos();
        const float right = start.x + ImGui::GetContentRegionAvail().x - 8.0f;
        ImGui::PushID((int)which);
        if (ImGui::Selectable("##row", which == mPlace, ImGuiSelectableFlags_NoAutoClosePopups, { 0.0f, height }))
        {
            mPlace = which;
            mWanted = found;
            mNeedsKeys = true;
        }
        if (which == mPlace && std::exchange(mIsMoved, false))
        {
            ImGui::SetScrollHereY(0.5f);
        }
        ImGui::PopID();
        const ImU32 plain = ImGui::GetColorU32(ImGuiCol_Text);
        const ImU32 faint = ImGui::GetColorU32(ImGuiCol_TextDisabled);
        const ImU32 color = editor.canUse(found) ? plain : faint;
        ImDrawList& list = *ImGui::GetWindowDrawList();
        const float y = start.y + ImGui::GetStyle().FramePadding.y;
        CORE_ASSERT(found.pIcon != nullptr);
        list.AddText({ start.x + 8.0f, y }, found.color != 0 ? found.color : color, found.pIcon);
        list.AddText({ start.x + 34.0f, y }, color, found.name.c_str());
        const std::string& end = found.shortcut;
        const float endX = right - ImGui::CalcTextSize(end.c_str()).x;
        list.AddText({ endX, y }, faint, end.c_str());
        const float whereX = start.x + 34.0f + ImGui::CalcTextSize(found.name.c_str()).x + 12.0f;
        list.PushClipRect({ whereX, start.y }, { std::max(whereX, endX - 12.0f), start.y + height }, true);
        list.AddText({ whereX, y }, faint, found.where.c_str());
        list.PopClipRect();
    }

    void SearchBox::drawAnswer() const
    {
        if (mAnswer.empty())
        {
            return;
        }
        const float width = ImGui::GetContentRegionAvail().x;
        const float height = ImGui::CalcTextSize(mAnswer.c_str()).y + ImGui::GetStyle().ItemSpacing.y;
        CORE_ASSERT(width > 0.0f);
        CORE_ASSERT(height > 0.0f);
        ImGui::Separator();
        if (ImGui::BeginChild("##answer", { 0.0f, std::min(height, ImGui::GetMainViewport()->WorkSize.y * 0.35f) }, ImGuiChildFlags_None, ImGuiWindowFlags_HorizontalScrollbar))
        {
            ImGui::PushStyleColor(ImGuiCol_Text, mIsWrong ? FAILURE_COLOR : ImGui::GetStyleColorVec4(ImGuiCol_Text));
            ImGui::TextUnformatted(mAnswer.c_str());
            ImGui::PopStyleColor();
        }
        ImGui::EndChild();
    }

    void SearchBox::drawHint() const
    {
        const Found* pFound = mPlace < mFound.size() ? &mFound[mPlace] : nullptr;
        ImGui::Separator();
        if (pFound != nullptr && !pFound->help.empty())
        {
            ImGui::PushTextWrapPos(0.0f);
            ImGui::TextUnformatted(pFound->help.c_str());
            ImGui::PopTextWrapPos();
        }
        const bool isObject = pFound != nullptr && pFound->kind == Found::Kind::OBJECT;
        const bool isFile = pFound != nullptr && pFound->kind == Found::Kind::FILE;
        const bool isCommand = pFound != nullptr && !isObject && !isFile;
        CORE_ASSERT(!(isObject && isFile));
        CORE_ASSERT(!isCommand || !pFound->target.empty());
        ImGui::TextDisabled("%s", isObject ? "Enter goes to it, Ctrl+Enter only chooses it" : isFile ? "Enter opens it, Ctrl+Enter shows it in the Project window" : isCommand ? "Enter uses it" : "A command can be typed out too, such as object set Lamp Light.intensity 4");
    }

    bool SearchBox::use(Editor& editor, const Found& found, bool isOnlyShown)
    {
        CORE_ASSERT(!found.target.empty());
        mAnswer.clear();
        mIsWrong = false;
        if (!editor.canUse(found))
        {
            mAnswer = found.kind == Found::Kind::COMMAND ? "It can't be used right now" : "It's no longer there";
            mIsWrong = true;
            return false;
        }
        const Command* pCommand = found.isTyped ? editor.getCommands().find(found.target) : nullptr;
        const bool needsMore = pCommand != nullptr && !found.given.isGroup() && std::any_of(pCommand->arguments.begin(), pCommand->arguments.end(), [](const Argument& argument) { return argument.isNeeded; });
        if (needsMore)
        {
            mText = found.target + " ";
            mAnswer = writeUse(*pCommand);
            mFor = std::to_string(mKind) + "|" + mText + "|"; // So that the answer stays
            return false;
        }
        const core::Result<std::string> answer = editor.useFound(found, isOnlyShown);
        mIsWrong = !answer.isOk();
        mAnswer = answer.isOk() ? answer.getValue() : answer.getError();
        CORE_ASSERT(answer.isOk() || !mAnswer.empty());
        return mAnswer.empty();
    }
}
