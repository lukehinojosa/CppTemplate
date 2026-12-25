#include <doctest/doctest.h>

#include <map>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <core/Data.h>
#include <objects/SceneConflicts.h>
#include <objects/SceneMerge.h>
#include <objects/World.h>

using core::Data;
using objects::Conflict;
using objects::Conflicts;
using objects::Side;

namespace
{
    constexpr const char* LAMP = "aaaaaaaaaaa1";
    constexpr const char* LIGHT = "aaaaaaaaaaa2";
    constexpr const char* BARN = "bbbbbbbbbbb1";
    constexpr const char* DOOR = "bbbbbbbbbbb2";
    constexpr const char* POST = "ccccccccccc1";
    constexpr const char* TREE = "ddddddddddd1";
    constexpr const char* SHED = "eeeeeeeeeee1";
    constexpr const char* BULB = "123400000002"; // In the prefab
    constexpr const char* GLOW = "123400000003"; // On that

    std::string convert(const std::string& id, const std::string& instance)
    {
        return objects::writeId(objects::convertId(objects::readId(id), objects::readId(instance)));
    }

    Data parse(const std::string& text)
    {
        const core::Result<Data> read = Data::read(text);
        INFO(read.getError());
        REQUIRE(read.isOk());
        return read.getValue();
    }

    std::string object(const std::string& id, const std::string& name, const std::string& parent = {}, const std::string& components = {})
    {
        return "{\"id\":\"" + id + "\"," + (parent.empty() ? "" : "\"parent\":\"" + parent + "\",") + "\"name\":\"" + name +
               "\",\"active\":true,\"position\":[0.0,0.0,0.0],\"turn\":[0.0,0.0,0.0],\"scale\":[1.0,1.0,1.0],\"components\":[" + components + "]}";
    }

    std::string light(double intensity = 2.0)
    {
        return std::string("{\"type\":\"Light\",\"id\":\"") + LIGHT + "\",\"on\":true,\"values\":{\"kind\":\"point\",\"intensity\":" + std::to_string(intensity) + "}}";
    }

    std::string instance(const std::string& id, const std::string& changes = {})
    {
        return "{\"id\":\"" + id + "\",\"position\":[0.0,0.0,0.0],\"turn\":[0.0,0.0,0.0],\"prefab\":\"assets/post.prefab\"" + (changes.empty() ? "" : ",\"changes\":[" + changes + "]") + "}";
    }

    Data scene(const std::vector<std::string>& entries)
    {
        std::string text;
        for (const std::string& entry : entries)
        {
            text += (text.empty() ? "" : ",") + entry;
        }
        return parse("{\"format\":1,\"objects\":[" + text + "]}");
    }

    Data readFile(const std::string& path)
    {
        const std::string glow = std::string("{\"type\":\"Light\",\"id\":\"") + GLOW + "\",\"on\":true,\"values\":{\"intensity\":1.0}}";
        return path == "assets/post.prefab" ? scene({ object("123400000001", "Post"), object(BULB, "Bulb", "123400000001", glow) }) : Data();
    }

    // A lamp, and a barn with a door in it
    Data makeBase() { return scene({ object(LAMP, "Lamp", {}, light()), object(BARN, "Barn"), object(DOOR, "Door", BARN) }); }

    Data merge(const Data& base, const Data& here, const Data& there)
    {
        return objects::mergeScenes({ base, here, there, "main", "lamps" }, readFile);
    }

    Data set(Data scene, const std::string& id, const std::string& name, const Data& value)
    {
        Data list = Data::makeList();
        for (std::size_t i = 0; i < scene.get("objects").getCount(); i++)
        {
            Data entry = scene.get("objects").at(i);
            if (entry.get("id").getText() == id)
            {
                entry.set(name, value);
            }
            list.add(std::move(entry));
        }
        scene.set("objects", std::move(list));
        return scene;
    }

    Data find(const Data& scene, const std::string& id)
    {
        for (std::size_t i = 0; i < scene.get("objects").getCount(); i++)
        {
            if (scene.get("objects").at(i).get("id").getText() == id)
            {
                return scene.get("objects").at(i);
            }
        }
        return {};
    }

    std::string list(const Data& scene)
    {
        std::string names;
        for (std::size_t i = 0; i < scene.get("objects").getCount(); i++)
        {
            names += (names.empty() ? "" : " ") + scene.get("objects").at(i).get("name").getText("instance");
        }
        return names;
    }

    std::vector<Conflict> conflictsOf(const Data& scene) { return objects::readConflicts(scene).list; }

    // Whichever side is called here, the same things are kept and the same things are conflicts
    void checkBothWays(const Data& base, const Data& one, const Data& other, std::size_t conflicts)
    {
        const Data merged = merge(base, one, other);
        const Data turned = merge(base, other, one);
        CHECK(conflictsOf(merged).size() == conflicts);
        CHECK(conflictsOf(turned).size() == conflicts);
        if (conflicts == 0)
        {
            CHECK(merged.get("objects").getCount() == turned.get("objects").getCount());
        }
    }
}

TEST_CASE("changes to a scene by two people are merged value by value")
{
    core::resetFailedAsserts();
    const Data base = makeBase();
    const Data place = parse("[1.0,2.0,3.0]");
    CHECK(merge(base, base, base).write() == base.write());
    CHECK(merge(base, set(base, LAMP, "position", place), base).write() == set(base, LAMP, "position", place).write());
    CHECK(merge(base, base, set(base, LAMP, "position", place)).write() == set(base, LAMP, "position", place).write());

    // One moves it and the other turns it, which Git can't tell apart
    const Data merged = merge(base, set(base, LAMP, "position", place), set(base, LAMP, "turn", place));
    CHECK(conflictsOf(merged).empty());
    CHECK_FALSE(merged.has("conflicts"));
    CHECK(find(merged, LAMP).get("position").write(false) == place.write(false));
    CHECK(find(merged, LAMP).get("turn").write(false) == place.write(false));
    checkBothWays(base, set(base, LAMP, "position", place), set(base, LAMP, "turn", place), 0);

    // Both the same is no conflict, however it's written
    CHECK(conflictsOf(merge(base, set(base, LAMP, "position", place), set(base, LAMP, "position", parse("[1,2,3]")))).empty());
    CHECK(conflictsOf(merge(base, set(base, LAMP, "name", "Lantern"), set(base, LAMP, "name", "Lantern"))).empty());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("both people can add things to a scene, and take things away")
{
    core::resetFailedAsserts();
    const Data base = makeBase();
    const Data here = scene({ object(LAMP, "Lamp", {}, light()), object(BARN, "Barn"), object(DOOR, "Door", BARN), object(TREE, "Tree", BARN) });
    const Data there = scene({ object(LAMP, "Lamp", {}, light()), object(BARN, "Barn"), object(DOOR, "Door", BARN), object(SHED, "Shed") });
    CHECK(list(merge(base, here, there)) == "Lamp Barn Door Tree Shed");
    CHECK(list(merge(base, there, here)) == "Lamp Barn Door Tree Shed"); // What holds others is right before them
    checkBothWays(base, here, there, 0);

    const Data without = scene({ object(BARN, "Barn"), object(DOOR, "Door", BARN) });
    CHECK(list(merge(base, without, there)) == "Barn Door Shed");
    CHECK(list(merge(base, there, without)) == "Barn Door Shed");
    CHECK(list(merge(Data(), here, there)) == "Lamp Barn Door Tree Shed"); // Both made a file by the same name

    // Components are like that too
    const Data bare = scene({ object(LAMP, "Lamp"), object(BARN, "Barn"), object(DOOR, "Door", BARN) });
    CHECK(find(merge(base, bare, set(base, LAMP, "name", "Lantern")), LAMP).get("components").getCount() == 0);
    CHECK(find(merge(bare, base, set(bare, LAMP, "name", "Lantern")), LAMP).get("components").getCount() == 1);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a value that both people changed can be settled either way, and again the other way")
{
    core::resetFailedAsserts();
    const Data base = makeBase();
    const auto withLight = [](double intensity) { return scene({ object(LAMP, "Lamp", {}, light(intensity)), object(BARN, "Barn"), object(DOOR, "Door", BARN) }); };
    const Data merged = merge(base, withLight(4.0), withLight(6.0));
    const Conflicts conflicts = objects::readConflicts(merged);
    REQUIRE(conflicts.list.size() == 1);
    CHECK(conflicts.here == "main");
    CHECK(conflicts.there == "lamps");
    const Conflict& conflict = conflicts.list.front();
    CHECK(conflict.name == "Lamp");
    CHECK(conflict.what == "Light.intensity");
    CHECK(conflict.getShown() == LAMP);
    const objects::SceneNames names(merged, readFile);
    CHECK(objects::describeSide(conflict, Side::HERE, names) == "4.0");
    CHECK(objects::describeSide(conflict, Side::THERE, names) == "6.0");
    CHECK(objects::findSide(merged, conflict) == Side::HERE);

    const core::Result<Data> settled = objects::settle(merged, conflict, Side::THERE);
    REQUIRE(settled.isOk());
    CHECK(objects::findSide(settled.getValue(), conflict) == Side::THERE);
    CHECK(settled.getValue().get("objects").write() == withLight(6.0).get("objects").write());
    CHECK(objects::settle(settled.getValue(), conflict, Side::HERE).getValue().write() == merged.write());

    Data written = settled.getValue();
    objects::writeConflicts(written, { .here = "main", .there = "lamps", .list = {} });
    CHECK_FALSE(written.has("conflicts"));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a conflict that one person settled stays settled when the scene is merged again")
{
    core::resetFailedAsserts();
    const Data base = makeBase();
    const Data waiting = merge(base, set(base, LAMP, "name", "Lantern"), set(base, LAMP, "name", "Light"));
    REQUIRE(conflictsOf(waiting).size() == 1);
    Data settled = objects::settle(waiting, conflictsOf(waiting).front(), Side::THERE).getValue();
    objects::writeConflicts(settled, {});
    const Data other = set(waiting, BARN, "name", "Stable");
    for (const Data& merged : { merge(waiting, settled, other), merge(waiting, other, settled) })
    {
        CHECK_FALSE(merged.has("conflicts"));
        CHECK(find(merged, LAMP).get("name").getText() == "Light");
        CHECK(find(merged, BARN).get("name").getText() == "Stable");
    }
    CHECK(conflictsOf(merge(waiting, waiting, other)).size() == 1); // Nobody has yet
    CHECK(conflictsOf(merge(base, base, waiting)).size() == 1);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("deleting what someone else still needs is a conflict about all of it")
{
    core::resetFailedAsserts();
    const Data base = makeBase();
    const Data gone = scene({ object(LAMP, "Lamp", {}, light()) });
    const Data place = parse("[1.0,2.0,3.0]");
    const std::vector<Data> needing = {
        set(base, DOOR, "position", place), // Changed
        scene({ object(LAMP, "Lamp", {}, light()), object(BARN, "Barn"), object(DOOR, "Door", BARN), object(TREE, "Tree", DOOR) }), // Something new in it
        scene({ object(BARN, "Barn"), object(DOOR, "Door", BARN), object(LAMP, "Lamp", BARN, light()) }), // Something moved into it
        set(base, LAMP, "target", DOOR), // Pointed at
    };
    for (const Data& there : needing)
    {
        const Data merged = merge(base, gone, there);
        const std::vector<Conflict> conflicts = conflictsOf(merged);
        REQUIRE(conflicts.size() == 1);
        CHECK(conflicts.front().name == "Barn"); // As the door is no use without what it was in
        CHECK(conflicts.front().what.empty());
        CHECK(list(merged) == "Lamp"); // As it is here until then
        CHECK(find(merged, LAMP).get("parent").isNothing());
        const core::Result<Data> kept = objects::settle(merged, conflicts.front(), Side::THERE);
        REQUIRE(kept.isOk());
        CHECK(find(kept.getValue(), DOOR).isGroup());
        CHECK(objects::findSide(kept.getValue(), conflicts.front()) == Side::THERE);
        CHECK(list(objects::settle(kept.getValue(), conflicts.front(), Side::HERE).getValue()) == "Lamp");

        const Data turned = merge(base, there, gone);
        REQUIRE(conflictsOf(turned).size() == 1);
        CHECK(list(turned) == list(there));
        const core::Result<Data> deleted = objects::settle(turned, conflictsOf(turned).front(), Side::THERE);
        REQUIRE(deleted.isOk());
        CHECK(list(deleted.getValue()) == "Lamp"); // Which stays, even when it was inside
        CHECK(find(deleted.getValue(), LAMP).get("parent").isNothing());
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("two things that were put inside each other don't both go")
{
    core::resetFailedAsserts();
    const Data base = scene({ object(BARN, "Barn"), object(SHED, "Shed"), object(TREE, "Tree") });
    const Data here = scene({ object(SHED, "Shed"), object(BARN, "Barn", SHED), object(TREE, "Tree") });
    const Data there = scene({ object(BARN, "Barn"), object(SHED, "Shed", BARN), object(TREE, "Tree") });
    const Data merged = merge(base, here, there);
    CHECK(list(merged) == "Shed Barn Tree");
    REQUIRE(conflictsOf(merged).size() == 1);
    const Conflict conflict = conflictsOf(merged).front();
    CHECK(conflict.what == "inside");
    CHECK(objects::describeSide(conflict, Side::HERE, objects::SceneNames(merged, readFile)) == "nothing");
    CHECK_FALSE(objects::settle(merged, conflict, Side::THERE).isOk()); // Until the barn is out of the shed
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what's different about something from a prefab is merged as well")
{
    core::resetFailedAsserts();
    const std::string bulb = convert(BULB, POST);
    const std::string glow = convert(GLOW, POST);
    const auto rename = [](const std::string& name) { return std::string("{\"id\":\"") + POST + "\",\"values\":{\"name\":\"" + name + "\"}}"; };
    const auto brighten = [&bulb, &glow](const std::string& to) { return "{\"id\":\"" + bulb + "\",\"components\":[{\"id\":\"" + glow + "\",\"values\":{\"intensity\":" + to + "}}]}"; };
    const Data base = scene({ instance(POST) });
    const Data merged = merge(base, scene({ instance(POST, rename("Corner")) }), scene({ instance(POST, brighten("3.0")) }));
    CHECK(conflictsOf(merged).empty());
    CHECK(find(merged, POST).get("changes").getCount() == 2);

    const Data both = merge(base, scene({ instance(POST, brighten("2.0")) }), scene({ instance(POST, brighten("3.0")) }));
    REQUIRE(conflictsOf(both).size() == 1);
    const Conflict conflict = conflictsOf(both).front();
    CHECK(conflict.name == "Post/Bulb");
    CHECK(conflict.what == "Light.intensity");
    CHECK(conflict.getShown() == bulb);
    CHECK(find(objects::settle(both, conflict, Side::THERE).getValue(), POST).write() == find(scene({ instance(POST, brighten("3.0")) }), POST).write());

    // Back to the prefab's while the other changes it, and a part taken away while the other changes that
    CHECK(conflictsOf(merge(scene({ instance(POST, brighten("2.0")) }), base, scene({ instance(POST, brighten("3.0")) }))).size() == 1);
    Data without = base;
    Data removed = Data::makeList();
    removed.add(bulb);
    without = set(without, POST, "removed", removed);
    checkBothWays(base, without, scene({ instance(POST, brighten("3.0")) }), 1);
    checkBothWays(base, without, scene({ instance(POST, rename("Corner")) }), 0);

    // Something put inside a part of it comes after it, wherever it was added
    const Data here = scene({ instance(POST), object(TREE, "Tree") });
    const Data there = scene({ instance(POST), object(SHED, "Shed", bulb) });
    CHECK(list(merge(base, here, there)) == "instance Shed Tree");
    CHECK(list(merge(base, there, here)) == "instance Shed Tree");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what changed in a scene is said by name")
{
    core::resetFailedAsserts();
    const std::string bulb = convert(BULB, POST);
    const std::string glow = convert(GLOW, POST);
    const Data before = scene({ object(LAMP, "Lamp", {}, light(2.0)), object(BARN, "Barn"), object(DOOR, "Door", BARN), instance(POST) });
    const Data after = scene({ object(BARN, "Barn"), object(LAMP, "Lamp", BARN, light(4.0)), instance(POST, "{\"id\":\"" + bulb + "\",\"components\":[{\"id\":\"" + glow + "\",\"values\":{\"intensity\":3.0}}]}"), object(TREE, "Tree"), object(SHED, "Shed", TREE) });
    const std::vector<std::string> wanted = { "added Tree", "deleted Barn/Door", "Barn/Lamp: moved into Barn", "Barn/Lamp Light.intensity: 2.0 to 4.0", "Post/Bulb Light.intensity: 3.0, unlike its prefab" };
    CHECK(objects::compareScenes(before, after, readFile) == wanted);
    CHECK(objects::compareScenes(before, before, readFile).empty());
    const std::string dim = std::string("{\"type\":\"Light\",\"id\":\"") + LIGHT + "\",\"on\":true,\"values\":{\"kind\":\"point\"}}";
    const Data older = scene({ object(LAMP, "Lamp", {}, dim), object(BARN, "Barn"), object(DOOR, "Door", BARN), instance(POST) }); // From before lights had an intensity
    CHECK(objects::compareScenes(older, before, readFile) == std::vector<std::string>{ "Lamp Light: now lists intensity 2.0" });
    const Data bare = scene({ object(LAMP, "Lamp"), object(BARN, "Barn"), object(DOOR, "Door", BARN), instance(POST) });
    CHECK(objects::compareScenes(before, bare, readFile) == std::vector<std::string>{ "Lamp: took away Light" });
    CHECK(objects::compareScenes(bare, before, readFile) == std::vector<std::string>{ "Lamp: added Light" });
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a merged scene opens with everything where it was put")
{
    core::resetFailedAsserts();
    const Data base = makeBase();
    const Data here = scene({ object(LAMP, "Lamp", {}, light()), object(BARN, "Barn"), object(DOOR, "Door", BARN), object(TREE, "Tree", DOOR) });
    const Data there = scene({ object(SHED, "Shed"), object(BARN, "Barn", SHED), object(DOOR, "Door", BARN), object(LAMP, "Lamp", {}, light()) });
    objects::World world;
    REQUIRE(world.load(merge(base, here, there)).isOk());
    std::string paths;
    for (const objects::GameObject* pObject : world.list())
    {
        paths += pObject->getPath() + " ";
    }
    CHECK(paths == "Shed Shed/Barn Shed/Barn/Door Shed/Barn/Door/Tree Lamp ");
    CHECK(core::getNumFailedAsserts() == 0);
}
