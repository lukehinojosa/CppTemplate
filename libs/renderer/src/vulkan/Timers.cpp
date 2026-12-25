#include <algorithm>
#include <array>

#include <core/Assert.h>

#include "Device.h"

namespace renderer
{
    namespace
    {
        constexpr std::uint32_t SCREEN_STRETCH = Timer::MOST_STRETCHES; // After the rest
        constexpr std::uint32_t TIMES = 2 * (Timer::MOST_STRETCHES + 1); // When each starts and finishes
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

        // The card may start on a stretch before it's done with the last, and that time counts once. One that never got to the
        // card, such as for a picture there was no room for, took none.
        double readStretch(const Timer& timer, std::uint32_t which, std::uint64_t& until)
        {
            const Device& gpu = device();
            std::array<std::uint64_t, 2> times{};
            CORE_ASSERT(which <= SCREEN_STRETCH);
            const VkResult result = gpu.vk.getQueryPoolResults(gpu.device, timer.queries, which * 2, 2, sizeof(times), times.data(), sizeof(std::uint64_t), VK_QUERY_RESULT_64_BIT);
            const std::uint64_t from = std::max(times[0], until);
            if (result != VK_SUCCESS || times[1] < from)
            {
                return 0.0;
            }
            until = times[1];
            CORE_ASSERT(until >= from);
            return (double)(until - from) * (double)gpu.properties.limits.timestampPeriod * SECONDS_PER_NANOSECOND;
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

    void endTimer(bool isHere)
    {
        Device& gpu = device();
        CORE_ASSERT(gpu.endingTimer == 0);
        Timer* pTimer = isHere ? findTimer(gpu.runningTimer) : nullptr;
        if (pTimer != nullptr)
        {
            endPass();
            if (pTimer->isInStretch)
            {
                endTimedPart(draws());
            }
            pTimer->batch = gpu.batch;
            gpu.runningTimer = 0;
            return;
        }
        // Ending it here would stop the frame's draws from all being in one pass
        gpu.endingTimer = gpu.runningTimer;
        gpu.runningTimer = 0;
    }

    void splitTimer(std::size_t part)
    {
        Device& gpu = device();
        Timer* pTimer = findTimer(gpu.runningTimer);
        if (!CORE_ASSERT(part < MOST_TIMER_PARTS) || pTimer == nullptr || part == pTimer->part)
        {
            return;
        }
        pTimer->part = (std::uint8_t)part;
        if (!pTimer->isInStretch || pTimer->stretches + 1 >= Timer::MOST_STRETCHES)
        {
            return;
        }
        Call mark{};
        mark.times = pTimer->queries;
        mark.firstTime = pTimer->stretches * 2 + 1;
        pTimer->stretches++;
        pTimer->partOf[pTimer->stretches] = pTimer->part;
        if (gpu.target != WINDOW && !gpu.calls.empty())
        {
            gpu.calls.push_back(mark); // So what's drawn next is still in the same pass
            return;
        }
        if (!gpu.calls.empty())
        {
            endPass();
        }
        noteTimes(draws(), mark);
        CORE_ASSERT(gpu.calls.empty());
    }

    void noteTimes(VkCommandBuffer commands, const Call& call)
    {
        const Device& gpu = device();
        CORE_ASSERT(call.times != VK_NULL_HANDLE);
        CORE_ASSERT(call.firstTime + 1 < TIMES);
        gpu.vk.cmdWriteTimestamp(commands, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, call.times, call.firstTime);
        gpu.vk.cmdWriteTimestamp(commands, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, call.times, call.firstTime + 1);
    }

    void beginTimedPart(VkCommandBuffer commands)
    {
        Timer* pTimer = findRunning();
        if (pTimer == nullptr || pTimer->isInStretch || pTimer->stretches >= Timer::MOST_STRETCHES)
        {
            return;
        }
        writeTime(commands, *pTimer, pTimer->stretches * 2, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT);
        pTimer->partOf[pTimer->stretches] = pTimer->part;
        pTimer->isInStretch = true;
        CORE_ASSERT(pTimer->part < MOST_TIMER_PARTS);
    }

    void endTimedPart(VkCommandBuffer commands)
    {
        Timer* pTimer = findRunning();
        if (pTimer == nullptr || !pTimer->isInStretch)
        {
            return;
        }
        CORE_ASSERT(pTimer->stretches < Timer::MOST_STRETCHES);
        writeTime(commands, *pTimer, pTimer->stretches * 2 + 1, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT);
        pTimer->isInStretch = false;
        pTimer->stretches++;
    }

    void beginTimedScreen(VkCommandBuffer commands)
    {
        const Device& gpu = device();
        Timer* pTimer = findTimer(gpu.endingTimer);
        if (pTimer == nullptr)
        {
            return;
        }
        CORE_ASSERT(!pTimer->hasScreenStretch);
        // The same stages that wait for the screen, so the time is only taken once it's there
        constexpr VkPipelineStageFlags WAITING = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT;
        gpu.vk.cmdPipelineBarrier(commands, WAITING, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0, 0, nullptr, 0, nullptr, 0, nullptr);
        writeTime(commands, *pTimer, SCREEN_STRETCH * 2, VK_PIPELINE_STAGE_TRANSFER_BIT);
        pTimer->hasScreenStretch = true;
    }

    void finishTimer(VkCommandBuffer screen)
    {
        Device& gpu = device();
        Timer* pTimer = findTimer(gpu.endingTimer);
        if (pTimer == nullptr)
        {
            return;
        }
        if (pTimer->isInStretch)
        {
            endTimedPart(draws());
        }
        if (pTimer->hasScreenStretch)
        {
            writeTime(screen, *pTimer, SCREEN_STRETCH * 2 + 1, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT);
        }
        gpu.endingTimer = 0;
        pTimer->batch = gpu.batch;
        CORE_ASSERT(!pTimer->isInStretch);
        CORE_ASSERT(pTimer->batch > gpu.finished);
    }

    bool readTimer(unsigned int id, double& seconds, std::span<double> parts)
    {
        const Device& gpu = device();
        const Timer* pTimer = findTimer(id);
        if (!CORE_ASSERT(pTimer != nullptr) || pTimer->batch == 0 || pTimer->batch > gpu.finished)
        {
            return false;
        }
        std::fill(parts.begin(), parts.end(), 0.0);
        std::uint64_t until = 0;
        seconds = 0.0;
        for (std::uint32_t i = 0; i < pTimer->stretches; i++)
        {
            const double each = readStretch(*pTimer, i, until);
            const std::size_t part = pTimer->partOf[i];
            seconds += each;
            if (part < parts.size())
            {
                parts[part] += each;
            }
        }
        seconds += pTimer->hasScreenStretch ? readStretch(*pTimer, SCREEN_STRETCH, until) : 0.0;
        CORE_ASSERT(seconds >= 0.0);
        return true;
    }
}
