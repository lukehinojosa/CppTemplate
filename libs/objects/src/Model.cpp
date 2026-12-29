#include "objects/Model.h"

#include <algorithm>
#include <cmath>
#include <span>
#include <string_view>

#include <core/Assert.h>
#include <core/Snapshot.h>
#include <engine/FileChoices.h>
#include <engine/Lighting.h>
#include <engine/Model.h>
#include <engine/Tools.h>

#include "objects/Cue.h"
#include "objects/UsualEvents.h"
#include "objects/Walker.h"
#include "objects/World.h"

namespace objects
{
    void Model::visit(Properties& values)
    {
        const bool canMove = !move.empty() || !listMoves().empty();
        values("file", file, { .files = engine::MODEL_ENDINGS });
        values("tint", tint, { .help = "Multiplies its own colours" });
        values("castsShadow", castsShadow);
        values("move", move, { .help = "The animation it does while the game plays, or none to stay as it was made", .suggest = [this]() { return listMoves(); }, .isUsed = canMove });
        values("moveSpeed", moveSpeed, { .help = "2 is twice as fast, and 0 holds still", .least = 0.0, .most = 5.0, .isUsed = canMove });
    }

    void Model::connect(Events& events)
    {
        events.tells<Began>("When it goes on to another");
        events.tells<Finished>("At the end of an animation that doesn't go round");
        events.tells<Reached>("At a mark in an animation, such as a footstep");
        events.can<std::string>("play", [this](const std::string& name) { play(name); }, { .help = "One of its animations", .suggest = [this]() { return listMoves(); } });
    }

    void Model::onKeep(core::Snapshot& snapshot)
    {
        snapshot(mSoak, mAnimator, mAsked, mIsHeld, mIsDone, mIsGoing);
        CORE_ASSERT(std::isfinite(mAnimator.getTime()));
    }

    void Model::onSoak(float height)
    {
        CORE_ASSERT(std::isfinite(height));
        mSoak.reach(getObject().getPlace(), height);
    }

    std::vector<std::string> Model::listMoves() const
    {
        std::vector<std::string> names;
        const engine::Model* pModel = hasObject() ? getWorld().findModel(file) : nullptr;
        for (int i = 0; pModel != nullptr && i < pModel->getSkeleton().getAnimationCount(); i++)
        {
            names.push_back(pModel->getSkeleton().getAnimationName(i));
        }
        CORE_ASSERT(pModel != nullptr || names.empty());
        return names;
    }

    std::vector<std::string> Model::listMarks(const std::string& only) const
    {
        std::vector<std::string> names;
        const engine::Model* pModel = hasObject() ? getWorld().findModel(file) : nullptr;
        for (int i = 0; pModel != nullptr && i < pModel->getSkeleton().getAnimationCount(); i++)
        {
            const engine::Skeleton& skeleton = pModel->getSkeleton();
            const std::span<const engine::AnimationEvent> marks = skeleton.getEvents(i);
            const std::size_t count = only.empty() || skeleton.getAnimationName(i) == only ? marks.size() : 0;
            for (std::size_t j = 0; j < count; j++)
            {
                if (std::find(names.begin(), names.end(), marks[j].name) == names.end())
                {
                    names.push_back(marks[j].name);
                }
            }
        }
        CORE_ASSERT(pModel != nullptr || names.empty());
        return names;
    }

    void Model::play(const std::string& name, bool isHeld)
    {
        CORE_ASSERT(mShown.empty()); // Then it holds still
        mAsked = name;
        mIsHeld = isHeld;
        mIsDone = false;
    }

    void Model::showMove(const std::string& name, float seconds)
    {
        CORE_ASSERT(std::isfinite(seconds));
        mPosed = mShown == name && mShownSeconds == seconds ? mPosed : 0;
        mShown = name;
        mShownSeconds = seconds;
        mIsGoing = false;
    }

    void Model::animate(const engine::Skeleton& skeleton, float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        if (mAnimator.getSkeleton() != &skeleton)
        {
            mAnimator = engine::Animator(skeleton);
        }
        const std::string wanted = mAsked.empty() ? move : mAsked;
        const std::string before = mIsDone ? std::string() : mAnimator.getPlaying();
        const int number = skeleton.findAnimation(wanted);
        const bool goesRound = number >= 0 && skeleton.goesRound(number);
        mIsGoing = true;
        if (!wanted.empty() && (!mIsDone || wanted != mAnimator.getPlaying()))
        {
            mIsDone = false;
            mAnimator.play(wanted, goesRound ? engine::Playback::LOOP : engine::Playback::ONCE, mAnimator.getPlaying().empty() ? 0.0f : engine::Animator::USUAL_FADE);
        }
        mAnimator.setSpeed(moveSpeed);
        mAnimator.update((double)dt);
        const std::string playing = mAnimator.getPlaying();
        const std::vector<std::string> marks(mAnimator.getEvents().begin(), mAnimator.getEvents().end()); // As hearing of one can start another
        const bool isAtEnd = !mIsDone && !playing.empty() && mAnimator.isFinished();
        if (isAtEnd)
        {
            mIsDone = true;
            mAsked = move.empty() || mIsHeld ? mAsked : std::string();
        }
        if (playing != before && !playing.empty() && !isAtEnd && !mIsDone && findDoer(getObject()).get<Walker>() == nullptr)
        {
            tell(Began{ .move = playing });
        }
        for (const std::string& mark : marks)
        {
            tell(Reached{ .mark = mark, .move = playing });
        }
        if (isAtEnd)
        {
            tell(Finished{ .move = playing });
        }
        CORE_ASSERT(skeleton.getBoneCount() > 0 || playing.empty());
    }

    const engine::Animator* Model::pose(const engine::Skeleton& skeleton)
    {
        const std::string& wanted = mShown.empty() ? move : mShown;
        if (skeleton.getBoneCount() == 0 || (!mIsGoing && skeleton.findAnimation(wanted) < 0))
        {
            return nullptr;
        }
        if (!mIsGoing && (mPosed != skeleton.getId() || mAnimator.getSkeleton() != &skeleton || mAnimator.getPlaying() != wanted))
        {
            mAnimator = engine::Animator(skeleton);
            mAnimator.play(wanted, engine::Playback::ONCE, 0.0f);
            mAnimator.setTime(mShownSeconds);
            mPosed = skeleton.getId();
        }
        CORE_ASSERT(mAnimator.getSkeleton() != nullptr);
        const bool isFit = mAnimator.getMoves().size() == (std::size_t)skeleton.getBoneCount(); // Not when its file has only just changed
        return !mAnimator.getPlaying().empty() && isFit ? &mAnimator : nullptr;
    }

    void Model::onPrepare(engine::Loader& loader)
    {
        getWorld().prepareModel(file, loader);
    }

    void Model::onUpdate(float dt)
    {
        const engine::Model* pModel = engine::isWindowOpen() ? getWorld().getModel(file) : nullptr;
        CORE_ASSERT(pModel == nullptr || pModel->isLoaded());
        mSoak.dry(dt);
        if (pModel != nullptr && pModel->getSkeleton().getAnimationCount() > 0)
        {
            animate(pModel->getSkeleton(), dt);
        }
    }

    bool Model::findBox(engine::Box& box)
    {
        const engine::Model* pModel = engine::isWindowOpen() ? getWorld().getModel(file) : nullptr;
        if (pModel == nullptr)
        {
            return false;
        }
        const engine::Animator* pPose = pose(pModel->getSkeleton());
        box = pPose != nullptr ? pModel->getBox(*pPose) : pModel->getBox();
        CORE_ASSERT(box.lowest.x <= box.highest.x);
        return true;
    }

    bool Model::findRestingBox(engine::Box& box) const
    {
        const engine::Model* pModel = engine::isWindowOpen() ? getWorld().getModel(file) : nullptr;
        if (pModel != nullptr)
        {
            box = pModel->getBox();
        }
        CORE_ASSERT(pModel == nullptr || box.lowest.x <= box.highest.x);
        return pModel != nullptr;
    }

    engine::RayHit Model::castRay(const engine::Ray& ray)
    {
        const engine::Model* pModel = engine::isWindowOpen() ? getWorld().getModel(file) : nullptr;
        CORE_ASSERT(pModel == nullptr || pModel->isLoaded());
        return pModel != nullptr ? pModel->cast(ray, getObject().getPlace()) : engine::RayHit{};
    }

    void Model::onDraw(const Drawing& drawing)
    {
        engine::Box box;
        const bool isLeftOut = !castsShadow && drawing.lighting.isCasting() && !drawing.isOutline;
        if (isLeftOut || !findBox(box) || !drawing.canSee(box, getObject().getPlace()))
        {
            return;
        }
        const engine::Model* pModel = getWorld().getModel(file);
        CORE_ASSERT(pModel != nullptr);
        if (const engine::Animator* pPose = pose(pModel->getSkeleton()))
        {
            pModel->draw(*pPose, getObject().getPlace(), drawing.lighting.getAnimatedShader(), tint, mSoak.find(getObject().getPlace()));
            return;
        }
        pModel->draw(getObject().getPlace(), drawing.lighting.getShader(), tint, mSoak.find(getObject().getPlace()));
    }
}
