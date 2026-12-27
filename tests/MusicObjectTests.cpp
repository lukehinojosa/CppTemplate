#include <doctest/doctest.h>

#include <chrono>
#include <filesystem>
#include <string>
#include <thread>
#include <vector>

#include <core/Assert.h>
#include <engine/Audio.h>
#include <engine/Storage.h>
#include <music/Song.h>
#include <objects/Events.h>
#include <objects/Music.h>
#include <objects/World.h>

using objects::Music;

namespace
{
    constexpr const char* TUNE = "assets/music_test.song";

    struct Cleaner
    {
        Cleaner() = default;
        ~Cleaner()
        {
            std::error_code error;
            std::filesystem::remove(TUNE, error);
        }
        Cleaner(const Cleaner&) = delete;
        Cleaner& operator=(const Cleaner&) = delete;
    };

    class Ear : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "TestMusicEar";

        int beats = 0;
        int bars = 0;
        std::vector<std::string> parts;

        void connect(objects::Events& events) override
        {
            events.on<objects::Beat>([this](const objects::Beat& beat)
            {
                beats++;
                bars += beat.isFirst ? 1 : 0;
            });
            events.on<objects::PartBegan>([this](const objects::PartBegan& began) { parts.push_back(began.part); });
        }
    };

    // As fast as they go, with a bar of each part
    music::Song makeSong()
    {
        music::Song song;
        song.tempo = music::Song::FASTEST;
        song.instruments.push_back({ .name = "Drums", .sound = "drums" });
        song.patterns.push_back({ .name = "Beat", .bars = 1, .notes = { { .start = 0, .key = 36 }, { .start = 960, .key = 38 } } });
        song.blocks.push_back({ .pattern = 0, .bar = 0, .bars = 2, .row = 0 });
        song.parts = { { .name = "Calm", .bar = 0, .bars = 1 }, { .name = "Fight", .bar = 1, .bars = 1 } };
        return song;
    }
}

TEST_CASE("Music offers the parts of its song, and only what a song can do")
{
    core::resetFailedAsserts();
    const Cleaner cleaner;
    REQUIRE(engine::writeText(TUNE, makeSong().write().write()));
    CHECK(engine::listSongParts(TUNE) == std::vector<std::string>{ "Calm", "Fight" });
    CHECK(engine::listSongParts("assets/tune.wav").empty());
    Music music;
    music.file = TUNE;
    objects::Properties song;
    music.visit(song);
    REQUIRE(song.find("part") != nullptr);
    CHECK(song.find("part")->hints.isUsed);
    CHECK(song.find("part")->hints.suggest() == std::vector<std::string>{ "Calm", "Fight" });
    music.file = "assets/tune.wav";
    objects::Properties plain;
    music.visit(plain);
    CHECK_FALSE(plain.find("part")->hints.isUsed);
    CHECK_FALSE(plain.find("intensity")->hints.isUsed);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("Music follows the game, and tells of its beats and parts")
{
    core::resetFailedAsserts();
    const Cleaner cleaner;
    REQUIRE(engine::writeText(TUNE, makeSong().write().write()));
    engine::AudioManager audio;
    if (!audio.init())
    {
        MESSAGE("There's nothing to play sound on here, so this isn't tried");
        return;
    }
    objects::World world;
    world.setServices({ .pAudio = &audio });
    Music& music = world.add("Music").add<Music>();
    music.file = TUNE;
    music.volume = 0.0f; // Nobody has to hear it
    const Ear& ear = world.add("Ear").add<Ear>();
    const auto run = [&world, &audio](const auto& isDone)
    {
        for (int i = 0; i < 400 && !isDone(); i++)
        {
            world.update(0.01f, 1.0f);
            audio.update(0.01f);
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        return isDone();
    };
    world.start();
    REQUIRE(run([&ear]() { return ear.beats >= 6; }));
    CHECK(music.isPlaying());
    CHECK(ear.bars >= 1);
    CHECK(ear.bars < ear.beats);
    CHECK(ear.parts == std::vector<std::string>{ "Calm" }); // Which goes round until it's told
    music.when = music::When::BEAT;
    music.go("Fight");
    REQUIRE(run([&ear]() { return ear.parts.size() == 2; }));
    CHECK(ear.parts.back() == "Fight");
    music.stop();
    CHECK_FALSE(music.isPlaying());
    CHECK(core::getNumFailedAsserts() == 0);
}
