#include "engine/SpriteSheet.h"

#include <algorithm>
#include <cmath>

#include "AsepriteFile.h"
#include "core/Assert.h"
#include "engine/Draw2D.h"
#include "engine/FileChoices.h"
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

    bool SpriteSheet::read(const std::string& path)
    {
        *this = SpriteSheet();
        CORE_ASSERT(!path.empty());
        const bool isRead = AsepriteFile::isOne(path) ? readDrawing(path) : path.ends_with(".json") ? readExport(path) : readCut(path);
        mPath = path;
        CORE_ASSERT(!isRead || !mFrames.empty());
        return isRead;
    }

    bool SpriteSheet::readDrawing(const std::string& path)
    {
        core::Result<AsepriteFile> read = AsepriteFile::read(path);
        mFiles.add(path);
        if (!read.isOk() || !CORE_ASSERT(!read.getValue().frames.empty()))
        {
            logWarning("SPRITES: can't read %s: %s", path.c_str(), read.getError().c_str());
            return false;
        }
        const AsepriteFile file = read.takeValue();
        const Image& first = file.frames.front().picture;
        const int width = first.getWidth() + 1; // With a gap between them, so that none shows beside another
        const int height = first.getHeight() + 1;
        const int count = (int)file.frames.size();
        const int across = std::clamp((int)std::ceil(std::sqrt((double)count * height / width)), 1, count);
        mPicture = Image(across * width, (count + across - 1) / across * height, BLANK);
        mSize = { (float)first.getWidth(), (float)first.getHeight() };
        for (int i = 0; i < count; i++)
        {
            const AsepriteFile::Frame& frame = file.frames[(std::size_t)i];
            const int x = i % across * width;
            const int y = i / across * height;
            mPicture.paste(frame.picture, x, y);
            mFrames.push_back({ { (float)x, (float)y, mSize.x, mSize.y }, {}, frame.seconds });
        }
        for (const AsepriteFile::Tag& tag : file.tags)
        {
            mMotions.push_back({ tag.name, listFrames(tag.from, tag.to, tag.direction) });
        }
        addAll();
        mSmoothing = FileChoices::read(path).getSmoothing(Smoothing::NONE);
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
        addAll();
        mSmoothing = choices.getSmoothing(Smoothing::NONE);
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
            mTexture.setSmoothing(mSmoothing);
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
        if (!edited.load(std::string(mPath)))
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
        mSeconds += (float)dt * mSpeed;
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
        }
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
