#include <doctest/doctest.h>

#include <algorithm>
#include <string>
#include <vector>

#include <editor/Artwork.h>
#include <editor/Strokes.h>

namespace
{
    using editor::Artwork;
    using editor::Brush;
    using editor::Mask;
    using editor::Dot;

    constexpr engine::Color RED = { 200, 20, 30, 255 };
    constexpr engine::Color BLUE = { 20, 40, 210, 255 };

    // Whichever pixels of a frame are drawn, as rows of text
    std::string show(const Artwork& artwork, int frame = -1)
    {
        const engine::Image picture = artwork.getPicture().mix((std::size_t)(frame < 0 ? artwork.getFrame() : frame), true);
        std::string text;
        for (int y = 0; y < picture.getHeight(); y++)
        {
            for (int x = 0; x < picture.getWidth(); x++)
            {
                const engine::Color color = picture.getPixel(x, y);
                text += color.a == 0 ? '.' : color.r > color.b ? 'r' : 'b';
            }
            text += y + 1 < picture.getHeight() ? "|" : "";
        }
        return text;
    }

    Artwork make(int width, int height)
    {
        return Artwork(engine::LayeredPicture(width, height));
    }

    void draw(Artwork& artwork, const std::vector<Dot>& dots, const Brush& brush = { .color = RED })
    {
        REQUIRE(artwork.showStroke(dots, brush).isOk());
        artwork.keep("Draw");
    }

    // Has to be there, and be saved and read again without a change
    void checkFile(const Artwork& artwork)
    {
        const std::vector<unsigned char> bytes = artwork.getPicture().write();
        const core::Result<engine::LayeredPicture> read = engine::LayeredPicture::read(bytes);
        REQUIRE(read.isOk());
        const Artwork again(read.getValue());
        REQUIRE(read.getValue().frames.size() == artwork.getPicture().frames.size());
        for (int i = 0; i < (int)read.getValue().frames.size(); i++)
        {
            CHECK(show(again, i) == show(artwork, i));
        }
    }
}

TEST_CASE("Lines, boxes and ovals have the pixels that they should")
{
    CHECK(editor::drawLine({ 0, 0 }, { 3, 1 }).size() == 4);
    CHECK(editor::drawLine({ 2, 2 }, { 2, 2 }) == std::vector<Dot>{ { 2, 2 } });
    std::vector<Dot> back = editor::drawLine({ 5, 2 }, { 0, 0 });
    std::reverse(back.begin(), back.end());
    CHECK(back == editor::drawLine({ 0, 0 }, { 5, 2 }));
    Artwork artwork = make(5, 5);
    draw(artwork, editor::drawBox({ 4, 3 }, { 1, 1 }, false));
    CHECK(show(artwork) == ".....|.rrrr|.r..r|.rrrr|.....");
    artwork = make(5, 5);
    draw(artwork, editor::drawOval({ 0, 0 }, { 4, 4 }, false));
    CHECK(show(artwork) == ".rrr.|r...r|r...r|r...r|.rrr.");
    CHECK(editor::makeEven({ 2, 2 }, { 5, 1 }) == Dot{ 5, -1 });
    CHECK(editor::makeStraight({ 0, 0 }, { 9, 2 }) == Dot{ 9, 0 });
    CHECK(editor::makeStraight({ 0, 0 }, { 5, 4 }) == Dot{ 5, 5 });
}

TEST_CASE("A path that's followed can have clean corners")
{
    const std::vector<Dot> steps = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 2, 1 }, { 2, 2 } };
    CHECK(editor::followPath(steps, false).size() == 5);
    CHECK(editor::followPath(steps, true) == std::vector<Dot>{ { 0, 0 }, { 1, 1 }, { 2, 2 } });
    CHECK(editor::followPath({ { 0, 0 }, { 4, 0 } }, true).size() == 5); // Straight on, so there's no corner
    CHECK(editor::followPath({ { 3, 3 } }, true).size() == 1);
}

TEST_CASE("Drawing goes one step at a time, and back")
{
    Artwork artwork = make(4, 2);
    CHECK(artwork.isSaved());
    CHECK_FALSE(artwork.undo());
    draw(artwork, { { 0, 0 } });
    draw(artwork, { { 1, 1 } }, { .color = BLUE });
    CHECK(show(artwork) == "r...|.b..");
    CHECK_FALSE(artwork.isSaved());
    artwork.noteSaved();
    CHECK(artwork.undo());
    CHECK(show(artwork) == "r...|....");
    CHECK_FALSE(artwork.isSaved());
    CHECK(artwork.redo());
    CHECK(artwork.isSaved());
    CHECK(show(artwork) == "r...|.b..");
    REQUIRE(artwork.showStroke({ { 3, 0 } }, { .color = RED }).isOk()); // Only shown
    CHECK(show(artwork) == "r..r|.b..");
    REQUIRE(artwork.showStroke({ { 2, 0 } }, { .color = RED }).isOk());
    CHECK(show(artwork) == "r.r.|.b..");
    artwork.drop();
    CHECK(show(artwork) == "r...|.b..");
    CHECK(artwork.isSaved());
    draw(artwork, { { 0, 0 } }, { .color = engine::BLANK });
    CHECK(show(artwork) == "....|.b..");
    CHECK_FALSE(artwork.canRedo());
}

TEST_CASE("A brush can be larger, round and mirrored")
{
    Artwork artwork = make(6, 4);
    draw(artwork, { { 0, 0 } }, { .color = RED, .isMirroredAcross = true, .isMirroredDown = true });
    CHECK(show(artwork) == "r....r|......|......|r....r");
    artwork = make(5, 5);
    draw(artwork, { { 2, 2 } }, { .color = RED, .size = 3 });
    CHECK(show(artwork) == ".....|.rrr.|.rrr.|.rrr.|.....");
    artwork = make(5, 5);
    draw(artwork, { { 2, 2 } }, { .color = RED, .size = 5, .isRound = true });
    CHECK(show(artwork) == ".rrr.|rrrrr|rrrrr|rrrrr|.rrr.");
    artwork = make(2, 1);
    draw(artwork, { { 0, 0 } }, { .color = { 200, 0, 0, 128 } });
    CHECK(artwork.getColor({ 0, 0 }).a == 128);
    draw(artwork, { { 0, 0 }, { 0, 0 } }, { .color = { 200, 0, 0, 128 } }); // Once for each stroke, however often it goes by
    CHECK(artwork.getColor({ 0, 0 }).a == 192);
}

TEST_CASE("Filling stays inside its edges, unless it's for all that are alike")
{
    Artwork artwork = make(5, 3);
    draw(artwork, editor::drawLine({ 2, 0 }, { 2, 2 }));
    REQUIRE(artwork.showFill(artwork.findAlike({ 0, 0 }, true), BLUE).isOk());
    artwork.keep("Fill");
    CHECK(show(artwork) == "bbr..|bbr..|bbr..");
    CHECK(artwork.undo());
    REQUIRE(artwork.showFill(artwork.findAlike({ 0, 0 }, false), BLUE).isOk());
    CHECK(show(artwork) == "bbrbb|bbrbb|bbrbb");
}

TEST_CASE("Only what's selected is drawn on, moved, copied and turned")
{
    Artwork artwork = make(5, 4);
    draw(artwork, editor::drawBox({ 0, 0 }, { 1, 1 }, true));
    draw(artwork, { { 3, 1 } }, { .color = BLUE });
    Mask mask = { .width = 5, .height = 4 };
    mask.add(0, 0);
    mask.add(0, 1);
    artwork.select(mask);
    draw(artwork, editor::drawBox({ 0, 0 }, { 4, 0 }, true), { .color = BLUE });
    CHECK(show(artwork) == "br...|rr.b.|.....|.....");
    REQUIRE(artwork.showMoved(3, 0).isOk());
    CHECK(show(artwork) == ".r.b.|.r.r.|.....|.....");
    artwork.keep("Move");
    REQUIRE(artwork.showMoved(0, 2).isOk()); // What it went over is still there
    artwork.keep("Move");
    CHECK(show(artwork) == ".r...|.r.b.|...b.|...r.");
    Dot corner;
    const engine::Image copy = artwork.copySelected(corner);
    CHECK(copy.getWidth() == 1);
    CHECK(copy.getHeight() == 2);
    CHECK(corner == Dot{ 3, 2 });
    REQUIRE(artwork.paste(copy, { 4, 0 }).isOk());
    CHECK(show(artwork) == ".r..b|.r.br|...b.|...r.");
    REQUIRE(artwork.turn(editor::Turn::FLIP_DOWN).isOk());
    CHECK(show(artwork) == ".r..r|.r.bb|...b.|...r.");
    REQUIRE(artwork.clearSelected().isOk());
    CHECK(show(artwork) == ".r...|.r.b.|...b.|...r.");
    artwork.select({ .width = 5, .height = 4 });
    CHECK_FALSE(artwork.hasSelected());
    REQUIRE(artwork.showMoved(1, 0).isOk()); // All of the layer
    CHECK(show(artwork) == "..r..|..r.b|....b|....r");
    artwork.drop();
    REQUIRE(artwork.showMoved(-9, 0).isOk()); // Right out, and back without a loss
    artwork.keep("Move");
    REQUIRE(artwork.showMoved(9, 0).isOk());
    artwork.keep("Move");
    CHECK(show(artwork) == ".r...|.r.b.|...b.|...r.");
    checkFile(artwork);
}

TEST_CASE("Layers go over each other, and can be moved, copied, joined and removed")
{
    Artwork artwork = make(3, 1);
    draw(artwork, { { 0, 0 }, { 1, 0 } });
    artwork.addLayer("Top");
    CHECK(artwork.getLayer() == 1);
    draw(artwork, { { 1, 0 }, { 2, 0 } }, { .color = BLUE });
    CHECK(show(artwork) == "rbb");
    REQUIRE(artwork.moveLayer(false).isOk());
    CHECK(show(artwork) == "rrb");
    CHECK(artwork.getChosenLayer().name == "Top");
    CHECK_FALSE(artwork.moveLayer(false).isOk());
    REQUIRE(artwork.moveLayer(true).isOk());
    artwork.setLayerFlag(1, engine::LayeredPicture::Layer::SHOWN, false);
    CHECK(show(artwork) == "rr.");
    CHECK_FALSE(artwork.showStroke({ { 0, 0 } }, {}).isOk());
    CHECK(artwork.undo());
    artwork.setLayerFlag(1, engine::LayeredPicture::Layer::CHANGEABLE, false);
    CHECK(artwork.findProblem().find("locked") != std::string::npos);
    CHECK(artwork.undo());
    artwork.copyLayer();
    CHECK(artwork.getPicture().layers.size() == 3);
    CHECK(artwork.getUndoName() == "Copy a Layer");
    REQUIRE(artwork.removeLayer().isOk());
    CHECK(artwork.getLayer() == 1);
    checkFile(artwork);
    REQUIRE(artwork.joinLayer().isOk());
    CHECK(artwork.getPicture().layers.size() == 1);
    CHECK(show(artwork) == "rbb");
    CHECK_FALSE(artwork.removeLayer().isOk());
    CHECK_FALSE(artwork.joinLayer().isOk());
}

TEST_CASE("Frames can be added, copied, linked, moved and removed, with the moves that they're in")
{
    Artwork artwork = make(3, 1);
    draw(artwork, { { 0, 0 } });
    REQUIRE(artwork.addFrame(true).isOk());
    CHECK(artwork.getFrame() == 1);
    draw(artwork, { { 1, 0 } });
    CHECK(show(artwork, 0) == "r.."); // Each has its own
    CHECK(show(artwork, 1) == "rr.");
    REQUIRE(artwork.addMove("walk", 0, 1).isOk());
    CHECK_FALSE(artwork.addMove("walk", 0, 0).isOk());
    CHECK_FALSE(artwork.addMove("run", 0, 5).isOk());
    REQUIRE(artwork.addFrame(false).isOk()); // At the end of the walk, so it's part of it
    CHECK(artwork.getPicture().tags[0].to == 2);
    CHECK(show(artwork, 2) == "...");
    REQUIRE(artwork.linkCel(1, 2).isOk());
    draw(artwork, { { 2, 0 } }, { .color = BLUE });
    CHECK(show(artwork, 1) == "rrb"); // Linked, so both change
    CHECK(show(artwork, 2) == "rrb");
    checkFile(artwork);
    REQUIRE(artwork.moveFrame(0, 2).isOk());
    CHECK(show(artwork, 2) == "r..");
    CHECK_FALSE(artwork.getPicture().frames[0].palette.empty()); // Still in front
    artwork.setMilliseconds(0, 1, 250);
    REQUIRE(artwork.addMove("end", 2, 2).isOk());
    REQUIRE(artwork.removeFrames(1, 2).isOk());
    REQUIRE(artwork.getPicture().tags.size() == 1);
    CHECK(artwork.getPicture().tags[0].to == 0);
    CHECK(artwork.getPicture().frames[0].milliseconds == 250);
    CHECK_FALSE(artwork.removeFrames(0, 0).isOk());
    checkFile(artwork);
}

TEST_CASE("The size changes round what's there, and all of it can be stretched and turned")
{
    Artwork artwork = make(2, 2);
    draw(artwork, { { 0, 0 }, { 1, 0 } });
    draw(artwork, { { 0, 1 } }, { .color = BLUE });
    REQUIRE(artwork.setSize(4, 3, { 1, 2 }).isOk());
    CHECK(show(artwork) == "....|.rr.|.b..");
    REQUIRE(artwork.setSize(2, 2, { 1, 2 }).isOk());
    CHECK(show(artwork) == "rr|b.");
    REQUIRE(artwork.turnAll(editor::Turn::RIGHT).isOk());
    CHECK(show(artwork) == "br|.r");
    REQUIRE(artwork.turnAll(editor::Turn::LEFT).isOk());
    CHECK(show(artwork) == "rr|b.");
    REQUIRE(artwork.turnAll(editor::Turn::FLIP_ACROSS).isOk());
    CHECK(show(artwork) == "rr|.b");
    REQUIRE(artwork.stretch(4, 4).isOk());
    CHECK(show(artwork) == "rrrr|rrrr|..bb|..bb");
    CHECK_FALSE(artwork.setSize(0, 4, {}).isOk());
    checkFile(artwork);
    REQUIRE(artwork.setSize(5, 2, { 0, 0 }).isOk());
    REQUIRE(artwork.turnAll(editor::Turn::RIGHT).isOk());
    CHECK(show(artwork) == "rr|rr|rr|rr|..");
}

TEST_CASE("Colours can be changed everywhere, in the palette or not")
{
    Artwork artwork = make(3, 1);
    draw(artwork, { { 0, 0 }, { 2, 0 } });
    REQUIRE(artwork.addFrame(true).isOk());
    CHECK(artwork.recolor(RED, BLUE) == 4);
    CHECK(show(artwork, 0) == "b.b");
    CHECK(artwork.recolor(RED, BLUE) == 0);
    CHECK(artwork.getUndoName() == "Change a Colour");
    engine::LayeredPicture numbered(3, 1);
    numbered.kind = engine::LayeredPicture::Kind::NUMBERS;
    numbered.frames[0].palette = { { engine::BLACK }, { RED }, { BLUE } };
    Artwork other(numbered);
    draw(other, { { 0, 0 } });
    CHECK(show(other) == "r..");
    other.setPaletteColor(1, BLUE);
    CHECK(show(other) == "b..");
    other.setPalette({ { engine::BLACK } });
    CHECK(other.getPalette().size() == 3); // As pixels go by the others
    checkFile(other);
}
