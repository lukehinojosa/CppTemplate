#pragma once

#include <string>
#include <vector>

#include <core/Result.h>
#include <engine/ChildProgram.h>

namespace editor
{
    // A game that the editor can open. It's any folder with a <name>.project file, which says what the game is called and
    // which target of the build it is.
    struct Project
    {
        std::string name; // Such as "Creature Caves"
        std::string target; // Such as "creature_caves"
        std::string folder;
        std::string file{}; // The one that says all this
        std::string version = "1.0";
        std::string maker{}; // Who made it, which players find their saves under
    };

    // Where everything is on this computer, which the build writes beside the editor
    struct Workplace
    {
        std::string folder; // The one with every project in it
        std::string buildFolder;
        std::string gamesFolder; // Where built games are, as libraries
        std::string ending; // Of those libraries, such as ".dll"
        std::string engine; // The library that the editor and games share
        std::string editor; // The program itself
        std::string command; // The one that tells it what to do from a terminal
        std::string code; // Such as CLion or Visual Studio Code, or empty when neither was found
        std::string cmake;
        std::string ninja{}; // Which CMake builds with
        std::string python{}; // What reaches headsets and phones, or empty when it wasn't found
        std::string personalFolder{}; // See PersonalFolder.h
        std::vector<engine::ChildProgram::Variable> variables; // What the compiler needs in its environment
    };

    core::Result<Workplace> readWorkplace(const std::string& path);
    core::Result<Project> readProject(const std::string& path);
    // What it's called, its version and its maker, leaving anything else in its file as it is
    core::Result<bool> writeProject(const Project& project);
    // Every one in a folder and those inside it, by name. Build folders and hidden ones are left out.
    std::vector<Project> findProjects(const std::string& folder);
    // By its target or name, or null
    const Project* findProject(const std::vector<Project>& projects, const std::string& name);
    // The library it's built as, whether or not it's there yet
    std::string getLibrary(const Workplace& workplace, const Project& project);
}
