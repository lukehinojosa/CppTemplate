#include <algorithm>
#include <cstring>

#include <core/Assert.h>

#include "Device.h"

namespace renderer
{
    namespace
    {
        constexpr std::uint32_t SETS_PER_POOL = 64;
        constexpr std::size_t CONSTANT_ALIGNMENT = 16;

        TextureShape getTargetShape()
        {
            const Target* pTarget = findTarget(device().target);
            CORE_ASSERT(pTarget != nullptr);
            return pTarget != nullptr ? getShape(pTarget->color != 0 ? pTarget->color : pTarget->depth) : TextureShape{};
        }

        // What raylib asks for can be larger than the window for the one frame in which that shrinks
        Region fitView(const Region& view, const TextureShape& shape)
        {
            CORE_ASSERT(view.width >= 0 && view.height >= 0);
            if (device().target != WINDOW || !device().isWindowResized)
            {
                return view;
            }
            CORE_ASSERT(shape.width > 0 && shape.height > 0);
            const int x = std::clamp(view.x, 0, shape.width);
            const int y = std::clamp(view.y, 0, shape.height);
            return { x, y, std::min(view.width, shape.width - x), std::min(view.height, shape.height - y) };
        }

        // False when nothing would show
        bool describeView(Call& call)
        {
            const DrawState& state = device().state;
            const TextureShape shape = getTargetShape();
            const Region view = fitView(state.viewport, shape);
            CORE_ASSERT(shape.width > 0 && shape.height > 0);
            CORE_ASSERT(view.width >= 0 && view.height >= 0);
            // Headsets' pictures can be larger than what's in use of them
            const Target* pTarget = findTarget(device().target);
            const Region whole = pTarget != nullptr && pTarget->startsAtTop ? view : Region{ 0, 0, shape.width, shape.height };
            const Region& asked = state.hasScissor ? state.scissor : whole;
            const int left = std::clamp(asked.x, 0, shape.width);
            const int low = std::clamp(asked.y, 0, shape.height);
            const int right = std::clamp(asked.x + asked.width, left, shape.width);
            const int high = std::clamp(asked.y + asked.height, low, shape.height);
            if (right == left || high == low || view.width <= 0 || view.height <= 0)
            {
                return false;
            }
            call.viewport = view;
            call.scissor = { left, low, right - left, high - low };
            const bool isShifted = state.shift.target == device().target;
            call.shiftX = isShifted ? state.shift.x : 0.0f;
            call.shiftY = isShifted ? state.shift.y : 0.0f;
            return true;
        }

        VkSampler chooseSampler(Texture& texture)
        {
            const Shift& shift = device().state.shift;
            CORE_ASSERT(texture.sampler != VK_NULL_HANDLE);
            if (shift.target != device().target || shift.levelOffset == 0.0f || !texture.sampling.usesLevels)
            {
                return texture.sampler;
            }
            if (texture.finer == VK_NULL_HANDLE || texture.finerBy != shift.levelOffset)
            {
                Sampling sampling = texture.sampling;
                sampling.levelOffset += shift.levelOffset;
                texture.finer = findSampler(sampling);
                texture.finerBy = shift.levelOffset;
            }
            CORE_ASSERT(texture.finer != VK_NULL_HANDLE);
            return texture.finer;
        }

        bool isSameSet(const TextureSet& a, const TextureSet& b)
        {
            return a.count == b.count && std::equal(a.textures.begin(), a.textures.begin() + (std::ptrdiff_t)a.count, b.textures.begin(), [](const VkDescriptorImageInfo& x, const VkDescriptorImageInfo& y)
            {
                return x.imageView == y.imageView && x.sampler == y.sampler;
            });
        }

        bool allocateSet(TextureSet& wanted)
        {
            Device& gpu = device();
            Batch& batch = gpu.current;
            const std::size_t pool = batch.textureSets.size() / SETS_PER_POOL;
            CORE_ASSERT(gpu.isBatchOpen);
            CORE_ASSERT(pool <= batch.pools.size());
            if (pool == batch.pools.size())
            {
                const VkDescriptorPoolSize size{ VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, SETS_PER_POOL * (std::uint32_t)MAX_TEXTURES };
                const VkDescriptorPoolCreateInfo info{ VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO, nullptr, 0, SETS_PER_POOL, 1, &size };
                VkDescriptorPool made = VK_NULL_HANDLE;
                if (!worked(gpu.vk.createDescriptorPool(gpu.device, &info, nullptr, &made), "Couldn't make room for shaders' textures"))
                {
                    return false;
                }
                batch.pools.push_back(made);
            }
            const VkDescriptorSetAllocateInfo info{ VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO, nullptr, batch.pools[pool], 1, &gpu.setLayouts[2] };
            return worked(gpu.vk.allocateDescriptorSets(gpu.device, &info, &wanted.set), "Couldn't make room for shaders' textures");
        }

        // Draws with the same textures share a set
        VkDescriptorSet findTextureSet(TextureSet& wanted)
        {
            Device& gpu = device();
            std::vector<TextureSet>& known = gpu.current.textureSets;
            const auto it = std::find_if(known.rbegin(), known.rend(), [&wanted](const TextureSet& set) { return isSameSet(set, wanted); });
            if (it != known.rend())
            {
                return it->set;
            }
            if (!allocateSet(wanted))
            {
                return VK_NULL_HANDLE;
            }
            std::array<VkWriteDescriptorSet, MAX_TEXTURES> writes{};
            CORE_ASSERT(wanted.count > 0 && wanted.count <= writes.size());
            CORE_ASSERT(wanted.set != VK_NULL_HANDLE);
            for (std::size_t i = 0; i < wanted.count; i++)
            {
                writes[i].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
                writes[i].dstSet = wanted.set;
                writes[i].dstBinding = (std::uint32_t)i;
                writes[i].descriptorCount = 1;
                writes[i].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
                writes[i].pImageInfo = &wanted.textures[i];
            }
            gpu.vk.updateDescriptorSets(gpu.device, (std::uint32_t)wanted.count, writes.data(), 0, nullptr);
            known.push_back(wanted);
            return wanted.set;
        }

        bool describeTextures(Call& call, const Shader& shader)
        {
            Device& gpu = device();
            TextureSet wanted;
            CORE_ASSERT(shader.textureKinds.size() <= MAX_TEXTURES);
            CORE_ASSERT(call.textures == VK_NULL_HANDLE);
            for (std::size_t i = 0; i < shader.textureKinds.size(); i++)
            {
                const TextureKind kind = shader.textureKinds[i];
                Texture* pTexture = findTexture(gpu.boundTextures[shader.textures[i]]);
                const bool fits = pTexture != nullptr && pTexture->shape.samples == 1 && pTexture->shape.isCube == (kind == TextureKind::CUBE) &&
                                  pTexture->sampling.comparesDepth == (kind == TextureKind::COMPARED) && pTexture->pictures == (kind == TextureKind::EYES ? EYES : 1);
                const bool isForEyes = kind == TextureKind::EYES;
                pTexture = fits ? pTexture : isForEyes ? nullptr : findTexture(gpu.fallbacks[(std::size_t)kind]);
                if (!CORE_ASSERT(pTexture != nullptr))
                {
                    return false;
                }
                pTexture->lastUse = gpu.batch;
                wanted.textures[i] = { chooseSampler(*pTexture), pTexture->whole, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL };
            }
            wanted.count = shader.textureKinds.size();
            if (wanted.count == 0)
            {
                return true;
            }
            call.textures = findTextureSet(wanted);
            return call.textures != VK_NULL_HANDLE;
        }

        // An input that's the same for every vertex still has to come from a buffer
        bool writeConstant(std::size_t input, Input& given)
        {
            Room room;
            CORE_ASSERT(input < MAX_INPUTS);
            CORE_ASSERT(given.element == Element::NONE);
            if (!findRoom(sizeof(Color), CONSTANT_ALIGNMENT, room))
            {
                return false;
            }
            std::memcpy(room.pData, &device().constantInputs[input], sizeof(Color));
            given.buffer = room.id;
            given.offset = room.offset;
            return true;
        }

        bool describeBuffers(Call& call, const Shader& shader, const Geometry& geometry)
        {
            Device& gpu = device();
            CORE_ASSERT(shader.inputs.size() <= MAX_INPUTS);
            CORE_ASSERT(call.bufferCount == 0);
            for (const std::pair<std::string, int>& input : shader.inputs)
            {
                Input given = geometry.inputs[(std::size_t)input.second];
                if (given.element == Element::NONE && !writeConstant((std::size_t)input.second, given))
                {
                    return false;
                }
                Buffer* pBuffer = findBuffer(given.buffer);
                if (!CORE_ASSERT(pBuffer != nullptr) || !CORE_ASSERT(given.offset < pBuffer->size))
                {
                    return false;
                }
                pBuffer->lastUse = gpu.batch;
                call.buffers[call.bufferCount] = pBuffer->buffer;
                call.offsets[call.bufferCount] = given.offset;
                call.bufferCount++;
            }
            if (call.what.counts != 0)
            {
                Buffer* pCounts = findBuffer(call.what.counts);
                if (!CORE_ASSERT(pCounts != nullptr && pCounts->isShared) || !CORE_ASSERT(call.what.indexSize == IndexSize::NONE))
                {
                    return false;
                }
                pCounts->lastUse = gpu.batch;
                call.counts = pCounts->buffer;
            }
            if (call.what.indexSize == IndexSize::NONE)
            {
                return true;
            }
            Buffer* pIndices = findBuffer(geometry.indices);
            if (!CORE_ASSERT(pIndices != nullptr))
            {
                return false;
            }
            pIndices->lastUse = gpu.batch;
            call.indices = pIndices->buffer;
            return true;
        }

        std::size_t roundUp(std::size_t size, std::size_t alignment)
        {
            CORE_ASSERT(alignment > 0);
            return (size + alignment - 1) / alignment * alignment;
        }

        bool writeValues(Shader& shader)
        {
            Device& gpu = device();
            const std::size_t alignment = (std::size_t)gpu.properties.limits.minUniformBufferOffsetAlignment;
            const std::size_t fragmentPlace = roundUp(shader.values[VERTEX].size(), alignment);
            const std::size_t eyesPlace = fragmentPlace + roundUp(shader.values[FRAGMENT].size(), alignment);
            const std::size_t size = eyesPlace + (shader.drawsBothEyes ? sizeof(EyeMoves) : 0);
            Room room;
            if (!findRoom(std::max(size, (std::size_t)1), alignment, room))
            {
                return false;
            }
            if (!shader.values[VERTEX].empty())
            {
                std::memcpy(room.pData, shader.values[VERTEX].data(), shader.values[VERTEX].size());
            }
            if (!shader.values[FRAGMENT].empty())
            {
                std::memcpy(room.pData + fragmentPlace, shader.values[FRAGMENT].data(), shader.values[FRAGMENT].size());
            }
            if (shader.drawsBothEyes)
            {
                std::memcpy(room.pData + eyesPlace, &gpu.eyeMoves, sizeof(EyeMoves));
            }
            shader.offsets = { (std::uint32_t)room.offset, (std::uint32_t)(room.offset + fragmentPlace) };
            shader.eyesOffset = shader.drawsBothEyes ? (std::uint32_t)(room.offset + eyesPlace) : 0;
            shader.sets = room.sets;
            shader.batch = gpu.batch;
            shader.eyesVersion = gpu.eyesVersion;
            shader.hasChanged = false;
            CORE_ASSERT(shader.sets[VERTEX] != VK_NULL_HANDLE);
            CORE_ASSERT(shader.offsets[VERTEX] % alignment == 0);
            return true;
        }

        bool describeValues(Call& call, Shader& shader)
        {
            const Device& gpu = device();
            const bool areEyesMoved = shader.drawsBothEyes && shader.eyesVersion != gpu.eyesVersion;
            CORE_ASSERT(gpu.state.shader != 0);
            if ((shader.hasChanged || areEyesMoved || shader.batch != gpu.batch) && !writeValues(shader))
            {
                return false;
            }
            call.values = shader.sets;
            call.valueOffsets = shader.offsets;
            call.eyesOffset = shader.eyesOffset;
            return true;
        }

        // Vulkan counts rows from the top. Pictures that are stored upside down have their bottom row there.
        void setView(VkCommandBuffer commands, const Call& call, int height)
        {
            const Functions& vk = device().vk;
            const Region& view = call.viewport;
            const Region& scissor = call.scissor;
            const bool isRightWayUp = call.key.target.isRightWayUp != 0;
            CORE_ASSERT(height > 0);
            CORE_ASSERT(view.width > 0 && view.height > 0);
            VkViewport viewport{ (float)view.x + call.shiftX, (float)(view.y + view.height) + call.shiftY, (float)view.width, -(float)view.height, 0.0f, 1.0f };
            VkRect2D area{ { scissor.x, scissor.y }, { (std::uint32_t)scissor.width, (std::uint32_t)scissor.height } };
            if (isRightWayUp)
            {
                viewport.y = (float)(height - view.y - view.height) - call.shiftY;
                viewport.height = (float)view.height;
                area.offset.y = height - scissor.y - scissor.height;
            }
            vk.cmdSetViewport(commands, 0, 1, &viewport);
            vk.cmdSetScissor(commands, 0, 1, &area);
        }

        bool isSameView(const Call& a, const Call& b)
        {
            return a.shiftX == b.shiftX && a.shiftY == b.shiftY && std::memcmp(&a.viewport, &b.viewport, sizeof(Region)) == 0 && std::memcmp(&a.scissor, &b.scissor, sizeof(Region)) == 0;
        }

        // What's the same as for the draw before is left as it is
        void bindSets(VkCommandBuffer commands, const Call& call, const Call* pLast)
        {
            const Device& gpu = device();
            CORE_ASSERT(call.values[VERTEX] != VK_NULL_HANDLE);
            CORE_ASSERT(gpu.pipelineLayout != VK_NULL_HANDLE);
            if (pLast == nullptr || call.values != pLast->values || call.valueOffsets != pLast->valueOffsets || call.eyesOffset != pLast->eyesOffset)
            {
                const std::array<std::uint32_t, 2> offsets = { call.valueOffsets[VERTEX], call.eyesOffset };
                gpu.vk.cmdBindDescriptorSets(commands, VK_PIPELINE_BIND_POINT_GRAPHICS, gpu.pipelineLayout, 1, 1, &call.values[VERTEX], (std::uint32_t)offsets.size(),
                                             offsets.data());
                gpu.vk.cmdBindDescriptorSets(commands, VK_PIPELINE_BIND_POINT_GRAPHICS, gpu.pipelineLayout, 3, 1, &call.values[FRAGMENT], 1,
                                             &call.valueOffsets[FRAGMENT]);
            }
            if (call.scene != VK_NULL_HANDLE && (pLast == nullptr || call.scene != pLast->scene))
            {
                gpu.vk.cmdBindDescriptorSets(commands, VK_PIPELINE_BIND_POINT_GRAPHICS, gpu.pipelineLayout, 0, 1, &call.scene, 0, nullptr);
            }
            if (call.textures != VK_NULL_HANDLE && (pLast == nullptr || call.textures != pLast->textures))
            {
                gpu.vk.cmdBindDescriptorSets(commands, VK_PIPELINE_BIND_POINT_GRAPHICS, gpu.pipelineLayout, 2, 1, &call.textures, 0, nullptr);
            }
        }

        void drawCall(VkCommandBuffer commands, const Call& call)
        {
            const Functions& vk = device().vk;
            const Draw& what = call.what;
            CORE_ASSERT(commands != VK_NULL_HANDLE);
            CORE_ASSERT(what.count > 0 && what.copies > 0);
            if (call.bufferCount > 0)
            {
                vk.cmdBindVertexBuffers(commands, 0, call.bufferCount, call.buffers.data(), call.offsets.data());
            }
            if (call.counts != VK_NULL_HANDLE)
            {
                vk.cmdDrawIndirect(commands, call.counts, what.countsOffset, 1, 0);
                return;
            }
            if (what.indexSize == IndexSize::NONE)
            {
                vk.cmdDraw(commands, what.count, what.copies, what.first, 0);
                return;
            }
            vk.cmdBindIndexBuffer(commands, call.indices, 0, what.indexSize == IndexSize::TWO_BYTES ? VK_INDEX_TYPE_UINT16 : VK_INDEX_TYPE_UINT32);
            vk.cmdDrawIndexed(commands, what.count, what.copies, what.first, what.firstVertex, 0);
        }
    }

    DrawState& getState()
    {
        return device().state;
    }

    void bindTexture(std::size_t place, unsigned int texture)
    {
        if (CORE_ASSERT(place < MAX_TEXTURES))
        {
            device().boundTextures[place] = texture;
        }
    }

    void setConstantInput(std::size_t input, const Color& value)
    {
        if (CORE_ASSERT(input < MAX_INPUTS))
        {
            device().constantInputs[input] = value;
        }
    }

    void drawCalls(VkCommandBuffer commands, const TargetKind& target, int height)
    {
        Device& gpu = device();
        const Call* pLast = nullptr;
        VkPipeline inUse = VK_NULL_HANDLE;
        CORE_ASSERT(commands != VK_NULL_HANDLE);
        CORE_ASSERT(height > 0);
        for (Call& call : gpu.calls)
        {
            if (call.times != VK_NULL_HANDLE)
            {
                noteTimes(commands, call);
                continue;
            }
            call.key.target = target;
            const VkPipeline pipeline = findPipeline(call.key);
            if (pipeline == VK_NULL_HANDLE)
            {
                continue;
            }
            if (pipeline != inUse)
            {
                gpu.vk.cmdBindPipeline(commands, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
                inUse = pipeline;
            }
            if (pLast == nullptr || !isSameView(call, *pLast))
            {
                setView(commands, call, height);
            }
            bindSets(commands, call, pLast);
            drawCall(commands, call);
            pLast = &call;
        }
    }

    void draw(const Geometry& geometry, const Draw& what)
    {
        Device& gpu = device();
        CORE_ASSERT(isOpen());
        CORE_ASSERT(gpu.calls.empty() || findTarget(gpu.target) != nullptr);
        Shader* pShader = findShader(gpu.state.shader);
        if (pShader == nullptr || what.count == 0 || what.copies == 0)
        {
            return;
        }
        if (gpu.target == WINDOW)
        {
            fitWindowTarget();
        }
        const Target* pTarget = findTarget(gpu.target);
        const bool hasPicture = pTarget != nullptr && (findTexture(pTarget->color) != nullptr || findTexture(pTarget->depth) != nullptr);
        if (!hasPicture || !openBatch())
        {
            return;
        }
        Call call{};
        call.what = what;
        if (!describeView(call) || !describeTextures(call, *pShader) || !describeBuffers(call, *pShader, geometry) || !describeValues(call, *pShader))
        {
            return;
        }
        call.key = describePipeline(gpu.state, geometry, what.primitive, *pShader, describeTarget(*pTarget));
        call.scene = gpu.state.followsRays && pShader->rays != VK_NULL_HANDLE ? findRayScene() : VK_NULL_HANDLE;
        call.key.followsRays = call.scene != VK_NULL_HANDLE ? 1 : 0;
        gpu.calls.push_back(call);
    }
}
