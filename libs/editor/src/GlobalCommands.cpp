#include <algorithm>
#include <filesystem>
#include <utility>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "Files.h"
#include "SceneCheck.h"
#include "editor/Editor.h"

// The scene file whose objects are there in every other scene, which is open beside whichever one is worked on
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;
        using objects::GameObject;
        using objects::World;

        constexpr const char* SETTING = "scenes.global";
    }

    void Editor::followPlayed()
    {
        World* pPlayed = mPlayer.getWorld();
        World* pGlobal = mPlayer.getGlobalWorld();
        mPlayEdits.setMoment(mPlayer.getRewinder().getLastNumber());
        mPlayGlobalEdits.setMoment(mPlayer.getRewinder().getLastNumber());
        if (pPlayed == mPlayEdits.getWorld() && pGlobal == mPlayGlobalEdits.getWorld())
        {
            return;
        }
        // The same objects are chosen in the game as in the scenes it was made from
        const bool wasPlaying = mPlayEdits.getWorld() != nullptr || mPlayGlobalEdits.getWorld() != nullptr;
        const Edits& level = wasPlaying ? mPlayEdits : mScene.getEdits();
        const Edits& global = wasPlaying ? mPlayGlobalEdits : mGlobal.getEdits();
        const Edits::Ids chosen = !global.getChosen().empty() ? global.getChosen() : level.getChosen();
        for (const Edits* pEdits : { &mPlayEdits, &mPlayGlobalEdits })
        {
            if (!mStage.isOpen() && pEdits->getWorld() != (pEdits == &mPlayEdits ? pPlayed : pGlobal))
            {
                notePlayChanges(*pEdits);
            }
        }
        mPlayEdits.setWorld(pPlayed);
        mPlayGlobalEdits.setWorld(pGlobal);
        const bool isPlaying = pPlayed != nullptr || pGlobal != nullptr;
        Edits& nextGlobal = isPlaying ? mPlayGlobalEdits : mGlobal.getEdits();
        const bool isGlobal = std::any_of(chosen.begin(), chosen.end(), [&nextGlobal](objects::Id id) { return nextGlobal.find(id) != nullptr; });
        (isGlobal ? nextGlobal : isPlaying ? mPlayEdits : mScene.getEdits()).choose(chosen);
        CORE_ASSERT(mPlayEdits.getWorld() == pPlayed);
        CORE_ASSERT(mPlayGlobalEdits.getWorld() == pGlobal);
    }

    Edits& Editor::getEdits()
    {
        followPlayed();
        return mPlayer.isPlaying() ? mPlayEdits : mScene.getEdits();
    }

    Edits* Editor::findGlobalEdits()
    {
        followPlayed();
        Edits& edits = mPlayer.isPlaying() ? mPlayGlobalEdits : mGlobal.getEdits();
        const bool isHidden = !mPlayer.isPlaying() && mScene.isPrefab();
        CORE_ASSERT(&edits != &getEdits());
        return edits.getWorld() != nullptr && !isHidden ? &edits : nullptr;
    }

    std::vector<Edits*> Editor::listEdits()
    {
        std::vector<Edits*> all;
        for (Edits* pEdits : { &getEdits(), findGlobalEdits() })
        {
            if (pEdits != nullptr && pEdits->getWorld() != nullptr)
            {
                all.push_back(pEdits);
            }
        }
        CORE_ASSERT(all.size() <= 2);
        return all;
    }

    Edits& Editor::getChosenEdits()
    {
        Edits* pGlobal = findGlobalEdits();
        CORE_ASSERT(pGlobal == nullptr || pGlobal->getChosen().empty() || getEdits().getChosen().empty());
        return pGlobal != nullptr && !pGlobal->getChosen().empty() ? *pGlobal : getEdits();
    }

    Edits& Editor::getEditsWith(objects::Id id)
    {
        Edits* pGlobal = findGlobalEdits();
        CORE_ASSERT(pGlobal != &getEdits());
        return getEdits().find(id) == nullptr && pGlobal != nullptr && pGlobal->find(id) != nullptr ? *pGlobal : getEdits();
    }

    OpenScene& Editor::getSceneWith(objects::Id id)
    {
        CORE_ASSERT(!mPlayer.isPlaying());
        return &getEditsWith(id) == &mGlobal.getEdits() ? mGlobal : mScene;
    }

    OpenScene& Editor::getUnsettled()
    {
        const bool isGlobal = mScene.getSettling().isEmpty() && mGlobal.isOpen() && !mGlobal.getSettling().isEmpty();
        CORE_ASSERT(!isGlobal || mGlobal.isOpen());
        return isGlobal ? mGlobal : mScene;
    }

    void Editor::choose(const Edits::Ids& ids)
    {
        (ids.empty() ? getEdits() : getEditsWith(ids.back())).choose(ids);
        CORE_ASSERT(getChosenEdits().getChosen().size() <= ids.size());
    }

    void Editor::chooseEvent(const std::string& event)
    {
        choose({});
        mChosenEvent = event;
        CORE_ASSERT(getChosenEvent() == event);
    }

    std::string Editor::getChosenEvent()
    {
        if (!getChosenEdits().getChosen().empty())
        {
            mChosenEvent.clear();
        }
        CORE_ASSERT(mChosenEvent.empty() || getChosenEdits().getChosen().empty());
        return mChosenEvent;
    }

    bool Editor::takeShownComponent(objects::Id component)
    {
        CORE_ASSERT(!component.isNone());
        const bool isIt = component == mShownComponent;
        mShownComponent = isIt ? objects::Id() : mShownComponent;
        return isIt;
    }

    std::string Editor::namePath(const GameObject& object)
    {
        const Edits* pGlobal = findGlobalEdits();
        CORE_ASSERT(!object.getId().isNone());
        return (pGlobal != nullptr && pGlobal->getWorld() == &object.getWorld() ? std::string(World::GLOBAL_NAME) : std::string()) + object.getPath();
    }

    core::Data Editor::nameObject(const GameObject& object)
    {
        core::Data data = core::Data::makeGroup();
        data.set("path", namePath(object));
        data.set("id", "#" + objects::writeId(object.getId()));
        CORE_ASSERT(data.getCount() == 2);
        return data;
    }

    core::Data Editor::nameObjects(const Edits::Ids& ids)
    {
        core::Data list = core::Data::makeList();
        for (const objects::Id id : ids)
        {
            if (const GameObject* pObject = getEditsWith(id).find(id))
            {
                list.add(nameObject(*pObject));
            }
        }
        CORE_ASSERT(list.getCount() <= ids.size());
        return list;
    }

    core::Result<Edits::Ids> Editor::findNamed(const std::string& name)
    {
        using Found = core::Result<Edits::Ids>;
        const std::vector<Edits*> all = listEdits();
        if (all.empty())
        {
            return Found::failure(mPlayer.isPlaying() ? "the game's scene isn't made of objects" : "there's no scene open");
        }
        if (name.empty())
        {
            const Edits::Ids& chosen = getChosenEdits().getChosen();
            return !chosen.empty() ? Found(chosen) : Found::failure("nothing is chosen, so say which object");
        }
        const bool isGlobal = name.starts_with(World::GLOBAL_NAME);
        std::vector<GameObject*> found;
        for (const Edits* pEdits : all) // The scene's own come first
        {
            if (found.empty() && (!isGlobal || pEdits == findGlobalEdits()))
            {
                found = pEdits->getWorld()->findAll(isGlobal ? name.substr(World::GLOBAL_NAME.size()) : name);
            }
        }
        if (found.empty())
        {
            return Found::failure("there's no object called " + name + "; \"object list\" lists them");
        }
        if (found.size() > 1)
        {
            std::string text = "there are " + std::to_string(found.size()) + " objects called " + name + ", so use an id:";
            for (const GameObject* pObject : found)
            {
                text += "\n#" + objects::writeId(pObject->getId()) + " " + namePath(*pObject);
            }
            return Found::failure(text);
        }
        CORE_ASSERT(found.front() != nullptr);
        return Edits::Ids{ found.front()->getId() };
    }

    core::Result<Editor::Spot> Editor::findSpot(const std::string& name)
    {
        using Found = core::Result<Spot>;
        const World* pWorld = getEdits().getWorld();
        const bool isWord = name + ":" == World::GLOBAL_NAME && (pWorld == nullptr || pWorld->findAll(name).empty()); // Unless something is called that
        if (name.empty() || name == World::GLOBAL_NAME || isWord)
        {
            return Spot{ .isGlobal = !name.empty() };
        }
        const core::Result<Edits::Ids> found = findNamed(name);
        if (!found.isOk())
        {
            return Found::failure(found.getError());
        }
        CORE_ASSERT(!found.getValue().empty());
        const objects::Id id = found.getValue().front();
        return Spot{ .isGlobal = &getEditsWith(id) == findGlobalEdits(), .parent = id };
    }

    core::Result<Edits*> Editor::openEdits(bool isGlobal)
    {
        using Opened = core::Result<Edits*>;
        if (isGlobal && findGlobalEdits() == nullptr)
        {
            const core::Result<bool> made = makeGlobal();
            if (!made.isOk())
            {
                return Opened::failure(made.getError());
            }
        }
        Edits* pEdits = isGlobal ? findGlobalEdits() : &getEdits();
        CORE_ASSERT(pEdits != nullptr);
        return pEdits;
    }

    core::Result<bool> Editor::makeGlobal()
    {
        using Made = core::Result<bool>;
        if (mPlayer.isPlaying() || mScene.isPrefab() || mpProject == nullptr)
        {
            return Made::failure(mpProject == nullptr ? "no project is open" : mPlayer.isPlaying() ? "the game has no Global scene, and it has to stop before one can be made" : "a prefab is open, which is for any scene");
        }
        if (mGlobal.isOpen())
        {
            return true;
        }
        if (mSettings.getFiles().empty())
        {
            return Made::failure("the project has no settings file in its config folder, which has to name it");
        }
        // Called after the project, as games that are built together share a folder
        const std::string given = mSettings.getText(SETTING);
        const std::string path = !given.empty() ? given : std::string(ProjectFiles::ASSETS) + "/" + mpProject->target + "_global.scene";
        const bool isThere = getFileTime(mpProject->folder + "/" + path) != 0;
        Made opened = isThere ? mGlobal.open(path) : mGlobal.make(path, OpenScene::Start::EMPTY);
        if (!opened.isOk())
        {
            return opened;
        }
        const ProjectSettings::Outcome named = path == given ? ProjectSettings::Outcome(true) : mSettings.set(mSettings.getFiles().front(), SETTING, path);
        if (!named.isOk())
        {
            mGlobal.close();
            return Made::failure(named.getError());
        }
        mGlobalPath = path;
        (void)mFiles.lookAgain();
        engine::logInfo("EDITOR: %s has what's Global from now on, and config/%s names it", path.c_str(), mSettings.getFiles().front().c_str());
        CORE_ASSERT(mGlobal.isOpen());
        return true;
    }

    void Editor::followGlobal()
    {
        const std::string path = mSettings.getText(SETTING);
        if (path == mGlobalPath || !mGlobal.isSaved() || !mCode.isLoaded() || mPlayer.isPlaying())
        {
            return;
        }
        const bool isFirst = mGlobalPath.empty();
        mGlobalPath = path;
        if (isFirst && mGlobal.recover())
        {
            return;
        }
        mGlobal.close();
        const Edits::Outcome opened = path.empty() ? Edits::Outcome(true) : mGlobal.open(path);
        if (!opened.isOk())
        {
            engine::logWarning("EDITOR: %s", opened.getError().c_str());
        }
        CORE_ASSERT(mGlobal.isOpen() == (!path.empty() && opened.isOk()));
    }

    bool Editor::moveGlobal(const std::string& from, const std::string& to)
    {
        const std::string path = renamePath(mGlobalPath, from, to);
        CORE_ASSERT(!from.empty() && !to.empty());
        if (path == mGlobalPath || mSettings.getFiles().empty())
        {
            return false;
        }
        mGlobalPath = path;
        const ProjectSettings::Outcome named = mSettings.set(mSettings.getFiles().front(), SETTING, path);
        CORE_ASSERT(named.isOk() || !named.getError().empty());
        return named.isOk();
    }

    Edits::Outcome Editor::moveObjects(const Edits::Ids& ids, bool isToGlobal, objects::Id parent, std::size_t place)
    {
        if (ids.empty())
        {
            return Edits::Outcome::failure("nothing is chosen");
        }
        const core::Result<Edits*> opened = openEdits(isToGlobal);
        if (!opened.isOk())
        {
            return Edits::Outcome::failure(opened.getError());
        }
        Edits& from = getEditsWith(ids.front());
        if (&from == opened.getValue())
        {
            return from.move(ids, parent, place);
        }
        if (mPlayer.isPlaying())
        {
            return Edits::Outcome::failure("the game has to stop before anything can become Global or stop being it");
        }
        const std::vector<std::string> before = findLost(mGlobal.getWorld());
        const Edits::Outcome moved = from.moveBeside(ids, parent, place);
        for (const std::string& lost : findLost(mGlobal.getWorld()))
        {
            if (std::find(before.begin(), before.end(), lost) == before.end())
            {
                engine::logWarning("EDITOR: %s%s points at something in the scene now, which nothing Global can", std::string(World::GLOBAL_NAME).c_str(), lost.c_str());
            }
        }
        CORE_ASSERT(moved.isOk() || !moved.getError().empty());
        return moved;
    }

    Outcome Editor::goBack(bool isUndo)
    {
        const auto findStep = [isUndo](const Edits& edits) { return isUndo ? edits.getHistory().getUndo() : edits.getHistory().getRedo(); };
        Edits* pWanted = nullptr;
        const History::Step* pStep = nullptr;
        int halves = 0;
        const std::vector<Edits*> all = listEdits();
        for (Edits* pEdits : all) // The last change to either goes back first, and the first of them comes again first
        {
            const History::Step* pEach = findStep(*pEdits);
            if (pEach != nullptr && (pStep == nullptr || (isUndo ? pEach->number > pStep->number : pEach->number < pStep->number)))
            {
                pWanted = pEdits;
                pStep = pEach;
            }
        }
        if (pStep == nullptr)
        {
            return Outcome::failure(isUndo ? "there's nothing to undo" : "there's nothing to do again");
        }
        const std::uint64_t number = pStep->number;
        const bool isShared = pStep->isShared;
        const std::string name = pStep->name;
        const auto hasIt = [&findStep, number](const Edits* pEdits) { return findStep(*pEdits) != nullptr && findStep(*pEdits)->number == number; };
        if (isShared && std::count_if(all.begin(), all.end(), hasIt) != 2)
        {
            pWanted->getHistory().dropShared();
            return Outcome::failure("where it was moved from isn't open any more");
        }
        for (Edits* pEdits : all)
        {
            if (hasIt(pEdits))
            {
                halves += (isUndo ? pEdits->undo() : pEdits->redo()).empty() ? 0 : 1;
            }
        }
        CORE_ASSERT(halves == (isShared ? 2 : 1));
        return core::Data(name);
    }

    std::vector<std::string> Editor::listScenes() const
    {
        std::vector<std::string> scenes = mpProject != nullptr ? OpenScene::findScenes(mpProject->folder) : std::vector<std::string>();
        std::erase(scenes, mSettings.getText(SETTING));
        CORE_ASSERT(mpProject != nullptr || scenes.empty());
        return scenes;
    }

    std::string Editor::findLosses(const Command& command, const core::Data& given) const
    {
        const bool isGivenUp = given.get("discard").getFlag();
        const bool hasScene = command.losesChanges && !mScene.isSaved() && !isGivenUp;
        const bool hasGlobal = command.losesGlobal && !mGlobal.isSaved() && !isGivenUp;
        const bool hasFiles = command.losesGlobal && !isGivenUp;
        const std::vector<std::string> drawings = hasFiles ? mDrawings.listUnsaved() : std::vector<std::string>();
        const std::vector<std::string> effects = hasFiles ? mEffects.listUnsaved() : std::vector<std::string>();
        const std::vector<std::string> sounds = hasFiles ? mSounds.listUnsaved() : std::vector<std::string>();
        const std::vector<std::string> songs = hasFiles ? mSongs.listUnsaved() : std::vector<std::string>();
        CORE_ASSERT(!hasScene || mScene.isOpen());
        std::vector<std::string> lost;
        hasScene ? lost.push_back(mScene.getName()) : void();
        hasGlobal ? lost.push_back(lost.empty() ? "The Global scene" : "the Global scene") : void();
        !drawings.empty() ? lost.push_back(drawings.size() == 1 ? Drawings::getName(drawings.front()) : std::to_string(drawings.size()) + " drawings") : void();
        !effects.empty() ? lost.push_back(effects.size() == 1 ? EffectFiles::getName(effects.front()) : std::to_string(effects.size()) + " effects") : void();
        !sounds.empty() ? lost.push_back(sounds.size() == 1 ? SoundFiles::getName(sounds.front()) : std::to_string(sounds.size()) + " sounds") : void();
        !songs.empty() ? lost.push_back(songs.size() == 1 ? SongFiles::getName(songs.front()) : std::to_string(songs.size()) + " songs") : void();
        std::string text;
        for (std::size_t i = 0; i < lost.size(); i++)
        {
            text += (i == 0 ? "" : i + 1 == lost.size() ? " and " : ", ") + lost[i];
        }
        const bool isMany = lost.size() > 1 || (!hasScene && !hasGlobal && drawings.size() + effects.size() + sounds.size() + songs.size() > 1);
        return lost.empty() ? text : text + (isMany ? " have" : " has") + " changes that aren't saved";
    }

    void Editor::addGlobalCommands()
    {
        const auto make = [this](const core::Data&) -> Outcome
        {
            const core::Result<bool> made = makeGlobal();
            return made.isOk() ? Outcome(core::Data(mGlobal.getPath())) : Outcome::failure(made.getError());
        };
        mCommands.add({ .name = "scene global",
                        .help = "Gives the scene file whose objects are there in every other scene, and makes it if there's none. Its objects have names such as Global:Score, and Global is a parent to add to.",
                        .run = make });
        CORE_ASSERT(mCommands.find("scene global") != nullptr);
    }
}
