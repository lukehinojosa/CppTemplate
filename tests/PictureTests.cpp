#include <doctest/doctest.h>

#include <filesystem>

#include <engine/Texture.h>

namespace
{
    bool isSame(engine::Color a, engine::Color b)
    {
        return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
    }
}

TEST_CASE("Pictures start as one colour and ignore pixels outside them")
{
    engine::Image image(4, 3, engine::RED);
    CHECK(image.getPixels().size() == 12);
    image.setPixel(1, 2, engine::BLUE);
    image.setPixel(4, 0, engine::BLUE);
    image.setPixel(0, -1, engine::BLUE);
    CHECK(isSame(image.getPixel(1, 2), engine::BLUE));
    CHECK(isSame(image.getPixel(0, 0), engine::RED));
    CHECK(isSame(image.getPixel(3, 2), engine::RED));
}

TEST_CASE("Shapes fill their middle, and a see-through one cuts a hole")
{
    engine::Image image(40, 20, engine::BLANK);
    image.fillCircle(10, 10, 8, engine::GOLD);
    image.fillCircle(10, 10, 3, engine::BLANK);
    CHECK(isSame(image.getPixel(10, 10), engine::BLANK));
    CHECK(isSame(image.getPixel(16, 10), engine::GOLD));
    CHECK(isSame(image.getPixel(1, 1), engine::BLANK));

    // Either way round
    image.fillTriangle({ 20.0f, 2.0f }, { 20.0f, 18.0f }, { 28.0f, 10.0f }, engine::LIME);
    image.fillTriangle({ 30.0f, 2.0f }, { 38.0f, 10.0f }, { 30.0f, 18.0f }, engine::LIME);
    CHECK(isSame(image.getPixel(23, 10), engine::LIME));
    CHECK(isSame(image.getPixel(33, 10), engine::LIME));
}

TEST_CASE("A picture is put in another, without what's past the edges")
{
    engine::Image sheet(6, 4, engine::BLACK);
    engine::Image part(3, 3, engine::RED);
    part.setPixel(1, 1, engine::BLUE);
    sheet.paste(part, 1, 0);
    CHECK(isSame(sheet.getPixel(2, 1), engine::BLUE));
    CHECK(isSame(sheet.getPixel(0, 0), engine::BLACK));
    CHECK(isSame(sheet.getPixel(3, 2), engine::RED));
    CHECK(isSame(sheet.getPixel(4, 0), engine::BLACK));
    sheet.paste(part, -1, -1);
    CHECK(isSame(sheet.getPixel(0, 0), engine::BLUE));
    sheet.paste(part, 5, 3);
    CHECK(isSame(sheet.getPixel(5, 3), engine::RED));
    sheet.paste(part, 60, -30);
    sheet.paste(engine::Image(), 0, 0);
    CHECK(isSame(sheet.getPixel(5, 0), engine::BLACK));
}

TEST_CASE("Pictures survive being saved, loaded and resized")
{
    const std::filesystem::path path = std::filesystem::temp_directory_path() / "cpptemplate_picture_test.png";
    engine::Image image(6, 4, engine::SKYBLUE);
    image.setPixel(5, 3, engine::ORANGE);
    REQUIRE(image.save(path.string()));
    engine::Image loaded(path.string());
    std::filesystem::remove(path);
    REQUIRE(loaded.getWidth() == 6);
    REQUIRE(loaded.getHeight() == 4);
    CHECK(isSame(loaded.getPixel(5, 3), engine::ORANGE));
    CHECK(isSame(loaded.getPixel(0, 0), engine::SKYBLUE));

    loaded.resize(12, 8);
    CHECK(loaded.getPixels().size() == 96);
    CHECK(isSame(loaded.getPixel(0, 0), engine::SKYBLUE));
    CHECK(engine::Image("no such picture.png").isEmpty());
}
