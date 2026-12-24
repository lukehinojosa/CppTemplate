#include "editor/OpenScene.h"

#include <algorithm>
#include <filesystem>
#include <utility>

#include <core/Assert.h>
#include <engine/Storage.h>
#include <engine/Tools.h>
#include <objects/Light.h>
#include <objects/Shape.h>

#include "Files.h"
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
        path = path.ends_with(ENDING) ? path.substr(0, path.size() - std::string_view(ENDING).size()) : path;
        path = path.starts_with(std::string(ASSETS) + "/") ? path : std::string(ASSETS) + "/" + path;
        const std::filesystem::path parts(path);
        const bool isFine = std::all_of(parts.begin(), parts.end(), [](const std::filesystem::path& part) { return Layouts::isNameFine(part.string()); });
        CORE_ASSERT(path.starts_with(ASSETS));
        return isFine ? path + ENDING : std::string();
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
    }

    void OpenScene::use(const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        mPath = path;
        mAway = {};
        mEdits.setWorld(&mWorld);
        mEdits.getHistory().clear();
        mEdits.choose(mEdits.getChosen()); // Those that are still there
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
            return Outcome::failure(path + " couldn't be opened: " + read.getError());
        }
        const Outcome loaded = mWorld.load(read.getValue());
        if (!loaded.isOk())
        {
            return Outcome::failure(path + " couldn't be opened, as " + loaded.getError());
        }
        dropCopy();
        use(path);
        CORE_ASSERT(isOpen());
        CORE_ASSERT(isSaved());
        return true;
    }

    Outcome OpenScene::make(const std::string& path)
    {
        if (mFolder.empty())
        {
            return Outcome::failure("no project is open");
        }
        if (path.empty() || getFileTime(findSource(path)) != 0)
        {
            return Outcome::failure(path.empty() ? "a file can't be called that" : "there's already a scene at " + path);
        }
        dropCopy();
        mWorld.clear();
        fill(mWorld);
        use(path);
        CORE_ASSERT(isOpen());
        CORE_ASSERT(mWorld.getCount() > 0);
        return save();
    }

    Outcome OpenScene::save()
    {
        if (!isOpen())
        {
            return Outcome::failure("there's no scene open");
        }
        const std::string text = mWorld.save().write() + "\n";
        if (!engine::writeText(findSource(mPath), text))
        {
            return Outcome::failure("couldn't write to " + findSource(mPath));
        }
        if (!engine::writeText(mPath, text)) // Counted from the games' folder, which the editor runs in
        {
            engine::logWarning("EDITOR: couldn't copy %s to the built games, so they'll have it after the next build", mPath.c_str());
        }
        mFileTime = getFileTime(findSource(mPath));
        mEdits.getHistory().setSaved();
        dropCopy();
        CORE_ASSERT(isSaved());
        CORE_ASSERT(mFileTime != 0);
        return true;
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
        mEdits.getHistory().clear();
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
        mEdits.choose(mEdits.getChosen());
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
        copy.set("scene", mWorld.save());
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
