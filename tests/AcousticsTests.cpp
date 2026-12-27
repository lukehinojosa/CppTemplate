#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>
#include <vector>

#include <acoustics/EchoReader.h>
#include <acoustics/Picture.h>
#include <acoustics/Reverb.h>
#include <acoustics/Scene.h>
#include <acoustics/Space.h>

using acoustics::Bands;
using acoustics::EchoReader;
using acoustics::Heard;
using acoustics::Material;
using acoustics::Picture;
using acoustics::Scene;
using acoustics::Vec3;

namespace
{
    void addBox(Scene& scene, Vec3 middle, Vec3 size, Material material)
    {
        scene.add({ acoustics::makeBoxShape(size), material, { middle }, true });
    }

    // A closed room around the origin
    Scene makeRoom(Vec3 size, Material material)
    {
        Scene scene;
        addBox(scene, { size.x * 0.5f + 0.5f, 0.0f, 0.0f }, { 1.0f, size.y + 2.0f, size.z + 2.0f }, material);
        addBox(scene, { -size.x * 0.5f - 0.5f, 0.0f, 0.0f }, { 1.0f, size.y + 2.0f, size.z + 2.0f }, material);
        addBox(scene, { 0.0f, size.y * 0.5f + 0.5f, 0.0f }, { size.x + 2.0f, 1.0f, size.z + 2.0f }, material);
        addBox(scene, { 0.0f, -size.y * 0.5f - 0.5f, 0.0f }, { size.x + 2.0f, 1.0f, size.z + 2.0f }, material);
        addBox(scene, { 0.0f, 0.0f, size.z * 0.5f + 0.5f }, { size.x + 2.0f, size.y + 2.0f, 1.0f }, material);
        addBox(scene, { 0.0f, 0.0f, -size.z * 0.5f - 0.5f }, { size.x + 2.0f, size.y + 2.0f, 1.0f }, material);
        return scene;
    }

    Picture trace(const Scene& scene, Vec3 ears, Vec3 source, int rays, unsigned int seed)
    {
        Picture picture;
        picture.request.ears = ears;
        CHECK(picture.request.sources.push({ 1, source }));
        picture.request.rays = rays;
        picture.request.seed = seed;
        picture.fit();
        acoustics::traceColumns(scene, picture, 0, rays);
        return picture;
    }

    float toDecibels(float energy)
    {
        return 10.0f * std::log10(std::max(energy, 1e-12f));
    }

    // How far values stray from their average, in decibels
    float findWaver(const std::vector<float>& values)
    {
        float sum = 0.0f;
        for (const float value : values)
        {
            sum += toDecibels(value);
        }
        const float middle = sum / (float)values.size();
        float off = 0.0f;
        for (const float value : values)
        {
            off += (toDecibels(value) - middle) * (toDecibels(value) - middle);
        }
        return std::sqrt(off / (float)values.size());
    }
}

TEST_CASE("Echoes in a closed room last as long and are as loud as acoustics says")
{
    const Vec3 size = { 10.0f, 4.0f, 8.0f };
    const float walls = 2.0f * (size.x * size.y + size.y * size.z + size.z * size.x);
    const float volume = size.x * size.y * size.z;
    for (const Material material : { Material::STONE, Material::PLASTER, Material::CLOTH })
    {
        const float allowed = material == Material::CLOTH ? 3.0f : 1.5f; // The formula is for rooms that keep most of a sound
        CAPTURE(acoustics::getName(material));
        EchoReader reader;
        const Picture picture = trace(makeRoom(size, material), { 2.0f, 0.2f, 1.0f }, { -2.5f, -0.5f, -2.0f }, 4096, 7);
        reader.read(picture, 0.05f);
        const Heard* pHeard = reader.find(1);
        REQUIRE(pHeard != nullptr);
        for (std::size_t band = 0; band < acoustics::BANDS; band++)
        {
            CAPTURE(band);
            const float taken = 1.0f - acoustics::getFeel(material).kept[band];
            // Norris and Eyring's formula, with what the air takes
            const float seconds = 24.0f * std::log(10.0f) / acoustics::SOUND_SPEED * volume /
                                  (-walls * std::log(1.0f - taken) + 4.0f * acoustics::AIR_TAKES[band] * volume);
            CHECK(reader.getRoom().seconds[band] == doctest::Approx(seconds).epsilon(0.15));
            float energy = pHeard->late[band];
            for (const acoustics::Mirror& mirror : pHeard->mirrors)
            {
                energy += mirror.energy[band];
            }
            const float lost = taken + (1.0f - taken) * acoustics::AIR_TAKES[band] * 4.0f * volume / walls;
            const float expected = 16.0f * std::numbers::pi_v<float> * (1.0f - lost) / (walls * lost);
            CHECK(std::abs(toDecibels(energy) - toDecibels(expected)) < allowed);
        }
        CHECK(reader.getRoom().openness == 0.0f);
    }
}

TEST_CASE("A cliff gives one echo, from where the sound would be in a mirror")
{
    Scene scene;
    addBox(scene, { 0.0f, 0.0f, -50.5f }, { 200.0f, 200.0f, 1.0f }, Material::STONE);
    EchoReader reader;
    reader.read(trace(scene, {}, { 2.0f, 0.0f, -1.0f }, 256, 3), 0.05f);
    const Heard* pHeard = reader.find(1);
    REQUIRE(pHeard != nullptr);
    CHECK(pHeard->mirrors[0].id != 0);
    CHECK(pHeard->mirrors[0].from.z == doctest::Approx(-99.0f).epsilon(0.001));
    CHECK(pHeard->mirrors[0].from.x == doctest::Approx(2.0f).epsilon(0.01));
    CHECK(std::all_of(pHeard->mirrors.begin() + 1, pHeard->mirrors.end(), [](const acoustics::Mirror& mirror) { return mirror.id == 0; }));
    CHECK(reader.getRoom().openness > 0.4f);
    // It comes back 98 metres later than the sound itself, which is 285 ms
    const auto loudest = std::max_element(reader.getRoom().graph.begin(), reader.getRoom().graph.end());
    const float seconds = (float)(loudest - reader.getRoom().graph.begin()) * acoustics::GRAPH_STEP;
    CHECK(seconds == doctest::Approx(0.281f).epsilon(0.03));
}

TEST_CASE("Out in the open there's nothing but the sound itself")
{
    Scene scene;
    addBox(scene, { 0.0f, -2.0f, 0.0f }, { 100.0f, 1.0f, 100.0f }, Material::EARTH);
    EchoReader reader;
    reader.read(trace(scene, {}, { 5.0f, 0.0f, 0.0f }, 1024, 3), 0.05f);
    const Heard* pHeard = reader.find(1);
    REQUIRE(pHeard != nullptr);
    CHECK(reader.getRoom().seconds[1] < 0.3f);
    CHECK(toDecibels(pHeard->late[2]) < toDecibels(1.0f / 25.0f) - 6.0f);
    const acoustics::Direct direct = acoustics::findDirect(scene, {}, { 5.0f, 0.0f, 0.0f }, {}, 1);
    CHECK(direct.left[0] == 1.0f);
    CHECK(direct.from.x == 5.0f);
}

TEST_CASE("Behind a wall a sound is duller and comes from the doorway")
{
    Scene scene;
    const Vec3 ears = { 0.0f, 0.0f, 3.0f };
    const Vec3 source = { 0.0f, 0.0f, -3.0f };
    // Open only between 4 and 5 metres to the right
    addBox(scene, { -48.0f, 0.0f, 0.0f }, { 104.0f, 60.0f, 0.2f }, Material::STONE);
    addBox(scene, { 55.0f, 0.0f, 0.0f }, { 100.0f, 60.0f, 0.2f }, Material::STONE);
    acoustics::Direct direct;
    for (unsigned int seed = 1; seed < 12; seed++)
    {
        direct = acoustics::findDirect(scene, ears, source, direct, seed);
    }
    CHECK(direct.hasOpening);
    CHECK(direct.opening.x == doctest::Approx(4.1f).epsilon(0.1));
    CHECK(direct.from.x > 3.0f);
    CHECK(direct.left[0] < 0.2f);
    CHECK(direct.left[0] > direct.left[1]);
    CHECK(direct.left[1] > direct.left[2]);

    SUBCASE("and through the wall once the door is shut")
    {
        const std::size_t door = scene.add({ acoustics::makeBoxShape({ 1.0f, 60.0f, 0.1f }), Material::WOOD, { { 4.5f, 0.0f, 0.0f } }, true });
        const acoustics::Direct shut = acoustics::findDirect(scene, ears, source, direct, 3);
        CHECK(!shut.hasOpening);
        CHECK(toDecibels(shut.left[1]) < toDecibels(direct.left[1]) - 20.0f);
        scene.setOn(door, false);
        CHECK(acoustics::findDirect(scene, ears, source, direct, 3).hasOpening);
        scene.setOn(door, true);
        scene.move(door, { { 4.5f, 100.0f, 0.0f } });
        CHECK(acoustics::findDirect(scene, ears, source, direct, 3).hasOpening);
    }
}

TEST_CASE("Going behind a corner fades a sound bit by bit")
{
    Scene scene;
    addBox(scene, { -10.0f, 0.0f, 0.0f }, { 20.0f, 40.0f, 0.2f }, Material::STONE);
    float before = -1.0f;
    float largest = 0.0f;
    for (int i = 0; i < 80; i++)
    {
        const Vec3 ears = { 2.0f - (float)i * 0.05f, 0.0f, 2.0f };
        const float left = std::sqrt(acoustics::findDirect(scene, ears, { 0.4f, 0.0f, -4.0f }, {}, 5).left[1]);
        largest = before >= 0.0f ? std::max(largest, std::abs(left - before)) : largest;
        before = left;
    }
    CHECK(before < 0.5f);
    CHECK(largest < 0.25f);
}

TEST_CASE("Blending pictures stops the echo wavering")
{
    const Scene scene = makeRoom({ 10.0f, 4.0f, 8.0f }, Material::PLASTER);
    std::vector<float> wavers;
    for (const int rays : { 48, 192, 1024 })
    {
        for (const float smoothing : { 0.0f, 0.2f, 0.4f, 0.8f })
        {
            EchoReader reader;
            reader.smoothing = smoothing;
            std::vector<float> loudness;
            std::vector<float> seconds;
            for (unsigned int i = 0; i < 120; i++)
            {
                reader.read(trace(scene, { 2.0f, 0.2f, 1.0f }, { -2.5f, -0.5f, -2.0f }, rays, i + 1), 0.05f);
                if (i >= 40) // Once it has settled
                {
                    loudness.push_back(reader.find(1)->late[1]);
                    seconds.push_back(reader.getRoom().seconds[1]);
                }
            }
            wavers.push_back(findWaver(loudness));
            MESSAGE(rays << " rays, blended over " << smoothing << " s: loudness wavers by " << wavers.back() << " dB, length by "
                         << (std::pow(10.0f, findWaver(seconds) / 10.0f) - 1.0f) * 100.0f << "%");
        }
    }
    CHECK(wavers[4] > wavers[6]); // With as many rays as usual
    CHECK(wavers[6] < 0.3f);
}

TEST_CASE("Echoes from the next room come through its doorway")
{
    // The listener is in the open, beside a closed room with one way in
    Scene scene;
    addBox(scene, { -5.0f, 0.0f, 0.0f }, { 0.2f, 3.0f, 6.0f }, Material::PLASTER);
    addBox(scene, { -2.5f, 1.5f, 0.0f }, { 5.0f, 0.2f, 6.0f }, Material::PLASTER);
    addBox(scene, { -2.5f, -1.5f, 0.0f }, { 5.0f, 0.2f, 6.0f }, Material::PLASTER);
    addBox(scene, { -2.5f, 0.0f, 3.0f }, { 5.0f, 3.0f, 0.2f }, Material::PLASTER);
    addBox(scene, { -2.5f, 0.0f, -3.0f }, { 5.0f, 3.0f, 0.2f }, Material::PLASTER);
    addBox(scene, { 0.0f, 0.0f, -2.0f }, { 0.2f, 3.0f, 2.0f }, Material::PLASTER);
    addBox(scene, { 0.0f, 0.0f, 1.5f }, { 0.2f, 3.0f, 3.0f }, Material::PLASTER);
    const acoustics::Vec3 ears = { 3.0f, 0.0f, -0.5f };
    EchoReader reader;
    for (unsigned int i = 0; i < 40; i++)
    {
        reader.read(trace(scene, ears, { -2.5f, 0.0f, 1.5f }, 192, i + 1), 0.05f);
    }
    acoustics::Vec3 from{};
    const acoustics::Around& around = reader.find(1)->around;
    for (std::size_t i = 0; i < acoustics::WAYS; i++)
    {
        from = from + acoustics::getWay(i) * around[i];
    }
    CHECK(reader.find(1)->late[1] > 0.0f);
    CHECK(dot(from.normalized(), acoustics::Vec3{ -1.0f, 0.0f, 0.0f }) > 0.95f);
    CHECK(from.length() > 0.45f); // Nearly all of it
}

TEST_CASE("Even through a doorway a little blending is plenty")
{
    // The sound is in the next room, where few of the rays get to
    Scene scene = makeRoom({ 12.0f, 3.0f, 6.0f }, Material::PLASTER);
    addBox(scene, { 0.0f, 0.0f, -2.0f }, { 0.2f, 3.0f, 3.0f }, Material::PLASTER);
    addBox(scene, { 0.0f, 0.0f, 1.75f }, { 0.2f, 3.0f, 2.5f }, Material::PLASTER);
    std::vector<float> wavers;
    for (const int rays : { 192, 512, 2048 })
    {
        for (const float smoothing : { 0.0f, 0.4f })
        {
            EchoReader reader;
            reader.smoothing = smoothing;
            std::vector<float> loudness;
            for (unsigned int i = 0; i < 100; i++)
            {
                reader.read(trace(scene, { 4.0f, 0.2f, 2.0f }, { -4.5f, -0.5f, 2.0f }, rays, i + 1), 0.05f);
                if (i >= 40)
                {
                    loudness.push_back(reader.find(1)->late[1]);
                }
            }
            wavers.push_back(findWaver(loudness));
            MESSAGE(rays << " rays, blended over " << smoothing << " s: loudness wavers by " << wavers.back() << " dB");
        }
    }
    CHECK(wavers[1] < 0.5f);
}

TEST_CASE("The end of an echo comes from where the rays found it")
{
    // In the open beside a doorway into a hall, everything that echoes is through the doorway
    acoustics::Around sum{};
    for (const acoustics::Vec3 way : { acoustics::Vec3{ 1.0f, 0.0f, 0.0f }, acoustics::Vec3{ 0.0f, -1.0f, 0.0f }, acoustics::Vec3{ 0.6f, 0.0f, 0.8f } })
    {
        const acoustics::Around shares = acoustics::shareOut(way);
        acoustics::Vec3 middle{};
        float all = 0.0f;
        for (std::size_t i = 0; i < acoustics::WAYS; i++)
        {
            middle = middle + acoustics::getWay(i) * shares[i];
            all += shares[i];
            sum[i] += shares[i];
        }
        CHECK(all == doctest::Approx(1.0f));
        CHECK(dot(middle.normalized(), way) > 0.95f);
    }
    CHECK(acoustics::toShares({}) == acoustics::EVENLY);

    constexpr int RATE = 44100;
    acoustics::Reverb reverb;
    reverb.start(RATE);
    reverb.setSeconds({ 1.0f, 1.0f, 1.0f });
    acoustics::Reverb::Sides sides{};
    sides[0] = { 1.0f, 0.5f, 1.0f, 0.5f, 1.0f, 0.5f, 1.0f, 0.5f };
    sides[1] = { 0.5f, 1.0f, 0.5f, 1.0f, 0.5f, 1.0f, 0.5f, 1.0f };
    sides[0][1] = 2.0f; // Much more of it from one way on the left
    reverb.setSides(sides);
    std::vector<float> quiet(512, 0.0f);
    std::vector<float> in(RATE, 0.0f);
    std::vector<float> out(in.size() * 2, 0.0f);
    reverb.mix(quiet.data(), out.data(), (unsigned int)quiet.size());
    in[0] = 1.0f;
    reverb.mix(in.data(), out.data(), (unsigned int)in.size());
    std::array<double, 2> energy{};
    for (std::size_t i = 0; i < out.size(); i++)
    {
        energy[i % 2] += (double)out[i] * (double)out[i];
    }
    // Each way is an eighth of the energy
    CHECK(std::abs(toDecibels((float)energy[0] / ((4.0f + 3.0f * 0.25f + 4.0f) / 8.0f))) < 1.0f);
    CHECK(std::abs(toDecibels((float)energy[1] / ((4.0f * 0.25f + 4.0f) / 8.0f))) < 1.0f);
}

TEST_CASE("The end of an echo gives back as much as went in and fades in time")
{
    constexpr int RATE = 44100;
    for (const float seconds : { 0.4f, 1.5f, 6.0f })
    {
        CAPTURE(seconds);
        acoustics::Reverb reverb;
        reverb.start(RATE);
        reverb.setSeconds({ seconds, seconds, seconds });
        std::vector<float> in((std::size_t)(seconds * 1.2f * (float)RATE), 0.0f);
        std::vector<float> out(in.size() * 2, 0.0f);
        in[0] = 1.0f;
        reverb.mix(in.data(), out.data(), (unsigned int)in.size());
        std::array<double, 2> energy{};
        double early = 0.0;
        double late = 0.0;
        for (std::size_t i = 0; i < out.size(); i++)
        {
            const double loudness = (double)out[i] * (double)out[i];
            energy[i % 2] += loudness;
            const double at = (double)(i / 2) / (double)RATE / (double)seconds;
            early += at > 0.2 && at < 0.4 ? loudness : 0.0;
            late += at > 0.7 && at < 0.9 ? loudness : 0.0;
        }
        CHECK(std::abs(toDecibels((float)energy[0])) < 1.0f);
        CHECK(std::abs(toDecibels((float)energy[1])) < 1.0f);
        CHECK(toDecibels((float)(late / early)) == doctest::Approx(-30.0f).epsilon(0.08)); // Half the way to 60 down
        CHECK(std::all_of(out.begin(), out.end(), [](float value) { return std::abs(value) < 1.0f; }));
    }
}

TEST_CASE("A space keeps up with its sounds on its own")
{
    acoustics::Space space;
    space.settings.rays = 64;
    acoustics::Sources sources;
    CHECK(sources.push({ 5, { 1.0f, 0.0f, 0.0f } }));
    space.update(0.1f, {}, sources);
    CHECK(space.find(5) == nullptr); // There's nothing to bounce off
    space.getScene() = makeRoom({ 6.0f, 3.0f, 6.0f }, Material::WOOD);
    space.update(0.1f, {}, sources);
    space.finish();
    REQUIRE(space.find(5) != nullptr);
    CHECK(space.find(5)->late[1] > 0.0f);
    CHECK(space.countPictures() == 1);

    SUBCASE("a new one doesn't wait its turn")
    {
        space.setTracedElsewhere(true);
        space.update(0.001f, {}, sources);
        space.finish();
        CHECK(space.countPictures() == 1);
        CHECK(sources.push({ 6, { 0.0f, 0.0f, 1.0f } }));
        space.update(0.001f, {}, sources);
        space.finish();
        CHECK(space.find(6) != nullptr);
    }
    SUBCASE("it takes pictures made elsewhere")
    {
        Picture picture = trace(space.getScene(), {}, { 1.0f, 0.0f, 0.0f }, 32, 2);
        CHECK(space.give(picture));
        space.finish();
        CHECK(space.countPictures() == 2);
    }
    space.clear();
    CHECK(space.find(5) == nullptr);
}

TEST_CASE("Materials are told by a word in their names")
{
    CHECK(acoustics::guessMaterial("Wood_dark.001", Material::PLASTER) == Material::WOOD);
    CHECK(acoustics::guessMaterial("old_bricks", Material::PLASTER) == Material::STONE);
    CHECK(acoustics::guessMaterial("grass", Material::PLASTER) == Material::EARTH);
    CHECK(acoustics::guessMaterial("blue", Material::PLASTER) == Material::PLASTER);
    CHECK(acoustics::findMaterial("cloth", Material::STONE) == Material::CLOTH);
}

TEST_CASE("Feet on the ground or a little into it aren't muffled by it")
{
    Scene scene;
    addBox(scene, { 0.0f, -0.5f, 0.0f }, { 20.0f, 1.0f, 20.0f }, Material::EARTH);
    for (const float height : { -0.02f, 0.0f, 0.05f })
    {
        const Vec3 lifted = scene.liftOff({ 1.0f, height, 1.0f });
        CHECK(lifted.y == doctest::Approx(0.12f));
        CHECK_FALSE(scene.isBlocked({ 0.0f, 1.7f, 0.0f }, lifted));
    }
    CHECK(scene.liftOff({ 0.0f, 1.0f, 0.0f }).y == 1.0f);
}

TEST_CASE("Between two cliffs an echo comes back again and again, each from the right place")
{
    Scene scene;
    addBox(scene, { -31.0f, 0.0f, 0.0f }, { 2.0f, 200.0f, 200.0f }, Material::STONE);
    addBox(scene, { 21.0f, 0.0f, 0.0f }, { 2.0f, 200.0f, 200.0f }, Material::STONE);
    EchoReader reader;
    reader.read(trace(scene, {}, { 0.0f, 0.0f, -1.0f }, 512, 3), 0.05f);
    const Heard* pHeard = reader.find(1);
    REQUIRE(pHeard != nullptr);
    const acoustics::Feel& stone = acoustics::getFeel(Material::STONE);
    const std::array<std::pair<float, int>, 6> wanted = { { { -60.0f, 1 }, { 40.0f, 1 }, { -100.0f, 2 }, { 100.0f, 2 }, { -160.0f, 3 }, { 140.0f, 3 } } };
    for (const auto& [x, bounces] : wanted)
    {
        CAPTURE(x);
        const acoustics::Mirror* pFound = nullptr;
        for (const acoustics::Mirror& mirror : pHeard->mirrors)
        {
            pFound = pFound == nullptr && mirror.id != 0 && std::abs(mirror.from.x - x) < 0.1f ? &mirror : pFound;
        }
        REQUIRE(pFound != nullptr);
        const float path = pFound->from.length();
        const float kept = std::pow(stone.kept[1] * (1.0f - stone.roughness), (float)bounces) / (path * path);
        CHECK(pFound->energy[1] == doctest::Approx(kept * std::exp(-acoustics::AIR_TAKES[1] * path)).epsilon(0.02));
    }
    CHECK(std::count_if(pHeard->mirrors.begin(), pHeard->mirrors.end(), [](const acoustics::Mirror& mirror) { return mirror.id != 0; }) == 6);
}

TEST_CASE("Round a corner a sound comes as far as the way round is long")
{
    Scene scene;
    addBox(scene, { -48.0f, 0.0f, 0.0f }, { 104.0f, 60.0f, 0.2f }, Material::STONE);
    acoustics::Direct direct;
    for (unsigned int seed = 1; seed < 12; seed++)
    {
        direct = acoustics::findDirect(scene, { 0.0f, 0.0f, 3.0f }, { 0.0f, 0.0f, -3.0f }, direct, seed);
    }
    CHECK(direct.further == doctest::Approx(4.0f).epsilon(0.06)); // Ten metres round instead of six straight
    CHECK(acoustics::findDirect(scene, { 0.0f, 0.0f, 3.0f }, { 2.0f, 0.0f, 1.0f }, {}, 1).further == 0.0f);
}

TEST_CASE("While nothing moves it traces less often, and wavers no more")
{
    acoustics::Space space;
    space.settings.rays = 96;
    space.getScene() = makeRoom({ 12.0f, 3.0f, 6.0f }, Material::PLASTER);
    acoustics::Sources sources;
    CHECK(sources.push({ 5, { -4.5f, -0.5f, 2.0f } }));
    Vec3 ears = { 4.0f, 0.2f, 2.0f };
    const auto run = [&space, &sources, &ears](float seconds, std::vector<float>* pLoudness)
    {
        const std::uint32_t before = space.countPictures();
        for (int i = 0; i < (int)(seconds * 60.0f); i++)
        {
            space.update(1.0f / 60.0f, ears, sources);
            space.finish();
            if (pLoudness != nullptr)
            {
                pLoudness->push_back(space.find(5)->late[1]);
            }
        }
        return (float)(space.countPictures() - before) / seconds;
    };
    std::vector<float> still;
    std::vector<float> usual;
    (void)run(2.0f, nullptr); // To settle
    const float slow = run(20.0f, &still);
    CHECK(slow == doctest::Approx(4.0f).epsilon(0.1));
    space.settings.picturesWhenStill = space.settings.picturesPerSecond;
    CHECK(run(20.0f, &usual) > 14.0f);
    MESSAGE("wavers by " << findWaver(still) << " dB while still and " << findWaver(usual) << " dB at full speed");
    CHECK(findWaver(still) < findWaver(usual) * 2.0f);
    space.settings.picturesWhenStill = 4.0f;
    ears.x -= 0.5f;
    CHECK(run(0.5f, nullptr) > 14.0f);
    (void)run(2.0f, nullptr);
    CHECK(run(2.0f, nullptr) < 5.0f);
    const std::size_t door = space.getScene().add({ acoustics::makeBoxShape({ 0.2f, 2.0f, 1.0f }), Material::WOOD, {}, true });
    (void)run(3.0f, nullptr);
    space.getScene().move(door, { { 0.0f, 0.0f, 0.5f } });
    CHECK(run(0.5f, nullptr) > 14.0f);
}

TEST_CASE("what's taken out of a scene is gone, and the others keep their numbers")
{
    Scene scene;
    const auto addWall = [&scene](float x)
    {
        const std::vector<ai::Triangle> wall = { { { 0.0f, -5.0f, -5.0f }, { 0.0f, 5.0f, -5.0f }, { 0.0f, 0.0f, 5.0f } } };
        return scene.add({ .pShape = std::make_shared<acoustics::Shape>(wall), .place = { .position = { x, 0.0f, 0.0f } } });
    };
    const std::size_t first = addWall(1.0f);
    const std::size_t second = addWall(2.0f);
    CHECK(scene.getCount() == 2u);
    CHECK(scene.cast({}, { 1.0f, 0.0f, 0.0f }, 10.0f).distance == doctest::Approx(1.0f));
    scene.remove(first);
    CHECK(scene.getCount() == 1u);
    CHECK(scene.cast({}, { 1.0f, 0.0f, 0.0f }, 10.0f).distance == doctest::Approx(2.0f));
    CHECK(addWall(0.5f) == first);
    scene.remove(second);
    scene.remove(first);
    CHECK(scene.isEmpty());
    CHECK_FALSE(scene.cast({}, { 1.0f, 0.0f, 0.0f }, 10.0f).isSolid);
}
