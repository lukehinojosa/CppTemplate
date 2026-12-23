#include <algorithm>
#include <array>

#include <core/Assert.h>

#include "Device.h"

namespace renderer
{
    namespace
    {
        constexpr std::uint32_t MOST_PARTS = 8;
        constexpr std::uint32_t SCREEN_PART = MOST_PARTS; // After the rest
        constexpr std::uint32_t TIMES = 2 * (MOST_PARTS + 1); // When each starts and finishes
        constexpr double SECONDS_PER_NANOSECOND = 1e-9;

        Timer* findTimer(unsigned int id)
        {
            std::unordered_map<unsigned int, Timer>& timers = device().timers;
            const auto it = timers.find(id);
            return it == timers.end() ? nullptr : &it->second;
        }

        Timer* findRunning()
        {
            const Device& gpu = device();
            CORE_ASSERT(gpu.runningTimer == 0 || gpu.endingTimer == 0);
            return findTimer(gpu.runningTimer != 0 ? gpu.runningTimer : gpu.endingTimer);
        }

        void writeTime(VkCommandBuffer commands, const Timer& timer, std::uint32_t which, VkPipelineStageFlagBits stage)
        {
            CORE_ASSERT(commands != VK_NULL_HANDLE);
            CORE_ASSERT(which < TIMES);
            device().vk.cmdWriteTimestamp(commands, stage, timer.queries, which);
        }

        // The card may start on a part before it's done with the last, and that time counts once
        bool addPart(const Timer& timer, std::uint32_t part, std::uint64_t& until, std::uint64_t& total)
        {
            const Device& gpu = device();
            std::array<std::uint64_t, 2> times{};
            CORE_ASSERT(part <= SCREEN_PART);
            const VkResult result = gpu.vk.getQueryPoolResults(gpu.device, timer.queries, part * 2, 2, sizeof(times), times.data(), sizeof(std::uint64_t), VK_QUERY_RESULT_64_BIT);
            if (result != VK_SUCCESS || times[1] < times[0])
            {
                return false;
            }
            const std::uint64_t from = std::max(times[0], until);
            total += times[1] > from ? times[1] - from : 0;
            until = std::max(until, times[1]);
            CORE_ASSERT(until >= times[1]);
            return true;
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
        info.queryCount = TIMES;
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
        gpu.vk.cmdResetQueryPool(commands, pTimer->queries, 0, TIMES);
        *pTimer = { pTimer->queries };
        gpu.runningTimer = id;
        beginTimedPart(commands);
    }

    void endTimer()
    {
        Device& gpu = device();
        CORE_ASSERT(gpu.endingTimer == 0);
        // Ending it here would stop the frame's draws from all being in one pass
        gpu.endingTimer = gpu.runningTimer;
        gpu.runningTimer = 0;
    }

    void beginTimedPart(VkCommandBuffer commands)
    {
        Timer* pTimer = findRunning();
        if (pTimer == nullptr || pTimer->isInPart || pTimer->parts >= MOST_PARTS)
        {
            return;
        }
        writeTime(commands, *pTimer, pTimer->parts * 2, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT);
        pTimer->isInPart = true;
        CORE_ASSERT(pTimer->parts < MOST_PARTS);
    }

    void endTimedPart(VkCommandBuffer commands)
    {
        Timer* pTimer = findRunning();
        if (pTimer == nullptr || !pTimer->isInPart)
        {
            return;
        }
        CORE_ASSERT(pTimer->parts < MOST_PARTS);
        writeTime(commands, *pTimer, pTimer->parts * 2 + 1, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT);
        pTimer->isInPart = false;
        pTimer->parts++;
    }

    void beginTimedScreen(VkCommandBuffer commands)
    {
        const Device& gpu = device();
        Timer* pTimer = findTimer(gpu.endingTimer);
        if (pTimer == nullptr)
        {
            return;
        }
        CORE_ASSERT(!pTimer->hasScreenPart);
        // The same stages that wait for the screen, so the time is only taken once it's there
        constexpr VkPipelineStageFlags WAITING = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT;
        gpu.vk.cmdPipelineBarrier(commands, WAITING, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0, 0, nullptr, 0, nullptr, 0, nullptr);
        writeTime(commands, *pTimer, SCREEN_PART * 2, VK_PIPELINE_STAGE_TRANSFER_BIT);
        pTimer->hasScreenPart = true;
    }

    void finishTimer(VkCommandBuffer screen)
    {
        Device& gpu = device();
        Timer* pTimer = findTimer(gpu.endingTimer);
        if (pTimer == nullptr)
        {
            return;
        }
        if (pTimer->isInPart)
        {
            endTimedPart(draws());
        }
        if (pTimer->hasScreenPart)
        {
            writeTime(screen, *pTimer, SCREEN_PART * 2 + 1, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT);
        }
        gpu.endingTimer = 0;
        pTimer->batch = gpu.batch;
        CORE_ASSERT(!pTimer->isInPart);
        CORE_ASSERT(pTimer->batch > gpu.finished);
    }

    bool readTimer(unsigned int id, double& seconds)
    {
        const Device& gpu = device();
        const Timer* pTimer = findTimer(id);
        if (!CORE_ASSERT(pTimer != nullptr) || pTimer->batch == 0 || pTimer->batch > gpu.finished)
        {
            return false;
        }
        std::uint64_t until = 0;
        std::uint64_t total = 0;
        for (std::uint32_t part = 0; part < pTimer->parts; part++)
        {
            if (!addPart(*pTimer, part, until, total))
            {
                return false;
            }
        }
        if (pTimer->hasScreenPart && !addPart(*pTimer, SCREEN_PART, until, total))
        {
            return false;
        }
        seconds = (double)total * (double)gpu.properties.limits.timestampPeriod * SECONDS_PER_NANOSECOND;
        CORE_ASSERT(seconds >= 0.0);
        return true;
    }
}
