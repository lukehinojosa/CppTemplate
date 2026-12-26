#include "editor/Stage.h"

#include <algorithm>
#include <filesystem>
#include <utility>

#include <core/Assert.h>
#include <engine/Storage.h>
#include <engine/Tools.h>
#include <objects/Character.h>
#include <objects/Model.h>
#include <objects/MoveNames.h>
#include <objects/Sprite.h>
#include <objects/StandIn.h>
#include <objects/Walker.h>
#include <objects/World.h>

#include "StageGame.h"
#include "editor/FileFacts.h"
#include "editor/Importer.h"
#include "editor/Player.h"
#include "editor/ProjectFiles.h"

namespace editor
{
    using engine::FeelChoices;
    using Outcome = core::Result<bool>;

    namespace
    {
        constexpr const char* SCENE = "assets/.stage.scene"; // Which is never written

        // To tell whether it would look different there
        std::string describeShown(engine::FileChoices choices)
        {
            choices.feel = {};
            const std::string text = choices.write().write();
            CORE_ASSERT(!text.empty());
            return text;
        }

        // Whatever shows the file there, of which it's one or neither
        struct Shown
        {
            objects::Model* pModel = nullptr;
            objects::Sprite* pSprite = nullptr;
        };

        Shown findShown(const objects::World& world, const std::string& path)
        {
            Shown shown;
            for (const objects::GameObject* pObject : world.list())
            {
                objects::Model* pModel = pObject->get<objects::Model>();
                objects::Sprite* pSprite = pObject->get<objects::Sprite>();
                shown.pModel = pModel != nullptr && pModel->file == path ? pModel : shown.pModel;
                shown.pSprite = pSprite != nullptr && pSprite->file == path ? pSprite : shown.pSprite;
            }
            CORE_ASSERT(!path.empty());
            return shown;
        }
    }

    Stage::Stage(Player& player, Importer& importer, const ProjectFiles& files) : mPlayer(player), mImporter(importer), mFiles(files)
    {
        CORE_ASSERT(!mIsOpen);
    }

    void Stage::setUp(const std::string& folder, ConfigFinder findConfig)
    {
        CORE_ASSERT(!folder.empty());
        CORE_ASSERT(findConfig != nullptr);
        mFolder = folder;
        mFindConfig = std::move(findConfig);
    }

    const std::vector<StageView>& Stage::getViews()
    {
        if (mViewsVersion != mFiles.getVersion() || mViewsFolder != mFiles.getFolder())
        {
            mViewsVersion = mFiles.getVersion();
            mViewsFolder = mFiles.getFolder();
            mViews = listStages(mFolder, mViewsFolder);
        }
        CORE_ASSERT(!mViews.empty());
        return mViews;
    }

    Outcome Stage::open(const std::string& view, const std::string& path)
    {
        if (!path.empty() && mFiles.find(path) == nullptr)
        {
            return Outcome::failure("there's no file at " + path);
        }
        const std::string wanted = view.empty() ? guessStage(findChoices(path), path) : view;
        const StageView* pView = findStage(getViews(), wanted);
        if (pView == nullptr)
        {
            return Outcome::failure("there's no stage called " + wanted + "; \"stage list\" lists them");
        }
        CORE_ASSERT(!pView->file.empty());
        const Outcome started = start(StageView(*pView), path);
        mAsked = started.isOk() ? view : mAsked;
        mIsGuessing = started.isOk() ? FileFacts::findSort(mPath) != FileFacts::Sort::OTHER && !mPath.empty() && !mImporter.hasChoices(mPath) && !mImporter.isKnown(mPath) : mIsGuessing;
        return started;
    }

    engine::FileChoices Stage::findChoices(const std::string& path)
    {
        const bool isImported = !path.empty() && FileFacts::findSort(path) != FileFacts::Sort::OTHER;
        CORE_ASSERT(path.empty() || mFiles.find(path) != nullptr);
        return isImported && !mImporter.hasChoices(path) ? mImporter.guess(path) : isImported ? mImporter.getChoices(path) : engine::FileChoices();
    }

    Outcome Stage::openAgain()
    {
        CORE_ASSERT(!mView.file.empty());
        return start(StageView(mView), std::string(mPath));
    }

    Outcome Stage::start(const StageView& view, const std::string& path)
    {
        CORE_ASSERT(mFindConfig != nullptr);
        if (mPlayer.isPlaying() && !mPlayer.isOther())
        {
            return Outcome::failure("the game is still playing");
        }
        const core::Result<core::Data> read = engine::readData(view.file);
        const core::Result<core::Data> made = read.isOk() ? setStage(read.getValue(), path, findChoices(path)) : read;
        if (!made.isOk())
        {
            return Outcome::failure(made.getError());
        }
        mPlayer.stop();
        mWasInVr = mIsOpen ? mWasInVr : mPlayer.isVrOn();
        objects::setOpenScene(SCENE, made.getValue());
        mPlayer.setVr(view.isInHeadset);
        const engine::GameConfig config = mFindConfig();
        mPlayer.startOther([config]() -> std::unique_ptr<engine::Game> { return std::make_unique<StageGame>(config, SCENE); });
        mView = view;
        mPath = path;
        mFileTime = findTime(path);
        mShown = path.empty() ? std::string() : describeShown(findChoices(path));
        mIsOpen = true;
        mIsAgain = false;
        CORE_ASSERT(mPlayer.isOther());
        return true;
    }

    void Stage::close()
    {
        CORE_ASSERT(!mPlayer.isPlaying());
        if (!mIsOpen)
        {
            return;
        }
        objects::setOpenScene(SCENE, {});
        mPlayer.setVr(mWasInVr);
        mIsOpen = false;
        mIsAgain = false;
        mIsGuessing = false;
        mNote.clear();
        mNoteLeft = 0.0f;
    }

    void Stage::noteChanged(const std::vector<std::string>& paths)
    {
        constexpr float NOTE_SECONDS = 5.0f;
        if (!mIsOpen || mPath.empty())
        {
            return;
        }
        CORE_ASSERT(!mView.file.empty());
        const auto isIt = [this](const std::string& path) { return path == mPath; };
        const bool isAny = std::any_of(paths.begin(), paths.end(), isIt);
        const std::filesystem::file_time_type time = isAny ? findTime(mPath) : mFileTime;
        if (time != mFileTime) // Rather than only what was chosen about it
        {
            mFileTime = time;
            mNote = "You saved " + std::filesystem::path(mPath).filename().string() + ". It changed here while playing.";
            mNoteLeft = NOTE_SECONDS;
        }
        mIsAgain = mIsAgain || (isAny && describeShown(findChoices(mPath)) != mShown);
    }

    std::filesystem::file_time_type Stage::findTime(const std::string& path) const
    {
        std::error_code error;
        const std::filesystem::file_time_type time = path.empty() ? std::filesystem::file_time_type() : std::filesystem::last_write_time(mFiles.getFolder() + "/" + path, error);
        CORE_ASSERT(!mFiles.getFolder().empty());
        return error ? std::filesystem::file_time_type() : time;
    }

    void Stage::update(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        mNoteLeft = std::max(mNoteLeft - dt, 0.0f);
        if (mNoteLeft <= 0.0f)
        {
            mNote.clear();
        }
        const bool isFound = mIsGuessing && mIsOpen && mImporter.isKnown(mPath);
        const bool isOther = isFound && describeShown(findChoices(mPath)) != mShown;
        mIsGuessing = mIsGuessing && !isFound;
        if ((std::exchange(mIsAgain, false) || isOther) && mIsOpen && mPlayer.isPlaying())
        {
            const Outcome opened = isOther ? open(std::string(mAsked), std::string(mPath)) : openAgain();
            if (!opened.isOk())
            {
                engine::logWarning("EDITOR: %s", opened.getError().c_str());
            }
        }
        CORE_ASSERT(!mIsAgain);
    }

    objects::Walker* Stage::findPlayed() const
    {
        const objects::World* pWorld = mIsOpen ? mPlayer.getWorld() : nullptr;
        CORE_ASSERT(!mIsOpen || !mView.file.empty());
        return pWorld != nullptr && !mPath.empty() ? editor::findPlayed(*pWorld, mPath) : nullptr;
    }

    bool Stage::isShownSmaller() const
    {
        const objects::World* pWorld = mIsOpen && !mPath.empty() ? mPlayer.getWorld() : nullptr;
        const Shown shown = pWorld != nullptr ? findShown(*pWorld, mPath) : Shown();
        CORE_ASSERT(shown.pModel == nullptr || shown.pSprite == nullptr);
        const objects::GameObject* pObject = shown.pModel != nullptr ? &shown.pModel->getObject() : shown.pSprite != nullptr ? &shown.pSprite->getObject() : nullptr;
        const objects::GameObject* pHand = pObject != nullptr ? pObject->getParent() : nullptr;
        CORE_ASSERT(pHand == nullptr || pHand != pObject);
        return pHand != nullptr && pHand->get<objects::InHand>() != nullptr && pObject->getScale().x < 1.0f;
    }

    std::vector<Stage::Move> Stage::listMoves() const
    {
        const objects::World* pWorld = mIsOpen && !mPath.empty() ? mPlayer.getWorld() : nullptr;
        const objects::Walker* pWalker = findPlayed();
        const Shown shown = pWorld != nullptr ? findShown(*pWorld, mPath) : Shown();
        const std::vector<std::string> names = pWalker != nullptr ? pWalker->listMoves() : shown.pModel != nullptr ? shown.pModel->listMoves() : shown.pSprite != nullptr ? shown.pSprite->listMoves() : std::vector<std::string>();
        const std::string playing = shown.pModel != nullptr ? shown.pModel->getPlaying() : shown.pSprite != nullptr ? shown.pSprite->getPlaying() : std::string();
        const std::string doing = pWalker != nullptr ? pWalker->getDoing() : playing;
        const bool canFall = pWalker != nullptr && pWalker->getObject().get<objects::Character>()->seenFrom != objects::SeenFrom::ABOVE;
        std::vector<Move> moves;
        for (const std::string_view usual : pWalker != nullptr ? objects::getUsualMoves() : std::span<const std::string_view>())
        {
            if (canFall || (usual != "jump" && usual != "fall"))
            {
                const objects::MoveChoice choice = objects::chooseMove(names, usual);
                moves.push_back({ .name = std::string(usual), .plays = choice.name, .how = objects::describeMove(names, usual), .isOwn = choice.isOwn, .isOnNow = doing == usual });
            }
        }
        for (const std::string& name : names)
        {
            if (pWalker == nullptr || !objects::isUsualMove(name))
            {
                moves.push_back({ .name = name, .plays = name, .how = "Yours", .isOwn = true, .isOnNow = doing == name });
            }
        }
        CORE_ASSERT(moves.size() <= names.size() + objects::getUsualMoves().size());
        return moves;
    }

    Outcome Stage::tryMove(const std::string& name) const
    {
        const std::vector<Move> moves = listMoves();
        const auto it = std::find_if(moves.begin(), moves.end(), [&name](const Move& move) { return move.name == name || (!move.plays.empty() && move.plays == name); });
        if (it == moves.end())
        {
            return Outcome::failure("it has no move called " + name + "; \"stage show\" lists them");
        }
        CORE_ASSERT(mIsOpen);
        if (objects::Walker* pWalker = findPlayed())
        {
            it->name == "jump" ? pWalker->jump() : it->plays.empty() ? void() : pWalker->perform(it->plays);
            return true;
        }
        const Shown shown = findShown(*mPlayer.getWorld(), mPath);
        shown.pModel != nullptr ? shown.pModel->play(it->plays) : void();
        shown.pSprite != nullptr ? shown.pSprite->play(it->plays) : void();
        return true;
    }

    FeelChoices Stage::getFeel()
    {
        const objects::Walker* pWalker = findPlayed();
        const objects::Character* pCharacter = pWalker != nullptr ? pWalker->getObject().get<objects::Character>() : nullptr;
        const FeelChoices chosen = mPath.empty() ? FeelChoices() : mImporter.getChoices(mPath).feel;
        const objects::Character usual;
        FeelChoices feel;
        feel.walkSpeed = pWalker != nullptr ? pWalker->walkSpeed : chosen.walkSpeed.value_or(objects::Walker().walkSpeed);
        feel.jumpHeight = pCharacter != nullptr ? pCharacter->jumpHeight : chosen.jumpHeight.value_or(usual.jumpHeight);
        feel.gravity = pCharacter != nullptr ? pCharacter->gravity : chosen.gravity.value_or(usual.gravity);
        CORE_ASSERT(feel.walkSpeed.has_value() && feel.jumpHeight.has_value() && feel.gravity.has_value());
        return feel;
    }

    void Stage::showFeel(const FeelChoices& feel) const
    {
        objects::Walker* pWalker = findPlayed();
        objects::Character* pCharacter = pWalker != nullptr ? pWalker->getObject().get<objects::Character>() : nullptr;
        if (pWalker == nullptr || !CORE_ASSERT(pCharacter != nullptr))
        {
            return;
        }
        pWalker->walkSpeed = feel.walkSpeed.value_or(pWalker->walkSpeed);
        pWalker->runSpeed = pWalker->walkSpeed * 2.0f;
        pCharacter->jumpHeight = feel.jumpHeight.value_or(pCharacter->jumpHeight);
        pCharacter->gravity = feel.gravity.value_or(pCharacter->gravity);
        pCharacter->onChanged();
        CORE_ASSERT(pCharacter->gravity > 0.0f);
    }

    Outcome Stage::setFeel(const FeelChoices& feel, bool isDragged)
    {
        if (!mIsOpen || mPath.empty())
        {
            return Outcome::failure("there's nobody on a stage to change");
        }
        showFeel(feel);
        if (isDragged || mPath.ends_with(".prefab")) // Which has its own
        {
            return true;
        }
        engine::FileChoices choices = mImporter.getChoices(mPath);
        choices.feel.walkSpeed = feel.walkSpeed.has_value() ? feel.walkSpeed : choices.feel.walkSpeed;
        choices.feel.jumpHeight = feel.jumpHeight.has_value() ? feel.jumpHeight : choices.feel.jumpHeight;
        choices.feel.gravity = feel.gravity.has_value() ? feel.gravity : choices.feel.gravity;
        CORE_ASSERT(feel.isUsual() || !choices.feel.isUsual());
        return mImporter.choose(mPath, choices);
    }
}
