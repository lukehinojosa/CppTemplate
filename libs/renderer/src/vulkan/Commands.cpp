#include <algorithm>

#include <core/Assert.h>

#include "Device.h"

namespace renderer
{
    namespace
    {
        constexpr std::size_t CHUNK_SIZE = 4 * 1024 * 1024;
        constexpr std::size_t MOST_SPARES = 8;
        constexpr std::uint32_t MOST_VALUES = 64 * 1024; // For one shader, in bytes
        constexpr std::uint64_t LONGEST_WAIT = 10000000000; // In nanoseconds

        std::uint32_t getValueRange()
        {
            return std::min(device().properties.limits.maxUniformBufferRange, MOST_VALUES);
        }

        bool makeBatch(Batch& batch)
        {
            Device& gpu = device();
            const VkFenceCreateInfo fence{ VK_STRUCTURE_TYPE_FENCE_CREATE_INFO, nullptr, 0 };
            const VkSemaphoreCreateInfo semaphore{ VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO, nullptr, 0 };
            const VkCommandPoolCreateInfo pool{ VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO, nullptr, VK_COMMAND_POOL_CREATE_TRANSIENT_BIT, gpu.queueFamily };
            CORE_ASSERT(batch.fence == VK_NULL_HANDLE);
            if (!worked(gpu.vk.createFence(gpu.device, &fence, nullptr, &batch.fence), "Couldn't make a fence") ||
                !worked(gpu.vk.createSemaphore(gpu.device, &semaphore, nullptr, &batch.acquired), "Couldn't make a semaphore") ||
                !worked(gpu.vk.createCommandPool(gpu.device, &pool, nullptr, &batch.pool), "Couldn't make room for commands"))
            {
                return false;
            }
            std::array<VkCommandBuffer, 3> commands{};
            const VkCommandBufferAllocateInfo info{ VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, nullptr, batch.pool, VK_COMMAND_BUFFER_LEVEL_PRIMARY,
                                                    (std::uint32_t)commands.size() };
            if (!worked(gpu.vk.allocateCommandBuffers(gpu.device, &info, commands.data()), "Couldn't make room for commands"))
            {
                return false;
            }
            batch.copies = commands[0];
            batch.draws = commands[1];
            batch.screen = commands[2];
            CORE_ASSERT(batch.draws != VK_NULL_HANDLE);
            return true;
        }

        void emptyGarbage(Garbage& garbage)
        {
            Device& gpu = device();
            CORE_ASSERT(gpu.device != VK_NULL_HANDLE);
            std::for_each(garbage.framebuffers.begin(), garbage.framebuffers.end(), [&gpu](VkFramebuffer old) { gpu.vk.destroyFramebuffer(gpu.device, old, nullptr); });
            std::for_each(garbage.views.begin(), garbage.views.end(), [&gpu](VkImageView old) { gpu.vk.destroyImageView(gpu.device, old, nullptr); });
            std::for_each(garbage.images.begin(), garbage.images.end(), [&gpu](VkImage old) { gpu.vk.destroyImage(gpu.device, old, nullptr); });
            std::for_each(garbage.structures.begin(), garbage.structures.end(),
                          [&gpu](VkAccelerationStructureKHR old) { gpu.vk.destroyAccelerationStructureKHR(gpu.device, old, nullptr); });
            std::for_each(garbage.buffers.begin(), garbage.buffers.end(), [&gpu](VkBuffer old) { gpu.vk.destroyBuffer(gpu.device, old, nullptr); });
            std::for_each(garbage.pipelines.begin(), garbage.pipelines.end(), [&gpu](VkPipeline old) { gpu.vk.destroyPipeline(gpu.device, old, nullptr); });
            std::for_each(garbage.shaders.begin(), garbage.shaders.end(), [&gpu](VkShaderModule old) { gpu.vk.destroyShaderModule(gpu.device, old, nullptr); });
            std::for_each(garbage.pipelineLayouts.begin(), garbage.pipelineLayouts.end(),
                          [&gpu](VkPipelineLayout old) { gpu.vk.destroyPipelineLayout(gpu.device, old, nullptr); });
            std::for_each(garbage.setLayouts.begin(), garbage.setLayouts.end(),
                          [&gpu](VkDescriptorSetLayout old) { gpu.vk.destroyDescriptorSetLayout(gpu.device, old, nullptr); });
            std::for_each(garbage.queries.begin(), garbage.queries.end(), [&gpu](VkQueryPool old) { gpu.vk.destroyQueryPool(gpu.device, old, nullptr); });
            std::for_each(garbage.memory.begin(), garbage.memory.end(), giveBack);
            garbage.framebuffers.clear();
            garbage.views.clear();
            garbage.images.clear();
            garbage.buffers.clear();
            garbage.pipelines.clear();
            garbage.shaders.clear();
            garbage.pipelineLayouts.clear();
            garbage.setLayouts.clear();
            garbage.queries.clear();
            garbage.structures.clear();
            garbage.memory.clear();
        }

        // Only once the card is done with it
        void freeChunk(const Chunk& chunk)
        {
            Device& gpu = device();
            const Buffer* pBuffer = findBuffer(chunk.buffer);
            gpu.vk.destroyDescriptorPool(gpu.device, chunk.pool, nullptr);
            if (CORE_ASSERT(pBuffer != nullptr))
            {
                gpu.vk.destroyBuffer(gpu.device, pBuffer->buffer, nullptr);
                giveBack(pBuffer->memory);
                gpu.buffers.erase(chunk.buffer);
            }
        }

        // Lets a finished batch be used again, with everything in it
        void recycle(Batch&& batch)
        {
            Device& gpu = device();
            CORE_ASSERT(batch.number > gpu.finished);
            CORE_ASSERT(batch.pool != VK_NULL_HANDLE);
            gpu.finished = batch.number;
            emptyGarbage(batch.garbage);
            for (Chunk& chunk : batch.chunks)
            {
                if (chunk.size > CHUNK_SIZE || gpu.spareChunks.size() >= MOST_SPARES)
                {
                    freeChunk(chunk);
                    continue;
                }
                chunk.used = 0;
                gpu.spareChunks.push_back(chunk);
            }
            batch.chunks.clear();
            batch.textureSets.clear();
            batch.watchers.clear();
            batch.scenes = 0;
            batch.computes = 0;
            for (const std::vector<VkDescriptorPool>* pPools : { &batch.pools, &batch.scenePools, &batch.computePools })
            {
                for (VkDescriptorPool pool : *pPools)
                {
                    (void)gpu.vk.resetDescriptorPool(gpu.device, pool, 0); // Can't fail
                }
            }
            (void)worked(gpu.vk.resetCommandPool(gpu.device, batch.pool, 0), "Couldn't reuse room for commands"); // Beginning them says so again
            gpu.spareBatches.push_back(std::move(batch));
        }

        bool isFinished(const Batch& batch, Wait wait)
        {
            Device& gpu = device();
            CORE_ASSERT(batch.fence != VK_NULL_HANDLE);
            const VkResult result = gpu.vk.waitForFences(gpu.device, 1, &batch.fence, VK_TRUE, wait == Wait::FOR_CARD ? LONGEST_WAIT : 0);
            if (wait == Wait::NO && result == VK_TIMEOUT)
            {
                return false;
            }
            return worked(result, "Couldn't wait for the graphics card") || wait == Wait::FOR_CARD;
        }

        void recycleOldest()
        {
            Device& gpu = device();
            if (CORE_ASSERT(!gpu.sent.empty()))
            {
                Batch batch = std::move(gpu.sent.front());
                gpu.sent.pop_front();
                recycle(std::move(batch));
            }
        }

        void collectFinished(Wait wait)
        {
            Device& gpu = device();
            // Bounded: each round takes one off
            while (!gpu.sent.empty() && isFinished(gpu.sent.front(), wait))
            {
                recycleOldest();
            }
            CORE_ASSERT(wait == Wait::NO || gpu.sent.empty());
        }

        bool begin(VkCommandBuffer commands)
        {
            const VkCommandBufferBeginInfo info{ VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO, nullptr, VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT, nullptr };
            CORE_ASSERT(commands != VK_NULL_HANDLE);
            return worked(device().vk.beginCommandBuffer(commands, &info), "Couldn't begin a list of commands");
        }

        // Everything drawn can read what was copied into buffers. Textures each see to themselves.
        void finishCopies(VkCommandBuffer commands)
        {
            VkMemoryBarrier barrier{ VK_STRUCTURE_TYPE_MEMORY_BARRIER, nullptr, VK_ACCESS_TRANSFER_WRITE_BIT,
                                     VK_ACCESS_INDEX_READ_BIT | VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT };
            VkPipelineStageFlags readers = VK_PIPELINE_STAGE_VERTEX_INPUT_BIT;
            if (device().hasRays)
            {
                barrier.dstAccessMask |= VK_ACCESS_SHADER_READ_BIT;
                readers |= VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT;
            }
            CORE_ASSERT(commands != VK_NULL_HANDLE);
            device().vk.cmdPipelineBarrier(commands, VK_PIPELINE_STAGE_TRANSFER_BIT, readers, 0, 1, &barrier, 0, nullptr, 0, nullptr);
        }

        bool end(const Batch& batch)
        {
            Device& gpu = device();
            CORE_ASSERT(batch.copies != VK_NULL_HANDLE);
            if (batch.hasCopies)
            {
                finishCopies(batch.copies);
            }
            bool areEnded = true;
            for (VkCommandBuffer commands : { batch.copies, batch.draws, batch.screen })
            {
                areEnded = worked(gpu.vk.endCommandBuffer(commands), "Couldn't end a list of commands") && areEnded;
            }
            return areEnded;
        }

        bool send(const Batch& batch)
        {
            Device& gpu = device();
            std::array<VkCommandBuffer, 2> early{};
            std::uint32_t count = 0;
            if (batch.hasCopies)
            {
                early[count++] = batch.copies;
            }
            if (batch.hasDraws)
            {
                early[count++] = batch.draws;
            }
            const VkPipelineStageFlags stage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT;
            std::array<VkSubmitInfo, 2> infos{};
            infos[0].sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
            infos[0].commandBufferCount = count;
            infos[0].pCommandBuffers = early.data();
            infos[0].signalSemaphoreCount = (std::uint32_t)batch.watchers.size();
            infos[0].pSignalSemaphores = batch.watchers.data();
            infos[1].sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
            if (batch.pScreen != nullptr)
            {
                CORE_ASSERT(batch.pScreen->current < batch.pScreen->rendered.size());
                infos[1].waitSemaphoreCount = 1;
                infos[1].pWaitSemaphores = &batch.acquired;
                infos[1].pWaitDstStageMask = &stage;
                infos[1].commandBufferCount = 1;
                infos[1].pCommandBuffers = &batch.screen;
                infos[1].signalSemaphoreCount = 1;
                infos[1].pSignalSemaphores = &batch.pScreen->rendered[batch.pScreen->current];
            }
            CORE_ASSERT(batch.fence != VK_NULL_HANDLE);
            return worked(gpu.vk.resetFences(gpu.device, 1, &batch.fence), "Couldn't reuse a fence") &&
                   worked(gpu.vk.queueSubmit(gpu.queue, batch.pScreen != nullptr ? 2 : 1, infos.data(), batch.fence), "The graphics card didn't take the commands");
        }

        // Shaders get at their values through sets that point at the whole chunk, each draw saying where in it
        bool makeValueSets(Chunk& chunk)
        {
            Device& gpu = device();
            const VkDescriptorPoolSize size{ VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 3 };
            const VkDescriptorPoolCreateInfo pool{ VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO, nullptr, 0, HALVES, 1, &size };
            const std::array<VkDescriptorSetLayout, HALVES> layouts = { gpu.setLayouts[1], gpu.setLayouts[3] };
            CORE_ASSERT(chunk.handle != VK_NULL_HANDLE);
            CORE_ASSERT(layouts[0] != VK_NULL_HANDLE);
            if (!worked(gpu.vk.createDescriptorPool(gpu.device, &pool, nullptr, &chunk.pool), "Couldn't make room for shaders' values"))
            {
                return false;
            }
            const VkDescriptorSetAllocateInfo info{ VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO, nullptr, chunk.pool, HALVES, layouts.data() };
            if (!worked(gpu.vk.allocateDescriptorSets(gpu.device, &info, chunk.sets.data()), "Couldn't make room for shaders' values"))
            {
                return false;
            }
            const VkDescriptorBufferInfo values{ chunk.handle, 0, getValueRange() };
            const VkDescriptorBufferInfo eyes{ chunk.handle, 0, sizeof(EyeMoves) };
            std::array<VkWriteDescriptorSet, 3> writes{};
            for (std::size_t i = 0; i < writes.size(); i++)
            {
                writes[i].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
                writes[i].dstSet = chunk.sets[i / 2];
                writes[i].dstBinding = i == 1 ? 1 : 0; // The eyes come after the vertex half's values
                writes[i].descriptorCount = 1;
                writes[i].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
                writes[i].pBufferInfo = i == 1 ? &eyes : &values;
            }
            gpu.vk.updateDescriptorSets(gpu.device, (std::uint32_t)writes.size(), writes.data(), 0, nullptr);
            return true;
        }

        bool makeChunk(std::size_t size, Chunk& chunk)
        {
            Device& gpu = device();
            Buffer buffer;
            chunk.size = std::max(size, CHUNK_SIZE);
            buffer.size = chunk.size + getValueRange(); // Sets always reach that far past where they start
            CORE_ASSERT(chunk.buffer == 0);
            if (!makeHandle(buffer, MemoryUse::SENDING))
            {
                return false;
            }
            chunk.buffer = nextId();
            chunk.handle = buffer.buffer;
            chunk.pData = buffer.memory.pData;
            gpu.buffers[chunk.buffer] = buffer;
            CORE_ASSERT(chunk.pData != nullptr);
            return makeValueSets(chunk);
        }
    }

    bool openBatch()
    {
        Device& gpu = device();
        if (gpu.isBatchOpen)
        {
            return true;
        }
        if (!CORE_ASSERT(gpu.device != VK_NULL_HANDLE))
        {
            return false;
        }
        Batch batch;
        if (!gpu.spareBatches.empty())
        {
            batch = std::move(gpu.spareBatches.back());
            gpu.spareBatches.pop_back();
        }
        else if (!makeBatch(batch))
        {
            return false;
        }
        batch.number = gpu.batch;
        batch.hasCopies = false;
        batch.hasDraws = false;
        batch.pScreen = nullptr;
        batch.isFrame = false;
        gpu.current = std::move(batch);
        gpu.isBatchOpen = begin(gpu.current.copies) && begin(gpu.current.draws) && begin(gpu.current.screen);
        CORE_ASSERT(gpu.isBatchOpen);
        return gpu.isBatchOpen;
    }

    VkCommandBuffer copies()
    {
        if (!openBatch())
        {
            return VK_NULL_HANDLE;
        }
        device().current.hasCopies = true;
        return device().current.copies;
    }

    VkCommandBuffer draws()
    {
        if (!openBatch())
        {
            return VK_NULL_HANDLE;
        }
        if (!device().current.hasDraws)
        {
            device().current.hasDraws = true;
            beginTimedPart(device().current.draws);
        }
        return device().current.draws;
    }

    Garbage& getGarbage()
    {
        (void)openBatch(); // Without one there's no card left to free anything on
        return device().current.garbage;
    }

    void submit(Wait wait)
    {
        Device& gpu = device();
        if (!gpu.calls.empty()) // A clear alone can wait for what's drawn after it
        {
            endPass();
        }
        const Batch& open = gpu.current;
        if (gpu.isBatchOpen && open.hasDraws)
        {
            endTimedPart(open.draws);
        }
        if (gpu.isBatchOpen && (open.hasCopies || open.hasDraws || open.pScreen != nullptr || open.isFrame))
        {
            gpu.isBatchOpen = false;
            gpu.batch++;
            Batch batch = std::move(gpu.current);
            gpu.current = {};
            CORE_ASSERT(batch.number + 1 == gpu.batch);
            if (end(batch) && send(batch))
            {
                gpu.sent.push_back(std::move(batch));
            }
            else
            {
                recycle(std::move(batch));
            }
        }
        collectFinished(wait);
        CORE_ASSERT(wait == Wait::NO || gpu.sent.empty());
    }

    void waitForFrames(std::size_t most)
    {
        Device& gpu = device();
        CORE_ASSERT(most > 0);
        collectFinished(Wait::NO);
        // Bounded: each round takes one off
        while ((std::size_t)std::count_if(gpu.sent.begin(), gpu.sent.end(), [](const Batch& batch) { return batch.isFrame; }) >= most)
        {
            CORE_ASSERT(isFinished(gpu.sent.front(), Wait::FOR_CARD));
            recycleOldest();
        }
    }

    void freeBatches()
    {
        Device& gpu = device();
        CORE_ASSERT(gpu.sent.empty());
        if (gpu.isBatchOpen)
        {
            gpu.isBatchOpen = false;
            (void)end(gpu.current); // It was never sent, so it doesn't matter
            recycle(std::move(gpu.current));
            gpu.current = {};
        }
        std::for_each(gpu.spareChunks.begin(), gpu.spareChunks.end(), freeChunk);
        gpu.spareChunks.clear();
        for (const Batch& batch : gpu.spareBatches)
        {
            for (const std::vector<VkDescriptorPool>* pPools : { &batch.pools, &batch.scenePools, &batch.computePools })
            {
                std::for_each(pPools->begin(), pPools->end(), [&gpu](VkDescriptorPool pool) { gpu.vk.destroyDescriptorPool(gpu.device, pool, nullptr); });
            }
            gpu.vk.destroyCommandPool(gpu.device, batch.pool, nullptr);
            gpu.vk.destroySemaphore(gpu.device, batch.acquired, nullptr);
            gpu.vk.destroyFence(gpu.device, batch.fence, nullptr);
        }
        gpu.spareBatches.clear();
        CORE_ASSERT(!gpu.isBatchOpen);
    }

    bool findRoom(std::size_t size, std::size_t alignment, Room& room)
    {
        Device& gpu = device();
        if (!CORE_ASSERT(size > 0 && alignment > 0) || !openBatch())
        {
            return false;
        }
        std::vector<Chunk>& chunks = gpu.current.chunks;
        const bool hasRoom = !chunks.empty() && (chunks.back().used + alignment - 1) / alignment * alignment + size <= chunks.back().size;
        if (!hasRoom)
        {
            Chunk chunk;
            if (size <= CHUNK_SIZE && !gpu.spareChunks.empty())
            {
                chunk = gpu.spareChunks.back();
                gpu.spareChunks.pop_back();
            }
            else if (!makeChunk(size, chunk))
            {
                return false;
            }
            chunks.push_back(chunk);
        }
        Chunk& last = chunks.back();
        const std::size_t offset = (last.used + alignment - 1) / alignment * alignment;
        CORE_ASSERT(offset + size <= last.size);
        last.used = offset + size;
        room = { last.handle, last.buffer, offset, last.pData + offset, last.sets };
        return true;
    }
}
