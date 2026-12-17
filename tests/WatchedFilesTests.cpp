#include <doctest/doctest.h>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <string>
#include <thread>

#include <engine/Tilemap.h>
#include <engine/WatchedFiles.h>

#include "../libs/engine/src/FileWatcher.h"

namespace
{
    namespace fs = std::filesystem;

    void write(const fs::path& path, const std::string& text)
    {
        // Windows only notes when a file was written to the nearest few milliseconds, so two edits need to be further apart
        std::this_thread::sleep_for(std::chrono::milliseconds(40));
        fs::create_directories(path.parent_path());
        std::ofstream file(path, std::ios::binary);
        file << text;
    }

    std::string read(const fs::path& path)
    {
        std::ifstream file(path, std::ios::binary);
        return { std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>() };
    }

    template<typename Check>
    bool waitFor(const Check& check)
    {
        for (int i = 0; i < 500; i++)
        {
            if (check())
            {
                return true;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        return false;
    }

    struct Project
    {
        fs::path root = fs::absolute("test_live");

        Project()
        {
            fs::remove_all(root);
            write(root / "one/assets/a.txt", "a");
            write(root / "two/assets/a.txt", "another a");
            write(root / "bin/assets/a.txt", "a");
            write(root / "bin/assets/own.txt", "own");
            write(root / "bin/live_reload.txt",
                  "project|" + root.string() + "\r\npython|\r\ngraphics|opengl\r\ncopied|assets|" + (root / "two/assets").string() + "\r\ncopied|assets|" + (root / "one/assets").string() + "\n");
            engine::FileWatcher::getInstance().start((root / "bin").string());
        }
        Project(const Project&) = delete;
        Project& operator=(const Project&) = delete;
        ~Project()
        {
            engine::FileWatcher::getInstance().stop();
            std::error_code error;
            fs::remove_all(root, error);
        }
    };
}

TEST_CASE("Files edited in the project are copied beside the game, which then reads them again")
{
    const Project project;
    const std::string copied = (project.root / "bin/assets/a.txt").string();
    engine::WatchedFiles files;
    engine::WatchedFiles others;
    files.add(copied);
    others.add((project.root / "bin/assets/own.txt").string());
    others.add((project.root / "bin/assets/missing.txt").string());
    CHECK_FALSE(files.haveChanged());

    write(project.root / "one/assets/a.txt", "a, but better");
    REQUIRE(waitFor([&files] { return files.haveChanged(); }));
    CHECK(read(copied) == "a, but better");
    CHECK_FALSE(files.haveChanged());
    CHECK_FALSE(others.haveChanged());

    // Another game's file by the same name has nothing to do with it
    write(project.root / "two/assets/a.txt", "a, but worse");
    write(project.root / "bin/assets/own.txt", "its own, edited");
    REQUIRE(waitFor([&others] { return others.haveChanged(); }));
    CHECK_FALSE(files.haveChanged());
    CHECK(read(copied) == "a, but better");

    // One that wasn't there before
    write(project.root / "bin/assets/missing.txt", "found");
    CHECK(waitFor([&others] { return others.haveChanged(); }));
}

TEST_CASE("Tilemaps load again when they're edited, unless there's a mistake")
{
    const Project project;
    const fs::path path = project.root / "bin/assets/map.tmj";
    const std::string start = R"({"orientation":"orthogonal","width":2,"height":1,"tilewidth":8,"tileheight":8,"layers":[{"type":"tilelayer","name":"ground","width":2,"height":1,"data":[)";
    write(path, start + "1,2]}]}");
    engine::Tilemap map;
    REQUIRE(map.read(path.string()));
    CHECK_FALSE(map.reloadIfEdited());
    write(path, start + "5,6]}]}");
    REQUIRE(waitFor([&map] { return map.reloadIfEdited(); }));
    CHECK(map.getTile(0, 1, 0).getNumber() == 6);
    write(path, start);
    CHECK_FALSE(waitFor([&map] { return map.reloadIfEdited() || map.getWidth() != 2; }));
    CHECK(map.getTile(0, 1, 0).getNumber() == 6);
    write(path, start + "7,8]}]}");
    CHECK(waitFor([&map] { return map.reloadIfEdited(); }));
}
