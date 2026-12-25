#include <doctest/doctest.h>

#include <string>

#include <core/Assert.h>
#include <engine/SavedValues.h>
#include <engine/Saves.h>
#include <engine/Storage.h>

using core::Data;
using engine::Saves;
using engine::SaveState;

namespace
{
    constexpr const char* NAME = "test_save";

    // Leaves nothing behind
    struct Cleaner
    {
        Cleaner() { clean(); }
        ~Cleaner() { clean(); }
        static void clean()
        {
            for (int slot = 0; slot < 4; slot++)
            {
                Saves(1, NAME).remove(slot);
            }
        }
    };

    struct Progress
    {
        int coins = 0;
        float stamina = 1.0f; // Added in version 3

        template<typename Visitor> void visit(Visitor& v)
        {
            v("coins", coins);
            v("stamina", stamina);
        }
    };
}

TEST_CASE("Saves come back, with what a menu shows of them")
{
    const Cleaner cleaner;
    Saves saves(2, NAME);
    CHECK(saves.getInfo(1).state == SaveState::EMPTY);
    CHECK(saves.findLatest(3) == -1);
    CHECK(saves.save(1, Progress{ 40, 0.5f }, "The \"old\" mill", 75.0));
    const engine::SaveInfo info = saves.getInfo(1);
    CHECK(info.state == SaveState::GOOD);
    CHECK(info.version == 2);
    CHECK(info.title == "The \"old\" mill");
    CHECK(info.secondsPlayed == doctest::Approx(75.0));
    CHECK(info.savedAt > 1700000000);
    CHECK(saves.findLatest(3) == 1);
    Progress progress;
    CHECK(saves.load(1, progress));
    CHECK(progress.coins == 40);
    CHECK_FALSE(saves.load(0, progress));
    CHECK(progress.coins == 40);

    CHECK(saves.copy(1, 2));
    saves.remove(1);
    CHECK(saves.getInfo(1).state == SaveState::EMPTY);
    CHECK(saves.load(2, progress));
}

TEST_CASE("Old saves go through every upgrade since, and lack nothing")
{
    const Cleaner cleaner;
    Data old = Data::makeGroup();
    old.set("gold", 7);
    CHECK(Saves(1, NAME).save(0, old));

    Saves saves(4, NAME);
    saves.addUpgrade(1, [](Data& data) { data.rename("gold", "money"); });
    // Nothing was needed from 2 to 3
    saves.addUpgrade(3, [](Data& data)
    {
        data.set("coins", data.get("money").getWhole() * 10);
        data.remove("money");
    });
    Progress progress;
    CHECK(saves.load(0, progress));
    CHECK(progress.coins == 70);
    CHECK(progress.stamina == 1.0f);
    // Only the copy that was loaded is changed
    CHECK(saves.getInfo(0).version == 1);
}

TEST_CASE("A newer save is neither read nor written over")
{
    const Cleaner cleaner;
    CHECK(Saves(3, NAME).save(0, Progress{ 9, 1.0f }));
    Saves older(2, NAME);
    Progress progress;
    CHECK(older.getInfo(0).state == SaveState::NEWER);
    CHECK_FALSE(older.load(0, progress));
    CHECK_FALSE(older.save(0, progress));
    CHECK(Saves(3, NAME).load(0, progress));
    CHECK(progress.coins == 9);
}

TEST_CASE("A damaged save gives way to the one before it")
{
    const Cleaner cleaner;
    Saves saves(1, NAME);
    CHECK(saves.save(0, Progress{ 1, 1.0f }));
    CHECK(saves.save(0, Progress{ 2, 1.0f }));
    const std::string file = std::string(NAME) + "_0.json";
    std::string text = engine::loadText(file);
    REQUIRE(text.size() > 60);

    std::string changed = text;
    changed[changed.find("\"coins\": 2") + 9] = '8';
    for (const std::string& damaged : { text.substr(0, text.size() / 2), changed, std::string("checksum"), std::string("{}") })
    {
        CHECK(engine::saveText(file, damaged));
        CHECK(saves.getInfo(0).state == SaveState::RECOVERED);
        Progress progress;
        CHECK(saves.load(0, progress));
        CHECK(progress.coins == 1);
    }
    // The damaged one isn't kept in place of the good one
    CHECK(saves.save(0, Progress{ 3, 1.0f }));
    engine::removeText(file);
    Progress progress;
    CHECK(saves.load(0, progress));
    CHECK(progress.coins == 1);

    // One edited by hand without its checksum is fine
    CHECK(engine::saveText(file, changed.substr(changed.find('\n') + 1)));
    CHECK(saves.load(0, progress));
    CHECK(progress.coins == 8);

    saves.remove(0);
    CHECK(engine::saveText(file, "nonsense"));
    CHECK(saves.getInfo(0).state == SaveState::BROKEN);
    CHECK_FALSE(saves.load(0, progress));
}

TEST_CASE("Times are written for people")
{
    CHECK(engine::writeDuration(309.9) == "5:09");
    CHECK(engine::writeDuration(7509.0) == "2:05:09");
    CHECK(engine::writeDuration(-4.0) == "0:00");
    CHECK(engine::writeDate(1700000000).substr(0, 8) == "2023-11-");
    CHECK(engine::writeDate(1700000000).size() == 16);
}

TEST_CASE("small things are remembered by name in a file for each game")
{
    constexpr const char* TITLE = "Test Values!";
    constexpr const char* FILE = "test_values__values";
    Saves(1, FILE).remove(0);
    {
        engine::SavedValues values;
        values.open(TITLE);
        CHECK(values.get("best").isNothing());
        values.set("best", Data(3));
        values.set("name", Data("Ann"));
        values.update(0.3f);
        CHECK(Saves(1, FILE).getInfo(0).state == SaveState::EMPTY); // Not before it has been still for a moment
        values.update(0.3f);
        CHECK(Saves(1, FILE).getInfo(0).state == SaveState::GOOD);
    }
    {
        engine::SavedValues values;
        values.open(TITLE);
        CHECK(values.get("best").getWhole() == 3);
        CHECK(values.get("name").getText() == "Ann");
        values.remove("name");
        // What never stops changing is saved all the same
        for (int i = 0; i < 110; i++)
        {
            values.set("best", Data(i));
            values.update(0.1f);
        }
        engine::SavedValues others;
        others.open(TITLE);
        CHECK(others.get("best").getWhole() > 90);
        CHECK_FALSE(others.getAll().has("name"));
        others.clear();
        CHECK(others.save());
        others.open(TITLE);
        CHECK(others.getAll().getCount() == 0);
    }
    // Without a title nothing is written
    engine::SavedValues values;
    values.set("best", Data(3));
    CHECK(values.save());
    values.open("");
    CHECK(values.get("best").isNothing());
    Saves(1, FILE).remove(0);
}
