#include <algorithm>
#include <filesystem>
#include <optional>

#include <core/Assert.h>
#include <engine/Storage.h>
#include <engine/Tools.h>
#include <objects/Walker.h>

#include "Files.h"
#include "GameWindow.h"
#include "editor/Editor.h"
#include "editor/FileFacts.h"
#include "editor/Layouts.h"

// Commands for trying things out on a stage before they're in any scene
namespace editor
{
    using Outcome = core::Result<core::Data>;

    core::Result<std::string> Editor::findAsset(const std::string& name) const
    {
        using Found = core::Result<std::string>;
        const std::string path = ProjectFiles::tidy(name);
        if (path.empty() || mFiles.find(path) != nullptr)
        {
            return path.empty() ? Found::failure("it has to be inside the project") : Found(path);
        }
        std::vector<std::string> fits;
        for (const ProjectFiles::Entry& entry : mFiles.getAll())
        {
            const std::filesystem::path file(entry.path);
            const bool isShown = entry.path.ends_with(".prefab") || engine::EffectDesign::isOne(entry.path) || FileFacts::findSort(entry.path) != FileFacts::Sort::OTHER;
            if (!entry.isFolder && isShown && (file.stem().string() == name || file.filename().string() == name))
            {
                fits.push_back(entry.path);
            }
        }
        CORE_ASSERT(std::all_of(fits.begin(), fits.end(), [](const std::string& fit) { return !fit.empty(); }));
        return fits.size() == 1 ? Found(fits.front()) : Found::failure(fits.empty() ? "there's no " + name + " in the project" : name + " could be " + fits[0] + " or " + fits[1]);
    }

    Outcome Editor::openStage(const std::string& view, const std::string& name)
    {
        const core::Result<std::string> path = name.empty() ? core::Result<std::string>(std::string()) : findAsset(name);
        if (!path.isOk())
        {
            return Outcome::failure(path.getError());
        }
        const bool wasOpen = mStage.isOpen();
        if (mPlayer.isPlaying() && !wasOpen)
        {
            mPlayer.stop();
        }
        followPlayed();
        mScene.keepCopy(); // As something might crash, and the editor with it
        mGlobal.keepCopy();
        const core::Result<bool> opened = mStage.open(view, path.getValue());
        CORE_ASSERT(opened.isOk() || !opened.getError().empty());
        if (!opened.isOk())
        {
            return Outcome::failure(opened.getError());
        }
        show(*find("Game"));
        showBeside("Stage", "Inspector");
        return describeStage();
    }

    void Editor::finishStage()
    {
        CORE_ASSERT(!mPlayer.isPlaying());
        if (!mStage.isOpen())
        {
            return;
        }
        followPlayed();
        mStage.close();
        Window* pWindow = find("Stage");
        if (pWindow != nullptr && pWindow->isOpen())
        {
            pWindow->mIsOpen = false;
            show(*find("Inspector"));
        }
        CORE_ASSERT(!mStage.isOpen());
    }

    core::Data Editor::describeStage()
    {
        core::Data data = core::Data::makeGroup();
        data.set("open", mStage.isOpen());
        if (!mStage.isOpen())
        {
            return data;
        }
        data.set("view", mStage.getView().name);
        data.set("with", mStage.getFile());
        const objects::Walker* pWalker = mStage.findPlayed();
        data.set("played", pWalker != nullptr);
        core::Data moves = core::Data::makeList();
        for (const Stage::Move& move : mStage.listMoves())
        {
            core::Data shown = core::Data::makeGroup();
            shown.set("name", move.name);
            shown.set("plays", move.plays);
            shown.set("how", move.how);
            shown.set("now", move.isOnNow);
            moves.add(std::move(shown));
        }
        data.set("moves", std::move(moves));
        if (pWalker != nullptr)
        {
            const engine::FeelChoices feel = mStage.getFeel();
            data.set("feel", feel.write());
            data.set("falls", std::string(findFallWord(feel.gravity.value_or(1.0f)).name));
        }
        CORE_ASSERT(data.has("view"));
        return data;
    }

    Outcome Editor::changeFeel(const core::Data& given)
    {
        engine::FeelChoices feel;
        const std::string falls = given.get("falls").getText();
        const std::span<const FallWord> words = getFallWords();
        const auto word = std::find_if(words.begin(), words.end(), [&falls](const FallWord& each) { return each.name == falls; });
        const float walks = (float)given.get("walks").getNumber();
        const float jumps = (float)given.get("jumps").getNumber();
        if (walks < 0.0f || jumps < 0.0f || (!falls.empty() && word == words.end()))
        {
            return Outcome::failure(walks < 0.0f || jumps < 0.0f ? "it can't be less than nothing" : "they can fall floaty, usual or heavy");
        }
        feel.walkSpeed = given.has("walks") ? std::optional(walks) : std::nullopt;
        feel.jumpHeight = given.has("jumps") ? std::optional(jumps) : std::nullopt;
        feel.gravity = word != words.end() ? std::optional(word->gravity) : std::nullopt;
        const core::Result<bool> set = mStage.setFeel(feel);
        CORE_ASSERT(set.isOk() || !set.getError().empty());
        return set.isOk() ? Outcome(describeStage()) : Outcome::failure(set.getError());
    }

    Outcome Editor::makeStage(const std::string& name, const std::string& from)
    {
        const std::vector<StageView>& views = mStage.getViews();
        const std::string wanted = !from.empty() ? from : mStage.isOpen() ? mStage.getView().name : "side";
        const StageView* pFrom = findStage(views, wanted);
        const std::string path = "assets/stages/" + name + ".scene";
        if (pFrom == nullptr || !Layouts::isNameFine(name))
        {
            return Outcome::failure(pFrom == nullptr ? "there's no stage called " + wanted + "; \"stage list\" lists them" : "a stage can't be called that");
        }
        if (findStage(views, name) != nullptr || mFiles.find(path) != nullptr)
        {
            return Outcome::failure("there's a stage called " + name + " already");
        }
        const std::string text = readWhole(pFrom->file);
        CORE_ASSERT(!text.empty());
        if (!engine::writeText(mFiles.getFolder() + "/" + path, text))
        {
            return Outcome::failure("couldn't write to " + path);
        }
        const std::vector<std::string> changed = mFiles.lookAgain();
        mChangedFiles.insert(mChangedFiles.end(), changed.begin(), changed.end());
        mFiles.hurry(path); // As it's opened from beside the built games
        const core::Result<bool> opened = mScene.isSaved() ? mScene.open(path) : core::Result<bool>(true);
        if (opened.isOk() && mScene.isSaved())
        {
            mPlayer.stop();
            finishStage();
            show(*find("Scene"));
        }
        return opened.isOk() ? Outcome(core::Data(path)) : Outcome::failure(opened.getError());
    }

    Outcome Editor::placeStaged()
    {
        const std::string path = mStage.getFile();
        if (path.empty() || !mScene.isOpen())
        {
            return Outcome::failure(path.empty() ? "there's nothing on a stage to put anywhere" : "there's no scene open");
        }
        mPlayer.stop();
        finishStage();
        CORE_ASSERT(!mPlayer.isPlaying());
        placeInView(path);
        show(*find("Scene"));
        return core::Data(path);
    }

    void Editor::addStageCommands()
    {
        const auto hasProject = [this]() { return mpProject != nullptr; };
        const auto isOpen = [this]() { return mStage.isOpen(); };
        const auto open = [this](const core::Data& given) { return openStage(given.get("view").getText(), given.get("with").getText()); };
        const auto finishOpen = [this](const core::Data&) -> std::optional<Outcome>
        {
            if (mStage.isGuessing() || mPlayer.getState() == Player::State::STARTING || (mPlayer.isPlaying() && mPlayer.getWorld() == nullptr))
            {
                return std::nullopt;
            }
            return mPlayer.isPlaying() ? Outcome(describeStage()) : Outcome::failure("the stage didn't start; \"console get\" may say why");
        };
        const auto close = [this](const core::Data&) -> Outcome
        {
            mPlayer.stop();
            finishStage();
            return describeStage();
        };
        const auto list = [this](const core::Data&) -> Outcome
        {
            core::Data views = core::Data::makeList();
            for (const StageView& view : mStage.getViews())
            {
                core::Data shown = core::Data::makeGroup();
                shown.set("name", view.name);
                shown.set("help", view.help);
                shown.set("own", view.isOwn);
                views.add(std::move(shown));
            }
            return views;
        };
        const auto move = [this](const core::Data& given) -> Outcome
        {
            const core::Result<bool> tried = mStage.tryMove(given.get("name").getText());
            return tried.isOk() ? Outcome(given.get("name")) : Outcome::failure(tried.getError());
        };
        mCommands.add({ .name = "stage open",
                        .help = "Tries something out on a stage, playing as it if it's somebody. No scene or save of the game is changed.",
                        .run = open,
                        .arguments = { { "view", "such as side, top-down, 3d or looking, or whichever suits it unless given; \"stage list\" lists them", false }, { "with", "a file of the project, such as assets/hero.aseprite or only hero, or none for the stage itself", false } },
                        .finish = finishOpen,
                        .canRun = hasProject });
        mCommands.add({ .name = "stage close", .help = "Goes back to editing", .run = close, .canRun = isOpen });
        mCommands.add({ .name = "stage list", .help = "Lists the stages there are, with the project's own", .run = list, .canRun = hasProject });
        mCommands.add({ .name = "stage show", .help = "Says what's on the stage, which moves it has and which are stood in for", .run = [this](const core::Data&) -> Outcome { return describeStage(); } });
        mCommands.add({ .name = "stage move", .help = "Has what's on the stage do one of its moves", .run = move, .arguments = { { "name", "such as walk or wave" } }, .canRun = isOpen });
        const auto number = [](const char* pName, const char* pHelp) { return Argument{ pName, pHelp, false, Argument::Kind::NUMBER }; };
        mCommands.add({ .name = "stage feel",
                        .help = "Changes how somebody on the stage feels to play, which is kept with their file",
                        .run = [this](const core::Data& given) { return changeFeel(given); },
                        .arguments = { number("walks", "how fast, in metres a second"), number("jumps", "how high, in metres"), { .name = "falls", .help = "floaty, usual or heavy", .isNeeded = false, .choices = { "floaty", "usual", "heavy" } } },
                        .canRun = isOpen });
        mCommands.add({ .name = "stage place", .help = "Goes back to editing, and puts what was on the stage in the scene", .run = [this](const core::Data&) { return placeStaged(); }, .canRun = isOpen });
        mCommands.add({ .name = "stage new",
                        .help = "Makes a stage of the project's own from another, as a scene to change",
                        .run = [this](const core::Data& given) { return makeStage(given.get("name").getText(), given.get("from").getText()); },
                        .arguments = { { "name", "what to call it" }, { "from", "the stage to start from, or the one that's open, or side", false } },
                        .canRun = hasProject });
        CORE_ASSERT(mCommands.find("stage open") != nullptr);
    }
}
