#include "editor/OpenScene.h"

#include <algorithm>
#include <filesystem>
#include <utility>

#include <core/Assert.h>
#include <engine/Storage.h>
#include <engine/Tools.h>
#include <objects/Body.h>
#include <objects/Camera.h>
#include <objects/Light.h>
#include <objects/Shape.h>

#include "Files.h"
#include "SceneCheck.h"
#include "editor/Address.h"
#include "editor/Layouts.h"

namespace editor
{
    namespace
    {
        constexpr const char* ASSETS = "assets";
        constexpr const char* ENDING = ".scene";
        constexpr float COPY_SECONDS = 5.0f; // Between copies of unsaved changes
        constexpr float LOOK_SECONDS = 0.5f; // Between looks at whether something else changed the file

        using Outcome = core::Result<bool>;

        // What there is in a new scene, so that something can be seen
        void fill(objects::World& world)
        {
            CORE_ASSERT(world.getCount() == 0);
            objects::GameObject& camera = world.add("Camera");
            camera.setPosition({ 0.0f, 2.0f, 8.0f });
            camera.setAngles({ -8.0f, 0.0f, 0.0f });
            objects::GameObject& sun = world.add("Sun");
            sun.setPosition({ 0.0f, 10.0f, 0.0f }); // Only which way it faces matters, but it's easier to find up there
            sun.setAngles({ -40.0f, 35.0f, 0.0f });
            sun.add<objects::Light>().kind = objects::Light::Kind::SUN;
            const bool hasBoth = camera.add("Camera") != nullptr && world.add("Sky").add("Sky") != nullptr;
            CORE_ASSERT(hasBoth);
            objects::GameObject& ground = world.add("Ground");
            ground.setScale({ 20.0f, 1.0f, 20.0f });
            ground.add<objects::Shape>().form = objects::Shape::Form::PLANE;
            ground.add<objects::Body>().kind = objects::Body::Kind::STILL; // So that a hero can stand on it
        }

        // The same for a flat one, with its floor along the bottom
        void fillFlat(objects::World& world, bool hasFloor)
        {
            constexpr float HEIGHT = 9.0f; // Of what the camera sees
            CORE_ASSERT(world.getCount() == 0);
            objects::GameObject& camera = world.add("Camera");
            camera.setPosition({ 0.0f, HEIGHT * 0.5f - 1.0f, 10.0f });
            objects::Camera& seen = camera.add<objects::Camera>();
            seen.isFlat = true;
            seen.height = HEIGHT;
            if (hasFloor)
            {
                objects::GameObject& ground = world.add("Ground");
                ground.setPosition({ 0.0f, -0.5f, 0.0f });
                ground.setScale({ 20.0f, 1.0f, 1.0f });
                ground.add<objects::Shape>().color = { 94, 128, 84, 255 };
                objects::Body& solid = ground.add<objects::Body>();
                solid.kind = objects::Body::Kind::STILL;
                solid.seenFrom = objects::SeenFrom::SIDE;
            }
            objects::GameObject& sun = world.add("Sun");
            sun.setPosition({ 0.0f, 6.0f, 8.0f }); // From where it's seen, so nothing is dark on that side
            sun.setAngles({ -25.0f, -20.0f, 0.0f });
            objects::Light& light = sun.add<objects::Light>();
            light.kind = objects::Light::Kind::SUN;
            light.intensity = 0.9f;
            light.castsShadows = false;
            CORE_ASSERT(world.getCount() == (hasFloor ? 3u : 2u));
        }
    }

    OpenScene::OpenScene(std::string recoveryFolder) : mRecoveryFolder(std::move(recoveryFolder))
    {
        CORE_ASSERT(!mRecoveryFolder.empty());
        CORE_ASSERT(!isOpen());
    }

    std::vector<std::string> OpenScene::findScenes(const std::string& projectFolder)
    {
        CORE_ASSERT(!projectFolder.empty());
        std::vector<std::string> scenes = findFiles(projectFolder + "/" + ASSETS, ENDING);
        for (std::string& scene : scenes)
        {
            scene.insert(0, "/").insert(0, ASSETS);
        }
        CORE_ASSERT(std::is_sorted(scenes.begin(), scenes.end()));
        return scenes;
    }

    std::string OpenScene::findPath(const std::string& name)
    {
        std::string path = name;
        std::replace(path.begin(), path.end(), '\\', '/');
        const std::string_view ending = path.ends_with(PREFAB) ? PREFAB : std::string_view(ENDING);
        path = path.ends_with(ending) ? path.substr(0, path.size() - ending.size()) : path;
        path = path.starts_with(std::string(ASSETS) + "/") ? path : std::string(ASSETS) + "/" + path;
        const std::filesystem::path parts(path);
        const bool isFine = std::all_of(parts.begin(), parts.end(), [](const std::filesystem::path& part) { return Layouts::isNameFine(part.string()); });
        CORE_ASSERT(path.starts_with(ASSETS));
        return isFine ? path + std::string(ending) : std::string();
    }

    std::string OpenScene::getName() const
    {
        return std::filesystem::path(mPath).stem().string();
    }

    std::string OpenScene::findCopy() const
    {
        CORE_ASSERT(!mTarget.empty());
        return mRecoveryFolder + "/" + mTarget + ".json";
    }

    void OpenScene::setProject(const std::string& folder, const std::string& target)
    {
        CORE_ASSERT(!folder.empty());
        CORE_ASSERT(!target.empty());
        close();
        mFolder = folder;
        mTarget = target;
        mLastScene.clear();
    }

    void OpenScene::use(const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        mPath = path;
        mLastScene = isPrefab() ? mLastScene : path;
        mAway = {};
        mEdits.setPrefab(isPrefab() ? path : std::string());
        mEdits.setWorld(&mWorld);
        mEdits.forgetChanges();
        mEdits.dropGone();
        mWorld.setGlobal(isPrefab() ? nullptr : mpGlobal);
        mFileTime = getFileTime(findSource(path));
        mCopied = mWorld.getVersion();
        CORE_ASSERT(isOpen() && isSaved());
    }

    Outcome OpenScene::open(const std::string& path)
    {
        if (mFolder.empty())
        {
            return Outcome::failure("no project is open");
        }
        const core::Result<core::Data> read = engine::readData(findSource(path));
        if (!read.isOk())
        {
            const bool hasMarks = readWhole(findSource(path)).find("\n<<<<<<< ") != std::string::npos;
            return Outcome::failure(path + " couldn't be opened: " + (hasMarks ? "Git merged it line by line, which leaves marks in it. After \"engine git setup\", this has Git do it again: git checkout -m " + findSource(path) : read.getError()));
        }
        if (path.ends_with(PREFAB) && read.getValue().get("objects").getCount() == 0)
        {
            return Outcome::failure(path + " couldn't be opened, as there's nothing in it");
        }
        const Outcome loaded = mWorld.load(read.getValue());
        if (!loaded.isOk())
        {
            return Outcome::failure(path + " couldn't be opened, as " + loaded.getError());
        }
        dropCopy();
        mSettling.open(read.getValue());
        use(path);
        warn();
        CORE_ASSERT(isOpen());
        CORE_ASSERT(isSaved());
        return true;
    }

    void OpenScene::warn() const
    {
        constexpr std::size_t MOST = 5;
        const std::vector<std::string> lost = findLost(mWorld);
        CORE_ASSERT(isOpen());
        for (std::size_t i = 0; i < std::min(lost.size(), MOST); i++)
        {
            engine::logWarning("EDITOR: %s points at something that's gone", lost[i].c_str());
        }
        if (lost.size() > MOST)
        {
            engine::logWarning("EDITOR: \"scene check\" lists all %d of those", (int)lost.size());
        }
        const std::size_t count = mSettling.getConflicts().list.size();
        if (count > 0)
        {
            engine::logWarning("EDITOR: %s was changed in two ways in %d places. The Conflicts window is for settling them.", mPath.c_str(), (int)count);
        }
        CORE_ASSERT(count == 0 || !mPath.empty());
    }

    Outcome OpenScene::settle(const std::vector<std::size_t>& which, std::optional<objects::Side> side)
    {
        CORE_ASSERT(isOpen());
        CORE_ASSERT(mAway.isNothing());
        mEdits.hideFile();
        const std::vector<objects::Conflict> conflicts = mSettling.getConflicts().list;
        const core::Data before = mWorld.save();
        core::Data scene = before;
        std::vector<std::size_t> left = which;
        std::string problem;
        for (std::size_t pass = 0; pass < which.size() && !left.empty(); pass++) // As one can be in the way of another
        {
            std::vector<std::size_t> waiting;
            problem.clear();
            for (const std::size_t i : left)
            {
                const bool isThere = !side.has_value() || objects::findSide(scene, conflicts.at(i)) == side;
                core::Result<core::Data> settled = isThere ? core::Result<core::Data>(scene) : objects::settle(scene, conflicts.at(i), *side);
                if (!settled.isOk())
                {
                    problem = problem.empty() ? settled.getError() : problem;
                    waiting.push_back(i);
                    continue;
                }
                scene = settled.takeValue();
                mSettling.decide(i, side);
            }
            left = waiting;
        }
        if (scene.write(false) != before.write(false))
        {
            const Outcome replaced = mEdits.replace(which.size() == 1 ? "Settle " + conflicts.at(which.front()).name : "Settle conflicts", scene);
            CORE_ASSERT(replaced.isOk());
        }
        mCopied = -1; // So that the copy has what was decided
        return left.empty() ? Outcome(true) : Outcome::failure(problem);
    }

    Outcome OpenScene::make(const std::string& path, Start start)
    {
        if (mFolder.empty())
        {
            return Outcome::failure("no project is open");
        }
        if (path.ends_with(PREFAB))
        {
            return Outcome::failure("a prefab is made from an object that's in a scene; see \"prefab make\"");
        }
        if (path.empty() || getFileTime(findSource(path)) != 0)
        {
            return Outcome::failure(path.empty() ? "a file can't be called that" : "there's already a scene at " + path);
        }
        dropCopy();
        mWorld.clear();
        if (start != Start::EMPTY)
        {
            start == Start::USUAL ? fill(mWorld) : fillFlat(mWorld, start == Start::FLAT);
        }
        mSettling.clear();
        use(path);
        CORE_ASSERT(isOpen());
        CORE_ASSERT((start == Start::EMPTY) == (mWorld.getCount() == 0));
        return save();
    }

    Outcome OpenScene::save()
    {
        if (!isOpen())
        {
            return Outcome::failure("there's no scene open");
        }
        if (isPrefab() && !CORE_ASSERT(mWorld.getRoots().size() == 1))
        {
            return Outcome::failure("a prefab has to be one object with the rest inside it");
        }
        mEdits.hideFile();
        core::Data scene = mWorld.save();
        mSettling.write(scene);
        Outcome written = write(mPath, scene);
        if (!written.isOk())
        {
            return written;
        }
        mFileTime = getFileTime(findSource(mPath));
        if (mSettling.finish(scene))
        {
            engine::logInfo("EDITOR: all of %s is settled. This tells Git so: git add %s", mPath.c_str(), findSource(mPath).c_str());
        }
        mEdits.getHistory().setSaved();
        dropCopy();
        CORE_ASSERT(isSaved());
        CORE_ASSERT(mFileTime != 0);
        return true;
    }

    Outcome OpenScene::write(const std::string& path, const core::Data& data) const
    {
        const std::string text = data.write() + "\n";
        CORE_ASSERT(path.starts_with(ASSETS));
        if (!engine::writeText(findSource(path), text))
        {
            return Outcome::failure("couldn't write to " + findSource(path));
        }
        if (!engine::writeText(path, text)) // Counted from the games' folder, which the editor runs in
        {
            engine::logWarning("EDITOR: couldn't copy %s to the built games, so they'll have it after the next build", path.c_str());
        }
        CORE_ASSERT(getFileTime(findSource(path)) != 0);
        return true;
    }

    Outcome OpenScene::makePrefab(objects::Id id, const std::string& path)
    {
        objects::GameObject* pObject = mEdits.find(id);
        if (pObject == nullptr || !path.ends_with(PREFAB))
        {
            return Outcome::failure(pObject == nullptr ? "it's no longer there" : "a prefab can't be called that");
        }
        if (getFileTime(findSource(path)) != 0)
        {
            return Outcome::failure("there's already a prefab at " + path);
        }
        const Outcome written = write(path, mWorld.makePrefab(*pObject));
        CORE_ASSERT(!mIsLent);
        return written.isOk() ? mEdits.linkPrefab(id, path) : written;
    }

    Outcome OpenScene::applyPrefab(objects::Id id)
    {
        objects::GameObject* pInstance = mEdits.findInstance(id);
        if (pInstance == nullptr || pInstance->isPrefabMissing())
        {
            return Outcome::failure(pInstance == nullptr ? "it isn't from a prefab" : pInstance->getPrefab() + " couldn't be read");
        }
        Outcome written = write(pInstance->getPrefab(), mWorld.makePrefab(*pInstance));
        if (!written.isOk())
        {
            return written;
        }
        Edits::Ids ids;
        for (const objects::GameObject* pObject : objects::World::list(*pInstance))
        {
            ids.push_back(pObject->getId());
        }
        CORE_ASSERT(!ids.empty());
        CORE_ASSERT(!mIsLent);
        reloadPrefabs(ids);
        return true;
    }

    Outcome OpenScene::applyValue(objects::Id id, const std::string& address)
    {
        objects::GameObject* pObject = mEdits.find(id);
        const objects::GameObject* pInstance = mEdits.findInstance(id);
        if (pInstance == nullptr)
        {
            return Outcome::failure("it isn't from a prefab");
        }
        const core::Result<Address> read = readAddress(*pObject, address);
        const core::Result<Place> place = read.isOk() ? findPlace(*pObject, read.getValue()) : core::Result<Place>::failure(read.getError());
        if (!place.isOk() || findOriginalValue(*pObject, read.getValue()).isNothing())
        {
            return Outcome::failure(place.isOk() ? "its prefab has no " + address : place.getError());
        }
        const std::string path = pInstance->getPrefab();
        objects::World prefab;
        const Outcome loaded = prefab.loadFile(path);
        objects::Object* pOriginal = loaded.isOk() ? prefab.find(mWorld.findOriginalId(*place.getValue().pObject)) : nullptr;
        if (pOriginal == nullptr)
        {
            return Outcome::failure(path + " couldn't be read");
        }
        const objects::Property& property = place.getValue().property;
        core::Data values = core::Data::makeGroup();
        values.set(property.name, mWorld.convertValue(*pInstance, property.read()));
        setValues(*pOriginal, values);
        const Outcome written = write(path, prefab.save());
        CORE_ASSERT(prefab.getRoots().size() == 1);
        if (written.isOk())
        {
            reloadPrefabs({ id });
        }
        return written;
    }

    void OpenScene::reloadPrefabs(const Edits::Ids& except)
    {
        CORE_ASSERT(isOpen());
        CORE_ASSERT(mAway.isNothing());
        mWorld.reloadPrefabs(mEdits.getHistory().listData(except));
        mEdits.dropGone();
    }

    void OpenScene::noteChanged(const std::vector<std::string>& paths)
    {
        if (!isOpen() || !mAway.isNothing())
        {
            return;
        }
        const std::vector<std::string> used = mWorld.listPrefabs();
        CORE_ASSERT(!mPath.empty());
        for (const std::string& path : paths)
        {
            mWorld.retryModel(path);
            mWorld.retrySheet(path);
            mWorld.retryTiles(path);
        }
        if (std::any_of(paths.begin(), paths.end(), [&used](const std::string& path) { return std::find(used.begin(), used.end(), path) != used.end(); }))
        {
            reloadPrefabs({});
        }
    }

    void OpenScene::noteMoved(const std::string& from, const std::string& to)
    {
        if (!isOpen())
        {
            return;
        }
        CORE_ASSERT(mAway.isNothing());
        for (core::Data* pData : mEdits.getHistory().listData())
        {
            *pData = renameFile(*pData, from, to);
        }
        const core::Data now = mWorld.save();
        const core::Data renamed = renameFile(now, from, to);
        if (renamed.write(false) != now.write(false))
        {
            const Outcome loaded = mWorld.load(renamed);
            CORE_ASSERT(loaded.isOk());
            mEdits.dropGone();
        }
        mPath = renamePath(mPath, from, to);
        mLastScene = renamePath(mLastScene, from, to);
        mSettling.rename(from, to);
        mEdits.setPrefab(isPrefab() ? mPath : std::string());
        mFileTime = getFileTime(findSource(mPath));
        CORE_ASSERT(isOpen());
    }

    void OpenScene::close()
    {
        lend(false);
        if (!mTarget.empty() && isOpen())
        {
            dropCopy();
        }
        mWorld.clear();
        mEdits.setWorld(nullptr);
        mEdits.forgetChanges();
        mSettling.clear();
        mPath.clear();
        mAway = {};
        CORE_ASSERT(!isOpen() && isSaved());
    }

    void OpenScene::unload()
    {
        close();
        mWorld.unload();
        CORE_ASSERT(mWorld.getCount() == 0);
    }

    void OpenScene::lend(bool isLent)
    {
        if (isLent)
        {
            mEdits.hideFile();
        }
        if (isOpen() && (isLent || mIsLent))
        {
            objects::setOpenScene(mPath, isLent ? mWorld.save() : core::Data());
        }
        mIsLent = isOpen() && isLent;
    }

    void OpenScene::putAway()
    {
        if (!isOpen())
        {
            return;
        }
        CORE_ASSERT(mAway.isNothing());
        mEdits.hideFile();
        mAway = mWorld.save();
        mWorld.unload();
        CORE_ASSERT(mWorld.getCount() == 0);
    }

    void OpenScene::bringBack()
    {
        if (mAway.isNothing())
        {
            return;
        }
        const Outcome loaded = mWorld.load(std::exchange(mAway, core::Data()));
        CORE_ASSERT(loaded.isOk());
        mEdits.dropGone();
        CORE_ASSERT(isOpen());
    }

    void OpenScene::keepCopy()
    {
        mSinceCopy = 0.0f;
        if (!isOpen() || isSaved() || !mAway.isNothing() || mCopied == mWorld.getVersion())
        {
            return;
        }
        core::Data copy = core::Data::makeGroup();
        copy.set("path", mPath);
        core::Data scene = mWorld.save();
        mSettling.write(scene);
        copy.set("scene", std::move(scene));
        if (!engine::writeText(findCopy(), copy.write(false)))
        {
            engine::logWarning("EDITOR: couldn't write to %s, so unsaved changes aren't safe", mRecoveryFolder.c_str());
        }
        mCopied = mWorld.getVersion();
        CORE_ASSERT(copy.get("scene").isGroup());
        CORE_ASSERT(copy.getCount() == 2);
    }

    void OpenScene::dropCopy() const
    {
        std::error_code error; // It's usually not there
        std::filesystem::remove(findCopy(), error);
    }

    bool OpenScene::recover()
    {
        const core::Result<core::Data> read = engine::readData(findCopy());
        if (!read.isOk())
        {
            return false;
        }
        const std::string path = read.getValue().get("path").getText();
        if (path.empty() || !mWorld.load(read.getValue().get("scene")).isOk())
        {
            return false;
        }
        mSettling.open(read.getValue().get("scene"));
        use(path);
        mEdits.getHistory().setUnsaved();
        engine::logWarning("EDITOR: %s has changes that weren't saved when the editor last closed", path.c_str());
        CORE_ASSERT(!isSaved());
        CORE_ASSERT(isOpen());
        return true;
    }

    void OpenScene::update(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        if (!isOpen())
        {
            return;
        }
        mSinceCopy += dt;
        mSinceLook += dt;
        if (mSinceCopy > COPY_SECONDS)
        {
            keepCopy();
        }
        if (mSinceLook > LOOK_SECONDS)
        {
            mSinceLook = 0.0f;
            lookAgain();
        }
        CORE_ASSERT(mSinceCopy <= COPY_SECONDS);
    }

    void OpenScene::lookAgain()
    {
        const std::int64_t time = getFileTime(findSource(mPath));
        if (time == mFileTime || time == 0)
        {
            return;
        }
        mFileTime = time;
        if (!isSaved())
        {
            engine::logWarning("EDITOR: something else changed %s. Saving will replace that with what's here.", mPath.c_str());
            return;
        }
        const Outcome opened = open(mPath);
        if (opened.isOk())
        {
            engine::logInfo("EDITOR: something else changed %s, so it was opened again", mPath.c_str());
        }
        else
        {
            engine::logWarning("EDITOR: %s", opened.getError().c_str());
        }
        CORE_ASSERT(isOpen());
    }
}
