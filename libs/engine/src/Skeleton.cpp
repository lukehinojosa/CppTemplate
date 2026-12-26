#include "engine/Skeleton.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <utility>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr float NO_SIZE = 1e-6f;

        // Something shrunk to nothing can't be undone, so that part is left as it is
        float undoScale(float scale)
        {
            CORE_ASSERT(std::isfinite(scale));
            return std::fabs(scale) < NO_SIZE ? 1.0f : 1.0f / scale;
        }

        Vector3 undoScale(Vector3 scale)
        {
            return { undoScale(scale.x), undoScale(scale.y), undoScale(scale.z) };
        }

        BonePlace countFrom(const BonePlace& parent, const BonePlace& inModel)
        {
            const Quaternion back = inverse(parent.turn);
            const Vector3 undo = undoScale(parent.scale);
            return { multiply(rotate(inModel.position - parent.position, back), undo), normalize(back * inModel.turn),
                     multiply(inModel.scale, undo) };
        }

        BonePlace hangOn(const BonePlace& parent, const BonePlace& place)
        {
            return { parent.position + rotate(multiply(place.position, parent.scale), parent.turn), normalize(parent.turn * place.turn),
                     multiply(place.scale, parent.scale) };
        }

        Matrix makeUndo(const BonePlace& place)
        {
            return makeTranslation(-place.position) * makeRotation(inverse(place.turn)) * makeScale(undoScale(place.scale));
        }
    }

    BonePlace mix(const BonePlace& from, const BonePlace& to, float amount)
    {
        CORE_ASSERT(amount >= 0.0f && amount <= 1.0f);
        return { lerp(from.position, to.position, amount), slerp(from.turn, to.turn, amount), lerp(from.scale, to.scale, amount) };
    }

    Matrix toMatrix(const BonePlace& place)
    {
        return makeScale(place.scale) * makeRotation(place.turn) * makeTranslation(place.position);
    }

    Skeleton::Skeleton()
    {
        static std::atomic<int> lastId = 0; // Models can be read on any thread
        lastId++;
        mId = lastId;
    }

    int Skeleton::addBone(const std::string& name, int parent, const BonePlace& inModel)
    {
        CORE_ASSERT(mAnimations.empty());
        if (parent < -1 || parent >= getBoneCount())
        {
            return -1;
        }
        Bone bone{ name, parent, inModel, inModel, makeUndo(inModel) };
        if (parent >= 0)
        {
            bone.rest = countFrom(mBones[(std::size_t)parent].restInModel, inModel);
        }
        mBones.push_back(bone);
        return getBoneCount() - 1;
    }

    int Skeleton::addAnimation(const std::string& name, float framesPerSecond, std::span<const BonePlace> inModel)
    {
        const std::size_t bones = mBones.size();
        if (bones == 0 || inModel.empty() || inModel.size() % bones != 0 || !CORE_ASSERT(framesPerSecond > 0.0f))
        {
            return -1;
        }
        Animation animation{ .name = name, .framesPerSecond = framesPerSecond, .frames = inModel.size() / bones, .places = {}, .events = {}, .firstName = name };
        animation.places.reserve(inModel.size());
        for (std::size_t i = 0; i < inModel.size(); i++)
        {
            // Kept from bone to bone, so limbs stay the same length between two frames or two animations
            const std::size_t bone = i % bones;
            const int parent = mBones[bone].parent;
            animation.places.push_back(parent < 0 ? inModel[i] : countFrom(inModel[i - bone + (std::size_t)parent], inModel[i]));
        }
        CORE_ASSERT(animation.places.size() == animation.frames * bones);
        mAnimations.push_back(std::move(animation));
        return getAnimationCount() - 1;
    }

    void Skeleton::addEvent(int animation, float seconds, const std::string& name)
    {
        if (CORE_ASSERT(animation >= 0 && animation < getAnimationCount()) && CORE_ASSERT(seconds >= 0.0f && !name.empty()))
        {
            mAnimations[(std::size_t)animation].events.push_back({ seconds, name });
        }
    }

    void Skeleton::setEvents(int animation, std::vector<AnimationEvent> events)
    {
        CORE_ASSERT(std::none_of(events.begin(), events.end(), [](const AnimationEvent& event) { return event.name.empty() || event.seconds < 0.0f; }));
        if (CORE_ASSERT(animation >= 0 && animation < getAnimationCount()))
        {
            mAnimations[(std::size_t)animation].events = std::move(events);
        }
    }

    void Skeleton::rename(int animation, const std::string& name)
    {
        if (CORE_ASSERT(animation >= 0 && animation < getAnimationCount()) && CORE_ASSERT(!name.empty()))
        {
            mAnimations[(std::size_t)animation].name = name;
        }
    }

    void Skeleton::speedUp(int animation, float times)
    {
        if (!CORE_ASSERT(animation >= 0 && animation < getAnimationCount()) || !CORE_ASSERT(times > 0.0f))
        {
            return;
        }
        Animation& chosen = mAnimations[(std::size_t)animation];
        chosen.framesPerSecond *= times;
        for (AnimationEvent& event : chosen.events)
        {
            event.seconds /= times;
        }
    }

    const std::string& Skeleton::getAnimationName(int animation) const
    {
        static const std::string NONE;
        if (!CORE_ASSERT(animation >= 0 && animation < getAnimationCount()))
        {
            return NONE;
        }
        return mAnimations[(std::size_t)animation].name;
    }

    float Skeleton::getSeconds(int animation) const
    {
        if (!CORE_ASSERT(animation >= 0 && animation < getAnimationCount()))
        {
            return 0.0f;
        }
        const Animation& chosen = mAnimations[(std::size_t)animation];
        CORE_ASSERT(chosen.frames > 0);
        return (float)(chosen.frames - 1) / chosen.framesPerSecond;
    }

    int Skeleton::findBone(std::string_view name) const
    {
        const auto it = std::find_if(mBones.begin(), mBones.end(), [name](const Bone& bone) { return bone.name == name; });
        return it == mBones.end() ? -1 : (int)(it - mBones.begin());
    }

    int Skeleton::findAnimation(std::string_view name) const
    {
        const auto it =
            std::find_if(mAnimations.begin(), mAnimations.end(), [name](const Animation& animation) { return animation.name == name; });
        return it == mAnimations.end() ? -1 : (int)(it - mAnimations.begin());
    }

    void Skeleton::getPose(int animation, float seconds, std::span<BonePlace> pose) const
    {
        if (!CORE_ASSERT(animation >= 0 && animation < getAnimationCount()) || !CORE_ASSERT(isPose(pose.size())))
        {
            return;
        }
        const Animation& chosen = mAnimations[(std::size_t)animation];
        const float last = (float)(chosen.frames - 1);
        const float place = std::clamp(seconds * chosen.framesPerSecond, 0.0f, last);
        const std::size_t first = (std::size_t)place;
        const std::size_t second = std::min(first + 1, chosen.frames - 1);
        const float amount = place - (float)first;
        for (std::size_t i = 0; i < pose.size(); i++)
        {
            pose[i] = mix(chosen.places[first * pose.size() + i], chosen.places[second * pose.size() + i], amount);
        }
    }

    void Skeleton::getRestPose(std::span<BonePlace> pose) const
    {
        if (!CORE_ASSERT(isPose(pose.size())))
        {
            return;
        }
        std::transform(mBones.begin(), mBones.end(), pose.begin(), [](const Bone& bone) { return bone.rest; });
    }

    void Skeleton::placeInModel(std::span<BonePlace> pose) const
    {
        if (!CORE_ASSERT(isPose(pose.size())))
        {
            return;
        }
        // Every bone comes after the one it hangs on, so that one is already in place
        for (std::size_t i = 0; i < pose.size(); i++)
        {
            if (mBones[i].parent >= 0)
            {
                pose[i] = hangOn(pose[(std::size_t)mBones[i].parent], pose[i]);
            }
        }
    }

    void Skeleton::countFromParents(std::span<const BonePlace> inModel, std::span<BonePlace> pose) const
    {
        if (!CORE_ASSERT(isPose(inModel.size())) || !CORE_ASSERT(isPose(pose.size())))
        {
            return;
        }
        for (std::size_t i = 0; i < pose.size(); i++)
        {
            const int parent = mBones[i].parent;
            pose[i] = parent < 0 ? inModel[i] : countFrom(inModel[(std::size_t)parent], inModel[i]);
        }
    }

    void Skeleton::getMoves(std::span<const BonePlace> inModel, std::span<Matrix> moves) const
    {
        if (!CORE_ASSERT(isPose(inModel.size())) || !CORE_ASSERT(isPose(moves.size())))
        {
            return;
        }
        for (std::size_t i = 0; i < inModel.size(); i++)
        {
            moves[i] = mBones[i].undoRest * toMatrix(inModel[i]);
        }
    }
}
