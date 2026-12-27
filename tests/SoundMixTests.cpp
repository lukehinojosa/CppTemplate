#include <cmath>
#include <filesystem>
#include <set>

#include <doctest/doctest.h>

#include <editor/SoundDraft.h>
#include <engine/Audio.h>
#include <engine/Storage.h>
#include <synth/Finish.h>

#include "../libs/editor/src/SoundPlayer.h"
#include "../libs/editor/src/StarterSounds.h"

using editor::SoundDraft;
using editor::SoundMix;
using synth::Sides;

namespace
{
    constexpr const char* FILE_PATH = "sound_mix_test.wav";

    struct FileCleaner
    {
        ~FileCleaner()
        {
            std::error_code error;
            std::filesystem::remove(FILE_PATH, error);
        }
    };

    // Each sample tells where it was
    std::vector<float> makeRamp(std::size_t count, float from = 0.0f)
    {
        std::vector<float> samples(count);
        for (std::size_t i = 0; i < count; i++)
        {
            samples[i] = from + (float)i / 1000.0f;
        }
        return samples;
    }

    SoundMix makeMix(std::size_t tracks, std::size_t count)
    {
        SoundMix mix;
        for (std::size_t i = 0; i < tracks; i++)
        {
            mix.tracks.push_back({ .name = i == 0 ? "One" : "Two" });
            SoundMix::put(mix.tracks.back(), 0, { makeRamp(count) });
        }
        return mix;
    }

    std::vector<float> hear(const SoundDraft& draft)
    {
        return draft.getMix().render(SoundMix::Hearing::ALL).front();
    }
}

TEST_CASE("Deleting closes the gap, silence leaves it, and both can be undone")
{
    SoundDraft draft(makeMix(1, 100));
    CHECK_FALSE(draft.remove().isOk());
    draft.choose({ 0, 0, 20, 50 });
    REQUIRE(draft.remove().isOk());
    std::vector<float> heard = hear(draft);
    REQUIRE(heard.size() == 70);
    CHECK(heard[19] == doctest::Approx(0.019f));
    CHECK(heard[20] == doctest::Approx(0.050f));
    CHECK(draft.getUndoName() == "Delete");
    REQUIRE(draft.undo());
    CHECK(hear(draft).size() == 100);
    CHECK(draft.isSaved());
    CHECK(draft.getChosen().to == 50);
    REQUIRE(draft.silence().isOk());
    heard = hear(draft);
    CHECK(heard.size() == 100);
    CHECK(heard[30] == 0.0f);
    CHECK(heard[50] == doctest::Approx(0.050f));
    CHECK_FALSE(draft.isSaved());
    REQUIRE(draft.keepOnly().isOk());
    CHECK(draft.getMix().countFrames() == 0);
}

TEST_CASE("What's copied is put over what's chosen, and makes room where it has to")
{
    SoundDraft draft(makeMix(1, 100));
    draft.choose({ 0, 0, 10, 20 });
    const std::vector<Sides> copied = draft.copy();
    REQUIRE(copied.size() == 1);
    CHECK(copied[0][0].size() == 10);
    CHECK(copied[0][0][5] == doctest::Approx(0.015f));
    draft.choose({ 0, 0, 50, 50 });
    REQUIRE(draft.paste(copied, 48000).isOk());
    std::vector<float> heard = hear(draft);
    REQUIRE(heard.size() == 110);
    CHECK(heard[50] == doctest::Approx(0.010f));
    CHECK(heard[60] == doctest::Approx(0.050f));
    CHECK(draft.getChosen().to == 60);
    draft.choose({ 0, 0, 0, 100 });
    REQUIRE(draft.paste(copied, 48000).isOk());
    CHECK(hear(draft).size() == 20);
    draft.choose({ 0, 0, 500, 500 });
    REQUIRE(draft.paste(copied, 48000).isOk());
    CHECK(hear(draft).size() == 510);
    CHECK_FALSE(draft.paste({}, 48000).isOk());
}

TEST_CASE("Pieces are split, moved to where there's room, faded and trimmed")
{
    SoundDraft draft(makeMix(2, 100));
    draft.choose({ 0, 0, 40, 40 });
    REQUIRE(draft.split().isOk());
    CHECK_FALSE(draft.split().isOk());
    REQUIRE(draft.getMix().tracks[0].clips.size() == 2);
    CHECK(draft.moveClip(0, 1, 0, 30) == 1); // Only as far as the other
    CHECK(draft.getMix().tracks[0].clips[1].at == 40);
    CHECK(draft.moveClip(0, 1, 0, 200) == 1);
    CHECK(draft.getMix().tracks[0].clips[1].at == 200);
    CHECK(draft.moveClip(0, 1, 1, 90) == 1);
    CHECK(draft.getMix().tracks[0].clips.size() == 1);
    CHECK(draft.getMix().tracks[1].clips[1].at == 100);
    draft.fadeClip(1, 0, 10, 0);
    draft.fadeClip(1, 0, 10, 20);
    CHECK(SoundMix::take(draft.getMix().tracks[1], 5, 6)[0][0] == doctest::Approx(0.0025f));
    draft.trimClip(1, 1, 120, 160);
    CHECK(draft.getMix().tracks[1].clips[1].at == 120);
    CHECK(draft.getMix().tracks[1].clips[1].from == 60);
    draft.trimClip(1, 1, 0, 10000); // As far as its recording and what's beside it
    CHECK(draft.getMix().tracks[1].clips[1].at == 100);
    CHECK(draft.getMix().tracks[1].getEnd() == 160);
    draft.choose({ 1, 1, 5, 5 });
    REQUIRE(draft.split().isOk()); // In the middle of a fade, which stays as it was
    CHECK(SoundMix::take(draft.getMix().tracks[1], 7, 8)[0][0] == doctest::Approx(0.0049f));
}

TEST_CASE("A change can be made again with other values, and is one step to undo")
{
    SoundDraft draft(makeMix(1, 9600));
    const synth::Change& speed = *synth::findChange("speed");
    draft.choose({ 0, 0, 0, 4800 });
    REQUIRE(draft.apply(speed, std::vector<float>{ 2.0f, 1.0f }).isOk());
    CHECK(hear(draft).size() == 7200);
    CHECK(draft.getChosen().to == 2400);
    REQUIRE(draft.apply(speed, std::vector<float>{ 0.5f, 1.0f }).isOk());
    CHECK(hear(draft).size() == 14400);
    CHECK(draft.getChosen().to == 9600);
    CHECK(draft.getTrial() != nullptr);
    REQUIRE(draft.undo());
    CHECK(hear(draft).size() == 9600);
    CHECK(draft.isSaved());
    CHECK(draft.getTrial() == nullptr);
    REQUIRE(draft.redo());
    CHECK(hear(draft).size() == 14400);
}

TEST_CASE("An echo in the middle rings on over what follows, which stays where it was")
{
    SoundMix mix;
    mix.tracks.push_back({ .name = "One" });
    std::vector<float> samples(9600, 0.0f);
    samples[0] = 0.8f;
    samples[9000] = 0.5f;
    SoundMix::put(mix.tracks[0], 0, { samples });
    SoundDraft draft(mix);
    draft.choose({ 0, 0, 0, 100 });
    REQUIRE(draft.apply(*synth::findChange("echo"), std::vector<float>{ 0.1f, 0.5f, 3.0f }).isOk());
    const std::vector<float> heard = hear(draft);
    CHECK(heard[4800] == doctest::Approx(0.4f));
    CHECK(heard[9000] == doctest::Approx(0.5f));
    CHECK(heard[9600] == doctest::Approx(0.2f));
    CHECK(draft.getChosen().to == 100);
}

TEST_CASE("Tracks have their own loudness and side, and what's too loud is rounded off")
{
    SoundMix mix;
    mix.tracks = { { .name = "Left", .side = -1.0f }, { .name = "Quiet", .gain = 0.5f }, { .name = "Off", .isMuted = true } };
    std::for_each(mix.tracks.begin(), mix.tracks.end(), [](SoundMix::Track& track) { SoundMix::put(track, 0, { std::vector<float>(10, 0.4f) }); });
    Sides heard = mix.render(SoundMix::Hearing::ALL);
    REQUIRE(heard.size() == 2);
    CHECK(heard[0][0] == doctest::Approx(0.6f));
    CHECK(heard[1][0] == doctest::Approx(0.2f));
    mix.tracks[2].isAlone = true;
    CHECK(mix.render(SoundMix::Hearing::ALONE)[0][0] == doctest::Approx(0.4f));
    CHECK(mix.render(SoundMix::Hearing::ALL)[0][0] == doctest::Approx(0.6f));
    mix.gain = 10.0f;
    CHECK(synth::findPeak(mix.render(SoundMix::Hearing::ALL)) <= 1.0f);
}

TEST_CASE("A sound file keeps its tracks, unless another program changes what's heard")
{
    const FileCleaner cleaner;
    SoundMix mix = makeMix(2, 500);
    mix.tracks[1].side = 0.5f;
    mix.tracks[1].clips[0].at = 100;
    mix.tracks[1].clips[0].fadeOut = 50;
    mix.gain = 0.8f;
    REQUIRE(mix.save(FILE_PATH).isOk());
    const engine::SoundData read = engine::readSound(FILE_PATH); // As a game does
    CHECK(read.countFrames() == 600);
    CHECK(read.channels == 2);
    const core::Result<SoundMix> loaded = SoundMix::load(FILE_PATH);
    REQUIRE(loaded.isOk());
    REQUIRE(loaded.getValue().tracks.size() == 2);
    CHECK(loaded.getValue().tracks[1].name == "Two");
    CHECK(loaded.getValue().tracks[1].clips[0].fadeOut == 50);
    CHECK(loaded.getValue().tracks[1].side == doctest::Approx(0.5f));
    CHECK(loaded.getValue().render(SoundMix::Hearing::ALL)[1][300] == doctest::Approx(mix.render(SoundMix::Hearing::ALL)[1][300]).epsilon(0.01));

    std::string file = engine::readText(FILE_PATH);
    file[60] = (char)(file[60] + 1); // A sample
    REQUIRE(engine::writeText(FILE_PATH, file));
    const core::Result<SoundMix> other = SoundMix::load(FILE_PATH);
    REQUIRE(other.isOk());
    CHECK(other.getValue().tracks.size() == 1);
    CHECK(other.getValue().countFrames() == 600);

    REQUIRE(makeMix(1, 500).save(FILE_PATH).isOk());
    CHECK(engine::readText(FILE_PATH).size() == 44 + 1000); // Nothing but the sound
    CHECK_FALSE(SoundMix().save(FILE_PATH).isOk());
    SoundMix empty;
    empty.tracks.push_back({ .name = "Track 1" });
    REQUIRE(empty.save(FILE_PATH).isOk());
    REQUIRE(SoundMix::load(FILE_PATH).isOk());
    CHECK(SoundMix::load(FILE_PATH).getValue().countFrames() == 0);
    REQUIRE(engine::writeText(FILE_PATH, "not a sound"));
    CHECK_FALSE(SoundMix::load(FILE_PATH).isOk());
}

TEST_CASE("Files that are cut short or wrong are refused or read as far as they go")
{
    const FileCleaner cleaner;
    SoundMix mix = makeMix(2, 200);
    mix.tracks[1].isMuted = true;
    REQUIRE(mix.save(FILE_PATH).isOk());
    const std::string whole = engine::readText(FILE_PATH);
    for (std::size_t length = 0; length < whole.size(); length += 23)
    {
        REQUIRE(engine::writeText(FILE_PATH, whole.substr(0, length)));
        const core::Result<SoundMix> loaded = SoundMix::load(FILE_PATH);
        CHECK((!loaded.isOk() || loaded.getValue().tracks.size() <= 2));
    }
}

TEST_CASE("Any sound can be made as loud as a game's others")
{
    SoundMix mix;
    mix.tracks.push_back({ .name = "One" });
    SoundMix::put(mix.tracks[0], 0, { synth::noise(1.0f, 3).gain(0.02f).samples });
    SoundDraft draft(mix);
    REQUIRE(draft.matchLoudness().isOk());
    CHECK(SoundDraft::measure(draft.getMix()) == doctest::Approx(SoundDraft::USUAL_LOUDNESS).epsilon(0.03));
    SoundDraft empty{ SoundMix() };
    CHECK_FALSE(empty.matchLoudness().isOk());
}

TEST_CASE("Every ready-made sound can be heard, and differs with its settings")
{
    std::set<std::string_view> names;
    for (const editor::StarterSound& starter : editor::listStarterSounds())
    {
        CAPTURE(starter.pLabel);
        CHECK(names.insert(starter.name).second);
        const Sides usual = editor::makeStarter(starter, {});
        REQUIRE_FALSE(usual.front().empty());
        CHECK(synth::findPeak(usual) > 0.05f);
        CHECK(synth::findPeak(usual) <= 1.0f);
        CHECK(synth::loudness(usual.front(), 48000) == doctest::Approx(starter.loudness).epsilon(0.12));
        CHECK(editor::makeStarter(starter, {}) == usual);
        const float end = synth::findPeak({ std::vector<float>(usual.front().end() - 24, usual.front().end()) });
        CHECK((starter.isLasting || end < synth::findPeak(usual) * 0.02f)); // Never stops with a click
        CHECK(editor::makeStarter(starter, { .seed = 3 }) != usual);
        CHECK(editor::makeStarter(starter, { .steps = 5.0f, .length = 1.5f, .bright = 0.5f, .crunchy = 0.7f }) != usual);
        CHECK((!starter.isLasting || std::abs(usual.front().front() - usual.front().back()) < 0.12f));
        CHECK((starter.isLasting || std::abs(usual.front().back()) < 0.02f));
    }
}

TEST_CASE("A sound that's played can go round and round, and be changed while it's heard")
{
    editor::SoundPlayer player;
    std::vector<float> out(20, 9.0f);
    player.fill(out.data(), 10); // Before there's anything
    CHECK(std::count(out.begin(), out.end(), 0.0f) == 20);
    CHECK_FALSE(player.isPlaying());
    player.change({ { 1.0f } }, 0, 1, true);
    CHECK_FALSE(player.isPlaying());

    player.setSpeaker(false);
    REQUIRE(player.play({ makeRamp(30), makeRamp(30, 0.5f) }, 48000, 5, 12, true));
    player.fill(out.data(), 10);
    CHECK(out[0] == doctest::Approx(0.005f));
    CHECK(out[1] == doctest::Approx(0.505f));
    CHECK(out[14] == doctest::Approx(0.005f)); // Round again
    CHECK(player.getPlace() == 8);
    CHECK(player.takeLevel() == doctest::Approx(0.511f));
    player.change({ makeRamp(30, 0.2f) }, 5, 12, false);
    player.fill(out.data(), 10);
    CHECK(out[0] == doctest::Approx(0.208f));
    CHECK(out[9] == 0.0f);
    player.update();
    CHECK(player.isPlaying()); // Until all of it has gone out
    player.fill(out.data(), 10);
    player.update();
    CHECK_FALSE(player.isPlaying());
}
