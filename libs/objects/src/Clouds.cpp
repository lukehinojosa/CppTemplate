#include "objects/Clouds.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <utility>

#include <core/Assert.h>

#include "objects/Wind.h"
#include "objects/World.h"

namespace objects
{
    using engine::CloudPatch;

    namespace
    {
        constexpr float STEP = 100.0f; // Metres that places are kept to
        constexpr float LEAST_COVER = 0.02f; // With none at all there would be nothing to paint on

        // From a name such as 3,-12
        [[nodiscard]] bool readPlace(std::string_view text, int& x, int& z)
        {
            const char* pEnd = text.data() + text.size();
            const std::from_chars_result across = std::from_chars(text.data(), text.data() + text.size(), x);
            const bool hasBoth = across.ec == std::errc() && across.ptr != pEnd && *across.ptr == ',';
            const std::from_chars_result along = hasBoth ? std::from_chars(across.ptr + 1, pEnd, z) : across;
            CORE_ASSERT(across.ptr <= pEnd);
            return hasBoth && along.ec == std::errc() && along.ptr == pEnd;
        }
    }

    const std::vector<std::string_view>& Clouds::getWeatherNames()
    {
        static const std::vector<std::string_view> names = { "clear", "fair", "cloudy", "grey", "stormy" };
        CORE_ASSERT(names.size() == (std::size_t)Weather::STORMY + 1);
        return names;
    }

    void Clouds::visit(Properties& values)
    {
        values("weather", weather, { .choices = getWeatherNames() });
        values("high", high, { .help = "Thin ones, far above the others", .choices = { "none", "wisps", "veil", "rolls" } });
        values("amount", amount, { .help = "Next to how many the weather has", .least = 0.0, .most = 2.0 });
        values("seed", seed, { .help = "Another number has other clouds", .least = 0.0, .most = 100000.0 });
        if (mIsKeptOld)
        {
            mKept = writePainted(mClouds.painted).write(false);
            mIsKeptOld = false;
        }
        const auto write = [this](const core::Data& data) { setPainted(readPainted(data)); };
        Property painted = { .name = "painted", .kind = Property::Kind::CELLS, .hints = { .help = "Where there are more or fewer", .isUsed = false }, .read = [this]() { return writePainted(mClouds.painted); }, .write = write };
        painted.check = [](const core::Data& data) { return findProblem(data); };
        values.add(std::move(painted), mKept);
        CORE_ASSERT(values.holds("painted"));
    }

    // Each by its place in hundreds of metres, with how far it reaches and how much it adds
    core::Data Clouds::writePainted(std::vector<CloudPatch> all)
    {
        std::sort(all.begin(), all.end(), [](const CloudPatch& one, const CloudPatch& other) { return one.at.x < other.at.x || (one.at.x == other.at.x && one.at.y < other.at.y); });
        core::Data data = core::Data::makeGroup();
        for (const CloudPatch& patch : all)
        {
            core::Data values = core::Data::makeList();
            values.add((double)std::lround(patch.radius));
            values.add((double)std::lround(patch.amount * 100.0f) / 100.0);
            data.set(std::to_string(std::lround(patch.at.x / STEP)) + "," + std::to_string(std::lround(patch.at.y / STEP)), values);
        }
        CORE_ASSERT(data.getCount() <= all.size());
        return data;
    }

    std::vector<CloudPatch> Clouds::readPainted(const core::Data& data)
    {
        std::vector<CloudPatch> all;
        for (std::size_t i = 0; data.isGroup() && i < data.getCount() && all.size() < engine::Clouds::MOST_PAINTED; i++)
        {
            int x = 0;
            int z = 0;
            const core::Data& values = data.at(i);
            if (readPlace(data.getName(i), x, z) && values.isList() && values.getCount() == 2)
            {
                const float radius = std::clamp((float)values.at(0).getNumber(), STEP, FURTHEST);
                all.push_back({ { std::clamp((float)x * STEP, -FURTHEST, FURTHEST), std::clamp((float)z * STEP, -FURTHEST, FURTHEST) }, radius, std::clamp((float)values.at(1).getNumber(), -1.0f, 1.0f) });
            }
        }
        CORE_ASSERT(all.size() <= engine::Clouds::MOST_PAINTED);
        return all;
    }

    std::string Clouds::findProblem(const core::Data& data)
    {
        if (!data.isGroup() && !data.isNothing())
        {
            return "has to be a group of places by name, such as { \"3,-12\": [1500, 0.8] }";
        }
        if (data.getCount() > engine::Clouds::MOST_PAINTED)
        {
            return "has too many places";
        }
        CORE_ASSERT(data.isGroup() || data.getCount() == 0);
        return readPainted(data).size() == data.getCount() ? "" : "has a place that isn't two numbers, how far it reaches and how much it adds";
    }

    void Clouds::setPainted(std::vector<CloudPatch> painted)
    {
        CORE_ASSERT(painted.size() <= engine::Clouds::MOST_PAINTED);
        painted.resize(std::min(painted.size(), engine::Clouds::MOST_PAINTED));
        mClouds.painted = std::move(painted);
        mIsKeptOld = true;
        CORE_ASSERT(mClouds.painted.size() <= engine::Clouds::MOST_PAINTED);
    }

    void Clouds::onKeep(core::Snapshot& snapshot)
    {
        engine::Clouds::Drift drift = mClouds.getDrift();
        snapshot(drift);
        if (snapshot.isPuttingBack())
        {
            mClouds.setDrift(drift);
        }
        CORE_ASSERT(mClouds.painted.size() <= engine::Clouds::MOST_PAINTED);
    }

    void Clouds::onChanged()
    {
        mIsSuited = false;
        if (!mIsKeptOld)
        {
            const core::Result<core::Data> kept = core::Data::read(mKept);
            CORE_ASSERT(kept.isOk());
            setPainted(readPainted(kept.getValue()));
        }
    }

    void Clouds::suit()
    {
        const auto cover = [this](float usual) { return std::clamp(usual * amount, LEAST_COVER, 1.0f); };
        std::vector<engine::CloudLayer>& layers = mClouds.layers;
        layers.clear();
        switch (weather)
        {
        case Weather::CLEAR: layers.push_back(engine::makeHeapClouds(LEAST_COVER)); break;
        case Weather::FAIR: layers.push_back(engine::makeHeapClouds(cover(0.3f))); break;
        case Weather::CLOUDY: layers.push_back(engine::makeHeapClouds(cover(0.6f))); break;
        case Weather::GREY: layers.push_back(engine::makeBlanketClouds(cover(0.95f))); break;
        case Weather::STORMY: layers.push_back(engine::makeStormClouds(cover(0.7f))); break;
        }
        switch (high)
        {
        case High::NONE: break;
        case High::WISPS: layers.push_back(engine::makeWispClouds(cover(0.4f))); break;
        case High::VEIL: layers.push_back(engine::makeVeilClouds(cover(0.6f))); break;
        case High::ROLLS: layers.push_back(engine::makeRollClouds(cover(0.6f))); break;
        }
        if (seed != mSeedUsed)
        {
            mClouds.setSeed((std::uint32_t)std::max(seed, 0));
            mSeedUsed = seed;
        }
        mIsSuited = true;
        CORE_ASSERT(!layers.empty() && layers.size() <= engine::Clouds::MOST_LAYERS);
    }

    engine::Clouds& Clouds::prepare()
    {
        if (!mIsSuited)
        {
            suit();
            onUpdate(0.0f);
        }
        CORE_ASSERT(!mClouds.layers.empty());
        return mClouds;
    }

    void Clouds::onUpdate(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        if (!mIsSuited)
        {
            suit();
        }
        const Wind* pWind = getObject().getWorld().findComponent<Wind>();
        mClouds.update(dt, pWind != nullptr && pWind->isInUse() ? pWind->get() : engine::Wind());
        CORE_ASSERT(mIsSuited);
    }
}
