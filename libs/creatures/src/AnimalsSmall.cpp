#include <array>
#include <cmath>
#include <string>

#include <engine/Math.h>

#include "Build.h"
#include "core/Assert.h"

using engine::Color;
using engine::Vector3;

namespace creatures::build
{
    namespace
    {
        constexpr Color DARK = { 22, 20, 24, 255 };

        struct Spread
        {
            Vector3 hip{};
            float angle = 0.0f; // Degrees back from straight ahead
            float length = 0.0f; // From the hip to the tip, over the ground
            float knee = 0.0f; // How high the knee goes
            float radius = 0.0f;
        };

        // Up to a high knee, out, and down to a point
        LimbDesign makeSpreadLeg(const std::string& name, int spinePoint, const Spread& spread)
        {
            const float angle = engine::toRadians(spread.angle);
            const Vector3 out = { std::sin(angle), 0.0f, std::cos(angle) };
            const float ground = spread.hip.y;
            CORE_ASSERT(spread.length > 0.0f);
            CORE_ASSERT(spread.radius > 0.0f);
            const auto at = [&spread, &out](float share, float height) { return Vector3{ spread.hip.x, height, spread.hip.z } + out * (spread.length * share); };
            LimbDesign leg = makeLeg(name, spinePoint, {}, { { at(0.0f, ground), spread.radius }, { at(0.36f, spread.knee), spread.radius * 0.95f }, { at(0.78f, engine::lerp(0.0f, spread.knee, 0.52f)), spread.radius * 0.6f }, { at(1.0f, spread.radius * 0.3f), spread.radius * 0.28f } });
            leg.hip = HipKind::UPRIGHT;
            return leg;
        }
    }

    Design makeSpider()
    {
        Design spider;
        spider.name = "spider";
        spider.style = getStyle("spider");
        spider.color = { 92, 66, 50, 255 };
        spider.belly = { 70, 50, 42, 255 };
        spider.spine = { { { 0.0f, 0.0135f, -0.031f }, 0.0055f }, { { 0.0f, 0.0145f, -0.022f }, 0.0105f }, { { 0.0f, 0.0135f, -0.012f }, 0.0085f }, { { 0.0f, 0.012f, -0.0035f }, 0.003f }, { { 0.0f, 0.0122f, 0.004f }, 0.0078f, 0.7f }, { { 0.0f, 0.0122f, 0.0125f }, 0.0052f, 0.75f } };
        const std::array<Spread, 4> legs = { { { { 0.0055f, 0.012f, -0.001f }, 148.0f, 0.04f, 0.024f, 0.0017f }, { { 0.0065f, 0.012f, 0.002f }, 112.0f, 0.033f, 0.023f, 0.0016f }, { { 0.0065f, 0.012f, 0.0055f }, 72.0f, 0.033f, 0.023f, 0.0016f }, { { 0.0055f, 0.012f, 0.009f }, 34.0f, 0.04f, 0.025f, 0.0017f } } };
        for (std::size_t i = 0; i < legs.size(); i++)
        {
            spider.limbs.push_back(makeSpreadLeg("leg" + std::to_string(i + 1), 4, legs[i]));
        }
        spider.limbs.push_back(makeLimb("palp", LimbKind::FEELER, 5, { { { 0.0025f, 0.0115f, 0.015f }, 0.0012f }, { { 0.0045f, 0.0135f, 0.0215f }, 0.0011f }, { { 0.0045f, 0.0075f, 0.0265f }, 0.0012f } }));
        spider.details = { makePair(DetailShape::BALL, "", { 0.0018f, 0.0158f, 0.0155f }, { 0.0022f, 0.0022f, 0.0018f }, DARK), makePair(DetailShape::BALL, "", { 0.0036f, 0.0148f, 0.0148f }, { 0.0014f, 0.0014f, 0.0012f }, DARK),
                           makePair(DetailShape::BALL, "", { 0.0016f, 0.0095f, 0.017f }, { 0.0026f, 0.0058f, 0.0032f }, { 48, 34, 30, 255 }) };
        CORE_ASSERT(spider.check().isOk());
        return spider;
    }

    Design makeAnt()
    {
        Design ant;
        ant.name = "ant";
        ant.style = getStyle("ant");
        ant.color = { 122, 48, 30, 255 };
        ant.belly = { 60, 30, 26, 255 };
        ant.spine = { { { 0.0f, 0.0021f, -0.0043f }, 0.0005f }, { { 0.0f, 0.0023f, -0.0034f }, 0.00105f }, { { 0.0f, 0.00225f, -0.0023f }, 0.0008f }, { { 0.0f, 0.0021f, -0.0014f }, 0.00028f }, { { 0.0f, 0.0021f, -0.0005f }, 0.00055f }, { { 0.0f, 0.0022f, 0.0006f }, 0.00062f }, { { 0.0f, 0.0021f, 0.0013f }, 0.0003f } };
        const std::array<Spread, 3> legs = { { { { 0.0004f, 0.0018f, -0.0006f }, 145.0f, 0.0039f, 0.0031f, 0.00017f }, { { 0.00045f, 0.0018f, 0.0f }, 95.0f, 0.003f, 0.0029f, 0.00016f }, { { 0.0004f, 0.0018f, 0.0007f }, 42.0f, 0.0031f, 0.0029f, 0.00016f } } };
        for (std::size_t i = 0; i < legs.size(); i++)
        {
            ant.limbs.push_back(makeSpreadLeg("leg" + std::to_string(i + 1), i == 2 ? 5 : 4, legs[i]));
        }
        ant.limbs.push_back(makeSingle("neck", LimbKind::NECK, 6, { { { 0.0f, 0.0021f, 0.0014f }, 0.00028f }, { { 0.0f, 0.0021f, 0.0017f }, 0.0003f }, { { 0.0f, 0.0019f, 0.0025f }, 0.0004f } }));
        ant.details = { makeOne(DetailShape::BALL, "neck", { 0.0f, 0.00205f, 0.0022f }, { 0.00155f, 0.00115f, 0.0015f }, ant.color), makePair(DetailShape::BALL, "neck", { 0.00066f, 0.0022f, 0.0023f }, { 0.00028f, 0.0004f, 0.0004f }, DARK),
                        makePair(DetailShape::CONE, "neck", { 0.00026f, 0.00175f, 0.0031f }, { 0.0003f, 0.0007f, 0.00018f }, { 52, 26, 22, 255 }, { 95.0f, -22.0f, 0.0f }) };
        LimbDesign feeler = makeLimb("antenna", LimbKind::FEELER, 6, { { { 0.0003f, 0.00225f, 0.0028f }, 0.00009f }, { { 0.0009f, 0.0032f, 0.0035f }, 0.00008f }, { { 0.0012f, 0.0024f, 0.0044f }, 0.00009f } });
        ant.limbs.push_back(feeler);
        CORE_ASSERT(ant.check().isOk());
        return ant;
    }

    Design makeCrab()
    {
        Design crab;
        crab.name = "crab";
        crab.style = getStyle("crab");
        crab.color = { 190, 82, 48, 255 };
        crab.belly = { 226, 186, 146, 255 };
        const Color claw = { 206, 96, 54, 255 };
        crab.spine = { { { 0.0f, 0.044f, -0.034f }, 0.024f, 0.5f }, { { 0.0f, 0.046f, -0.016f }, 0.044f, 0.42f }, { { 0.0f, 0.046f, 0.006f }, 0.052f, 0.4f }, { { 0.0f, 0.045f, 0.026f }, 0.042f, 0.4f }, { { 0.0f, 0.043f, 0.037f }, 0.026f, 0.5f } };
        const std::array<Spread, 4> legs = { { { { 0.026f, 0.04f, -0.022f }, 128.0f, 0.064f, 0.056f, 0.0062f }, { { 0.034f, 0.04f, -0.009f }, 104.0f, 0.074f, 0.064f, 0.0066f }, { { 0.037f, 0.04f, 0.006f }, 82.0f, 0.074f, 0.064f, 0.0066f }, { { 0.034f, 0.04f, 0.02f }, 60.0f, 0.066f, 0.058f, 0.0062f } } };
        for (std::size_t i = 0; i < legs.size(); i++)
        {
            crab.limbs.push_back(makeSpreadLeg("leg" + std::to_string(i + 1), (int)i, legs[i]));
        }
        LimbDesign arm = makeLimb("claw", LimbKind::ARM, 3, { { { 0.028f, 0.041f, 0.03f }, 0.008f }, { { 0.06f, 0.044f, 0.044f }, 0.0085f }, { { 0.05f, 0.042f, 0.078f }, 0.0095f }, { { 0.03f, 0.042f, 0.1f }, 0.006f } });
        arm.canGrab = true;
        arm.canStrike = true;
        arm.color = claw;
        crab.limbs.push_back(arm);
        crab.details = { makePair(DetailShape::BALL, "claw", { 0.039f, 0.042f, 0.09f }, { 0.022f, 0.02f, 0.034f }, claw, { 0.0f, -42.0f, 0.0f }), makePair(DetailShape::CONE, "claw", { 0.0235f, 0.042f, 0.108f }, { 0.01f, 0.026f, 0.008f }, { 70, 40, 34, 255 }, { 90.0f, -46.0f, 0.0f }),
                         makePair(DetailShape::CONE, "claw", { 0.033f, 0.042f, 0.11f }, { 0.009f, 0.022f, 0.007f }, { 70, 40, 34, 255 }, { 90.0f, -28.0f, 0.0f }), makePair(DetailShape::BALL, "", { 0.0105f, 0.06f, 0.04f }, { 0.0035f, 0.016f, 0.0035f }, crab.color),
                         makePair(DetailShape::BALL, "", { 0.0105f, 0.0685f, 0.0405f }, { 0.0075f, 0.0075f, 0.0075f }, DARK) };
        CORE_ASSERT(crab.check().isOk());
        return crab;
    }

    Design makeCentipede()
    {
        constexpr int PAIRS = 19;
        constexpr float SPACING = 0.0052f;
        Design centipede;
        centipede.name = "centipede";
        centipede.style = getStyle("centipede");
        centipede.color = { 110, 44, 30, 255 };
        centipede.belly = { 196, 132, 62, 255 };
        const Color legs = { 206, 148, 60, 255 };
        for (int i = 0; i <= PAIRS + 1; i++)
        {
            const float z = SPACING * (float)(i - PAIRS);
            const float thinner = i < 3 || i == PAIRS + 1 ? 0.8f : 1.0f;
            centipede.spine.push_back({ { 0.0f, 0.0048f, z }, 0.0031f * thinner, 0.55f });
        }
        for (int i = 0; i < PAIRS; i++)
        {
            const float z = SPACING * (float)(i + 1 - PAIRS);
            LimbDesign leg = makeLeg("leg" + std::to_string(i + 1), i + 1, {}, { { { 0.0024f, 0.0042f, z }, 0.00062f }, { { 0.0062f, 0.0062f, z }, 0.00055f }, { { 0.0102f, 0.0002f, z - 0.0008f }, 0.00022f } });
            leg.hip = HipKind::UPRIGHT;
            leg.color = legs;
            centipede.limbs.push_back(leg);
        }
        LimbDesign feeler = makeLimb("antenna", LimbKind::FEELER, PAIRS + 1, { { { 0.0012f, 0.0052f, 0.0075f }, 0.0004f }, { { 0.0034f, 0.0062f, 0.0115f }, 0.00034f }, { { 0.0068f, 0.0058f, 0.0155f }, 0.00028f }, { { 0.0105f, 0.0048f, 0.0185f }, 0.00018f } });
        feeler.color = legs;
        centipede.limbs.push_back(feeler);
        // The last pair drags behind rather than walking
        LimbDesign last = makeLimb("trailing", LimbKind::FEELER, 0, { { { 0.0016f, 0.0046f, -0.0995f }, 0.0006f }, { { 0.0036f, 0.0058f, -0.1055f }, 0.00052f }, { { 0.0066f, 0.0034f, -0.1125f }, 0.00025f } });
        last.color = legs;
        centipede.limbs.push_back(last);
        centipede.details = { makeOne(DetailShape::BALL, "", { 0.0f, 0.0049f, 0.0072f }, { 0.0068f, 0.0036f, 0.0062f }, { 134, 50, 32, 255 }), makePair(DetailShape::BALL, "", { 0.0026f, 0.0056f, 0.0086f }, { 0.0012f, 0.0011f, 0.0012f }, DARK),
                              makePair(DetailShape::CONE, "", { 0.0021f, 0.0034f, 0.0098f }, { 0.0012f, 0.0042f, 0.0011f }, { 60, 28, 22, 255 }, { 96.0f, -30.0f, 0.0f }) };
        CORE_ASSERT(centipede.check().isOk());
        return centipede;
    }

    Design makeOddity()
    {
        Design oddity;
        oddity.name = "oddity";
        oddity.style = getStyle("spider");
        oddity.style.name = "oddity";
        oddity.style.wave = 5.0f;
        oddity.style.steadyHead = 0.9f;
        oddity.style.isClinging = false;
        oddity.style.tailStiffness = 0.5f;
        oddity.color = { 96, 84, 152, 255 };
        oddity.belly = { 168, 206, 196, 255 };
        oddity.spine = { { { 0.0f, 0.72f, -0.42f }, 0.12f }, { { 0.0f, 0.78f, -0.2f }, 0.2f }, { { 0.0f, 0.8f, 0.02f }, 0.23f, 0.9f }, { { 0.0f, 0.86f, 0.22f }, 0.17f } };
        // Five legs, none of them quite alike
        LimbDesign back = makeLeg("back", 0, {}, { { { 0.1f, 0.7f, -0.32f }, 0.07f }, { { 0.3f, 0.98f, -0.42f }, 0.05f }, { { 0.42f, 0.62f, -0.52f }, 0.04f }, { { 0.5f, 0.34f, -0.48f }, 0.032f }, { { 0.54f, 0.014f, -0.56f }, 0.014f } });
        LimbDesign middle = makeLeg("middle", 2, {}, { { { 0.17f, 0.74f, 0.04f }, 0.07f }, { { 0.42f, 1.02f, 0.08f }, 0.05f }, { { 0.56f, 0.52f, 0.12f }, 0.036f }, { { 0.64f, 0.014f, 0.1f }, 0.014f } });
        LimbDesign front = makeSingle("front", LimbKind::LEG, 3, { { { 0.0f, 0.76f, 0.26f }, 0.075f }, { { 0.0f, 0.98f, 0.5f }, 0.05f }, { { 0.0f, 0.5f, 0.62f }, 0.04f }, { { 0.0f, 0.05f, 0.6f }, 0.035f } });
        front.foot = { 0.16f, 0.12f };
        back.hip = HipKind::UPRIGHT;
        middle.hip = HipKind::UPRIGHT;
        LimbDesign arm = makeLimb("tentacle", LimbKind::ARM, 3, { { { 0.1f, 0.94f, 0.3f }, 0.045f }, { { 0.17f, 0.92f, 0.42f }, 0.04f }, { { 0.22f, 0.83f, 0.5f }, 0.035f }, { { 0.24f, 0.72f, 0.53f }, 0.03f }, { { 0.23f, 0.62f, 0.5f }, 0.026f }, { { 0.2f, 0.55f, 0.43f }, 0.02f }, { { 0.16f, 0.53f, 0.36f }, 0.012f } });
        arm.canGrab = true;
        arm.canStrike = true;
        arm.color = { 150, 120, 190, 255 };
        LimbDesign neck = makeSingle("neck", LimbKind::NECK, 3, { { { 0.0f, 0.98f, 0.26f }, 0.07f }, { { 0.0f, 1.16f, 0.36f }, 0.045f }, { { 0.0f, 1.36f, 0.34f }, 0.04f }, { { 0.0f, 1.5f, 0.42f }, 0.045f }, { { 0.0f, 1.5f, 0.55f }, 0.05f } });
        LimbDesign tail = makeLimb("tail", LimbKind::TAIL, 0, { { { 0.05f, 0.74f, -0.5f }, 0.05f }, { { 0.12f, 0.84f, -0.64f }, 0.04f }, { { 0.17f, 0.98f, -0.74f }, 0.032f }, { { 0.18f, 1.13f, -0.74f }, 0.026f }, { { 0.16f, 1.25f, -0.66f }, 0.016f } });
        tail.canStrike = true;
        oddity.limbs = { back, middle, front, arm, neck, tail };
        oddity.details = { makeOne(DetailShape::BALL, "neck", { 0.0f, 1.52f, 0.5f }, { 0.2f, 0.2f, 0.2f }, { 232, 232, 224, 255 }), makeOne(DetailShape::BALL, "neck", { 0.0f, 1.52f, 0.57f }, { 0.11f, 0.11f, 0.08f }, { 214, 120, 40, 255 }),
                           makeOne(DetailShape::BALL, "neck", { 0.0f, 1.52f, 0.6f }, { 0.05f, 0.06f, 0.03f }, DARK), makePair(DetailShape::BALL, "tail", { 0.16f, 1.27f, -0.64f }, { 0.08f, 0.08f, 0.08f }, { 240, 170, 70, 255 }) };
        CORE_ASSERT(oddity.check().isOk());
        return oddity;
    }
}
