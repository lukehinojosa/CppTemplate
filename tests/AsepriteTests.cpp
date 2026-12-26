#include <doctest/doctest.h>

#include <cstdio>
#include <fstream>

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
