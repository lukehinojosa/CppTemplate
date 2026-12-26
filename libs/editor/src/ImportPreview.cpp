#include "ImportPreview.h"

#include <algorithm>
#include <cmath>

#include <IconsFontAwesome6.h>

#include <core/Assert.h>
#include <engine/Model.h>
#include <engine/Tools.h>
#include <objects/Model.h>

#include "Look.h"
#include "editor/FileGuess.h"

namespace editor
{
    namespace
    {
        constexpr const char* SOUND = "it";
        constexpr float REST = 0.7f; // Seconds between one time and the next, for what doesn't go round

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

    void ImportPreview::play(const std::string& move)
    {
        mMove = move;
        mSeconds = 0.0;
        mIsPaused = false;
        mIsFramed = false;
        CORE_ASSERT(!mIsPaused);
    }

    void ImportPreview::update(const std::string& path, const std::string& file, std::int64_t stamp, int reloads, float dt)
    {
        CORE_ASSERT(!path.empty() && !file.empty());
        mSeconds += mIsPaused ? 0.0 : (double)dt;
        mClock += (double)dt;
        if (!engine::isWindowOpen()) // As in a test
        {
            return;
        }
        const engine::Model* pModel = mpWorld != nullptr && path == mPath ? mpWorld->getModel(path) : nullptr;
        if (path != mPath || (stamp != mStamp && pModel == nullptr))
        {
            const std::string kept = path == mPath ? mMove : std::string();
            mPath = path;
            mStamp = stamp;
            read(path, file);
            mMove = kept;
            pModel = mpWorld != nullptr ? mpWorld->getModel(path) : nullptr;
        }
        mStamp = stamp;
        if (reloads != mReloads)
        {
            mReloads = reloads;
            mFramesLeft = SceneRenderer::FRAMES_TO_SETTLE;
            mIsFramed = false;
        }
        if (pModel != nullptr)
        {
            update(*pModel, dt);
        }
        goRound();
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
        mIsPaused = false;
        mIsFramed = false;
        mWorn.clear();
        mPressed.clear();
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

    void ImportPreview::goRound()
    {
        if (!mIsDrawn || mSheet.getMotionCount() == 0)
        {
            return;
        }
        const int motion = std::max(0, findMotion(mMove));
        const double length = (double)mSheet.getSeconds(motion);
        const double whole = length + (mSheet.getMotion(motion).goesRound ? 0.0 : (double)REST);
        mMove = mSheet.getMotion(motion).from;
        mSeconds = !mIsPaused && whole > 0.0 ? std::fmod(mSeconds, whole) : mSeconds;
        CORE_ASSERT(mSeconds >= 0.0);
    }

    void ImportPreview::update(const engine::Model& model, float dt)
    {
        CORE_ASSERT(mpWorld != nullptr);
        const engine::Skeleton& skeleton = model.getSkeleton();
        const int count = skeleton.getAnimationCount();
        objects::Model* pShown = mpWorld->list().front()->get<objects::Model>();
        if (!CORE_ASSERT(pShown != nullptr) || count == 0)
        {
            return;
        }
        int number = -1;
        for (int i = 0; i < count && number < 0; i++)
        {
            number = skeleton.getFirstName(i) == mMove ? i : -1;
        }
        const std::string usual = guessMove(skeleton);
        number = number >= 0 ? number : std::max(0, skeleton.findAnimation(usual));
        mMove = skeleton.getFirstName(number);
        const float length = skeleton.getSeconds(number);
        const double whole = (double)length + (skeleton.goesRound(number) ? 0.0 : (double)REST);
        mSeconds = !mIsPaused && whole > 0.0 ? std::fmod(mSeconds, whole) : mSeconds;
        if (!mIsFramed)
        {
            frame(model);
        }
        pShown->showMove(skeleton.getAnimationName(number), std::min((float)mSeconds, length));
        mFramesLeft = mIsPaused ? mFramesLeft : std::max(mFramesLeft, 1);
        CORE_ASSERT(dt >= 0.0f);
    }

    void ImportPreview::frame(const engine::Model& model)
    {
        constexpr int LOOKS = 12;
        const engine::Skeleton& skeleton = model.getSkeleton();
        objects::Model* pShown = mpWorld->list().front()->get<objects::Model>();
        mAround = model.getBox();
        for (int i = 0; i < skeleton.getAnimationCount(); i++)
        {
            for (int look = 0; look < LOOKS && skeleton.getFirstName(i) == mMove; look++)
            {
                engine::Box box;
                pShown->showMove(skeleton.getAnimationName(i), skeleton.getSeconds(i) * (float)look / (float)(LOOKS - 1));
                if (pShown->findBox(box))
                {
                    mAround.lowest = { std::min(mAround.lowest.x, box.lowest.x), std::min(mAround.lowest.y, box.lowest.y), std::min(mAround.lowest.z, box.lowest.z) };
                    mAround.highest = { std::max(mAround.highest.x, box.highest.x), std::max(mAround.highest.y, box.highest.y), std::max(mAround.highest.z, box.highest.z) };
                }
            }
        }
        mIsFramed = true;
        CORE_ASSERT(mAround.lowest.y <= mAround.highest.y);
    }

    void ImportPreview::wear(const std::vector<engine::SurfaceChoices>& surfaces, const std::string& lit)
    {
        constexpr engine::Color LIGHT = { 255, 150, 40, 255 };
        std::string worn = lit + "|";
        std::vector<engine::SurfaceChoices> all = surfaces;
        const auto it = std::find_if(all.begin(), all.end(), [&lit](const engine::SurfaceChoices& each) { return each.name == lit; });
        if (!lit.empty())
        {
            engine::SurfaceChoices& shown = it != all.end() ? *it : all.emplace_back(engine::SurfaceChoices{ .name = lit });
            shown.glow = LIGHT;
            shown.glowStrength = 0.35f;
        }
        for (const engine::SurfaceChoices& each : all)
        {
            worn += each.write().write(false);
        }
        if (mpWorld == nullptr || worn == mWorn)
        {
            return;
        }
        mpWorld->wearSurfaces(mPath, all);
        mWorn = worn;
        mFramesLeft = SceneRenderer::FRAMES_TO_SETTLE;
        CORE_ASSERT(!mWorn.empty());
    }

    engine::Camera3D ImportPreview::aim() const
    {
        constexpr float LENS = 32.0f; // Degrees
        const engine::Vector3 middle = (mAround.lowest + mAround.highest) * 0.5f;
        const float radius = std::max(0.01f, engine::distance(mAround.lowest, mAround.highest) * 0.5f);
        const float away = radius / std::sin(engine::toRadians(LENS) * 0.5f) * std::max(1.0f, mSize.y / std::max(1.0f, mSize.x));
        engine::Camera3D camera{};
        camera.up = { 0.0f, 1.0f, 0.0f };
        camera.fovy = LENS;
        camera.projection = engine::Projection::PERSPECTIVE;
        camera.target = middle;
        camera.position = middle + engine::Vector3{ std::sin(mTurn.x) * std::cos(mTurn.y), std::sin(mTurn.y), std::cos(mTurn.x) * std::cos(mTurn.y) } * away;
        CORE_ASSERT(away > 0.0f);
        return camera;
    }

    void ImportPreview::press(ImVec2 from)
    {
        CORE_ASSERT(mSort == FileFacts::Sort::MODEL);
        const engine::Model* pModel = mpWorld != nullptr ? mpWorld->getModel(mPath) : nullptr;
        const ImVec2 mouse = ImGui::GetIO().MousePos;
        CORE_ASSERT(mSize.x > 0.0f && mSize.y > 0.0f);
        if (pModel != nullptr)
        {
            mPressed = pModel->findSurface(engine::makeRay({ mouse.x, mouse.y }, aim(), { from.x, from.y, mSize.x, mSize.y }), engine::makeIdentity());
        }
    }

    void ImportPreview::drawModel()
    {
        CORE_ASSERT(mpWorld != nullptr);
        const engine::Model* pModel = mpWorld->getModel(mPath);
        mFramesLeft--;
        if (pModel == nullptr)
        {
            return; // There's nothing in it
        }
        if (!mIsFramed)
        {
            frame(*pModel);
        }
        SceneRenderer::Shot shot = { .camera = aim(), .width = (int)mSize.x, .height = (int)mSize.y, .hasGrid = true, .isInStudio = true };
        if (!mRenderer.draw(*mpWorld, shot))
        {
            mFramesLeft = 0;
        }
        CORE_ASSERT(mFramesLeft >= 0);
    }

    int ImportPreview::findMotion(const std::string& from) const
    {
        int found = -1;
        for (int i = 0; i < mSheet.getMotionCount() && found < 0; i++)
        {
            found = mSheet.getMotion(i).from == from ? i : -1;
        }
        CORE_ASSERT(found < mSheet.getMotionCount());
        return found;
    }

    int ImportPreview::findFrame(int motion, double seconds) const
    {
        const engine::SpriteSheet::Motion& played = mSheet.getMotion(motion);
        CORE_ASSERT(!played.frames.empty());
        const double length = (double)mSheet.getSeconds(motion);
        const bool isOver = !played.goesRound && seconds >= length;
        return isOver ? played.frames.back() : played.frames[mSheet.findStep(motion, (float)(length > 0.0 ? std::fmod(seconds, length) : 0.0))];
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
        const int motion = std::max(0, findMotion(mMove));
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
            const int motion = mIsDrawn ? findMotion(move.from) : -1;
            const std::string& own = move.from;
            const bool canPlay = motion >= 0 || mpWorld != nullptr;
            const bool isPlaying = mMove.empty() ? i == 0 : mMove == own;
            ImGui::PushID((int)i);
            const ImVec2 from = ImGui::GetCursorScreenPos();
            const float high = (motion >= 0 ? SIZE : 0.0f) + ImGui::GetTextLineHeight() * 2.0f + 8.0f;
            const float wide = std::max(SIZE, ImGui::CalcTextSize(move.name.c_str()).x) + 12.0f;
            if (ImGui::InvisibleButton("##move", { wide, high }) && canPlay)
            {
                play(own);
            }
            const bool isLit = canPlay && (isPlaying || ImGui::IsItemHovered());
            ImGui::GetWindowDrawList()->AddRectFilled(from, { from.x + wide, from.y + high }, ImGui::GetColorU32(isLit ? ImGuiCol_Header : ImGuiCol_FrameBg), 4.0f);
            if (motion >= 0)
            {
                drawFrame({ from.x + 4.0f, from.y + 4.0f }, { wide - 8.0f, SIZE - 6.0f }, findFrame(motion, mClock));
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

    void ImportPreview::drawTime(const FileFacts& facts)
    {
        const auto isIt = [this](const FileFacts::Move& move) { return move.from == mMove; };
        const auto it = std::find_if(facts.moves.begin(), facts.moves.end(), isIt);
        const float length = it != facts.moves.end() ? it->seconds : 0.0f;
        float seconds = std::min((float)mSeconds, length);
        CORE_ASSERT(length >= 0.0f);
        if (ImGui::Button(mIsPaused ? ICON_FA_PLAY : ICON_FA_PAUSE, { ImGui::GetFrameHeight() * 1.4f, 0.0f }))
        {
            mIsPaused = !mIsPaused;
        }
        ImGui::SetItemTooltip("%s", mIsPaused ? "Play it" : "Hold it still");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(-FLT_MIN);
        if (ImGui::SliderFloat("##time", &seconds, 0.0f, std::max(length, 0.001f), "%.2f s", ImGuiSliderFlags_AlwaysClamp))
        {
            mIsPaused = true;
            mSeconds = (double)seconds;
            mFramesLeft = SceneRenderer::SMALL_FRAMES;
        }
        const ImVec2 low = ImGui::GetItemRectMin();
        const ImVec2 high = ImGui::GetItemRectMax();
        for (std::size_t i = 0; it != facts.moves.end() && i < it->marks.size() && length > 0.0f; i++)
        {
            const float x = low.x + (high.x - low.x) * std::clamp(it->marks[i].seconds / length, 0.0f, 1.0f);
            ImGui::GetWindowDrawList()->AddRectFilled({ x - 1.0f, low.y }, { x + 1.0f, high.y }, ImGui::GetColorU32(HAPPENED_COLOR));
        }
        CORE_ASSERT(mSeconds >= 0.0);
    }

    void ImportPreview::draw(ImVec2 size, const FileFacts& facts)
    {
        constexpr float TURN = 0.01f; // Radians for each pixel
        constexpr float NEAR = 4.0f; // Pixels that a press can wander
        const bool isModel = mSort == FileFacts::Sort::MODEL;
        const bool hasMoves = !facts.moves.empty();
        const float time = hasMoves ? ImGui::GetFrameHeightWithSpacing() : 0.0f;
        const float strip = hasMoves ? (isModel ? 0.0f : 58.0f) + ImGui::GetTextLineHeight() * 2.0f + 28.0f + time : 0.0f;
        const ImVec2 room = { std::max(40.0f, size.x), std::max(40.0f, size.y - strip) };
        const ImVec2 from = ImGui::GetCursorScreenPos();
        ImGui::SetNextItemAllowOverlap();
        ImGui::InvisibleButton("##preview", room);
        const bool isTurned = ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left, 0.0f);
        const bool isPressed = ImGui::IsItemDeactivated() && ImGui::GetIO().MouseDragMaxDistanceSqr[0] < NEAR * NEAR;
        if (isModel)
        {
            if (isPressed)
            {
                press(from);
            }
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
            drawTime(facts);
        }
        if (hasMoves)
        {
            if (ImGui::BeginChild("##moves", { size.x, strip - time - ImGui::GetStyle().ItemSpacing.y }, 0, ImGuiWindowFlags_HorizontalScrollbar))
            {
                drawMoves(facts);
            }
            ImGui::EndChild();
        }
        CORE_ASSERT(room.x > 0.0f && room.y > 0.0f);
    }
}
