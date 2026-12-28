#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include <core/Assert.h>
#include <engine/FrameCosts.h>

// Where the time of each frame goes
using engine::CostPart;
using engine::FrameCosts;

namespace
{
    void pass(int milliseconds)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
    }

    void useFrame(FrameCosts& costs)
    {
        costs.beginFrame();
        {
            const CostPart shadows("Shadows");
            pass(2);
            const CostPart far("Far", CostPart::Of::PROCESSOR);
            pass(4);
        }
        {
            const CostPart picture("Picture");
            const CostPart far("Far");
            pass(1);
        }
        costs.endFrame();
    }

    // Until the times so far have been summed up
    void useFrames(FrameCosts& costs, const std::array<double, 5>& card)
    {
        const int before = costs.getSummary().number;
        for (int i = 0; i < 1000 && costs.getSummary().number == before; i++)
        {
            useFrame(costs);
            costs.addGraphics(0.010, card);
        }
        REQUIRE(costs.getSummary().number == before + 1);
    }

    std::string describe(const FrameCosts::Summary& summary)
    {
        std::string text;
        for (const FrameCosts::Cost& cost : summary.costs)
        {
            text += std::string((std::size_t)cost.depth, '>') + cost.name + " ";
        }
        return text;
    }
}

TEST_CASE("a frame's parts are listed in order, with what's inside each after it")
{
    FrameCosts costs;
    // Of the card's: the frame itself, shadows, the picture, then what's in the picture
    useFrames(costs, { 0.001, 0.002, 0.003, 0.004, 0.0 });
    const FrameCosts::Summary& summary = costs.getSummary();
    REQUIRE(describe(summary) == "Frame >Shadows >>Far >Picture >>Far ");
    CHECK(summary.costs[0].processor >= summary.costs[1].processor + summary.costs[3].processor);
    CHECK(summary.costs[1].processor >= summary.costs[2].processor + 0.0015);
    CHECK(summary.costs[2].processor >= 0.0035);
    CHECK(summary.costs[4].processor > 0.0);
    CHECK(FrameCosts::getCurrent() == nullptr);
}

TEST_CASE("the graphics card's times go to the parts they were for, and to what those are inside")
{
    FrameCosts costs;
    for (int i = 0; i < 20 && !costs.getSummary().hasGraphics; i++) // A busy computer can take too long over the first few frames
    {
        useFrames(costs, { 0.001, 0.002, 0.003, 0.004, 0.0 });
    }
    const FrameCosts::Summary& summary = costs.getSummary();
    REQUIRE(summary.hasGraphics);
    CHECK(summary.costs[0].graphics == doctest::Approx(0.010));
    CHECK(summary.costs[1].graphics == doctest::Approx(0.002));
    CHECK(summary.costs[2].graphics == 0.0); // It only counts for the processor
    CHECK(summary.costs[3].graphics == doctest::Approx(0.007));
    CHECK(summary.costs[4].graphics == doctest::Approx(0.004));
    CHECK(costs.getGraphicsHistory().size() < costs.getProcessorHistory().size()); // The first ones were from before it measured
}

TEST_CASE("a part that's no longer used goes from the list, and forgetting starts again")
{
    FrameCosts costs;
    useFrames(costs, {});
    for (int i = 0; i < 2000 && costs.getSummary().number < 3; i++)
    {
        costs.beginFrame();
        {
            const CostPart picture("Picture");
            pass(2);
        }
        costs.endFrame();
    }
    CHECK(describe(costs.getSummary()) == "Frame >Picture ");
    CHECK(!costs.getSummary().hasGraphics);
    costs.forget();
    CHECK(costs.getSummary().costs.empty());
    CHECK(costs.getProcessorHistory().empty());
}

TEST_CASE("more parts than there's room for still count for what they're inside")
{
    core::resetFailedAsserts();
    FrameCosts costs;
    for (int frame = 0; frame < 1000 && costs.getSummary().number == 0; frame++)
    {
        costs.beginFrame();
        for (int i = 0; i < 300; i++)
        {
            const CostPart part("Part " + std::to_string(i));
            const CostPart inside("Inside", CostPart::Of::PROCESSOR);
        }
        std::array<std::unique_ptr<CostPart>, 30> deep;
        for (std::unique_ptr<CostPart>& pEach : deep)
        {
            pEach = std::make_unique<CostPart>("Deeper");
        }
        pass(1);
        std::for_each(deep.rbegin(), deep.rend(), [](std::unique_ptr<CostPart>& pEach) { pEach.reset(); });
        costs.endFrame();
    }
    CHECK(costs.getSummary().costs.size() == 128);
    CHECK(costs.getSummary().costs[0].processor >= 0.001);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("how many there were is averaged over the frames that said")
{
    FrameCosts costs;
    for (int i = 0; i < 1000 && costs.getSummary().number == 0; i++)
    {
        costs.beginFrame();
        costs.count("Birds", 4.0);
        if (i % 2 == 0)
        {
            FrameCosts::getCurrent()->count("Eggs", i % 4 == 0 ? 1.0 : 3.0);
        }
        pass(5);
        costs.endFrame();
    }
    const std::vector<FrameCosts::Tally>& tallies = costs.getSummary().tallies;
    REQUIRE(tallies.size() == 2);
    CHECK(tallies[0].name == "Birds");
    CHECK(tallies[0].count == doctest::Approx(4.0));
    CHECK(tallies[1].count == doctest::Approx(2.0).epsilon(0.05));
    const int before = costs.getSummary().number;
    for (int i = 0; i < 1000 && costs.getSummary().number == before; i++)
    {
        useFrame(costs);
    }
    CHECK(costs.getSummary().tallies.empty()); // Nothing said how many any more
}

TEST_CASE("nothing is counted while nothing measures")
{
    REQUIRE(FrameCosts::getCurrent() == nullptr);
    const CostPart part("Shadows");
    CHECK(FrameCosts::getCurrent() == nullptr);
}
