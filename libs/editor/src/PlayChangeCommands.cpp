#include <algorithm>
#include <charconv>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/SceneConflicts.h>

#include "Look.h"
#include "SceneCheck.h"
#include "editor/Editor.h"

// Keeping some of what was changed by hand while the game played, which is otherwise gone once it stops
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;
        using Kind = PlayChange::Kind;
        using objects::World;

        std::string describeDone(const PlayChange& change, const objects::SceneNames& names)
        {
            const std::size_t inside = change.states.empty() ? 0 : change.states.size() - 1;
            const std::string parent = change.parent.isNone() ? std::string() : names.getPath(objects::writeId(change.parent));
            switch (change.kind)
            {
            case Kind::ADDED:
                return inside > 0 ? "added, with " + std::to_string(inside) + " inside" : "added";
            case Kind::REMOVED:
                return "deleted";
            case Kind::MOVED:
                return !change.isElsewhere ? "put in another order" : change.parent.isNone() ? "taken out of what it was inside" : parent.empty() ? "put inside something else" : "put inside " + parent;
            case Kind::COMPONENT_ADDED:
                return change.type + " added";
            case Kind::COMPONENT_REMOVED:
                return change.type + " removed";
            case Kind::VALUE:
                break;
            }
            CORE_ASSERT(!change.value.empty());
            return change.type.empty() ? change.value : change.type + "." + change.value;
        }

        std::string count(std::size_t number)
        {
            return std::to_string(number) + (number == 1 ? " change" : " changes");
        }
    }

    void Editor::notePlayChanges(const Edits& edits)
    {
        const std::size_t before = mPlayChanges.getAll().size();
        edits.getHistory().addChangesTo(mPlayChanges);
        dropPointless(mPlayChanges);
        CORE_ASSERT(edits.getHistory().getUndo() != nullptr || mPlayChanges.getAll().size() <= before);
    }

    void Editor::dropPointless(PlayChanges& changes)
    {
        const std::size_t count = changes.getAll().size();
        for (std::size_t i = count; i > 0; i--)
        {
            const PlayChange& change = changes.getAll()[i - 1];
            const World& world = change.scene == mGlobal.getPath() ? mGlobal.getWorld() : mScene.getWorld();
            if (findFileProblem(change).empty() && isKept(world, change))
            {
                changes.remove(i - 1);
            }
        }
        CORE_ASSERT(changes.getAll().size() <= count);
    }

    std::string Editor::findFileProblem(const PlayChange& change)
    {
        CORE_ASSERT(!change.object.isNone());
        if (change.scene.empty())
        {
            return "the game made its objects itself, rather than from a scene";
        }
        const bool isOpen = change.scene == mScene.getPath() || (change.scene == mGlobal.getPath() && !mScene.isPrefab());
        return isOpen ? std::string() : "open " + change.scene + " to keep it";
    }

    std::string Editor::nameChanged(const PlayChange& change) const
    {
        CORE_ASSERT(!change.path.empty());
        return (!change.scene.empty() && change.scene == mGlobal.getPath() ? std::string(World::GLOBAL_NAME) : std::string()) + change.path;
    }

    Editor::ShownChange Editor::describeChange(const PlayChange& change, const objects::SceneNames& names)
    {
        const World& world = change.scene == mGlobal.getPath() ? mGlobal.getWorld() : mScene.getWorld();
        ShownChange shown = { .change = change, .path = nameChanged(change), .what = describeDone(change, names) };
        shown.problem = findFileProblem(change);
        shown.isKept = shown.problem.empty() && isKept(world, change);
        if (shown.problem.empty() && !shown.isKept)
        {
            shown.problem = findKeepProblem(world, change);
        }
        if (change.kind == Kind::VALUE)
        {
            const bool isThere = shown.problem.empty();
            shown.from = isThere && !shown.isKept ? objects::describeValue(readKeptValue(world, change), names) : std::string();
            shown.to = objects::describeValue(isThere ? findKeptValue(world, change) : change.data, names);
        }
        CORE_ASSERT(!shown.what.empty());
        return shown;
    }

    const std::vector<Editor::ShownChange>& Editor::listPlayChanges()
    {
        followPlayed();
        const std::string scene = mScene.getPath() + "|" + mGlobal.getPath() + "|" + std::to_string(mScene.getWorld().getVersion()) + "|" + std::to_string(mGlobal.getWorld().getVersion());
        std::string now = scene + "|" + std::to_string(mPlayChanges.getVersion());
        for (const Edits* pEdits : { &mPlayEdits, &mPlayGlobalEdits })
        {
            now += "|" + std::to_string(pEdits->getWorld() != nullptr ? pEdits->getWorld()->getVersion() : -1);
        }
        if (now == mShownChangesFor)
        {
            return mShownChanges;
        }
        PlayChanges changes = mPlayChanges;
        for (const Edits* pEdits : { &mPlayEdits, &mPlayGlobalEdits })
        {
            if (!mStage.isOpen()) // Which nothing of is to be kept
            {
                pEdits->getHistory().addChangesTo(changes);
            }
        }
        if (mPlayer.isPlaying())
        {
            dropPointless(changes);
        }
        mShownChangesFor = std::move(now);
        if (!changes.getAll().empty() && (mpSceneNames == nullptr || mSceneNamesFor != scene))
        {
            mpSceneNames = std::make_unique<objects::SceneNames>(Settling::findNames(mScene.getWorld().save(), mGlobal.isOpen() ? &mGlobal.getWorld() : nullptr));
            mSceneNamesFor = scene;
        }
        showChanges(changes);
        CORE_ASSERT(mShownChanges.size() == changes.getAll().size());
        return mShownChanges;
    }

    void Editor::showChanges(const PlayChanges& changes)
    {
        std::vector<objects::Id> objects; // Each one's go together, in the order those were first changed
        mShownChanges.clear();
        for (std::size_t i = 0; i < changes.getAll().size(); i++)
        {
            CORE_ASSERT(mpSceneNames != nullptr);
            mShownChanges.push_back(describeChange(changes.getAll()[i], *mpSceneNames));
            mShownChanges.back().place = i;
            if (std::find(objects.begin(), objects.end(), mShownChanges.back().change.object) == objects.end())
            {
                objects.push_back(mShownChanges.back().change.object);
            }
        }
        const auto findObject = [&objects](const ShownChange& shown) { return std::find(objects.begin(), objects.end(), shown.change.object) - objects.begin(); };
        std::stable_sort(mShownChanges.begin(), mShownChanges.end(), [&findObject](const ShownChange& one, const ShownChange& other) { return findObject(one) < findObject(other); });
        CORE_ASSERT(objects.size() <= mShownChanges.size());
    }

    std::size_t Editor::keepPlayChanges(const std::vector<std::size_t>& which)
    {
        CORE_ASSERT(!mPlayer.isPlaying());
        const std::vector<ShownChange>& all = listPlayChanges();
        std::vector<ShownChange> chosen;
        for (const std::size_t i : which)
        {
            if (CORE_ASSERT(i < all.size()) && findFileProblem(all[i].change).empty() && !all[i].isKept)
            {
                chosen.push_back(all[i]);
            }
        }
        std::sort(chosen.begin(), chosen.end(), [](const ShownChange& one, const ShownChange& other) { return one.place < other.place; });
        std::vector<PlayChange> own;
        std::vector<PlayChange> global;
        for (const ShownChange& shown : chosen)
        {
            (shown.change.scene == mGlobal.getPath() ? global : own).push_back(shown.change);
        }
        const std::string name = chosen.size() == 1 ? "Keep " + chosen.front().path + " " + chosen.front().what : "Keep " + count(chosen.size());
        const std::vector<std::string> before = listLost();
        const std::size_t kept = mScene.getEdits().keepPlayed(name, own, global);
        for (const std::string& lost : listLost())
        {
            if (std::find(before.begin(), before.end(), lost) == before.end())
            {
                engine::logWarning("EDITOR: %s points at something that was only in the game", lost.c_str());
            }
        }
        CORE_ASSERT(kept <= chosen.size());
        return kept;
    }

    std::vector<std::string> Editor::listLost()
    {
        std::vector<std::string> all = findLost(mScene.getWorld());
        for (const std::string& lost : findLost(mGlobal.getWorld()))
        {
            all.push_back(std::string(World::GLOBAL_NAME) + lost);
        }
        CORE_ASSERT(std::none_of(all.begin(), all.end(), [](const std::string& lost) { return lost.empty(); }));
        return all;
    }

    core::Result<std::vector<std::size_t>> Editor::readWhich(const std::string& text)
    {
        using Which = core::Result<std::vector<std::size_t>>;
        const std::size_t most = listPlayChanges().size();
        std::vector<std::size_t> which;
        for (std::size_t i = 0; i < most && text == "all"; i++)
        {
            which.push_back(i);
        }
        std::size_t from = 0;
        for (std::size_t i = 0; i <= text.size() && text != "all"; i++)
        {
            if (i < text.size() && text[i] != ',')
            {
                continue;
            }
            std::size_t number = 0;
            const std::from_chars_result read = std::from_chars(text.data() + from, text.data() + i, number);
            if (read.ec != std::errc() || read.ptr != text.data() + i || number == 0 || number > most)
            {
                return Which::failure("there are " + count(most) + ", by number such as 2 or 1,3, or all");
            }
            which.push_back(number - 1);
            from = i + 1;
        }
        CORE_ASSERT(which.size() <= text.size() + most);
        return which;
    }

    core::Data Editor::describePlayChanges()
    {
        core::Data list = core::Data::makeList();
        for (const ShownChange& shown : listPlayChanges())
        {
            CORE_ASSERT(!shown.path.empty());
            core::Data data = core::Data::makeGroup();
            data.set("number", (std::int64_t)list.getCount() + 1);
            data.set("object", shown.path);
            data.set("change", shown.what);
            for (const std::pair<const char*, const std::string*>& each : { std::pair("from", &shown.from), std::pair("to", &shown.to), std::pair("problem", &shown.problem) })
            {
                if (!each.second->empty())
                {
                    data.set(each.first, *each.second);
                }
            }
            data.set("kept", shown.isKept);
            list.add(std::move(data));
        }
        CORE_ASSERT(list.getCount() == mShownChanges.size());
        return list;
    }

    Outcome Editor::keepNamedChanges(const std::string& which)
    {
        const core::Result<std::vector<std::size_t>> read = readWhich(which);
        if (!read.isOk())
        {
            return Outcome::failure(read.getError());
        }
        std::string problem = "there's nothing left to keep";
        for (const std::size_t i : read.getValue())
        {
            const ShownChange& shown = mShownChanges[i];
            problem = shown.problem.empty() ? problem : shown.path + " " + shown.what + ": " + shown.problem;
        }
        const std::size_t kept = keepPlayChanges(read.getValue());
        CORE_ASSERT(!problem.empty());
        if (kept == 0)
        {
            return Outcome::failure(problem);
        }
        engine::logInfo("EDITOR: kept %s from the game", count(kept).c_str());
        return describePlayChanges();
    }

    Outcome Editor::forgetChanges(const std::string& which)
    {
        const core::Result<std::vector<std::size_t>> read = readWhich(which);
        if (!read.isOk())
        {
            return Outcome::failure(read.getError());
        }
        std::vector<std::size_t> places;
        for (const std::size_t i : read.getValue())
        {
            places.push_back(mShownChanges[i].place);
        }
        std::sort(places.rbegin(), places.rend());
        places.erase(std::unique(places.begin(), places.end()), places.end());
        CORE_ASSERT(!mPlayer.isPlaying());
        CORE_ASSERT(mPlayChanges.getAll().size() == mShownChanges.size());
        for (const std::size_t place : places)
        {
            mPlayChanges.remove(place);
        }
        return describePlayChanges();
    }

    void Editor::addPlayChangeCommands()
    {
        const auto canKeep = [this]() { return !mPlayer.isPlaying() && !listPlayChanges().empty(); };
        const auto show = [this](const core::Data&) -> Outcome
        {
            showBeside("Play Changes", "Inspector");
            return describePlayChanges();
        };
        const Argument which = { "which", "their numbers in play changes, such as 2 or 1,3, or all" };
        mCommands.add({ .name = "play changes", .help = "Shows what was changed by hand while the game played, which is gone unless it's kept", .run = show });
        mCommands.add({ .name = "play keep",
                        .help = "Puts changes that were made while the game played in the scene",
                        .run = [this](const core::Data& given) { return keepNamedChanges(given.get("which").getText()); },
                        .arguments = { which },
                        .canRun = canKeep });
        mCommands.add({ .name = "play forget",
                        .help = "Takes changes off the list of those that were made while the game played",
                        .run = [this](const core::Data& given) { return forgetChanges(given.get("which").getText()); },
                        .arguments = { which },
                        .canRun = canKeep });
        CORE_ASSERT(mCommands.find("play keep") != nullptr);
        CORE_ASSERT(mCommands.find("play forget") != nullptr);
    }

    void Editor::drawChangesButton()
    {
        const std::vector<ShownChange>& all = listPlayChanges();
        const std::ptrdiff_t left = std::count_if(all.begin(), all.end(), [](const ShownChange& shown) { return !shown.isKept && shown.problem.empty(); });
        CORE_ASSERT(left >= 0);
        if (left == 0)
        {
            return;
        }
        ImGui::SameLine(0.0f, 12.0f);
        const std::string label = std::string(ICON_FA_FLOPPY_DISK "  ") + std::to_string(left) + "###changes";
        if (ImGui::Button(label.c_str()))
        {
            use("play changes");
        }
        ImGui::SetItemTooltip("%s made while playing, to choose from which to keep", count((std::size_t)left).c_str());
        CORE_ASSERT((std::size_t)left <= all.size());
    }
}
