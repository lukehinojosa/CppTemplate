#include <algorithm>
#include <charconv>
#include <cstddef>
#include <optional>
#include <string>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "SceneCheck.h"
#include "editor/Editor.h"
#include "editor/Git.h"

// Commands for scenes that two people have changed at once
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;
    }

    Outcome Editor::listConflicts()
    {
        OpenScene& open = getUnsettled();
        const core::Data scene = open.getWorld().save();
        const objects::SceneNames names = Settling::findNames(scene, open.getWorld().getGlobal());
        const objects::Conflicts& conflicts = open.getSettling().getConflicts();
        const std::vector<Settling::Standing> standings = open.getSettling().findStandings(scene);
        core::Data list = core::Data::makeList();
        for (std::size_t i = 0; i < conflicts.list.size(); i++)
        {
            const objects::Conflict& conflict = conflicts.list[i];
            core::Data each = core::Data::makeGroup();
            each.set("number", (std::int64_t)i + 1);
            each.set("object", conflict.name);
            each.set("value", conflict.what);
            each.set(conflicts.here, objects::describeSide(conflict, objects::Side::HERE, names));
            each.set(conflicts.there, objects::describeSide(conflict, objects::Side::THERE, names));
            each.set("settled", standings[i].isSettled);
            list.add(std::move(each));
        }
        CORE_ASSERT(standings.size() == conflicts.list.size());
        CORE_ASSERT(list.getCount() == conflicts.list.size());
        return list;
    }

    Outcome Editor::settleConflicts(const core::Data& given)
    {
        const std::string which = given.get("which").getText();
        const std::string side = given.get("side").getText();
        OpenScene& open = getUnsettled();
        const std::size_t count = open.getSettling().getConflicts().list.size();
        if (side != "here" && side != "there" && side != "now")
        {
            return Outcome::failure("it's here, there or now, rather than " + side);
        }
        std::vector<std::size_t> chosen;
        std::size_t number = 0;
        const std::from_chars_result read = std::from_chars(which.data(), which.data() + which.size(), number);
        if (which != "all" && (read.ec != std::errc() || read.ptr != which.data() + which.size() || number == 0 || number > count))
        {
            return Outcome::failure("there are " + std::to_string(count) + " to settle, by number, or all");
        }
        const std::vector<Settling::Standing> standings = open.getSettling().findStandings(open.getWorld().save());
        for (std::size_t i = 0; i < count; i++)
        {
            if (which == "all" ? !standings[i].isSettled : i + 1 == number)
            {
                chosen.push_back(i);
            }
        }
        CORE_ASSERT(chosen.size() <= count);
        CORE_ASSERT(!mPlayer.isPlaying());
        const std::optional<objects::Side> wanted = side == "now" ? std::nullopt : std::optional<objects::Side>(side == "here" ? objects::Side::HERE : objects::Side::THERE);
        const core::Result<bool> settled = open.settle(chosen, wanted);
        return settled.isOk() ? listConflicts() : Outcome::failure(settled.getError());
    }

    void Editor::addConflictCommands()
    {
        const auto hasConflicts = [this]() { return getUnsettled().isOpen() && !mPlayer.isPlaying() && !getUnsettled().getSettling().isEmpty(); };
        const auto check = [this](const core::Data&) -> Outcome
        {
            core::Data lost = core::Data::makeList();
            for (const std::string& value : findLost(mScene.getWorld()))
            {
                lost.add(value + " points at something that's gone");
            }
            for (const std::string& value : findLost(mGlobal.getWorld()))
            {
                lost.add(std::string(objects::World::GLOBAL_NAME) + value + " points at something that isn't Global");
            }
            return lost.getCount() > 0 ? lost : core::Data("Everything that points at something still has it");
        };
        const auto setUp = [this](const core::Data&) -> Outcome
        {
            const core::Result<bool> done = setUpGit(mWorkplace.folder, mWorkplace.command);
            if (!done.isOk())
            {
                return Outcome::failure(done.getError());
            }
            engine::logInfo("EDITOR: Git merges scenes and prefabs object by object from now on, in this copy of the project");
            return core::Data();
        };
        const auto showIt = [this](const core::Data&) -> Outcome
        {
            showBeside("Conflicts", "Inspector");
            return listConflicts();
        };
        mCommands.add({ .name = "scene conflicts", .help = "Shows what's still to be settled in the open scene since it was merged", .run = showIt, .canRun = hasConflicts });
        mCommands.add({ .name = "scene settle",
                        .help = "Settles something that two people both changed",
                        .run = [this](const core::Data& given) { return settleConflicts(given); },
                        .arguments = { { "which", "its number in scene conflicts, or all that aren't settled" }, { "side", "here, there, or now to keep it as it has been changed since" } },
                        .canRun = hasConflicts });
        mCommands.add({ .name = "scene check", .help = "Lists what points at something that isn't in the scene any more", .run = check, .canRun = [this]() { return mScene.isOpen() || mGlobal.isOpen(); } });
        mCommands.add({ .name = "git setup", .help = "Has Git merge scenes and prefabs object by object, in this copy of the project", .run = setUp, .menu = "File/Set Up Git for Scenes" });
        CORE_ASSERT(mCommands.find("scene settle") != nullptr);
        CORE_ASSERT(mCommands.find("git setup") != nullptr);
    }

    void Editor::offerGit()
    {
        CORE_ASSERT(!mWorkplace.command.empty());
        if (mHasOfferedGit || !isInGit(mWorkplace.folder) || canGitMerge(mWorkplace.folder, mWorkplace.command))
        {
            return;
        }
        mHasOfferedGit = true;
        askFirst("Scenes in Git",
                 "Git can merge scenes and prefabs object by object, so that two people can\nchange the same one at once. It has to be set up once in each copy of the\nproject, which adds a few lines to its .git/config.\n\nIt's in the File menu as well.",
                 "Set Up",
                 { { "git setup", core::Data::makeGroup() } });
        CORE_ASSERT(mDoubt.isNew);
    }
}
