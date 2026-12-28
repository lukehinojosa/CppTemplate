#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <engine/ColorTable.h>
#include <engine/ScreenShader.h>
#include <engine/Storage.h>
#include <engine/Tools.h>
#include <imgui.h>
#include <objects/Camera.h>
#include <objects/CameraShader.h>
#include <objects/World.h>

#include "StarterShaders.h"
#include "Text.h"
#include "editor/Editor.h"

namespace editor
{
    using Outcome = core::Result<core::Data>;
    using engine::ScreenShader;
    using Kind = engine::SceneShader::Kind;

    namespace
    {
        constexpr const char* SHADER_FOLDER = "assets/shaders/";
        constexpr const char* TABLE_FOLDER = "assets/colors/";

        std::string findNewPath(const std::string& name, const std::string& folder, const std::string& ending)
        {
            CORE_ASSERT(!folder.empty() && !ending.empty());
            return ProjectFiles::tidy((ProjectFiles::isAsset(name) ? "" : folder) + name + (name.ends_with(ending) ? "" : ending));
        }

        std::string nameStarter(const StarterShader& starter)
        {
            std::string name(starter.name);
            CORE_ASSERT(!name.empty());
            std::replace(name.begin(), name.end(), '_', ' ');
            return makeLabel(name);
        }

        std::string findPathProblem(const ProjectFiles& files, const std::string& path)
        {
            CORE_ASSERT(path.empty() || path.front() != '/');
            if (!ProjectFiles::isAsset(path) || !ProjectFiles::isNameFine(std::filesystem::path(path).filename().string()))
            {
                return "its name has to be made of letters, numbers, spaces and - _ . ( ), inside the assets folder";
            }
            return files.find(path) != nullptr ? "there's a file at " + path + " already" : std::string();
        }

        // The name of the one that's clicked in a menu, or nothing
        std::string drawStarters(bool isForCamera)
        {
            std::string chosen;
            Kind before = Kind::NONE;
            for (const StarterShader& starter : listStarterShaders())
            {
                if (starter.isForCamera() != isForCamera)
                {
                    continue;
                }
                if (starter.kind != before)
                {
                    ImGui::SeparatorText(starter.kind == Kind::POINTS ? "Thousands of points" : "A picture on a Shape");
                    before = starter.kind;
                }
                if (ImGui::MenuItem(nameStarter(starter).c_str()))
                {
                    chosen = starter.name;
                }
                ImGui::SetItemTooltip("%s", starter.pHelp);
            }
            CORE_ASSERT(!isForCamera || before == Kind::NONE);
            return chosen;
        }
    }

    Outcome Editor::makeShader(const core::Data& given)
    {
        const std::string name = given.get("name").getText();
        const std::string like = given.get("like").getText(engine::SceneShader::isOne(name) ? "points" : std::string(listStarterShaders().front().name));
        const StarterShader* pStarter = findStarterShader(like);
        const std::string path = findNewPath(name, SHADER_FOLDER, pStarter != nullptr ? pStarter->getEnding() : ScreenShader::ENDING);
        const bool isOtherSort = pStarter != nullptr && engine::ShaderFile::isOne(name) && !name.ends_with(pStarter->getEnding());
        const std::string problem = pStarter == nullptr ? "there's no ready-made shader called " + like + "; \"shader starters\" lists them" : isOtherSort ? "one like " + like + " has to end in " + pStarter->getEnding() : findPathProblem(mFiles, path);
        if (!problem.empty() || pStarter == nullptr)
        {
            return Outcome::failure(problem);
        }
        const std::vector<NewFile> files = writeStarter(*pStarter, path);
        std::error_code error;
        std::filesystem::create_directories(std::filesystem::path(mFiles.getFolder() + "/" + files.back().path).parent_path(), error);
        const auto write = [this](const NewFile& file) { return engine::writeText(mFiles.getFolder() + "/" + file.path, file.text); };
        if (error || !std::all_of(files.begin(), files.end(), write))
        {
            return Outcome::failure("couldn't write " + path);
        }
        (void)mFiles.lookAgain();
        mFiles.hurry(path);
        CORE_ASSERT(mFiles.find(path) != nullptr);
        if (!given.get("use").getFlag())
        {
            return core::Data(path);
        }
        const core::Result<objects::Id> put = getChosenEdits().addFile(path);
        return put.isOk() ? Outcome(core::Data(path)) : Outcome::failure(path + " is made, but " + put.getError());
    }

    Outcome Editor::makeColorTable(const core::Data& given)
    {
        const std::string path = findNewPath(given.get("name").getText(), TABLE_FOLDER, ".png");
        const std::string problem = findPathProblem(mFiles, path);
        if (!problem.empty())
        {
            return Outcome::failure(problem);
        }
        const std::string whole = mFiles.getFolder() + "/" + path;
        std::error_code error;
        std::filesystem::create_directories(std::filesystem::path(whole).parent_path(), error);
        if (error || !engine::makeColorTable().save(whole))
        {
            return Outcome::failure("couldn't write " + path);
        }
        (void)mFiles.lookAgain();
        mFiles.hurry(path);
        CORE_ASSERT(mFiles.find(path) != nullptr);
        return core::Data(path);
    }

    void Editor::drawNewShaders(const std::string& folder)
    {
        CORE_ASSERT(ProjectFiles::isAsset(folder));
        CORE_ASSERT(mCommands.find("shader new") != nullptr);
        for (const bool isForCamera : { true, false })
        {
            if (!ImGui::BeginMenu(isForCamera ? "Camera Shader" : "Compute Shader"))
            {
                continue;
            }
            const std::string chosen = drawStarters(isForCamera);
            if (!chosen.empty())
            {
                core::Data given = core::Data::makeGroup();
                given.set("like", chosen);
                askName(isForCamera ? "New camera shader" : "New compute shader", "shader new", folder + "/", given);
            }
            ImGui::EndMenu();
        }
    }

    void Editor::drawShaderStart(bool isForCamera, const std::string& component)
    {
        if (mpProject == nullptr)
        {
            return;
        }
        CORE_ASSERT(!component.empty());
        if (ImGui::Button("Begin With...", { -1.0f, 0.0f }))
        {
            ImGui::OpenPopup("begin");
        }
        ImGui::SetItemTooltip("Makes a file in %s to change as you like", SHADER_FOLDER);
        if (!ImGui::BeginPopup("begin"))
        {
            return;
        }
        const std::string chosen = drawStarters(isForCamera);
        chosen.empty() ? void() : startShader(chosen, component);
        ImGui::EndPopup();
        CORE_ASSERT(mCommands.find("shader new") != nullptr);
    }

    void Editor::startShader(const std::string& like, const std::string& component)
    {
        const StarterShader* pStarter = findStarterShader(like);
        if (!CORE_ASSERT(pStarter != nullptr))
        {
            return;
        }
        const std::string path = findNewPath(like, SHADER_FOLDER, pStarter->getEnding());
        core::Data given = core::Data::makeGroup();
        given.set("name", path);
        given.set("like", like);
        // One that was made before is as good, and has what was changed in it since
        const core::Result<core::Data> made = mFiles.find(path) != nullptr ? core::Result<core::Data>(core::Data(path)) : makeShader(given);
        Edits& edits = getChosenEdits();
        const auto use = [&edits, &component, &path, pStarter]() { return pStarter->isForCamera() ? edits.set(edits.getChosen(), component + ".file", core::Data(path)) : edits.useShader(edits.getChosen(), path); };
        const core::Result<bool> set = made.isOk() ? use() : core::Result<bool>::failure(made.getError());
        if (!set.isOk())
        {
            engine::logWarning("EDITOR: %s", set.getError().c_str());
        }
        CORE_ASSERT(set.isOk() || !set.getError().empty());
    }

    Outcome Editor::chooseCamera()
    {
        const objects::Camera* pCamera = mScene.getWorld().findComponent<objects::Camera>();
        if (pCamera == nullptr)
        {
            return Outcome::failure("the scene has no camera");
        }
        Edits& edits = getEdits();
        edits.choose({ pCamera->getObject().getId() });
        Window* pWindow = find("Inspector");
        CORE_ASSERT(pWindow != nullptr);
        pWindow != nullptr ? show(*pWindow) : void();
        CORE_ASSERT(edits.isChosen(pCamera->getObject().getId()));
        return nameObject(pCamera->getObject());
    }

    void Editor::addShaderCommands()
    {
        const auto hasProject = [this]() { return mpProject != nullptr; };
        const auto starters = [](const core::Data&) -> Outcome
        {
            core::Data all = core::Data::makeGroup();
            std::for_each(listStarterShaders().begin(), listStarterShaders().end(), [&all](const StarterShader& starter) { all.set(std::string(starter.name), std::string(starter.pHelp) + (starter.isForCamera() ? "" : " (a compute shader)")); });
            return all;
        };
        const Argument name = { "name", "such as underwater, which is put in " + std::string(SHADER_FOLDER) + ", or a whole path" };
        mCommands.add({ .name = "shader new",
                        .help = "Makes a shader that changes the whole picture of a camera, or one that has the graphics card move points or paint a picture",
                        .run = [this](const core::Data& given) { return makeShader(given); },
                        .arguments = { name, { "like", "a ready-made one to begin with, as \"shader starters\" lists them, or blank unless given", false }, { "use", "whether to put it in the scene, which is on its camera for those that change the picture", false, Argument::Kind::FLAG } },
                        .canRun = hasProject });
        mCommands.add({ .name = "camera choose", .help = "Chooses the scene's camera and shows it in the Inspector, with everything about how the picture looks", .run = [this](const core::Data&) { return chooseCamera(); }, .canRun = [this]() { return mScene.isOpen(); } });
        mCommands.add({ .name = "shader starters", .help = "Lists the ready-made shaders that a new one can begin with", .run = starters });
        mCommands.add({ .name = "colors new",
                        .help = "Makes a picture of every colour as it is, to change in a painting program and give to a Camera as its colorTable",
                        .run = [this](const core::Data& given) { return makeColorTable(given); },
                        .arguments = { { "name", "such as evening, which is put in " + std::string(TABLE_FOLDER) + ", or a whole path" } },
                        .canRun = hasProject });
        CORE_ASSERT(mCommands.find("shader new") != nullptr);
        CORE_ASSERT(mCommands.find("colors new") != nullptr);
    }
}
