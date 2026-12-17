#include "engine/BoneMap.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"
#include "engine/Animator.h"
#include "engine/Tools.h"

namespace engine
{
    namespace
    {
        // Which way a bone points at rest: to the next one on the list if that hangs on it, or else on from the one before
        Vector3 findWay(const Skeleton& skeleton, int bone, int next)
        {
            const Vector3 place = skeleton.getRestInModel(bone).position;
            const int parent = skeleton.getParent(bone);
            CORE_ASSERT(bone >= 0);
            CORE_ASSERT(parent < bone);
            if (next >= 0 && skeleton.getParent(next) == bone)
            {
                return skeleton.getRestInModel(next).position - place;
            }
            return parent >= 0 ? place - skeleton.getRestInModel(parent).position : Vector3{};
        }
    }

    BoneMap::BoneMap(const Skeleton& from, const Skeleton& to, std::span<const Pair> pairs) : mpFrom(&from), mpTo(&to), mIsWhole(true)
    {
        CORE_ASSERT(!pairs.empty());
        for (const Pair& pair : pairs)
        {
            Link link;
            link.from = from.findBone(pair.from);
            link.to = to.findBone(pair.to);
            if (link.from < 0 || link.to < 0)
            {
                logWarning("BONES: there's no %s to go with %s", pair.from.c_str(), pair.to.c_str());
                mIsWhole = false;
                continue;
            }
            mLinks.push_back(link);
        }
        for (std::size_t i = 0; i < mLinks.size(); i++)
        {
            Link& link = mLinks[i];
            const bool hasNext = i + 1 < mLinks.size();
            const Vector3 wayFrom = findWay(from, link.from, hasNext ? mLinks[i + 1].from : -1);
            const Vector3 wayTo = findWay(to, link.to, hasNext ? mLinks[i + 1].to : -1);
            const bool areKnown = i > 0 && length(wayFrom) > 1e-6f && length(wayTo) > 1e-6f;
            const Quaternion align = areKnown ? fromTo(wayTo, wayFrom) : identity();
            link.restFrom = inverse(from.getRestInModel(link.from).turn);
            link.restTo = normalize(align * to.getRestInModel(link.to).turn);
        }
        CORE_ASSERT(mLinks.size() <= pairs.size());
    }

    void BoneMap::apply(std::span<const BonePlace> from, std::span<BonePlace> to, float strength) const
    {
        if (mLinks.empty() || !CORE_ASSERT(strength >= 0.0f && strength <= 1.0f) ||
            !CORE_ASSERT((int)from.size() == mpFrom->getBoneCount() && (int)to.size() == mpTo->getBoneCount()))
        {
            return;
        }
        const Link& base = mLinks.front();
        const Quaternion baseFrom = from[(std::size_t)base.from].turn * base.restFrom;
        const Quaternion baseTo = to[(std::size_t)base.to].turn * inverse(mpTo->getRestInModel(base.to).turn);
        const Quaternion change = normalize(baseTo * inverse(baseFrom));
        for (std::size_t i = 1; i < mLinks.size(); i++)
        {
            const Link& link = mLinks[i];
            const Quaternion turned = change * from[(std::size_t)link.from].turn * link.restFrom * link.restTo;
            const BonePlace now = to[(std::size_t)link.to];
            const Quaternion spin = normalize(slerp(now.turn, normalize(turned), strength) * inverse(now.turn));
            // What hangs on it goes along. Those come after it, with nothing else's in between mattering.
            for (std::size_t bone = (std::size_t)link.to; bone < to.size(); bone++)
            {
                int above = (int)bone;
                for (int up = 0; up < mpTo->getBoneCount() && above > link.to; up++)
                {
                    above = mpTo->getParent(above);
                }
                if (above == link.to)
                {
                    to[bone].position = now.position + rotate(to[bone].position - now.position, spin);
                    to[bone].turn = normalize(spin * to[bone].turn);
                }
            }
        }
    }

    void BoneMap::apply(const Animator& from, Animator& to, float strength) const
    {
        if (mLinks.empty() || !CORE_ASSERT(from.getSkeleton() == mpFrom && to.getSkeleton() == mpTo))
        {
            return;
        }
        apply(from.getPlaces(), to.changePlaces(), strength);
        to.finishPlaces();
        CORE_ASSERT(mpTo->getBoneCount() > 0);
    }
}
