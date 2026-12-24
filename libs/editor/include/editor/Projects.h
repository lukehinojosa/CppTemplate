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
    };

    // Where everything is on this computer, which the build writes beside the editor
    struct Workplace
    {
        std::string folder; // The one with every project in it
        std::string buildFolder;
        std::string gamesFolder; // Where built games are, as libraries
        std::string ending; // Of those libraries, such as ".dll"
        std::string engine; // The library that the editor and games share
        std::string cmake;
        std::vector<engine::ChildProgram::Variable> variables; // What the compiler needs in its environment
    };

    core::Result<Workplace> readWorkplace(const std::string& path);
    core::Result<Project> readProject(const std::string& path);
    // Every one in a folder and those inside it, by name. Build folders and hidden ones are left out.
    std::vector<Project> findProjects(const std::string& folder);
    // By its target or name, or null
    const Project* findProject(const std::vector<Project>& projects, const std::string& name);
    // The library it's built as, whether or not it's there yet
    std::string getLibrary(const Workplace& workplace, const Project& project);
}
