#include <core/Assert.h>

#include "Device.h"

namespace renderer
{
    namespace
    {
        constexpr std::size_t MOST_PIPELINES = 10000; // More means something changes every frame that shouldn't

        constexpr std::array<VkBlendFactor, 11> FACTORS = {
            VK_BLEND_FACTOR_ZERO,      VK_BLEND_FACTOR_ONE,
            VK_BLEND_FACTOR_SRC_COLOR, VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR,
            VK_BLEND_FACTOR_SRC_ALPHA, VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA,
            VK_BLEND_FACTOR_DST_COLOR, VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR,
            VK_BLEND_FACTOR_DST_ALPHA, VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA,
            VK_BLEND_FACTOR_SRC_ALPHA_SATURATE
        };
        constexpr std::array<VkBlendOp, 5> OPERATIONS = { VK_BLEND_OP_ADD, VK_BLEND_OP_SUBTRACT, VK_BLEND_OP_REVERSE_SUBTRACT, VK_BLEND_OP_MIN, VK_BLEND_OP_MAX };

        VkFormat toVulkan(const PipelineKey::KeyInput& input)
        {
            constexpr std::array<VkFormat, 4> FLOATS = { VK_FORMAT_R32_SFLOAT, VK_FORMAT_R32G32_SFLOAT, VK_FORMAT_R32G32B32_SFLOAT, VK_FORMAT_R32G32B32A32_SFLOAT };
            CORE_ASSERT(input.element == Element::NONE || (input.count >= 1 && input.count <= 4));
            switch (input.element)
            {
            case Element::FLOAT:
                return FLOATS[(std::size_t)(input.count - 1) % FLOATS.size()];
            case Element::UBYTE:
                return input.count <= 2 ? VK_FORMAT_R8G8_UINT : VK_FORMAT_R8G8B8A8_UINT;
            case Element::UBYTE_NORMALIZED:
                return input.count <= 2 ? VK_FORMAT_R8G8_UNORM : VK_FORMAT_R8G8B8A8_UNORM;
            case Element::NONE:
                break;
            }
            return VK_FORMAT_R32G32B32A32_SFLOAT;
        }

        VkPipelineColorBlendAttachmentState describeBlend(const PipelineKey& key)
        {
            const std::array<std::uint8_t, 6>& blend = key.blend;
            CORE_ASSERT(blend[0] < FACTORS.size() && blend[1] < FACTORS.size() && blend[2] < FACTORS.size() && blend[3] < FACTORS.size());
            CORE_ASSERT(blend[4] < OPERATIONS.size() && blend[5] < OPERATIONS.size());
            VkPipelineColorBlendAttachmentState state{};
            state.blendEnable = key.isBlending != 0;
            state.srcColorBlendFactor = FACTORS[blend[0]];
            state.dstColorBlendFactor = FACTORS[blend[1]];
            state.colorBlendOp = OPERATIONS[blend[4]];
            state.srcAlphaBlendFactor = FACTORS[blend[2]];
            state.dstAlphaBlendFactor = FACTORS[blend[3]];
            state.alphaBlendOp = OPERATIONS[blend[5]];
            state.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT;
            state.colorWriteMask |= key.writesAlpha != 0 ? VK_COLOR_COMPONENT_A_BIT : 0;
            return state;
        }

        VkPipelineRasterizationStateCreateInfo describeShapes(const PipelineKey& key)
        {
            const Cull cull = (Cull)key.cull;
            VkPipelineRasterizationStateCreateInfo info{};
            CORE_ASSERT(key.target.isRightWayUp <= 1);
            info.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
            info.polygonMode = key.isWireframe != 0 ? VK_POLYGON_MODE_LINE : VK_POLYGON_MODE_FILL;
            info.cullMode = cull == Cull::NONE ? VK_CULL_MODE_NONE : cull == Cull::FRONT ? VK_CULL_MODE_FRONT_BIT : VK_CULL_MODE_BACK_BIT;
            // Pictures are stored upside down, which turns counterclockwise into clockwise
            info.frontFace = key.target.isRightWayUp != 0 ? VK_FRONT_FACE_COUNTER_CLOCKWISE : VK_FRONT_FACE_CLOCKWISE;
            info.lineWidth = 1.0f;
            return info;
        }

        VkPipelineDepthStencilStateCreateInfo describeDepth(const PipelineKey& key)
        {
            VkPipelineDepthStencilStateCreateInfo info{};
            CORE_ASSERT(key.writesDepth == 0 || key.target.depthFormat != 0);
            info.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
            info.depthTestEnable = key.testsDepth != 0;
            info.depthWriteEnable = key.writesDepth != 0;
            info.depthCompareOp = key.isAlwaysInFront != 0 ? VK_COMPARE_OP_ALWAYS : VK_COMPARE_OP_LESS_OR_EQUAL;
            return info;
        }

        struct VertexParts
        {
            std::array<VkVertexInputBindingDescription, MAX_INPUTS> buffers{};
            std::array<VkVertexInputAttributeDescription, MAX_INPUTS> inputs{};
            VkPipelineVertexInputStateCreateInfo info{};
        };

        void describeVertices(const PipelineKey& key, const Shader& shader, VertexParts& parts)
        {
            std::uint32_t count = 0;
            CORE_ASSERT(shader.inputs.size() <= MAX_INPUTS);
            CORE_ASSERT(parts.info.vertexBindingDescriptionCount == 0);
            for (const std::pair<std::string, int>& input : shader.inputs)
            {
                const PipelineKey::KeyInput& given = key.inputs[(std::size_t)input.second];
                parts.buffers[count] = { count, given.stride, given.isPerCopy != 0 ? VK_VERTEX_INPUT_RATE_INSTANCE : VK_VERTEX_INPUT_RATE_VERTEX };
                parts.inputs[count] = { (std::uint32_t)input.second, count, toVulkan(given), 0 };
                count++;
            }
            parts.info.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
            parts.info.vertexBindingDescriptionCount = count;
            parts.info.pVertexBindingDescriptions = parts.buffers.data();
            parts.info.vertexAttributeDescriptionCount = count;
            parts.info.pVertexAttributeDescriptions = parts.inputs.data();
        }

        // What every pipeline has in common
        struct FixedParts
        {
            std::array<VkDynamicState, 2> dynamic = { VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR };
            VkPipelineDynamicStateCreateInfo changing{};
            VkPipelineViewportStateCreateInfo view{};
            VkPipelineInputAssemblyStateCreateInfo assembly{};
            VkPipelineMultisampleStateCreateInfo samples{};
        };

        void describeFixed(const PipelineKey& key, FixedParts& parts)
        {
            CORE_ASSERT(key.target.samples >= 1);
            parts.changing.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
            parts.changing.dynamicStateCount = (std::uint32_t)parts.dynamic.size();
            parts.changing.pDynamicStates = parts.dynamic.data();
            parts.view.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
            parts.view.viewportCount = 1;
            parts.view.scissorCount = 1;
            parts.assembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
            parts.assembly.topology = (Primitive)key.primitive == Primitive::LINES ? VK_PRIMITIVE_TOPOLOGY_LINE_LIST : VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
            parts.samples.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
            parts.samples.rasterizationSamples = toSampleCount(key.target.samples);
        }

        std::array<VkPipelineShaderStageCreateInfo, HALVES> describeHalves(const Shader& shader, bool followsRays)
        {
            std::array<VkPipelineShaderStageCreateInfo, HALVES> halves{};
            CORE_ASSERT(shader.halves[VERTEX] != VK_NULL_HANDLE);
            CORE_ASSERT(shader.halves[FRAGMENT] != VK_NULL_HANDLE);
            for (std::size_t i = 0; i < halves.size(); i++)
            {
                halves[i].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
                halves[i].stage = i == VERTEX ? VK_SHADER_STAGE_VERTEX_BIT : VK_SHADER_STAGE_FRAGMENT_BIT;
                halves[i].module = shader.halves[i];
                halves[i].pName = "main";
            }
            halves[FRAGMENT].module = followsRays ? shader.rays : halves[FRAGMENT].module;
            return halves;
        }

        VkPipeline create(const PipelineKey& key, const Shader& shader)
        {
            Device& gpu = device();
            VertexParts vertices;
            FixedParts fixed;
            describeVertices(key, shader, vertices);
            describeFixed(key, fixed);
            const std::array<VkPipelineShaderStageCreateInfo, HALVES> halves = describeHalves(shader, key.followsRays != 0);
            const VkPipelineRasterizationStateCreateInfo shapes = describeShapes(key);
            const VkPipelineDepthStencilStateCreateInfo depth = describeDepth(key);
            const VkPipelineColorBlendAttachmentState blend = describeBlend(key);
            VkPipelineColorBlendStateCreateInfo blends{};
            blends.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
            blends.attachmentCount = key.target.colorFormat != 0 ? 1 : 0;
            blends.pAttachments = &blend;
            PassKind pass;
            pass.target = key.target;
            VkGraphicsPipelineCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
            info.stageCount = (std::uint32_t)halves.size();
            info.pStages = halves.data();
            info.pVertexInputState = &vertices.info;
            info.pInputAssemblyState = &fixed.assembly;
            info.pViewportState = &fixed.view;
            info.pRasterizationState = &shapes;
            info.pMultisampleState = &fixed.samples;
            info.pDepthStencilState = &depth;
            info.pColorBlendState = &blends;
            info.pDynamicState = &fixed.changing;
            info.layout = gpu.pipelineLayout;
            info.renderPass = findPass(pass);
            VkPipeline pipeline = VK_NULL_HANDLE;
            CORE_ASSERT(gpu.pipelineLayout != VK_NULL_HANDLE);
            if (!CORE_ASSERT(info.renderPass != VK_NULL_HANDLE) ||
                !worked(gpu.vk.createGraphicsPipelines(gpu.device, gpu.pipelineCache, 1, &info, nullptr, &pipeline), "The graphics card can't draw this way"))
            {
                return VK_NULL_HANDLE;
            }
            return pipeline;
        }

        bool makeSetLayout(std::size_t place, const VkDescriptorSetLayoutBinding* pBindings, std::uint32_t count)
        {
            Device& gpu = device();
            CORE_ASSERT(place < gpu.setLayouts.size());
            CORE_ASSERT(gpu.setLayouts[place] == VK_NULL_HANDLE);
            const VkDescriptorSetLayoutCreateInfo info{ VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO, nullptr, 0, count, pBindings };
            return worked(gpu.vk.createDescriptorSetLayout(gpu.device, &info, nullptr, &gpu.setLayouts[place]), "Couldn't describe what shaders are given");
        }
    }

    // Where tools/build_shaders.py has each kind of thing a shader is given: 0 is the scene rays go through, 1 the vertex
    // half's values, 2 the textures, and 3 the fragment half's values, which compute shaders take theirs from as well
    bool makeLayouts()
    {
        Device& gpu = device();
        constexpr VkDescriptorType VALUES = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
        const std::array<VkDescriptorSetLayoutBinding, 2> vertex = { { { 0, VALUES, 1, VK_SHADER_STAGE_VERTEX_BIT, nullptr }, { 1, VALUES, 1, VK_SHADER_STAGE_VERTEX_BIT, nullptr } } };
        const VkDescriptorSetLayoutBinding fragment = { 0, VALUES, 1, VK_SHADER_STAGE_FRAGMENT_BIT | VK_SHADER_STAGE_COMPUTE_BIT, nullptr };
        std::array<VkDescriptorSetLayoutBinding, MAX_TEXTURES> textures{};
        for (std::size_t i = 0; i < textures.size(); i++)
        {
            textures[i] = { (std::uint32_t)i, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr };
        }
        const bool hasFirst = gpu.hasRays ? makeSceneLayout(gpu.setLayouts[0]) : makeSetLayout(0, nullptr, 0);
        if (!hasFirst || !makeSetLayout(1, vertex.data(), (std::uint32_t)vertex.size()) ||
            !makeSetLayout(2, textures.data(), (std::uint32_t)textures.size()) || !makeSetLayout(3, &fragment, 1))
        {
            return false;
        }
        VkPipelineLayoutCreateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        info.setLayoutCount = (std::uint32_t)gpu.setLayouts.size();
        info.pSetLayouts = gpu.setLayouts.data();
        const VkPipelineCacheCreateInfo cache{ VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO, nullptr, 0, 0, nullptr };
        CORE_ASSERT(gpu.pipelineLayout == VK_NULL_HANDLE);
        CORE_ASSERT(gpu.pipelineCache == VK_NULL_HANDLE);
        return worked(gpu.vk.createPipelineLayout(gpu.device, &info, nullptr, &gpu.pipelineLayout), "Couldn't describe what shaders are given") &&
               worked(gpu.vk.createPipelineCache(gpu.device, &cache, nullptr, &gpu.pipelineCache), "Couldn't make room for pipelines");
    }

    VkPipeline findPipeline(const PipelineKey& key)
    {
        Device& gpu = device();
        const Shader* pShader = findShader(key.shader);
        if (!CORE_ASSERT(pShader != nullptr))
        {
            return VK_NULL_HANDLE;
        }
        const std::uint64_t place = hash(key);
        const auto range = gpu.pipelines.equal_range(place);
        for (auto it = range.first; it != range.second; ++it)
        {
            if (isSame(it->second.key, key))
            {
                return it->second.pipeline;
            }
        }
        // One that couldn't be made is kept as well, so it isn't tried again every frame
        const VkPipeline pipeline = create(key, *pShader);
        gpu.pipelines.insert({ place, { key, pipeline } });
        CORE_ASSERT(gpu.pipelines.size() < MOST_PIPELINES);
        return pipeline;
    }

    void freePipelines(unsigned int shader)
    {
        Garbage& garbage = getGarbage();
        CORE_ASSERT(isOpen());
        std::erase_if(device().pipelines, [&garbage, shader](const std::pair<const std::uint64_t, Pipeline>& item)
        {
            const bool isDone = shader == 0 || item.second.key.shader == shader;
            if (isDone)
            {
                garbage.pipelines.push_back(item.second.pipeline);
            }
            return isDone;
        });
    }
}
