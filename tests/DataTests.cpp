#include <doctest/doctest.h>

#include <limits>
#include <string>
#include <vector>

#include <core/Data.h>
#include <core/DataVisitor.h>
#include <engine/Math.h>

using core::Data;

namespace
{
    enum class Weapon
    {
        NONE,
        BOW,
        AXE
    };

    struct Item
    {
        std::string name;
        int count = 1;

        template<typename Visitor> void visit(Visitor& v)
        {
            v("name", name);
            v("count", count);
        }
    };

    struct Hero
    {
        int coins = 5;
        float health = 1.0f;
        double time = 0.0;
        bool isBrave = false;
        unsigned char level = 1;
        Weapon weapon = Weapon::NONE;
        std::string name = "nobody";
        engine::Vector3 place{};
        engine::Quaternion turn = { 0.0f, 0.0f, 0.0f, 1.0f };
        std::vector<Item> items;
        std::vector<bool> doors;

        template<typename Visitor> void visit(Visitor& v)
        {
            v("coins", coins);
            v("health", health);
            v("time", time);
            v("is_brave", isBrave);
            v("level", level);
            v("weapon", weapon);
            v("name", name);
            v("place", place);
            v("turn", turn);
            v("items", items);
            v("doors", doors);
        }
    };
}

TEST_CASE("Data comes back from JSON as it went in")
{
    Data all = Data::makeGroup();
    all.set("nothing", Data());
    all.set("flag", true);
    all.set("whole", (std::int64_t)-9007199254740993);
    all.set("number", 0.1f);
    all.set("round", 3.0);
    all.set("text", "a \"quote\", a \\ and\na line\tand \x01 and \xC3\xA9");
    all["inside"]["deeper"].add(1).add("not a list yet");
    all["inside"]["list"].add(1);
    all["inside"]["list"].add(Data::makeGroup());
    all["inside"]["list"].add(Data::makeList());
    for (const bool isSpread : { true, false })
    {
        const core::Result<Data> again = Data::read(all.write(isSpread));
        REQUIRE(again.isOk());
        const Data& data = again.getValue();
        CHECK(data.write() == all.write());
        CHECK(data.has("nothing"));
        CHECK(data.get("nothing").isNothing());
        CHECK(data.get("flag").getFlag());
        CHECK(data.get("whole").getWhole() == -9007199254740993);
        CHECK((float)data.get("number").getNumber() == 0.1f);
        CHECK(data.get("round").getKind() == Data::Kind::NUMBER);
        CHECK(data.get("text").getText() == all.get("text").getText());
        CHECK(data.get("inside").get("list").getCount() == 3);
        CHECK(data.get("inside").get("list").at(1).isGroup());
    }
    CHECK(all.write(false).find('\n') == std::string::npos);
}

TEST_CASE("Asking Data for what isn't there gives the fallback")
{
    Data data = Data::makeGroup();
    data.set("count", 3);
    CHECK(data.get("gone").get("deeper").at(7).getWhole(12) == 12);
    CHECK(data.get("count").getText("none") == "none");
    CHECK(data.get("count").getNumber() == doctest::Approx(3.0));
    CHECK(Data(2.6).getWhole() == 3);
    CHECK(Data(1e300).getWhole(4) == 4);
    CHECK(Data(std::numeric_limits<double>::quiet_NaN()).isNothing());
    data.rename("count", "total");
    CHECK_FALSE(data.has("count"));
    CHECK(data.get("total").getWhole() == 3);
    data.remove("total");
    CHECK(data.getCount() == 0);
}

TEST_CASE("JSON from elsewhere is read, and what's broken is refused with the line it's on")
{
    const core::Result<Data> good = Data::read(" { \"a\" : [ 1 , -2.5e2, \"\\u00e9\\ud83d\\ude00\" ] , \"b\":{ } } \n");
    REQUIRE(good.isOk());
    CHECK(good.getValue().get("a").at(1).getNumber() == doctest::Approx(-250.0));
    CHECK(good.getValue().get("a").at(2).getText() == "\xC3\xA9\xF0\x9F\x98\x80");
    CHECK(good.getValue().get("b").isGroup());

    for (const char* pBad : { "", "{", "[1,]", "[1 2]", "{\"a\" 1}", "{a:1}", "\"no end", "\"\\q\"", "\"\\ud83d\"", "\"\\u12", "1-2", "tru", "{} {}", "[-]", "\"\\" })
    {
        CAPTURE(pBad);
        CHECK_FALSE(Data::read(pBad).isOk());
    }
    const core::Result<Data> bad = Data::read("{\n\"a\": 1,\n\"b\": oops\n}");
    CHECK(bad.getError().find("line 3") != std::string::npos);
    CHECK_FALSE(Data::read(std::string(5000, '[')).isOk());
}

TEST_CASE("A thing's values are saved and loaded by the same list")
{
    Hero hero;
    hero.coins = -3;
    hero.health = 0.3f;
    hero.time = 1234.56789012345;
    hero.isBrave = true;
    hero.level = 200;
    hero.weapon = Weapon::AXE;
    hero.name = "Ada";
    hero.place = { 1.5f, -2.0f, 1.0e-5f };
    hero.turn = { 0.5f, 0.5f, 0.5f, 0.5f };
    hero.items = { { "rope", 2 }, { "lamp", 1 } };
    hero.doors = { true, false, true };
    const core::Result<Data> data = Data::read(core::toData(hero).write());
    REQUIRE(data.isOk());
    Hero again;
    core::fromData(data.getValue(), again);
    CHECK(core::toData(again).write() == core::toData(hero).write());
    CHECK(again.health == hero.health);
    CHECK(again.time == hero.time);
    CHECK(again.weapon == Weapon::AXE);
    CHECK(again.place.z == hero.place.z);
    CHECK(again.items[1].name == "lamp");
    CHECK(again.doors[2]);
}

TEST_CASE("What an old or odd save lacks keeps the value it had")
{
    Hero hero;
    const core::Result<Data> data = Data::read("{\"coins\": 9, \"health\": \"lots\", \"level\": 4000, \"items\": [{\"name\": \"rope\"}], \"place\": [4]}");
    REQUIRE(data.isOk());
    core::fromData(data.getValue(), hero);
    CHECK(hero.coins == 9);
    CHECK(hero.health == 1.0f);
    CHECK(hero.level == 1);
    CHECK(hero.name == "nobody");
    CHECK(hero.items[0].count == 1);
    CHECK(hero.place.x == 4.0f);
    CHECK(hero.place.y == 0.0f);
}
