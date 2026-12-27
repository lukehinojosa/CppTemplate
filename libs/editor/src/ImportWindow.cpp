#include "ImportWindow.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "Look.h"
#include "editor/Editor.h"

namespace editor
{
    namespace
    {
        constexpr float WIDE = 560.0f; // When there's room for the choices beside the preview

        std::string getName(const std::string& path)
        {
            return std::filesystem::path(path).filename().string();
        }

        std::string describeCount(std::size_t count, const char* pWhat)
        {
            CORE_ASSERT(pWhat != nullptr);
            return std::to_string(count) + " " + pWhat + (count == 1 ? "" : "s");
        }
    }

    ImportWindow::ImportWindow() : Window("Import", "Import", "What each file is, and all that can be changed about it without changing the file.")
    {
        mBeside = "Scene";
    }

    void ImportWindow::onCodeGoes()
    {
        mPreview.stop();
        CORE_ASSERT(mPaths.empty() || mAt < mPaths.size());
    }

    void ImportWindow::review(std::vector<std::string> paths)
    {
        CORE_ASSERT(!paths.empty());
        mPaths = std::move(paths);
        mAt = 0;
        mOpened.clear();
        mIsHeld = false;
        mIsChanged = false;
        CORE_ASSERT(mAt < mPaths.size());
    }

    void ImportWindow::onUpdate(float dt)
    {
        const ProjectFiles& files = getEditor().getFiles();
        const std::string shown = mAt < mPaths.size() ? mPaths[mAt] : std::string();
        if (std::erase_if(mPaths, [&files](const std::string& path) { return files.find(path) == nullptr; }) > 0) // Or are another project's
        {
            const auto it = std::find(mPaths.begin(), mPaths.end(), shown);
            mAt = it != mPaths.end() ? (std::size_t)(it - mPaths.begin()) : std::min(mAt, mPaths.empty() ? 0 : mPaths.size() - 1);
        }
        const bool isShown = isSeen() && !mPaths.empty() && !getEditor().getImporter().isPreparing(mPaths[mAt]);
        if (!isShown)
        {
            mPreview.stop();
            return;
        }
        const std::string& path = mPaths[mAt];
        mPreview.update(path, files.getFolder() + "/" + path, files.find(path)->time, getEditor().getHost().countReloads(), dt);
        CORE_ASSERT(mAt < mPaths.size());
    }

    void ImportWindow::onDraw()
    {
        if (mPaths.empty())
        {
            ImGui::TextWrapped("Drop pictures, models or sounds on the editor to bring them into the project. They show up here with a guess at what each of them is.");
            ImGui::Spacing();
            ImGui::TextDisabled("Aseprite, Blender, .png, .psd, .glb, .fbx, .wav, .ogg, .mp3 and more");
            return;
        }
        const std::string path = mPaths[mAt]; // As the ones there are can change below
        const float bottom = ImGui::GetFrameHeightWithSpacing() * 2.0f + ImGui::GetStyle().ItemSpacing.y;
        readChoices(path);
        drawTop();
        if (ImGui::BeginChild("##all", { 0.0f, -bottom }))
        {
            drawAll(path);
        }
        ImGui::EndChild();
        drawBottom(path);
        CORE_ASSERT(!path.empty());
    }

    void ImportWindow::readChoices(const std::string& path)
    {
        Importer& importer = getEditor().getImporter();
        if (mIsHeld)
        {
            return;
        }
        if (importer.hasChoices(path))
        {
            mChoices = importer.getChoices(path);
            return;
        }
        const std::string wanted = path + "|" + std::to_string(getEditor().getFiles().getVersion()) + (importer.findFacts(path) != nullptr ? "|read" : "");
        if (wanted != mGuessedFor)
        {
            mGuessedFor = wanted;
            mGuess = importer.guess(path);
        }
        mChoices = mGuess;
        CORE_ASSERT(!mChoices.kinds.empty());
    }

    void ImportWindow::keepChoices()
    {
        CORE_ASSERT(mAt < mPaths.size());
        for (engine::MoveChoices& move : mChoices.moves)
        {
            if (move.marks.has_value())
            {
                std::erase_if(*move.marks, [](const engine::AnimationEvent& mark) { return mark.name.empty(); });
            }
        }
        const core::Result<bool> kept = getEditor().getImporter().choose(mPaths[mAt], mChoices);
        if (!kept.isOk())
        {
            engine::logWarning("EDITOR: %s", kept.getError().c_str());
        }
        mIsChanged = false;
        CORE_ASSERT(!mIsChanged);
    }

    void ImportWindow::drawTop()
    {
        CORE_ASSERT(mAt < mPaths.size());
        if (mPaths.size() < 2)
        {
            return;
        }
        ImGui::BeginDisabled(mAt == 0);
        const bool isBack = ImGui::ArrowButton("##back", ImGuiDir_Left);
        ImGui::EndDisabled();
        ImGui::SameLine();
        ImGui::BeginDisabled(mAt + 1 >= mPaths.size());
        const bool isOn = ImGui::ArrowButton("##on", ImGuiDir_Right);
        ImGui::EndDisabled();
        ImGui::SameLine();
        ImGui::AlignTextToFramePadding();
        ImGui::Text("%d of %d", (int)mAt + 1, (int)mPaths.size());
        ImGui::SameLine();
        if (ImGui::Button("Same for All"))
        {
            chooseForAll();
        }
        ImGui::SetItemTooltip("Has the others of its sort be the same thing, seen from the same place");
        if (isBack || isOn)
        {
            mAt = isOn ? mAt + 1 : mAt - 1;
            mOpened.clear();
        }
        CORE_ASSERT(mAt < mPaths.size());
    }

    void ImportWindow::chooseForAll()
    {
        Importer& importer = getEditor().getImporter();
        const FileFacts::Sort sort = FileFacts::findSort(mPaths[mAt]);
        CORE_ASSERT(!mChoices.kinds.empty());
        for (const std::string& path : mPaths)
        {
            if (FileFacts::findSort(path) != sort)
            {
                continue;
            }
            engine::FileChoices choices = importer.hasChoices(path) ? importer.getChoices(path) : importer.guess(path);
            choices.kinds = mChoices.kinds;
            choices.view = mChoices.view;
            choices.body = mChoices.body;
            const core::Result<bool> kept = importer.choose(path, choices);
            CORE_ASSERT(kept.isOk() || !kept.getError().empty());
            if (!kept.isOk())
            {
                engine::logWarning("EDITOR: %s", kept.getError().c_str());
            }
        }
    }

    void ImportWindow::drawAll(const std::string& path)
    {
        const FileFacts* pFacts = getEditor().getImporter().findFacts(path);
        const ImVec2 room = ImGui::GetContentRegionAvail();
        const bool isWide = room.x >= WIDE;
        const ImVec2 size = isWide ? ImVec2(room.x * 0.5f, room.y) : ImVec2(room.x, std::max(160.0f, room.y * 0.45f));
        const bool isPreparing = getEditor().getImporter().isPreparing(path);
        CORE_ASSERT(room.x > 0.0f);
        if (ImGui::BeginChild("##seen", size, 0, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse))
        {
            if (isPreparing)
            {
                ImGui::TextWrapped(ICON_FA_HOURGLASS "  Blender is getting it ready. That takes a few seconds, and nothing has to wait for it.");
            }
            else
            {
                FileFacts facts = pFacts != nullptr ? *pFacts : FileFacts();
                facts.moves = facts.listMoves(mChoices);
                mPreview.draw(ImGui::GetContentRegionAvail(), facts);
            }
        }
        ImGui::EndChild();
        if (isWide)
        {
            ImGui::SameLine();
        }
        if (ImGui::BeginChild("##choices", { 0.0f, isWide ? 0.0f : std::max(120.0f, ImGui::GetContentRegionAvail().y) }))
        {
            drawChoices(path);
        }
        ImGui::EndChild();
    }

    void ImportWindow::drawChoices(const std::string& path)
    {
        Importer& importer = getEditor().getImporter();
        const FileFacts* pFacts = importer.findFacts(path);
        const std::string problem = importer.findProblem(path);
        ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * 1.25f);
        ImGui::TextUnformatted(getName(path).c_str());
        ImGui::PopFont();
        const std::string about = pFacts != nullptr ? pFacts->describe() + " Here is my guess. You can change anything, now or later." : std::string("Looking at it...");
        ImGui::PushStyleColor(ImGuiCol_Text, problem.empty() ? ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled) : WARNING_COLOR);
        ImGui::TextWrapped("%s", problem.empty() ? about.c_str() : problem.c_str());
        ImGui::PopStyleColor();
        if (!problem.empty() && ImGui::SmallButton("Try Again"))
        {
            importer.prepare(path);
        }
        ImGui::Spacing();
        drawLabels("What is it?", getEditor().listKinds(), false);
        const FileFacts::Sort sort = FileFacts::findSort(path);
        if (sort != FileFacts::Sort::SOUND)
        {
            ImGui::Spacing();
            drawLabels("Where will it be seen?", getFileViews(), true);
        }
        ImGui::Spacing();
        if (pFacts != nullptr)
        {
            const FileFacts facts = *pFacts;
            drawDone(path, facts);
            if (sort == FileFacts::Sort::MODEL)
            {
                drawModel(path, facts);
            }
            else if (!facts.moves.empty())
            {
                ImGui::Spacing();
                drawMoves(path, facts);
            }
        }
        mIsHeld = ImGui::IsAnyItemActive() && mIsChanged;
        if (mIsChanged && !mIsHeld)
        {
            keepChoices();
        }
        CORE_ASSERT(!mIsHeld || mIsChanged);
    }

    void ImportWindow::drawLabels(const char* pTitle, std::span<const FileLabel> labels, bool isView)
    {
        ImGui::SeparatorText(pTitle);
        const float right = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x;
        CORE_ASSERT(!labels.empty());
        for (std::size_t i = 0; i < labels.size(); i++)
        {
            const FileLabel& label = labels[i];
            const bool isOn = isView ? mChoices.view == label.name : std::find(mChoices.kinds.begin(), mChoices.kinds.end(), label.name) != mChoices.kinds.end();
            const float wide = ImGui::CalcTextSize(label.pLabel).x + ImGui::GetStyle().FramePadding.x * 2.0f;
            if (i > 0)
            {
                ImGui::SameLine(0.0f, 5.0f);
                if (ImGui::GetCursorScreenPos().x + wide > right)
                {
                    ImGui::NewLine();
                }
            }
            ImGui::PushStyleColor(ImGuiCol_Button, isOn ? ImVec4(0.20f, 0.42f, 0.74f, 1.0f) : ImGui::GetStyleColorVec4(ImGuiCol_FrameBg));
            if (ImGui::Button(label.pLabel))
            {
                clickLabel(label, isView);
            }
            ImGui::PopStyleColor();
            ImGui::SetItemTooltip("%s%s", label.pHelp, isView ? "" : "\nHold Ctrl to choose several");
        }
    }

    void ImportWindow::clickLabel(const FileLabel& label, bool isView)
    {
        const std::string name(label.name);
        CORE_ASSERT(!name.empty());
        if (isView)
        {
            mChoices.view = name;
            mIsChanged = true;
            return;
        }
        std::vector<std::string>& kinds = mChoices.kinds;
        const bool isOn = std::find(kinds.begin(), kinds.end(), name) != kinds.end();
        if (!ImGui::GetIO().KeyCtrl)
        {
            kinds = { name };
        }
        else if (!isOn)
        {
            kinds.push_back(name);
        }
        else if (kinds.size() > 1) // It's always something
        {
            std::erase(kinds, name);
        }
        const FileFacts* pFacts = getEditor().getImporter().findFacts(mPaths[mAt]);
        mChoices.body = pFacts != nullptr ? guessBody(*pFacts, kinds, mPaths[mAt]) : mChoices.body;
        mIsChanged = true;
        CORE_ASSERT(!mChoices.kinds.empty());
        CORE_ASSERT(mAt < mPaths.size());
    }

    bool ImportWindow::drawLine(const std::string& text, const char* pButton, const char* pHelp)
    {
        CORE_ASSERT(!text.empty());
        const ImGuiStyle& style = ImGui::GetStyle();
        const float wide = pButton != nullptr ? ImGui::CalcTextSize(pButton).x + style.FramePadding.x * 2.0f : 0.0f;
        const float left = ImGui::GetCursorPosX();
        const float right = left + ImGui::GetContentRegionAvail().x;
        ImGui::PushID(text.c_str());
        ImGui::AlignTextToFramePadding();
        ImGui::TextColored(HAPPENED_COLOR, ICON_FA_CHECK);
        ImGui::SameLine();
        ImGui::PushTextWrapPos(std::max(left + 80.0f, right - wide - style.ItemSpacing.x));
        ImGui::TextUnformatted(text.c_str());
        ImGui::PopTextWrapPos();
        if (pHelp != nullptr)
        {
            ImGui::SetItemTooltip("%s", pHelp);
        }
        bool isPressed = false;
        if (pButton != nullptr)
        {
            ImGui::SameLine(std::max(left, right - wide));
            isPressed = ImGui::Button(pButton);
        }
        ImGui::PopID();
        CORE_ASSERT(pButton != nullptr || !isPressed);
        return isPressed;
    }

    bool ImportWindow::drawOpening(const std::string& text, const char* pButton, const char* pHelp)
    {
        CORE_ASSERT(pButton != nullptr && pHelp != nullptr);
        if (drawLine(text, mOpened == pHelp ? "Close" : pButton, pHelp))
        {
            mOpened = mOpened == pHelp ? std::string() : std::string(pHelp);
        }
        return mOpened == pHelp;
    }

    void ImportWindow::drawDone(const std::string& path, const FileFacts& facts)
    {
        ImGui::SeparatorText("Done for you");
        CORE_ASSERT(!path.empty());
        switch (facts.sort)
        {
        case FileFacts::Sort::PICTURE:
            drawPictureDone(facts);
            break;
        case FileFacts::Sort::MODEL:
            drawModelDone(facts);
            if (engine::FileChoices::needsPreparing(path) && drawLine("Made ready by Blender, whenever it's saved", "Again", "Games can't read this kind of file, so what they need is kept beside it. Others don't need Blender to see it."))
            {
                getEditor().getImporter().prepare(path);
            }
            break;
        case FileFacts::Sort::SOUND:
            drawSoundDone(facts);
            break;
        case FileFacts::Sort::OTHER:
            break;
        }
        drawFollowing(path);
    }

    void ImportWindow::drawPictureDone(const FileFacts& facts)
    {
        const bool isSmooth = mChoices.isSmooth.value_or(!facts.isPixelArt);
        CORE_ASSERT(facts.width > 0);
        if (drawLine(isSmooth ? "It's smooth at any size" : "Its pixels stay crisp at any size", isSmooth ? "Crisp" : "Smooth", "How it looks when it's shown larger or smaller than it was drawn"))
        {
            mChoices.isSmooth = !isSmooth;
            mIsChanged = true;
        }
        const bool isPlace = std::find(mChoices.kinds.begin(), mChoices.kinds.end(), "environment") != mChoices.kinds.end();
        isPlace || mChoices.tiles.isAny() ? drawTiles() : void();
        if (!facts.hasFrames && !mChoices.tiles.isAny())
        {
            drawFrames();
        }
        const bool hasTags = !facts.moves.empty() && (facts.moves.size() > 1 || facts.moves.front().name != "all");
        if (facts.hasFrames)
        {
            const std::string text = hasTags ? "Cut into " + describeCount(facts.moves.size(), "move") + ", from your tags" : describeCount((std::size_t)facts.moves.front().frames, "frame") + ", played as one move";
            (void)drawLine(text, nullptr, "Each tag of the drawing is a move with that name. Change them where you draw it, and save.");
        }
        if (std::find(mChoices.kinds.begin(), mChoices.kinds.end(), "ui") == mChoices.kinds.end()) // Menus have sizes of their own
        {
            mChoices.tiles.isAny() ? void() : drawTall(facts);
            mChoices.tiles.isAny() ? void() : drawBody(); // Each tile has its own
        }
    }

    void ImportWindow::drawTiles()
    {
        engine::TileChoices& tiles = mChoices.tiles;
        const std::string text = tiles.isAny() ? "Tiles to paint levels with, " + std::to_string(tiles.width) + " x " + std::to_string(tiles.height) : "Isn't tiles to paint levels with";
        if (!drawOpening(text, tiles.isAny() ? "Change" : "Cut It", "Put it in a level, and drag to paint with what's in it. The Tile Painter has the rest, such as what's to stand on."))
        {
            return;
        }
        std::array<int, 2> size = { tiles.width, tiles.height };
        bool isChanged = false;
        ImGui::Indent();
        for (const int side : { 0, 8, 16, 32 })
        {
            if (ImGui::RadioButton(side == 0 ? "No" : std::to_string(side).c_str(), size[0] == side && size[1] == side))
            {
                size = { side, side };
                isChanged = true;
            }
            ImGui::SameLine();
        }
        ImGui::NewLine();
        ImGui::SetNextItemWidth(150.0f);
        isChanged = ImGui::DragInt2("Pixels each", size.data(), 1.0f, 0, 1024) || isChanged;
        ImGui::Unindent();
        if (isChanged)
        {
            tiles.width = std::clamp(size[0], 0, 1024);
            tiles.height = std::clamp(size[1], 0, 1024);
            mChoices.pixelsPerMetre = tiles.isAny() ? (float)tiles.width : mChoices.pixelsPerMetre;
            mIsChanged = true;
        }
        CORE_ASSERT(tiles.width >= 0 && tiles.height >= 0);
    }

    void ImportWindow::drawFrames()
    {
        const std::string text = mChoices.isCut() ? "Cut into frames of " + std::to_string(mChoices.frameWidth) + " x " + std::to_string(mChoices.frameHeight) : "Shown as one picture";
        if (!drawOpening(text, mChoices.isCut() ? "Change" : "Cut It", "A picture can have many frames side by side, which play one after another"))
        {
            return;
        }
        std::array<int, 2> size = { mChoices.frameWidth, mChoices.frameHeight };
        ImGui::Indent();
        ImGui::SetNextItemWidth(150.0f);
        if (ImGui::DragInt2("Pixels", size.data(), 1.0f, 0, 4096))
        {
            mChoices.frameWidth = std::max(0, size[0]);
            mChoices.frameHeight = std::max(0, size[1]);
            mIsChanged = true;
        }
        ImGui::SetItemTooltip("How wide and high each frame is, or 0 when there's only one");
        ImGui::SetNextItemWidth(150.0f);
        if (ImGui::DragFloat("Frames a second", &mChoices.framesPerSecond, 0.1f, 0.5f, 120.0f, "%.1f", ImGuiSliderFlags_AlwaysClamp))
        {
            mIsChanged = true;
        }
        if (mChoices.isCut())
        {
            mIsChanged = ImGui::Checkbox("Each row is a move", &mChoices.isByRow) || mIsChanged;
            ImGui::SetItemTooltip("Such as walking in the first and jumping in the next. They can be named below.");
        }
        ImGui::Unindent();
        CORE_ASSERT(mChoices.framesPerSecond > 0.0f);
    }

    void ImportWindow::drawModelDone(const FileFacts& facts)
    {
        CORE_ASSERT(facts.sort == FileFacts::Sort::MODEL);
        if (!facts.isOnlyMoves)
        {
            drawTall(facts);
            drawBody();
        }
    }

    void ImportWindow::drawTall(const FileFacts& facts)
    {
        const bool isModel = facts.sort == FileFacts::Sort::MODEL;
        const int pixels = facts.findShownHeight(mChoices);
        float tall = facts.findTall(mChoices);
        CORE_ASSERT(mChoices.scale > 0.0f);
        const bool isOther = isModel && std::abs(mChoices.scale - 1.0f) > 0.001f;
        const std::string made = isOther ? engine::format(", though it was made %.4g m tall", (double)facts.size.y) : isModel ? std::string() : engine::format(", with %.4g pixels to a metre", (double)((float)pixels / std::max(tall, 0.001f)));
        const char* pHelp = isModel ? "How tall it is in the game. The rest of it goes along." : "How tall it is in the game, with any empty space above. Drawings look best together when they all have as many pixels to a metre.";
        if (!drawOpening(engine::format(isModel ? "Stands %.2f m tall" : "%.2f m tall", (double)tall) + made, "Change", pHelp))
        {
            return;
        }
        ImGui::Indent();
        ImGui::SetNextItemWidth(150.0f);
        const bool isChanged = ImGui::DragFloat("Tall", &tall, 0.01f, 0.01f, 500.0f, "%.2f m", ImGuiSliderFlags_AlwaysClamp) && tall > 0.0f;
        if (isChanged && isModel && facts.size.y > 0.0f)
        {
            mChoices.scale = tall / facts.size.y;
            mIsChanged = true;
        }
        if (!isModel && pixels > 0)
        {
            float dense = (float)pixels / std::max(tall, 0.001f);
            ImGui::SetNextItemWidth(150.0f);
            const bool isDenser = ImGui::DragFloat("Pixels to a metre", &dense, 0.25f, 0.1f, 4000.0f, "%.4g", ImGuiSliderFlags_AlwaysClamp);
            mChoices.pixelsPerMetre = isChanged || isDenser ? dense : mChoices.pixelsPerMetre;
            mIsChanged = mIsChanged || isChanged || isDenser;
        }
        ImGui::Unindent();
        CORE_ASSERT(mChoices.pixelsPerMetre >= 0.0f);
    }

    void ImportWindow::drawBody()
    {
        const FileLabel* pBody = findLabel(getFileBodies(), mChoices.body.empty() ? "none" : mChoices.body);
        CORE_ASSERT(!getFileBodies().empty());
        if (pBody == nullptr || !drawOpening(pBody->pLabel, "Change", "What it's like to bump into, once it's put in a scene. Those already in one stay as they are."))
        {
            return;
        }
        ImGui::Indent();
        for (const FileLabel& body : getFileBodies())
        {
            if (ImGui::RadioButton(body.pLabel, pBody == &body))
            {
                mChoices.body = body.name;
                mIsChanged = true;
            }
            ImGui::SetItemTooltip("%s", body.pHelp);
        }
        ImGui::Unindent();
        CORE_ASSERT(pBody->pHelp != nullptr);
    }

    void ImportWindow::drawSoundDone(const FileFacts& facts)
    {
        const bool isSame = std::abs(mChoices.loudness - 1.0f) < 0.001f;
        const std::string text = isSame ? std::string("As loud as in the file") : engine::format("Made %.1f times as loud", (double)mChoices.loudness);
        CORE_ASSERT(facts.loudest >= 0.0f);
        if (!drawOpening(text, "Change", "Quiet sounds are made louder, to be about as loud as others"))
        {
            return;
        }
        ImGui::Indent();
        ImGui::SetNextItemWidth(150.0f);
        if (ImGui::SliderFloat("Times", &mChoices.loudness, 0.1f, 10.0f, "%.1f", ImGuiSliderFlags_Logarithmic | ImGuiSliderFlags_AlwaysClamp))
        {
            mIsChanged = true;
        }
        if (mChoices.loudness * facts.loudest > 1.0f)
        {
            ImGui::TextColored(WARNING_COLOR, "Its loudest parts are cut off");
        }
        ImGui::Unindent();
        CORE_ASSERT(mChoices.loudness > 0.0f);
    }

    void ImportWindow::drawFollowing(const std::string& path)
    {
        const Originals::Original* pOriginal = getEditor().getImporter().getOriginals().find(path);
        CORE_ASSERT(!path.empty());
        if (pOriginal == nullptr)
        {
            (void)drawLine("Changes here whenever the project's own file is saved", nullptr, "The one in the project's folder");
            return;
        }
        const std::string from = pOriginal->from;
        if (drawLine("Follows your file: save it and it changes here", "Stop", from.c_str()))
        {
            core::Data given = core::Data::makeGroup();
            given.set("path", path);
            getEditor().use("asset unfollow", given);
        }
    }

    std::string ImportWindow::findCommand(const std::string& path) const
    {
        std::string text = "engine asset choose ";
        text += path.find(' ') != std::string::npos ? "\"" + path + "\"" : path;
        std::string kinds;
        for (const std::string& kind : mChoices.kinds)
        {
            kinds.append(kinds.empty() ? "" : ",").append(kind);
        }
        text += " --as " + kinds;
        text += mChoices.view.empty() ? std::string() : " --view " + mChoices.view;
        CORE_ASSERT(text.size() > path.size());
        return text;
    }

    void ImportWindow::drawBottom(const std::string& path)
    {
        const bool hasScene = getEditor().getEdits().getWorld() != nullptr;
        const bool canTry = FileFacts::findSort(path) != FileFacts::Sort::SOUND && !getEditor().getImporter().isPreparing(path);
        ImGui::Separator();
        ImGui::BeginDisabled(!canTry);
        if (ImGui::Button(ICON_FA_PERSON_WALKING "  Try It"))
        {
            core::Data given = core::Data::makeGroup();
            given.set("with", path);
            getEditor().use("stage open", given);
        }
        ImGui::EndDisabled();
        ImGui::SetItemTooltip("On a stage, where it can walk about if it's somebody. No scene is changed.");
        ImGui::SameLine();
        ImGui::BeginDisabled(!hasScene || getEditor().getImporter().isPreparing(path));
        if (ImGui::Button(ICON_FA_CUBE "  Put It in the Scene"))
        {
            getEditor().placeInView(path);
        }
        ImGui::EndDisabled();
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
        {
            ImGui::SetTooltip("%s", hasScene ? "Where the Scene window looks" : "There's no scene open");
        }
        ImGui::SameLine();
        if (ImGui::Button("Show the File"))
        {
            core::Data given = core::Data::makeGroup();
            given.set("path", path);
            getEditor().use("asset show", given);
        }
        ImGui::SameLine();
        if (ImGui::Button("Take It Out"))
        {
            getEditor().askToDelete({ path });
        }
        ImGui::SetItemTooltip("Out of the project again. Your own file stays where it is.");
        const std::string command = findCommand(path);
        ImGui::TextDisabled("%s", command.c_str());
        if (ImGui::IsItemClicked())
        {
            ImGui::SetClipboardText(command.c_str());
        }
        ImGui::SetItemTooltip("The same from a terminal. Click to copy.");
        CORE_ASSERT(!command.empty());
    }
}
