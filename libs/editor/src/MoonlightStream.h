#pragma once

#include <string>

#include <core/Data.h>
#include <engine/Texture.h>
#include <moonlight/Host.h>

#include "MoonlightInput.h"
#include "MoonlightSound.h"
#include "VideoMaker.h"

namespace editor
{
    class Editor;

    // Shows the game that plays here in Moonlight and has it played from there, once someone has started it there, which starts
    // it here too. Its picture has the size that the phone asked for meanwhile.
    class MoonlightStream
    {
    public:
        // Once a frame, while the host is on
        void update(moonlight::Host& host, Editor& editor, float dt);
        // When it's over
        void letGo(Editor& editor);
        // Before the window closes, as this has things on the graphics card
        void close();
        [[nodiscard]] bool isOn() const { return mWish.number != 0; }
        // Whether pictures go there by now
        [[nodiscard]] bool isShown() const { return mWish.isReady; }
        void describe(core::Data& data) const;
        // Such as "1280x720, 60 a second, 4 ms there and back"
        std::string describePicture() const;
        MoonlightInput& getInput() { return mInput; }
        const MoonlightInput& getInput() const { return mInput; }

    private:
        void follow(const moonlight::StreamWish& wish, moonlight::Host& host, Editor& editor);
        void letHear(moonlight::Host& host, Editor& editor);
        const engine::TextureHandle& findPicture(Editor& editor);
        void write(const std::string& words);

        VideoMaker mVideo;
        MoonlightInput mInput;
        MoonlightSound mSound;
        moonlight::StreamWish mWish; // As it was seen last
        engine::Texture mWords; // In place of the game, while there's none
        std::string mWritten; // What's on that
        std::uint32_t mSent = 0;
        float mUntilNext = 0.0f; // Seconds
        float mSecond = 0.0f; // How much of this one has passed
        int mCounted = 0; // Pictures in it
        int mRate = 0; // In the last whole one
        float mPeak = 0.0f; // How loud its sound got in that
    };
}
