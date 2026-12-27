#include "EditorTester.h"

#include <doctest/doctest.h>

#include <cmath>
#include <filesystem>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <editor/SongFiles.h>
#include <engine/Audio.h>
#include <engine/Storage.h>
#include <music/Harmony.h>
#include <music/Sounds.h>
#include <raylib.h>

#include "../libs/editor/src/MusicWindow.h"
#include "../libs/editor/src/StarterSongs.h"

using core::Data;
using editor::EditorTester;
using editor::SongDraft;
using editor::SongFiles;

namespace editor
{
    // The Music Maker, with nothing that's heard and no MIDI instruments that happen to be plugged in
    struct MusicTester
    {
        explicit MusicTester(EditorTester& owner) : tester(owner), window(static_cast<MusicWindow&>(*owner.editor.find(MusicWindow::TITLE)))
        {
            window.mPlayer.setSpeaker(false);
            window.mHasMidi = false;
        }

        SongDraft& getDraft()
        {
            SongFiles::Open* pOpen = tester.editor.getSongs().getShown();
            REQUIRE(pOpen != nullptr);
            return pOpen->draft;
        }
        const music::Song& getSong() { return getDraft().getSong(); }

        // Where a note goes in the pattern that's shown
        ImVec2 findSpot(double beat, int key)
        {
            const int row = window.findRow(key);
            REQUIRE(row >= 0);
            window.mView.top = std::max((float)row - 3.0f, 0.0f);
            tester.frame();
            return { window.mView.findX(beat * music::BEAT) + 2.0f, window.mView.corner.y + ((float)row - window.mView.top + 0.5f) * window.mView.tall };
        }

        static const ImGuiWindow* findPart(const std::string& part)
        {
            const ImGuiWindow* pFound = nullptr;
            for (const ImGuiWindow* pEach : ImGui::GetCurrentContext()->Windows)
            {
                const std::string name = pEach->Name;
                pFound = pEach->WasActive && name.starts_with("Music Maker/") && name.find("/" + part + "_") != std::string::npos && name.rfind('/') == name.find("/" + part + "_") ? pEach : pFound;
            }
            INFO(part);
            REQUIRE(pFound != nullptr);
            return pFound;
        }

        ImVec2 find(const std::string& part, const std::string& name)
        {
            const ImGuiWindow& in = part.empty() ? *ImGui::FindWindowByName(MusicWindow::TITLE) : *findPart(part);
            const ImGuiID id = ImHashStr(name.c_str(), 0, in.ID);
            for (int down = 2; down < (int)in.Size.y; down += 6)
            {
                for (int across = 2; across < (int)in.Size.x; across += 10)
                {
                    const ImVec2 at = { in.Pos.x + (float)across, in.Pos.y + (float)down };
                    tester.moveMouse(at);
                    if (ImGui::GetCurrentContext()->HoveredId == id)
                    {
                        return { at.x + 2.0f, at.y + 3.0f };
                    }
                }
            }
            FAIL("it isn't in the window: " << name);
            return {};
        }

        // Frames go by until then, as close as they come
        void press(ImGuiKey key, double at)
        {
            for (int i = 0; i < 4000 && ImGui::GetTime() < at - 0.001; i++)
            {
                step();
            }
            ImGui::GetIO().AddKeyEvent(key, true);
            step();
            step();
            step();
            ImGui::GetIO().AddKeyEvent(key, false);
            step();
        }
        void step()
        {
            window.onUpdate(ImGui::GetIO().DeltaTime);
            tester.frame();
        }
        double getZero() const { return window.mTapping.zero; }
        bool isGoing() const { return window.mTapping.stage == MusicWindow::Tapping::Stage::GOING; }
        bool isDone() const { return window.mTapping.stage == MusicWindow::Tapping::Stage::DONE; }

        EditorTester& tester;
        MusicWindow& window;
    };
}

using editor::MusicTester;

namespace
{
    constexpr const char* TUNE = "assets/editor_tests/Tune.song";

    std::string findFile(const std::string& path)
    {
        return std::string(FOLDER) + "/" + path;
    }

    // Four beats to a bar, two bars, and no notes yet
    void makeTune(EditorTester& tester)
    {
        tester.ask("music new", { { "name", TUNE } });
        tester.frame(12);
    }

    std::vector<int> listStarts(const music::Song& song, int pattern, int instrument)
    {
        std::vector<int> starts;
        for (const music::Note& note : song.patterns[(std::size_t)pattern].notes)
        {
            note.instrument == instrument ? starts.push_back(note.start) : void();
        }
        return starts;
    }

    [[nodiscard]] bool hasFailed(EditorTester& tester, const std::string& command, const std::vector<std::pair<std::string, Data>>& values, const std::string& about)
    {
        const core::Result<Data> told = tester.tryTo(command, values);
        INFO(told.getError());
        CHECK(told.getError().find(about) != std::string::npos);
        return !told.isOk();
    }
}

TEST_CASE("ready-made songs are in tune, fill their bars and can be read again")
{
    core::resetFailedAsserts();
    for (const editor::StarterSong& starter : editor::listStarterSongs())
    {
        INFO(std::string(starter.pLabel));
        const music::Song song = starter.make();
        const core::Result<music::Song> read = music::Song::read(song.write().write());
        REQUIRE(read.isOk());
        CHECK(read.getValue().countBars() == song.countBars());
        CHECK_FALSE(song.parts.empty());
        for (const music::Part& part : song.parts)
        {
            CHECK(std::string(starter.pParts).find(part.name) != std::string::npos);
        }
        for (const music::Instrument& instrument : song.instruments)
        {
            INFO(instrument.sound);
            CHECK(music::findSound(instrument.sound) != nullptr);
        }
        for (const music::Pattern& pattern : song.patterns)
        {
            INFO(pattern.name);
            REQUIRE_FALSE(pattern.notes.empty());
            for (const music::Note& note : pattern.notes)
            {
                const music::SoundKind* pKind = music::findSound(song.instruments[(std::size_t)note.instrument].sound);
                CHECK(note.start < pattern.bars * song.meter.getBar());
                CHECK((pKind->isDrums || music::doesFit(song.scale, note.key)));
                CHECK((pKind->isDrums || (note.key >= pKind->low - 7 && note.key <= pKind->high + 7)));
            }
        }
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("notes are drawn, moved, stretched and taken out with the mouse, each drag undone at once")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    MusicTester music(tester);
    makeTune(tester);
    music.getDraft().chooseInstrument(2);
    tester.frame(3);
    tester.click(music.findSpot(1.0, 60));
    REQUIRE(music.getSong().patterns[0].notes.size() == 1);
    CHECK(music.getSong().patterns[0].notes[0].start == music::BEAT);
    CHECK(music.getSong().patterns[0].notes[0].key == 60);
    const ImVec2 from = music.findSpot(1.1, 60);
    const ImVec2 to = { music.findSpot(3.1, 60).x, from.y - 2.0f * std::round(13.0f) };
    tester.drag(from, to);
    REQUIRE(music.getSong().patterns[0].notes.size() == 1);
    CHECK(music.getSong().patterns[0].notes[0].start == 3 * music::BEAT);
    CHECK(music.getSong().patterns[0].notes[0].key > 60);
    tester.key(ImGuiKey_Z, ImGuiMod_Ctrl);
    CHECK(music.getSong().patterns[0].notes[0].start == music::BEAT);
    CHECK(music.getSong().patterns[0].notes[0].key == 60);
    const ImVec2 end = music.findSpot(1.5, 60);
    tester.drag({ end.x - 5.0f, end.y }, { music.findSpot(3.0, 60).x - 5.0f, end.y });
    CHECK(music.getSong().patterns[0].notes[0].length == 2 * music::BEAT);
    tester.click(music.findSpot(1.2, 60), 1);
    CHECK(music.getSong().patterns[0].notes.empty());
    tester.key(ImGuiKey_Z, ImGuiMod_Ctrl);
    CHECK(music.getSong().patterns[0].notes.size() == 1);
    tester.key(ImGuiKey_S, ImGuiMod_Ctrl);
    CHECK(music.getDraft().isSaved());
    CHECK(engine::readText(findFile(TUNE)).find("C4") != std::string::npos);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a beat that's tapped with the space bar is lined up, at a speed that's found from it")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    MusicTester music(tester);
    makeTune(tester);
    tester.click(music.find("", "\xef\x89\x9a  Tap or Play It In"));
    tester.click(music.find("##pattern", "My Own Speed"));
    // Two bars of long, long, short short, long, at 100 beats a minute and never quite on time
    const std::vector<double> beats = { 0.0, 1.0, 2.0, 2.5, 3.0, 4.0, 5.0, 6.0, 6.5, 7.0 };
    const std::vector<double> off = { 0.0, 0.03, -0.02, 0.025, -0.03, 0.02, -0.025, 0.03, 0.0, -0.02 };
    const double start = ImGui::GetTime() + 0.5;
    for (std::size_t i = 0; i < beats.size(); i++)
    {
        music.press(ImGuiKey_Space, start + beats[i] * 0.6 + off[i]);
        CHECK(music.isGoing());
    }
    tester.key(ImGuiKey_Enter);
    REQUIRE(music.isDone());
    CHECK(music.getSong().tempo == doctest::Approx(100.0f).epsilon(0.03));
    std::vector<int> wanted;
    for (const double beat : beats)
    {
        wanted.push_back((int)(beat * music::BEAT));
    }
    CHECK(listStarts(music.getSong(), 0, 0) == wanted);
    CHECK(music.getSong().patterns[0].bars == 2);
    CHECK(music.getSong().patterns[0].notes[1].late != 0); // Which is kept, to go back to
    tester.click(music.find("##pattern", "\xef\x80\x8c  Keep It"));
    CHECK_FALSE(music.isDone());
    tester.key(ImGuiKey_Z, ImGuiMod_Ctrl);
    CHECK(music.getSong().patterns[0].notes.empty());
    CHECK(music.getSong().tempo == doctest::Approx(110.0f));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a beat is tapped along with the click after it has counted in, and more is added over it")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    MusicTester music(tester);
    makeTune(tester);
    tester.click(music.find("", "\xef\x89\x9a  Tap or Play It In"));
    music.step();
    const double beat = 60.0 / (double)music.getSong().tempo;
    const auto tapAll = [&music, &tester, beat](ImGuiKey key, const std::vector<double>& beats)
    {
        music.press(ImGuiKey_Space, ImGui::GetTime());
        REQUIRE(music.isGoing());
        for (int i = 0; i < 4000 && music.getZero() > 1e17; i++)
        {
            music.step();
        }
        for (const double at : beats)
        {
            music.press(key, music.getZero() + at * beat + 0.02);
        }
        tester.key(ImGuiKey_Enter);
        REQUIRE(music.isDone());
    };
    tapAll(ImGuiKey_A, { 0.0, 2.0, 4.0, 6.0 });
    CHECK(music.getSong().tempo == doctest::Approx(110.0f));
    CHECK(listStarts(music.getSong(), 0, 0) == std::vector<int>{ 0, 960, 1920, 2880 });
    CHECK(music.getSong().patterns[0].notes[0].key == 36);
    tester.click(music.find("##pattern", "\xef\x80\x8c  Keep It"));
    tester.click(music.find("", "\xef\x89\x9a  Tap or Play It In"));
    tapAll(ImGuiKey_S, { 1.0, 3.0, 5.0, 7.0 });
    CHECK(listStarts(music.getSong(), 0, 0) == std::vector<int>{ 0, 480, 960, 1440, 1920, 2400, 2880, 3360 });
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("patterns and parts are put on the timeline with the mouse")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    MusicTester music(tester);
    makeTune(tester);
    const ImGuiWindow* pTimeline = MusicTester::findPart("##timeline");
    const ImVec2 corner = pTimeline->DC.CursorStartPos;
    const float wide = std::clamp((pTimeline->ContentRegionRect.GetWidth()) / 16.0f, 26.0f, 90.0f);
    const auto at = [corner, wide](double bar, float down) { return ImVec2(corner.x + (float)(bar * wide), corner.y + down); };
    CHECK(music.getSong().blocks.size() == 1);
    tester.click(at(5.5, 52.0f));
    REQUIRE(music.getSong().blocks.size() == 2);
    CHECK(music.getSong().blocks[1].bar == 5);
    CHECK(music.getSong().blocks[1].bars == 2);
    tester.drag(at(5.5, 52.0f), at(7.5, 52.0f));
    CHECK(music.getSong().blocks[1].bar == 7);
    tester.click(at(7.5, 52.0f), 1);
    CHECK(music.getSong().blocks.size() == 1);
    tester.drag(at(0.4, 10.0f), at(3.4, 10.0f));
    tester.frame(3);
    REQUIRE(music.getSong().parts.size() == 1);
    CHECK(music.getSong().parts[0].bar == 0);
    CHECK(music.getSong().parts[0].bars == 4);
    REQUIRE(ImGui::GetCurrentContext()->OpenPopupStack.Size == 1);
    tester.type("Calm");
    tester.key(ImGuiKey_Enter);
    tester.frame(3);
    CHECK(music.getSong().parts[0].name == "Calm");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a song is made with commands: notes, a tapped beat, parts, and what the game follows")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    MusicTester music(tester);
    makeTune(tester);
    tester.ask("music set", { { "scale", "A minor" }, { "tempo", 90.0 } });
    tester.ask("music add-instrument", { { "sound", "strings" }, { "name", "Sky" } });
    tester.ask("music set-instrument", { { "instrument", "Sky" }, { "from", 0.5 }, { "side", -0.3 } });
    tester.ask("music put", { { "notes", "1 A3 2, 3 C4 2 60, 5 E4 4" } });
    tester.ask("music put", { { "notes", "1 kick, 2 snare, 3 kick, 4 snare" }, { "instrument", "Drums" } });
    CHECK(music.getSong().patterns[0].notes.size() == 7);
    CHECK(listStarts(music.getSong(), 0, 3) == std::vector<int>{ 0, 960, 1920 });
    tester.ask("music add-pattern", { { "name", "Fill" }, { "bars", 1 } });
    tester.ask("music tap", { { "times", "0.02:kick 0.69:snare 1.31:kick 1.98:snare" }, { "click", true }, { "instrument", "1" } });
    CHECK(listStarts(music.getSong(), 1, 0) == std::vector<int>{ 0, 480, 960, 1440 });
    tester.ask("music line-up", { { "tight", 0.25 }, { "pattern", "Fill" } });
    CHECK(music.getSong().patterns[1].tight == doctest::Approx(0.25f));
    tester.ask("music place", { { "pattern", "Fill" }, { "bar", 5 }, { "bars", 4 } });
    tester.ask("music part", { { "name", "Calm" }, { "bar", 1 }, { "bars", 4 } });
    tester.ask("music part", { { "name", "Fight" }, { "bar", 5 }, { "bars", 4 }, { "next", "stop" } });
    const Data shown = tester.ask("music show");
    CHECK(shown.get("parts").getCount() == 2);
    CHECK(shown.get("scale").getText() == "A minor");
    CHECK(shown.get("patterns").at(0).get("notes").get("Sky").getText() == "1 A3 2 80, 3 C4 2 60, 5 E4 4 80");
    tester.ask("music play", { { "part", "Fight" }, { "intensity", 0.2 } });
    music.step();
    CHECK(music.window.isPlaying());
    tester.ask("music go", { { "part", "Calm" }, { "when", "beat" } });
    tester.ask("music stop");
    music.step();
    CHECK(hasFailed(tester, "music put", { { "notes", "0 C4" } }, "a beat from 1"));
    CHECK(hasFailed(tester, "music set", { { "scale", "H blue" } }, "no scale"));
    CHECK(hasFailed(tester, "music part", { { "name", "Late" }, { "bar", 7 } }, "there already"));
    CHECK(hasFailed(tester, "music close", {}, "aren't saved"));
    for (int i = 0; i < 40 && !music.getDraft().getUndoName().empty(); i++)
    {
        tester.ask("music undo");
    }
    CHECK(music.getDraft().isSaved());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a song becomes a MIDI file and one again, and is put in a scene as music")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    MusicTester music(tester);
    tester.ask("music new", { { "name", TUNE }, { "from", "tavern" } });
    tester.frame(3);
    const music::Song first = music.getSong();
    tester.ask("music export", { { "path", "assets/editor_tests/Out.mid" } });
    tester.ask("asset open", { { "path", "assets/editor_tests/Out.mid" } });
    tester.frame(3);
    CHECK(tester.editor.getSongs().getShown()->path == "assets/editor_tests/Out.song");
    CHECK(music.getSong().tempo == doctest::Approx(first.tempo).epsilon(0.001));
    CHECK(music.getSong().instruments.size() == first.instruments.size());
    CHECK(music.getSong().countBars() >= first.countBars());
    tester.ask("scene new", { { "name", "assets/editor_tests/level.scene" }, { "flat", true } });
    tester.ask("asset place", { { "path", TUNE } });
    CHECK(tester.ask("object get", { { "object", "Tune" } }).write().find("\"Music\"") != std::string::npos);
    tester.ask("music close", { { "in", TUNE } });
    tester.ask("music close", { { "in", "assets/editor_tests/Out.song" } });
    CHECK(tester.editor.getSongs().getAll().empty());
    tester.frame(3);
    CHECK(core::getNumFailedAsserts() == 0);
}
