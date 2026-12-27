#include <algorithm>
#include <cctype>
#include <filesystem>
#include <string>

#include <core/Assert.h>
#include <engine/HostWindow.h>
#include <engine/Tools.h>

#include "PackagesWindow.h"
#include "editor/Editor.h"

// Commands for the packages of the open project, and for finding others
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;

        core::Data writeList(const std::vector<std::string>& texts)
        {
            core::Data list = core::Data::makeList();
            std::for_each(texts.begin(), texts.end(), [&list](const std::string& text) { list.add(text); });
            CORE_ASSERT(list.getCount() == texts.size());
            return list;
        }

        // What there is to agree to, for whoever has only a terminal
        std::string describeQuestion(const Packages& packages)
        {
            const bool isCode = packages.getQuestion() == Packages::Question::CODE;
            std::string text = isCode ? "This has code in it, which can do anything on this computer that you can. If you trust who made it, add --trust yes." : "These files were changed here, so add --changed keep or --changed replace:";
            for (const Packages::Coming& coming : packages.getComing())
            {
                if (isCode && coming.bringsCode)
                {
                    text += "\n" + coming.info.name + " " + coming.info.version + (coming.info.maker.empty() ? "" : " by " + coming.info.maker) + ", in " + coming.folder;
                }
                for (const std::string& file : isCode ? std::vector<std::string>() : coming.changed)
                {
                    text += "\n" + file;
                }
            }
            CORE_ASSERT(!packages.getComing().empty());
            return text;
        }

        // Names with commas between them
        std::vector<std::string> readNames(const std::string& text)
        {
            std::vector<std::string> names;
            std::size_t at = 0;
            // Bounded: by the text's length
            while (at < text.size())
            {
                const std::size_t end = std::min(text.find(',', at), text.size());
                const std::size_t start = std::min(text.find_first_not_of(' ', at), end);
                const std::size_t last = text.find_last_not_of(' ', end == 0 ? 0 : end - 1);
                start < end && last != std::string::npos && last >= start ? names.push_back(text.substr(start, last + 1 - start)) : void();
                at = end + 1;
            }
            CORE_ASSERT(names.size() <= text.size());
            return names;
        }
    }

    void Editor::followPackages()
    {
        const bool isChanged = mPackages.update([this]() { return describeOpen(); });
        if (isChanged && !mPackages.isBusy() && !mPackages.getDone().empty())
        {
            const std::vector<std::string> changed = mFiles.update(0.0f);
            mChangedFiles.insert(mChangedFiles.end(), changed.begin(), changed.end());
        }
        const std::optional<PackageFetcher::Outcome> packed = mMadePackage.packer.update();
        if (packed.has_value())
        {
            mMadePackage.problem = packed->isOk() ? std::string() : packed->getError();
            mMadePackage.place = packed->isOk() ? mMadePackage.place : std::string();
            packed->isOk() ? engine::logInfo("EDITOR: made %s", mMadePackage.place.c_str()) : engine::logWarning("EDITOR: the package couldn't be made, as %s", mMadePackage.problem.c_str());
        }
        CORE_ASSERT(!packed.has_value() || !mMadePackage.packer.isBusy());
        CORE_ASSERT(mPackages.getProblem().empty() || mPackages.getDone().empty());
    }

    std::vector<std::string> Editor::findPackageUsers(const AddedPackage& added)
    {
        std::vector<std::string> users;
        for (const ProjectFiles::Use& use : mPackages.getAdded().findUses(added, describeOpen()))
        {
            CORE_ASSERT(!use.path.empty());
            std::find(users.begin(), users.end(), use.path) == users.end() ? users.push_back(use.path) : void();
        }
        CORE_ASSERT(!added.info.id.empty());
        return users;
    }

    Outcome Editor::startPackages(const core::Data& given, bool isUpdate)
    {
        Packages::Wish wish;
        wish.isTrusted = given.get("trust").getFlag();
        wish.isAnyway = given.get("anyway").getFlag();
        wish.isMineKept = given.has("changed") ? std::optional(given.get("changed").getText() == "keep") : std::nullopt;
        const std::string what = given.get("what").getText();
        const AddedPackage* pAdded = mPackages.getAdded().findNamed(what);
        const std::string problem = findOpenProblem(isUpdate ? "assets/packages" : pAdded != nullptr ? AddedPackages::getAssets(pAdded->info.id) : std::string());
        if (!problem.empty())
        {
            return Outcome::failure(problem);
        }
        const core::Result<bool> started = isUpdate ? mPackages.bringNewer(readNames(what), wish) : mPackages.add(what, wish);
        CORE_ASSERT(!started.isOk() || mPackages.isBusy());
        CORE_ASSERT(started.isOk() || !started.getError().empty());
        core::Data answer = core::Data::makeGroup();
        answer.set("ask", given.get("ask").getFlag());
        return started.isOk() ? Outcome(answer) : Outcome::failure(started.getError());
    }

    std::optional<Outcome> Editor::finishPackages(const core::Data& started) const
    {
        if (mPackages.isBusy())
        {
            return std::nullopt;
        }
        if (mPackages.getQuestion() != Packages::Question::NONE)
        {
            return started.get("ask").getFlag() ? Outcome(core::Data("asked")) : Outcome::failure(describeQuestion(mPackages));
        }
        if (!mPackages.getProblem().empty() || mPackages.getDone().empty())
        {
            return Outcome::failure(mPackages.getProblem().empty() ? "it was stopped" : mPackages.getProblem());
        }
        core::Data answer = core::Data::makeGroup();
        answer.set("added", writeList(mPackages.getDone()));
        mPackages.getLost().empty() ? void() : answer.set("gone, but still used", writeList(mPackages.getLost()));
        CORE_ASSERT(answer.has("added"));
        CORE_ASSERT(mPackages.getComing().empty());
        return answer;
    }

    Outcome Editor::removePackage(const core::Data& given)
    {
        const std::string name = given.get("name").getText();
        const AddedPackage* pAdded = mPackages.getAdded().findNamed(name);
        if (pAdded == nullptr || mPackages.isBusy())
        {
            return Outcome::failure(pAdded == nullptr ? "the project has no package called " + name : "another package is still being added");
        }
        std::vector<std::string> ids = mPackages.getAdded().listLeftOver(pAdded->info.id);
        ids.insert(ids.begin(), pAdded->info.id);
        std::string uses;
        bool hasCode = false;
        for (const std::string& id : ids)
        {
            const std::string problem = findOpenProblem(AddedPackages::getAssets(id));
            if (!problem.empty())
            {
                return Outcome::failure(problem);
            }
            const AddedPackage& each = *mPackages.getAdded().find(id);
            hasCode = hasCode || !each.contents.code.empty();
            for (const ProjectFiles::Use& use : mPackages.getAdded().findUses(each, describeOpen()))
            {
                const std::string place = use.path + ":" + std::to_string(use.line);
                const bool isGoing = std::any_of(ids.begin(), ids.end(), [&use](const std::string& other) { return use.path.starts_with(AddedPackages::getAssets(other) + "/") || use.path.starts_with(AddedPackages::getFolder(other) + "/"); });
                uses += isGoing ? std::string() : "\n" + place;
            }
        }
        for (const AddedPackage* pOther : mPackages.getAdded().listNeeding(pAdded->info.id))
        {
            uses += "\n" + pOther->info.name + " needs it";
        }
        if (!uses.empty() && !given.get("anyway").getFlag())
        {
            return Outcome::failure(pAdded->info.name + " is still used, so remove it with --anyway if that's meant:" + uses);
        }
        for (const std::string& id : ids)
        {
            const core::Result<bool> taken = mPackages.getAdded().take(id);
            if (!taken.isOk())
            {
                return Outcome::failure(taken.getError());
            }
            closeInside(AddedPackages::getAssets(id));
        }
        CORE_ASSERT(!ids.empty());
        if (hasCode && mBuild.isAutomatic && !mBuilder.isBuilding() && !buildProject(false))
        {
            engine::logWarning("EDITOR: the game couldn't be built without it");
        }
        return writeList(ids);
    }

    core::Data Editor::describePackage(const AddedPackage& added) const
    {
        core::Data data = core::Data::makeGroup();
        const std::optional<PackageShelf::Newer> newer = mPackages.getShelf().findNewer(added);
        const std::vector<std::string> changed = mPackages.getAdded().listChanged(added);
        data.set("name", added.info.name);
        data.set("version", added.info.version);
        newer.has_value() ? data.set("newer", newer->version) : void();
        added.info.maker.empty() ? void() : data.set("maker", added.info.maker);
        added.info.about.empty() ? void() : data.set("about", added.info.about);
        added.info.license.empty() ? void() : data.set("license", added.info.license);
        data.set("inside", added.contents.describe());
        data.set("from", added.from);
        added.isAskedFor ? void() : data.set("brought along", true);
        changed.empty() ? void() : data.set("changed here", writeList(changed));
        core::Data needs = core::Data::makeGroup();
        std::for_each(added.info.needs.begin(), added.info.needs.end(), [&needs](const PackageNeed& need) { needs.set(need.id, need.version); });
        needs.getCount() == 0 ? void() : data.set("needs", std::move(needs));
        CORE_ASSERT(data.has("version"));
        return data;
    }

    core::Data Editor::describeOffer(const PackageOffer& offer) const
    {
        core::Data data = core::Data::makeGroup();
        const AddedPackage* pAdded = mPackages.getAdded().find(offer.info.id);
        CORE_ASSERT(!offer.info.id.empty());
        data.set("name", offer.info.name);
        data.set("version", offer.info.version);
        offer.info.maker.empty() ? void() : data.set("maker", offer.info.maker);
        offer.info.about.empty() ? void() : data.set("about", offer.info.about);
        offer.info.license.empty() ? void() : data.set("license", offer.info.license);
        offer.inside.empty() ? void() : data.set("inside", offer.inside);
        offer.hasCode ? data.set("code", true) : void();
        data.set("source", offer.source);
        data.set("from", offer.address.write());
        pAdded != nullptr ? data.set("in the project", pAdded->info.version) : void();
        CORE_ASSERT(data.has("from"));
        return data;
    }

    Outcome Editor::findPackages(const std::string& text) const
    {
        core::Data all = core::Data::makeGroup();
        for (const PackageOffer* pOffer : mPackages.getShelf().search(text))
        {
            CORE_ASSERT(pOffer != nullptr);
            all.has(pOffer->info.id) ? void() : all.set(pOffer->info.id, describeOffer(*pOffer));
        }
        CORE_ASSERT(all.isGroup());
        return all.getCount() > 0 ? Outcome(all) : Outcome::failure(text.empty() ? "no source has any packages" : "no source has a package like that");
    }

    Outcome Editor::describePackageNamed(const std::string& name) const
    {
        const AddedPackage* pAdded = mPackages.getAdded().findNamed(name);
        const PackageOffer* pOffer = mPackages.getShelf().find(name);
        CORE_ASSERT(pAdded == nullptr || !pAdded->info.id.empty());
        CORE_ASSERT(pOffer == nullptr || !pOffer->info.id.empty());
        if (pAdded == nullptr && pOffer == nullptr)
        {
            return Outcome::failure("neither the project nor any source has a package called " + name);
        }
        return pAdded != nullptr ? describePackage(*pAdded) : describeOffer(*pOffer);
    }

    void Editor::addPackageCommands()
    {
        const auto canRun = [this]() { return mpProject != nullptr; };
        const Argument trust = { "trust", "whether its code may come along, which can do anything you can", false, Argument::Kind::FLAG };
        const Argument anyway = { "anyway", "even if some packages don't go together", false, Argument::Kind::FLAG };
        const Argument changed = { "changed", "which to have of the files that were changed here", false, Argument::Kind::TEXT, { "keep", "replace" } };
        const Argument ask = { "ask", "has the Packages window ask, rather than fail, when something has to be decided", false, Argument::Kind::FLAG };
        const auto open = [this](const core::Data&) -> Outcome
        {
            show(*find("Packages"));
            return core::Data();
        };
        const auto stop = [this](const core::Data&) -> Outcome
        {
            mPackages.giveUp();
            return core::Data();
        };
        const auto goOn = [this](const core::Data& given) -> Outcome
        {
            mPackages.answer({ .isTrusted = given.get("trust").getFlag(), .isMineKept = given.has("changed") ? std::optional(given.get("changed").getText() == "keep") : std::nullopt });
            core::Data answer = core::Data::makeGroup();
            answer.set("ask", given.get("ask").getFlag());
            return answer;
        };
        const auto browse = [this](const core::Data&) -> Outcome
        {
            mHost.chooseFiles("Packages", ".zip");
            return core::Data();
        };
        const auto finish = [this](const core::Data& started) { return finishPackages(started); };
        mCommands.add({ .name = "package open", .help = "Shows the window for finding and adding packages", .run = open, .menu = "File/Packages..." });
        mCommands.add({ .name = "package browse", .help = "Asks for a .zip with a package in it, with the computer's own window for that", .run = browse, .canRun = canRun });
        mCommands.add({ .name = "package add",
                        .help = "Puts a package and what it needs in the project",
                        .run = [this](const core::Data& given) { return startPackages(given, false); },
                        .arguments = { { "what", "its name in one of the sources, or where it is: a folder, a .zip or a web address", true, Argument::Kind::PLACE }, trust, changed, anyway, ask },
                        .finish = finish,
                        .canRun = canRun });
        mCommands.add({ .name = "package update",
                        .help = "Brings newer versions of the project's packages",
                        .run = [this](const core::Data& given) { return startPackages(given, true); },
                        .arguments = { { "what", "names, with commas between them, or all that have one", false }, trust, changed, anyway, ask },
                        .finish = finish,
                        .canRun = canRun });
        mCommands.add({ .name = "package answer", .help = "Goes on with adding packages after they were asked about", .run = goOn, .arguments = { trust, changed, ask }, .finish = finish, .canRun = [this]() { return mPackages.getQuestion() != Packages::Question::NONE; } });
        mCommands.add({ .name = "package stop", .help = "Gives up on those being added", .run = stop, .canRun = [this]() { return mPackages.isBusy() || mPackages.getQuestion() != Packages::Question::NONE; } });
        mCommands.add({ .name = "package remove",
                        .help = "Takes a package out of the project, with what only it needed",
                        .run = [this](const core::Data& given) { return removePackage(given); },
                        .arguments = { { "name", "of a package in the project" }, { "anyway", "even if something still uses it", false, Argument::Kind::FLAG } },
                        .canRun = canRun });
        CORE_ASSERT(mCommands.find("package add") != nullptr);
        CORE_ASSERT(mCommands.find("package remove") != nullptr);
    }

    void Editor::addPackageListing()
    {
        const auto canRun = [this]() { return mpProject != nullptr; };
        const auto list = [this](const core::Data&) -> Outcome
        {
            core::Data all = core::Data::makeGroup();
            for (const AddedPackage& added : mPackages.getAdded().getAll())
            {
                all.set(added.info.id, describePackage(added));
            }
            return all;
        };
        const auto refresh = [this](const core::Data&) -> Outcome
        {
            mPackages.getShelf().refresh(mPackages.getAdded().getAll());
            return core::Data();
        };
        const auto finishRefresh = [this](const core::Data&) -> std::optional<Outcome>
        {
            if (mPackages.getShelf().isBusy())
            {
                return std::nullopt;
            }
            core::Data newer = core::Data::makeGroup();
            for (const AddedPackage& added : mPackages.getAdded().getAll())
            {
                const std::optional<PackageShelf::Newer> found = mPackages.getShelf().findNewer(added);
                found.has_value() ? newer.set(added.info.id, found->version) : void();
            }
            core::Data answer = core::Data::makeGroup();
            answer.set("found", (int)mPackages.getShelf().getOffers().size());
            answer.set("newer", std::move(newer));
            return answer;
        };
        const auto look = [this](const core::Data& given) -> Outcome
        {
            const std::string name = given.get("name").getText();
            const AddedPackage* pAdded = mPackages.getAdded().findNamed(name);
            const std::vector<Packages::Coming>& coming = mPackages.getComing();
            const auto it = std::find_if(coming.begin(), coming.end(), [&name](const Packages::Coming& each) { return each.info.id == name || each.info.name == name; });
            if (pAdded == nullptr && it == coming.end())
            {
                return Outcome::failure("the project has no package called " + name);
            }
            std::error_code error;
            const std::string folder = std::filesystem::absolute(it != coming.end() ? it->folder : mFiles.getFolder() + "/" + AddedPackages::getFolder(pAdded->info.id), error).make_preferred().string();
            return engine::HostWindow::openOutside(folder) ? Outcome(core::Data(folder)) : Outcome::failure("couldn't open " + folder);
        };
        mCommands.add({ .name = "package list", .help = "The project's packages, with which have a newer version", .run = list, .canRun = canRun });
        mCommands.add({ .name = "package find", .help = "Packages that could be added", .run = [this](const core::Data& given) { return findPackages(given.get("text").getText()); }, .arguments = { { "text", "words that are in its name, its tags or what it says about itself", false } }, .canRun = canRun });
        mCommands.add({ .name = "package info", .help = "All that's known about one package", .run = [this](const core::Data& given) { return describePackageNamed(given.get("name").getText()); }, .arguments = { { "name", "of one in the project or in a source" } }, .canRun = canRun });
        mCommands.add({ .name = "package refresh", .help = "Asks every source again, and looks for newer versions", .run = refresh, .finish = finishRefresh, .canRun = canRun });
        mCommands.add({ .name = "package look", .help = "Opens the folder with a package's code and licence", .run = look, .arguments = { { "name", "of one in the project, or being added" } }, .canRun = canRun });
        CORE_ASSERT(mCommands.find("package list") != nullptr);
        CORE_ASSERT(mCommands.find("package look") != nullptr);
    }

    void Editor::addPackageSources()
    {
        const auto canRun = [this]() { return mpProject != nullptr; };
        const auto list = [this](const core::Data&) -> Outcome
        {
            core::Data all = core::Data::makeGroup();
            for (const PackageSource& source : mPackages.getShelf().getSources())
            {
                all.set(source.name, source.place + (source.problem.empty() ? "" : " (" + source.problem + ")"));
            }
            return all;
        };
        const auto add = [this](const core::Data& given) -> Outcome
        {
            const core::Result<bool> added = mPackages.getShelf().addSource(given.get("place").getText(), given.get("name").getText());
            return added.isOk() ? Outcome(core::Data("added")) : Outcome::failure(added.getError());
        };
        const auto remove = [this](const core::Data& given) -> Outcome
        {
            const core::Result<bool> removed = mPackages.getShelf().removeSource(given.get("name").getText());
            return removed.isOk() ? Outcome(core::Data("removed")) : Outcome::failure(removed.getError());
        };
        mCommands.add({ .name = "package source list", .help = "Where packages are found", .run = list, .canRun = canRun });
        mCommands.add({ .name = "package source add",
                        .help = "Has the project look for packages somewhere else as well",
                        .run = add,
                        .arguments = { { "place", "a folder with packages in it, such as a shared drive, or a web address of the same or of a list.json", true, Argument::Kind::PLACE }, { "name", "what to call it", false } },
                        .canRun = canRun });
        mCommands.add({ .name = "package source remove", .help = "No longer looks for packages there", .run = remove, .arguments = { { "name", "of a source" } }, .canRun = canRun });
        CORE_ASSERT(mCommands.find("package source add") != nullptr);
        CORE_ASSERT(mCommands.find("package source remove") != nullptr);
    }
}
