#include "EditorTester.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <string>
#include <thread>
#include <vector>

#include <core/Assert.h>
#include <editor/Drawings.h>
#include <editor/Editor.h>
#include <engine/Font.h>
#include <engine/LayeredPicture.h>
#include <engine/Storage.h>

#include "../libs/editor/src/PixelWindow.h"

using core::Data;
using editor::Artwork;
using editor::Dot;
using editor::EditorTester;
using engine::LayeredPicture;

namespace editor
{
    // The Pixel Editor, with a mouse that goes by the drawing's own pixels
    struct PixelTester
    {
        using Tool = PixelWindow::Tool;

        explicit PixelTester(EditorTester& owner) : tester(owner), window(static_cast<PixelWindow&>(*owner.editor.find(PixelWindow::TITLE))) {}

        Drawings::Drawing& getDrawing()
        {
            Drawings::Drawing* pDrawing = tester.editor.getDrawings().getShown();
            REQUIRE(pDrawing != nullptr);
            return *pDrawing;
        }
        Artwork& getArtwork() { return getDrawing().artwork; }

        // Where a pixel is on the screen
        ImVec2 find(Dot dot)
        {
            const ImGuiWindow* pCanvas = nullptr;
            for (const ImGuiWindow* pEach : ImGui::GetCurrentContext()->Windows)
            {
                pCanvas = std::string(pEach->Name).find("Pixel Editor/##canvas") != std::string::npos ? pEach : pCanvas;
            }
            REQUIRE(pCanvas != nullptr);
            const PixelWindow::Spread spread = window.findSpread(getDrawing(), pCanvas->Pos, pCanvas->Size);
            const ImVec2 corner = spread.show(dot);
            return { corner.x + spread.zoom * 0.5f, corner.y + spread.zoom * 0.5f };
        }

        void draw(Tool tool, Dot from, Dot to)
        {
            window.mTool = tool;
            tester.drag(find(from), find(to));
        }
        void click(Tool tool, Dot at)
        {
            window.mTool = tool;
            tester.click(find(at));
        }
        void setColor(engine::Color color) { window.mFront = color; }
        engine::Color getFront() const { return window.mFront; }
        void setFilled(bool isFilled) { window.mIsFilled = isFilled; }
        Tool getTool() const { return window.mTool; }

        static int findFrame(const Artwork::Picture& picture, const Artwork::Picture::Tag& move, double seconds) { return PixelWindow::findFrame(picture, move, seconds); }

        EditorTester& tester;
        PixelWindow& window;
    };
}

using editor::PixelTester;

namespace
{
    constexpr engine::Color ORANGE = { 240, 120, 40, 255 };
    constexpr const char* FOX = "assets/editor_tests/Fox.aseprite";

    bool isOrange(engine::Color color)
    {
        return color.r == ORANGE.r && color.g == ORANGE.g && color.b == ORANGE.b && color.a == ORANGE.a;
    }

    // Takes away what's copied beside the built games as well
    struct PixelCleaner
    {
        PixelCleaner() { clean(); }
        ~PixelCleaner() { clean(); }
        PixelCleaner(const PixelCleaner&) = delete;
        PixelCleaner& operator=(const PixelCleaner&) = delete;
        static void clean()
        {
            std::error_code error;
            for (const char* pName : { "drawings/Shopkeeper.aseprite", "prefabs/Shopkeeper.prefab", "prefabs/Coin.prefab" })
            {
                std::filesystem::remove(std::string("assets/") + pName, error);
                std::filesystem::remove(std::string("assets/") + pName + ".import", error);
            }
            std::filesystem::remove("assets/drawings", error); // Only when there's nothing in them
            std::filesystem::remove("assets/prefabs", error);
        }
        SceneCleaner scenes{};
    };

    std::string findFile(const std::string& path)
    {
        return std::string(FOLDER) + "/" + path;
    }

    LayeredPicture readFile(const std::string& path)
    {
        const core::Result<LayeredPicture> read = LayeredPicture::read(findFile(path));
        INFO(read.getError());
        REQUIRE(read.isOk());
        return read.getValue();
    }

    void makeFox(EditorTester& tester, const char* pSize = "16x16")
    {
        tester.ask("drawing new", { { "name", FOX }, { "size", pSize }, { "as", "character" }, { "view", "side" } });
        tester.frame(4);
    }

    void writeFile(const std::string& path, const LayeredPicture& picture)
    {
        const std::vector<unsigned char> bytes = picture.write();
        REQUIRE(engine::writeText(findFile(path), std::string(bytes.begin(), bytes.end())));
    }

    // As once a frame, until what was started is done
    void settle(EditorTester& tester)
    {
        editor::Editor& editor = tester.editor;
        const auto isWhole = [&editor]()
        {
            const std::vector<editor::Thing>& things = editor.getLibrary().getThings();
            const std::vector<editor::ProjectFiles::Entry>& files = editor.getFiles().getAll();
            const bool isBusy = std::any_of(files.begin(), files.end(), [&editor](const editor::ProjectFiles::Entry& entry) { return editor.getImporter().isBusy(entry.path); });
            return !isBusy && std::all_of(things.begin(), things.end(), [](const editor::Thing& thing) { return thing.isWhole; });
        };
        for (int i = 0; i < 5000 && (i < 10 || !isWhole() || tester.isBusy()); i++)
        {
            tester.finish();
            editor.getImporter().update(1.0f);
            editor.getLibrary().update();
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        editor.getLibrary().readAll();
        CHECK(isWhole());
    }

    bool hasFailed(EditorTester& tester, const std::string& command, const std::vector<std::pair<std::string, Data>>& values, const std::string& about)
    {
        const core::Result<Data> told = tester.tryTo(command, values);
        INFO(told.getError());
        CHECK(told.getError().find(about) != std::string::npos);
        return !told.isOk();
    }
}

TEST_CASE("an artist draws a character that walks with the mouse, and saves it")
{
    core::resetFailedAsserts();
    const PixelCleaner cleaner;
    EditorTester tester;
    makeFox(tester);
    PixelTester pixels(tester);
    pixels.setColor(ORANGE);
    pixels.setFilled(true);
    pixels.draw(PixelTester::Tool::BOX, { 4, 4 }, { 11, 9 });
    CHECK(isOrange(pixels.getArtwork().getColor({ 4, 4 })));
    CHECK(isOrange(pixels.getArtwork().getColor({ 11, 9 })));
    CHECK(pixels.getArtwork().getColor({ 12, 9 }).a == 0);
    pixels.draw(PixelTester::Tool::PENCIL, { 5, 10 }, { 5, 13 });
    CHECK(isOrange(pixels.getArtwork().getColor({ 5, 13 })));
    pixels.draw(PixelTester::Tool::ERASER, { 5, 13 }, { 5, 12 });
    CHECK(pixels.getArtwork().getColor({ 5, 13 }).a == 0);
    tester.key(ImGuiKey_Z, ImGuiMod_Ctrl);
    CHECK(isOrange(pixels.getArtwork().getColor({ 5, 13 })));
    pixels.click(PixelTester::Tool::PICK, { 0, 0 });
    CHECK(pixels.getFront().a == 0);
    pixels.click(PixelTester::Tool::PICK, { 6, 6 });
    CHECK(isOrange(pixels.getFront()));
    CHECK(pixels.getArtwork().addFrame(true).isOk());
    tester.frame(2);
    pixels.draw(PixelTester::Tool::LINE, { 9, 10 }, { 12, 13 });
    CHECK(pixels.getArtwork().addMove("walk", 0, 1).isOk());
    CHECK_FALSE(pixels.getArtwork().isSaved());
    tester.key(ImGuiKey_S, ImGuiMod_Ctrl);
    CHECK(pixels.getArtwork().isSaved());

    const LayeredPicture saved = readFile(FOX);
    REQUIRE(saved.frames.size() == 2);
    REQUIRE(saved.tags.size() == 1);
    CHECK(saved.tags.front().name == "walk");
    CHECK(saved.mix(0).getPixel(12, 13).a == 0);
    CHECK(isOrange(saved.mix(1).getPixel(12, 13)));
    CHECK(tester.editor.getImporter().getChoices(FOX).kinds == std::vector<std::string>{ "character" });
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("pixels are selected, moved, copied and picked with the mouse and keys")
{
    core::resetFailedAsserts();
    const PixelCleaner cleaner;
    EditorTester tester;
    makeFox(tester);
    PixelTester pixels(tester);
    pixels.setColor(ORANGE);
    pixels.setFilled(true);
    pixels.draw(PixelTester::Tool::BOX, { 2, 2 }, { 4, 4 });
    pixels.draw(PixelTester::Tool::SELECT, { 2, 2 }, { 3, 3 });
    CHECK(pixels.getArtwork().hasSelected());
    pixels.draw(PixelTester::Tool::SELECT, { 2, 2 }, { 9, 9 }); // By what's selected
    CHECK(isOrange(pixels.getArtwork().getColor({ 9, 9 })));
    CHECK(pixels.getArtwork().getColor({ 2, 2 }).a == 0);
    CHECK(isOrange(pixels.getArtwork().getColor({ 4, 4 })));
    tester.key(ImGuiKey_RightArrow);
    CHECK(isOrange(pixels.getArtwork().getColor({ 11, 9 })));
    tester.key(ImGuiKey_C, ImGuiMod_Ctrl);
    tester.key(ImGuiKey_Delete);
    CHECK(pixels.getArtwork().getColor({ 11, 9 }).a == 0);
    tester.key(ImGuiKey_V, ImGuiMod_Ctrl);
    CHECK(isOrange(pixels.getArtwork().getColor({ 11, 9 })));
    CHECK(pixels.getTool() == PixelTester::Tool::MOVE);
    tester.key(ImGuiKey_Escape);
    CHECK_FALSE(pixels.getArtwork().hasSelected());
    tester.key(ImGuiKey_B);
    CHECK(pixels.getTool() == PixelTester::Tool::PENCIL);
    pixels.click(PixelTester::Tool::WAND, { 4, 4 });
    CHECK(pixels.getArtwork().hasSelected());
    pixels.draw(PixelTester::Tool::LINE, { 0, 15 }, { 15, 15 }); // Outside of what's selected
    CHECK(pixels.getArtwork().getColor({ 8, 15 }).a == 0);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a new drawing is asked about in the window, and can be what something looks like")
{
    core::resetFailedAsserts();
    const PixelCleaner cleaner;
    EditorTester tester;
    const std::string thing = tester.ask("thing new", { { "name", "Shopkeeper" }, { "as", "character" }, { "view", "side" } }).getText();
    tester.ask("drawing start", { { "name", "Shopkeeper" }, { "for", thing } });
    tester.frame(8);
    CHECK(ImGui::GetCurrentContext()->OpenPopupStack.Size == 1);
    tester.key(ImGuiKey_Enter);
    tester.frame(4);
    REQUIRE(tester.editor.getDrawings().getShown() != nullptr);
    const std::string path = tester.editor.getDrawings().getShown()->path;
    CHECK(path == "assets/drawings/Shopkeeper.aseprite");
    settle(tester);
    CHECK(hasFailed(tester, "drawing new", { { "name", "Nobody" }, { "for", "Nobody" } }, "Library"));
    CHECK_FALSE(std::filesystem::exists(findFile("assets/drawings/Nobody.aseprite")));
    CHECK(engine::readText(findFile(thing)).find(path) != std::string::npos);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("layers, frames, moves and colours are worked on with commands")
{
    core::resetFailedAsserts();
    const PixelCleaner cleaner;
    EditorTester tester;
    makeFox(tester, "8x4");
    tester.ask("drawing write", { { "rows", "aa../.b.." }, { "colors", "a=#ff0000,b=#0000ff" }, { "at", "1,1" } });
    Data shown = tester.ask("drawing show");
    REQUIRE(shown.get("rows").getCount() == 4);
    CHECK(shown.get("rows").at(1).getText() == ".aa.....");
    CHECK(shown.get("rows").at(2).getText() == "..b.....");
    tester.ask("drawing layer", { { "what", "add" }, { "name", "Hat" } });
    tester.ask("drawing paint", { { "what", "line" }, { "at", "0,0 7,0" }, { "color", "#00ff00" } });
    CHECK(tester.ask("drawing show").get("rows").at(0).getText() == "aaaaaaaa");
    tester.ask("drawing layer", { { "what", "hide" }, { "layer", "Hat" } });
    CHECK(tester.ask("drawing show").get("rows").at(0).getText() == "........");
    tester.ask("drawing layer", { { "what", "show" }, { "layer", "Hat" } });
    tester.ask("drawing frame", { { "what", "copy" } });
    tester.ask("drawing nudge", { { "by", "0,1" } });
    tester.ask("drawing move", { { "what", "add" }, { "name", "walk" }, { "from", (std::int64_t)1 }, { "to", (std::int64_t)2 } });
    shown = tester.ask("drawing list");
    REQUIRE(shown.getCount() == 1);
    CHECK(shown.at(0).get("frames").getWhole() == 2);
    CHECK(shown.at(0).get("moves").at(0).get("name").getText() == "walk");
    CHECK(shown.at(0).get("layers").getCount() == 2);
    tester.ask("drawing recolor", { { "from", "#00ff00" }, { "to", "#ffffff" } });
    CHECK(tester.ask("drawing show", { { "frame", (std::int64_t)1 } }).get("colors").get("a").getText() == engine::writeColor(engine::WHITE));
    tester.ask("drawing undo");
    CHECK(tester.ask("drawing show", { { "frame", (std::int64_t)1 } }).get("colors").get("a").getText() != engine::writeColor(engine::WHITE));

    const std::string sheet = findFile("sheet.png");
    tester.ask("drawing export", { { "path", sheet }, { "all", true }, { "scale", (std::int64_t)2 } });
    const engine::Image exported(sheet);
    CHECK(exported.getWidth() == 32);
    CHECK(exported.getHeight() == 8);
    CHECK(hasFailed(tester, "drawing paint", { { "what", "line" }, { "at", "zero" }, { "color", "#00ff00" } }, "such as"));
    CHECK(hasFailed(tester, "drawing paint", { { "what", "dots" }, { "at", "1,1" }, { "color", "greenish" } }, "colour"));
    CHECK(hasFailed(tester, "drawing choose", { { "frame", (std::int64_t)9 } }, "frame"));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("nothing drawn is lost when another program saves the same file")
{
    core::resetFailedAsserts();
    const PixelCleaner cleaner;
    EditorTester tester;
    makeFox(tester, "8x8");
    PixelTester pixels(tester);
    LayeredPicture other(8, 8);
    other.layers.front().name = "Theirs";
    writeFile(FOX, other);
    tester.editor.getDrawings().noteChanged({ FOX });
    CHECK(pixels.getArtwork().getChosenLayer().name == "Theirs"); // As nothing was drawn here
    CHECK(pixels.getArtwork().isSaved());

    tester.ask("drawing paint", { { "what", "dots" }, { "at", "3,3" }, { "color", "#ff0000" } });
    other.layers.front().name = "Again";
    writeFile(FOX, other);
    tester.editor.getDrawings().noteChanged({ FOX });
    tester.frame(3);
    CHECK(pixels.getDrawing().isChangedElsewhere);
    CHECK(pixels.getArtwork().getColor({ 3, 3 }).r == 255);
    CHECK(tester.editor.getDrawings().takeOther(pixels.getDrawing()).isOk());
    CHECK(pixels.getArtwork().getChosenLayer().name == "Again");
    CHECK(pixels.getArtwork().getColor({ 3, 3 }).a == 0);
    CHECK(pixels.getArtwork().undo()); // What was drawn is still there to go back to
    CHECK(pixels.getArtwork().getColor({ 3, 3 }).r == 255);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("drawings go along with their files, and unsaved ones are asked about")
{
    core::resetFailedAsserts();
    const PixelCleaner cleaner;
    EditorTester tester;
    makeFox(tester, "8x8");
    tester.ask("drawing paint", { { "what", "dots" }, { "at", "3,3" }, { "color", "#ff0000" } });
    CHECK(hasFailed(tester, "asset delete", { { "path", FOX } }, "aren't saved"));
    CHECK(hasFailed(tester, "drawing close", {}, "saved"));
    const editor::Command* pQuit = tester.editor.getCommands().find("editor quit");
    REQUIRE(pQuit != nullptr);
    CHECK(tester.findLosses(*pQuit, Data::makeGroup()).find("Fox.aseprite") != std::string::npos);
    const std::string moved = "assets/editor_tests/Vixen.aseprite";
    tester.ask("asset move", { { "path", FOX }, { "to", moved } });
    CHECK(tester.editor.getDrawings().find(moved) != nullptr);
    tester.ask("drawing save", { { "all", true } });
    CHECK(tester.findLosses(*pQuit, Data::makeGroup()).empty());
    CHECK(readFile(moved).mix(0).getPixel(3, 3).r == 255);
    tester.ask("asset delete", { { "path", moved } });
    CHECK(tester.editor.getDrawings().getAll().empty());
    tester.frame(3);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a plain picture becomes one with layers wherever it's used")
{
    core::resetFailedAsserts();
    const PixelCleaner cleaner;
    EditorTester tester;
    const std::string plain = "assets/editor_tests/coin.png";
    engine::Image coin(4, 4, ORANGE);
    REQUIRE(coin.save(findFile(plain)));
    const std::string prefab = tester.ask("thing new", { { "name", "Coin" }, { "as", "interactable" }, { "view", "side" } }).getText();
    (void)tester.editor.getFiles().lookAgain();
    settle(tester);
    Data given = Data::makeGroup();
    given.set("name", prefab);
    given.set("part", "looks");
    given.set("what", plain);
    tester.editor.use("thing add", given);
    settle(tester);
    REQUIRE(engine::readText(findFile(prefab)).find(plain) != std::string::npos);
    tester.ask("drawing open", { { "path", plain } });
    tester.ask("drawing paint", { { "what", "dots" }, { "at", "0,0" }, { "color", "none" } });
    tester.ask("drawing save");
    CHECK(engine::Image(findFile(plain)).getPixel(0, 0).a == 0);
    tester.ask("drawing layer", { { "what", "add" } });
    CHECK(hasFailed(tester, "drawing save", {}, "drawing convert"));
    tester.ask("drawing convert");
    const std::string layered = "assets/editor_tests/coin.aseprite";
    CHECK(readFile(layered).layers.size() == 2);
    CHECK(isOrange(readFile(layered).mix(0).getPixel(1, 1)));
    CHECK_FALSE(std::filesystem::exists(findFile(plain)));
    CHECK(engine::readText(findFile(prefab)).find(layered) != std::string::npos);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("moves play forwards, backwards and there and back")
{
    core::resetFailedAsserts();
    using Tag = LayeredPicture::Tag;
    LayeredPicture picture(4, 4);
    picture.frames.resize(4);
    std::for_each(picture.frames.begin(), picture.frames.end(), [](LayeredPicture::Frame& frame) { frame.milliseconds = 100; });
    const auto list = [&picture](Tag::Direction direction)
    {
        std::string frames;
        for (int i = 0; i < 6; i++)
        {
            frames += std::to_string(PixelTester::findFrame(picture, { .from = 1, .to = 3, .direction = direction }, 0.05 + 0.1 * (double)i));
        }
        return frames;
    };
    CHECK(list(Tag::Direction::FORWARD) == "123123");
    CHECK(list(Tag::Direction::REVERSE) == "321321");
    CHECK(list(Tag::Direction::PINGPONG) == "123212");
    CHECK(list(Tag::Direction::PINGPONG_REVERSE) == "321232");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("only what a stroke touches has to be mixed again")
{
    core::resetFailedAsserts();
    LayeredPicture picture(24, 24);
    Artwork artwork(picture);
    CHECK(artwork.showStroke(editor::drawOval({ 4, 4 }, { 19, 15 }, true), { .color = ORANGE }).isOk());
    artwork.keep("Oval");
    artwork.addLayer({});
    engine::Image mixed = artwork.getPicture().mix(0);
    int version = artwork.getVersion();
    const auto check = [&artwork, &mixed, &version](bool isSmall)
    {
        const LayeredPicture::Part part = artwork.findChanged(version);
        CHECK((part.width * part.height < 24 * 24) == isSmall);
        artwork.getPicture().mixPart(mixed, 0, part);
        version = artwork.getVersion();
        const engine::Image whole = artwork.getPicture().mix(0);
        CHECK(std::equal(whole.getPixels().begin(), whole.getPixels().end(), mixed.getPixels().begin(), [](engine::Color a, engine::Color b) { return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a; }));
    };
    const std::vector<editor::Brush> brushes = { { .color = { 0, 0, 255, 255 } }, { .color = { 0, 0, 255, 120 }, .size = 4, .isRound = true, .isMirroredAcross = true }, { .color = engine::BLANK, .size = 3, .isMirroredAcross = true, .isMirroredDown = true } };
    for (const editor::Brush& brush : brushes)
    {
        for (const Dot to : { Dot{ 3, 2 }, Dot{ 9, 5 }, Dot{ -4, 1 } }) // Each instead of the one before
        {
            CHECK(artwork.showStroke(editor::drawLine({ 1, 1 }, to), brush).isOk());
            check(!brush.isMirroredDown); // Which reaches from edge to edge
        }
        artwork.keep("Line");
        check(true);
        CHECK(artwork.showStroke({ { 20, 20 } }, brush).isOk());
        artwork.drop();
        check(false);
        CHECK(artwork.undo());
        CHECK(artwork.redo());
        CHECK(artwork.showStroke({ { 2, 20 } }, brush).isOk()); // Two changes since it was last seen
        check(false);
        artwork.drop();
        check(false);
    }
    CHECK(artwork.undo());
    check(false);
    CHECK(core::getNumFailedAsserts() == 0);
}
