#include "Build.h"
#include "core/Assert.h"

using engine::Color;

namespace creatures::build
{
    namespace
    {
        constexpr Color DARK = { 24, 20, 22, 255 };
    }

    Design makeDog()
    {
        Design dog;
        dog.name = "dog";
        dog.style = getStyle("dog");
        dog.color = { 168, 116, 66, 255 };
        dog.belly = { 216, 184, 140, 255 };
        // As long between its joints as a real dog, which is what its movements were made for
        dog.spine = { { { 0.0f, 0.545f, -0.34f }, 0.085f }, { { 0.0f, 0.56f, -0.2f }, 0.1f }, { { 0.0f, 0.54f, 0.0f }, 0.115f, 1.1f }, { { 0.0f, 0.525f, 0.18f }, 0.125f, 1.2f }, { { 0.0f, 0.535f, 0.305f }, 0.1f } };
        dog.limbs = { makeLeg("hind", 0, { 0.075f, 0.058f }, { { { 0.063f, 0.53f, -0.3f }, 0.085f }, { { 0.082f, 0.332f, -0.225f }, 0.052f }, { { 0.08f, 0.14f, -0.366f }, 0.026f }, { { 0.078f, 0.035f, -0.345f }, 0.024f } }),
                      makeLeg("fore", 3, { 0.075f, 0.058f }, { { { 0.057f, 0.53f, 0.265f }, 0.072f }, { { 0.086f, 0.45f, 0.325f }, 0.056f }, { { 0.092f, 0.319f, 0.172f }, 0.038f }, { { 0.08f, 0.09f, 0.228f }, 0.025f }, { { 0.078f, 0.035f, 0.242f }, 0.023f } }),
                      makeSingle("neck", LimbKind::NECK, 4, { { { 0.0f, 0.57f, 0.31f }, 0.085f }, { { 0.0f, 0.645f, 0.382f }, 0.068f }, { { 0.0f, 0.708f, 0.434f }, 0.062f }, { { 0.0f, 0.713f, 0.514f }, 0.058f } }),
                      makeSingle("tail", LimbKind::TAIL, 0, { { { 0.0f, 0.585f, -0.39f }, 0.032f }, { { 0.0f, 0.63f, -0.5f }, 0.028f }, { { 0.0f, 0.65f, -0.61f }, 0.024f }, { { 0.0f, 0.71f, -0.71f }, 0.012f } }) };
        for (LimbDesign& limb : dog.limbs)
        {
            // It bites, and leaves its paws on the ground
            limb.canStrike = limb.kind == LimbKind::NECK;
            limb.hasJaw = limb.kind == LimbKind::NECK;
        }
        Detail jaw = makeOne(DetailShape::BALL, "neck", { 0.0f, 0.676f, 0.568f }, { 0.056f, 0.034f, 0.129f }, dog.belly);
        Detail tongue = makeOne(DetailShape::BALL, "neck", { 0.0f, 0.689f, 0.567f }, { 0.036f, 0.018f, 0.104f }, { 206, 104, 108, 255 });
        jaw.part = 3;
        tongue.part = 3;
        dog.details = { jaw, tongue, makeOne(DetailShape::BALL, "neck", { 0.0f, 0.723f, 0.492f }, { 0.13f, 0.125f, 0.141f }, dog.color), makeOne(DetailShape::BALL, "neck", { 0.0f, 0.705f, 0.579f }, { 0.07f, 0.05f, 0.141f }, dog.belly),
                        makeOne(DetailShape::BALL, "neck", { 0.0f, 0.708f, 0.646f }, { 0.034f, 0.026f, 0.027f }, DARK), makePair(DetailShape::BALL, "neck", { 0.041f, 0.748f, 0.542f }, { 0.022f, 0.024f, 0.018f }, DARK),
                        makePair(DetailShape::BALL, "neck", { 0.067f, 0.733f, 0.459f }, { 0.03f, 0.115f, 0.058f }, { 122, 80, 46, 255 }, { -14.0f, 0.0f, 16.0f }) };
        CORE_ASSERT(dog.check().isOk());
        return dog;
    }

    Design makeCat()
    {
        Design cat;
        cat.name = "cat";
        cat.style = getStyle("cat");
        cat.color = { 92, 92, 100, 255 };
        cat.belly = { 196, 194, 196, 255 };
        // As long between its joints as a real house cat, which is what its movements were made for. Its elbows sit tucked under
        // its narrow chest, its paws come down nearly in a line and its hind legs stay bent.
        cat.spine = { { { 0.0f, 0.232f, -0.17f }, 0.045f }, { { 0.0f, 0.242f, -0.085f }, 0.05f }, { { 0.0f, 0.238f, 0.0f }, 0.054f }, { { 0.0f, 0.232f, 0.085f }, 0.054f }, { { 0.0f, 0.238f, 0.15f }, 0.044f } };
        cat.limbs = { makeLeg("hind", 0, { 0.04f, 0.028f }, { { { 0.032f, 0.218f, -0.14f }, 0.042f }, { { 0.036f, 0.132f, -0.08f }, 0.026f }, { { 0.031f, 0.062f, -0.166f }, 0.013f }, { { 0.029f, 0.014f, -0.152f }, 0.012f } }),
                      makeLeg("fore", 3, { 0.04f, 0.028f }, { { { 0.026f, 0.238f, 0.1f }, 0.034f }, { { 0.029f, 0.178f, 0.13f }, 0.025f }, { { 0.031f, 0.135f, 0.04f }, 0.019f }, { { 0.029f, 0.04f, 0.05f }, 0.013f }, { { 0.027f, 0.012f, 0.065f }, 0.012f } }),
                      makeSingle("neck", LimbKind::NECK, 4, { { { 0.0f, 0.258f, 0.16f }, 0.04f }, { { 0.0f, 0.3f, 0.215f }, 0.034f }, { { 0.0f, 0.325f, 0.245f }, 0.033f }, { { 0.0f, 0.325f, 0.29f }, 0.03f } }),
                      makeSingle("tail", LimbKind::TAIL, 0, { { { 0.0f, 0.255f, -0.2f }, 0.016f }, { { 0.0f, 0.222f, -0.248f }, 0.0135f }, { { 0.0f, 0.18f, -0.288f }, 0.0125f }, { { 0.0f, 0.15f, -0.34f }, 0.012f }, { { 0.0f, 0.145f, -0.395f }, 0.0115f }, { { 0.0f, 0.168f, -0.445f }, 0.008f } }) };
        cat.details = { makeOne(DetailShape::BALL, "neck", { 0.0f, 0.335f, 0.278f }, { 0.084f, 0.074f, 0.08f }, cat.color), makeOne(DetailShape::BALL, "neck", { 0.0f, 0.32f, 0.312f }, { 0.036f, 0.028f, 0.032f }, cat.belly),
                        makeOne(DetailShape::BALL, "neck", { 0.0f, 0.326f, 0.328f }, { 0.01f, 0.008f, 0.008f }, { 190, 120, 122, 255 }), makePair(DetailShape::BALL, "neck", { 0.022f, 0.344f, 0.308f }, { 0.017f, 0.018f, 0.014f }, { 150, 190, 80, 255 }),
                        makePair(DetailShape::BALL, "neck", { 0.0235f, 0.344f, 0.3145f }, { 0.006f, 0.013f, 0.006f }, DARK), makePair(DetailShape::CONE, "neck", { 0.026f, 0.378f, 0.268f }, { 0.032f, 0.036f, 0.014f }, cat.color, { -6.0f, 0.0f, -12.0f }) };
        CORE_ASSERT(cat.check().isOk());
        return cat;
    }

    Design makeHorse()
    {
        Design horse;
        horse.name = "horse";
        horse.style = getStyle("horse");
        horse.color = { 104, 62, 40, 255 };
        horse.belly = { 120, 78, 52, 255 };
        const Color mane = { 34, 26, 26, 255 };
        horse.spine = { { { 0.0f, 1.28f, -0.66f }, 0.25f, 1.05f }, { { 0.0f, 1.25f, -0.36f }, 0.28f, 1.05f }, { { 0.0f, 1.2f, 0.0f }, 0.29f, 1.1f }, { { 0.0f, 1.22f, 0.34f }, 0.27f, 1.2f }, { { 0.0f, 1.26f, 0.58f }, 0.2f, 1.2f } };
        horse.limbs = { makeLeg("hind", 0, { 0.13f, 0.12f }, { { { 0.15f, 1.22f, -0.56f }, 0.2f }, { { 0.19f, 0.9f, -0.38f }, 0.125f }, { { 0.18f, 0.55f, -0.69f }, 0.062f }, { { 0.18f, 0.2f, -0.64f }, 0.045f }, { { 0.18f, 0.08f, -0.59f }, 0.05f } }),
                        makeLeg("fore", 3, { 0.13f, 0.12f }, { { { 0.14f, 1.2f, 0.36f }, 0.17f }, { { 0.18f, 1.02f, 0.52f }, 0.12f }, { { 0.18f, 0.8f, 0.38f }, 0.088f }, { { 0.18f, 0.45f, 0.42f }, 0.056f }, { { 0.18f, 0.19f, 0.41f }, 0.04f }, { { 0.18f, 0.08f, 0.45f }, 0.048f } }),
                        makeSingle("neck", LimbKind::NECK, 4, { { { 0.0f, 1.32f, 0.6f }, 0.18f }, { { 0.0f, 1.55f, 0.82f }, 0.13f }, { { 0.0f, 1.76f, 0.97f }, 0.105f }, { { 0.0f, 1.85f, 1.06f }, 0.1f }, { { 0.0f, 1.7f, 1.22f }, 0.08f } }),
                        makeSingle("tail", LimbKind::TAIL, 0, { { { 0.0f, 1.38f, -0.88f }, 0.045f }, { { 0.0f, 1.28f, -0.98f }, 0.07f }, { { 0.0f, 1.06f, -1.02f }, 0.08f }, { { 0.0f, 0.82f, -1.03f }, 0.07f }, { { 0.0f, 0.6f, -1.02f }, 0.03f } }) };
        horse.limbs.back().color = mane;
        horse.details = { makeOne(DetailShape::BALL, "neck", { 0.0f, 1.82f, 1.11f }, { 0.19f, 0.24f, 0.3f }, horse.color, { 42.0f, 0.0f, 0.0f }), makeOne(DetailShape::BALL, "neck", { 0.0f, 1.67f, 1.26f }, { 0.13f, 0.15f, 0.3f }, horse.color, { 42.0f, 0.0f, 0.0f }),
                          makeOne(DetailShape::BALL, "neck", { 0.0f, 1.59f, 1.335f }, { 0.12f, 0.12f, 0.13f }, { 58, 40, 34, 255 }, { 42.0f, 0.0f, 0.0f }), makePair(DetailShape::BALL, "neck", { 0.088f, 1.82f, 1.15f }, { 0.03f, 0.042f, 0.042f }, DARK),
                          makePair(DetailShape::CONE, "neck", { 0.055f, 1.99f, 1.02f }, { 0.055f, 0.15f, 0.04f }, horse.color, { -8.0f, 0.0f, -10.0f }) };
        Detail crest = makeOne(DetailShape::BALL, "neck", { 0.0f, 1.63f, 0.75f }, { 0.05f, 0.4f, 0.13f }, mane, { 43.0f, 0.0f, 0.0f });
        crest.part = 0;
        horse.details.push_back(crest);
        crest.part = 1;
        crest.place = { 0.0f, 1.83f, 0.9f };
        crest.size = { 0.05f, 0.34f, 0.12f };
        crest.turn = { 35.0f, 0.0f, 0.0f };
        horse.details.push_back(crest);
        CORE_ASSERT(horse.check().isOk());
        return horse;
    }

    Design makeCentaur()
    {
        Design centaur = makeHorse();
        const Design person = makePerson();
        const Color skin = { 206, 158, 128, 255 };
        centaur.name = "centaur";
        centaur.style.bendiness = 0.0f;
        for (Gait& gait : centaur.style.gaits)
        {
            gait.flex = 0.0f;
        }
        centaur.belly = centaur.color;
        centaur.details.clear();
        std::erase_if(centaur.limbs, [](const LimbDesign& limb) { return limb.kind == LimbKind::NECK; });
        // A person from the waist up, where a horse's neck would start
        const engine::Vector3 waist = { 0.0f, 0.42f, 0.6f };
        centaur.spine.back() = { { 0.0f, 1.3f, 0.56f }, 0.19f };
        for (std::size_t i = 1; i < person.spine.size(); i++)
        {
            SpinePoint point = person.spine[i];
            point.place += waist;
            centaur.spine.push_back(point);
        }
        centaur.spine[5].radius = 0.145f;
        for (LimbDesign limb : person.limbs)
        {
            if (limb.kind == LimbKind::LEG)
            {
                continue;
            }
            for (engine::Vector3& joint : limb.joints)
            {
                joint += waist;
            }
            limb.spinePoint = (int)centaur.spine.size() - 1;
            limb.color = skin;
            centaur.limbs.push_back(limb);
        }
        for (Detail detail : person.details)
        {
            detail.place += waist;
            centaur.details.push_back(detail);
        }
        CORE_ASSERT(centaur.check().isOk());
        CORE_ASSERT(centaur.limbs.size() >= 5);
        return centaur;
    }

    Design makeLizard()
    {
        Design lizard;
        lizard.name = "lizard";
        lizard.style = getStyle("lizard");
        lizard.color = { 86, 132, 74, 255 };
        lizard.belly = { 188, 190, 128, 255 };
        lizard.spine = { { { 0.0f, 0.052f, -0.1f }, 0.02f }, { { 0.0f, 0.055f, -0.055f }, 0.028f, 0.8f }, { { 0.0f, 0.055f, 0.0f }, 0.034f, 0.72f }, { { 0.0f, 0.056f, 0.055f }, 0.031f, 0.78f }, { { 0.0f, 0.058f, 0.1f }, 0.022f, 0.9f } };
        lizard.limbs = { makeLeg("hind", 0, { 0.034f, 0.026f }, { { { 0.016f, 0.05f, -0.09f }, 0.014f }, { { 0.06f, 0.058f, -0.07f }, 0.0105f }, { { 0.075f, 0.03f, -0.104f }, 0.0075f }, { { 0.086f, 0.007f, -0.088f }, 0.006f } }),
                         makeLeg("fore", 3, { 0.03f, 0.026f }, { { { 0.02f, 0.052f, 0.065f }, 0.0125f }, { { 0.056f, 0.056f, 0.048f }, 0.0095f }, { { 0.07f, 0.028f, 0.072f }, 0.0068f }, { { 0.08f, 0.007f, 0.082f }, 0.006f } }),
                         makeSingle("neck", LimbKind::NECK, 4, { { { 0.0f, 0.06f, 0.1f }, 0.02f }, { { 0.0f, 0.066f, 0.125f }, 0.018f }, { { 0.0f, 0.07f, 0.145f }, 0.019f }, { { 0.0f, 0.067f, 0.19f }, 0.011f } }),
                         makeSingle("tail", LimbKind::TAIL, 0, { { { 0.0f, 0.05f, -0.105f }, 0.018f }, { { 0.0f, 0.042f, -0.15f }, 0.0145f }, { { 0.0f, 0.032f, -0.195f }, 0.0115f }, { { 0.0f, 0.022f, -0.24f }, 0.009f }, { { 0.0f, 0.014f, -0.285f }, 0.0065f }, { { 0.0f, 0.009f, -0.33f }, 0.0045f }, { { 0.0f, 0.007f, -0.375f }, 0.002f } }) };
        for (LimbDesign& limb : lizard.limbs)
        {
            limb.hip = limb.kind == LimbKind::LEG ? HipKind::UPRIGHT : HipKind::BALL;
        }
        lizard.details = { makeOne(DetailShape::BALL, "neck", { 0.0f, 0.069f, 0.163f }, { 0.037f, 0.028f, 0.058f }, lizard.color), makePair(DetailShape::BALL, "neck", { 0.0145f, 0.078f, 0.163f }, { 0.01f, 0.01f, 0.01f }, { 214, 160, 40, 255 }),
                           makePair(DetailShape::BALL, "neck", { 0.0182f, 0.0785f, 0.164f }, { 0.0035f, 0.006f, 0.005f }, DARK) };
        CORE_ASSERT(lizard.check().isOk());
        return lizard;
    }
}
