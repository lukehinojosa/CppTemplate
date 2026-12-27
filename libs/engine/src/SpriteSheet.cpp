#include "engine/SpriteSheet.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <span>
#include <utility>

#include "EffectPictures.h"
#include "ModelMoves.h"
#include "core/Assert.h"
#include "core/Snapshot.h"
#include "engine/Draw2D.h"
#include "engine/FileChoices.h"
#include "engine/LayeredPicture.h"
#include "engine/Storage.h"
#include "engine/Tools.h"

namespace engine
{
    namespace
    {
        Rectangle readArea(const core::Data& area)
        {
            return { (float)area.get("x").getNumber(), (float)area.get("y").getNumber(), (float)area.get("w").getNumber(), (float)area.get("h").getNumber() };
        }

        // The order a tag's frames are shown in
        std::vector<int> listFrames(int from, int to, const std::string& direction)
        {
            std::vector<int> frames;
            CORE_ASSERT(from >= 0 && to >= from);
            const bool isBackwards = direction == "reverse" || direction == "pingpong_reverse";
            for (int i = from; i <= to; i++)
            {
                frames.push_back(isBackwards ? from + to - i : i);
            }
            if (direction.starts_with("pingpong"))
            {
                // Back again, without showing either end twice
                for (std::size_t i = frames.size() - 1; i > 1; i--)
                {
                    frames.push_back(frames[i - 1]);
                }
            }
            CORE_ASSERT(!frames.empty());
            return frames;
        }

        // Has what can't be seen take the colour of what's beside it, as that shows round the edges of a smooth picture
        void spreadColors(Image& picture)
        {
            constexpr int REACH = 4; // Pixels
            const int width = picture.getWidth();
            const int height = picture.getHeight();
            const std::span<Color> pixels = picture.getPixels();
            std::vector<bool> isKnown(pixels.size());
            std::transform(pixels.begin(), pixels.end(), isKnown.begin(), [](const Color& pixel) { return pixel.a > 0; });
            CORE_ASSERT(width > 0 && height > 0);
            for (int pass = 0; pass < REACH; pass++)
            {
                std::vector<std::pair<std::size_t, Color>> found;
                for (std::size_t i = 0; i < pixels.size(); i++)
                {
                    if (isKnown[i])
                    {
                        continue;
                    }
                    const int x = (int)(i % (std::size_t)width);
                    const int y = (int)(i / (std::size_t)width);
                    std::array<int, 4> total{};
                    for (const std::pair<int, int>& side : { std::pair(-1, 0), std::pair(1, 0), std::pair(0, -1), std::pair(0, 1) })
                    {
                        const int nearX = x + side.first;
                        const int nearY = y + side.second;
                        const std::size_t near = (std::size_t)nearY * (std::size_t)width + (std::size_t)nearX;
                        if (nearX >= 0 && nearX < width && nearY >= 0 && nearY < height && isKnown[near])
                        {
                            total = { total[0] + pixels[near].r, total[1] + pixels[near].g, total[2] + pixels[near].b, total[3] + 1 };
                        }
                    }
                    if (total[3] > 0)
                    {
                        found.push_back({ i, { (unsigned char)(total[0] / total[3]), (unsigned char)(total[1] / total[3]), (unsigned char)(total[2] / total[3]), 0 } });
                    }
                }
                for (const std::pair<std::size_t, Color>& each : found)
                {
                    pixels[each.first] = each.second;
                    isKnown[each.first] = true;
                }
            }
            CORE_ASSERT(isKnown.size() == pixels.size());
        }
    }

    bool SpriteSheet::load(const std::string& path)
    {
        return read(path) && finish();
    }

    bool SpriteSheet::load(const std::string& picture, int frameWidth, int frameHeight)
    {
        *this = SpriteSheet();
        mPicture = Image(picture);
        if (mPicture.isEmpty() || !CORE_ASSERT(frameWidth > 0 && frameHeight > 0))
        {
            logWarning("SPRITES: can't read %s", picture.c_str());
            return false;
        }
        cut(frameWidth, frameHeight);
        CORE_ASSERT(!mFrames.empty());
        if (!finish())
        {
            return false;
        }
        mTexture.reloadWhenEdited(picture);
        return true;
    }

    void SpriteSheet::cut(int frameWidth, int frameHeight)
    {
        CORE_ASSERT(frameWidth > 0 && frameHeight > 0);
        mSize = { (float)frameWidth, (float)frameHeight };
        for (int y = 0; y + frameHeight <= mPicture.getHeight(); y += frameHeight)
        {
            for (int x = 0; x + frameWidth <= mPicture.getWidth(); x += frameWidth)
            {
                mFrames.push_back({ { (float)x, (float)y, mSize.x, mSize.y }, {}, 0.1f });
            }
        }
        CORE_ASSERT(frameWidth > mPicture.getWidth() || frameHeight > mPicture.getHeight() || !mFrames.empty());
    }

    void SpriteSheet::addAll()
    {
        if (mMotions.empty() && !mFrames.empty())
        {
            mMotions.push_back({ "all", listFrames(0, getFrameCount() - 1, "forward") });
        }
        CORE_ASSERT(mFrames.empty() || !mMotions.empty());
    }

    void SpriteSheet::addRows()
    {
        CORE_ASSERT(mMotions.empty());
        std::size_t from = 0;
        while (from < mFrames.size()) // Bounded: each goes past at least one frame
        {
            std::size_t to = from + 1;
            while (to < mFrames.size() && mFrames[to].part.y == mFrames[from].part.y) // Bounded: by the number of frames
            {
                to++;
            }
            std::size_t last = to;
            while (last > from && mFrames[last - 1].seen.width <= 0.0f) // Bounded: by the length of the row
            {
                last--; // As rows often end before the picture does
            }
            if (last > from)
            {
                mMotions.push_back({ "row " + std::to_string(mMotions.size() + 1), listFrames((int)from, (int)last - 1, "forward") });
            }
            from = to;
        }
        CORE_ASSERT(mMotions.size() <= mFrames.size());
    }

    void SpriteSheet::noteSolid()
    {
        constexpr unsigned char LEAST = 16;
        const int width = mPicture.getWidth();
        mPictureSize = { (float)width, (float)mPicture.getHeight() };
        mSolid.assign((std::size_t)width * (std::size_t)mPicture.getHeight(), false);
        const std::span<const Color> pixels = std::as_const(mPicture).getPixels();
        std::transform(pixels.begin(), pixels.end(), mSolid.begin(), [](const Color& pixel) { return pixel.a >= LEAST; });
        for (Frame& frame : mFrames)
        {
            Vector2 low = mSize;
            Vector2 high{};
            for (int y = (int)frame.part.y; y < std::min((int)(frame.part.y + frame.part.height), mPicture.getHeight()); y++)
            {
                for (int x = (int)frame.part.x; x < std::min((int)(frame.part.x + frame.part.width), width); x++)
                {
                    if (mSolid[(std::size_t)y * (std::size_t)width + (std::size_t)x])
                    {
                        const Vector2 at = { (float)x - frame.part.x + frame.offset.x, (float)y - frame.part.y + frame.offset.y };
                        low = { std::min(low.x, at.x), std::min(low.y, at.y) };
                        high = { std::max(high.x, at.x + 1.0f), std::max(high.y, at.y + 1.0f) };
                    }
                }
            }
            frame.seen = high.x > low.x ? Rectangle{ low.x, low.y, high.x - low.x, high.y - low.y } : Rectangle{};
            CORE_ASSERT(frame.seen.width >= 0.0f);
        }
        CORE_ASSERT(mSolid.size() == pixels.size());
    }

    void SpriteSheet::choose(const FileChoices& choices)
    {
        mSmoothing = choices.getSmoothing(mUsual);
        mPixelsPerMetre = choices.pixelsPerMetre > 0.0f ? choices.pixelsPerMetre : guessPixelsPerMetre(isCrisp());
        for (Motion& motion : mMotions)
        {
            motion.from = motion.name;
            motion.goesRound = !motion.isOnce && seemsToGoRound(motion.name);
            const MoveChoices* pChosen = choices.findMove(motion.name);
            if (pChosen != nullptr)
            {
                motion.name = pChosen->name.empty() ? motion.name : pChosen->name;
                motion.goesRound = pChosen->goesRound.value_or(motion.goesRound);
                motion.speed = pChosen->speed;
                motion.marks = pChosen->marks.value_or(std::vector<AnimationEvent>());
            }
            CORE_ASSERT(motion.speed > 0.0f);
        }
        if (!isCrisp() && !mPicture.isEmpty())
        {
            spreadColors(mPicture);
        }
        CORE_ASSERT(mPixelsPerMetre > 0.0f);
    }

    void SpriteSheet::multiplyBySolidity()
    {
        CORE_ASSERT(!mPicture.isEmpty() && !mIsMultiplied);
        engine::multiplyBySolidity(mPicture);
        mIsMultiplied = true;
    }

    bool SpriteSheet::read(const std::string& path, Smoothing usual)
    {
        *this = SpriteSheet();
        mUsual = usual;
        CORE_ASSERT(!path.empty());
        const bool isRead = LayeredPicture::isOne(path) ? readDrawing(path) : path.ends_with(".json") ? readExport(path) : readCut(path);
        mPath = path;
        CORE_ASSERT(!isRead || !mFrames.empty());
        if (isRead)
        {
            const FileChoices choices = FileChoices::read(path);
            noteSolid();
            choices.isByRow ? addRows() : (void)0;
            addAll();
            choose(choices);
        }
        return isRead;
    }

    bool SpriteSheet::readDrawing(const std::string& path)
    {
        const core::Result<LayeredPicture> read = LayeredPicture::read(path);
        mFiles.add(path);
        if (!read.isOk() || !CORE_ASSERT(!read.getValue().frames.empty()))
        {
            logWarning("SPRITES: can't read %s: %s", path.c_str(), read.getError().c_str());
            return false;
        }
        const LayeredPicture& file = read.getValue();
        const int width = file.width + 1; // With a gap between them, so that none shows beside another
        const int height = file.height + 1;
        const int count = (int)file.frames.size();
        const int across = std::clamp((int)std::ceil(std::sqrt((double)count * height / width)), 1, count);
        mPicture = Image(across * width, (count + across - 1) / across * height, BLANK);
        mSize = { (float)file.width, (float)file.height };
        for (int i = 0; i < count; i++)
        {
            const int x = i % across * width;
            const int y = i / across * height;
            mPicture.paste(file.mix((std::size_t)i), x, y);
            mFrames.push_back({ { (float)x, (float)y, mSize.x, mSize.y }, {}, (float)file.frames[(std::size_t)i].milliseconds / 1000.0f });
        }
        constexpr std::array<const char*, 4> DIRECTIONS = { "forward", "reverse", "pingpong", "pingpong_reverse" }; // As its .json files have them
        for (const LayeredPicture::Tag& tag : file.tags)
        {
            mMotions.push_back({ .name = tag.name, .frames = listFrames(tag.from, tag.to, DIRECTIONS[(std::size_t)tag.direction]), .isOnce = tag.repeats == 1 });
        }
        CORE_ASSERT(getFrameCount() == count);
        return true;
    }

    bool SpriteSheet::readCut(const std::string& path)
    {
        const FileChoices choices = FileChoices::read(path);
        mPicture = Image(path);
        mFiles.add(path);
        if (mPicture.isEmpty())
        {
            logWarning("SPRITES: can't read %s", path.c_str());
            return false;
        }
        const bool isCut = choices.isCut() && choices.frameWidth <= mPicture.getWidth() && choices.frameHeight <= mPicture.getHeight();
        cut(isCut ? choices.frameWidth : mPicture.getWidth(), isCut ? choices.frameHeight : mPicture.getHeight());
        for (Frame& frame : mFrames)
        {
            frame.seconds = 1.0f / choices.framesPerSecond;
        }
        CORE_ASSERT(!mFrames.empty());
        return true;
    }

    bool SpriteSheet::readExport(const std::string& path)
    {
        const core::Result<core::Data> file = readData(path);
        if (!file)
        {
            logWarning("SPRITES: can't read %s: %s", path.c_str(), file.getError().c_str());
            return false;
        }
        const core::Data& frames = file.getValue().get("frames"); // A list or a group, either of which Aseprite writes
        for (std::size_t i = 0; i < frames.getCount(); i++)
        {
            const core::Data& frame = frames.at(i);
            const Rectangle inside = readArea(frame.get("spriteSourceSize"));
            const Rectangle whole = readArea(frame.get("sourceSize"));
            const Rectangle part = readArea(frame.get("frame"));
            mSize = whole.width > 0.0f ? Vector2{ whole.width, whole.height } : Vector2{ part.width, part.height };
            mFrames.push_back({ part, { inside.x, inside.y }, (float)frame.get("duration").getNumber(100.0) / 1000.0f });
        }
        const core::Data& about = file.getValue().get("meta");
        const core::Data& tags = about.get("frameTags");
        for (std::size_t i = 0; i < tags.getCount(); i++)
        {
            const int from = (int)tags.at(i).get("from").getWhole();
            const int to = (int)tags.at(i).get("to").getWhole();
            if (CORE_ASSERT(from >= 0 && to >= from && to < getFrameCount()))
            {
                mMotions.push_back({ tags.at(i).get("name").getText(), listFrames(from, to, tags.at(i).get("direction").getText()) });
            }
        }
        const std::string picture = findBeside(path, about.get("image").getText());
        mPicture = Image(picture);
        mFiles.add(path);
        mFiles.add(picture);
        CORE_ASSERT(mMotions.size() <= tags.getCount());
        return !mPicture.isEmpty() && !mFrames.empty();
    }

    bool SpriteSheet::finish()
    {
        if (!mPicture.isEmpty())
        {
            mTexture = Texture(mPicture);
            mTexture.setSmoothing(isCrisp() ? Smoothing::NONE : Smoothing::MIPMAPS);
            mTexture.setRepeating(false);
            mPicture = Image();
        }
        return true;
    }

    bool SpriteSheet::reloadIfEdited()
    {
        if (!mFiles.haveChanged())
        {
            return false;
        }
        CORE_ASSERT(!mPath.empty());
        SpriteSheet edited;
        if (!edited.read(std::string(mPath), mUsual))
        {
            return false;
        }
        mIsMultiplied ? edited.multiplyBySolidity() : void();
        if (!edited.finish())
        {
            return false;
        }
        *this = std::move(edited);
        CORE_ASSERT(!mFrames.empty());
        return true;
    }

    void SpriteSheet::addMotion(const std::string& name, int first, int count, float framesPerSecond)
    {
        if (!CORE_ASSERT(first >= 0 && count > 0 && first + count <= getFrameCount()) || !CORE_ASSERT(framesPerSecond > 0.0f))
        {
            return;
        }
        mMotions.push_back({ name, listFrames(first, first + count - 1, "forward") });
        for (int i = first; i < first + count; i++)
        {
            mFrames[(std::size_t)i].seconds = 1.0f / framesPerSecond;
        }
    }

    int SpriteSheet::findMotion(std::string_view name) const
    {
        const auto it = std::find_if(mMotions.begin(), mMotions.end(), [name](const Motion& motion) { return motion.name == name; });
        return it == mMotions.end() ? -1 : (int)(it - mMotions.begin());
    }

    float SpriteSheet::getSeconds(int motion) const
    {
        const Motion& asked = getMotion(motion);
        float seconds = 0.0f;
        std::for_each(asked.frames.begin(), asked.frames.end(), [this, &seconds](int frame) { seconds += getFrame(frame).seconds; });
        CORE_ASSERT(asked.speed > 0.0f);
        return seconds / asked.speed;
    }

    std::size_t SpriteSheet::findStep(int motion, float seconds) const
    {
        const Motion& asked = getMotion(motion);
        const float whole = getSeconds(motion);
        CORE_ASSERT(std::isfinite(seconds));
        const float inside = whole > 0.0f && seconds >= whole ? std::fmod(seconds, whole) : seconds;
        float left = std::max(inside, 0.0f) * asked.speed;
        for (std::size_t i = 0; i < asked.frames.size(); i++)
        {
            left -= getFrame(asked.frames[i]).seconds;
            if (left < 0.0f)
            {
                return i;
            }
        }
        CORE_ASSERT(!asked.frames.empty());
        return asked.frames.size() - 1;
    }

    bool SpriteSheet::isSolidAt(int frame, Vector2 pixel) const
    {
        const Frame& asked = getFrame(frame);
        const Vector2 at = pixel - asked.offset;
        CORE_ASSERT(std::isfinite(at.x) && std::isfinite(at.y));
        if (at.x < 0.0f || at.y < 0.0f || at.x >= asked.part.width || at.y >= asked.part.height)
        {
            return false;
        }
        const std::size_t place = (std::size_t)(asked.part.y + std::floor(at.y)) * (std::size_t)mPictureSize.x + (std::size_t)(asked.part.x + std::floor(at.x));
        return place < mSolid.size() && mSolid[place];
    }

    const Mesh& SpriteSheet::getMesh(int frame) const
    {
        CORE_ASSERT(mTexture.isLoaded());
        CORE_ASSERT(frame >= 0 && frame < getFrameCount());
        mMeshes.resize(mFrames.size());
        Mesh& mesh = mMeshes[(std::size_t)frame];
        if (!mesh.isLoaded())
        {
            const Rectangle& part = getFrame(frame).part;
            const Vector2& offset = getFrame(frame).offset;
            const float top = mSize.y - offset.y;
            MeshData data;
            data.positions = { { offset.x, top - part.height, 0.0f }, { offset.x + part.width, top - part.height, 0.0f }, { offset.x + part.width, top, 0.0f }, { offset.x, top, 0.0f } };
            data.normals = std::vector<Vector3>(4, { 0.0f, 0.0f, 1.0f });
            const Vector2 low = { part.x / mPictureSize.x, part.y / mPictureSize.y };
            const Vector2 high = { (part.x + part.width) / mPictureSize.x, (part.y + part.height) / mPictureSize.y };
            data.texturePlaces = { { low.x, high.y }, high, { high.x, low.y }, low };
            data.indices = { 0, 1, 2, 0, 2, 3 };
            mesh = Mesh(data);
        }
        return mesh;
    }

    void SpritePlayer::play(const std::string& name, Playback playback)
    {
        if (!CORE_ASSERT(mpSheet != nullptr) || (name == mName && !mIsFinished))
        {
            return;
        }
        mName = name;
        mMotion = mpSheet->findMotion(name);
        mPlayback = playback;
        mStep = 0;
        mSeconds = 0.0f;
        mIsFinished = false;
        mIsFresh = true;
        if (mMotion < 0)
        {
            logWarning("SPRITES: there's no animation called %s", name.c_str());
        }
        CORE_ASSERT(mMotion < mpSheet->getMotionCount());
    }

    void SpritePlayer::update(double dt)
    {
        const bool wasFresh = mIsFresh;
        mEvents.clear();
        mHasMoved = mIsFresh;
        mIsFresh = false;
        if (!CORE_ASSERT(std::isfinite(dt) && dt >= 0.0) || mMotion < 0 || mIsFinished)
        {
            return;
        }
        if (!isStepThere()) // The sheet was edited, and has fewer now
        {
            mMotion = mpSheet->findMotion(mName);
            mStep = 0;
            return;
        }
        const SpriteSheet::Motion& motion = mpSheet->getMotion(mMotion);
        if (wasFresh)
        {
            noteMarks(motion);
        }
        mSeconds += (float)dt * mSpeed * motion.speed;
        CORE_ASSERT(mSpeed >= 0.0f);
        const std::size_t most = motion.frames.size();
        for (std::size_t i = 0; i < most && mSeconds >= mpSheet->getFrame(motion.frames[mStep]).seconds; i++)
        {
            mSeconds -= mpSheet->getFrame(motion.frames[mStep]).seconds;
            if (mStep + 1 == most && mPlayback == Playback::ONCE)
            {
                mIsFinished = true;
                return;
            }
            mStep = (mStep + 1) % most;
            mHasMoved = true;
            noteMarks(motion);
        }
    }

    // Those in the frame that's now shown
    void SpritePlayer::noteMarks(const SpriteSheet::Motion& motion)
    {
        float from = 0.0f;
        CORE_ASSERT(mStep < motion.frames.size());
        for (std::size_t i = 0; i < mStep; i++)
        {
            from += mpSheet->getFrame(motion.frames[i]).seconds;
        }
        const float to = from + mpSheet->getFrame(motion.frames[mStep]).seconds;
        const bool isLast = mStep + 1 == motion.frames.size();
        CORE_ASSERT(to >= from);
        for (const AnimationEvent& mark : motion.marks)
        {
            if (mark.seconds >= from && (mark.seconds < to || isLast))
            {
                mEvents.push_back(mark.name);
            }
        }
    }

    void SpritePlayer::setTime(float seconds)
    {
        CORE_ASSERT(std::isfinite(seconds));
        mStep = mMotion >= 0 ? mpSheet->findStep(mMotion, seconds) : 0;
        mSeconds = 0.0f;
        mIsFinished = false;
        CORE_ASSERT(mMotion < 0 || isStepThere());
    }

    void SpritePlayer::keep(core::Snapshot& snapshot)
    {
        snapshot(mName, mMotion, mStep, mSeconds, mSpeed, mPlayback, mIsFinished, mHasMoved, mIsFresh);
        mMotion = mpSheet != nullptr ? mMotion : -1;
        CORE_ASSERT(std::isfinite(mSeconds));
    }

    int SpritePlayer::getFrame() const
    {
        const bool isThere = mpSheet != nullptr && mMotion >= 0 && isStepThere();
        CORE_ASSERT(mMotion < 0 || mpSheet != nullptr);
        return isThere ? mpSheet->getMotion(mMotion).frames[mStep] : -1;
    }

    bool SpritePlayer::isStepThere() const
    {
        CORE_ASSERT(mpSheet != nullptr);
        CORE_ASSERT(mMotion >= 0);
        return mMotion < mpSheet->getMotionCount() && mStep < mpSheet->getMotion(mMotion).frames.size();
    }

    void SpritePlayer::draw(Vector2 position, const SpriteLook& look) const
    {
        if (mpSheet == nullptr || mMotion < 0 || !isStepThere() || !mpSheet->getTexture().isLoaded())
        {
            return;
        }
        const SpriteSheet::Frame& frame = mpSheet->getFrame(mpSheet->getMotion(mMotion).frames[mStep]);
        const Vector2 size = mpSheet->getSize();
        CORE_ASSERT(look.scale > 0.0f);
        CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
        Rectangle part = frame.part;
        const float left = look.isFlipped ? size.x - frame.offset.x - part.width : frame.offset.x;
        const Vector2 origin = { (size.x * look.origin.x - left) * look.scale, (size.y * look.origin.y - frame.offset.y) * look.scale };
        const Rectangle area = { position.x, position.y, part.width * look.scale, part.height * look.scale };
        part.width = look.isFlipped ? -part.width : part.width;
        drawTexture(mpSheet->getTexture().getHandle(), part, area, origin, look.angle, look.tint);
    }
}
