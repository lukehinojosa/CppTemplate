#include <doctest/doctest.h>

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>

#include <core/Config.h>
#include <engine/Translations.h>
#include <ui/Canvas.h>
#include <ui/Text.h>
#include <ui/Theme.h>

namespace
{
    void write(const std::string& code, const std::string& text)
    {
        std::filesystem::create_directories("config/languages");
        std::ofstream file("config/languages/" + code + ".yaml", std::ios::binary);
        file << text;
    }

    struct Files
    {
        Files()
        {
            write("en", "name: English\nwords:\n  hello: 'Hello, {name}! {wave}'\n  only: Only here\n  coins:\n    0: No coins\n    one: '{count} coin'\n"
                        "    other: '{count} coins'\n  menu:\n    play: Play\n    more: { deep: Deep }\n");
            write("pl", "name: Polski\nthousands: ' '\ndecimal_point: ','\nwords:\n  hello: 'Witaj, {name}!'\n  coins:\n    one: '{count} moneta'\n"
                        "    few: '{count} monety'\n    many: '{count} monet'\n    other: '{count} monety'\n  menu:\n    play: Graj\n");
            write("ja", "name: 日本語\nfont: big.otf\nwords:\n  menu:\n    play: あそぶ\n");
        }
        Files(const Files&) = delete;
        Files& operator=(const Files&) = delete;
        ~Files()
        {
            for (const char* pCode : { "en", "pl", "ja" })
            {
                std::remove(("config/languages/" + std::string(pCode) + ".yaml").c_str());
            }
            std::error_code error;
            std::filesystem::remove("config/languages", error);
            std::filesystem::remove("config", error); // Only when nothing else is in it
        }
    };
}

TEST_CASE("Words are in the chosen language, or else the first one")
{
    const Files files;
    engine::Translations words;
    CHECK(words.get("menu.play") == "menu.play");
    REQUIRE(words.open({ "en", "pl", "ja", "xx" }));
    CHECK(words.getNames() == std::vector<std::string>{ "English", "Polski", "日本語" });
    CHECK(words.get("menu.play") == "Play");
    CHECK(words.get("menu.more.deep") == "Deep");
    CHECK(words.fill("hello", { { "name", "{wave}" } }) == "Hello, {wave}! {wave}");
    CHECK(words.count("coins", 0) == "No coins");
    CHECK(words.count("coins", 1) == "1 coin");
    CHECK(words.count("coins", 12345) == "12,345 coins");
    CHECK(words.formatNumber(-1234567.891, 2) == "-1,234,567.89");
    CHECK(words.formatNumber(-123) == "-123");

    const int version = words.getVersion();
    REQUIRE(words.choose("PL_pl"));
    CHECK(words.getVersion() > version);
    CHECK(words.getLanguage() == "pl");
    CHECK(words.get("menu.play") == "Graj");
    CHECK(words.get("only") == "Only here");
    CHECK(words.get("nowhere") == "nowhere");
    CHECK(words.count("coins", 1) == "1 moneta");
    CHECK(words.count("coins", 3) == "3 monety");
    CHECK(words.count("coins", 13) == "13 monet");
    CHECK(words.count("coins", 1022) == "1 022 monety");
    CHECK(words.formatNumber(0.5, 1) == "0,5");
    CHECK_FALSE(words.choose("de"));
    CHECK(words.getLanguage() == "pl");

    // Only letters that fonts don't have anyway, with every language's own name to choose it by
    CHECK(words.getLetters() == "日本語");
    REQUIRE(words.choose("ja"));
    CHECK(words.getLetters() == "あそぶ日本語");
    CHECK(words.getFont() == "big.otf");
    CHECK(words.count("coins", 1) == "1 coin"); // English words are counted the English way

    // A mistake in the file keeps the old words
    write("ja", "name: [");
    write("en", "words: { menu: { play: Start } }");
    words.reload();
    CHECK(words.get("menu.play") == "あそぶ");
    words.choose(0);
    CHECK(words.get("menu.play") == "Start");
}

TEST_CASE("Languages count things their own ways")
{
    const auto count = [](const std::string& code, int number)
    {
        std::filesystem::create_directories("config");
        {
            std::ofstream file("config/test_words.yaml");
            file << "words: { x: { zero: zero, one: one, two: two, few: few, many: many, other: other } }";
        }
        core::Config settings;
        CHECK(settings.load("config/test_words.yaml"));
        std::remove("config/test_words.yaml");
        engine::Translations words;
        words.add(code, settings);
        return words.count("x", number);
    };
    CHECK(count("fr", 0) == "one");
    CHECK(count("pt-PT", 0) == "other");
    CHECK(count("ja", 1) == "other");
    CHECK(count("ru", 21) == "one");
    CHECK(count("ru", 11) == "many");
    CHECK(count("ru", 104) == "few");
    CHECK(count("ru", 112) == "many");
    CHECK(count("pl", 21) == "many");
    CHECK(count("cs", 4) == "few");
    CHECK(count("cs", 5) == "other");
    CHECK(count("ar", 2) == "two");
    CHECK(count("ar", 105) == "few");
    CHECK(count("ar", 99) == "many");
    CHECK(count("ar", 100) == "other");
    CHECK(count("sl", 102) == "two");
    CHECK(count("lt", 22) == "few");
    CHECK(count("lv", 10) == "zero");
    CHECK(count("ro", 119) == "few");
    CHECK(count("is", 21) == "one");
    CHECK(count("de", -1) == "one");
}

TEST_CASE("Menus change along with the language")
{
    const Files files;
    engine::Translations words;
    REQUIRE(words.open({ "en", "pl" }));
    ui::Theme theme;
    ui::Canvas canvas(theme);
    const ui::Id panel = canvas.addPanel();
    const ui::Id play = canvas.addText(panel, "@only");
    const ui::Id plain = canvas.addText(panel, "@");
    CHECK(std::string(theme.translate("@menu.play")) == "@menu.play");
    theme.setTranslations(&words);
    CHECK(std::string(theme.translate("@menu.play")) == "Play");
    CHECK(std::string(theme.translate("me@menu.play")) == "me@menu.play");
    CHECK(std::string(theme.translate("@nowhere")) == "@nowhere");
    canvas.setText(play, "@menu.play");
    canvas.setText(plain, "Graj!!");
    const auto getWidth = [&canvas, panel]()
    {
        canvas.update({}, 0.016f, { 1280.0f, 720.0f }, 1.0f);
        return canvas.getArea(panel).width;
    };
    canvas.setVisible(plain, false);
    CHECK(getWidth() > 0.0f);
    write("en", "words: { menu: { play: Play something really long } }");
    const float before = getWidth();
    words.reload();
    CHECK(getWidth() > before * 1.5f);
}

TEST_CASE("Letters have capitals, and Japanese breaks anywhere")
{
    CHECK(ui::toUpper(U'ж') == U'Ж');
    CHECK(ui::toUpper(U'ё') == U'Ё');
    CHECK(ui::toUpper(U'ł') == U'Ł');
    CHECK(ui::toUpper(U'Ł') == U'Ł');
    CHECK(ui::toUpper(U'ő') == U'Ő');
    CHECK(ui::toUpper(U'ž') == U'Ž');
    CHECK(ui::toUpper(U'ς') == U'Σ');
    CHECK(ui::toUpper(U'ώ') == U'Ω');
    CHECK(ui::toUpper(U'÷') == U'÷');
    CHECK(ui::toUpper(U'語') == U'語');
    std::string text;
    for (const int letter : { 0x61, 0xE9, 0x8A9E, 0x1F600 })
    {
        ui::appendLetter(text, letter);
    }
    CHECK(text == "aé語😀");

    const engine::Font3D font;
    const char* pText = "日本語のー文";
    ui::TextLine line;
    // Each letter is half as wide as the size when there's no font
    REQUIRE(ui::readLine(font, { .size = 20.0f }, pText, 41.0f, line));
    CHECK(std::string(line.pStart, line.pEnd) == "日本語"); // The dash can't begin a line, so it took の with it
    REQUIRE(ui::readLine(font, { .size = 20.0f }, pText, 41.0f, line));
    CHECK(std::string(line.pStart, line.pEnd) == "のー文");
    CHECK_FALSE(ui::readLine(font, { .size = 20.0f }, pText, 41.0f, line));
}
