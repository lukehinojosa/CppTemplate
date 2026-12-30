#include "editor/Projects.h"

#include <algorithm>
#include <filesystem>

#include <core/Assert.h>
#include <engine/Storage.h>
#include <engine/Tools.h>

#include "editor/PersonalFolder.h"

namespace editor
{
    namespace
    {
        constexpr const char* ENDING = ".project";
        constexpr int DEEPEST = 4; // Folders inside folders
    }

    core::Result<Workplace> readWorkplace(const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        const core::Result<core::Data> read = engine::readData(path);
        if (!read.isOk())
        {
            return core::Result<Workplace>::failure(read.getError());
        }
        const core::Data& data = read.getValue();
        Workplace workplace;
        workplace.folder = data.get("folder").getText();
        workplace.buildFolder = data.get("build").getText();
        workplace.gamesFolder = data.get("games").getText();
        workplace.ending = data.get("ending").getText();
        workplace.engine = data.get("engine").getText();
        workplace.editor = data.get("editor").getText();
        workplace.command = data.get("command").getText();
        workplace.code = data.get("code").getText();
        workplace.cmake = data.get("cmake").getText();
        workplace.ninja = data.get("ninja").getText();
        workplace.python = data.get("python").getText();
        workplace.personalFolder = findPersonalFolder();
        const core::Data& variables = data.get("variables");
        for (std::size_t i = 0; i < variables.getCount(); i++)
        {
            workplace.variables.push_back({ variables.getName(i), variables.at(i).getText() });
        }
        if (workplace.folder.empty() || workplace.gamesFolder.empty())
        {
            return core::Result<Workplace>::failure(path + " doesn't say where the projects are");
        }
        CORE_ASSERT(!workplace.folder.empty());
        return workplace;
    }

    core::Result<Project> readProject(const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        const core::Result<core::Data> read = engine::readData(path);
        if (!read.isOk())
        {
            return core::Result<Project>::failure(read.getError());
        }
        const std::filesystem::path file(path);
        Project project;
        project.target = read.getValue().get("target").getText(file.stem().string());
        project.name = read.getValue().get("name").getText(project.target);
        project.folder = file.parent_path().generic_string();
        project.file = path;
        project.version = read.getValue().get("version").getText(project.version);
        project.maker = read.getValue().get("maker").getText();
        CORE_ASSERT(!project.target.empty());
        return project;
    }

    core::Result<bool> writeProject(const Project& project)
    {
        CORE_ASSERT(!project.file.empty());
        CORE_ASSERT(!project.name.empty());
        core::Result<core::Data> read = engine::readData(project.file);
        if (!read.isOk())
        {
            return core::Result<bool>::failure(read.getError());
        }
        core::Data data = read.takeValue();
        data.set("name", project.name);
        data.set("version", project.version);
        data.set("maker", project.maker);
        return engine::writeText(project.file, data.write() + "\n") ? core::Result<bool>(true) : core::Result<bool>::failure("couldn't write " + project.file);
    }

    std::vector<Project> findProjects(const std::string& folder)
    {
        CORE_ASSERT(!folder.empty());
        std::vector<Project> projects;
        std::error_code error;
        std::filesystem::recursive_directory_iterator it(folder, std::filesystem::directory_options::skip_permission_denied, error);
        // Bounded: by how many files there are
        while (!error && it != std::filesystem::recursive_directory_iterator())
        {
            const std::filesystem::path& path = it->path();
            const std::string name = path.filename().string();
            std::error_code ignored;
            if (it->is_directory(ignored))
            {
                if (name.starts_with(".") || name == "build" || it.depth() >= DEEPEST)
                {
                    it.disable_recursion_pending();
                }
            }
            else if (path.extension() == ENDING)
            {
                const core::Result<Project> read = readProject(path.generic_string());
                if (read.isOk())
                {
                    projects.push_back(read.getValue());
                }
                else
                {
                    engine::logWarning("EDITOR: %s", read.getError().c_str());
                }
            }
            it.increment(error);
        }
        std::sort(projects.begin(), projects.end(), [](const Project& one, const Project& other) { return one.name < other.name; });
        CORE_ASSERT(std::is_sorted(projects.begin(), projects.end(), [](const Project& one, const Project& other) { return one.name < other.name; }));
        return projects;
    }

    const Project* findProject(const std::vector<Project>& projects, const std::string& name)
    {
        const auto it = std::find_if(projects.begin(), projects.end(), [&name](const Project& project) { return project.target == name || project.name == name; });
        CORE_ASSERT(it == projects.end() || !it->target.empty());
        return it != projects.end() ? &*it : nullptr;
    }

    std::string getLibrary(const Workplace& workplace, const Project& project)
    {
        CORE_ASSERT(!workplace.gamesFolder.empty());
        CORE_ASSERT(!project.target.empty());
        return workplace.gamesFolder + "/" + project.target + workplace.ending;
    }
}
