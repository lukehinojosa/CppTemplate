#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <numbers>
#include <numeric>
#include <vector>

#include <cyclone/cyclone.h>

#include <engine/Conversions.h>
#include <engine/Effects.h>
#include <engine/FollowCamera.h>
#include <engine/Gizmos.h>
#include <engine/PhysicsGizmos.h>
#include <engine/SoundField.h>

using namespace engine;

namespace
{
    constexpr int RATE = 48000;

    std::shared_ptr<const SoundField::Samples> makeHum(float hertz, float seconds)
    {
        std::shared_ptr<SoundField::Samples> pSamples = std::make_shared<SoundField::Samples>();
        pSamples->sampleRate = RATE;
        pSamples->values.resize((std::size_t)(seconds * (float)RATE));
        for (std::size_t i = 0; i < pSamples->values.size(); i++)
        {
            pSamples->values[i] = 0.5f * std::sin(2.0f * std::numbers::pi_v<float> * hertz * (float)i / (float)RATE);
        }
        return pSamples;
    }

    struct Loudness
    {
        float left = 0.0f;
        float right = 0.0f;
    };

    // How loud each ear is over a tenth of a second
    Loudness listen(SoundField& field)
    {
        std::vector<float> out((std::size_t)RATE / 10 * 2);
        field.update();
        field.mix(out.data(), (unsigned int)out.size() / 2, RATE);
        Loudness heard;
        for (std::size_t i = 0; i < out.size(); i += 2)
        {
            heard.left += out[i] * out[i];
            heard.right += out[i + 1] * out[i + 1];
        }
        const float count = (float)out.size() / 2.0f;
        return { std::sqrt(heard.left / count), std::sqrt(heard.right / count) };
    }

    PlacedSound makeLoop(Vector3 position)
    {
        PlacedSound sound;
        sound.position = position;
        sound.playback = Playback::LOOP;
        return sound;
    }
}

TEST_CASE("A placed sound is louder in the nearer ear, and the same in both from in front")
{
    SoundField field;
    field.setListener({ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f });
    const SoundHandle handle = field.start(makeHum(440.0f, 1.0f), makeLoop({ 2.0f, 0.0f, 0.0f }));
    REQUIRE(handle.id != 0u);
    listen(field);
    const Loudness right = listen(field);
    CHECK(right.right > right.left * 1.5f);
    CHECK(right.left > 0.01f);

    field.move(handle, { 0.0f, 0.0f, -2.0f });
    listen(field);
    const Loudness front = listen(field);
    CHECK(front.left == doctest::Approx(front.right).epsilon(0.02));

    // Turned to face it from the other side, it's at their left
    field.setListener({ 0.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f });
    listen(field);
    const Loudness turned = listen(field);
    CHECK(turned.left > turned.right * 1.5f);
}

TEST_CASE("A placed sound fades with distance to nothing, and is dulled by something in the way")
{
    SoundField field;
    const SoundHandle handle = field.start(makeHum(3000.0f, 1.0f), makeLoop({ 0.0f, 0.0f, -1.0f }));
    float last = 1.0f;
    for (const float away : { 2.0f, 4.0f, 8.0f, 16.0f, 32.0f })
    {
        field.move(handle, { 0.0f, 0.0f, -away });
        listen(field);
        const float now = listen(field).left;
        CHECK(now < last * 0.7f);
        CHECK(now > 0.0f);
        last = now;
    }
    field.move(handle, { 0.0f, 0.0f, -60.0f });
    listen(field);
    CHECK(listen(field).left < 0.0001f);

    field.move(handle, { 0.0f, 0.0f, -2.0f });
    listen(field);
    const float open = listen(field).left;
    field.setMuffled(handle, 1.0f);
    listen(field);
    CHECK(listen(field).left < open * 0.25f);
}

TEST_CASE("Placed sounds end by themselves, can be stopped without a click, and give their voices back")
{
    SoundField field;
    PlacedSound once;
    once.position = { 0.0f, 0.0f, -1.0f };
    const std::shared_ptr<const SoundField::Samples> pHum = makeHum(200.0f, 0.05f);
    const SoundHandle handle = field.start(pHum, once);
    CHECK(field.isPlaying(handle));
    listen(field);
    CHECK_FALSE(field.isPlaying(handle));

    for (std::size_t i = 0; i < SoundField::MOST_VOICES * 3; i++)
    {
        CHECK(field.start(pHum, once).id != 0u);
        listen(field);
        field.update();
    }
    CHECK(pHum.use_count() == 1);

    const SoundHandle loop = field.start(makeHum(200.0f, 1.0f), makeLoop({ 0.0f, 0.0f, -1.0f }));
    listen(field);
    field.stop(loop);
    std::vector<float> out(2048);
    field.mix(out.data(), 1024, RATE);
    float biggestJump = 0.0f;
    for (std::size_t i = 2; i < out.size(); i += 2)
    {
        biggestJump = std::max(biggestJump, std::abs(out[i] - out[i - 2]));
    }
    CHECK(biggestJump < 0.05f);
    CHECK(std::abs(out[out.size() - 2]) < 0.01f);
    CHECK(field.countPlaying() == 0u);
    // Too far off to hear
    once.position = { 0.0f, 0.0f, -100.0f };
    CHECK(field.start(pHum, once).id == 0u);
}

TEST_CASE("Many loud placed sounds at once never go past full volume")
{
    SoundField field;
    for (int i = 0; i < 20; i++)
    {
        CHECK(field.start(makeHum(100.0f + (float)i, 1.0f), makeLoop({ 0.0f, 0.0f, -1.0f })).id != 0u);
    }
    std::vector<float> out(9600);
    field.mix(out.data(), 4800, RATE);
    CHECK(std::all_of(out.begin(), out.end(), [](float value) { return std::abs(value) <= 1.0f; }));
}

TEST_CASE("Effects give out particles, which land on the floor and are gone in the end")
{
    Effects effects;
    effects.setFloor([](Vector3) { return 1.0f; });
    ParticleSettings drops;
    drops.burst = 50;
    drops.life = { 1.0f, 2.0f };
    drops.lift = -10.0f;
    drops.bounce = 0.3f;
    effects.addEffect("drops", { drops });
    effects.play("drops", { 3.0f, 2.0f, 0.0f });
    float lowest = 100.0f;
    for (int i = 0; i < 130; i++)
    {
        effects.update(1.0f / 60.0f);
        if (i == 5)
        {
            CHECK(effects.countParticles() == 50u);
        }
        for (std::size_t n = 0; n < effects.countParticles(); n++)
        {
            lowest = std::min(lowest, effects.getParticle(n).y);
        }
    }
    CHECK(lowest >= 1.0f);
    CHECK(lowest < 1.01f);
    CHECK(effects.countParticles() == 0u);
}

TEST_CASE("A lasting effect gives out as many particles at any frame rate, along the whole way it moves")
{
    for (const int rate : { 30, 144 })
    {
        Effects effects;
        ParticleSettings trail;
        trail.rate = 100.0f;
        trail.life = { 5.0f, 5.0f };
        trail.speed = {};
        effects.addEffect("trail", { trail });
        const EffectHandle handle = effects.start("trail", { 0.0f, 0.0f, 0.0f });
        for (int i = 1; i <= rate; i++)
        {
            effects.move(handle, { 10.0f * (float)i / (float)rate, 0.0f, 0.0f });
            effects.update(1.0f / (float)rate);
        }
        CHECK(std::abs((int)effects.countParticles() - 100) <= 1);
        std::vector<float> places;
        for (std::size_t i = 0; i < effects.countParticles(); i++)
        {
            places.push_back(effects.getParticle(i).x);
        }
        std::sort(places.begin(), places.end());
        float widestGap = 0.0f;
        for (std::size_t i = 1; i < places.size(); i++)
        {
            widestGap = std::max(widestGap, places[i] - places[i - 1]);
        }
        CHECK(widestGap < 0.25f);
        effects.stop(handle);
        effects.update(0.1f);
        CHECK(std::abs((int)effects.countParticles() - 100) <= 1);
    }
}

TEST_CASE("There are never more particles than asked for")
{
    Effects effects(100);
    for (int i = 0; i < 20; i++)
    {
        effects.play("explosion", {});
    }
    effects.update(0.01f);
    CHECK(effects.countParticles() == 100u);
}

TEST_CASE("Gizmos last as long as asked, and those from a fixed step stay until the next one")
{
    Gizmos gizmos;
    gizmos.line({}, { 1.0f, 0.0f, 0.0f }, RED);
    CHECK(gizmos.countLines() == 0u);
    gizmos.setShown(true);
    gizmos.line({}, { 1.0f, 0.0f, 0.0f }, RED);
    GizmoStyle lasting;
    lasting.seconds = 0.5f;
    gizmos.line({}, { 1.0f, 0.0f, 0.0f }, RED, lasting);
    CHECK(gizmos.countLines() == 2u);
    gizmos.beginFrame(0.1);
    CHECK(gizmos.countLines() == 1u);
    gizmos.beginFrame(0.5);
    CHECK(gizmos.countLines() == 0u);

    gizmos.beginStep();
    gizmos.line({}, { 1.0f, 0.0f, 0.0f }, RED);
    gizmos.endSteps();
    gizmos.beginFrame(0.01);
    gizmos.beginFrame(0.01);
    CHECK(gizmos.countLines() == 1u);
    gizmos.beginStep();
    CHECK(gizmos.countLines() == 0u);
    gizmos.endSteps();

    gizmos.box(Box{ { -1.0f, -1.0f, -1.0f }, { 1.0f, 1.0f, 1.0f } }, GREEN);
    CHECK(gizmos.countLines() == 12u);
}

TEST_CASE("The follow camera stays out of walls and comes back out past them")
{
    cyclone::World world;
    cyclone::BoxCollider wall(cyclone::Vector3(5, 5, (cyclone::real)0.5));
    wall.offset.setOrientationAndPos(cyclone::Quaternion(1, 0, 0, 0), cyclone::Vector3(0, 0, 3));
    world.colliders.push_back(&wall);
    world.updateColliders();
    FollowCamera follow;
    follow.shoulder = 0.0f;
    follow.pitch = 0.0f;
    Camera3D camera{};
    follow.update(camera, {}, 0.016f, world, {});
    CHECK(camera.position.z == doctest::Approx(2.5f - follow.radius).epsilon(0.01));
    CHECK(camera.target.z < camera.position.z);

    follow.look({ std::numbers::pi_v<float>, 0.0f });
    for (int i = 0; i < 200; i++)
    {
        follow.update(camera, {}, 0.016f, world, {});
    }
    CHECK(camera.position.z == doctest::Approx(-follow.distance).epsilon(0.01));
    // Forward on the stick goes the way it looks
    const Vector3 walk = follow.getWalk({ 0.0f, -1.0f });
    CHECK(walk.z == doctest::Approx(1.0f));
    const Vector3 right = follow.getWalk({ 1.0f, 0.0f });
    CHECK(right.x == doctest::Approx(-1.0f));
}

TEST_CASE("Each group of sounds has a volume of its own")
{
    SoundField field;
    PlacedSound voice = makeLoop({ 0.0f, 0.0f, -1.0f });
    voice.group = SoundGroup::VOICES;
    CHECK(field.start(makeHum(440.0f, 1.0f), voice).id != 0u);
    std::array<float, SOUND_GROUPS> levels = { 1.0f, 1.0f, 1.0f, 1.0f };
    levels[(std::size_t)SoundGroup::EFFECTS] = 0.0f;
    field.setLevels(levels);
    listen(field);
    CHECK(listen(field).left > 0.1f);
    levels[(std::size_t)SoundGroup::VOICES] = 0.0f;
    field.setLevels(levels);
    listen(field);
    CHECK(listen(field).left < 1e-6f);
}

namespace
{
    void addWall(SoundField& field, Vector3 middle, acoustics::Vec3 size, acoustics::Material material)
    {
        acoustics::Solid solid;
        solid.pShape = acoustics::makeBoxShape(size);
        solid.material = material;
        solid.place.position = { middle.x, middle.y, middle.z };
        (void)field.getSpace().getScene().add(solid); // It never moves
    }

    // A click, and how loud each ear is over each hundredth of a second after it
    std::vector<Loudness> clap(SoundField& field, Vector3 position)
    {
        std::shared_ptr<SoundField::Samples> pSamples = std::make_shared<SoundField::Samples>();
        pSamples->sampleRate = RATE;
        pSamples->values.resize(96, 0.9f);
        PlacedSound sound;
        sound.position = position;
        sound.silentPast = 400.0f;
        CHECK(field.start(pSamples, sound).id != 0u);
        field.update(0.0f);
        field.getSpace().finish();
        field.update(0.0f);
        std::vector<Loudness> heard(60);
        std::vector<float> out((std::size_t)RATE / 100 * 2);
        for (Loudness& each : heard)
        {
            field.mix(out.data(), (unsigned int)out.size() / 2, RATE);
            for (std::size_t i = 0; i < out.size(); i += 2)
            {
                each.left += out[i] * out[i];
                each.right += out[i + 1] * out[i + 1];
            }
        }
        return heard;
    }
}

TEST_CASE("A cliff to one side gives back one echo, in time and louder in that ear")
{
    SoundField field;
    field.setListener({ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f });
    addWall(field, { 35.3f, 0.0f, 0.0f }, { 2.0f, 60.0f, 60.0f }, acoustics::Material::STONE); // 0.2 s there and back
    const std::vector<Loudness> heard = clap(field, { 0.0f, 0.0f, -1.0f });
    CHECK(heard[0].left > 0.0f);
    float quiet = 0.0f;
    for (std::size_t i = 4; i < 18; i++)
    {
        quiet = std::max(quiet, heard[i].right);
    }
    const float echo = heard[19].right + heard[20].right;
    CHECK(echo > quiet * 10.0f);
    CHECK(echo > (heard[19].left + heard[20].left) * 1.5f);
}

TEST_CASE("The same clap rings on in a hall and not in the open, and a wall holds it back")
{
    SoundField open;
    SoundField hall;
    for (const float side : { -1.0f, 1.0f })
    {
        addWall(hall, { side * 10.5f, 0.0f, 0.0f }, { 1.0f, 12.0f, 32.0f }, acoustics::Material::STONE);
        addWall(hall, { 0.0f, side * 5.5f, 0.0f }, { 22.0f, 1.0f, 32.0f }, acoustics::Material::STONE);
        addWall(hall, { 0.0f, 0.0f, side * 15.5f }, { 22.0f, 12.0f, 1.0f }, acoustics::Material::STONE);
    }
    const auto measure = [](const std::vector<Loudness>& heard)
    {
        return std::accumulate(heard.begin() + 30, heard.end(), 0.0f, [](float sum, const Loudness& each) { return sum + each.left + each.right; });
    };
    CHECK(measure(clap(open, { 0.0f, 0.0f, -4.0f })) < 1e-6f);
    CHECK(measure(clap(hall, { 0.0f, 0.0f, -4.0f })) > 0.01f);

    SoundField shut;
    addWall(shut, { 0.0f, 0.0f, -2.0f }, { 60.0f, 60.0f, 0.3f }, acoustics::Material::STONE);
    const auto measureStart = [](const std::vector<Loudness>& heard) { return heard[0].left + heard[1].left + heard[2].left; };
    CHECK(measureStart(clap(shut, { 0.0f, 0.0f, -4.0f })) < measureStart(clap(open, { 0.0f, 0.0f, -4.0f })) * 0.01f);
}

TEST_CASE("A sound from far away arrives late, unless that's turned off")
{
    for (const bool hasTravelTime : { true, false })
    {
        SoundField field;
        field.setTravelTime(hasTravelTime);
        const std::vector<Loudness> heard = clap(field, { 0.0f, 0.0f, -102.9f }); // 0.3 s
        const auto loudest = std::max_element(heard.begin(), heard.end(), [](const Loudness& a, const Loudness& b) { return a.left < b.left; });
        const int at = (int)(loudest - heard.begin());
        CHECK(std::abs(at - (hasTravelTime ? 30 : 0)) <= 1);
    }
}

TEST_CASE("Moving where numbers start isn't heard, and takes particles along")
{
    const Vector3 by = { 1280.0f, 64.0f, -640.0f };
    engine::Effects effects;
    effects.addEffect("drops", { ParticleSettings{ .burst = 5 } });
    effects.play("drops", { 1.0f, 2.0f, 3.0f });
    effects.update(0.05f);
    REQUIRE(effects.countParticles() > 0);
    const Vector3 before = effects.getParticle(0);
    effects.moveOrigin(by);
    CHECK(distance(effects.getParticle(0), before - by) < 0.001f);

    SoundField still;
    SoundField moved;
    for (SoundField* pField : { &still, &moved })
    {
        pField->setListener({ 2.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f });
        REQUIRE(pField->start(makeHum(220.0f, 1.0f), makeLoop({ 12.0f, 0.0f, -3.0f })).id != 0u);
    }
    std::vector<float> one(1600);
    std::vector<float> other(1600);
    for (int i = 0; i < 60; i++)
    {
        if (i == 30)
        {
            moved.moveOrigin(by);
            moved.setListener(Vector3{ 2.0f, 0.0f, 0.0f } - by, { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f });
        }
        still.update();
        moved.update();
        still.mix(one.data(), 800, RATE);
        moved.mix(other.data(), 800, RATE);
        CHECK(std::equal(one.begin(), one.end(), other.begin(), [](float a, float b) { return std::abs(a - b) < 0.002f; }));
    }
}

TEST_CASE("What comes closer sounds higher, and being suddenly elsewhere doesn't screech")
{
    SoundField field;
    PlacedSound sound = makeLoop({ 0.0f, 0.0f, -120.0f });
    sound.silentPast = 4000.0f;
    sound.fullWithin = 100.0f;
    const SoundHandle handle = field.start(makeHum(400.0f, 1.0f), sound);
    std::vector<float> out((std::size_t)RATE / 60 * 2);
    float before = 0.0f;
    // How many times it crosses the middle going up, each second
    const auto count = [&field, &out, &before, handle](float speed, float from)
    {
        int crossings = 0;
        for (int i = 0; i < 90; i++)
        {
            field.move(handle, { 0.0f, 0.0f, from + speed * (float)i / 60.0f });
            field.update(1.0f / 60.0f);
            field.mix(out.data(), (unsigned int)out.size() / 2, RATE);
            for (std::size_t f = 0; f < out.size() && i >= 30; f += 2)
            {
                crossings += before < 0.0f && out[f] >= 0.0f ? 1 : 0;
                before = out[f];
            }
        }
        return (float)crossings;
    };
    CHECK(count(0.0f, -120.0f) == doctest::Approx(400.0f).epsilon(0.01));
    CHECK(count(34.3f, -120.0f) == doctest::Approx(440.0f).epsilon(0.01));
    CHECK(count(-34.3f, -68.5f) == doctest::Approx(360.0f).epsilon(0.01));
    // Far off all at once: no step from one moment to the next is much larger than the hum's own
    (void)count(0.0f, -120.0f);
    float largest = 0.0f;
    for (int i = 0; i < 20; i++)
    {
        field.move(handle, { 0.0f, 0.0f, -30.0f });
        field.update(1.0f / 60.0f);
        field.mix(out.data(), (unsigned int)out.size() / 2, RATE);
        for (std::size_t f = 0; f < out.size(); f += 2)
        {
            largest = std::max(largest, std::abs(out[f] - before));
            before = out[f];
        }
    }
    CHECK(largest < 2.0f * std::numbers::pi_v<float> * 400.0f / (float)RATE * 1.1f);
}

namespace
{
    // How far a tone strays from its pitch: the share of its loudness that isn't within so many hertz of it
    float findStray(const std::vector<float>& heard, float hertz, float within)
    {
        double near = 0.0;
        double all = 0.0;
        for (const float value : heard)
        {
            all += (double)value * (double)value;
        }
        const double size = (double)heard.size();
        const double step = (double)RATE / size;
        for (int k = 0; (double)k * step <= within * 2.0 + 0.001; k++)
        {
            const double at = hertz - within + (double)k * step;
            double across = 0.0;
            double up = 0.0;
            for (std::size_t i = 0; i < heard.size(); i++)
            {
                const double angle = 2.0 * std::numbers::pi * at * (double)i / (double)RATE;
                across += (double)heard[i] * std::cos(angle);
                up += (double)heard[i] * std::sin(angle);
            }
            near += (across * across + up * up) * 2.0 / size;
        }
        return (float)std::max(1.0 - near / std::max(all, 1e-30), 0.0);
    }

    // A long room with a wall part of the way across, so it has a near side and a far one
    void addLongRoom(SoundField& field)
    {
        const acoustics::Material wood = acoustics::Material::WOOD; // It soon stops ringing
        for (const float side : { -1.0f, 1.0f })
        {
            addWall(field, { side * 5.5f, 0.0f, 0.0f }, { 1.0f, 8.0f, 62.0f }, wood);
            addWall(field, { 0.0f, side * 3.5f, 0.0f }, { 12.0f, 1.0f, 62.0f }, wood);
            addWall(field, { 0.0f, 0.0f, side * 30.5f }, { 12.0f, 8.0f, 1.0f }, wood);
        }
        addWall(field, { -1.5f, 0.0f, 5.0f }, { 7.0f, 6.0f, 0.4f }, wood);
    }
}

TEST_CASE("A steady tone stays in tune near and far, standing still and running")
{
    for (const float from : { 24.0f, 8.0f, 0.0f, -10.0f, -20.0f })
    {
        for (const float speed : { 0.0f, -3.0f, -7.0f })
        {
            for (const float doppler : { 1.0f, 0.0f })
            {
                SoundField field;
                field.setDoppler(doppler);
                addLongRoom(field);
                PlacedSound sound = makeLoop({ -2.0f, 0.0f, 25.0f });
                sound.silentPast = 200.0f;
                sound.volume = 0.1f; // Well below where the mix is eased down, which adds overtones
                CHECK(field.start(makeHum(1000.0f, 1.0f), sound).id != 0u);
                std::vector<float> out((std::size_t)RATE / 60 * 2);
                std::vector<float> heard;
                for (int i = 0; i < 300; i++)
                {
                    field.setListener({ -1.0f, 0.0f, from + speed * (float)std::max(i - 240, 0) / 60.0f }, { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f });
                    field.update(1.0f / 60.0f);
                    field.getSpace().finish();
                    // In uneven pieces, as devices ask for them without minding the frames
                    const unsigned int part = 200 + (unsigned int)(i * 37 % 400);
                    field.mix(out.data(), part, RATE);
                    field.mix(out.data() + (std::size_t)part * 2, (unsigned int)out.size() / 2 - part, RATE);
                    for (std::size_t f = 0; f < out.size() && i >= 240; f += 2)
                    {
                        heard.push_back(out[f]);
                    }
                }
                // Moving bends what comes from ahead and from behind by this much, and changes how loud each is
                const float bent = doppler * 1000.0f * std::abs(speed) / acoustics::SOUND_SPEED;
                const float stray = findStray(heard, 1000.0f, 5.0f + bent * 1.2f);
                CAPTURE(from);
                CAPTURE(speed);
                CAPTURE(doppler);
                CHECK(stray < (speed == 0.0f ? 0.002f : 0.03f));
            }
        }
    }
}

TEST_CASE("Two cliffs give a clap back again and again, with nothing drowning it out")
{
    for (const float lift : { 0.0f, 0.5f })
    {
        SoundField field;
        field.setBounces(lift);
        addWall(field, { 0.0f, -0.5f, 0.0f }, { 240.0f, 1.0f, 240.0f }, acoustics::Material::EARTH);
        addWall(field, { -20.0f, 14.0f, 0.0f }, { 6.0f, 30.0f, 80.0f }, acoustics::Material::STONE);
        addWall(field, { 29.0f, 14.0f, 0.0f }, { 6.0f, 30.0f, 80.0f }, acoustics::Material::STONE);
        field.setListener({ 0.0f, 1.7f, 0.0f }, { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f });
        PlacedSound sound;
        sound.position = { 0.0f, 1.3f, -0.5f };
        sound.silentPast = 160.0f;
        const std::shared_ptr<SoundVoice::Samples> pClap = std::make_shared<SoundVoice::Samples>();
        pClap->sampleRate = RATE;
        pClap->values.assign((std::size_t)RATE / 250, 0.5f);
        CHECK(field.start(pClap, sound).id != 0u);
        std::vector<float> out((std::size_t)RATE / 100 * 2);
        std::vector<float> loudest;
        for (int i = 0; i < 45; i++)
        {
            field.update(0.01f);
            field.getSpace().finish();
            field.mix(out.data(), (unsigned int)out.size() / 2, RATE);
            loudest.push_back(std::abs(*std::max_element(out.begin(), out.end(), [](float a, float b) { return std::abs(a) < std::abs(b); })));
        }
        const auto findLoudest = [&loudest](int from, int to) { return *std::max_element(loudest.begin() + from, loudest.begin() + to); };
        const float first = findLoudest(8, 12); // Off the near cliff, then the far one, then both
        const float second = findLoudest(13, 17);
        const float both = findLoudest(23, 27);
        CAPTURE(lift);
        CHECK(first > second);
        CHECK(second > both);
        CHECK(both > 0.0f);
        CHECK(first > findLoudest(3, 8) * 4.0f);
        CHECK(first > findLoudest(18, 22) * 2.5f); // Between them it's nearly quiet
        CHECK(first < (lift > 0.0f ? 0.3f : 0.06f) * findLoudest(0, 3));
        CHECK(first > (lift > 0.0f ? 0.08f : 0.01f) * findLoudest(0, 3));
    }
}

TEST_CASE("A wide sound keeps its sides apart, and any other is one spot")
{
    const auto play = [](bool isWide)
    {
        std::shared_ptr<SoundField::Samples> pSamples = std::make_shared<SoundField::Samples>();
        pSamples->sampleRate = RATE;
        pSamples->values.resize((std::size_t)RATE);
        for (std::size_t i = 0; i < pSamples->values.size(); i++)
        {
            pSamples->values[i] = 0.25f * std::sin(2.0f * std::numbers::pi_v<float> * 440.0f * (float)i / (float)RATE);
        }
        pSamples->side = pSamples->values; // Only on the left
        SoundField field;
        field.setFlat(10.0f);
        PlacedSound placed = makeLoop({});
        placed.isWide = isWide;
        REQUIRE(field.start(pSamples, placed).id != 0);
        listen(field);
        return listen(field);
    };
    const Loudness wide = play(true);
    CHECK(wide.left > 0.1f);
    CHECK(wide.right < 0.001f);
    const Loudness spot = play(false);
    CHECK(spot.left == doctest::Approx(spot.right));
    CHECK(spot.left == doctest::Approx(wide.left * 0.5f).epsilon(0.03));
}

TEST_CASE("From the side, sounds slide between the ears and fade evenly")
{
    SoundField field;
    field.setFlat(10.0f, 2.0f);
    PlacedSound placed = makeLoop({ 5.0f, 0.0f, 0.0f });
    placed.fullWithin = 10.0f;
    placed.silentPast = 30.0f;
    const SoundHandle handle = field.start(makeHum(440.0f, 1.0f), placed);
    listen(field);
    const Loudness aside = listen(field);
    CHECK(aside.left == doctest::Approx(aside.right * 0.5f).epsilon(0.03));

    field.move(handle, { 0.0f, 20.0f, 0.0f });
    listen(field);
    CHECK(listen(field).left == doctest::Approx(aside.right * 0.25f).epsilon(0.03));
    field.move(handle, { 0.0f, 31.0f, 0.0f });
    listen(field);
    CHECK(listen(field).left < 0.001f);
}
