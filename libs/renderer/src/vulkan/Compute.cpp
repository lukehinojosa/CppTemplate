#include <algorithm>
#include <cstring>
#include <utility>

#include <core/Assert.h>

#include "Device.h"

namespace renderer
{
    namespace
    {
        constexpr std::uint32_t SETS_PER_POOL = 128;
        constexpr std::uint32_t MOST_GIVEN = 8; // Of each kind to one shader
        constexpr VkDescriptorType TEXTURE = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        constexpr VkDescriptorType PICTURE = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
        constexpr VkDescriptorType BUFFER = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        using Given = ComputeParts::Given;

        ComputeShader* findComputeShader(unsigned int id)
        {
            std::unordered_map<unsigned int, ComputeShader>& shaders = device().computeShaders;
            const auto it = shaders.find(id);
            return it == shaders.end() ? nullptr : &it->second;
        }

        // Textures or pictures come first, and buffers after them
        bool makeGivenLayout(std::size_t pictures, VkDescriptorType kind, std::size_t buffers, VkDescriptorSetLayout& layout)
        {
            const Device& gpu = device();
            std::vector<VkDescriptorSetLayoutBinding> all(pictures + buffers);
            CORE_ASSERT(layout == VK_NULL_HANDLE);
            for (std::size_t i = 0; i < all.size(); i++)
            {
                all[i] = { (std::uint32_t)i, i < pictures ? kind : BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr };
            }
            const VkDescriptorSetLayoutCreateInfo info{ VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO, nullptr, 0, (std::uint32_t)all.size(), all.data() };
            return CORE_ASSERT(pictures <= MOST_GIVEN && buffers <= MOST_GIVEN) &&
                   worked(gpu.vk.createDescriptorSetLayout(gpu.device, &info, nullptr, &layout), "Couldn't describe what a compute shader is given");
        }

        bool makePipeline(ComputeShader& shader)
        {
            const Device& gpu = device();
            const ComputeParts& parts = shader.compute;
            if (!makeGivenLayout(parts.textures.size(), TEXTURE, parts.read.size(), shader.layouts[0]) ||
                !makeGivenLayout(parts.pictures.size(), PICTURE, parts.written.size(), shader.layouts[1]))
            {
                return false;
            }
            const std::array<VkDescriptorSetLayout, 3> sets = { shader.layouts[0], shader.layouts[1], gpu.setLayouts[3] };
            const VkPipelineLayoutCreateInfo layout{ VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO, nullptr, 0, (std::uint32_t)sets.size(), sets.data(), 0, nullptr };
            if (!worked(gpu.vk.createPipelineLayout(gpu.device, &layout, nullptr, &shader.layout), "Couldn't describe what a compute shader is given"))
            {
                return false;
            }
            VkComputePipelineCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
            info.stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
            info.stage.stage = VK_SHADER_STAGE_COMPUTE_BIT;
            info.stage.module = shader.code;
            info.stage.pName = "main";
            info.layout = shader.layout;
            CORE_ASSERT(shader.code != VK_NULL_HANDLE);
            CORE_ASSERT(shader.pipeline == VK_NULL_HANDLE);
            return worked(gpu.vk.createComputePipelines(gpu.device, gpu.pipelineCache, 1, &info, nullptr, &shader.pipeline), "The graphics card can't run a compute shader");
        }

        void release(const ComputeShader& shader)
        {
            Garbage& garbage = getGarbage();
            CORE_ASSERT(isOpen());
            // Freeing none does nothing
            garbage.shaders.push_back(shader.code);
            garbage.pipelines.push_back(shader.pipeline);
            garbage.pipelineLayouts.push_back(shader.layout);
            garbage.setLayouts.insert(garbage.setLayouts.end(), shader.layouts.begin(), shader.layouts.end());
        }

        VkDescriptorSet allocateSet(VkDescriptorSetLayout layout)
        {
            const Device& gpu = device();
            Batch& batch = device().current;
            const std::size_t pool = batch.computes / SETS_PER_POOL;
            CORE_ASSERT(gpu.isBatchOpen);
            CORE_ASSERT(pool <= batch.computePools.size());
            if (pool == batch.computePools.size())
            {
                constexpr std::uint32_t ROOM = SETS_PER_POOL * MOST_GIVEN;
                const std::array<VkDescriptorPoolSize, 3> sizes = { { { TEXTURE, ROOM }, { PICTURE, ROOM }, { BUFFER, ROOM } } };
                const VkDescriptorPoolCreateInfo info{ VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO, nullptr, 0, SETS_PER_POOL, (std::uint32_t)sizes.size(), sizes.data() };
                VkDescriptorPool made = VK_NULL_HANDLE;
                if (!worked(gpu.vk.createDescriptorPool(gpu.device, &info, nullptr, &made), "Couldn't make room for what compute shaders are given"))
                {
                    return VK_NULL_HANDLE;
                }
                batch.computePools.push_back(made);
            }
            const VkDescriptorSetAllocateInfo info{ VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO, nullptr, batch.computePools[pool], 1, &layout };
            VkDescriptorSet set = VK_NULL_HANDLE;
            batch.computes++;
            return worked(gpu.vk.allocateDescriptorSets(gpu.device, &info, &set), "Couldn't make room for what compute shaders are given") ? set : VK_NULL_HANDLE;
        }

        // The first of its sets has what it reads, and the second what it writes
        VkDescriptorSet describeGiven(VkDescriptorSetLayout layout, const std::vector<Given>& pictures, VkDescriptorType kind, const std::vector<Given>& buffers)
        {
            const Device& gpu = device();
            const VkDescriptorSet set = allocateSet(layout);
            std::array<VkDescriptorImageInfo, MOST_GIVEN> images{};
            std::array<VkDescriptorBufferInfo, MOST_GIVEN> places{};
            std::vector<VkWriteDescriptorSet> writes(pictures.size() + buffers.size());
            for (std::size_t i = 0; set != VK_NULL_HANDLE && i < writes.size(); i++)
            {
                const bool isPicture = i < pictures.size();
                const std::size_t which = isPicture ? i : i - pictures.size();
                writes[i].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
                writes[i].dstSet = set;
                writes[i].dstBinding = (std::uint32_t)i;
                writes[i].descriptorCount = 1;
                writes[i].descriptorType = isPicture ? kind : BUFFER;
                if (isPicture)
                {
                    Texture& texture = *findTexture(pictures[which].id);
                    texture.lastUse = gpu.batch;
                    images[which] = kind == TEXTURE ? VkDescriptorImageInfo{ texture.sampler, texture.whole, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL }
                                                    : VkDescriptorImageInfo{ VK_NULL_HANDLE, texture.drawn, VK_IMAGE_LAYOUT_GENERAL };
                    writes[i].pImageInfo = &images[which];
                    continue;
                }
                Buffer& buffer = *findBuffer(buffers[which].id);
                buffer.lastUse = gpu.batch;
                places[which] = { buffer.buffer, 0, VK_WHOLE_SIZE };
                writes[i].pBufferInfo = &places[which];
            }
            if (set != VK_NULL_HANDLE && !writes.empty())
            {
                gpu.vk.updateDescriptorSets(gpu.device, (std::uint32_t)writes.size(), writes.data(), 0, nullptr);
            }
            return set;
        }

        // Whether it has been given all it needs, saying what's missing
        bool isComplete(const ComputeParts& parts)
        {
            const auto isTexture = [](const Given& given) { return findTexture(given.id) != nullptr && getShape(given.id).samples == 1 && !getShape(given.id).isCube; };
            const auto isPicture = [](const Given& given) { return findTexture(given.id) != nullptr && getShape(given.id).isWritten; };
            const auto isBuffer = [](const Given& given) { return findBuffer(given.id) != nullptr && findBuffer(given.id)->isShared; };
            CORE_ASSERT(parts.threads[0] > 0);
            return CORE_ASSERT(std::all_of(parts.textures.begin(), parts.textures.end(), isTexture)) && CORE_ASSERT(std::all_of(parts.pictures.begin(), parts.pictures.end(), isPicture)) &&
                   CORE_ASSERT(std::all_of(parts.read.begin(), parts.read.end(), isBuffer)) && CORE_ASSERT(std::all_of(parts.written.begin(), parts.written.end(), isBuffer));
        }

        // Its values, in memory the card reads them from
        bool writeValues(const ComputeShader& shader, Room& room)
        {
            const std::vector<unsigned char>& values = shader.values[COMPUTE];
            const std::size_t alignment = (std::size_t)device().properties.limits.minUniformBufferOffsetAlignment;
            CORE_ASSERT(alignment > 0);
            if (!findRoom(std::max(values.size(), (std::size_t)1), alignment, room))
            {
                return false;
            }
            CORE_ASSERT(room.pData != nullptr);
            if (!values.empty())
            {
                std::memcpy(room.pData, values.data(), values.size());
            }
            return true;
        }

        void movePictures(VkCommandBuffer commands, const std::vector<Given>& pictures, bool isBefore)
        {
            CORE_ASSERT(commands != VK_NULL_HANDLE);
            for (const Given& picture : pictures)
            {
                const Texture* pTexture = findTexture(picture.id);
                CORE_ASSERT(pTexture != nullptr);
                moveLayout(commands, *pTexture, isBefore ? pTexture->rest : VK_IMAGE_LAYOUT_GENERAL, isBefore ? VK_IMAGE_LAYOUT_GENERAL : pTexture->rest);
            }
        }
    }

    void waitForAll(VkCommandBuffer commands)
    {
        constexpr VkPipelineStageFlags USERS = VK_PIPELINE_STAGE_DRAW_INDIRECT_BIT | VK_PIPELINE_STAGE_VERTEX_INPUT_BIT | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT |
                                               VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT;
        constexpr VkPipelineStageFlags DRAWN = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
        constexpr VkAccessFlags WRITTEN =
            VK_ACCESS_SHADER_WRITE_BIT | VK_ACCESS_TRANSFER_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
        constexpr VkAccessFlags USED = VK_ACCESS_INDIRECT_COMMAND_READ_BIT | VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT | VK_ACCESS_INDEX_READ_BIT | VK_ACCESS_SHADER_READ_BIT |
                                       VK_ACCESS_SHADER_WRITE_BIT | VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_TRANSFER_WRITE_BIT;
        const VkMemoryBarrier barrier{ VK_STRUCTURE_TYPE_MEMORY_BARRIER, nullptr, WRITTEN, USED };
        CORE_ASSERT(commands != VK_NULL_HANDLE);
        device().vk.cmdPipelineBarrier(commands, USERS | DRAWN, USERS, 0, 1, &barrier, 0, nullptr, 0, nullptr);
    }

    unsigned int makeComputeShader(const char* pText)
    {
        Device& gpu = device();
        std::vector<unsigned char> code;
        ComputeShader shader;
        if (!CORE_ASSERT(isOpen()))
        {
            return 0;
        }
        if (!readCompute(pText, Code::SPIRV, shader, code) || !makeModule(code, shader.code) || !makePipeline(shader))
        {
            warn("Couldn't make a compute shader. It has to be a .gpu file from tools/build_shaders.py, not GLSL");
            release(shader);
            return 0;
        }
        const unsigned int id = nextId();
        CORE_ASSERT(id != 0);
        gpu.computeShaders[id] = std::move(shader);
        return id;
    }

    void freeComputeShader(unsigned int id)
    {
        const ComputeShader* pShader = findComputeShader(id);
        if (pShader != nullptr)
        {
            CORE_ASSERT(pShader->pipeline != VK_NULL_HANDLE);
            release(*pShader);
            device().computeShaders.erase(id);
        }
    }

    bool setComputeValue(unsigned int id, const char* pName, const void* pItems, std::size_t itemSize, int count)
    {
        ComputeShader* pShader = findComputeShader(id);
        const int uniform = pShader != nullptr ? findUniform(*pShader, pName) : -1;
        if (uniform < 0)
        {
            return false;
        }
        CORE_ASSERT(itemSize > 0);
        setUniform(*pShader, uniform, pItems, itemSize, count);
        return true;
    }

    bool giveBuffer(unsigned int id, const char* pName, unsigned int buffer)
    {
        ComputeShader* pShader = findComputeShader(id);
        CORE_ASSERT(buffer == 0 || findBuffer(buffer) != nullptr);
        return pShader != nullptr && (give(pShader->compute.read, pName, buffer) || give(pShader->compute.written, pName, buffer));
    }

    bool giveTexture(unsigned int id, const char* pName, unsigned int texture)
    {
        ComputeShader* pShader = findComputeShader(id);
        CORE_ASSERT(texture == 0 || findTexture(texture) != nullptr);
        return pShader != nullptr && give(pShader->compute.textures, pName, texture);
    }

    bool givePicture(unsigned int id, const char* pName, unsigned int texture)
    {
        ComputeShader* pShader = findComputeShader(id);
        CORE_ASSERT(texture == 0 || findTexture(texture) != nullptr);
        return pShader != nullptr && give(pShader->compute.pictures, pName, texture);
    }

    void compute(unsigned int id, const std::array<std::uint32_t, 3>& threads)
    {
        const Device& gpu = device();
        const ComputeShader* pShader = findComputeShader(id);
        Room room;
        if (!CORE_ASSERT(pShader != nullptr) || !isComplete(pShader->compute) || threads[0] * threads[1] * threads[2] == 0)
        {
            return;
        }
        endPass();
        VkCommandBuffer commands = draws();
        const ComputeParts& parts = pShader->compute;
        if (commands == VK_NULL_HANDLE || !writeValues(*pShader, room))
        {
            return;
        }
        const std::array<VkDescriptorSet, 3> sets = { describeGiven(pShader->layouts[0], parts.textures, TEXTURE, parts.read),
                                                      describeGiven(pShader->layouts[1], parts.pictures, PICTURE, parts.written), room.sets[FRAGMENT] };
        if (sets[0] == VK_NULL_HANDLE || sets[1] == VK_NULL_HANDLE)
        {
            return;
        }
        const std::uint32_t offset = (std::uint32_t)room.offset;
        std::array<std::uint32_t, 3> groups{};
        std::transform(threads.begin(), threads.end(), parts.threads.begin(), groups.begin(), [](std::uint32_t all, std::uint32_t each) { return (all + each - 1) / each; });
        waitForAll(commands);
        movePictures(commands, parts.pictures, true);
        gpu.vk.cmdBindPipeline(commands, VK_PIPELINE_BIND_POINT_COMPUTE, pShader->pipeline);
        gpu.vk.cmdBindDescriptorSets(commands, VK_PIPELINE_BIND_POINT_COMPUTE, pShader->layout, 0, (std::uint32_t)sets.size(), sets.data(), 1, &offset);
        gpu.vk.cmdDispatch(commands, groups[0], groups[1], groups[2]);
        movePictures(commands, parts.pictures, false);
        waitForAll(commands);
    }

    unsigned int makeBufferReader(std::size_t size)
    {
        return makeReader(size);
    }

    void freeBufferReader(unsigned int reader)
    {
        freeReader(reader);
    }

    bool startReadingBuffer(unsigned int id, unsigned int buffer, std::size_t offset, std::size_t size)
    {
        Device& gpu = device();
        const auto it = gpu.readers.find(id);
        Buffer* pBuffer = findBuffer(buffer);
        if (it == gpu.readers.end() || !CORE_ASSERT(pBuffer != nullptr && pBuffer->isShared) || !CORE_ASSERT(size > 0 && offset + size <= pBuffer->size && size <= it->second.buffer.size))
        {
            return false;
        }
        endPass();
        VkCommandBuffer commands = draws();
        if (commands == VK_NULL_HANDLE)
        {
            return false;
        }
        const VkBufferCopy part{ offset, 0, size };
        const VkMemoryBarrier barrier{ VK_STRUCTURE_TYPE_MEMORY_BARRIER, nullptr, VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_HOST_READ_BIT };
        waitForAll(commands);
        gpu.vk.cmdCopyBuffer(commands, pBuffer->buffer, it->second.buffer.buffer, 1, &part);
        gpu.vk.cmdPipelineBarrier(commands, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_HOST_BIT, 0, 1, &barrier, 0, nullptr, 0, nullptr);
        pBuffer->lastUse = gpu.batch;
        it->second.batch = gpu.batch;
        return true;
    }

    bool finishReadingBuffer(unsigned int reader, void* pData, std::size_t size, bool waits)
    {
        const auto it = device().readers.find(reader);
        if (waits && it != device().readers.end() && it->second.batch > device().finished)
        {
            waitForReaders();
        }
        return finishReading(reader, pData, size);
    }
}
