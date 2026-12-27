#include <algorithm>
#include <filesystem>
#include <utility>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "SceneWindow.h"
#include "Files.h"
#include "editor/Editor.h"

// Commands for the files of the project that's open
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;

        const Argument PATH = { "path", "counted from the project's folder, such as assets/post.prefab" };

        core::Data writeUses(const std::vector<ProjectFiles::Use>& uses)
        {
            core::Data list = core::Data::makeList();
            for (const ProjectFiles::Use& use : uses)
            {
                CORE_ASSERT(use.line > 0);
                list.add(use.path + ":" + std::to_string(use.line));
            }
            CORE_ASSERT(list.getCount() == uses.size());
            return list;
        }

        [[nodiscard]] bool isProgram(const std::string& path)
        {
            constexpr const char* ENDINGS = " .exe .com .bat .cmd .ps1 .vbs .js .msi .lnk .scr .sh .py .url .reg .hta .jar ";
            std::string ending = std::filesystem::path(path).extension().string();
            std::transform(ending.begin(), ending.end(), ending.begin(), [](char letter) { return letter >= 'A' && letter <= 'Z' ? (char)(letter - 'A' + 'a') : letter; });
            CORE_ASSERT(!path.empty());
            return !ending.empty() && std::string_view(ENDINGS).find(" " + ending + " ") != std::string_view::npos;
        }
    }

    std::vector<ProjectFiles::Open> Editor::describeOpen()
    {
        std::vector<ProjectFiles::Open> all;
        for (OpenScene* pScene : { &mScene, &mGlobal })
        {
            CORE_ASSERT(pScene->isOpen() || pScene->getPath().empty());
            if (pScene->isOpen())
            {
                all.push_back({ pScene->getPath(), pScene->getWorld().save() });
            }
        }
        CORE_ASSERT(all.size() <= 2);
        return all;
    }

    core::Result<core::Data> Editor::moveAsset(const std::string& from, const std::string& to)
    {
        if (mPlayer.isPlaying())
        {
            return Outcome::failure("the game has to stop first");
        }
        core::Result<std::vector<ProjectFiles::Use>> moved = mFiles.move(from, to);
        if (!moved.isOk())
        {
            return Outcome::failure(moved.getError());
        }
        mImporter.getOriginals().noteMoved(from, to);
        mDrawings.noteMoved(from, to);
        mEffects.noteMoved(from, to);
        mSounds.noteMoved(from, to);
        mSongs.noteMoved(from, to);
        mScene.noteMoved(from, to);
        mGlobal.noteMoved(from, to);
        if (moveGlobal(from, to))
        {
            moved = mFiles.findUses({ from }); // The settings no longer do
        }
        CORE_ASSERT(mFiles.find(to) != nullptr);
        core::Data answer = core::Data::makeGroup();
        answer.set("path", to);
        if (!moved.getValue().empty())
        {
            const core::Data left = writeUses(moved.getValue());
            answer.set("left", left); // Such as code, which has to be changed by hand
            for (std::size_t i = 0; i < left.getCount(); i++)
            {
                engine::logWarning("EDITOR: %s still names %s, so change it by hand", left.at(i).getText().c_str(), from.c_str());
            }
        }
        return answer;
    }

    std::string Editor::findOpenProblem(const std::string& path)
    {
        const bool isGlobal = mGlobal.isOpen() && (mGlobal.getPath() == path || mGlobal.getPath().starts_with(path + "/"));
        const bool isOpen = isGlobal || mScene.getPath() == path || mScene.getPath().starts_with(path + "/");
        if (mPlayer.isPlaying() || (isOpen && !path.empty()))
        {
            return std::string(!isOpen ? "the game has to stop first" : isGlobal ? mGlobal.getPath() + " is the Global scene, so take it out of the project's settings first" : mScene.getPath() + " is open, so open another scene first");
        }
        std::vector<std::string> unsaved = mDrawings.listUnsaved();
        const std::vector<std::string> effects = mEffects.listUnsaved();
        unsaved.insert(unsaved.end(), effects.begin(), effects.end());
        const std::vector<std::string> sounds = mSounds.listUnsaved();
        unsaved.insert(unsaved.end(), sounds.begin(), sounds.end());
        const std::vector<std::string> songs = mSongs.listUnsaved();
        unsaved.insert(unsaved.end(), songs.begin(), songs.end());
        if (std::any_of(unsaved.begin(), unsaved.end(), [&path](const std::string& open) { return open == path || open.starts_with(path + "/"); }))
        {
            return path + " is open in an editor with changes that aren't saved, so save it or close it first";
        }
        CORE_ASSERT(path.empty() || !path.ends_with('/'));
        CORE_ASSERT(!isOpen || path.empty());
        return {};
    }

    void Editor::closeInside(const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        mImporter.getOriginals().noteRemoved(path);
        mDrawings.closeInside(path);
        mEffects.closeInside(path);
        mSounds.closeInside(path);
        mSongs.closeInside(path);
    }

    core::Result<core::Data> Editor::removeAsset(const core::Data& given)
    {
        const std::string path = ProjectFiles::tidy(given.get("path").getText());
        const std::string problem = findOpenProblem(path);
        if (!problem.empty())
        {
            return Outcome::failure(problem);
        }
        const std::vector<ProjectFiles::Use> uses = path.empty() ? std::vector<ProjectFiles::Use>() : mFiles.findUses({ path }, describeOpen());
        if (!uses.empty() && !given.get("anyway").getFlag())
        {
            std::string text = path + " is still used, so delete it with --anyway if that's meant:";
            for (const ProjectFiles::Use& use : uses)
            {
                text += "\n" + use.path + ":" + std::to_string(use.line);
            }
            return Outcome::failure(text);
        }
        const core::Result<bool> removed = mFiles.remove(path);
        CORE_ASSERT(removed.isOk() || !removed.getError().empty());
        if (removed.isOk())
        {
            closeInside(path);
        }
        return removed.isOk() ? Outcome(core::Data(path)) : Outcome::failure(removed.getError());
    }

    core::Result<core::Data> Editor::openAsset(const core::Data& given)
    {
        const std::string path = ProjectFiles::tidy(given.get("path").getText());
        const ProjectFiles::Entry* pEntry = mFiles.find(path);
        if (pEntry == nullptr)
        {
            return Outcome::failure("there's no file at " + given.get("path").getText() + "; \"asset list\" lists them");
        }
        if (path.ends_with(".scene") || path.ends_with(OpenScene::PREFAB))
        {
            if (path != mGlobal.getPath() && !mScene.isSaved() && !given.get("discard").getFlag())
            {
                return Outcome::failure(mScene.getName() + " has changes that aren't saved. Save them with \"scene save\", or give them up with --discard");
            }
            core::Data next = core::Data::makeGroup();
            next.set("name", path);
            next.set("discard", true);
            return mCommands.run("scene open", next);
        }
        // Those that follow a file of someone's own program are worked on there
        if (Drawings::isLayered(path) && mImporter.getOriginals().find(path) == nullptr && !given.get("outside").getFlag())
        {
            return openDrawing(path);
        }
        if (engine::EffectDesign::isOne(path) && !given.get("outside").getFlag())
        {
            return openEffect(path);
        }
        if (SoundFiles::isOne(path) && mImporter.getOriginals().find(path) == nullptr && !given.get("outside").getFlag())
        {
            return openSound(path);
        }
        if (hasEnding(path, ".song .mid .midi") && !given.get("outside").getFlag())
        {
            core::Data next = core::Data::makeGroup();
            next.set("path", path);
            return mCommands.run("music open", next);
        }
        std::error_code error;
        if (hasEnding(path, ".cpp .h .hpp .c .inl .hlsl .hlsli .cmake"))
        {
            openText(path);
            return core::Data(path);
        }
        const std::string opened = isProgram(path) ? ProjectFiles::findFolder(path) : path; // Never runs anything
        // The original, if it follows one, as the project's own would be written over
        const std::string whole = opened == path && !pEntry->isFolder ? mImporter.findFileToOpen(path) : std::filesystem::absolute(mFiles.getFolder() + "/" + opened, error).lexically_normal().string();
        CORE_ASSERT(!whole.empty());
        return engine::HostWindow::openOutside(whole) ? Outcome(core::Data(opened)) : Outcome::failure("nothing here can open " + path);
    }

    core::Result<core::Data> Editor::placeAsset(const core::Data& given)
    {
        const std::string parent = given.get("parent").getText();
        const std::string path = ProjectFiles::tidy(given.get("path").getText());
        const core::Result<Spot> inside = findSpot(parent);
        if (path.empty() || !inside.isOk())
        {
            return Outcome::failure(inside.isOk() ? "it has to be inside the project" : inside.getError());
        }
        std::optional<engine::Vector3> ground;
        if (given.has("at"))
        {
            engine::Vector3 at{};
            objects::Property property;
            property.kind = objects::Property::Kind::VECTOR3;
            const Outcome typed = getEdits().getWorld() != nullptr ? objects::readTyped(property, given.get("at").getText(), *getEdits().getWorld()) : Outcome::failure("needs a scene to be open");
            if (!typed.isOk())
            {
                return Outcome::failure("at " + typed.getError());
            }
            objects::readValue(typed.getValue(), at);
            ground = at;
        }
        const core::Result<Edits*> edits = openEdits(inside.getValue().isGlobal);
        const core::Result<objects::Id> added = edits.isOk() ? edits.getValue()->addFile(path, inside.getValue().parent, objects::World::AT_END, ground) : core::Result<objects::Id>::failure(edits.getError());
        if (!added.isOk())
        {
            return Outcome::failure(added.getError());
        }
        const objects::GameObject* pAdded = getEditsWith(added.getValue()).find(added.getValue());
        CORE_ASSERT(pAdded != nullptr);
        noteAdded(added.getValue());
        return nameObject(*pAdded);
    }

    void Editor::placeInView(const std::string& path)
    {
        const SceneWindow* pScene = static_cast<const SceneWindow*>(find("Scene"));
        CORE_ASSERT(pScene != nullptr);
        const core::Result<objects::Id> added = getEdits().addFile(path, {}, objects::World::AT_END, pScene->findGround());
        CORE_ASSERT(added.isOk() || !added.getError().empty());
        if (!added.isOk())
        {
            engine::logWarning("EDITOR: %s", added.getError().c_str());
            return;
        }
        noteAdded(added.getValue());
    }

    void Editor::openFolder(const std::string& path)
    {
        std::error_code error;
        const std::string whole = std::filesystem::absolute(mFiles.getFolder() + "/" + path, error).lexically_normal().string();
        CORE_ASSERT(!whole.empty());
        if (!engine::HostWindow::openOutside(whole))
        {
            engine::logWarning("EDITOR: %s couldn't be opened", whole.c_str());
        }
    }

    void Editor::logUses(const std::string& path)
    {
        const std::vector<ProjectFiles::Use> uses = mFiles.findUses({ path }, describeOpen());
        std::string text = uses.empty() ? "nothing names " + path : path + " is used by:";
        CORE_ASSERT(!path.empty());
        for (const ProjectFiles::Use& use : uses)
        {
            text += "\n" + use.path + ", line " + std::to_string(use.line);
        }
        engine::logInfo("EDITOR: %s", text.c_str());
        show(*find("Console"));
    }

    void Editor::addAssetCommands()
    {
        const auto list = [this](const core::Data& given) -> Outcome
        {
            const std::string folder = ProjectFiles::tidy(given.get("folder").getText(ProjectFiles::ASSETS));
            const ProjectFiles::Entry* pFolder = mFiles.find(folder);
            if (pFolder == nullptr || !pFolder->isFolder)
            {
                return Outcome::failure("the project has no folder at " + folder);
            }
            core::Data files = core::Data::makeList();
            for (const ProjectFiles::Entry& entry : mFiles.getAll())
            {
                if (entry.path.starts_with(folder + "/"))
                {
                    files.add(entry.path + (entry.isFolder ? "/" : ""));
                }
            }
            return files;
        };
        const auto uses = [this](const core::Data& given) -> Outcome { return writeUses(mFiles.findUses({ ProjectFiles::tidy(given.get("path").getText()) }, describeOpen())); };
        const auto hasProject = [this]() { return mpProject != nullptr; };
        mCommands.add({ .name = "asset list", .help = "Lists the project's files", .run = list, .arguments = { { "folder", "the one to look in, or assets unless given", false } }, .canRun = hasProject });
        mCommands.add({ .name = "asset uses", .help = "Lists where a file is named, in scenes, prefabs, settings and code", .run = uses, .arguments = { PATH }, .canRun = hasProject });
        mCommands.add({ .name = "asset open",
                        .help = "Opens a scene, a prefab or a drawing to work on, or any other file with the computer's own program for it",
                        .run = [this](const core::Data& given) { return openAsset(given); },
                        .arguments = { PATH, { "discard", "whether to give up changes that aren't saved", false, Argument::Kind::FLAG }, { "outside", "a drawing: whether to use the computer's own program for it instead", false, Argument::Kind::FLAG } },
                        .canRun = hasProject });
        mCommands.add({ .name = "asset place",
                        .help = "Adds a prefab, a model, a picture or a sound to the scene, and chooses it",
                        .run = [this](const core::Data& given) { return placeAsset(given); },
                        .arguments = { PATH, { "parent", "the object to put it inside", false }, { "at", "what to stand it on, such as 0,0,3", false } },
                        .canRun = hasProject });
        addFileCommands();
        addImportCommands();
        CORE_ASSERT(mCommands.find("asset list") != nullptr);
        CORE_ASSERT(mCommands.find("asset delete") != nullptr);
    }

    void Editor::addFileCommands()
    {
        const auto move = [this](const core::Data& given) -> Outcome
        {
            const std::string from = ProjectFiles::tidy(given.get("path").getText());
            const std::string to = ProjectFiles::tidy(given.get("to").getText());
            const ProjectFiles::Entry* pFolder = mFiles.find(to);
            const bool isInto = pFolder != nullptr && pFolder->isFolder && from != to;
            return moveAsset(from, isInto ? to + "/" + std::filesystem::path(from).filename().string() : to);
        };
        const auto rename = [this](const core::Data& given) -> Outcome
        {
            const std::string from = ProjectFiles::tidy(given.get("path").getText());
            const std::string name = given.get("name").getText();
            const std::string ending = std::filesystem::path(from).extension().string();
            if (name.find_first_of("/\\") != std::string::npos)
            {
                return Outcome::failure("a name can't have a slash in it; \"asset move\" puts it somewhere else");
            }
            const std::string folder = ProjectFiles::findFolder(from);
            return moveAsset(from, folder + (folder.empty() ? "" : "/") + name + (name.ends_with(ending) ? "" : ending));
        };
        const auto copy = [this](const core::Data& given) -> Outcome
        {
            const core::Result<std::string> made = mFiles.copy(ProjectFiles::tidy(given.get("path").getText()));
            return made.isOk() ? Outcome(core::Data(made.getValue())) : Outcome::failure(made.getError());
        };
        const auto folder = [this](const core::Data& given) -> Outcome
        {
            const std::string path = ProjectFiles::tidy(given.get("path").getText());
            const core::Result<bool> made = mFiles.makeFolder(path);
            return made.isOk() ? Outcome(core::Data(path)) : Outcome::failure(made.getError());
        };
        const auto hasProject = [this]() { return mpProject != nullptr; };
        mCommands.add({ .name = "asset move", .help = "Moves a file or folder, and changes the scenes and prefabs that name it", .run = move, .arguments = { PATH, { "to", "where to, or a folder to put it in" } }, .canRun = hasProject });
        mCommands.add({ .name = "asset rename", .help = "Gives a file or folder another name, and changes the scenes and prefabs that name it", .run = rename, .arguments = { PATH, { "name", "the new one; it keeps its ending" } }, .canRun = hasProject });
        mCommands.add({ .name = "asset copy", .help = "Copies a file or folder to beside it", .run = copy, .arguments = { PATH }, .canRun = hasProject });
        mCommands.add({ .name = "asset delete",
                        .help = "Moves a file or folder to .editor/trash, unless something uses it",
                        .run = [this](const core::Data& given) { return removeAsset(given); },
                        .arguments = { PATH, { "anyway", "whether to even if something uses it", false, Argument::Kind::FLAG } },
                        .canRun = hasProject });
        mCommands.add({ .name = "asset folder", .help = "Makes a folder", .run = folder, .arguments = { { PATH.name, "such as assets/props" } }, .canRun = hasProject });
        CORE_ASSERT(mCommands.find("asset folder") != nullptr);
    }
}
