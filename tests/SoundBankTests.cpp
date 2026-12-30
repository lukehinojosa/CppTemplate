#include <doctest/doctest.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <span>
#include <string>
#include <system_error>
#include <thread>
#include <vector>

#include <raylib.h>

#include <core/Assert.h>
#include <core/Config.h>
#include <engine/Audio.h>
#include <engine/Loader.h>
#include <engine/SoundBank.h>
#include <engine/SoundTap.h>
#include <engine/Storage.h>
#include <objects/Music.h>
#include <objects/Sound.h>
#include <objects/World.h>

using engine::SoundBank;

namespace
{
    engine::SoundData makeQuiet(float seconds)
    {
        return engine::makeSound(std::vector<float>((std::size_t)(seconds * 48000.0f), 0.0f), 48000, 1);
    }

    // True once it is, while time goes by
    template <typename IsDone>
    bool waitUntil(engine::AudioManager& audio, SoundBank& bank, float seconds, IsDone isDone)
    {
        for (int i = 0; i < (int)(seconds * 100.0f) && !isDone(); i++)
        {
            bank.update(0.01f);
            audio.update(0.01f);
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        return isDone();
    }

    // A folder with sounds, songs and their settings for as long as it's needed
    class Folder
    {
    public:
        static constexpr const char* PATH = "sound_bank_test";

        Folder()
        {
            std::filesystem::create_directories(std::string(PATH) + "/sounds");
            std::filesystem::create_directories(std::string(PATH) + "/music");
        }
        ~Folder()
        {
            std::error_code error;
            std::filesystem::remove_all(PATH, error);
        }
        Folder(const Folder&) = delete;
        Folder& operator=(const Folder&) = delete;

        [[nodiscard]] static bool addWave(const std::string& name, float seconds)
        {
            std::vector<short> samples((std::size_t)(seconds * 48000.0f), 0);
            const Wave wave = { (unsigned int)samples.size(), 48000, 16, 1, samples.data() };
            return ExportWave(wave, (std::string(PATH) + "/" + name + ".wav").c_str());
        }

        [[nodiscard]] static bool read(core::Config& config, const std::string& settings)
        {
            const std::string file = std::string(PATH) + "/settings.yaml";
            return engine::writeText(file, settings) && config.load(file);
        }
    };
}

TEST_CASE("Sounds are found with their settings, and only heard from near enough")
{
    engine::AudioManager audio;
    SoundBank bank(audio);
    bank.setSound("fire", { .silentPast = 20.0f, .takes = 3 });
    REQUIRE(bank.find("fire") != nullptr);
    CHECK(bank.find("fire")->takes == 3);
    CHECK(bank.find("rain") == nullptr);
    CHECK(bank.isInEarshot("fire", { 19.0f, 0.0f, 0.0f }));
    CHECK_FALSE(bank.isInEarshot("fire", { 21.0f, 0.0f, 0.0f }));
    CHECK_FALSE(bank.isInEarshot("rain", {}));
    CHECK_FALSE(bank.isReady("fire"));
    CHECK(bank.playAt("fire", {}).id == 0); // There's nothing to play it on
    bank.playMusic("theme");
    bank.update(0.1f);
    CHECK(bank.getTrack() == "theme");
    bank.stopMusic(0.0f);
    CHECK(bank.getTrack().empty());
}

TEST_CASE("A settings file says how each sound and song is played")
{
    constexpr const char* SETTINGS = "assets/sound_bank_test.yaml";
    REQUIRE(engine::writeText(SETTINGS, "sounds:\n  step: { takes: 4, pitch: 0.5, chance: 0.25, wide: true }\n  hop: { same_as: step }\n"));
    core::Config config;
    const bool isLoaded = config.load(SETTINGS);
    std::error_code error;
    std::filesystem::remove(SETTINGS, error);
    REQUIRE(isLoaded);
    engine::AudioManager audio;
    SoundBank bank(audio);
    bank.readSettings(config);
    REQUIRE(bank.find("step") != nullptr);
    REQUIRE(bank.find("hop") != nullptr);
    CHECK(bank.find("step")->takes == 4);
    CHECK(bank.find("step")->pitch == doctest::Approx(0.5f));
    CHECK(bank.find("step")->chance == doctest::Approx(0.25f));
    CHECK(bank.find("step")->isWide);
    CHECK(bank.find("hop")->sameAs == "step");
    CHECK(bank.find("hop")->takes == 1);
}

TEST_CASE("A track is heard from its very beginning")
{
    engine::AudioManager audio;
    if (!audio.init())
    {
        MESSAGE("There's nothing to play sound on here, so this isn't tried");
        return;
    }
    std::atomic<bool> isHeard = false;
    engine::SoundTap tap;
    REQUIRE(tap.start([&isHeard](std::span<const float> samples)
    {
        for (const float sample : samples)
        {
            isHeard = isHeard || std::abs(sample) > 0.0003f;
        }
    }));
    std::vector<float> samples(48000, 0.0f);
    std::fill(samples.begin(), samples.begin() + 9600, 0.002f); // Too faint for anyone else to hear
    REQUIRE(audio.addMusic("song", engine::makeSound(samples, 48000, 1)));
    SoundBank bank(audio);
    bank.setMusic("song", {});
    bank.playMusic("song", { .fadeOut = 0.0f, .playback = engine::Playback::ONCE });
    CHECK(waitUntil(audio, bank, 0.6f, [&isHeard]() { return isHeard.load(); }));
    tap.stop();
}

TEST_CASE("Takes, chances and songs that rest play as they should")
{
    core::resetFailedAsserts();
    engine::AudioManager audio;
    if (!audio.init())
    {
        MESSAGE("There's nothing to play sound on here, so this isn't tried");
        return;
    }
    SoundBank bank(audio);
    bank.setSound("step", { .takes = 2 });
    CHECK_FALSE(bank.isReady("step"));
    REQUIRE(audio.addSound("step_1", makeQuiet(0.5f)));
    REQUIRE(audio.addSound("step_2", makeQuiet(0.5f)));
    CHECK(bank.isReady("step"));
    const engine::SoundHandle hum = bank.startAt("step", {});
    CHECK(audio.getField().isPlaying(hum));
    bank.setFade(hum, 0.5f);
    bank.setPitch(hum, 2.0f);
    bank.setSound("never", { .chance = 0.0f, .sameAs = "step_1" });
    CHECK(bank.playAt("never", {}).id == 0);
    bank.setSound("always", { .sameAs = "step_1" });
    CHECK(bank.playAt("always", {}).id != 0);

    REQUIRE(audio.addMusic("song", makeQuiet(0.4f)));
    bank.setMusic("song", { .rest = 0.3f });
    bank.playMusic("song", { .fadeOut = 0.0f });
    CHECK(audio.getCurrentMusic() == "song");
    REQUIRE(waitUntil(audio, bank, 4.0f, [&audio]() { return audio.getCurrentMusic().empty(); }));
    CHECK(bank.getTrack() == "song");
    CHECK(waitUntil(audio, bank, 4.0f, [&audio]() { return audio.getCurrentMusic() == "song"; }));
    bank.stopMusic(0.1f);
    CHECK(waitUntil(audio, bank, 4.0f, [&audio]() { return audio.getCurrentMusic().empty(); }));

    REQUIRE(audio.addMusic("jingle", makeQuiet(0.2f)));
    bank.setMusic("jingle", {});
    bank.playMusic("jingle", { .playback = engine::Playback::ONCE });
    CHECK(waitUntil(audio, bank, 4.0f, [&bank]() { return bank.getTrack().empty(); }));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("A sound that's the same as another uses its takes, and its files are read whatever they belong to")
{
    core::resetFailedAsserts();
    const Folder folder;
    REQUIRE((Folder::addWave("sounds/step_1", 0.2f) && Folder::addWave("sounds/step_2", 0.2f) && Folder::addWave("sounds/lone", 0.2f) && Folder::addWave("sounds/storm", 0.2f)));
    core::Config config;
    REQUIRE(Folder::read(config, "sounds:\n  hop: { same_as: step }\n  skip: { same_as: hop }\n  step: { takes: 2 }\n  roar: { same_as: lone }\n  storm: { read_later: true }\n"));
    engine::AudioManager audio;
    if (!audio.init())
    {
        MESSAGE("There's nothing to play sound on here, so this isn't tried");
        return;
    }
    SoundBank bank(audio);
    bank.load(config, Folder::PATH);
    for (const char* pName : { "step", "hop", "skip", "roar" })
    {
        CAPTURE(pName);
        CHECK(bank.isReady(pName));
        CHECK(bank.playAt(pName, {}).id != 0);
    }
    CHECK_FALSE(bank.isReady("storm"));
    CHECK_FALSE(audio.hasSound("step"));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("A sound that's read later is read once, and forgotten only when nothing else uses it")
{
    core::resetFailedAsserts();
    const Folder folder;
    REQUIRE((Folder::addWave("sounds/storm", 20.0f) && Folder::addWave("sounds/rain", 0.2f)));
    core::Config config;
    REQUIRE(Folder::read(config, "sounds:\n  storm: { read_later: true }\n  rain: {}\n  drizzle: { same_as: rain }\n"));
    engine::AudioManager audio;
    if (!audio.init())
    {
        MESSAGE("There's nothing to play sound on here, so this isn't tried");
        return;
    }
    SoundBank bank(audio);
    bank.load(config, Folder::PATH);
    const auto isStormReady = [&bank]()
    {
        const bool isReady = bank.isReady("storm");
        isReady ? void() : bank.readSound("storm"); // As a game that keeps asking would
        return isReady;
    };
    for (int i = 0; i < 20; i++)
    {
        bank.readSound("storm");
    }
    REQUIRE(waitUntil(audio, bank, 10.0f, isStormReady));
    audio.unloadSound("storm");
    CHECK_FALSE(waitUntil(audio, bank, 1.0f, [&audio]() { return audio.hasSound("storm"); })); // No other copy was on its way

    bank.readSound("storm");
    bank.forgetSound("storm");
    CHECK_FALSE(waitUntil(audio, bank, 1.0f, [&audio]() { return audio.hasSound("storm"); }));
    REQUIRE(waitUntil(audio, bank, 10.0f, isStormReady)); // It can still be asked for again
    bank.forgetSound("storm");
    CHECK_FALSE(audio.hasSound("storm"));

    bank.forgetSound("drizzle");
    CHECK(bank.isReady("rain"));
    bank.forgetSound("rain");
    CHECK_FALSE(audio.hasSound("rain"));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("A song that rests comes back, even when it's asked for while it plays")
{
    core::resetFailedAsserts();
    engine::AudioManager audio;
    if (!audio.init())
    {
        MESSAGE("There's nothing to play sound on here, so this isn't tried");
        return;
    }
    REQUIRE(audio.addMusic("song", makeQuiet(0.6f)));
    const auto isSilent = [&audio]() { return audio.getCurrentMusic().empty(); };
    const auto isBack = [&audio]() { return audio.getCurrentMusic() == "song"; };
    SoundBank first(audio);
    first.setMusic("song", { .rest = 0.2f });
    first.playMusic("song");
    first.stopMusic(5.0f);
    first.playMusic("song");
    REQUIRE(waitUntil(audio, first, 4.0f, isSilent));
    CHECK(waitUntil(audio, first, 4.0f, isBack));

    SoundBank second(audio); // As the next scene has
    second.setMusic("song", { .rest = 0.2f });
    second.playMusic("song");
    REQUIRE(waitUntil(audio, second, 4.0f, isSilent));
    CHECK(waitUntil(audio, second, 4.0f, isBack));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("Stopping music leaves what someone else plays alone, but not what's still to come")
{
    core::resetFailedAsserts();
    engine::AudioManager audio;
    if (!audio.init())
    {
        MESSAGE("There's nothing to play sound on here, so this isn't tried");
        return;
    }
    REQUIRE((audio.addMusic("song", makeQuiet(3.0f)) && audio.addMusic("other", makeQuiet(3.0f)) && audio.addMusic("boss.ogg", makeQuiet(1.5f))));
    SoundBank bank(audio);
    bank.setMusic("song", { .rest = 0.1f });
    bank.setMusic("other", {});
    objects::World world;
    world.setServices({ .pAudio = &audio, .pSounds = &bank });
    objects::Music& music = world.add("Music").add<objects::Music>();
    music.file = "song";
    world.start();
    world.update(0.01f, 1.0f); // Things start with the first one
    REQUIRE(bank.isOnTrack("song"));
    audio.playMusic("boss.ogg", engine::Playback::ONCE);
    CHECK_FALSE(bank.isOnTrack("song"));
    music.stop();
    CHECK_FALSE(waitUntil(audio, bank, 1.2f, [&audio]() { return audio.getCurrentMusic() != "boss.ogg"; }));
    CHECK(bank.getTrack().empty());
    REQUIRE(waitUntil(audio, bank, 4.0f, [&audio]() { return audio.getCurrentMusic().empty(); }));
    CHECK_FALSE(waitUntil(audio, bank, 0.5f, [&audio]() { return !audio.getCurrentMusic().empty(); }));

    bank.playMusic("other");
    bank.update(0.01f);
    music.play();
    bank.update(0.01f); // The other one is still fading out
    CHECK(audio.getCurrentMusic() == "other");
    music.stop();
    REQUIRE(waitUntil(audio, bank, 4.0f, [&audio]() { return audio.getCurrentMusic() != "other"; }));
    CHECK(audio.getCurrentMusic().empty());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("Songs that are read later go once another scene has its own")
{
    core::resetFailedAsserts();
    const Folder folder;
    REQUIRE((Folder::addWave("music/cave", 3.0f) && Folder::addWave("music/field", 3.0f)));
    core::Config config;
    REQUIRE(Folder::read(config, "read_music_later: true\nmusic:\n  cave: {}\n  field: {}\n"));
    engine::AudioManager audio;
    if (!audio.init())
    {
        MESSAGE("There's nothing to play sound on here, so this isn't tried");
        return;
    }
    SoundBank first(audio);
    SoundBank second(audio);
    first.load(config, Folder::PATH);
    second.load(config, Folder::PATH);
    CHECK_FALSE(audio.hasMusic("cave"));
    first.playMusic("cave");
    REQUIRE(waitUntil(audio, first, 5.0f, [&audio]() { return audio.getCurrentMusic() == "cave"; }));
    second.playMusic("field", { .fadeOut = 0.1f });
    REQUIRE(waitUntil(audio, second, 5.0f, [&audio]() { return audio.getCurrentMusic() == "field"; }));
    CHECK(waitUntil(audio, second, 1.0f, [&audio]() { return !audio.hasMusic("cave"); }));
    CHECK(audio.hasMusic("field"));
    first.playMusic("cave", { .fadeOut = 0.1f });
    CHECK(waitUntil(audio, first, 5.0f, [&audio]() { return audio.getCurrentMusic() == "cave"; })); // Read again
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("A Sound in a scene has one that's read later")
{
    core::resetFailedAsserts();
    const Folder folder;
    REQUIRE(Folder::addWave("sounds/storm", 1.0f));
    core::Config config;
    REQUIRE(Folder::read(config, "sounds:\n  storm: { read_later: true }\n"));
    engine::AudioManager audio;
    if (!audio.init())
    {
        MESSAGE("There's nothing to play sound on here, so this isn't tried");
        return;
    }
    SoundBank bank(audio);
    bank.load(config, Folder::PATH);
    objects::World world;
    world.setServices({ .pAudio = &audio, .pSounds = &bank });
    objects::Sound& storm = world.add("Storm").add<objects::Sound>();
    storm.file = "storm";
    storm.loops = true;
    SUBCASE("From the start, when the scene has read its files")
    {
        engine::Loader loader;
        world.prepare(loader);
        loader.finishAll();
        world.start();
        world.update(0.01f, 1.0f);
        CHECK(storm.isPlaying());
    }
    SUBCASE("As soon as it's there, when it hasn't")
    {
        world.start();
        world.update(0.01f, 1.0f);
        CHECK_FALSE(storm.isPlaying());
        const auto isHeard = [&world, &storm]()
        {
            world.update(0.01f, 1.0f);
            return storm.isPlaying();
        };
        CHECK(waitUntil(audio, bank, 5.0f, isHeard));
        storm.stop();
        CHECK_FALSE(waitUntil(audio, bank, 0.2f, isHeard));
    }
    CHECK(core::getNumFailedAsserts() == 0);
}
