#include <utility>

#include <core/Assert.h>

#include "editor/Editor.h"

// Commands for prefabs: files with an object in them, for making as many of it as are wanted
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;

        const Argument OBJECT = { "object", "its name, path or id, or that of something inside it; what's chosen unless given", false };

        Outcome say(const Edits::Outcome& outcome, core::Data answer)
        {
            CORE_ASSERT(outcome.isOk() || !outcome.getError().empty());
            return outcome.isOk() ? Outcome(std::move(answer)) : Outcome::failure(outcome.getError());
        }
    }

    // The one object that's named or chosen. Only while the game doesn't play, unless it's only looked at.
    core::Result<objects::Id> Editor::findOne(const core::Data& given, bool isForFile)
    {
        using Found = core::Result<objects::Id>;
        if (isForFile && mPlayer.isPlaying())
        {
            return Found::failure("the game has to stop first");
        }
        const core::Result<Edits::Ids> ids = findNamed(given.get("object").getText());
        if (!ids.isOk())
        {
            return Found::failure(ids.getError());
        }
        const Edits::Ids outermost = getEditsWith(ids.getValue().front()).getOutermost(ids.getValue());
        CORE_ASSERT(!outermost.empty());
        return outermost.size() == 1 ? Found(outermost.front()) : Found::failure("choose only one object, or put the others inside it first");
    }

    core::Result<core::Data> Editor::makePrefab(const core::Data& given)
    {
        const core::Result<objects::Id> found = findOne(given, true);
        if (!found.isOk())
        {
            return Outcome::failure(found.getError());
        }
        const objects::GameObject* pObject = getEditsWith(found.getValue()).find(found.getValue());
        std::string wanted = ProjectFiles::tidy(given.get("path").getText());
        const ProjectFiles::Entry* pFolder = mFiles.find(wanted);
        if (wanted.empty() || (pFolder != nullptr && pFolder->isFolder)) // Its own name then, as far as files can have it
        {
            std::string name;
            for (const char letter : pObject->getName())
            {
                name += ProjectFiles::isNameFine("a" + std::string(1, letter) + "a") ? letter : '-';
            }
            wanted = (wanted.empty() ? std::string(ProjectFiles::ASSETS) : wanted) + "/" + name;
        }
        wanted += wanted.ends_with(OpenScene::PREFAB) ? "" : std::string(OpenScene::PREFAB);
        const std::string path = OpenScene::findPath(wanted);
        const Edits::Outcome made = path.empty() ? Edits::Outcome::failure("a prefab can't be called \"" + wanted + "\"") : getSceneWith(found.getValue()).makePrefab(found.getValue(), path);
        CORE_ASSERT(pObject != nullptr);
        (void)mFiles.lookAgain();
        return say(made, path);
    }

    core::Result<core::Data> Editor::changePrefab(const core::Data& given, bool isApplied)
    {
        const core::Result<objects::Id> found = findOne(given, isApplied);
        if (!found.isOk())
        {
            return Outcome::failure(found.getError());
        }
        const objects::Id id = found.getValue();
        const std::string value = given.get("value").getText();
        Edits& edits = getEditsWith(id);
        const objects::GameObject* pInstance = edits.findInstance(id);
        const std::string path = pInstance != nullptr ? pInstance->getPrefab() : std::string();
        if (isApplied)
        {
            CORE_ASSERT(!mPlayer.isPlaying());
            OpenScene& scene = getSceneWith(id);
            const Edits::Outcome applied = value.empty() ? scene.applyPrefab(id) : scene.applyValue(id, value);
            (&scene == &mGlobal ? mScene : mGlobal).noteChanged({ path }); // It can have some from the same prefab
            return say(applied, path);
        }
        CORE_ASSERT(!id.isNone());
        return say(value.empty() ? edits.resetPrefab(id) : edits.resetValue(id, value), path);
    }

    void Editor::addPrefabCommands()
    {
        const auto make = [this](const core::Data& given) -> Outcome { return makePrefab(given); };
        const auto apply = [this](const core::Data& given) -> Outcome { return changePrefab(given, true); };
        const auto revert = [this](const core::Data& given) -> Outcome { return changePrefab(given, false); };
        const auto unpack = [this](const core::Data& given) -> Outcome
        {
            const core::Result<objects::Id> found = findOne(given, false);
            return found.isOk() ? say(getEditsWith(found.getValue()).unlinkPrefab(found.getValue()), {}) : Outcome::failure(found.getError());
        };
        const auto changes = [this](const core::Data& given) -> Outcome
        {
            const core::Result<objects::Id> found = findOne(given, false);
            objects::GameObject* pInstance = found.isOk() ? getEditsWith(found.getValue()).findInstance(found.getValue()) : nullptr;
            if (pInstance == nullptr)
            {
                return Outcome::failure(found.isOk() ? "it isn't from a prefab" : found.getError());
            }
            return pInstance->getWorld().describeChanges(*pInstance);
        };
        const auto close = [this](const core::Data& given) -> Outcome
        {
            core::Data next = given;
            next.set("name", mScene.getLastScene());
            return mCommands.run("scene open", next);
        };
        const auto open = [this](const core::Data& given) -> Outcome
        {
            const core::Result<objects::Id> found = findOne(given, true);
            const objects::GameObject* pInstance = found.isOk() ? getEditsWith(found.getValue()).findInstance(found.getValue()) : nullptr;
            if (pInstance == nullptr)
            {
                return Outcome::failure(found.isOk() ? "it isn't from a prefab" : found.getError());
            }
            core::Data next = core::Data::makeGroup();
            next.set("name", pInstance->getPrefab());
            next.set("discard", given.get("discard").getFlag());
            return mCommands.run("scene open", next);
        };
        const Argument value = { "value", "only this one, such as position or Light.intensity; everything unless given", false };
        const Argument discard = { "discard", "whether to give up changes that aren't saved", false, Argument::Kind::FLAG };
        mCommands.add({ .name = "prefab make",
                        .help = "Makes a prefab from an object and what's inside it, and has the object be from it",
                        .run = make,
                        .arguments = { OBJECT, { "path", "the file, such as post, or a folder such as assets/props; the object's name in assets unless given", false } } });
        mCommands.add({ .name = "prefab apply", .help = "Puts what was changed in an object in its prefab, and so in all others from it", .run = apply, .arguments = { OBJECT, value } });
        mCommands.add({ .name = "prefab revert", .help = "Puts an object back to how its prefab has it, but for its name and where it is", .run = revert, .arguments = { OBJECT, value } });
        mCommands.add({ .name = "prefab unpack", .help = "Has an object no longer be from its prefab, and stay as it is", .run = unpack, .arguments = { OBJECT } });
        mCommands.add({ .name = "prefab changes", .help = "Says what's different about an object from how its prefab has it", .run = changes, .arguments = { OBJECT } });
        mCommands.add({ .name = "prefab open", .help = "Opens the prefab that an object is from, in place of the scene", .run = open, .arguments = { OBJECT, discard }, .losesChanges = true });
        mCommands.add({ .name = "prefab close", .help = "Goes back from a prefab that's open to the scene that was before", .run = close, .arguments = { discard }, .canRun = [this]() { return mScene.isPrefab() && !mScene.getLastScene().empty(); }, .losesChanges = true });
        CORE_ASSERT(mCommands.find("prefab make") != nullptr);
        CORE_ASSERT(mCommands.find("prefab close") != nullptr);
    }
}
