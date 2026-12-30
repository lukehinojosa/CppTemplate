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

        bool makePipeline(ComputeWay& shader, bool followsRays)
        {
            const Device& gpu = device();
            const ComputeParts& parts = shader.compute;
            if (!makeGivenLayout(parts.textures.size(), TEXTURE, parts.read.size(), shader.layouts[0]) ||
                !makeGivenLayout(parts.pictures.size(), PICTURE, parts.written.size(), shader.layouts[1]))
            {
                return false;
            }
            const std::array<VkDescriptorSetLayout, 4> sets = { shader.layouts[0], shader.layouts[1], gpu.setLayouts[3], gpu.setLayouts[0] };
            const VkPipelineLayoutCreateInfo layout{ VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO, nullptr, 0, followsRays ? 4u : 3u, sets.data(), 0, nullptr };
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

        bool makeWay(const char* pText, Code wanted, ComputeWay& way)
        {
            std::vector<unsigned char> code;
            CORE_ASSERT(way.pipeline == VK_NULL_HANDLE);
            return readCompute(pText, wanted, way, code) && makeModule(code, way.code) && makePipeline(way, wanted == Code::SPIRV_RAYS);
        }

        void release(const ComputeShader& shader)
        {
            Garbage& garbage = getGarbage();
            CORE_ASSERT(isOpen());
            for (const ComputeWay* pWay : { &shader.plain, &shader.rays })
            {
                // Freeing none does nothing
                garbage.shaders.push_back(pWay->code);
                garbage.pipelines.push_back(pWay->pipeline);
                garbage.pipelineLayouts.push_back(pWay->layout);
                garbage.setLayouts.insert(garbage.setLayouts.end(), pWay->layouts.begin(), pWay->layouts.end());
            }
        }

        bool setValue(ComputeWay& way, const char* pName, const void* pItems, std::size_t itemSize, int count)
        {
            const int uniform = findUniform(way, pName);
            CORE_ASSERT(itemSize > 0);
            if (uniform >= 0)
            {
                setUniform(way, uniform, pItems, itemSize, count);
            }
            return uniform >= 0;
        }

        // Both of its ways have places of their own, and either can lack one that the other has
        bool giveBoth(ComputeShader* pShader, std::vector<Given> ComputeParts::*pKind, const char* pName, unsigned int id)
        {
            CORE_ASSERT(pName != nullptr);
            if (pShader == nullptr)
            {
                return false;
            }
            const bool isInPlain = give(pShader->plain.compute.*pKind, pName, id);
            return give(pShader->rays.compute.*pKind, pName, id) || isInPlain;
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
        bool writeValues(const ComputeWay& shader, Room& room)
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
        ComputeShader shader;
        if (!CORE_ASSERT(isOpen()))
        {
            return 0;
        }
        const bool isMade = makeWay(pText, Code::SPIRV, shader.plain);
        // Few follow rays, so having no way that does is no mistake
        const bool hasBroken = isMade && gpu.hasRays && !makeWay(pText, Code::SPIRV_RAYS, shader.rays) && shader.rays.code != VK_NULL_HANDLE;
        if (!isMade || hasBroken)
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
            CORE_ASSERT(pShader->plain.pipeline != VK_NULL_HANDLE);
            release(*pShader);
            device().computeShaders.erase(id);
        }
    }

    bool setComputeValue(unsigned int id, const char* pName, const void* pItems, std::size_t itemSize, int count)
    {
        ComputeShader* pShader = findComputeShader(id);
        if (pShader == nullptr)
        {
            return false;
        }
        CORE_ASSERT(pItems != nullptr);
        const bool isInPlain = setValue(pShader->plain, pName, pItems, itemSize, count);
        return setValue(pShader->rays, pName, pItems, itemSize, count) || isInPlain;
    }

    bool giveBuffer(unsigned int id, const char* pName, unsigned int buffer)
    {
        ComputeShader* pShader = findComputeShader(id);
        CORE_ASSERT(buffer == 0 || findBuffer(buffer) != nullptr);
        const bool isRead = giveBoth(pShader, &ComputeParts::read, pName, buffer);
        return giveBoth(pShader, &ComputeParts::written, pName, buffer) || isRead;
    }

    bool giveTexture(unsigned int id, const char* pName, unsigned int texture)
    {
        ComputeShader* pShader = findComputeShader(id);
        CORE_ASSERT(texture == 0 || findTexture(texture) != nullptr);
        return giveBoth(pShader, &ComputeParts::textures, pName, texture);
    }

    bool givePicture(unsigned int id, const char* pName, unsigned int texture)
    {
        ComputeShader* pShader = findComputeShader(id);
        CORE_ASSERT(texture == 0 || findTexture(texture) != nullptr);
        return giveBoth(pShader, &ComputeParts::pictures, pName, texture);
    }

    void compute(unsigned int id, const std::array<std::uint32_t, 3>& threads)
    {
        const Device& gpu = device();
        const ComputeShader* pShader = findComputeShader(id);
        Room room;
        if (!CORE_ASSERT(pShader != nullptr) || threads[0] * threads[1] * threads[2] == 0)
        {
            return;
        }
        const VkDescriptorSet scene = gpu.state.followsRays && pShader->rays.pipeline != VK_NULL_HANDLE ? findRayScene() : VK_NULL_HANDLE;
        const ComputeWay& way = scene != VK_NULL_HANDLE ? pShader->rays : pShader->plain;
        const ComputeParts& parts = way.compute;
        if (!isComplete(parts))
        {
            return;
        }
        endPass();
        VkCommandBuffer commands = draws();
        if (commands == VK_NULL_HANDLE || !writeValues(way, room))
        {
            return;
        }
        const std::array<VkDescriptorSet, 4> sets = { describeGiven(way.layouts[0], parts.textures, TEXTURE, parts.read),
                                                      describeGiven(way.layouts[1], parts.pictures, PICTURE, parts.written), room.sets[FRAGMENT], scene };
        if (sets[0] == VK_NULL_HANDLE || sets[1] == VK_NULL_HANDLE)
        {
            return;
        }
        const std::uint32_t offset = (std::uint32_t)room.offset;
        std::array<std::uint32_t, 3> groups{};
        std::transform(threads.begin(), threads.end(), parts.threads.begin(), groups.begin(), [](std::uint32_t all, std::uint32_t each) { return (all + each - 1) / each; });
        waitForAll(commands);
        movePictures(commands, parts.pictures, true);
        gpu.vk.cmdBindPipeline(commands, VK_PIPELINE_BIND_POINT_COMPUTE, way.pipeline);
        gpu.vk.cmdBindDescriptorSets(commands, VK_PIPELINE_BIND_POINT_COMPUTE, way.layout, 0, scene != VK_NULL_HANDLE ? 4 : 3, sets.data(), 1, &offset);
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

    bool finishReadingBuffer(unsigned int reader, std::size_t size, bool waits, const std::function<void(const void* pFound)>& take)
    {
        const auto it = device().readers.find(reader);
        if (it == device().readers.end() || it->second.batch == 0 || !CORE_ASSERT(take != nullptr) || !CORE_ASSERT(size <= it->second.buffer.size))
        {
            return false;
        }
        if (waits && it->second.batch > device().finished)
        {
            waitForReaders();
        }
        if (it->second.batch > device().finished)
        {
            return false;
        }
        take(it->second.buffer.memory.pData);
        it->second.batch = 0;
        return true;
    }
}
