#include "DetailBones.h"

#include <algorithm>
#include <vector>

#include <core/Assert.h>

namespace creatures
{
    namespace
    {
        // The limb a detail is on, and the bone its limb starts at, or none for the body
        const LimbDesign* findLimb(const Design& design, const std::vector<LimbDesign>& limbs, const Detail& detail, bool isOtherSide, std::size_t& first)
        {
            first = design.spine.size() - 1;
            CORE_ASSERT(design.spine.size() >= 2);
            for (const LimbDesign& limb : limbs)
            {
                const bool isLeft = limb.joints.back().x > 0.0f;
                const bool isThisSide = !limb.isMirrored || isLeft == ((detail.place.x > 0.0f) != isOtherSide);
                if (limb.name == detail.limb && isThisSide)
                {
                    return &limb;
                }
                first += limb.countBones();
            }
            return nullptr;
        }

        std::size_t findPart(const LimbDesign& limb, const Detail& detail)
        {
            const std::size_t count = limb.countBones();
            const std::size_t usual = count - (limb.kind == LimbKind::NECK && limb.hasJaw ? 2 : 1);
            CORE_ASSERT(count >= 1);
            return detail.part < 0 ? usual : std::min((std::size_t)detail.part, count - 1);
        }
    }

    std::size_t findDetailBone(const Design& design, const Detail& detail, bool isOtherSide)
    {
        const std::vector<LimbDesign> limbs = design.getAllLimbs();
        std::size_t first = 0;
        if (const LimbDesign* pLimb = findLimb(design, limbs, detail, isOtherSide, first))
        {
            return first + findPart(*pLimb, detail);
        }
        const std::size_t lengths = design.spine.size() - 1;
        CORE_ASSERT(lengths > 0);
        if (detail.part >= 0)
        {
            return std::min((std::size_t)detail.part, lengths - 1);
        }
        std::size_t nearest = 0;
        for (std::size_t i = 0; i < lengths; i++)
        {
            const auto middle = [&design](std::size_t bone) { return engine::lerp(design.spine[bone].place, design.spine[bone + 1].place, 0.5f); };
            nearest = distance(middle(i), detail.place) < distance(middle(nearest), detail.place) ? i : nearest;
        }
        return nearest;
    }

    bool isMeltedIn(const Design& design, const Detail& detail)
    {
        if (detail.shape != DetailShape::BALL)
        {
            return false;
        }
        const std::vector<LimbDesign> limbs = design.getAllLimbs();
        std::size_t first = 0;
        float thickness = 0.0f;
        if (const LimbDesign* pLimb = findLimb(design, limbs, detail, false, first))
        {
            thickness = pLimb->radii[std::min(findPart(*pLimb, detail), pLimb->radii.size() - 1)];
        }
        else
        {
            const auto nearer = [&detail](const SpinePoint& a, const SpinePoint& b) { return distance(a.place, detail.place) < distance(b.place, detail.place); };
            thickness = std::min_element(design.spine.begin(), design.spine.end(), nearer)->radius;
        }
        CORE_ASSERT(thickness > 0.0f);
        // Eyes, noses, ears and spots are thin beside what they sit on, and stay as they are
        return std::min({ detail.size.x, detail.size.y, detail.size.z }) * 0.5f >= 0.4f * thickness;
    }

    bool isOnJaw(const Design& design, const Detail& detail)
    {
        const std::vector<LimbDesign> limbs = design.getAllLimbs();
        std::size_t first = 0;
        const LimbDesign* pLimb = findLimb(design, limbs, detail, false, first);
        CORE_ASSERT(first >= design.spine.size() - 1);
        return pLimb != nullptr && pLimb->kind == LimbKind::NECK && pLimb->hasJaw && findPart(*pLimb, detail) == pLimb->countBones() - 1;
    }
}
