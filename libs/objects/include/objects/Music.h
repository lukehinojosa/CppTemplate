#pragma once

#include <cstdint>
#include <string>

#include <engine/Playback.h>
#include <music/Player.h>

#include "Component.h"

namespace objects
{
    // By a Music, on each beat of a song from the Music Maker
    struct Beat
    {
        static constexpr const char* TYPE = "Beat";

        bool isFirst = false; // Of its bar

        void visit(Properties& values) { values("isFirst", isFirst); }
    };

    // By a Music when its song goes into another part
    struct PartBegan
    {
        static constexpr const char* TYPE = "PartBegan";

        std::string part;

        void visit(Properties& values) { values("part", part); }
    };

    // The music that's heard while its scene is there. There's only one at a time, so the last to start is heard. In the Global
    // Scene it plays on from scene to scene.
    class Music : public Component
    {
    public:
        static constexpr const char* TYPE = "Music";

        std::string file; // Such as "assets/music/cave.song", or the name of a track in the game's settings
        float volume = 1.0f; // Can be changed while it plays
        float intensity = 0.0f; // Which instruments of a song are heard, from calm at 0 to exciting at 1
        std::string part; // Of a song to be in, such as "Fight", or empty for wherever it goes by itself
        music::When when = music::When::BAR; // How soon it goes there
        bool playsAtStart = true;
        bool loops = true;

        void play();
        void stop();
        // To a part of the song. Nothing happens when it has none by that name.
        void go(const std::string& name);
        // Whether it's this one that's heard
        [[nodiscard]] bool isPlaying() const;

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onPrepare(engine::Loader& loader) override;
        void onChanged() override;
        void onStart() override;
        void onStop() override { stop(); }
        void onUpdate(float dt) override;

    private:
        [[nodiscard]] bool isSetting() const; // Whether the game's settings know it, and go for it then
        void setVolume() const;

        std::string mHeard; // The file it plays
        std::string mAsked; // The part it was last told to go to
        std::string mPart; // The one it was in
        std::uint32_t mBeats = 0;
    };
}
