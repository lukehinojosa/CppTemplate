#include "renderer/Rays.h"

#include <algorithm>
#include <cstring>

#include <core/Assert.h>

#include "Device.h"

namespace renderer
{
    namespace
    {
        constexpr std::size_t ADDRESS_ALIGNMENT = 256; // As much as any card asks for
        constexpr std::uint32_t SCENES_PER_POOL = 4;
        constexpr std::uint32_t NO_PICTURE = 0xffffffff;
        constexpr std::size_t PLACES = 0; // Where raylib's inputs have each part of a corner
        constexpr std::size_t TEXTURE_PLACES = 1;
        constexpr std::size_t NORMALS = 2;
        constexpr std::size_t COLORS = 3;
        constexpr std::size_t BAKED_PLACES = 5;
        constexpr VkAccessFlags READING = VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR;
        constexpr VkAccessFlags WRITING = VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR;
        constexpr VkPipelineStageFlags SORTING = VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR;
        constexpr VkPipelineStageFlags FOLLOWING = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT;
        constexpr VkShaderStageFlags FOLLOWERS = VK_SHADER_STAGE_FRAGMENT_BIT | VK_SHADER_STAGE_COMPUTE_BIT;
        constexpr std::uint32_t FIRST_BUFFER = 4; // Where shaders find what setRayBuffers() gave

        // Where a solid's corners are and what it's like, laid out as in shaders/rays.hlsli
        struct SolidValues
        {
            std::array<VkDeviceAddress, 6> lists{}; // Places, normals, texture places, baked places, colours and indices
            std::array<std::uint32_t, 4> pictures{};
            std::uint32_t bumps = NO_PICTURE;
            std::uint32_t marks = 0;
            std::uint32_t strides = 0; // Of the places, normals, texture places and colours, a byte each
            std::uint32_t firstVertex = 0;
            std::array<float, 4> color{};
            std::array<float, 4> numbers{};
            std::array<float, 4> glow{};
        };
        static_assert(sizeof(SolidValues) == 128);

        VkDeviceAddress getAddress(VkBuffer buffer)
        {
            const Device& gpu = device();
            CORE_ASSERT(gpu.hasRays);
            CORE_ASSERT(buffer != VK_NULL_HANDLE);
            const VkBufferDeviceAddressInfo info{ VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO, nullptr, buffer };
            return gpu.vk.getBufferDeviceAddressKHR(gpu.device, &info);
        }

        // 0 when the geometry has no such input
        VkDeviceAddress getAddress(const Geometry& geometry, std::size_t input)
        {
            CORE_ASSERT(input < MAX_INPUTS);
            const Input& given = geometry.inputs[input];
            Buffer* pBuffer = given.element != Element::NONE ? findBuffer(given.buffer) : nullptr;
            if (pBuffer == nullptr)
            {
                return 0;
            }
            CORE_ASSERT(given.offset < pBuffer->size);
            pBuffer->lastUse = device().batch;
            return getAddress(pBuffer->buffer) + given.offset;
        }

        // Holds back what sorts or reads until everything it needs is in place
        void wait(VkCommandBuffer commands, VkPipelineStageFlags earlier, VkAccessFlags written, VkPipelineStageFlags later, VkAccessFlags read)
        {
            const VkMemoryBarrier barrier{ VK_STRUCTURE_TYPE_MEMORY_BARRIER, nullptr, written, read };
            CORE_ASSERT(commands != VK_NULL_HANDLE);
            CORE_ASSERT(earlier != 0 && later != 0);
            device().vk.cmdPipelineBarrier(commands, earlier, later, 0, 1, &barrier, 0, nullptr, 0, nullptr);
        }

        void release(RayStructure& sorted)
        {
            if (sorted.structure != VK_NULL_HANDLE)
            {
                getGarbage().structures.push_back(sorted.structure);
            }
            if (sorted.memory.buffer != VK_NULL_HANDLE)
            {
                renderer::release(sorted.memory);
            }
            sorted = {};
            CORE_ASSERT(sorted.structure == VK_NULL_HANDLE);
        }

        bool makeStructure(VkAccelerationStructureTypeKHR type, VkDeviceSize size, RayStructure& made)
        {
            Device& gpu = device();
            CORE_ASSERT(size > 0);
            CORE_ASSERT(made.structure == VK_NULL_HANDLE);
            made.memory.size = (std::size_t)size;
            if (!makeHandle(made.memory, MemoryUse::CARD, VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR))
            {
                return false;
            }
            VkAccelerationStructureCreateInfoKHR info{};
            info.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR;
            info.buffer = made.memory.buffer;
            info.size = size;
            info.type = type;
            if (!worked(gpu.vk.createAccelerationStructureKHR(gpu.device, &info, nullptr, &made.structure), "Couldn't make room for what rays meet"))
            {
                made.structure = VK_NULL_HANDLE;
                release(made);
                return false;
            }
            return true;
        }

        bool fitScratch(VkDeviceSize size)
        {
            Buffer& scratch = device().rayScratch;
            CORE_ASSERT(size > 0);
            if (scratch.size >= size)
            {
                return true;
            }
            if (scratch.buffer != VK_NULL_HANDLE)
            {
                renderer::release(scratch);
            }
            scratch = {};
            scratch.size = (std::size_t)(size + size / 2);
            const bool isMade = makeHandle(scratch, MemoryUse::CARD);
            scratch.size = isMade ? scratch.size : 0;
            return isMade;
        }

        // Everything that sorts goes one after another, as they share the scratch memory
        bool sort(VkAccelerationStructureBuildGeometryInfoKHR& info, std::uint32_t count, VkDeviceSize scratchSize)
        {
            VkCommandBuffer commands = copies();
            CORE_ASSERT(info.dstAccelerationStructure != VK_NULL_HANDLE);
            CORE_ASSERT(count > 0);
            if (commands == VK_NULL_HANDLE || !fitScratch(scratchSize))
            {
                return false;
            }
            info.scratchData.deviceAddress = getAddress(device().rayScratch.buffer);
            CORE_ASSERT(info.scratchData.deviceAddress % ADDRESS_ALIGNMENT == 0);
            wait(commands, VK_PIPELINE_STAGE_TRANSFER_BIT | FOLLOWING | SORTING, VK_ACCESS_TRANSFER_WRITE_BIT | WRITING, SORTING,
                 VK_ACCESS_SHADER_READ_BIT | READING | WRITING);
            const VkAccelerationStructureBuildRangeInfoKHR range{ count, 0, 0, 0 };
            const VkAccelerationStructureBuildRangeInfoKHR* pRange = &range;
            device().vk.cmdBuildAccelerationStructuresKHR(commands, 1, &info, &pRange);
            wait(commands, SORTING, WRITING, FOLLOWING | SORTING, READING);
            return true;
        }

        VkAccelerationStructureGeometryKHR describeTriangles(const RayShape& shape)
        {
            VkAccelerationStructureGeometryKHR triangles{};
            const Input& places = shape.geometry.inputs[PLACES];
            const Buffer* pPlaces = findBuffer(places.buffer);
            triangles.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR;
            triangles.geometryType = VK_GEOMETRY_TYPE_TRIANGLES_KHR;
            VkAccelerationStructureGeometryTrianglesDataKHR& data = triangles.geometry.triangles;
            data.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_TRIANGLES_DATA_KHR;
            data.vertexFormat = VK_FORMAT_R32G32B32_SFLOAT;
            data.vertexStride = places.stride;
            data.indexType = VK_INDEX_TYPE_NONE_KHR;
            data.vertexData.deviceAddress = getAddress(shape.geometry, PLACES);
            if (CORE_ASSERT(pPlaces != nullptr && places.stride > 0))
            {
                data.maxVertex = (std::uint32_t)((pPlaces->size - places.offset) / places.stride) - 1;
            }
            Buffer* pIndices = shape.what.indexSize != IndexSize::NONE ? findBuffer(shape.geometry.indices) : nullptr;
            if (pIndices != nullptr)
            {
                CORE_ASSERT(shape.what.indexSize == IndexSize::TWO_BYTES);
                pIndices->lastUse = device().batch;
                data.indexType = VK_INDEX_TYPE_UINT16;
                data.indexData.deviceAddress = getAddress(pIndices->buffer) + shape.what.first * sizeof(std::uint16_t);
            }
            return triangles;
        }

        bool sortShape(RayShape& shape)
        {
            Device& gpu = device();
            const VkAccelerationStructureGeometryKHR triangles = describeTriangles(shape);
            const std::uint32_t count = shape.what.count / 3;
            VkAccelerationStructureBuildGeometryInfoKHR info{};
            info.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR;
            info.type = VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR;
            info.flags = shape.isMoving ? VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_BUILD_BIT_KHR : VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR;
            info.mode = VK_BUILD_ACCELERATION_STRUCTURE_MODE_BUILD_KHR;
            info.geometryCount = 1;
            info.pGeometries = &triangles;
            VkAccelerationStructureBuildSizesInfoKHR sizes{};
            sizes.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR;
            CORE_ASSERT(count > 0);
            gpu.vk.getAccelerationStructureBuildSizesKHR(gpu.device, VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR, &info, &count, &sizes);
            if (shape.sorted.structure == VK_NULL_HANDLE)
            {
                if (!makeStructure(info.type, sizes.accelerationStructureSize, shape.sorted))
                {
                    return false;
                }
                VkAccelerationStructureDeviceAddressInfoKHR address{};
                address.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR;
                address.accelerationStructure = shape.sorted.structure;
                shape.address = gpu.vk.getAccelerationStructureDeviceAddressKHR(gpu.device, &address);
            }
            CORE_ASSERT(shape.sorted.memory.size >= sizes.accelerationStructureSize);
            info.dstAccelerationStructure = shape.sorted.structure;
            return sort(info, count, sizes.buildScratchSize);
        }

        // Where shaders find this texture, or that there's none
        std::uint32_t findPicture(unsigned int id)
        {
            std::vector<unsigned int>& textures = device().rayScene.textures;
            const Texture* pTexture = id != 0 ? findTexture(id) : nullptr;
            if (pTexture == nullptr || pTexture->shape.isCube || pTexture->pictures != 1 || pTexture->rest != VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL)
            {
                return NO_PICTURE;
            }
            // Most often it's one of the last few
            const auto it = std::find(textures.rbegin(), textures.rend(), id);
            if (it != textures.rend())
            {
                return (std::uint32_t)(textures.rend() - it - 1);
            }
            if (textures.size() >= MOST_RAY_PICTURES)
            {
                return NO_PICTURE;
            }
            textures.push_back(id);
            CORE_ASSERT(!textures.empty());
            return (std::uint32_t)textures.size() - 1;
        }

        SolidValues describeSolid(const RaySolid& solid, const RayShape& shape)
        {
            const Geometry& from = shape.geometry;
            SolidValues values;
            const Buffer* pIndices = shape.what.indexSize != IndexSize::NONE ? findBuffer(from.indices) : nullptr;
            CORE_ASSERT(from.inputs[PLACES].stride < 256 && from.inputs[NORMALS].stride < 256);
            CORE_ASSERT(from.inputs[TEXTURE_PLACES].stride < 256 && from.inputs[COLORS].stride < 256);
            values.lists = { getAddress(from, PLACES), getAddress(from, NORMALS), getAddress(from, TEXTURE_PLACES), getAddress(from, BAKED_PLACES),
                             getAddress(from, COLORS), pIndices != nullptr ? getAddress(pIndices->buffer) + shape.what.first * sizeof(std::uint16_t) : 0 };
            for (std::size_t i = 0; i < values.pictures.size(); i++)
            {
                values.pictures[i] = findPicture(solid.textures[i]);
            }
            values.bumps = findPicture(solid.textures.back());
            values.marks = solid.marks;
            values.strides = (std::uint32_t)from.inputs[PLACES].stride | (std::uint32_t)from.inputs[NORMALS].stride << 8 |
                             (std::uint32_t)from.inputs[TEXTURE_PLACES].stride << 16 | (std::uint32_t)from.inputs[COLORS].stride << 24;
            values.color = solid.color;
            values.numbers = solid.numbers;
            values.glow = solid.glow;
            return values;
        }

        VkAccelerationStructureInstanceKHR placeSolid(const RaySolid& solid, const RayShape* pShape, std::uint32_t number)
        {
            VkAccelerationStructureInstanceKHR placed{};
            static_assert(sizeof(placed.transform) == sizeof(solid.place));
            CORE_ASSERT(number < 1u << 24);
            std::memcpy(&placed.transform, solid.place.data(), sizeof(placed.transform));
            placed.instanceCustomIndex = number & 0xffffff;
            placed.mask = pShape != nullptr ? solid.groups : 0; // Nothing meets one that has gone
            placed.accelerationStructureReference = pShape != nullptr ? pShape->address : 0;
            const VkGeometryInstanceFlagsKHR holes = solid.hasHoles ? VK_GEOMETRY_INSTANCE_FORCE_NO_OPAQUE_BIT_KHR : VK_GEOMETRY_INSTANCE_FORCE_OPAQUE_BIT_KHR;
            placed.flags = (VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR | holes) & 0xff;
            return placed;
        }

        const RayShape* findShape(unsigned int id)
        {
            const std::unordered_map<unsigned int, RayShape>& shapes = device().rayShapes;
            const auto it = shapes.find(id);
            return it != shapes.end() ? &it->second : nullptr;
        }

        bool sortScene()
        {
            Device& gpu = device();
            RayScene& scene = gpu.rayScene;
            const std::uint32_t count = (std::uint32_t)scene.solids.size();
            Room room;
            if (!CORE_ASSERT(count > 0) || !findRoom(count * sizeof(VkAccelerationStructureInstanceKHR), ADDRESS_ALIGNMENT, room))
            {
                return false;
            }
            for (std::uint32_t i = 0; i < count; i++)
            {
                const VkAccelerationStructureInstanceKHR placed = placeSolid(scene.solids[i], findShape(scene.solids[i].shape), i);
                std::memcpy(room.pData + i * sizeof(placed), &placed, sizeof(placed));
            }
            VkAccelerationStructureGeometryKHR solids{};
            solids.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR;
            solids.geometryType = VK_GEOMETRY_TYPE_INSTANCES_KHR;
            solids.geometry.instances.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_INSTANCES_DATA_KHR;
            solids.geometry.instances.data.deviceAddress = getAddress(room.buffer) + room.offset;
            VkAccelerationStructureBuildGeometryInfoKHR info{};
            info.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR;
            info.type = VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR;
            info.flags = VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR;
            info.mode = VK_BUILD_ACCELERATION_STRUCTURE_MODE_BUILD_KHR;
            info.geometryCount = 1;
            info.pGeometries = &solids;
            // What's drawn earlier in this batch still needs the old one
            const bool isInUse = scene.sortedBatch == gpu.batch;
            const std::uint32_t most = std::max((std::uint32_t)scene.room, count + count / 2 + 8);
            VkAccelerationStructureBuildSizesInfoKHR sizes{};
            sizes.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR;
            gpu.vk.getAccelerationStructureBuildSizesKHR(gpu.device, VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR, &info, &most, &sizes);
            if (isInUse || scene.sorted.structure == VK_NULL_HANDLE || count > scene.room)
            {
                release(scene.sorted);
                scene.room = 0;
                if (!makeStructure(info.type, sizes.accelerationStructureSize, scene.sorted))
                {
                    return false;
                }
                scene.room = most;
            }
            info.dstAccelerationStructure = scene.sorted.structure;
            scene.sortedBatch = gpu.batch;
            return sort(info, count, sizes.buildScratchSize);
        }

        bool allocateSet(VkDescriptorSet& set)
        {
            Device& gpu = device();
            Batch& batch = gpu.current;
            const std::size_t pool = batch.scenes / SCENES_PER_POOL;
            CORE_ASSERT(gpu.isBatchOpen);
            CORE_ASSERT(pool <= batch.scenePools.size());
            if (pool == batch.scenePools.size())
            {
                const std::array<VkDescriptorPoolSize, 4> sizes = { { { VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR, SCENES_PER_POOL },
                                                                      { VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, SCENES_PER_POOL * (1 + (std::uint32_t)MOST_RAY_BUFFERS) },
                                                                      { VK_DESCRIPTOR_TYPE_SAMPLER, SCENES_PER_POOL },
                                                                      { VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, SCENES_PER_POOL * (std::uint32_t)MOST_RAY_PICTURES } } };
                const VkDescriptorPoolCreateInfo info{ VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO, nullptr, 0, SCENES_PER_POOL, (std::uint32_t)sizes.size(),
                                                       sizes.data() };
                VkDescriptorPool made = VK_NULL_HANDLE;
                if (!worked(gpu.vk.createDescriptorPool(gpu.device, &info, nullptr, &made), "Couldn't make room for what rays meet"))
                {
                    return false;
                }
                batch.scenePools.push_back(made);
            }
            const VkDescriptorSetAllocateInfo info{ VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO, nullptr, batch.scenePools[pool], 1, &gpu.setLayouts[0] };
            batch.scenes++;
            return worked(gpu.vk.allocateDescriptorSets(gpu.device, &info, &set), "Couldn't make room for what rays meet");
        }

        VkWriteDescriptorSet describeWrite(VkDescriptorSet set, std::uint32_t place, VkDescriptorType type, std::size_t count)
        {
            VkWriteDescriptorSet write{};
            CORE_ASSERT(set != VK_NULL_HANDLE);
            write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
            write.dstSet = set;
            write.dstBinding = place;
            write.descriptorCount = (std::uint32_t)count;
            write.descriptorType = type;
            return write;
        }

        void writeSet(const Room& room, VkDescriptorSet set)
        {
            Device& gpu = device();
            const RayScene& scene = gpu.rayScene;
            CORE_ASSERT(scene.textures.size() <= MOST_RAY_PICTURES);
            CORE_ASSERT(scene.sorted.structure != VK_NULL_HANDLE);
            VkWriteDescriptorSetAccelerationStructureKHR structure{};
            structure.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_KHR;
            structure.accelerationStructureCount = 1;
            structure.pAccelerationStructures = &scene.sorted.structure;
            const VkDescriptorBufferInfo solids{ room.buffer, room.offset, scene.solids.size() * sizeof(SolidValues) };
            Sampling smooth{ Filter::LINEAR, Filter::LINEAR, Filter::LINEAR, true };
            const VkDescriptorImageInfo sampler{ findSampler(smooth), VK_NULL_HANDLE, VK_IMAGE_LAYOUT_UNDEFINED };
            std::array<VkDescriptorImageInfo, MOST_RAY_PICTURES> pictures{};
            for (std::size_t i = 0; i < scene.textures.size(); i++)
            {
                Texture* pTexture = findTexture(scene.textures[i]);
                if (CORE_ASSERT(pTexture != nullptr))
                {
                    pTexture->lastUse = gpu.batch;
                    pictures[i] = { VK_NULL_HANDLE, pTexture->whole, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL };
                }
            }
            std::array<VkWriteDescriptorSet, 4 + MOST_RAY_BUFFERS> writes = { describeWrite(set, 0, VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR, 1),
                                                                              describeWrite(set, 1, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1),
                                                                              describeWrite(set, 2, VK_DESCRIPTOR_TYPE_SAMPLER, 1),
                                                                              describeWrite(set, 3, VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, scene.textures.size()) };
            writes[0].pNext = &structure;
            writes[1].pBufferInfo = &solids;
            writes[2].pImageInfo = &sampler;
            writes[3].pImageInfo = pictures.data();
            std::uint32_t count = scene.textures.empty() ? 3 : 4;
            std::array<VkDescriptorBufferInfo, MOST_RAY_BUFFERS> shared{};
            for (std::size_t i = 0; i < shared.size(); i++)
            {
                Buffer* pBuffer = findBuffer(scene.buffers[i]);
                if (pBuffer != nullptr)
                {
                    pBuffer->lastUse = gpu.batch;
                    shared[i] = { pBuffer->buffer, 0, VK_WHOLE_SIZE };
                    writes[count] = describeWrite(set, FIRST_BUFFER + (std::uint32_t)i, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1);
                    writes[count].pBufferInfo = &shared[i];
                    count++;
                }
            }
            gpu.vk.updateDescriptorSets(gpu.device, count, writes.data(), 0, nullptr);
        }

        // What shaders are told about each solid, for this batch
        bool describeScene(VkDescriptorSet& set)
        {
            RayScene& scene = device().rayScene;
            Room room;
            CORE_ASSERT(!scene.solids.empty());
            CORE_ASSERT(set == VK_NULL_HANDLE);
            if (!findRoom(scene.solids.size() * sizeof(SolidValues), ADDRESS_ALIGNMENT, room) || !allocateSet(set))
            {
                return false;
            }
            scene.textures.clear();
            for (std::size_t i = 0; i < scene.solids.size(); i++)
            {
                const RayShape* pShape = findShape(scene.solids[i].shape);
                const SolidValues values = pShape != nullptr ? describeSolid(scene.solids[i], *pShape) : SolidValues{};
                std::memcpy(room.pData + i * sizeof(values), &values, sizeof(values));
            }
            writeSet(room, set);
            return true;
        }
    }

    bool hasRays()
    {
        return device().hasRays;
    }

    unsigned int makeRayShape(const Geometry& geometry, const Draw& what, bool isMoving)
    {
        Device& gpu = device();
        const bool fits = what.primitive == Primitive::TRIANGLES && what.indexSize != IndexSize::FOUR_BYTES && what.count >= 3;
        if (!gpu.hasRays || !CORE_ASSERT(fits) || !CORE_ASSERT(geometry.inputs[PLACES].element == Element::FLOAT))
        {
            return 0;
        }
        RayShape shape;
        shape.geometry = geometry;
        shape.what = what;
        shape.isMoving = isMoving;
        if (!sortShape(shape))
        {
            release(shape.sorted);
            return 0;
        }
        const unsigned int id = nextId();
        gpu.rayShapes[id] = shape;
        return id;
    }

    void freeRayShape(unsigned int id)
    {
        Device& gpu = device();
        const auto it = gpu.rayShapes.find(id);
        if (it == gpu.rayShapes.end())
        {
            return;
        }
        CORE_ASSERT(gpu.hasRays);
        release(it->second.sorted);
        gpu.rayShapes.erase(it);
        gpu.rayScene.isNew = true; // Sorted again without it
        gpu.rayScene.batch = 0;
    }

    void updateRayShape(unsigned int id)
    {
        const auto it = device().rayShapes.find(id);
        if (it != device().rayShapes.end() && CORE_ASSERT(it->second.isMoving))
        {
            CORE_ASSERT(sortShape(it->second));
        }
    }

    void setRayScene(std::span<const RaySolid> solids)
    {
        RayScene& scene = device().rayScene;
        if (!device().hasRays)
        {
            return;
        }
        scene.solids.assign(solids.begin(), solids.end());
        scene.isNew = true;
        scene.batch = 0;
        CORE_ASSERT(scene.solids.size() == solids.size());
    }

    void setRayBuffers(std::span<const unsigned int> buffers)
    {
        RayScene& scene = device().rayScene;
        std::array<unsigned int, MOST_RAY_BUFFERS> given{};
        if (!device().hasRays || !CORE_ASSERT(buffers.size() <= given.size()))
        {
            return;
        }
        std::copy(buffers.begin(), buffers.end(), given.begin());
        CORE_ASSERT(std::all_of(buffers.begin(), buffers.end(), [](unsigned int id) { return findBuffer(id) != nullptr && findBuffer(id)->isShared; }));
        if (given != scene.buffers)
        {
            scene.buffers = given;
            scene.batch = 0; // What was drawn already keeps the ones it had
        }
    }

    VkDescriptorSet findRayScene()
    {
        Device& gpu = device();
        RayScene& scene = gpu.rayScene;
        if (!gpu.hasRays || scene.solids.empty() || !openBatch())
        {
            return VK_NULL_HANDLE;
        }
        if (scene.batch == gpu.batch)
        {
            return scene.set;
        }
        scene.set = VK_NULL_HANDLE;
        if (scene.isNew && !sortScene())
        {
            return VK_NULL_HANDLE;
        }
        scene.isNew = false;
        VkDescriptorSet set = VK_NULL_HANDLE;
        scene.set = describeScene(set) ? set : VK_NULL_HANDLE;
        scene.batch = gpu.batch;
        CORE_ASSERT(scene.batch != 0);
        return scene.set;
    }

    bool makeSceneLayout(VkDescriptorSetLayout& layout)
    {
        Device& gpu = device();
        CORE_ASSERT(gpu.hasRays);
        CORE_ASSERT(layout == VK_NULL_HANDLE);
        std::array<VkDescriptorSetLayoutBinding, 4 + MOST_RAY_BUFFERS> parts = { { { 0, VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR, 1, FOLLOWERS, nullptr },
                                                                                   { 1, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, FOLLOWERS, nullptr },
                                                                                   { 2, VK_DESCRIPTOR_TYPE_SAMPLER, 1, FOLLOWERS, nullptr },
                                                                                   { 3, VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, (std::uint32_t)MOST_RAY_PICTURES, FOLLOWERS,
                                                                                     nullptr } } };
        // Scenes seldom have as many pictures as there's room for, and most shaders have no use for the buffers
        std::array<VkDescriptorBindingFlags, 4 + MOST_RAY_BUFFERS> flags = { 0, 0, 0, VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT };
        for (std::uint32_t i = FIRST_BUFFER; i < parts.size(); i++)
        {
            parts[i] = { i, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, FOLLOWERS, nullptr };
            flags[i] = VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT;
        }
        VkDescriptorSetLayoutBindingFlagsCreateInfo extra{};
        extra.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_BINDING_FLAGS_CREATE_INFO;
        extra.bindingCount = (std::uint32_t)flags.size();
        extra.pBindingFlags = flags.data();
        const VkDescriptorSetLayoutCreateInfo info{ VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO, &extra, 0, (std::uint32_t)parts.size(), parts.data() };
        return worked(gpu.vk.createDescriptorSetLayout(gpu.device, &info, nullptr, &layout), "Couldn't describe what rays meet");
    }

    void freeRays()
    {
        Device& gpu = device();
        for (std::pair<const unsigned int, RayShape>& shape : gpu.rayShapes)
        {
            release(shape.second.sorted);
        }
        gpu.rayShapes.clear();
        release(gpu.rayScene.sorted);
        gpu.rayScene = {};
        if (gpu.rayScratch.buffer != VK_NULL_HANDLE)
        {
            release(gpu.rayScratch);
        }
        gpu.rayScratch = {};
        CORE_ASSERT(gpu.rayShapes.empty());
    }
}
