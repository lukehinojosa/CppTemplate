#include "EditorTester.h"

#include <doctest/doctest.h>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <string>
#include <thread>
#include <vector>

#include <core/Assert.h>
#include <editor/FileGuess.h>
#include <editor/Originals.h>
#include <editor/Preparer.h>
#include <editor/ProjectFiles.h>
#include <engine/FileChoices.h>
#include <engine/Storage.h>
#include <engine/Texture.h>
#include <objects/Body.h>
#include <objects/Character.h>
#include <objects/Sprite.h>

#include "../libs/editor/src/Files.h"
#include "AsepriteWriter.h"

using core::Data;
using editor::FileFacts;
using editor::Originals;
using editor::Preparer;
using editor::ProjectFiles;
using engine::FileChoices;

namespace
{
    constexpr const char* OUTSIDE = "editor_import_tests"; // Where an artist keeps their own

    struct OutsideCleaner
    {
        OutsideCleaner() { clean(); }
        ~OutsideCleaner() { clean(); }
        OutsideCleaner(const OutsideCleaner&) = delete;
        OutsideCleaner& operator=(const OutsideCleaner&) = delete;
        static void clean()
        {
            std::error_code error;
            std::filesystem::remove_all(OUTSIDE, error);
        }
        SceneCleaner scenes;
    };

    std::string findSource(const std::string& path)
    {
        return std::string(FOLDER) + "/" + path;
    }

    std::string findAsset(const std::string& name)
    {
        return std::string(TEST_ASSETS) + "/" + name;
    }

    std::string findOutside(const std::string& name)
    {
        return std::string(OUTSIDE) + "/" + name;
    }

    void writeFile(const std::string& path, const std::string& text)
    {
        REQUIRE(engine::writeText(path, text));
    }

    [[nodiscard]] bool isThere(const std::string& path)
    {
        std::error_code error;
        return std::filesystem::exists(path, error);
    }

    // Later than it was, however coarse the clock of files is
    void age(const std::string& path, int seconds)
    {
        std::error_code error;
        std::filesystem::last_write_time(path, std::filesystem::last_write_time(path) + std::chrono::seconds(seconds), error);
        REQUIRE_FALSE(error);
    }

    // A walk of two frames and a jump of one, in one colour
    void drawHero(const std::string& path, unsigned char red)
    {
        const AsepriteWriter::Bytes pixel = { red, 40, 40, 255 };
        AsepriteWriter::Bytes pixels;
        for (int i = 0; i < 4 * 6; i++)
        {
            pixels.insert(pixels.end(), pixel.begin(), pixel.end());
        }
        AsepriteWriter writer(8, 8, 32);
        for (int i = 0; i < 3; i++)
        {
            writer.startFrame(100);
            if (i == 0)
            {
                writer.addLayer("body", 1);
                writer.addTag("walk", 0, 1, 0);
                writer.addTag("jump", 2, 2, 0);
            }
            writer.addCel(0, i, 1, 4, 6, pixels);
        }
        const AsepriteWriter::Bytes bytes = writer.write();
        std::error_code error;
        std::filesystem::create_directories(std::filesystem::path(path).parent_path(), error);
        std::ofstream(path, std::ios::binary).write((const char*)bytes.data(), (std::streamsize)bytes.size());
    }

    // Until it's done with whatever it was given
    void settle(editor::Editor& editor, const std::string& path)
    {
        for (int i = 0; i < 500 && (i < 3 || editor.getImporter().isBusy(path)); i++)
        {
            editor.getImporter().update(1.0f);
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        CHECK_FALSE(editor.getImporter().isBusy(path));
    }

    FileChoices guess(FileFacts::Sort sort, const std::string& path, std::vector<FileFacts::Move> moves = {})
    {
        FileFacts facts;
        facts.sort = sort;
        facts.moves = std::move(moves);
        return editor::guessChoices(facts, path);
    }
}

TEST_CASE("what a file is gets guessed from its name, its moves and its folder")
{
    using Sort = FileFacts::Sort;
    CHECK(guess(Sort::PICTURE, "assets/ButtonBack.png").kinds == std::vector<std::string>{ "ui" });
    CHECK(guess(Sort::PICTURE, "assets/ButtonBack.png").view == "menu");
    CHECK(guess(Sort::PICTURE, "assets/hero.aseprite", { { "walk", 6, 0.6f }, { "jump", 2, 0.2f } }).kinds == std::vector<std::string>{ "player" });
    CHECK(guess(Sort::PICTURE, "assets/hero.aseprite", { { "walk", 6, 0.6f }, { "jump", 2, 0.2f } }).view == "side");
    CHECK(guess(Sort::PICTURE, "assets/bob.aseprite", { { "walk_down", 6, 0.6f }, { "walk_up", 6, 0.6f } }).kinds == std::vector<std::string>{ "character" });
    CHECK(guess(Sort::PICTURE, "assets/bob.aseprite", { { "walk_down", 6, 0.6f }, { "walk_up", 6, 0.6f } }).view == "top-down");
    CHECK(guess(Sort::PICTURE, "assets/effects/a1.png").kinds == std::vector<std::string>{ "effect" });
    CHECK(guess(Sort::MODEL, "assets/old_chest.blend").kinds == std::vector<std::string>{ "interactable" });
    CHECK(guess(Sort::MODEL, "assets/old_chest.blend").view == "3d");
    CHECK(guess(Sort::MODEL, "assets/old_chest.blend").body == "still");
    CHECK(guess(Sort::SOUND, "assets/thing.wav").kinds == std::vector<std::string>{ "other" });
    CHECK(guess(Sort::SOUND, "assets/thing.wav").view.empty());

    // The rest of a project says how a game is seen
    FileFacts facts;
    facts.sort = Sort::PICTURE;
    const std::vector<FileChoices> others = { { .kinds = { "environment" }, .view = "top-down" }, { .kinds = { "ui" }, .view = "menu" }, { .kinds = { "ui" }, .view = "menu" } };
    CHECK(editor::guessChoices(facts, "assets/thing.png", others).view == "top-down");
    CHECK(editor::describeChoices(others.front()) == "Environment, top-down view");
    CHECK(editor::describeChoices(others.back()) == "UI");
    CHECK(editor::describeChoices({}).empty());
}

TEST_CASE("a drawing with tiles in its name is cut into them")
{
    FileFacts facts;
    facts.sort = FileFacts::Sort::PICTURE;
    facts.width = 128;
    facts.height = 96;
    facts.frameWidth = 64;
    CHECK(editor::guessChoices(facts, "assets/cave_tiles.png").tiles.width == 16);
    CHECK(editor::guessChoices(facts, "assets/cave_tiles.png").pixelsPerMetre == 16.0f);
    CHECK(editor::guessChoices(facts, "assets/cave_tiles.png").frameWidth == 0);
    CHECK(editor::guessChoices(facts, "assets/tileset 32x32.png").tiles.height == 32);
    CHECK_FALSE(editor::guessChoices(facts, "assets/cave.png").tiles.isAny());
    facts.width = 130;
    CHECK_FALSE(editor::guessChoices(facts, "assets/cave_tiles.png").tiles.isAny());
}

TEST_CASE("a person that was made in centimetres is as tall as a person")
{
    FileFacts facts;
    facts.sort = FileFacts::Sort::MODEL;
    facts.hasBones = true;
    facts.size = { 60.0f, 180.0f, 40.0f };
    CHECK(editor::guessChoices(facts, "assets/bob.fbx").scale == doctest::Approx(0.01f));
    CHECK(editor::guessChoices(facts, "assets/bob.fbx").body == "walks");
    facts.size = { 0.6f, 1.8f, 0.4f };
    CHECK(editor::guessChoices(facts, "assets/bob.fbx").scale == doctest::Approx(1.0f));
}

TEST_CASE("pixel art and the frames in a picture are recognised")
{
    engine::Image strip(64, 16, engine::BLANK);
    for (int i = 0; i < 4; i++)
    {
        strip.fillCircle(i * 16 + 8, 8, 5, engine::Color{ 200, 80, 40, 255 });
    }
    const FileFacts cut = FileFacts::readPicture(strip);
    CHECK(cut.isPixelArt);
    CHECK(cut.frameWidth == 16);
    CHECK(cut.frameHeight == 16);
    CHECK(cut.describe() == "Pixel art, 64 x 16 pixels.");

    engine::Image whole(64, 16, engine::BLANK);
    whole.fillCircle(32, 8, 7, engine::Color{ 200, 80, 40, 255 });
    CHECK(FileFacts::readPicture(whole).frameWidth == 0);

    engine::Image photo(100, 100, engine::BLACK);
    for (int i = 0; i < 100 * 100; i++)
    {
        photo.setPixel(i % 100, i / 100, engine::Color{ (unsigned char)(i % 251), (unsigned char)(i % 83), (unsigned char)(i % 7), 255 });
    }
    CHECK_FALSE(FileFacts::readPicture(photo).isPixelArt);
}

TEST_CASE("what's kept beside a file goes where it goes, and isn't listed")
{
    const OutsideCleaner cleaner;
    core::resetFailedAsserts();
    ProjectFiles files(std::string(FOLDER) + "/trash");
    writeFile(findSource(findAsset("chest.blend")), "chest");
    writeFile(findSource(findAsset("chest.blend1")), "older");
    writeFile(findSource(findAsset("chest.blend.glb")), "made");
    writeFile(findSource(findAsset("chest.blend.import")), "{}");
    writeFile(findSource(findAsset("lone.glb")), "own");
    files.setProject(FOLDER);
    CHECK(files.list(TEST_ASSETS).size() == 2);
    CHECK(engine::readText(findAsset("chest.blend.glb")) == "made"); // Beside the games as well
    CHECK(isThere(findAsset("chest.blend.import")));
    CHECK_FALSE(isThere(findAsset("chest.blend1")));

    REQUIRE(files.move(findAsset("chest.blend"), findAsset("deep/box.blend")).isOk());
    CHECK(isThere(findSource(findAsset("deep/box.blend.glb"))));
    CHECK(isThere(findSource(findAsset("deep/box.blend.import"))));
    CHECK_FALSE(isThere(findSource(findAsset("chest.blend.glb"))));
    CHECK_FALSE(isThere(findAsset("chest.blend.glb")));
    CHECK(isThere(findAsset("deep/box.blend.glb")));

    const core::Result<std::string> copied = files.copy(findAsset("deep/box.blend"));
    REQUIRE(copied.isOk());
    CHECK(isThere(findSource(copied.getValue() + ".glb")));
    REQUIRE(files.remove(findAsset("deep/box.blend")).isOk());
    CHECK_FALSE(isThere(findSource(findAsset("deep/box.blend.glb"))));
    CHECK_FALSE(isThere(findAsset("deep/box.blend.import")));
    CHECK(files.find(findAsset("lone.glb")) != nullptr);

    // A change to one is a change to the file
    (void)files.lookAgain();
    (void)files.lookAgain();
    writeFile(findSource(findAsset("lone.glb.import")), R"({"scale":2})");
    age(findSource(findAsset("lone.glb.import")), 5);
    CHECK(files.lookAgain().empty());
    CHECK(files.lookAgain() == std::vector<std::string>{ findAsset("lone.glb") });
    CHECK(isThere(findAsset("lone.glb.import")));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a file that's deleted while its choices are saved is no trouble")
{
    const OutsideCleaner cleaner;
    core::resetFailedAsserts();
    editor::EditorTester tester;
    drawHero(findOutside("hero.aseprite"), 200);
    const std::string made = tester.ask("asset import", { { "file", findOutside("hero.aseprite") }, { "folder", TEST_ASSETS } }).getText();
    settle(tester.editor, made);
    editor::Importer& importer = tester.editor.getImporter();
    const FileChoices choices = importer.getChoices(made);
    std::filesystem::remove(findSource(made)); // The editor only finds out as it writes them
    CHECK_FALSE(importer.choose(made, choices).isOk());
    CHECK_FALSE(importer.choose(made, choices).isOk());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a file follows its original until it's changed in both places")
{
    const OutsideCleaner cleaner;
    core::resetFailedAsserts();
    Originals originals;
    writeFile(findOutside("tree.png"), "one");
    originals.open(findOutside("kept.json"));
    originals.follow("assets/tree.png", findOutside("tree.png"));
    CHECK(originals.lookAgain().empty());
    age(findOutside("tree.png"), 5);
    CHECK(originals.lookAgain().empty()); // Something may still be writing it
    CHECK(originals.lookAgain() == std::vector<std::string>{ "assets/tree.png" });
    originals.noteCopied("assets/tree.png");
    CHECK(originals.lookAgain().empty());

    originals.noteMoved("assets", "assets/old");
    Originals again;
    again.open(findOutside("kept.json"));
    REQUIRE(again.find("assets/old/tree.png") != nullptr);
    CHECK(again.find("assets/old/tree.png")->from == findOutside("tree.png"));
    age(findOutside("tree.png"), 9); // As if it was saved while the editor was closed
    (void)again.lookAgain();
    CHECK(again.lookAgain().size() == 1);
    CHECK(again.stop("assets/old/tree.png"));
    CHECK_FALSE(again.stop("assets/old/tree.png"));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("an artist's save changes what's in the project")
{
    const OutsideCleaner cleaner;
    core::resetFailedAsserts();
    editor::EditorTester tester;
    drawHero(findOutside("hero.aseprite"), 200);
    const std::string made = tester.ask("asset import", { { "file", findOutside("hero.aseprite") }, { "folder", TEST_ASSETS } }).getText();
    REQUIRE(made == findAsset("hero.aseprite"));
    settle(tester.editor, made);
    const Data told = tester.ask("asset choose", { { "path", made } });
    CHECK(told.get("as").at(0).getText() == "player");
    CHECK(told.get("view").getText() == "side");
    CHECK(told.get("about").getText() == "Pixel art, with 2 moves.");
    CHECK(told.get("moves").at(1).getText() == "jump");
    CHECK_FALSE(told.get("smooth").getFlag(true));

    // What was chosen stays, whatever is drawn after that
    CHECK(tester.ask("asset choose", { { "path", made }, { "as", "Character, interactable" }, { "view", "top-down" } }).get("view").getText() == "top-down");
    drawHero(findOutside("hero.aseprite"), 90);
    age(findOutside("hero.aseprite"), 5);
    settle(tester.editor, made);
    CHECK(engine::Image(findSource(made)).getPixel(1, 2).r == 90);
    CHECK(engine::Image(made).getPixel(1, 2).r == 90); // For the game too
    CHECK(tester.ask("asset choose", { { "path", made } }).get("as").getCount() == 2);

    // Not when someone else has changed the project's
    drawHero(findSource(made), 10);
    drawHero(findOutside("hero.aseprite"), 60);
    age(findOutside("hero.aseprite"), 15);
    settle(tester.editor, made);
    CHECK(engine::Image(findSource(made)).getPixel(1, 2).r == 10);
    CHECK(tester.editor.getImporter().getOriginals().find(made) == nullptr);
    CHECK_FALSE(tester.tryTo("asset choose", { { "path", made }, { "as", "nonsense" } }).isOk());
    CHECK_FALSE(tester.tryTo("asset choose", { { "path", made }, { "view", "nowhere" } }).isOk());
    CHECK_FALSE(tester.tryTo("asset unfollow", { { "path", made } }).isOk());
    CHECK(tester.tryTo("asset follow", { { "path", made }, { "file", findOutside("hero.aseprite") } }).isOk());
    CHECK(engine::Image(findSource(made)).getPixel(1, 2).r == 60);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the Import window changes what's chosen as soon as it's clicked")
{
    const OutsideCleaner cleaner;
    core::resetFailedAsserts();
    editor::EditorTester tester;
    drawHero(findOutside("a/hero.aseprite"), 200);
    drawHero(findOutside("a/slime.aseprite"), 100);
    const std::string folder = tester.ask("asset import", { { "file", findOutside("a") }, { "folder", TEST_ASSETS } }).getText();
    settle(tester.editor, folder + "/hero.aseprite");
    settle(tester.editor, folder + "/slime.aseprite");
    CHECK(tester.editor.getImporter().getChoices(folder + "/slime.aseprite").kinds == std::vector<std::string>{ "character" });
    tester.editor.reviewImports({ folder });
    for (int i = 0; i < 4; i++)
    {
        tester.editor.find("Import")->onUpdate(0.1f);
        tester.frame();
    }
    CHECK(tester.editor.find("Import")->isOpen());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a drawing that's put in a scene stands there, moves and is solid without anything being set")
{
    const OutsideCleaner cleaner;
    core::resetFailedAsserts();
    editor::EditorTester tester;
    drawHero(findOutside("hero.aseprite"), 200);
    drawHero(findOutside("button.aseprite"), 200);
    const std::string hero = tester.ask("asset import", { { "file", findOutside("hero.aseprite") }, { "folder", TEST_ASSETS } }).getText();
    const std::string button = tester.ask("asset import", { { "file", findOutside("button.aseprite") }, { "folder", TEST_ASSETS } }).getText();
    settle(tester.editor, hero);
    settle(tester.editor, button);
    CHECK(tester.ask("asset choose", { { "path", hero } }).get("body").getText() == "walks");
    CHECK(tester.ask("asset choose", { { "path", hero }, { "height", 2.0 } }).get("height").getNumber() == doctest::Approx(2.0));
    CHECK(FileChoices::read(hero).pixelsPerMetre == doctest::Approx(4.0f));
    CHECK(tester.ask("asset animation", { { "path", hero }, { "move", "walk" }, { "name", "idle" }, { "marks", "step 0.1" } }).get("name").getText() == "idle");
    CHECK_FALSE(tester.tryTo("asset surface", { { "path", hero } }).isOk());

    REQUIRE(tester.ask("scene new", { { "name", "editor_test_yard" }, { "flat", true } }).getText() == "assets/editor_test_yard.scene");
    editor::Edits& edits = tester.editor.getEdits();
    const core::Result<objects::Id> side = edits.addFile(hero, {}, objects::World::AT_END, engine::Vector3{ 1.0f, 0.0f, 0.0f });
    REQUIRE(side.isOk());
    const objects::GameObject* pHero = edits.find(side.getValue());
    REQUIRE(pHero->get<objects::Sprite>() != nullptr);
    CHECK(pHero->get<objects::Sprite>()->move == "idle");
    REQUIRE(pHero->get<objects::Character>() != nullptr);
    CHECK(pHero->get<objects::Character>()->seenFrom == objects::SeenFrom::SIDE);
    CHECK(pHero->get<objects::Character>()->height == doctest::Approx(1.5f));
    CHECK(pHero->getPosition().y == doctest::Approx(0.0f));
    REQUIRE(tester.ask("asset choose", { { "path", hero }, { "view", "top-down" }, { "body", "moves" } }).get("body").getText() == "moves");
    const core::Result<objects::Id> above = edits.addFile(hero);
    REQUIRE(above.isOk());
    CHECK(edits.find(above.getValue())->get<objects::Sprite>()->isByFoot);
    CHECK(edits.find(above.getValue())->get<objects::Body>()->seenFrom == objects::SeenFrom::ABOVE);
    CHECK(edits.addComponent({ above.getValue() }, "Character").isOk());
    CHECK(edits.find(above.getValue())->get<objects::Character>()->seenFrom == objects::SeenFrom::ABOVE);
    CHECK(editor::makeStart(button)->components.front() == "Picture"); // As it's for a menu
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a picture that's cut into rows has a move for each")
{
    const OutsideCleaner cleaner;
    core::resetFailedAsserts();
    editor::EditorTester tester;
    engine::Image picture(32, 32, engine::BLANK);
    for (int i = 0; i < 4; i++)
    {
        picture.paste(engine::Image(8, 8, engine::WHITE), i % 2 * 16 + 4, i / 2 * 16 + 4);
    }
    std::filesystem::create_directories(OUTSIDE);
    REQUIRE(picture.save(findOutside("slime.png")));
    const std::string made = tester.ask("asset import", { { "file", findOutside("slime.png") }, { "folder", TEST_ASSETS } }).getText();
    settle(tester.editor, made);
    tester.ask("asset choose", { { "path", made }, { "frames", "16x16" }, { "rows", true } });
    settle(tester.editor, made);
    for (int i = 0; i < 500 && !tester.editor.getImporter().isKnown(made); i++)
    {
        tester.editor.getImporter().update(1.0f);
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    const Data moves = tester.ask("asset animation", { { "path", made } });
    REQUIRE(moves.getCount() == 2);
    CHECK(moves.at(1).get("name").getText() == "row 2");
    CHECK(tester.ask("asset animation", { { "path", made }, { "move", "row 2" }, { "name", "jump" }, { "round", false } }).get("name").getText() == "jump");
    tester.editor.reviewImports({ made });
    for (int i = 0; i < 4; i++)
    {
        tester.editor.find("Import")->onUpdate(0.1f);
        tester.frame();
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("files with a person's moves give them to the person, whichever comes first")
{
    const OutsideCleaner cleaner;
    core::resetFailedAsserts();
    editor::EditorTester tester;
    editor::Importer& importer = tester.editor.getImporter();
    for (const char* pName : { "person@walk.glb", "person.glb", "person@run.glb", "other.glb" })
    {
        writeFile(findOutside(pName), pName);
        settle(tester.editor, tester.ask("asset import", { { "file", findOutside(pName) }, { "folder", TEST_ASSETS } }).getText());
    }
    const std::string person = findAsset("person.glb");
    CHECK(importer.getChoices(person).movesFrom == std::vector<std::string>{ findAsset("person@walk.glb"), findAsset("person@run.glb") });
    CHECK(importer.getChoices(findAsset("other.glb")).movesFrom.empty());
    REQUIRE(importer.giveMoves(findAsset("person@run.glb"), findAsset("other.glb")).isOk());
    CHECK_FALSE(importer.giveMoves(person, person).isOk());
    CHECK_FALSE(importer.giveMoves(findAsset("nobody.glb"), person).isOk());

    // What was changed isn't guessed again, and follows files as they move
    FileChoices choices = importer.getChoices(person);
    choices.changeMove("Take 001").name = "walk";
    choices.changeSurface("skin").picture = findAsset("skins/red.png");
    REQUIRE(importer.choose(person, choices).isOk());
    CHECK(importer.guess(person).findMove("Take 001")->name == "walk");
    writeFile(findSource(findAsset("skins/red.png")), "red");
    (void)tester.editor.getFiles().lookAgain();
    CHECK(tester.editor.getFiles().findUses({ findAsset("skins/red.png") }).size() == 1);
    REQUIRE(tester.editor.getFiles().move(findAsset("skins"), findAsset("looks")).isOk());
    REQUIRE(tester.editor.getFiles().move(findAsset("person@run.glb"), findAsset("person@sprint.glb")).isOk());
    const FileChoices moved = FileChoices::read(findSource(person));
    REQUIRE(moved.findSurface("skin") != nullptr);
    CHECK(moved.findSurface("skin")->picture == std::optional<std::string>(findAsset("looks/red.png")));
    CHECK(moved.movesFrom.back() == findAsset("person@sprint.glb"));
    CHECK(FileChoices::read(person).movesFrom.back() == findAsset("person@sprint.glb")); // For games too
    CHECK_FALSE(tester.tryTo("asset surface", { { "path", person } }).isOk()); // Nothing can read it without a window
    CHECK_FALSE(tester.tryTo("asset animation", { { "path", findAsset("skins/red.png") } }).isOk());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a model's moves are listed as they were chosen, and one of them is what it does at first")
{
    core::resetFailedAsserts();
    FileFacts facts;
    facts.sort = FileFacts::Sort::MODEL;
    facts.moves = { { .name = "Take 001", .seconds = 2.0f, .from = "Take 001", .marks = { { 1.0f, "footstep" } } }, { .name = "jump", .seconds = 1.0f, .from = "jump" } };
    FileChoices choices;
    engine::MoveChoices& walk = choices.changeMove("Take 001");
    walk.name = "walk";
    walk.speed = 2.0f;
    choices.changeMove("jump").goesRound = false;
    const std::vector<FileFacts::Move> moves = facts.listMoves(choices);
    CHECK(moves[0].name == "walk");
    CHECK(moves[0].seconds == doctest::Approx(1.0f));
    CHECK(moves[0].marks[0].seconds == doctest::Approx(0.5f));
    CHECK_FALSE(moves[1].goesRound);

    engine::Skeleton skeleton;
    REQUIRE(skeleton.addBone("hips", -1, {}) == 0);
    const std::vector<engine::BonePlace> still(2);
    CHECK(editor::guessMove(skeleton).empty());
    const int first = skeleton.addAnimation("walk", 1.0f, still);
    skeleton.setGoesRound(first, true);
    CHECK(editor::guessMove(skeleton) == "walk");
    REQUIRE(skeleton.addAnimation("Idle_02", 1.0f, still) == 1);
    CHECK(editor::guessMove(skeleton) == "Idle_02");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("Blender's versions are told apart, and only what changed is prepared")
{
    const OutsideCleaner cleaner;
    CHECK(Preparer::readVersion("Blender 4.4") == std::optional<float>(4.4f));
    CHECK_FALSE(Preparer::readVersion("Blender").has_value());
    CHECK_FALSE(Preparer::readVersion("Something 4.4").has_value());
    const std::string file = findOutside("chest.blend");
    writeFile(file, "one");
    CHECK(Preparer::isNeeded(file));
    writeFile(file + ".glb", "made");
    CHECK(Preparer::isNeeded(file));
    FileChoices choices;
    choices.preparedFrom = editor::describeContents(file);
    writeFile(FileChoices::findFile(file), choices.write().write());
    CHECK_FALSE(Preparer::isNeeded(file));
    writeFile(file, "two");
    CHECK(Preparer::isNeeded(file));
    CHECK_FALSE(Preparer::isNeeded(findOutside("tree.png")));
}
