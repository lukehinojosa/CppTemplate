#include <doctest/doctest.h>

#include <algorithm>
#include <cstdio>
#include <fstream>

#include <engine/LayeredPicture.h>
#include <engine/SpriteSheet.h>
#include <engine/Texture.h>

#include "AsepriteWriter.h"

namespace
{
    using Bytes = AsepriteWriter::Bytes;

    constexpr const char* PATH = "test_drawing.aseprite";
    constexpr int SEEN = 1;

    // The same colour, that many times
    Bytes fill(const Bytes& pixel, int count)
    {
        Bytes bytes;
        for (int i = 0; i < count; i++)
        {
            bytes.insert(bytes.end(), pixel.begin(), pixel.end());
        }
        return bytes;
    }

    void save(const Bytes& bytes)
    {
        std::ofstream(PATH, std::ios::binary).write((const char*)bytes.data(), (std::streamsize)bytes.size());
    }

    bool isColor(engine::Color color, int r, int g, int b, int a)
    {
        return std::abs(color.r - r) <= 1 && std::abs(color.g - g) <= 1 && std::abs(color.b - b) <= 1 && std::abs(color.a - a) <= 1;
    }

    engine::Image readFirst(const AsepriteWriter& writer)
    {
        save(writer.write());
        engine::Image picture = engine::Image(PATH);
        std::remove(PATH);
        return picture;
    }

    const Bytes RED = { 255, 0, 0, 255 };
    const Bytes BLUE = { 0, 0, 255, 255 };
}

TEST_CASE("Aseprite's files look as they do there")
{
    AsepriteWriter writer(4, 4, 32);
    writer.startFrame(100);
    writer.addLayer("below", SEEN);
    writer.addLayer("half", SEEN, 0, 0, 0, 128);
    writer.addLayer("hidden", 0);
    writer.addLayer("group", 0, 1);
    writer.addLayer("inside", SEEN, 0, 1);
    writer.addLayer("after", SEEN);
    writer.addCel(0, 0, 0, 2, 4, fill(RED, 8));
    writer.addCel(1, 1, 0, 2, 2, fill(BLUE, 4), false);
    writer.addCel(2, 0, 0, 4, 4, fill(BLUE, 16));
    writer.addCel(4, 0, 0, 4, 4, fill(BLUE, 16));
    writer.addCel(5, 3, 3, 4, 4, fill(BLUE, 16)); // Most of it is outside
    const engine::Image picture = readFirst(writer);
    REQUIRE(picture.getWidth() == 4);
    REQUIRE(picture.getHeight() == 4);
    CHECK(isColor(picture.getPixel(0, 0), 255, 0, 0, 255));
    CHECK(isColor(picture.getPixel(1, 0), 127, 0, 128, 255));
    CHECK(isColor(picture.getPixel(2, 0), 0, 0, 255, 128));
    CHECK(isColor(picture.getPixel(3, 0), 0, 0, 0, 0));
    CHECK(isColor(picture.getPixel(3, 3), 0, 0, 255, 255));
}

TEST_CASE("Layers of Aseprite's mix in the way that was picked")
{
    const auto mix = [](int way)
    {
        AsepriteWriter writer(1, 1, 32);
        writer.startFrame(100);
        writer.addLayer("below", SEEN);
        writer.addLayer("above", SEEN, 0, 0, way);
        writer.addCel(0, 0, 0, 1, 1, { 200, 100, 50, 255 });
        writer.addCel(1, 0, 0, 1, 1, { 100, 100, 100, 255 });
        return readFirst(writer).getPixel(0, 0);
    };
    CHECK(isColor(mix(0), 100, 100, 100, 255));
    CHECK(isColor(mix(1), 78, 39, 20, 255)); // Multiply
    CHECK(isColor(mix(2), 222, 161, 130, 255)); // Screen
    CHECK(isColor(mix(4), 100, 100, 50, 255)); // Darken
    CHECK(isColor(mix(10), 100, 0, 50, 255)); // Difference
    CHECK(isColor(mix(16), 255, 200, 150, 255)); // Addition
    CHECK(isColor(mix(13), 124, 124, 124, 255)); // Saturation, of which grey has none
    CHECK(isColor(mix(15), 176, 76, 26, 255)); // Luminosity
}

TEST_CASE("Aseprite's palettes and greys are read")
{
    AsepriteWriter numbered(2, 2, 8, 3);
    numbered.startFrame(100);
    numbered.addPalette({ { 0, 0, 0, 255 }, { 10, 20, 30, 255 }, { 40, 50, 60, 255 }, { 70, 80, 90, 255 } });
    numbered.addLayer("one", SEEN);
    numbered.addCel(0, 0, 0, 2, 2, { 0, 1, 2, 3 });
    const engine::Image picture = readFirst(numbered);
    REQUIRE(picture.getWidth() == 2);
    CHECK(isColor(picture.getPixel(0, 0), 0, 0, 0, 255));
    CHECK(isColor(picture.getPixel(1, 0), 10, 20, 30, 255));
    CHECK(isColor(picture.getPixel(0, 1), 40, 50, 60, 255));
    CHECK(picture.getPixel(1, 1).a == 0);

    AsepriteWriter gray(1, 1, 16);
    gray.startFrame(100);
    gray.addLayer("one", SEEN);
    gray.addCel(0, 0, 0, 1, 1, { 90, 200 });
    CHECK(isColor(readFirst(gray).getPixel(0, 0), 90, 90, 90, 200));
}

TEST_CASE("Aseprite's tiles are put where they go")
{
    AsepriteWriter writer(4, 2, 32);
    writer.startFrame(100);
    writer.addTileSet(2, 2, 2, [] {
        Bytes pixels = fill({ 0, 0, 0, 0 }, 4);
        for (const Bytes& pixel : { RED, BLUE, BLUE, BLUE })
        {
            pixels.insert(pixels.end(), pixel.begin(), pixel.end());
        }
        return pixels;
    }());
    writer.addLayer("tiles", SEEN, 2);
    writer.addTileCel(0, 2, 1, { 1, 1 | 0x80000000u });
    const engine::Image picture = readFirst(writer);
    REQUIRE(picture.getWidth() == 4);
    CHECK(isColor(picture.getPixel(0, 0), 255, 0, 0, 255));
    CHECK(isColor(picture.getPixel(2, 0), 0, 0, 255, 255));
    CHECK(isColor(picture.getPixel(3, 0), 255, 0, 0, 255)); // The other way round
}

TEST_CASE("Sprite sheets come straight from Aseprite's files")
{
    AsepriteWriter writer(3, 2, 32);
    writer.startFrame(100);
    writer.addLayer("one", SEEN);
    writer.addTag("walk", 0, 2, 2);
    writer.addTag("lost", 1, 9, 0); // Past the end, so it's left out
    writer.addCel(0, 0, 0, 3, 2, fill(RED, 6));
    writer.startFrame(250);
    writer.addCel(0, 0, 0, 3, 2, fill(BLUE, 6));
    writer.startFrame(50);
    writer.addLinkedCel(0, 0);
    save(writer.write());
    engine::SpriteSheet sheet;
    REQUIRE(sheet.read(PATH));
    CHECK(sheet.getFrameCount() == 3);
    CHECK(sheet.getSize().x == 3.0f);
    CHECK(sheet.getFrame(1).seconds == doctest::Approx(0.25f));
    REQUIRE(sheet.getMotionCount() == 1);
    CHECK(sheet.getMotion(0).name == "walk");
    CHECK(sheet.getMotion(0).frames == std::vector<int>{ 0, 1, 2, 1 });
    std::remove(PATH);
}

TEST_CASE("Aseprite's files are written again with all that was in them")
{
    AsepriteWriter writer(3, 2, 32);
    writer.startFrame(100);
    writer.addPart(0x2007, { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 });
    writer.addPalette({ { 1, 2, 3, 255 }, { 4, 5, 6, 255 } });
    writer.addPart(0x2020, { 1, 0, 0, 0, 2, 0, 'u', 's' });
    writer.addTileSet(2, 2, 2, fill(RED, 8));
    writer.addPart(0x2020, { 1, 0, 0, 0, 1, 0, 't' });
    writer.addPart(0x2022, { 9, 9, 9, 9 });
    writer.addLayer("group", SEEN, 1);
    writer.addLayer("inside", SEEN | 2, 0, 1, 2, 90);
    writer.addPart(0x2020, { 1, 0, 0, 0, 1, 0, 'l' });
    writer.addLayer("tiles", SEEN, 2);
    writer.addTag("walk", 0, 1, 2, 1);
    writer.addPart(0x2020, { 1, 0, 0, 0, 1, 0, 'w' });
    writer.addCel(1, -1, 1, 3, 2, fill(BLUE, 6), true, 77);
    writer.addPart(0x2006, Bytes(36, 7));
    writer.addTileCel(2, 1, 1, { 1 });
    writer.startFrame(250);
    writer.addLinkedCel(1, 0);
    const core::Result<engine::LayeredPicture> first = engine::LayeredPicture::read(writer.write());
    REQUIRE(first.isOk());
    const Bytes bytes = first.getValue().write();
    const core::Result<engine::LayeredPicture> again = engine::LayeredPicture::read(bytes);
    REQUIRE(again.isOk());
    CHECK(again.getValue().write() == bytes);
    const engine::LayeredPicture& picture = again.getValue();
    REQUIRE(picture.frames.size() == 2);
    CHECK(picture.frames[1].milliseconds == 250);
    REQUIRE(picture.frames[0].kept.size() == 4); // The colour profile, the tiles with their note, and the slice
    CHECK(picture.frames[0].kept[0].kind == 0x2007);
    CHECK(picture.frames[0].kept[2].bytes.back() == 't');
    CHECK(picture.frames[0].kept[3].bytes == Bytes{ 9, 9, 9, 9 });
    REQUIRE(picture.kept.size() == 1);
    CHECK(picture.kept[0].bytes.back() == 's');
    REQUIRE(picture.layers.size() == 3);
    CHECK(picture.layers[1].name == "inside");
    CHECK(picture.layers[1].mixing == 2);
    CHECK(picture.layers[1].strength == 90);
    REQUIRE(picture.layers[1].kept.size() == 1);
    REQUIRE(picture.tags.size() == 1);
    CHECK(picture.tags[0].repeats == 1);
    REQUIRE(picture.tags[0].kept.size() == 1);
    CHECK(picture.tags[0].kept[0].bytes.back() == 'w');
    REQUIRE(picture.findCel(0, 1) != nullptr);
    CHECK(picture.findCel(0, 1)->x == -1);
    CHECK(picture.findCel(0, 1)->kept.size() == 1);
    REQUIRE(picture.findCel(1, 1) != nullptr);
    CHECK(picture.findCel(1, 1)->strength == 77);
    CHECK(picture.findCel(1, 1)->pPixels == picture.findCel(0, 1)->pPixels); // Still linked
    REQUIRE(picture.findCel(0, 2) != nullptr);
    CHECK_FALSE(picture.findCel(0, 2)->pPixels->tiles.empty());
    const engine::Image before = first.getValue().mix(0);
    const engine::Image after = picture.mix(0);
    CHECK(std::equal(before.getPixels().begin(), before.getPixels().end(), after.getPixels().begin(), [](const engine::Color& one, const engine::Color& other) { return one.r == other.r && one.g == other.g && one.b == other.b && one.a == other.a; }));
}

TEST_CASE("Greys and palettes are written as they were")
{
    for (const int bits : { 8, 16 })
    {
        AsepriteWriter writer(2, 1, bits, 1);
        writer.startFrame(100);
        writer.addPalette({ { 10, 20, 30, 255 }, { 40, 50, 60, 255 }, { 70, 80, 90, 255 } });
        writer.addLayer("one", SEEN);
        writer.addCel(0, 0, 0, 2, 1, bits == 8 ? Bytes{ 2, 1 } : Bytes{ 70, 255, 3, 0 });
        const core::Result<engine::LayeredPicture> read = engine::LayeredPicture::read(writer.write());
        REQUIRE(read.isOk());
        const core::Result<engine::LayeredPicture> again = engine::LayeredPicture::read(read.getValue().write());
        REQUIRE(again.isOk());
        CHECK((int)again.getValue().kind == bits);
        CHECK(again.getValue().clear == 1);
        CHECK(again.getValue().getPalette(0).size() == 3);
        CHECK(again.getValue().findCel(0, 0)->pPixels->values == read.getValue().findCel(0, 0)->pPixels->values);
        CHECK(again.getValue().findPixel({ 69, 81, 90, 255 }, 0) == (bits == 8 ? 2u : 0xff4eu));
    }
}

TEST_CASE("A picture becomes a drawing, whatever is in it")
{
    engine::Image noise(97, 61, engine::BLANK);
    unsigned int seed = 7;
    for (engine::Color& pixel : noise.getPixels()) // As that's hardest to make smaller
    {
        seed = seed * 1664525u + 1013904223u;
        pixel = { (unsigned char)(seed >> 24u), (unsigned char)(seed >> 16u), (unsigned char)(seed >> 9u), (unsigned char)((seed & 0x100u) != 0 ? 255 : seed >> 12u) };
    }
    const core::Result<engine::LayeredPicture> read = engine::LayeredPicture::read(engine::LayeredPicture(noise).write());
    REQUIRE(read.isOk());
    const engine::Image back = read.getValue().mix(0);
    REQUIRE(back.getPixels().size() == noise.getPixels().size());
    CHECK(std::equal(back.getPixels().begin(), back.getPixels().end(), noise.getPixels().begin(), [](const engine::Color& one, const engine::Color& other) { return one.a == other.a && (one.a == 0 || (one.r == other.r && one.g == other.g && one.b == other.b)); }));
}

TEST_CASE("Moves that are said to play once do")
{
    AsepriteWriter writer(1, 1, 32);
    writer.startFrame(100);
    writer.addLayer("one", SEEN);
    writer.addCel(0, 0, 0, 1, 1, RED);
    writer.addTag("wave", 0, 0, 0, 1);
    writer.addTag("walk", 0, 0, 0);
    save(writer.write());
    engine::SpriteSheet sheet;
    REQUIRE(sheet.read(PATH));
    REQUIRE(sheet.getMotionCount() == 2);
    CHECK_FALSE(sheet.getMotion(0).goesRound);
    CHECK(sheet.getMotion(1).goesRound);
    std::remove(PATH);
}

TEST_CASE("A damaged Aseprite file is turned down rather than crashing")
{
    AsepriteWriter writer(3, 3, 32);
    writer.startFrame(100);
    writer.addPalette({ { 1, 2, 3, 255 } });
    writer.addTileSet(1, 2, 2, fill(RED, 4));
    writer.addLayer("one", SEEN);
    writer.addLayer("tiles", SEEN, 2);
    writer.addTag("walk", 0, 0, 0);
    writer.addCel(0, 0, 0, 3, 3, fill(RED, 9));
    writer.addTileCel(1, 1, 1, { 9 });
    const Bytes whole = writer.write();
    for (std::size_t size = 0; size < whole.size(); size += 3)
    {
        save(Bytes(whole.begin(), whole.begin() + (std::ptrdiff_t)size));
        CHECK(engine::Image(PATH).isEmpty());
    }
    for (std::size_t i = 0; i < whole.size(); i++) // Any byte wrong may still give a picture
    {
        Bytes wrong = whole;
        wrong[i] = (unsigned char)(wrong[i] ^ 0xffu);
        if (i < 8 || i >= 12) // Other than its size, which would only be slow
        {
            save(wrong);
            const engine::Image picture(PATH);
            CHECK(picture.getWidth() >= 0);
        }
    }
    std::remove(PATH);
}

TEST_CASE("Drawing on one of Aseprite's tiles changes it everywhere it is")
{
    AsepriteWriter writer(6, 2, 32);
    writer.startFrame(100);
    writer.addTileSet(2, 2, 2, [] {
        Bytes pixels = fill({ 0, 0, 0, 0 }, 4);
        for (const Bytes& pixel : { RED, BLUE, BLUE, BLUE })
        {
            pixels.insert(pixels.end(), pixel.begin(), pixel.end());
        }
        return pixels;
    }());
    writer.addLayer("tiles", SEEN, 2);
    writer.addTileCel(0, 2, 1, { 1, 1 | 0x80000000u });
    core::Result<engine::LayeredPicture> read = engine::LayeredPicture::read(writer.write());
    REQUIRE(read.isOk());
    engine::LayeredPicture picture = std::move(read).getValue();
    REQUIRE(picture.canChangeTiles(0));

    const engine::LayeredPicture before = picture;
    const auto draw = [&picture](int x, int y, engine::Color color)
    {
        picture.changeTiles(0, 0, { .width = 1, .height = 1, .values = { picture.findPixel(color, 0) } }, x, y);
    };
    draw(1, 1, engine::Color{ 0, 200, 0, 255 });
    CHECK(isColor(picture.mix(0).getPixel(1, 1), 0, 200, 0, 255));
    CHECK(isColor(picture.mix(0).getPixel(2, 1), 0, 200, 0, 255)); // The other way round there
    CHECK(isColor(picture.mix(0).getPixel(3, 0), 255, 0, 0, 255));
    CHECK(picture.tileSets.at(0).getCount() == 2);
    draw(5, 0, engine::Color{ 9, 8, 7, 255 }); // Where there was nothing
    CHECK(picture.tileSets.at(0).getCount() == 3);
    CHECK(isColor(picture.mix(0).getPixel(5, 0), 9, 8, 7, 255));
    CHECK(isColor(before.mix(0).getPixel(1, 1), 0, 0, 255, 255)); // A copy from before stays as it was

    const core::Result<engine::LayeredPicture> again = engine::LayeredPicture::read(picture.write());
    REQUIRE(again.isOk());
    CHECK(again.getValue().tileSets.at(0).getCount() == 3);
    for (int i = 0; i < 12; i++)
    {
        const engine::Color was = picture.mix(0).getPixel(i % 6, i / 6);
        CHECK(isColor(again.getValue().mix(0).getPixel(i % 6, i / 6), was.r, was.g, was.b, was.a));
    }
    draw(5, 0, engine::BLANK); // With nothing left the place is empty, rather than the tile
    CHECK(picture.mix(0).getPixel(5, 0).a == 0);
    CHECK(picture.tileSets.at(0).getCount() == 3);
}

TEST_CASE("A frame without any of a layer's tiles can be drawn on, and linked frames change together")
{
    AsepriteWriter writer(4, 4, 32);
    writer.startFrame(100);
    writer.addTileSet(2, 2, 2, fill(RED, 8));
    writer.addLayer("tiles", SEEN, 2);
    writer.startFrame(100);
    writer.addTileCel(0, 1, 1, { 1 });
    writer.startFrame(100);
    writer.addLinkedCel(0, 1);
    core::Result<engine::LayeredPicture> read = engine::LayeredPicture::read(writer.write());
    REQUIRE(read.isOk());
    engine::LayeredPicture picture = std::move(read).getValue();
    picture.changeTiles(0, 0, { .width = 1, .height = 1, .values = { picture.findPixel(engine::BLACK, 0) } }, 3, 3);
    CHECK(isColor(picture.mix(0).getPixel(3, 3), 0, 0, 0, 255));
    CHECK(picture.mix(1).getPixel(3, 3).a == 0);
    picture.changeTiles(1, 0, { .width = 1, .height = 1, .values = { picture.findPixel(engine::BLACK, 0) } }, 2, 0);
    CHECK(isColor(picture.mix(2).getPixel(2, 0), 0, 0, 0, 255));
    CHECK(picture.findCel(1, 0)->pPixels == picture.findCel(2, 0)->pPixels);
}
