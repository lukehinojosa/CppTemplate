#include "ImportPreview.h"

#include <algorithm>
#include <cmath>
#include <optional>

#include <IconsFontAwesome6.h>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/Model.h>

#include "Look.h"
#include "SceneWindow.h"

namespace editor
{
    namespace
    {
        constexpr const char* SOUND = "it";

        // Squares behind whatever can be seen through
        void drawSquares(ImVec2 from, ImVec2 size)
        {
            constexpr float SQUARE = 12.0f;
            ImDrawList& list = *ImGui::GetWindowDrawList();
            CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
            const ImVec2 to = { from.x + size.x, from.y + size.y };
            list.AddRectFilled(from, to, IM_COL32(44, 46, 50, 255));
            for (int row = 0; (float)row * SQUARE < size.y; row++)
            {
                for (int column = row % 2; (float)column * SQUARE < size.x; column += 2)
                {
                    const ImVec2 corner = { from.x + (float)column * SQUARE, from.y + (float)row * SQUARE };
                    list.AddRectFilled(corner, { std::min(corner.x + SQUARE, to.x), std::min(corner.y + SQUARE, to.y) }, IM_COL32(52, 54, 59, 255));
                }
            }
        }
    }

    ImportPreview::~ImportPreview()
    {
        CORE_ASSERT(mpWorld == nullptr);
        stop();
    }

    void ImportPreview::stop()
    {
        if (mpWorld != nullptr)
        {
            mpWorld->unload();
        }
        mpWorld.reset();
        mRenderer.unload();
        mSheet = {};
        mIsDrawn = false;
        mAudio.stopSound(SOUND);
        mHasSound = false;
        mPath.clear();
        CORE_ASSERT(mpWorld == nullptr);
    }

    void ImportPreview::update(const std::string& path, const std::string& file, std::int64_t stamp, float dt)
    {
        CORE_ASSERT(!path.empty() && !file.empty());
        mSeconds += (double)dt;
        if (!engine::isWindowOpen()) // As in a test
        {
            return;
        }
        if (path != mPath || stamp != mStamp)
        {
            const std::string kept = path == mPath ? mMove : std::string();
            mPath = path;
            mStamp = stamp;
            read(path, file);
            mMove = kept;
        }
        if (mpWorld != nullptr && mFramesLeft > 0 && mSize.x >= 1.0f && mSize.y >= 1.0f)
        {
            drawModel();
        }
        CORE_ASSERT(mPath == path);
    }

    void ImportPreview::read(const std::string& path, const std::string& file)
    {
        mSort = FileFacts::findSort(path);
        mSeconds = 0.0;
        mIsDrawn = false;
        mHasSound = false;
        mAudio.stopSound(SOUND);
        if (mpWorld != nullptr)
        {
            mpWorld->unload();
            mpWorld.reset();
        }
        switch (mSort)
        {
        case FileFacts::Sort::PICTURE:
            mIsDrawn = mSheet.load(file);
            break;
        case FileFacts::Sort::MODEL:
            readModel(path);
            break;
        case FileFacts::Sort::SOUND:
            mAudio.setKeepsDevice(true); // The game that plays may be using it
            mHasSound = mAudio.init() && mAudio.addSound(SOUND, engine::readSound(file), 1);
            break;
        case FileFacts::Sort::OTHER:
            break;
        }
        CORE_ASSERT(mpWorld == nullptr || mSort == FileFacts::Sort::MODEL);
    }

    void ImportPreview::readModel(const std::string& path)
    {
        CORE_ASSERT(mpWorld == nullptr);
        mpWorld = std::make_unique<objects::World>();
        mpWorld->add("It").add<objects::Model>().file = path; // The copy beside the built games, as in a game
        mFramesLeft = SceneRenderer::FRAMES_TO_SETTLE;
        CORE_ASSERT(mpWorld->getCount() == 1);
    }

    void ImportPreview::drawModel()
    {
        constexpr float LENS = 32.0f; // Degrees
        CORE_ASSERT(mpWorld != nullptr);
        const std::optional<Surround> around = findSurround(mpWorld->list());
        mFramesLeft--;
        if (!around.has_value())
        {
            return; // There's nothing in it
        }
        const float away = around->radius / std::sin(engine::toRadians(LENS) * 0.5f) * std::max(1.0f, mSize.y / mSize.x);
        SceneRenderer::Shot shot = { .width = (int)mSize.x, .height = (int)mSize.y, .hasGrid = true, .isInStudio = true };
        shot.camera.up = { 0.0f, 1.0f, 0.0f };
        shot.camera.fovy = LENS;
        shot.camera.projection = engine::Projection::PERSPECTIVE;
        shot.camera.target = around->middle;
        shot.camera.position = around->middle + engine::Vector3{ std::sin(mTurn.x) * std::cos(mTurn.y), std::sin(mTurn.y), std::cos(mTurn.x) * std::cos(mTurn.y) } * away;
        if (!mRenderer.draw(*mpWorld, shot))
        {
            mFramesLeft = 0;
        }
        CORE_ASSERT(mFramesLeft >= 0);
    }

    int ImportPreview::findFrame(int motion, double seconds) const
    {
        const std::vector<int>& frames = mSheet.getMotion(motion).frames;
        double whole = 0.0;
        CORE_ASSERT(!frames.empty());
        for (const int frame : frames)
        {
            whole += (double)mSheet.getFrame(frame).seconds;
        }
        double left = whole > 0.0 ? std::fmod(seconds, whole) : 0.0;
        for (const int frame : frames)
        {
            left -= (double)mSheet.getFrame(frame).seconds;
            if (left < 0.0)
            {
                return frame;
            }
        }
        CORE_ASSERT(left < 1.0e-3);
        return frames.back();
    }

    void ImportPreview::drawFrame(ImVec2 from, ImVec2 size, int frame) const
    {
        const engine::Texture& texture = mSheet.getTexture();
        const engine::Rectangle& part = mSheet.getFrame(frame).part;
        CORE_ASSERT(texture.isLoaded());
        float scale = std::min(size.x / mSheet.getSize().x, size.y / mSheet.getSize().y);
        scale = scale > 1.0f ? std::floor(scale) : scale; // Whole pixels, so that they're all the same size
        const engine::Vector2 whole = { mSheet.getSize().x * scale, mSheet.getSize().y * scale };
        const engine::Vector2& offset = mSheet.getFrame(frame).offset;
        const ImVec2 low = { std::floor(from.x + (size.x - whole.x) * 0.5f + offset.x * scale), std::floor(from.y + (size.y - whole.y) * 0.5f + offset.y * scale) };
        const float across = (float)texture.getWidth();
        const float down = (float)texture.getHeight();
        ImGui::GetWindowDrawList()->AddImage((ImTextureID)texture.getHandle().id, low, { low.x + part.width * scale, low.y + part.height * scale }, { part.x / across, part.y / down }, { (part.x + part.width) / across, (part.y + part.height) / down });
        CORE_ASSERT(scale > 0.0f);
    }

    void ImportPreview::drawSprite(ImVec2 from, ImVec2 size)
    {
        constexpr float EDGE = 10.0f;
        drawSquares(from, size);
        if (!mIsDrawn || mSheet.getMotionCount() == 0)
        {
            return;
        }
        const int motion = std::max(0, mSheet.findMotion(mMove));
        CORE_ASSERT(motion < mSheet.getMotionCount());
        drawFrame({ from.x + EDGE, from.y + EDGE }, { std::max(1.0f, size.x - EDGE * 2.0f), std::max(1.0f, size.y - EDGE * 2.0f) }, findFrame(motion, mSeconds));
    }

    void ImportPreview::drawSound(ImVec2 from, ImVec2 size, const FileFacts& facts)
    {
        ImDrawList& list = *ImGui::GetWindowDrawList();
        list.AddRectFilled(from, { from.x + size.x, from.y + size.y }, IM_COL32(36, 38, 42, 255), 4.0f);
        const char* pLabel = ICON_FA_PLAY "  Hear It";
        const ImVec2 button = { ImGui::CalcTextSize(pLabel).x + 32.0f, ImGui::GetFrameHeight() * 1.4f };
        ImGui::SetCursorScreenPos({ from.x + (size.x - button.x) * 0.5f, from.y + (size.y - button.y) * 0.5f });
        ImGui::BeginDisabled(!mHasSound);
        if (ImGui::Button(pLabel, button))
        {
            mAudio.stopSound(SOUND);
            mAudio.playSound(SOUND);
        }
        ImGui::EndDisabled();
        ImGui::SetItemTooltip("%.1f seconds, as loud as it will be in the game", (double)facts.seconds);
        CORE_ASSERT(facts.seconds >= 0.0f);
    }

    void ImportPreview::drawMoves(const FileFacts& facts)
    {
        constexpr float SIZE = 58.0f;
        CORE_ASSERT(!facts.moves.empty());
        for (std::size_t i = 0; i < facts.moves.size(); i++)
        {
            const FileFacts::Move& move = facts.moves[i];
            const int motion = mIsDrawn ? mSheet.findMotion(move.name) : -1;
            const bool isPlaying = mMove.empty() ? i == 0 : mMove == move.name;
            ImGui::PushID((int)i);
            const ImVec2 from = ImGui::GetCursorScreenPos();
            const float high = (motion >= 0 ? SIZE : 0.0f) + ImGui::GetTextLineHeight() * 2.0f + 8.0f;
            const float wide = std::max(SIZE, ImGui::CalcTextSize(move.name.c_str()).x) + 12.0f;
            if (ImGui::InvisibleButton("##move", { wide, high }) && motion >= 0)
            {
                play(move.name);
                mSeconds = 0.0;
            }
            const bool isLit = (isPlaying && motion >= 0) || (ImGui::IsItemHovered() && motion >= 0);
            ImGui::GetWindowDrawList()->AddRectFilled(from, { from.x + wide, from.y + high }, ImGui::GetColorU32(isLit ? ImGuiCol_Header : ImGuiCol_FrameBg), 4.0f);
            if (motion >= 0)
            {
                drawFrame({ from.x + 4.0f, from.y + 4.0f }, { wide - 8.0f, SIZE - 6.0f }, findFrame(motion, mSeconds));
            }
            const float text = from.y + high - ImGui::GetTextLineHeight() * 2.0f - 4.0f;
            const std::string length = move.frames > 0 ? std::to_string(move.frames) + (move.frames == 1 ? " frame" : " frames") : engine::format("%.1f s", (double)move.seconds);
            ImGui::GetWindowDrawList()->AddText({ from.x + 6.0f, text }, ImGui::GetColorU32(ImGuiCol_Text), move.name.c_str());
            ImGui::GetWindowDrawList()->AddText({ from.x + 6.0f, text + ImGui::GetTextLineHeight() }, ImGui::GetColorU32(ImGuiCol_TextDisabled), length.c_str());
            ImGui::PopID();
            ImGui::SameLine(0.0f, 6.0f);
        }
        ImGui::NewLine();
        CORE_ASSERT(mSeconds >= 0.0);
    }

    void ImportPreview::draw(ImVec2 size, const FileFacts& facts)
    {
        constexpr float TURN = 0.01f; // Radians for each pixel
        const bool hasMoves = facts.moves.size() > 1 || (facts.moves.size() == 1 && facts.moves.front().name != "all");
        const float strip = hasMoves ? 58.0f + ImGui::GetTextLineHeight() * 2.0f + 28.0f : 0.0f;
        const ImVec2 room = { std::max(40.0f, size.x), std::max(40.0f, size.y - strip) };
        const ImVec2 from = ImGui::GetCursorScreenPos();
        ImGui::SetNextItemAllowOverlap();
        ImGui::InvisibleButton("##preview", room);
        const bool isTurned = ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left, 0.0f);
        if (mSort == FileFacts::Sort::MODEL)
        {
            const ImVec2 moved = isTurned ? ImGui::GetIO().MouseDelta : ImVec2();
            if (moved.x != 0.0f || moved.y != 0.0f || room.x != mSize.x || room.y != mSize.y)
            {
                mTurn = { mTurn.x - moved.x * TURN, std::clamp(mTurn.y + moved.y * TURN, -1.4f, 1.4f) };
                mSize = room;
                mFramesLeft = SceneRenderer::FRAMES_TO_SETTLE;
            }
            ImGui::GetWindowDrawList()->AddRectFilled(from, { from.x + room.x, from.y + room.y }, IM_COL32(12, 12, 13, 255));
            const engine::TextureHandle& picture = mRenderer.getPicture().get();
            if (picture.id != 0 && mpWorld != nullptr)
            {
                ImGui::GetWindowDrawList()->AddImage((ImTextureID)picture.id, from, { from.x + room.x, from.y + room.y }, { 0.0f, 1.0f }, { 1.0f, 0.0f });
            }
        }
        else if (mSort == FileFacts::Sort::SOUND)
        {
            const ImVec2 after = ImGui::GetCursorScreenPos();
            drawSound(from, room, facts);
            ImGui::SetCursorScreenPos(after);
            ImGui::Dummy({ 0.0f, 0.0f });
        }
        else
        {
            drawSprite(from, room);
        }
        if (hasMoves)
        {
            if (ImGui::BeginChild("##moves", { size.x, strip - ImGui::GetStyle().ItemSpacing.y }, 0, ImGuiWindowFlags_HorizontalScrollbar))
            {
                drawMoves(facts);
            }
            ImGui::EndChild();
        }
        CORE_ASSERT(room.x > 0.0f && room.y > 0.0f);
    }
}
