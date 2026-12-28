#include <doctest/doctest.h>

#include <engine/Quality.h>
#include <engine/View.h>

#include <algorithm>
#include <cmath>

namespace
{
    constexpr double BUDGET = 1.0 / 60.0;

    // A card whose work goes up with the number of pixels, taking this many budgets at full resolution
    void run(engine::ResolutionScaler& scaler, double loadAtFull, int frames)
    {
        for (int i = 0; i < frames; i++)
        {
            const double gpu = loadAtFull * (double)(scaler.getScale() * scaler.getScale()) * BUDGET;
            scaler.update(gpu, gpu > BUDGET ? gpu : BUDGET, BUDGET);
        }
    }
}

TEST_CASE("Quality presets get cheaper as they go down, and have names that read back")
{
    const engine::Quality low = engine::makeQuality(engine::QualityLevel::LOW);
    const engine::Quality medium = engine::makeQuality(engine::QualityLevel::MEDIUM);
    const engine::Quality high = engine::makeQuality(engine::QualityLevel::HIGH);
    CHECK(low.resolution < medium.resolution);
    CHECK(medium.resolution < high.resolution);
    CHECK(low.drawDistance < medium.drawDistance);
    CHECK(medium.drawDistance < high.drawDistance);
    CHECK(low.edgeSamples <= medium.edgeSamples);
    CHECK(low.shadowMapSize < high.shadowMapSize);
    CHECK(low.shadowCascades < medium.shadowCascades);
    CHECK(medium.shadowCascades < high.shadowCascades);
    CHECK(low.hasPlainLight);
    CHECK(!high.hasPlainLight);
    CHECK(low.reflectionSize < high.reflectionSize);
    CHECK(!low.softShadows);
    CHECK(!medium.softShadows);
    CHECK(high.softShadows);
    CHECK(low.grass < medium.grass);
    CHECK(medium.grass < high.grass);
    CHECK(low.grassReach <= high.grassReach);
    CHECK(high.grassTufts == !high.hasPlainLight);
    CHECK(high.grassSize >= 1.0f);
    CHECK(high.grassMost > 0);
    CHECK(low.grassMost == high.grassMost);
    for (const engine::Quality& quality : { low, medium, high })
    {
        CHECK(engine::makeQuality(quality.level).level == quality.level);
        const engine::QualityLevel other =
            quality.level == engine::QualityLevel::LOW ? engine::QualityLevel::HIGH : engine::QualityLevel::LOW;
        CHECK(engine::findQualityLevel(engine::getName(quality.level), other) == quality.level);
    }
    CHECK(engine::findQualityLevel("", engine::QualityLevel::MEDIUM) == engine::QualityLevel::MEDIUM);
}

TEST_CASE("Bounced light comes by itself at high quality only, and what was asked for stays at every level")
{
    using engine::Bounces;
    using engine::QualityLevel;
    CHECK(engine::makeQuality(QualityLevel::HIGH).getRays() == engine::RayParts{ .bounces = Bounces::AUTOMATIC });
    CHECK(engine::makeQuality(QualityLevel::MEDIUM).getRays() == engine::RayParts{});
    CHECK(engine::makeQuality(QualityLevel::LOW).getRays() == engine::RayParts{});
    for (const Bounces asked : { Bounces::NONE, Bounces::QUICK, Bounces::FINE })
    {
        engine::Quality medium = engine::makeQuality(QualityLevel::MEDIUM);
        medium.rays = { .hasShadows = true, .bounces = asked };
        CHECK(medium.getRays() == medium.rays);
    }
}

TEST_CASE("Foveation is found by its name in settings files")
{
    using engine::Foveation;
    CHECK(engine::findFoveation("none", Foveation::HIGH) == Foveation::NONE);
    CHECK(engine::findFoveation("low", Foveation::HIGH) == Foveation::LOW);
    CHECK(engine::findFoveation("medium", Foveation::HIGH) == Foveation::MEDIUM);
    CHECK(engine::findFoveation("high", Foveation::NONE) == Foveation::HIGH);
    CHECK(engine::findFoveation("", Foveation::MEDIUM) == Foveation::MEDIUM);
}

TEST_CASE("The resolution drops until the graphics card keeps up, then stays put")
{
    engine::ResolutionScaler scaler;
    scaler.reset(1.0f);
    run(scaler, 1.5, 200);
    const float settled = scaler.getScale();
    CHECK(settled < 0.85f);
    CHECK(1.5f * settled * settled < 1.0f);
    run(scaler, 1.5, 400);
    const float later = scaler.getScale();
    CHECK(1.5f * later * later < 1.0f);
    run(scaler, 1.5, 2000);
    CHECK(scaler.getScale() == later);
}

TEST_CASE("The resolution goes back up once there's room, but not past the most it may be")
{
    engine::ResolutionScaler scaler;
    scaler.reset(0.85f);
    run(scaler, 3.0, 400);
    CHECK(scaler.getScale() < 0.6f);
    CHECK(scaler.getScale() >= engine::LOWEST_RESOLUTION);
    run(scaler, 0.3, 3000);
    CHECK(scaler.getScale() == 0.85f);
}

TEST_CASE("Frames that are late for another reason don't lower the resolution")
{
    engine::ResolutionScaler scaler;
    scaler.reset(1.0f);
    for (int i = 0; i < 1000; i++)
    {
        scaler.update(BUDGET * 0.4, BUDGET * 1.5, BUDGET);
    }
    CHECK(scaler.getScale() == 1.0f);
}

TEST_CASE("One long pause doesn't lower the resolution")
{
    engine::ResolutionScaler scaler;
    scaler.reset(1.0f);
    for (int i = 0; i < 100; i++)
    {
        scaler.update(BUDGET * 0.5, i == 30 ? 5.0 : BUDGET, BUDGET);
    }
    CHECK(scaler.getScale() == 1.0f);
}

TEST_CASE("Without a timer the resolution settles where frames are on time, and seldom moves after that")
{
    engine::ResolutionScaler scaler;
    scaler.reset(1.0f);
    const auto play = [&scaler](int frames)
    {
        int changes = 0;
        for (int i = 0; i < frames; i++)
        {
            const float before = scaler.getScale();
            const double needed = BUDGET * (0.4 + 0.85 * (double)(before * before));
            scaler.updateWithoutTimer(needed > BUDGET ? needed : BUDGET, BUDGET);
            changes += scaler.getScale() != before ? 1 : 0;
        }
        return changes;
    };
    (void)play(6000);
    CHECK(scaler.getScale() < 0.95f);
    CHECK(scaler.getScale() > 0.7f);
    CHECK(play(6000) <= 8);
}

TEST_CASE("Without a timer, lowering the resolution is undone when it doesn't help")
{
    engine::ResolutionScaler scaler;
    scaler.reset(1.0f);
    int lowered = 0;
    for (int i = 0; i < 3000; i++)
    {
        scaler.updateWithoutTimer(BUDGET * 1.4, BUDGET);
        lowered += scaler.getScale() < 1.0f ? 1 : 0;
    }
    CHECK(lowered > 0);
    CHECK(lowered < 100);
}

TEST_CASE("Late frames don't count while things settle")
{
    engine::ResolutionScaler scaler;
    scaler.reset(1.0f, 180);
    for (int i = 0; i < 180; i++)
    {
        scaler.updateWithoutTimer(BUDGET * 1.5, BUDGET);
    }
    for (int i = 0; i < 180; i++)
    {
        scaler.updateWithoutTimer(BUDGET, BUDGET);
    }
    CHECK(scaler.getScale() == 1.0f);
}

TEST_CASE("Views drawn into a smaller target keep their share of it, and neighbours still meet")
{
    engine::Camera3D camera{};
    camera.position = { 0.0f, 0.0f, 5.0f };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    engine::TargetHandle target{};
    target.id = 7;
    target.texture.width = 897;
    target.texture.height = 505;
    const engine::Rectangle window = { 0.0f, 0.0f, 1281.0f, 721.0f };
    const engine::View left = engine::moveView(engine::makeView(camera, { 0.0f, 0.0f, 641.0f, 721.0f }), window, target);
    const engine::View right = engine::moveView(engine::makeView(camera, { 641.0f, 0.0f, 640.0f, 721.0f }), window, target);
    CHECK(left.target.id == target.id);
    CHECK(left.area.x + left.area.width == right.area.x);
    CHECK(right.area.x + right.area.width == 897.0f);
    CHECK(left.area.height == 505.0f);
}

namespace
{
    // A headset that only says about once a second how long its card took, which is this many budgets at full resolution
    void wear(engine::ResolutionScaler& scaler, double loadAtFull, int seconds)
    {
        for (int i = 0; i < seconds; i++)
        {
            double load = 0.0;
            for (int frame = 0; frame < 60; frame++)
            {
                load = loadAtFull * (double)(scaler.getScale() * scaler.getScale());
                scaler.updateWithoutTimer(load > 1.0 ? load * BUDGET : BUDGET, BUDGET);
            }
            scaler.noteGpuTime(load * BUDGET, BUDGET);
        }
    }
}

TEST_CASE("A headset with time to spare is drawn sharper than usual, up to a limit")
{
    engine::ResolutionScaler scaler;
    scaler.reset(1.0f, 0, 1.3f);
    wear(scaler, 0.3, 30);
    CHECK(scaler.getScale() == 1.3f);
    scaler.reset(1.0f);
    wear(scaler, 0.3, 30);
    CHECK(scaler.getScale() == 1.0f);
}

TEST_CASE("Being sharper than usual is only as much as there's room for, and given up when there's none")
{
    engine::ResolutionScaler scaler;
    scaler.reset(1.0f, 0, 1.3f);
    wear(scaler, 0.8, 60);
    CHECK(scaler.getScale() == 1.0f); // Too little more to be worth it
    wear(scaler, 0.6, 60);
    const float settled = scaler.getScale();
    CHECK(settled > 1.1f);
    CHECK(0.6f * settled * settled < 1.0f);
    wear(scaler, 0.6, 600);
    CHECK(scaler.getScale() == settled);
    wear(scaler, 0.98, 10);
    CHECK(scaler.getScale() == 1.0f);
    wear(scaler, 1.5, 10);
    CHECK(scaler.getScale() < 1.0f);
}

TEST_CASE("A headset whose card has time left stays sharp, however many frames are late")
{
    engine::ResolutionScaler scaler;
    scaler.reset(1.0f, 0, 1.3f);
    float lowest = 1.0f;
    for (int i = 0; i < 100 * 60; i++)
    {
        scaler.updateWithoutTimer(i % 13 == 0 ? BUDGET * 2.0 : BUDGET, BUDGET);
        if (i % 60 == 0)
        {
            scaler.noteGpuTime(BUDGET * 0.85, BUDGET);
        }
        lowest = std::min(lowest, scaler.getScale());
    }
    CHECK(lowest == 1.0f);
}

TEST_CASE("A headset goes back to full sharpness when the card has time, even if most of its work never shrinks")
{
    engine::ResolutionScaler scaler;
    scaler.reset(1.0f);
    const auto play = [&scaler](double fixedLoad, int seconds)
    {
        for (int i = 0; i < seconds * 60; i++)
        {
            const double load = fixedLoad + 0.1 * (double)(scaler.getScale() * scaler.getScale());
            scaler.updateWithoutTimer(load > 1.0 ? load * BUDGET : BUDGET, BUDGET);
            if (i % 60 == 0)
            {
                scaler.noteGpuTime(load * BUDGET, BUDGET);
            }
        }
    };
    play(1.1, 60);
    CHECK(scaler.getScale() < 0.8f);
    play(0.75, 90);
    CHECK(scaler.getScale() == 1.0f);
}

TEST_CASE("Without a timer, one late frame now and then doesn't lower the resolution")
{
    engine::ResolutionScaler scaler;
    scaler.reset(1.0f);
    float lowest = 1.0f;
    for (int i = 0; i < 6000; i++)
    {
        scaler.updateWithoutTimer(i % 100 == 50 ? BUDGET * 2.1 : BUDGET, BUDGET);
        lowest = std::min(lowest, scaler.getScale());
    }
    CHECK(lowest == 1.0f);
}

TEST_CASE("One hitch doesn't take the extra sharpness away")
{
    engine::ResolutionScaler scaler;
    scaler.reset(1.0f, 0, 1.3f);
    wear(scaler, 0.3, 30);
    scaler.updateWithoutTimer(BUDGET * 30.0, BUDGET);
    wear(scaler, 0.3, 1);
    CHECK(scaler.getScale() == 1.3f);
}

TEST_CASE("Frames queueing up lower the resolution at once, before any is late")
{
    engine::ResolutionScaler scaler;
    scaler.reset(1.0f, 0, 1.3f);
    double lead = 1000.06;
    for (int i = 0; i < 300; i++)
    {
        scaler.updateWithoutTimer(BUDGET, BUDGET);
        scaler.noteLead(lead + (i % 3) * 0.001); // It always wavers a little
    }
    CHECK(scaler.getScale() == 1.0f);
    int frames = 0;
    while (scaler.getScale() == 1.0f && frames < 100)
    {
        lead += 0.0015;
        frames++;
        scaler.updateWithoutTimer(BUDGET, BUDGET);
        scaler.noteLead(lead);
    }
    CHECK(frames <= 8);
    const float lowered = scaler.getScale();
    CHECK(lowered > 0.8f);
    for (int i = 0; i < 300; i++)
    {
        lead = std::max(lead - 0.001, 1000.06);
        scaler.updateWithoutTimer(BUDGET, BUDGET);
        scaler.noteLead(lead);
    }
    CHECK(scaler.getScale() >= lowered); // Once is enough when it helped
}

TEST_CASE("With frames filled in, a card that's nearly full gets some room without waiting for late frames")
{
    engine::ResolutionScaler scaler;
    scaler.reset(1.0f, 0, 1.3f);
    const auto play = [&scaler](double load, int seconds)
    {
        for (int i = 0; i < seconds * 36; i++)
        {
            scaler.updateWithoutTimer(BUDGET, BUDGET);
            scaler.noteLead(0.06);
            if (i % 36 == 0)
            {
                const double scale = (double)scaler.getScale();
                scaler.noteGpuTime(load * (0.5 + 0.5 * scale * scale) * BUDGET, BUDGET);
            }
        }
    };
    play(1.08, 20);
    CHECK(scaler.getScale() < 1.0f);
    CHECK(scaler.getScale() > 0.7f);
    play(0.8, 120);
    CHECK(scaler.getScale() == 1.0f);
}

TEST_CASE("While frames stay queued up the resolution keeps going down, but one jump ahead is let be")
{
    const auto play = [](engine::ResolutionScaler& scaler, double lead, int frames)
    {
        for (int i = 0; i < frames; i++)
        {
            scaler.updateWithoutTimer(BUDGET, BUDGET);
            scaler.noteLead(lead);
        }
    };
    engine::ResolutionScaler scaler;
    scaler.reset(1.0f);
    play(scaler, 0.06, 60);
    play(scaler, 0.075, 60);
    CHECK(scaler.getScale() <= 0.75f);

    scaler.reset(1.0f);
    play(scaler, 0.06, 60);
    play(scaler, 0.066, 2);
    play(scaler, 0.0655, 6);
    CHECK(scaler.getScale() == 1.0f);
}

TEST_CASE("Starting from a lower scale goes up to the most when there's room")
{
    engine::ResolutionScaler scaler;
    scaler.reset(1.0f, 0, 1.3f);
    scaler.startFrom(0.8f);
    CHECK(scaler.getScale() == 0.8f);
    wear(scaler, 0.7, 20);
    CHECK(scaler.getScale() == 1.0f);
}

TEST_CASE("With frames filled in, going up never fills the card, even as views come and go")
{
    engine::ResolutionScaler scaler;
    scaler.reset(1.0f, 0, 1.3f);
    scaler.startFrom(0.8f);
    int changes = 0;
    double most = 0.0;
    for (int i = 0; i < 300 * 36; i++)
    {
        const float before = scaler.getScale();
        const double view = 0.97 + 0.03 * std::sin((double)i / 200.0);
        const double load = view * (0.5 + 0.5 * (double)(before * before));
        scaler.updateWithoutTimer(BUDGET, BUDGET);
        scaler.noteLead(0.06);
        if (i % 36 == 0)
        {
            scaler.noteGpuTime(load * BUDGET, BUDGET);
        }
        changes += scaler.getScale() != before ? 1 : 0;
        most = std::max(most, load);
    }
    CHECK(most < 0.95);
    CHECK(changes <= 4);
    CHECK(scaler.getScale() >= 0.8f);
}
