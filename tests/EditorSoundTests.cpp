#include "EditorTester.h"

#include <doctest/doctest.h>

#include <filesystem>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <editor/SoundFiles.h>
#include <engine/Audio.h>
#include <engine/FileChoices.h>
#include <engine/Storage.h>
#include <raylib.h>

#include "../libs/editor/src/SoundWindow.h"

using core::Data;
using editor::EditorTester;
using editor::SoundDraft;
using editor::SoundFiles;
using editor::SoundMix;

namespace editor
{
    // The Sound Editor, with a mouse that finds what's in the parts of its window, and nothing that's heard
    struct SoundTester
    {
        explicit SoundTester(EditorTester& owner) : tester(owner), window(static_cast<SoundWindow&>(*owner.editor.find(SoundWindow::TITLE)))
        {
            window.mPlayer.setSpeaker(false);
        }

        SoundFiles::Open& getOpen()
        {
            SoundFiles::Open* pOpen = tester.editor.getSounds().getShown();
            REQUIRE(pOpen != nullptr);
            return *pOpen;
        }
        SoundDraft& getDraft() { return getOpen().draft; }

        // As some time goes by
        void pass(float seconds)
        {
            constexpr float FRAME = 0.05f;
            for (int i = 0; (float)i * FRAME < seconds; i++)
            {
                window.onUpdate(FRAME);
                tester.frame();
            }
        }

        static const ImGuiWindow& findPart(const std::string& part)
        {
            const ImGuiWindow* pFound = nullptr;
            for (const ImGuiWindow* pEach : ImGui::GetCurrentContext()->Windows)
            {
                const std::string name = pEach->Name;
                pFound = pEach->WasActive && name.starts_with("Sound Editor/") && name.find("/" + part + "_") != std::string::npos && name.rfind('/') == name.find("/" + part + "_") ? pEach : pFound;
            }
            INFO(part);
            REQUIRE(pFound != nullptr);
            return *pFound;
        }

        ImVec2 find(const std::string& part, const std::vector<std::string>& names)
        {
            const ImGuiWindow& in = findPart(part);
            ImGuiID id = in.ID;
            for (const std::string& name : names)
            {
                id = ImHashStr(name.c_str(), 0, id);
            }
            const ImRect room = in.InnerRect;
            for (int down = 2; down < (int)room.GetHeight(); down += 6)
            {
                for (int across = 2; across < (int)room.GetWidth(); across += 10)
                {
                    const float x = room.Min.x + (float)across;
                    const float y = room.Min.y + (float)down;
                    tester.moveMouse({ x, y });
                    if (ImGui::GetCurrentContext()->HoveredId == id)
                    {
                        return { x + 2.0f, y + 3.0f };
                    }
                }
            }
            FAIL("it isn't in the window: " << names.back());
            return {};
        }

        // On a track, so many seconds from the start, and pixels below its top
        ImVec2 findSpot(int track, double seconds, float down)
        {
            const float top = findPart("##tracks").DC.CursorStartPos.y;
            return { window.mView.findX(seconds), top + (98.0f + 4.0f + ImGui::GetStyle().ItemSpacing.y) * (float)track + down };
        }

        const synth::Sides& getStarter() const { return window.mStarter; }
        std::string getTold() const { return window.mTold; }
        void record(std::vector<float> samples)
        {
            window.mRecorded = std::move(samples);
        }

        EditorTester& tester;
        SoundWindow& window;
    };
}

using editor::SoundTester;

namespace
{
    constexpr const char* TONE = "assets/editor_tests/Tone.wav";

    struct SoundCleaner
    {
        SoundCleaner() { clean(); }
        ~SoundCleaner() { clean(); }
        SoundCleaner(const SoundCleaner&) = delete;
        SoundCleaner& operator=(const SoundCleaner&) = delete;
        static void clean()
        {
            std::error_code error;
            for (const char* pName : { "sounds/Ray.wav", "sounds/Voice.wav", "sounds/Quiet.wav", "prefabs/Lamp.prefab" })
            {
                std::filesystem::remove(std::string("assets/") + pName, error);
                std::filesystem::remove(std::string("assets/") + pName + ".import", error);
            }
            std::filesystem::remove("assets/sounds", error); // Only when there's nothing in them
            std::filesystem::remove("assets/prefabs", error);
        }
        SceneCleaner scenes{};
    };

    std::string findFile(const std::string& path)
    {
        return std::string(FOLDER) + "/" + path;
    }

    // One second that gets louder, on one track
    void makeTone(EditorTester& tester)
    {
        SoundMix mix;
        mix.tracks.push_back({ .name = "Tone" });
        std::vector<float> samples(48000);
        for (std::size_t i = 0; i < samples.size(); i++)
        {
            samples[i] = 0.5f * (float)i / 48000.0f * std::sin((float)i * 0.05f);
        }
        SoundMix::put(mix.tracks.front(), 0, { samples });
        const core::Result<Data> made = tester.editor.addSound(TONE, mix);
        INFO(made.getError());
        REQUIRE(made.isOk());
        tester.frame(12);
    }

    void settle(EditorTester& tester)
    {
        for (int i = 0; i < 2000 && (i < 10 || tester.isBusy()); i++)
        {
            tester.finish();
            tester.editor.getLibrary().update();
        }
        tester.editor.getLibrary().readAll();
        CHECK_FALSE(tester.isBusy());
    }

    [[nodiscard]] bool hasFailed(EditorTester& tester, const std::string& command, const std::vector<std::pair<std::string, Data>>& values, const std::string& about)
    {
        const core::Result<Data> told = tester.tryTo(command, values);
        INFO(told.getError());
        CHECK(told.getError().find(about) != std::string::npos);
        return !told.isOk();
    }
}

TEST_CASE("a sound is made from a ready-made one with the mouse, for something in the Library")
{
    core::resetFailedAsserts();
    const SoundCleaner cleaner;
    EditorTester tester;
    SoundTester sounds(tester);
    const std::string lamp = tester.ask("thing new", { { "name", "Lamp" }, { "as", "environment" } }).getText();
    tester.ask("sound start", { { "name", "Ray" }, { "for", lamp } });
    tester.frame(10);
    tester.click(sounds.find("##gallery", { "Laser" }));
    CHECK(sounds.window.isPlaying());
    const synth::Sides first = sounds.getStarter();
    REQUIRE_FALSE(first.empty());
    tester.frame(3);
    tester.click(sounds.find("##start", { "\xef\x94\xa2  Another Like It" }));
    CHECK(sounds.getStarter() != first);
    tester.click(sounds.find("##start", { "Use This One..." }));
    tester.frame(3);
    REQUIRE(ImGui::GetCurrentContext()->OpenPopupStack.Size == 1);
    tester.key(ImGuiKey_Enter);
    tester.frame(4);
    CHECK(sounds.getOpen().path == "assets/sounds/Ray.wav");
    CHECK_FALSE(sounds.window.isPlaying());
    settle(tester);
    CHECK(engine::readText(findFile(lamp)).find("Ray.wav") != std::string::npos);
    CHECK_FALSE(engine::readSound(findFile("assets/sounds/Ray.wav")).isEmpty());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a part is chosen by dragging, cut with the keyboard and undone")
{
    core::resetFailedAsserts();
    const SoundCleaner cleaner;
    EditorTester tester;
    SoundTester sounds(tester);
    makeTone(tester);
    tester.drag(sounds.findSpot(0, 0.25, 60.0f), sounds.findSpot(0, 0.5, 60.0f));
    const SoundDraft& draft = sounds.getDraft();
    REQUIRE(draft.getChosen().isPart());
    CHECK((double)draft.getChosen().from / 48000.0 == doctest::Approx(0.25).epsilon(0.02));
    CHECK((double)draft.getChosen().to / 48000.0 == doctest::Approx(0.5).epsilon(0.02));
    tester.key(ImGuiKey_X, ImGuiMod_Ctrl);
    CHECK(draft.getMix().getSeconds() == doctest::Approx(0.75f).epsilon(0.02));
    tester.key(ImGuiKey_V, ImGuiMod_Ctrl);
    CHECK(draft.getMix().getSeconds() == doctest::Approx(1.0f).epsilon(0.001));
    CHECK_FALSE(draft.isSaved());
    tester.key(ImGuiKey_Z, ImGuiMod_Ctrl);
    tester.key(ImGuiKey_Z, ImGuiMod_Ctrl);
    CHECK(draft.isSaved());
    tester.key(ImGuiKey_Delete);
    CHECK(draft.getMix().getSeconds() == doctest::Approx(0.75f).epsilon(0.02));
    tester.key(ImGuiKey_S, ImGuiMod_Ctrl);
    CHECK(draft.isSaved());
    CHECK(engine::readSound(findFile(TONE)).countFrames() == draft.getMix().countFrames());
    tester.key(ImGuiKey_Space);
    CHECK(sounds.window.isPlaying());
    tester.key(ImGuiKey_Space);
    CHECK_FALSE(sounds.window.isPlaying());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("pieces are moved, faded and trimmed with the mouse, each drag undone at once")
{
    core::resetFailedAsserts();
    const SoundCleaner cleaner;
    EditorTester tester;
    SoundTester sounds(tester);
    makeTone(tester);
    const SoundDraft& draft = sounds.getDraft();
    tester.click(sounds.findSpot(0, 0.5, 60.0f));
    tester.click(sounds.find("##sound", { "Empty Track" }));
    REQUIRE(draft.getMix().tracks.size() == 2);
    tester.drag(sounds.findSpot(0, 0.5, 6.0f), sounds.findSpot(1, 0.6, 6.0f)); // By its bar, onto the other
    REQUIRE(draft.getMix().tracks[1].clips.size() == 1);
    CHECK(draft.getMix().tracks[0].clips.empty());
    CHECK((double)draft.getMix().tracks[1].clips[0].at / 48000.0 == doctest::Approx(0.1).epsilon(0.05));
    CHECK(draft.getChosen().first == 1);
    tester.key(ImGuiKey_Z, ImGuiMod_Ctrl);
    CHECK(draft.getMix().tracks[0].clips.size() == 1);
    tester.drag(sounds.findSpot(0, 0.0, 20.0f), sounds.findSpot(0, 0.3, 40.0f)); // The dot at its start
    CHECK((double)draft.getMix().tracks[0].clips[0].fadeIn / 48000.0 == doctest::Approx(0.3).epsilon(0.05));
    tester.drag(sounds.findSpot(0, 0.999, 6.0f), sounds.findSpot(0, 0.8, 6.0f)); // The end of its bar
    CHECK((double)draft.getMix().tracks[0].clips[0].count / 48000.0 == doctest::Approx(0.8).epsilon(0.02));
    tester.key(ImGuiKey_Z, ImGuiMod_Ctrl);
    CHECK(draft.getMix().tracks[0].clips[0].count == 48000);
    CHECK(draft.getMix().tracks[0].clips[0].fadeIn > 0);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a change is tried with its sliders, taken away, and heard while it plays")
{
    core::resetFailedAsserts();
    const SoundCleaner cleaner;
    EditorTester tester;
    SoundTester sounds(tester);
    makeTone(tester);
    const SoundDraft& draft = sounds.getDraft();
    tester.key(ImGuiKey_Space);
    tester.click(sounds.find("##panel", { "Echo" }));
    REQUIRE(draft.getTrial() != nullptr);
    const float usual = draft.getMix().getSeconds();
    CHECK(usual > 1.5f);
    tester.frame(3);
    sounds.pass(0.3f);
    CHECK(sounds.window.isPlaying());
    CHECK(sounds.getTold().empty());
    tester.click(sounds.find("##panel", { "Take It Away" }));
    CHECK(draft.getMix().countFrames() == 48000);
    CHECK(draft.getTrial() == nullptr);
    CHECK(draft.isSaved());
    tester.frame(3);
    tester.click(sounds.find("##panel", { "As Loud as Others" }));
    sounds.pass(0.5f);
    CHECK(SoundDraft::measure(draft.getMix()) == doctest::Approx(SoundDraft::USUAL_LOUDNESS).epsilon(0.05));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a recording is kept until it has a name")
{
    core::resetFailedAsserts();
    const SoundCleaner cleaner;
    EditorTester tester;
    SoundTester sounds(tester);
    tester.ask("sound start");
    sounds.record(std::vector<float>(24000, 0.25f));
    tester.frame(12);
    tester.click(sounds.find("##start", { "Use It..." }));
    tester.frame(3);
    tester.type("Voice");
    tester.key(ImGuiKey_Enter);
    tester.frame(4);
    CHECK(sounds.getOpen().path == "assets/sounds/Voice.wav");
    CHECK(sounds.getDraft().getMix().getSeconds() == doctest::Approx(0.5f));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("sounds are cut, changed and put together by commands")
{
    core::resetFailedAsserts();
    const SoundCleaner cleaner;
    EditorTester tester;
    CHECK(hasFailed(tester, "sound new", { { "name", TONE }, { "from", "moo" } }, "sound starters"));
    tester.ask("sound new", { { "name", TONE }, { "from", "coin" }, { "pitch", -5 } });
    CHECK(tester.ask("sound show").get("loudness").getNumber() == doctest::Approx(-22.0).epsilon(0.05));
    CHECK(tester.ask("sound changes").get("echo").get("settings").has("late"));
    CHECK(hasFailed(tester, "sound change", { { "what", "echo" }, { "with", "late=9" } }, "late=0.03 to 1"));
    CHECK(hasFailed(tester, "sound change", { { "what", "moo" } }, "sound changes"));
    const double before = tester.ask("sound show").get("seconds").getNumber();
    tester.ask("sound change", { { "what", "echo" }, { "with", "late=0.5 many=2" } });
    CHECK(tester.ask("sound show").get("seconds").getNumber() == doctest::Approx(before + 1.0).epsilon(0.001));
    tester.ask("sound keep", { { "from", 0.1 }, { "to", 0.4 } });
    CHECK(tester.ask("sound show").get("seconds").getNumber() == doctest::Approx(0.3).epsilon(0.001));
    tester.ask("sound copy", { { "from", 0.0 }, { "to", 0.1 } });
    tester.ask("sound paste", { { "at", 1.0 } });
    Data shown = tester.ask("sound show");
    CHECK(shown.get("seconds").getNumber() == doctest::Approx(1.1).epsilon(0.001));
    CHECK(shown.get("tracks").at(0).get("pieces").getCount() == 2);
    CHECK(shown.get("silent").getCount() >= 1);
    tester.ask("sound save");
    tester.ask("sound add", { { "path", TONE }, { "at", 0.5 } });
    tester.ask("sound set", { { "track", "2" }, { "volume", 0.5 }, { "side", -0.5 }, { "name", "Again" } });
    CHECK(tester.ask("sound show").get("sides").getWhole() == 2);
    tester.ask("sound move", { { "track", "Again" }, { "at", 0.0 } });
    CHECK(tester.ask("sound show").get("tracks").at(1).get("pieces").at(0).get("from").getNumber() == 0.0);
    CHECK(hasFailed(tester, "sound close", {}, "aren't saved"));
    CHECK(tester.findLosses(*tester.editor.getCommands().find("editor quit"), Data::makeGroup()).find("Tone has") != std::string::npos);
    tester.ask("sound save", { { "all", true } });
    tester.ask("sound close");
    shown = tester.ask("sound open", { { "path", TONE } });
    CHECK(shown.get("tracks").getCount() == 2);
    tester.ask("sound remove", { { "track", "Again" } });
    CHECK(hasFailed(tester, "sound remove", {}, "only track"));
    tester.ask("sound undo");
    CHECK(tester.ask("sound list").at(0).get("saved").getFlag());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("one that isn't a wav becomes one when it's saved, with how loud it was set and wherever it's used")
{
    core::resetFailedAsserts();
    const SoundCleaner cleaner;
    EditorTester tester;
    std::vector<short> samples(4800, 8000);
    const Wave wave = { .frameCount = 4800, .sampleRate = 24000, .sampleSize = 16, .channels = 1, .data = samples.data() };
    const std::string from = "assets/editor_tests/Hum.qoa";
    REQUIRE(ExportWave(wave, findFile(from).c_str()));
    REQUIRE(engine::writeText(findFile("assets/editor_tests/list.txt"), "hum: editor_tests/Hum.qoa\n"));
    (void)tester.editor.getFiles().lookAgain();
    engine::FileChoices choices;
    choices.loudness = 0.5f;
    REQUIRE(tester.editor.getImporter().choose(from, choices).isOk());
    tester.ask("asset open", { { "path", from } });
    SoundTester sounds(tester);
    const float heard = sounds.getDraft().getMix().render(SoundMix::Hearing::ALL)[0][2000];
    CHECK(heard == doctest::Approx(4000.0f / 32767.0f).epsilon(0.03));
    tester.ask("sound change", { { "what", "backwards" } });
    tester.ask("sound save");
    const std::string to = "assets/editor_tests/Hum.wav";
    CHECK(sounds.getOpen().path == to);
    CHECK_FALSE(std::filesystem::exists(findFile(from)));
    CHECK(tester.editor.getImporter().getChoices(to).loudness == 1.0f);
    const engine::SoundData read = engine::readSound(findFile(to));
    REQUIRE(read.countFrames() == 4800);
    CHECK((float)read.samples[2000] == doctest::Approx(4000.0f).epsilon(0.03));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("another program that saves a sound is noticed, and asked about when there are changes here")
{
    core::resetFailedAsserts();
    const SoundCleaner cleaner;
    EditorTester tester;
    SoundTester sounds(tester);
    makeTone(tester);
    SoundMix other;
    other.tracks.push_back({ .name = "Other" });
    SoundMix::put(other.tracks.front(), 0, { std::vector<float>(100, 0.1f) });
    REQUIRE(other.save(findFile(TONE)).isOk());
    tester.editor.getSounds().noteChanged({ TONE });
    CHECK(sounds.getDraft().getMix().countFrames() == 100);
    CHECK(sounds.getDraft().isSaved());
    tester.ask("sound change", { { "what", "backwards" } });
    SoundMix::put(other.tracks.front(), 100, { std::vector<float>(100, 0.1f) });
    REQUIRE(other.save(findFile(TONE)).isOk());
    tester.editor.getSounds().noteChanged({ TONE });
    CHECK(sounds.getOpen().isChangedElsewhere);
    CHECK(sounds.getDraft().getMix().countFrames() == 100);
    REQUIRE(tester.editor.getSounds().takeOther(sounds.getOpen()).isOk());
    CHECK(sounds.getDraft().getMix().countFrames() == 200);
    CHECK(core::getNumFailedAsserts() == 0);
}
