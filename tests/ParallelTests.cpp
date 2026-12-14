#include <doctest/doctest.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <mutex>
#include <set>
#include <stdexcept>
#include <thread>
#include <vector>

#include <engine/Parallel.h>

TEST_CASE("parallelFor runs every index once")
{
    for (int count : { 0, 1, 2, 7, 1000, 100003 })
    {
        std::vector<std::atomic<int>> hits(count);
        for (int round = 0; round < 20; ++round)
        {
            engine::parallelFor(count, [&](int first, int end)
            {
                for (int i = first; i < end; ++i)
                {
                    ++hits[i];
                }
            });
        }
        CHECK(std::all_of(hits.begin(), hits.end(), [](const std::atomic<int>& hit) { return hit == 20; }));
    }
}

TEST_CASE("parallelFor shares work between threads, but not small loops")
{
    std::mutex mutex;
    std::set<std::thread::id> threads;
    std::atomic<int> smallest{ 1000 };
    auto note = [&](int first, int end)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
        std::lock_guard<std::mutex> lock(mutex);
        threads.insert(std::this_thread::get_id());
        smallest = std::min(smallest.load(), end - first);
    };

    engine::parallelFor(1000, note, 501);
    CHECK(threads == std::set<std::thread::id>{ std::this_thread::get_id() });
    CHECK(smallest == 1000);

    engine::parallelFor(1000, note, 100);
    CHECK(smallest >= 100);
    if (std::thread::hardware_concurrency() > 1)
    {
        CHECK(threads.size() > 1);
    }
}

TEST_CASE("parallelFor works inside itself and from several threads")
{
    std::atomic<int> total{ 0 };
    auto addUp = [&]
    {
        engine::parallelFor(50, [&](int first, int end)
        {
            for (int i = first; i < end; ++i)
            {
                engine::parallelFor(10, [&](int innerFirst, int innerEnd) { total += innerEnd - innerFirst; });
            }
        });
    };
    std::thread other(addUp);
    addUp();
    other.join();
    CHECK(total == 1000);
}

TEST_CASE("parallelFor passes on an exception and still works afterwards")
{
    auto fail = [](int first, int)
    {
        if (first == 0)
        {
            throw std::runtime_error("failed");
        }
    };
    CHECK_THROWS_AS(engine::parallelFor(1000, fail), std::runtime_error);

    std::atomic<int> total{ 0 };
    engine::parallelFor(1000, [&](int first, int end) { total += end - first; });
    CHECK(total == 1000);
}
