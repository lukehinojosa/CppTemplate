#include <core/Assert.h>

#include "Device.h"

namespace renderer
{
    namespace
    {
        constexpr std::uint32_t START = 0;
        constexpr std::uint32_t FINISH = 1;
        constexpr double SECONDS_PER_NANOSECOND = 1e-9;

        Timer* findTimer(unsigned int id)
        {
            std::unordered_map<unsigned int, Timer>& timers = device().timers;
            const auto it = timers.find(id);
            return it == timers.end() ? nullptr : &it->second;
        }
    }

    bool hasTimers()
    {
        return isOpen() && device().canTime;
    }

    unsigned int makeTimer()
    {
        Device& gpu = device();
        if (!CORE_ASSERT(hasTimers()))
        {
            return 0;
        }
        Timer timer;
        VkQueryPoolCreateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO;
        info.queryType = VK_QUERY_TYPE_TIMESTAMP;
        info.queryCount = 2;
        if (!worked(gpu.vk.createQueryPool(gpu.device, &info, nullptr, &timer.queries), "Couldn't make a timer"))
        {
            return 0;
        }
        const unsigned int id = nextId();
        CORE_ASSERT(id != 0);
        gpu.timers[id] = timer;
        return id;
    }

    void freeTimer(unsigned int id)
    {
        Device& gpu = device();
        const Timer* pTimer = findTimer(id);
        if (pTimer == nullptr)
        {
            return;
        }
        CORE_ASSERT(pTimer->queries != VK_NULL_HANDLE);
        gpu.endingTimer = gpu.endingTimer == id ? 0 : gpu.endingTimer;
        gpu.runningTimer = gpu.runningTimer == id ? 0 : gpu.runningTimer;
        getGarbage().queries.push_back(pTimer->queries);
        gpu.timers.erase(id);
    }

    void beginTimer(unsigned int id)
    {
        Device& gpu = device();
        Timer* pTimer = findTimer(id);
        if (!CORE_ASSERT(pTimer != nullptr && gpu.runningTimer == 0 && gpu.endingTimer == 0))
        {
            return;
        }
        endPass();
        VkCommandBuffer commands = draws();
        if (commands == VK_NULL_HANDLE)
        {
            return;
        }
        gpu.vk.cmdResetQueryPool(commands, pTimer->queries, 0, 2);
        gpu.vk.cmdWriteTimestamp(commands, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, pTimer->queries, START);
        gpu.runningTimer = id;
        pTimer->batch = 0;
    }

    void endTimer()
    {
        Device& gpu = device();
        CORE_ASSERT(gpu.endingTimer == 0);
        // Ending it here would stop the frame's draws from all being in one pass
        gpu.endingTimer = gpu.runningTimer;
        gpu.runningTimer = 0;
    }

    void writeEndingTimer(VkCommandBuffer commands)
    {
        Device& gpu = device();
        Timer* pTimer = findTimer(gpu.endingTimer);
        gpu.endingTimer = 0;
        if (pTimer == nullptr || !CORE_ASSERT(commands != VK_NULL_HANDLE))
        {
            return;
        }
        gpu.vk.cmdWriteTimestamp(commands, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, pTimer->queries, FINISH);
        pTimer->batch = gpu.batch;
        CORE_ASSERT(pTimer->batch > gpu.finished);
    }

    bool readTimer(unsigned int id, double& seconds)
    {
        Device& gpu = device();
        const Timer* pTimer = findTimer(id);
        if (!CORE_ASSERT(pTimer != nullptr) || pTimer->batch == 0 || pTimer->batch > gpu.finished)
        {
            return false;
        }
        std::array<std::uint64_t, 2> times{};
        const VkResult result = gpu.vk.getQueryPoolResults(gpu.device, pTimer->queries, 0, 2, sizeof(times), times.data(), sizeof(std::uint64_t), VK_QUERY_RESULT_64_BIT);
        if (result != VK_SUCCESS || times[FINISH] < times[START])
        {
            return false;
        }
        seconds = (double)(times[FINISH] - times[START]) * (double)gpu.properties.limits.timestampPeriod * SECONDS_PER_NANOSECOND;
        CORE_ASSERT(seconds >= 0.0);
        return true;
    }
}
