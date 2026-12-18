#include "creatures/Animals.h"

#include <algorithm>
#include <array>
#include <cmath>

#include "Build.h"
#include "core/Assert.h"

using engine::Color;
using engine::Vector3;

namespace creatures
{
    namespace build
    {
        LimbDesign makeLimb(const std::string& name, LimbKind kind, int spinePoint, std::initializer_list<Joint> joints)
        {
            LimbDesign limb;
            limb.name = name;
            limb.kind = kind;
            limb.spinePoint = spinePoint;
            for (const Joint& joint : joints)
            {
                limb.joints.push_back(joint.place);
                limb.radii.push_back(joint.radius);
            }
            CORE_ASSERT(limb.joints.size() >= 2);
            CORE_ASSERT(spinePoint >= 0);
            return limb;
        }

        LimbDesign makeSingle(const std::string& name, LimbKind kind, int spinePoint, std::initializer_list<Joint> joints)
        {
            LimbDesign limb = makeLimb(name, kind, spinePoint, joints);
            limb.isMirrored = false;
            return limb;
        }

        LimbDesign makeLeg(const std::string& name, int spinePoint, engine::Vector2 foot, std::initializer_list<Joint> joints)
        {
            LimbDesign limb = makeLimb(name, LimbKind::LEG, spinePoint, joints);
            limb.foot = foot;
            limb.canStrike = true;
            return limb;
        }

        Detail makeOne(DetailShape shape, const std::string& limb, Vector3 place, Vector3 size, Color color, Vector3 turn)
        {
            Detail detail;
            detail.shape = shape;
            detail.limb = limb;
            detail.place = place;
            detail.size = size;
            detail.turn = turn;
            detail.color = color;
            return detail;
        }

        Detail makePair(DetailShape shape, const std::string& limb, Vector3 place, Vector3 size, Color color, Vector3 turn)
        {
            Detail detail = makeOne(shape, limb, place, size, color, turn);
            detail.isMirrored = true;
            return detail;
        }

        Design makePerson()
        {
            Design person;
            person.name = "person";
            person.style = getStyle("person");
            const Color shirt = { 74, 110, 150, 255 };
            const Color trousers = { 62, 60, 74, 255 };
            person.spine = { { { 0.0f, 0.93f, 0.0f }, 0.15f, 0.72f }, { { 0.0f, 1.1f, 0.01f }, 0.135f, 0.7f }, { { 0.0f, 1.27f, 0.0f }, 0.16f, 0.68f }, { { 0.0f, 1.42f, -0.01f }, 0.15f, 0.6f } };
            person.color = shirt;
            person.belly = shirt;
            LimbDesign leg = makeLeg("leg", 0, { 0.25f, 0.095f }, { { { 0.095f, 0.93f, 0.0f }, 0.085f }, { { 0.1f, 0.5f, 0.02f }, 0.058f }, { { 0.1f, 0.085f, -0.02f }, 0.042f } });
            leg.color = trousers;
            LimbDesign arm = makeLimb("arm", LimbKind::ARM, 3, { { { 0.2f, 1.4f, -0.01f }, 0.055f }, { { 0.255f, 1.13f, -0.03f }, 0.042f }, { { 0.28f, 0.88f, 0.04f }, 0.032f } });
            arm.canGrab = true;
            arm.canStrike = true;
            LimbDesign neck = makeSingle("neck", LimbKind::NECK, 3, { { { 0.0f, 1.45f, 0.0f }, 0.06f }, { { 0.0f, 1.56f, 0.01f }, 0.055f }, { { 0.0f, 1.72f, 0.03f }, 0.09f } });
            neck.color = { 206, 158, 128, 255 };
            person.limbs = { leg, arm, neck };
            person.details = { makeOne(DetailShape::BALL, "neck", { 0.0f, 1.67f, 0.03f }, { 0.17f, 0.24f, 0.21f }, { 206, 158, 128, 255 }),
                               makeOne(DetailShape::BALL, "neck", { 0.0f, 1.72f, -0.005f }, { 0.185f, 0.2f, 0.2f }, { 70, 48, 36, 255 }),
                               makeOne(DetailShape::BALL, "neck", { 0.0f, 1.655f, 0.137f }, { 0.03f, 0.04f, 0.04f }, { 196, 146, 118, 255 }),
                               makePair(DetailShape::BALL, "neck", { 0.035f, 1.685f, 0.12f }, { 0.024f, 0.024f, 0.02f }, { 30, 26, 28, 255 }),
                               makePair(DetailShape::BALL, "arm", { 0.282f, 0.845f, 0.05f }, { 0.065f, 0.12f, 0.075f }, { 206, 158, 128, 255 }) };
            CORE_ASSERT(person.check().isOk());
            return person;
        }

        Design makeBird()
        {
            Design bird;
            bird.name = "bird";
            bird.style = getStyle("bird");
            bird.color = { 58, 52, 56, 255 };
            bird.belly = { 92, 84, 84, 255 };
            const Color skin = { 196, 152, 134, 255 };
            bird.spine = { { { 0.0f, 1.2f, -0.42f }, 0.1f }, { { 0.0f, 1.22f, -0.22f }, 0.22f }, { { 0.0f, 1.19f, 0.02f }, 0.26f }, { { 0.0f, 1.2f, 0.24f }, 0.2f }, { { 0.0f, 1.26f, 0.38f }, 0.11f } };
            LimbDesign leg = makeLeg("leg", 2, { 0.26f, 0.1f }, { { { 0.14f, 1.13f, -0.02f }, 0.1f }, { { 0.16f, 0.92f, 0.14f }, 0.075f }, { { 0.14f, 0.5f, -0.12f }, 0.035f }, { { 0.13f, 0.05f, 0.0f }, 0.026f } });
            leg.color = skin;
            LimbDesign neck = makeSingle("neck", LimbKind::NECK, 4, { { { 0.0f, 1.28f, 0.4f }, 0.07f }, { { 0.0f, 1.4f, 0.56f }, 0.05f }, { { 0.0f, 1.62f, 0.6f }, 0.038f }, { { 0.0f, 1.84f, 0.58f }, 0.034f }, { { 0.0f, 2.0f, 0.62f }, 0.036f }, { { 0.0f, 2.0f, 0.75f }, 0.03f } });
            neck.color = skin;
            LimbDesign tail = makeSingle("tail", LimbKind::TAIL, 0, { { { 0.0f, 1.22f, -0.44f }, 0.09f }, { { 0.0f, 1.28f, -0.6f }, 0.075f }, { { 0.0f, 1.28f, -0.76f }, 0.03f } });
            LimbDesign wing = makeLimb("wing", LimbKind::TAIL, 3, { { { 0.2f, 1.26f, 0.2f }, 0.055f }, { { 0.265f, 1.18f, 0.0f }, 0.085f }, { { 0.25f, 1.14f, -0.24f }, 0.075f }, { { 0.2f, 1.12f, -0.42f }, 0.03f } });
            bird.limbs = { leg, neck, tail, wing };
            bird.details = { makeOne(DetailShape::BALL, "neck", { 0.0f, 2.02f, 0.66f }, { 0.1f, 0.1f, 0.15f }, skin), makeOne(DetailShape::CONE, "neck", { 0.0f, 2.0f, 0.78f }, { 0.07f, 0.15f, 0.035f }, { 170, 126, 84, 255 }, { 92.0f, 0.0f, 0.0f }),
                             makePair(DetailShape::BALL, "neck", { 0.043f, 2.04f, 0.68f }, { 0.026f, 0.032f, 0.032f }, { 20, 18, 20, 255 }) };
            CORE_ASSERT(bird.check().isOk());
            CORE_ASSERT(!bird.limbs.empty());
            return bird;
        }
    }

    namespace
    {
        struct Named
        {
            const char* pName = "";
            Design design;
        };

        const std::array<Named, 12>& getAnimals()
        {
            static const std::array<Named, 12> ANIMALS = {
                { { "person", build::makePerson() }, { "dog", build::makeDog() }, { "cat", build::makeCat() },
                  { "horse", build::makeHorse() }, { "bird", build::makeBird() }, { "lizard", build::makeLizard() },
                  { "spider", build::makeSpider() }, { "ant", build::makeAnt() }, { "crab", build::makeCrab() },
                  { "centipede", build::makeCentipede() }, { "centaur", build::makeCentaur() }, { "oddity", build::makeOddity() } }
            };
            return ANIMALS;
        }

        // The one furthest back
        std::size_t findLastLeg(const Design& design)
        {
            std::size_t found = design.limbs.size();
            for (std::size_t i = 0; i < design.limbs.size(); i++)
            {
                const bool isLeg = design.limbs[i].kind == LimbKind::LEG;
                const bool isFurther = found == design.limbs.size() || design.limbs[i].joints.front().z < design.limbs[std::min(found, design.limbs.size() - 1)].joints.front().z;
                found = isLeg && isFurther ? i : found;
            }
            CORE_ASSERT(found <= design.limbs.size());
            return found;
        }

        // Moves what's behind a point of the spine back, and makes room for another point in front of it
        void stretch(Design& design, int point, float behind, float room)
        {
            const auto isBehind = [point, behind](const LimbDesign& limb) { return limb.spinePoint < point || (limb.spinePoint == point && limb.joints.front().z <= behind); };
            CORE_ASSERT(room > 0.0f);
            CORE_ASSERT(point >= 0 && point < (int)design.spine.size());
            for (Detail& detail : design.details)
            {
                const auto it = std::find_if(design.limbs.begin(), design.limbs.end(), [&detail](const LimbDesign& limb) { return limb.name == detail.limb; });
                const bool isOnBody = it == design.limbs.end();
                const bool moves = isOnBody ? (detail.part >= 0 ? detail.part <= point : detail.place.z <= behind) : isBehind(*it);
                detail.place.z -= moves ? room : 0.0f;
                detail.part += isOnBody && detail.part > point ? 1 : 0;
            }
            for (int i = 0; i <= point; i++)
            {
                design.spine[(std::size_t)i].place.z -= room;
            }
            for (LimbDesign& limb : design.limbs)
            {
                const bool moves = isBehind(limb);
                for (Vector3& joint : limb.joints)
                {
                    joint.z -= moves ? room : 0.0f;
                }
                limb.spinePoint += moves ? 0 : 1;
            }
        }
    }

    Design makeAnimal(std::string_view name)
    {
        const std::array<Named, 12>& animals = getAnimals();
        const auto it = std::find_if(animals.begin(), animals.end(), [name](const Named& animal) { return name == animal.pName; });
        return it == animals.end() ? animals[1].design : it->design;
    }

    std::vector<std::string> getAnimalNames()
    {
        std::vector<std::string> names;
        names.reserve(getAnimals().size());
        for (const Named& animal : getAnimals())
        {
            names.emplace_back(animal.pName);
        }
        return names;
    }

    Design scaleDesign(const Design& design, float times)
    {
        Design scaled = design;
        if (!CORE_ASSERT(std::isfinite(times) && times > 0.0f))
        {
            return scaled;
        }
        for (SpinePoint& point : scaled.spine)
        {
            point.place *= times;
            point.radius *= times;
        }
        for (LimbDesign& limb : scaled.limbs)
        {
            for (std::size_t i = 0; i < limb.joints.size(); i++)
            {
                limb.joints[i] *= times;
                limb.radii[i] *= times;
            }
            limb.foot *= times;
        }
        for (Detail& detail : scaled.details)
        {
            detail.place *= times;
            detail.size *= times;
        }
        CORE_ASSERT(scaled.spine.size() == design.spine.size());
        return scaled;
    }

    Design removeLeg(const Design& design, std::string_view name, int side)
    {
        Design changed = design;
        CORE_ASSERT(side == 1 || side == -1);
        for (std::size_t i = 0; i < changed.limbs.size(); i++)
        {
            LimbDesign& limb = changed.limbs[i];
            if (limb.name != name)
            {
                continue;
            }
            if (!limb.isMirrored)
            {
                changed.limbs.erase(changed.limbs.begin() + (std::ptrdiff_t)i);
                return changed;
            }
            limb.isMirrored = false;
            const bool isDrawnThere = (limb.joints.back().x > 0.0f) == (side > 0);
            for (Vector3& joint : limb.joints)
            {
                joint = isDrawnThere ? mirror(joint) : joint;
            }
            return changed;
        }
        CORE_ASSERT(changed.limbs.size() == design.limbs.size());
        return changed;
    }

    Design addLegs(const Design& design, int pairs)
    {
        Design longer = design;
        CORE_ASSERT(pairs >= 0);
        for (int pair = 0; pair < pairs; pair++)
        {
            const std::size_t last = findLastLeg(longer);
            if (last >= longer.limbs.size() || longer.limbs.size() * 2 >= Design::MOST_LIMBS)
            {
                return longer;
            }
            LimbDesign extra = longer.limbs[last];
            const int point = extra.spinePoint;
            const float behind = extra.joints.front().z + 1e-4f;
            float room = longer.getHipHeight() * 0.75f;
            for (const LimbDesign& limb : longer.limbs)
            {
                const float apart = limb.joints.front().z - extra.joints.front().z;
                room = limb.kind == LimbKind::LEG && apart > 1e-4f ? std::min(room, apart) : room;
            }
            // Everything from there back moves back, and the gap gets a pair like the ones behind it
            const SpinePoint added = longer.spine[(std::size_t)point];
            stretch(longer, point, behind, room);
            longer.spine.insert(longer.spine.begin() + point + 1, added);
            extra.name += "+";
            extra.spinePoint = point + 1;
            longer.limbs.push_back(extra);
        }
        CORE_ASSERT(longer.check().isOk());
        return longer;
    }
}
