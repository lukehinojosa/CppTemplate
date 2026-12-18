#include "creatures/Style.h"

#include <algorithm>
#include <array>
#include <cmath>

#include "core/Assert.h"

namespace creatures
{
    namespace
    {
        constexpr float SLOWEST = 0.02f; // Standing still has no share of its own
        constexpr float STICKING = 0.9f; // How far below where a gait starts before it goes back to a slower one

        Style makePerson()
        {
            Style style;
            style.name = "person";
            style.bendiness = 0.0f;
            style.pairs = 1;
            style.gaits = { { "walk", 0.0f, 0.0f, 0.5f, false, 0.022f, 0.0f, 0.0f, 0.1f },
                            { "run", 0.7f, 0.0f, 0.5f, false, 0.035f, 0.0f, 0.0f, 0.3f } };
            style.swing = 1.25f;
            style.ground = 0.42f;
            style.groundDrop = 0.2f;
            style.leastGround = 0.25f;
            style.sway = 0.025f;
            style.roll = 2.0f;
            style.twist = 5.0f;
            style.tilt = 0.05f;
            style.lean = 0.5f;
            style.steadyHead = 0.9f;
            return style;
        }

        Style makeDog()
        {
            Style style;
            style.name = "dog";
            style.gaits = { { "walk", 0.0f, 0.15f, 0.5f, false, 0.013f, 0.6f, 0.0f, 0.08f },
                            { "trot", 0.61f, 0.46f, 0.5f, false, 0.03f, 0.5f, 0.0f, 0.18f },
                            { "gallop", 1.25f, 0.31f, 0.17f, true, 0.05f, 6.0f, 12.0f, 0.3f },
                            { "fast gallop", 2.3f, 0.42f, 0.13f, true, 0.06f, 7.0f, 16.0f, 0.34f } };
            style.swing = 1.55f;
            style.ground = 0.385f;
            style.groundDrop = 0.195f;
            return style;
        }

        Style makeCat()
        {
            Style style;
            style.name = "cat";
            style.bendiness = 0.75f;
            // Timed as in tools/make_cat.py, which matched a real cat's walk and trot and a cheetah's gallops
            style.gaits = { { "walk", 0.0f, 0.22f, 0.5f, false, 0.008f, 0.4f, 0.0f, 0.12f },
                            { "trot", 0.6f, 0.47f, 0.5f, false, 0.015f, 0.4f, 0.0f, 0.18f },
                            { "gallop", 1.45f, 0.3f, 0.1f, false, 0.05f, 5.0f, 14.0f, 0.3f },
                            { "fast gallop", 3.4f, 0.45f, 0.1f, true, 0.06f, 6.0f, 27.0f, 0.34f } };
            style.swing = 1.5f;
            style.ground = 0.44f;
            style.groundDrop = 0.15f;
            style.roll = 0.8f;
            style.twist = 4.0f;
            style.steadyHead = 0.95f;
            style.tailStiffness = 0.6f;
            return style;
        }

        Style makeHorse()
        {
            Style style;
            style.name = "horse";
            style.bendiness = 0.35f;
            style.gaits = { { "walk", 0.0f, 0.25f, 0.5f, false, 0.023f, 1.2f, 0.0f, 0.07f },
                            { "trot", 0.52f, 0.5f, 0.5f, false, 0.03f, 0.5f, 0.0f, 0.13f },
                            { "canter", 1.3f, 0.25f, 0.25f, false, 0.05f, 4.5f, 1.5f, 0.17f },
                            { "gallop", 2.1f, 0.4f, 0.12f, false, 0.05f, 3.5f, 2.5f, 0.2f } };
            style.swing = 0.87f;
            style.ground = 0.441f;
            style.groundDrop = 0.163f;
            style.roll = 1.0f;
            style.steadyHead = 0.4f;
            return style;
        }

        Style makeBird()
        {
            Style style;
            style.name = "bird";
            style.pairs = 1;
            style.gaits = { { "walk", 0.0f, 0.0f, 0.5f, false, 0.02f, 1.0f, 0.0f, 0.16f },
                            { "run", 0.6f, 0.0f, 0.5f, false, 0.03f, 1.0f, 0.0f, 0.3f } };
            style.swing = 1.27f;
            style.ground = 0.42f;
            style.groundDrop = 0.2f;
            style.leastGround = 0.32f;
            style.sway = 0.03f;
            style.roll = 2.5f;
            style.twist = 4.0f;
            style.tilt = 0.25f;
            style.steadyHead = 0.95f;
            style.headBob = 0.6f;
            return style;
        }

        Style makeLizard()
        {
            Style style;
            style.name = "lizard";
            style.gaits = { { "trot", 0.0f, 0.5f, 0.5f, false, 0.02f, 0.0f, 0.0f, 0.35f } };
            style.swing = 2.6f;
            style.ground = 0.54f;
            style.groundDrop = 0.086f;
            style.leastGround = 0.3f;
            style.sway = 0.0f;
            style.roll = 1.5f;
            style.twist = 0.0f;
            style.wave = 15.0f;
            style.waves = -0.55f;
            style.steadyHead = 0.75f;
            style.tailStiffness = 0.7f;
            style.isClinging = true;
            style.lean = 0.15f;
            return style;
        }

        Style makeSpider()
        {
            Style style;
            style.name = "spider";
            style.bendiness = 0.0f;
            style.pairs = 4;
            style.gaits = { { "wave", 0.0f, 0.36f, 0.5f, false, 0.03f, 0.0f, 0.0f, 0.3f },
                            { "four and four", 0.3f, 0.5f, 0.5f, false, 0.06f, 0.5f, 0.0f, 0.4f } };
            style.swing = 2.6f;
            style.ground = 0.5f;
            style.groundDrop = 0.1f;
            style.leastGround = 0.36f;
            style.sway = 0.02f;
            style.twist = 2.0f;
            style.isClinging = true;
            style.lean = 0.15f;
            style.steadyHead = 0.2f;
            return style;
        }

        Style makeAnt()
        {
            Style style;
            style.name = "ant";
            style.bendiness = 0.0f;
            style.pairs = 3;
            style.gaits = { { "wave", 0.0f, 0.1667f, 0.5f, false, 0.01f, 0.0f, 0.0f, 0.2f },
                            { "two at a time", 0.35f, 0.3333f, 0.5f, false, 0.01f, 0.0f, 0.0f, 0.22f },
                            { "three and three", 0.9f, 0.5f, 0.5f, false, 0.02f, 0.0f, 0.0f, 0.25f } };
            style.swing = 0.95f;
            style.ground = 0.62f;
            style.groundDrop = 0.19f;
            style.leastGround = 0.32f;
            style.sway = 0.01f;
            style.twist = 2.5f;
            style.isClinging = true;
            style.lean = 0.15f;
            style.steadyHead = 0.3f;
            return style;
        }

        Style makeCrab()
        {
            Style style;
            style.name = "crab";
            style.lean = 0.2f;
            style.bendiness = 0.0f;
            style.pairs = 4;
            style.isSideways = true;
            style.gaits = { { "walk", 0.0f, 0.5f, 0.5f, false, 0.03f, 0.0f, 0.0f, 0.25f } };
            style.swing = 1.24f;
            style.ground = 0.5f;
            style.groundDrop = 0.16f;
            style.leastGround = 0.3f;
            style.sway = 0.01f;
            style.twist = 1.5f;
            style.roll = 1.5f;
            style.steadyHead = 0.2f;
            return style;
        }

        Style makeCentipede()
        {
            Style style;
            style.name = "centipede";
            style.pairs = 20;
            style.gaits = { { "wave", 0.0f, -0.08f, 0.5f, false, 0.0f, 0.0f, 0.0f, 0.4f } };
            style.swing = 3.4f;
            style.ground = 0.55f;
            style.groundDrop = 0.02f;
            style.leastGround = 0.5f;
            style.sway = 0.0f;
            style.roll = 0.0f;
            style.twist = 0.0f;
            style.wave = 6.0f;
            style.waves = -1.6f;
            style.isLong = true;
            style.isClinging = true;
            style.lean = 0.15f;
            style.steadyHead = 0.3f;
            return style;
        }

        const std::array<Style, 10>& getStyles()
        {
            static const std::array<Style, 10> STYLES = { makePerson(), makeDog(), makeCat(), makeHorse(), makeBird(),
                                                          makeLizard(), makeSpider(), makeAnt(), makeCrab(), makeCentipede() };
            return STYLES;
        }
    }

    float Style::getGroundShare(float speed) const
    {
        CORE_ASSERT(std::isfinite(speed));
        CORE_ASSERT(leastGround <= mostGround);
        return std::clamp(ground - groundDrop * std::log(std::max(speed, SLOWEST)), leastGround, mostGround);
    }

    int Style::findGait(float speed, int now) const
    {
        CORE_ASSERT(!gaits.empty());
        CORE_ASSERT(std::isfinite(speed));
        int best = 0;
        for (int i = 1; i < (int)gaits.size(); i++)
        {
            const float from = gaits[(std::size_t)i].from;
            best = speed >= (i <= now ? from * STICKING : from) ? i : best;
        }
        return best;
    }

    const Style& getStyle(std::string_view name)
    {
        const std::array<Style, 10>& styles = getStyles();
        const auto it = std::find_if(styles.begin(), styles.end(), [name](const Style& style) { return style.name == name; });
        return it == styles.end() ? styles[1] : *it;
    }

    std::vector<std::string> getStyleNames()
    {
        std::vector<std::string> names;
        names.reserve(getStyles().size());
        for (const Style& style : getStyles())
        {
            names.push_back(style.name);
        }
        return names;
    }
}
