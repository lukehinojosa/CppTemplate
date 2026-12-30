#include "MoonlightStream.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <engine/Font.h>
#include <engine/Tools.h>

#include "GameWindow.h"
#include "editor/Editor.h"

namespace editor
{
    namespace
    {
        constexpr std::uint32_t MOST_WAITING = 4; // Pictures that are still being made, as each can take several frames
        constexpr engine::Color BEHIND_WORDS = { 24, 24, 28, 255 };
        constexpr engine::Color WORDS = { 220, 220, 225, 255 };
        constexpr const char* NO_VIDEO = "This computer can't make video of games for Moonlight. The editor's Phone window can still show them in a browser.";

        void setPictureSize(Editor& editor, int width, int height)
        {
            GameWindow* pGame = static_cast<GameWindow*>(editor.find("Game"));
            CORE_ASSERT(pGame != nullptr);
            CORE_ASSERT(width >= 0 && height >= 0);
            pGame->setAskedSize(width, height);
        }
    }

    void MoonlightStream::close()
    {
        mVideo.letGo();
        mWords = {};
        mWritten.clear();
        CORE_ASSERT(!mWords.isLoaded());
    }

    void MoonlightStream::letGo(Editor& editor)
    {
        close();
        if (isOn())
        {
            setPictureSize(editor, 0, 0);
            editor.getHandedInput().letGo(mInput);
            mInput.setHost(nullptr);
            mSound.letGo();
            editor.getPlayer().setHeardElsewhere(false);
        }
        mWish = {};
        CORE_ASSERT(!isOn());
        CORE_ASSERT(!isShown());
    }

    void MoonlightStream::follow(const moonlight::StreamWish& wish, moonlight::Host& host, Editor& editor)
    {
        CORE_ASSERT(wish.number != 0);
        CORE_ASSERT(wish.width > 0 && wish.height > 0);
        if (wish.number != mWish.number)
        {
            letGo(editor);
            mSent = 0;
            mUntilNext = 0.0f;
            mSecond = 0.0f;
            mCounted = 0;
            mRate = 0;
            mInput.setHost(&host);
            editor.getHandedInput().use(mInput);
            if (!editor.getPlayer().isPlaying())
            {
                editor.use("play start");
            }
        }
        else if (wish.wholesWanted != mWish.wholesWanted)
        {
            mVideo.askForWhole();
        }
        mWish = wish;
        setPictureSize(editor, wish.width / 2 * 2, wish.height / 2 * 2); // Video only has even ones
    }

    void MoonlightStream::update(moonlight::Host& host, Editor& editor, float dt)
    {
        const VideoMaker::Way way = mVideo.findWay(VideoMaker::Way::NONE);
        host.setTrouble(way == VideoMaker::Way::NONE ? NO_VIDEO : "");
        const std::optional<moonlight::StreamWish> wish = host.getStream();
        if (!wish.has_value() || way == VideoMaker::Way::NONE)
        {
            if (isOn())
            {
                host.endStream();
                letGo(editor);
            }
            return;
        }
        follow(*wish, host, editor);
        const Player& player = editor.getPlayer();
        mInput.tell(host, player.isPlaying() && !player.isRemote() ? player.getGame().getFarWishes() : engine::FarWishes());
        letHear(host, editor);
        if (!mWish.isReady)
        {
            return;
        }
        VideoMaker::Piece piece;
        for (std::uint32_t i = 0; i < MOST_WAITING && mVideo.take(piece); i++)
        {
            host.sendPicture(std::move(piece.bytes), piece.isWhole);
            piece = {};
            mSent++;
            mCounted++;
        }
        mSecond += dt;
        if (mSecond >= 1.0f)
        {
            mRate = (int)std::lround((float)mCounted / mSecond);
            mCounted = 0;
            mSecond = 0.0f;
            mPeak = mSound.takePeak();
        }
        const float each = 1.0f / (float)mWish.rate;
        mUntilNext = std::max(mUntilNext - dt, -each);
        const bool wantsMore = mVideo.countWaiting() < MOST_WAITING && mUntilNext < dt * 0.5f;
        if (wantsMore && mVideo.ask(findPicture(editor), way, 0, mWish.rate, mWish.bitsPerSecond))
        {
            mUntilNext += each;
        }
        CORE_ASSERT(isOn());
        CORE_ASSERT(mUntilNext >= -each);
    }

    void MoonlightStream::letHear(moonlight::Host& host, Editor& editor)
    {
        Player& player = editor.getPlayer();
        const bool isPlaying = player.isPlaying() && !player.isRemote();
        CORE_ASSERT(isOn());
        mSound.update(host, isPlaying ? player.getGame().getLoudness() : 0.0f);
        // As the person playing chose in Moonlight whether it's heard here too
        player.setHeardElsewhere(mWish.isReady && mSound.isOn() && !mWish.isHeardHere);
        CORE_ASSERT(mWish.number != 0);
    }

    const engine::TextureHandle& MoonlightStream::findPicture(Editor& editor)
    {
        const Player& player = editor.getPlayer();
        const bool isThere = player.isPlaying() && player.getState() != Player::State::STARTING && !player.isRemote() && player.getGame().getPicture().id != 0;
        if (isThere)
        {
            return player.getGame().getPicture();
        }
        write(!player.isPlaying() ? "Press Play in the editor." : player.isRemote() ? "This game draws on its own screen." : "Starting...");
        CORE_ASSERT(mWords.isLoaded());
        return mWords.getHandle();
    }

    void MoonlightStream::write(const std::string& words)
    {
        CORE_ASSERT(!words.empty());
        const int width = mWish.width / 2 * 2;
        const int height = mWish.height / 2 * 2;
        if (words == mWritten && mWords.getHandle().width == width && mWords.getHandle().height == height)
        {
            return;
        }
        const int size = std::max(std::min(width, height) / 16, 12);
        const engine::Font font = engine::Font::makePlain(size);
        const engine::Vector2 room = engine::measureText(font, words.c_str(), (float)size);
        engine::Image picture(width, height, BEHIND_WORDS);
        engine::drawText(picture, font, words.c_str(), { ((float)width - room.x) / 2.0f, ((float)height - room.y) / 2.0f }, (float)size, WORDS);
        const std::span<engine::Color> pixels = picture.getPixels();
        for (int y = 0; y < height / 2; y++) // From the bottom up, as pictures of games are
        {
            const auto it = pixels.begin() + (std::ptrdiff_t)y * width;
            std::swap_ranges(it, it + width, pixels.begin() + (std::ptrdiff_t)(height - 1 - y) * width);
        }
        mWords = engine::Texture(picture);
        mWritten = words;
        CORE_ASSERT(mWords.isLoaded());
    }

    std::string MoonlightStream::describePicture() const
    {
        CORE_ASSERT(isOn());
        return engine::format("%dx%d, %d a second, %d ms there and back", mWish.width, mWish.height, mRate, mWish.delay);
    }

    void MoonlightStream::describe(core::Data& data) const
    {
        data.set("shows_a_game", isShown());
        if (!isOn())
        {
            return;
        }
        data.set("from", mWish.address);
        data.set("picture", engine::format("%dx%d", mWish.width, mWish.height));
        data.set("pictures_a_second", mRate);
        data.set("pictures_wanted_a_second", mWish.rate);
        data.set("milliseconds_there_and_back", mWish.delay);
        data.set("megabits_a_second", (double)mWish.bitsPerSecond / 1000000.0);
        data.set("pictures_sent", (int)mSent);
        data.set("whole_ones_asked_for", (int)mWish.wholesWanted);
        data.set("inputs", (int)mInput.getHeard());
        data.set("has_sound", mSound.isOn());
        data.set("loudest", mPeak);
        data.set("heard_there", mInput.describeHeard());
        data.set("laid_out_for_fingers", mInput.isForFingers());
        data.set("controllers", mInput.countPads());
        CORE_ASSERT(data.has("picture"));
        CORE_ASSERT(mWish.number != 0);
    }
}
