#include "EditorTester.h"

#include <doctest/doctest.h>

#include <chrono>
#include <filesystem>
#include <string>
#include <thread>
#include <vector>

#include <core/Assert.h>
#include <editor/PackageAddress.h>
#include <editor/PackageFetcher.h>
#include <editor/PackageInfo.h>
#include <editor/PackageMaker.h>
#include <editor/Packages.h>
#include <engine/Storage.h>
#include <engine/Version.h>

#include "../libs/editor/src/Files.h"
#include "../libs/editor/src/PackagesWindow.h"

using core::Data;
using editor::AddedPackage;
using editor::PackageAddress;
using editor::PackageInfo;
using editor::PackageMaker;
using editor::Packages;

namespace
{
    // Where others keep theirs, beside the project
    const std::string SHELF = std::filesystem::absolute("editor_package_tests").generic_string();

    struct ShelfCleaner
    {
        ShelfCleaner() { clean(); }
        ~ShelfCleaner() { clean(); }
        ShelfCleaner(const ShelfCleaner&) = delete;
        ShelfCleaner& operator=(const ShelfCleaner&) = delete;
        static void clean()
        {
            std::error_code error;
            std::filesystem::remove_all(SHELF, error);
            std::filesystem::remove_all("assets/packages", error);
        }
        SceneCleaner scenes;
    };

    void write(const std::string& path, const std::string& text)
    {
        std::error_code error;
        std::filesystem::create_directories(std::filesystem::path(path).parent_path(), error);
        REQUIRE(engine::writeText(path, text));
    }

    std::string findSource(const std::string& path)
    {
        return std::string(FOLDER) + "/" + path;
    }

    std::string readSource(const std::string& path)
    {
        return editor::readWhole(findSource(path));
    }

    [[nodiscard]] bool isThere(const std::string& path)
    {
        std::error_code error;
        return std::filesystem::exists(path, error);
    }

    const std::string TREES = SHELF + "/oak-trees";
    constexpr const char* TREE = R"({ "format": 1, "objects": [ { "id": "222f52479a03", "name": "Oak", "components": [] } ] })";

    void writeTrees(const std::string& version, const std::string& leaves, const std::string& more = {})
    {
        write(TREES + "/package.json", R"({ "id": "oak-trees", "name": "Oak Trees", "version": ")" + version + R"(", "maker": "Ada", "license": "CC0", "tags": ["forest"])" + more + " }");
        write(TREES + "/LICENSE", "Do as you like");
        write(TREES + "/assets/oak.prefab", TREE);
        write(TREES + "/assets/leaves.png", leaves);
        write(TREES + "/notes.txt", "Only for Ada");
        write(TREES + "/assets/run.bat", "Nobody should get this");
    }

    void writeBirds(const std::string& needed, bool hasCode = false)
    {
        write(SHELF + "/birds/package.json", R"({ "id": "birds", "name": "Birds", "version": "2.0", "needs": { "oak-trees": { "version": ")" + needed + R"(" } } })");
        write(SHELF + "/birds/assets/nest.prefab", R"({ "format": 1, "objects": [ { "id": "222f52479a04", "name": "Nest", "prefab": "assets/packages/oak-trees/oak.prefab" } ] })");
        if (hasCode)
        {
            write(SHELF + "/birds/src/Bird.cpp", "const objects::AddComponent<Bird> BIRD;\n");
        }
    }
}

namespace editor
{
    // What only the tests of packages need to get at
    struct PackageTester : EditorTester
    {
        PackageTester()
        {
            std::error_code error;
            editor.mWorkplace.folder = SHELF + "/engine";
            editor.mWorkplace.cmake = TEST_CMAKE;
            editor.mBuild.isAutomatic = false;
            std::filesystem::create_directories(editor.mWorkplace.folder + "/cmake", error);
            std::filesystem::copy_file(std::string(TEST_CMAKE_FOLDER) + "/FetchPackage.cmake", editor.mWorkplace.folder + "/cmake/FetchPackage.cmake", std::filesystem::copy_options::overwrite_existing, error);
            REQUIRE_FALSE(error);
            step();
        }

        // As once a frame
        void step()
        {
            editor.mChangedFiles = editor.mFiles.lookAgain();
            editor.followPackages();
        }

        // Runs a command until it has its answer
        core::Result<Data> run(const std::string& name, const std::vector<std::pair<std::string, Data>>& values = {})
        {
            core::Result<Data> started = tryTo(name, values);
            const Command* pCommand = editor.getCommands().find(name);
            REQUIRE(pCommand != nullptr);
            for (int i = 0; i < 4000 && started.isOk() && pCommand->finish != nullptr; i++)
            {
                step();
                const std::optional<core::Result<Data>> done = pCommand->finish(started.getValue());
                if (done.has_value())
                {
                    return *done;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            }
            step();
            return started;
        }

        Packages& getPackages() { return editor.mPackages; }
        const AddedPackage* findAdded(const std::string& id) { return editor.mPackages.getAdded().find(id); }
    };
}

using editor::PackageTester;

TEST_CASE("packages have ids and versions that can be compared")
{
    CHECK(editor::makePackageId("Pixel Dungeon") == "pixel-dungeon");
    CHECK(editor::makePackageId("  Ada's 2nd Oak!! ") == "adas-2nd-oak");
    CHECK(editor::makePackageId("123").empty());
    CHECK(editor::isPackageId("oak-trees-2"));
    CHECK_FALSE(editor::isPackageId("../oak"));
    CHECK_FALSE(editor::isPackageId("Oak"));
    CHECK_FALSE(editor::isPackageId("oak-"));
    CHECK(editor::isVersion("1"));
    CHECK(editor::isVersion("1.10.3"));
    CHECK_FALSE(editor::isVersion("1.2.3.4"));
    CHECK_FALSE(editor::isVersion("1."));
    CHECK_FALSE(editor::isVersion("v1.2"));
    CHECK(editor::compareVersions("1.10", "1.9") > 0);
    CHECK(editor::compareVersions("1.0", "1") == 0);
    CHECK(editor::fitsVersion("1.2", "1.4"));
    CHECK_FALSE(editor::fitsVersion("1.2", "1.1"));
    CHECK_FALSE(editor::fitsVersion("1.2", "2.0"));
    CHECK_FALSE(editor::fitsVersion("0.2", "0.3")); // Before the first whole version, anything may change
    CHECK(editor::fitsVersion("", "0.3"));
    CHECK(editor::isVersion(engine::getVersion()));
}

TEST_CASE("addresses of packages are folders, archives, links or kept in Git")
{
    using Kind = PackageAddress::Kind;
    const auto read = [](const std::string& text) { return PackageAddress::read(text, "C:/game"); };
    CHECK(read("https://example.com/oak.zip").getValue().kind == Kind::LINK);
    CHECK(read("https://github.com/ada/trees").getValue().kind == Kind::GIT);
    CHECK(read("git@github.com:ada/trees.git").getValue().kind == Kind::GIT);
    const PackageAddress oak = read("https://github.com/ada/trees.git?path=/oak#v1.2").getValue();
    CHECK(oak.place == "https://github.com/ada/trees.git");
    CHECK(oak.inside == "oak");
    CHECK(oak.version == "v1.2");
    CHECK(oak.write() == "https://github.com/ada/trees.git?path=oak#v1.2");
    CHECK(read("shared/packs").getValue().kind == Kind::FOLDER);
    CHECK(read("shared/oak.zip").getValue().kind == Kind::ZIP);
    for (const char* pBad : { "", "http://example.com/oak.zip", "--upload-pack=x", "ext::sh -c touch", "https://a.com/x.git?path=../..", "https://a.com/x.git#--upload", "file:///etc", "https://a.com/$(x)" })
    {
        INFO(std::string(pBad));
        CHECK_FALSE(read(pBad).isOk());
    }
    PackageAddress near = { .place = "/work/engine/packages/camp" };
    CHECK(near.writeFrom("/work/engine/examples/yard", "/work/engine") == "../../packages/camp");
    CHECK(near.writeFrom("/home/ada/yard", "/work/engine") == "/work/engine/packages/camp");
}

TEST_CASE("what a package says about itself is checked")
{
    const auto read = [](const std::string& text) { return PackageInfo::read(Data::read(text).getValue()); };
    const PackageInfo info = read(R"({ "name": "Oak Trees", "version": "1.4", "licence": "CC0", "page": "javascript:1", "needs": { "wind": "1.0", "sky": { "version": "2.1", "from": "https://a.com/sky" } }, "libraries": ["paths", "a b"] })").getValue();
    CHECK(info.id == "oak-trees");
    CHECK(info.license == "CC0");
    CHECK(info.page.empty());
    REQUIRE(info.needs.size() == 2);
    CHECK(info.needs[0].version == "1.0");
    CHECK(info.needs[1].from == "https://a.com/sky");
    CHECK(info.libraries == std::vector<std::string>{ "paths" });
    CHECK(PackageInfo::read(info.write()).getValue().write().write() == info.write().write());
    CHECK_FALSE(read(R"({ "id": "../../x", "name": "Oak" })").isOk());
    CHECK_FALSE(read(R"({ "name": "Oak", "version": "new" })").isOk());
    CHECK_FALSE(read(R"({ "name": "Oak", "needs": { "oak": "1.0" } })").isOk());
    CHECK_FALSE(read("{}").isOk());
}

TEST_CASE("a package from a folder is put in the project, and only what belongs to it")
{
    const ShelfCleaner cleaner;
    writeTrees("1.0", "green");
    PackageTester tester;
    const core::Result<Data> added = tester.run("package add", { { "what", TREES } });
    INFO(added.getError());
    REQUIRE(added.isOk());
    CHECK(added.getValue().get("added").at(0).getText() == "Oak Trees 1.0");
    CHECK(readSource("assets/packages/oak-trees/leaves.png") == "green");
    CHECK(readSource("packages/oak-trees/LICENSE") == "Do as you like");
    CHECK_FALSE(isThere(findSource("packages/oak-trees/notes.txt")));
    CHECK_FALSE(isThere(findSource("assets/packages/oak-trees/run.bat")));
    const AddedPackage* pAdded = tester.findAdded("oak-trees");
    REQUIRE(pAdded != nullptr);
    CHECK(pAdded->contents.describe() == "1 thing and 1 picture");
    CHECK(tester.getPackages().getAdded().listChanged(*pAdded).empty());
    CHECK(tester.ask("package info", { { "name", "Oak Trees" } }).get("license").getText() == "CC0");

    tester.ask("package remove", { { "name", "oak-trees" } });
    CHECK(tester.findAdded("oak-trees") == nullptr);
    CHECK_FALSE(isThere(findSource("assets/packages/oak-trees")));
    CHECK_FALSE(isThere(findSource("packages/oak-trees")));
    CHECK_FALSE(tester.tryTo("package remove", { { "name", "oak-trees" } }).isOk());
    CHECK_FALSE(tester.tryTo("package add", { { "what", "no such thing" } }).isOk());
}

TEST_CASE("line endings that Git changed don't count as a change")
{
    const ShelfCleaner cleaner;
    writeTrees("1.0", "green\nleaves\n");
    PackageTester tester;
    REQUIRE(tester.run("package add", { { "what", TREES } }).isOk());
    write(findSource("assets/packages/oak-trees/leaves.png"), "green\r\nleaves\r\n");
    CHECK(tester.getPackages().getAdded().listChanged(*tester.findAdded("oak-trees")).empty());
    write(findSource("assets/packages/oak-trees/leaves.png"), "red\r\nleaves\r\n");
    CHECK(tester.getPackages().getAdded().listChanged(*tester.findAdded("oak-trees")).size() == 1);
}

TEST_CASE("a newer version asks which of the files that were changed here to keep")
{
    const ShelfCleaner cleaner;
    writeTrees("1.0", "green");
    write(TREES + "/assets/old.png", "old");
    PackageTester tester;
    REQUIRE(tester.run("package add", { { "what", TREES } }).isOk());
    CHECK_FALSE(tester.tryTo("package update").isOk()); // There's none
    write(findSource("assets/packages/oak-trees/leaves.png"), "my own red");
    write(findSource("assets/here.prefab"), R"({ "format": 1, "objects": [ { "id": "222f52479a05", "name": "Picture", "components": [ { "type": "Sprite", "id": "222f52479a06", "on": true, "values": { "file": "assets/packages/oak-trees/old.png" } } ] } ] })");
    writeTrees("1.1", "yellow");
    std::filesystem::remove(TREES + "/assets/old.png");
    CHECK(tester.ask("package info", { { "name", "oak-trees" } }).get("newer").getText() == "1.1");

    const core::Result<Data> asked = tester.run("package update");
    REQUIRE_FALSE(asked.isOk());
    CHECK(asked.getError().find("assets/packages/oak-trees/leaves.png") != std::string::npos);
    CHECK(readSource("assets/packages/oak-trees/leaves.png") == "my own red");
    CHECK(tester.findAdded("oak-trees")->info.version == "1.0");

    SUBCASE("mine")
    {
        const core::Result<Data> updated = tester.run("package update", { { "changed", "keep" } });
        INFO(updated.getError());
        REQUIRE(updated.isOk());
        CHECK(readSource("assets/packages/oak-trees/leaves.png") == "my own red");
        CHECK(tester.getPackages().getAdded().listChanged(*tester.findAdded("oak-trees")).size() == 1);
        CHECK(updated.getValue().get("gone, but still used").at(0).getText() == "assets/packages/oak-trees/old.png");
    }
    SUBCASE("theirs, after being asked")
    {
        REQUIRE(tester.run("package answer", { { "changed", "replace" } }).isOk());
        CHECK(readSource("assets/packages/oak-trees/leaves.png") == "yellow");
    }
    CHECK(tester.findAdded("oak-trees")->info.version == "1.1");
    CHECK_FALSE(tester.tryTo("package update").isOk());
}

TEST_CASE("what a package needs comes along, and goes with it")
{
    const ShelfCleaner cleaner;
    writeTrees("1.4", "green");
    writeBirds("1.2");
    PackageTester tester;
    const core::Result<Data> alone = tester.run("package add", { { "what", SHELF + "/birds" } });
    REQUIRE_FALSE(alone.isOk());
    CHECK(alone.getError().find("needs oak-trees 1.2") != std::string::npos);
    CHECK(tester.findAdded("birds") == nullptr);

    tester.ask("package source add", { { "place", SHELF }, { "name", "Ours" } });
    tester.step();
    CHECK_FALSE(tester.tryTo("package source add", { { "place", SHELF } }).isOk());
    CHECK(tester.ask("package find", { { "text", "ada FOREST" } }).has("oak-trees"));
    CHECK_FALSE(tester.tryTo("package find", { { "text", "submarine" } }).isOk());
    const core::Result<Data> added = tester.run("package add", { { "what", "birds" } });
    INFO(added.getError());
    REQUIRE(added.isOk());
    REQUIRE(tester.findAdded("oak-trees") != nullptr);
    CHECK_FALSE(tester.findAdded("oak-trees")->isAskedFor);
    CHECK(tester.findAdded("birds")->isAskedFor);

    const core::Result<Data> needed = tester.tryTo("package remove", { { "name", "oak-trees" } });
    REQUIRE_FALSE(needed.isOk());
    CHECK(needed.getError().find("Birds needs it") != std::string::npos);
    CHECK(tester.ask("package remove", { { "name", "birds" } }).getCount() == 2);
    CHECK(tester.getPackages().getAdded().getAll().empty());
    tester.ask("package source remove", { { "name", "Ours" } });
    tester.step();
    CHECK_FALSE(tester.tryTo("package find").isOk());
}

TEST_CASE("packages that don't go together say so")
{
    const ShelfCleaner cleaner;
    writeTrees("2.0", "green");
    writeBirds("1.2");
    PackageTester tester;
    REQUIRE(tester.run("package add", { { "what", TREES } }).isOk());
    tester.ask("package source add", { { "place", SHELF } });
    tester.step();
    const core::Result<Data> clash = tester.run("package add", { { "what", "birds" } });
    REQUIRE_FALSE(clash.isOk());
    CHECK(clash.getError().find("oak-trees") != std::string::npos);
    CHECK(tester.findAdded("birds") == nullptr);

    writeTrees("9.0", "green", R"(, "engine": "99.0")");
    const core::Result<Data> newer = tester.run("package add", { { "what", TREES } });
    REQUIRE_FALSE(newer.isOk());
    CHECK(newer.getError().find("needs version 99.0 of the engine") != std::string::npos);
    CHECK(tester.findAdded("oak-trees")->info.version == "2.0");
}

TEST_CASE("code only comes along once somebody trusts it")
{
    const ShelfCleaner cleaner;
    writeTrees("1.2", "green");
    writeBirds("1.0", true);
    PackageTester tester;
    tester.ask("package source add", { { "place", SHELF } });
    tester.step();
    const core::Result<Data> asked = tester.run("package add", { { "what", "birds" } });
    REQUIRE_FALSE(asked.isOk());
    CHECK(asked.getError().find("--trust yes") != std::string::npos);
    CHECK(tester.getPackages().getQuestion() == Packages::Question::CODE);
    CHECK_FALSE(isThere(findSource("packages/birds")));
    tester.ask("package stop");
    CHECK(tester.getPackages().getQuestion() == Packages::Question::NONE);
    REQUIRE(tester.run("package add", { { "what", "birds" }, { "trust", true } }).isOk());
    CHECK(readSource("packages/birds/src/Bird.cpp").find("AddComponent<Bird>") != std::string::npos);
    CHECK(tester.getPackages().hasNewCode());

    write(findSource("assets/tree.scene"), "{ \"format\": 1, \"objects\": [ { \"components\": [ {\n \"type\": \"Bird\" } ] } ] }");
    tester.step();
    const core::Result<Data> used = tester.tryTo("package remove", { { "name", "birds" } });
    REQUIRE_FALSE(used.isOk());
    CHECK(used.getError().find("assets/tree.scene:2") != std::string::npos);
    CHECK(tester.ask("package remove", { { "name", "birds" }, { "anyway", true } }).getCount() == 2);

    write(findSource("src/Mine.cpp"), "const objects::AddComponent<Bird> MINE;\n");
    tester.step();
    const core::Result<Data> twice = tester.run("package add", { { "what", "birds" }, { "trust", true } });
    REQUIRE_FALSE(twice.isOk());
    CHECK(twice.getError().find("src/Mine.cpp") != std::string::npos);
}

TEST_CASE("art without a word about it becomes a package as well")
{
    const ShelfCleaner cleaner;
    const std::string pack = SHELF + "/Tiny Forest";
    write(pack + "/Tiles/grass & moss.PNG", "moss");
    write(pack + "/__MACOSX/Tiles/._grass.png", "nothing");
    write(pack + "/License.txt", "CC0");
    write(pack + "/setup.exe", "no");
    PackageTester tester;
    const core::Result<Data> added = tester.run("package add", { { "what", pack } });
    INFO(added.getError());
    REQUIRE(added.isOk());
    CHECK(readSource("assets/packages/tiny-forest/Tiles/grass - moss.png") == "moss");
    CHECK(readSource("packages/tiny-forest/LICENSE.txt") == "CC0");
    CHECK(tester.findAdded("tiny-forest")->files.size() == 3);
    write(SHELF + "/empty/notes.txt", "nothing");
    CHECK_FALSE(tester.run("package add", { { "what", SHELF + "/empty" } }).isOk());
}

TEST_CASE("packages are made of some things and all that they use")
{
    const ShelfCleaner cleaner;
    writeTrees("1.4", "green");
    PackageTester tester;
    REQUIRE(tester.run("package add", { { "what", TREES } }).isOk());
    write(findSource("assets/barn/barn.prefab"), "{ \"format\": 1, \"objects\": [ { \"id\": \"1\", \"name\": \"Barn\", \"components\": [\n{ \"type\": \"Creak\", \"values\": { \"file\": \"assets/barn/barn.obj\", \"near\": \"assets/packages/oak-trees/oak.prefab\" } },\n{ \"type\": \"Effect\", \"values\": { \"effect\": \"smoke\" } },\n{ \"type\": \"Sound\", \"values\": { \"file\": \"creak\" } } ] } ] }");
    write(findSource("assets/barn/barn.obj"), "mtllib barn.mtl\nv 0 0 0\n");
    write(findSource("assets/barn/barn.mtl"), "newmtl wood\nmap_Kd wood.png\n");
    write(findSource("assets/barn/wood.png"), "wood");
    write(findSource("assets/barn/other.png"), "not used");
    write(findSource("assets/barn/barn.obj.import"), R"({ "surfaces": { "wood": "assets/shared.png" } })");
    write(findSource("assets/shared.png"), "shared");
    write(findSource("src/Creak.cpp"), "#include \"parts/Hinge.h\"\nconst objects::AddComponent<Creak> CREAK;\n");
    write(findSource("src/parts/Hinge.h"), "#pragma once\n");
    write(findSource("src/parts/Hinge.cpp"), "#include \"Hinge.h\"\n");
    tester.step();

    const Data gathered = tester.ask("package gather", { { "things", "barn.prefab" } });
    CHECK(gathered.get("files").getCount() == 5);
    CHECK(gathered.get("files").get("assets/barn/wood.png").getText() == "used by assets/barn/barn.mtl");
    CHECK_FALSE(gathered.get("files").has("assets/barn/other.png"));
    CHECK(gathered.get("code").getCount() == 3);
    CHECK(gathered.get("needs").get("oak-trees").getText() == "1.4");
    REQUIRE(gathered.get("notes").getCount() == 2); // The sound, which is the game's own, and where the trees are from
    const std::string into = SHELF + "/made";
    const core::Result<Data> made = tester.run("package make", { { "name", "Old Barn" }, { "things", "barn.prefab" }, { "maker", "Bo" }, { "license", "MIT" }, { "into", into }, { "as", "folder" } });
    INFO(made.getError());
    REQUIRE(made.isOk());
    const std::string place = into + "/old-barn";
    const std::string prefab = editor::readWhole(place + "/assets/barn/barn.prefab");
    CHECK(prefab.find("\"assets/packages/old-barn/barn/barn.obj\"") != std::string::npos);
    CHECK(prefab.find("\"assets/packages/oak-trees/oak.prefab\"") != std::string::npos);
    CHECK(editor::readWhole(place + "/assets/barn/barn.obj.import").find("assets/packages/old-barn/shared.png") != std::string::npos);
    CHECK(editor::readWhole(place + "/src/Creak.cpp").find("#include \"Hinge.h\"") != std::string::npos);
    CHECK(editor::readWhole(place + "/LICENSE").find(" Bo\n") != std::string::npos);
    const PackageInfo info = PackageInfo::readFolder(place).getValue();
    CHECK(info.engine == std::string(engine::getVersion()));
    REQUIRE(info.needs.size() == 1);

    // Again, with a newer version in the same place, which keeps the one before in the trash
    REQUIRE(tester.run("package make", { { "name", "Old Barn" }, { "version", "1.1" }, { "things", "barn.prefab" }, { "into", into }, { "as", "folder" } }).isOk());
    CHECK(PackageInfo::readFolder(place).getValue().version == "1.1");
    write(into + "/taken/mine.txt", "mine");
    CHECK_FALSE(tester.run("package make", { { "name", "Taken" }, { "things", "barn.prefab" }, { "into", into }, { "as", "folder" } }).isOk());
    CHECK(isThere(into + "/taken/mine.txt"));
    const core::Result<Data> entry = tester.tryTo("package entry", { { "folder", place }, { "from", "https://example.com/barn.zip" } });
    REQUIRE(entry.isOk());
    CHECK(entry.getValue().get("code").getFlag());
}

TEST_CASE("a package goes into a .zip and comes out of it the same")
{
    const ShelfCleaner cleaner;
    PackageTester tester;
    write(findSource("assets/post.prefab"), TREE);
    write(findSource("assets/post.png"), "post");
    tester.step();
    const core::Result<Data> made = tester.run("package make", { { "name", "Post" }, { "things", "assets/post.prefab, assets/post.png" }, { "into", SHELF } });
    INFO(made.getError());
    REQUIRE(made.isOk());
    const std::string zip = SHELF + "/post-1.0.zip";
    REQUIRE(isThere(zip));
    const core::Result<Data> added = tester.run("package add", { { "what", zip } });
    INFO(added.getError());
    REQUIRE(added.isOk());
    CHECK(readSource("assets/packages/post/post.png") == "post");
    CHECK(readSource("assets/packages/post/post.prefab") == TREE);
}

TEST_CASE("archives that would write outside their folder aren't opened")
{
    const ShelfCleaner cleaner;
    PackageTester tester;
    write(SHELF + "/evil/in/a.png", "in");
    write(SHELF + "/evil/out.png", "out");
    const std::string zip = SHELF + "/evil.zip";
    engine::ChildProgram tar;
    const std::string script = SHELF + "/pack.cmake";
    write(script, "execute_process(COMMAND \"${CMAKE_COMMAND}\" -E tar cf \"" + zip + "\" --format=zip -- a.png ../out.png WORKING_DIRECTORY \"" + SHELF + "/evil/in" + "\")\n");
    REQUIRE(tar.start({ TEST_CMAKE, "-P", script }, {}));
    while (tar.isRunning())
    {
        (void)tar.readLines();
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    REQUIRE(isThere(zip));
    const core::Result<Data> added = tester.run("package add", { { "what", zip } });
    REQUIRE_FALSE(added.isOk());
    CHECK(added.getError().find("isn't safe to open") != std::string::npos);
    write(SHELF + "/broken.zip", "not one");
    CHECK_FALSE(tester.run("package add", { { "what", SHELF + "/broken.zip" } }).isOk());
}

TEST_CASE("lists of packages say where each of them is")
{
    const ShelfCleaner cleaner;
    writeTrees("1.0", "green");
    write(SHELF + "/list/list.json", R"({ "packages": [ { "id": "oak-trees", "name": "Oak Trees", "version": "1.0", "from": "../oak-trees", "inside": "1 thing" }, { "id": "Not One" }, { "id": "rocks", "name": "Rocks", "version": "3.0", "code": true, "from": "https://example.com/rocks.zip" } ] })");
    PackageTester tester;
    tester.ask("package source add", { { "place", SHELF + "/list" } });
    tester.step();
    const Data found = tester.ask("package find");
    CHECK(found.getCount() == 2);
    CHECK(found.get("rocks").get("code").getFlag());
    CHECK(tester.run("package add", { { "what", "Oak Trees" } }).isOk());
    CHECK(tester.ask("package find").get("oak-trees").get("in the project").getText() == "1.0");
}

TEST_CASE("the newest version in Git is what's added, and a newer one is noticed")
{
    const ShelfCleaner cleaner;
    writeTrees("1.0", "green");
    PackageTester tester;
    const auto git = [](const std::vector<std::string>& words)
    {
        std::vector<std::string> arguments = { "git", "-C", TREES, "-c", "user.name=Test", "-c", "user.email=test@example.com" };
        arguments.insert(arguments.end(), words.begin(), words.end());
        engine::ChildProgram program;
        if (!program.start(arguments, {}))
        {
            return false;
        }
        while (program.isRunning())
        {
            (void)program.readLines();
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
        return program.getExitCode() == 0;
    };
    if (!git({ "init", "--quiet" }))
    {
        MESSAGE("there's no Git here, so this wasn't tried");
        return;
    }
    REQUIRE(git({ "add", "." }));
    REQUIRE(git({ "commit", "--quiet", "-m", "One" }));
    REQUIRE(git({ "tag", "v1.0" }));
    writeTrees("1.2", "yellow");
    REQUIRE(git({ "commit", "--quiet", "-a", "-m", "Two" }));
    REQUIRE(git({ "tag", "v1.2" }));
    writeTrees("1.3", "not finished");
    REQUIRE(git({ "commit", "--quiet", "-a", "-m", "Three" }));
    REQUIRE(isThere(TREES + "/.git"));
    const std::string address = TREES + "/.git";
    REQUIRE(tester.run("package add", { { "what", address + "#v1.0" } }).isOk());
    CHECK(tester.findAdded("oak-trees")->info.version == "1.0");
    CHECK(tester.findAdded("oak-trees")->commit.size() >= 40);
    const core::Result<Data> refreshed = tester.run("package refresh");
    REQUIRE(refreshed.isOk());
    CHECK(refreshed.getValue().get("newer").get("oak-trees").getText() == "1.2");
    const core::Result<Data> updated = tester.run("package update", { { "what", "oak-trees" } });
    INFO(updated.getError());
    REQUIRE(updated.isOk());
    CHECK(readSource("assets/packages/oak-trees/leaves.png") == "yellow");
    CHECK(tester.findAdded("oak-trees")->info.version == "1.2");
    CHECK_FALSE(isThere(findSource("packages/oak-trees/.git")));
}

TEST_CASE("the Packages window adds one, asks about its code and takes it out again")
{
    const ShelfCleaner cleaner;
    writeTrees("1.2", "green");
    writeBirds("1.0", true);
    PackageTester tester;
    tester.ask("package source add", { { "place", SHELF } });
    tester.step();
    editor::Window& window = *tester.editor.find("Packages");
    tester.editor.show(window);
    tester.frame(6);
    const auto settle = [&tester, &window]()
    {
        for (int i = 0; i < 400; i++)
        {
            window.onUpdate(1.0f / 60.0f);
            tester.step();
            tester.frame();
            if (i > 5 && !tester.getPackages().isBusy() && !tester.getPackages().getShelf().isBusy())
            {
                return;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
    };
    settle();
    tester.ask("package add", { { "what", "birds" }, { "ask", true } });
    settle();
    CHECK(tester.getPackages().getQuestion() == Packages::Question::CODE);
    tester.ask("package answer", { { "trust", true }, { "ask", true } });
    settle();
    CHECK(tester.findAdded("birds") != nullptr);
    static_cast<editor::PackagesWindow&>(window).startMaking({ "assets/packages/birds/nest.prefab" });
    settle();
    tester.frame(4);
    tester.ask("package remove", { { "name", "birds" } });
    settle();
    CHECK(tester.findAdded("birds") == nullptr);
    CHECK(tester.findAdded("oak-trees") == nullptr);
}
