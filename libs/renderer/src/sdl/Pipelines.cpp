#include "Device.h"

#include <core/Assert.h>

namespace renderer
{
    namespace
    {
        constexpr std::size_t MOST_PIPELINES = 10000; // More means something changes every frame that shouldn't

        constexpr std::array<SDL_GPUBlendFactor, 11> FACTORS = {
            SDL_GPU_BLENDFACTOR_ZERO,      SDL_GPU_BLENDFACTOR_ONE,
            SDL_GPU_BLENDFACTOR_SRC_COLOR, SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_COLOR,
            SDL_GPU_BLENDFACTOR_SRC_ALPHA, SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
            SDL_GPU_BLENDFACTOR_DST_COLOR, SDL_GPU_BLENDFACTOR_ONE_MINUS_DST_COLOR,
            SDL_GPU_BLENDFACTOR_DST_ALPHA, SDL_GPU_BLENDFACTOR_ONE_MINUS_DST_ALPHA,
            SDL_GPU_BLENDFACTOR_SRC_ALPHA_SATURATE
        };
        constexpr std::array<SDL_GPUBlendOp, 5> OPERATIONS = {
            SDL_GPU_BLENDOP_ADD, SDL_GPU_BLENDOP_SUBTRACT, SDL_GPU_BLENDOP_REVERSE_SUBTRACT, SDL_GPU_BLENDOP_MIN, SDL_GPU_BLENDOP_MAX
        };

        SDL_GPUVertexElementFormat toSdl(const PipelineKey::KeyInput& input)
        {
            CORE_ASSERT(input.element == Element::NONE || (input.count >= 1 && input.count <= 4));
            constexpr std::array<SDL_GPUVertexElementFormat, 4> FLOATS = { SDL_GPU_VERTEXELEMENTFORMAT_FLOAT, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2,
                                                                           SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4 };
            switch (input.element)
            {
            case Element::FLOAT:
                return FLOATS[(std::size_t)(input.count - 1) % FLOATS.size()];
            case Element::UBYTE:
                return input.count <= 2 ? SDL_GPU_VERTEXELEMENTFORMAT_UBYTE2 : SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4;
            case Element::UBYTE_NORMALIZED:
                return input.count <= 2 ? SDL_GPU_VERTEXELEMENTFORMAT_UBYTE2_NORM : SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM;
            case Element::NONE:
                break;
            }
            return SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4;
        }

        // Direct3D wants alpha's factors to be about alpha, where they'd mean the same
        Factor forAlpha(Factor factor)
        {
            CORE_ASSERT((std::size_t)factor < FACTORS.size());
            switch (factor)
            {
            case Factor::SOURCE_COLOR:
                return Factor::SOURCE_ALPHA;
            case Factor::ONE_MINUS_SOURCE_COLOR:
                return Factor::ONE_MINUS_SOURCE_ALPHA;
            case Factor::TARGET_COLOR:
                return Factor::TARGET_ALPHA;
            case Factor::ONE_MINUS_TARGET_COLOR:
                return Factor::ONE_MINUS_TARGET_ALPHA;
            default:
                return factor;
            }
        }

        SDL_GPUColorTargetDescription describeColor(const PipelineKey& key)
        {
            const std::array<std::uint8_t, 6>& blend = key.blend;
            CORE_ASSERT(key.target.samples >= 1);
            CORE_ASSERT(blend[4] < OPERATIONS.size() && blend[5] < OPERATIONS.size());
            SDL_GPUColorTargetDescription color{};
            color.format = (SDL_GPUTextureFormat)key.target.colorFormat;
            color.blend_state.enable_blend = key.isBlending != 0;
            color.blend_state.src_color_blendfactor = FACTORS[blend[0]];
            color.blend_state.dst_color_blendfactor = FACTORS[blend[1]];
            color.blend_state.color_blend_op = OPERATIONS[blend[4]];
            color.blend_state.src_alpha_blendfactor = FACTORS[(std::size_t)forAlpha((Factor)blend[2])];
            color.blend_state.dst_alpha_blendfactor = FACTORS[(std::size_t)forAlpha((Factor)blend[3])];
            color.blend_state.alpha_blend_op = OPERATIONS[blend[5]];
            color.blend_state.enable_color_write_mask = key.writesAlpha == 0;
            color.blend_state.color_write_mask = SDL_GPU_COLORCOMPONENT_R | SDL_GPU_COLORCOMPONENT_G | SDL_GPU_COLORCOMPONENT_B;
            return color;
        }

        SDL_GPUGraphicsPipelineCreateInfo describeFixed(const PipelineKey& key)
        {
            const Cull cull = (Cull)key.cull;
            SDL_GPUGraphicsPipelineCreateInfo info{};
            info.primitive_type = (Primitive)key.primitive == Primitive::LINES ? SDL_GPU_PRIMITIVETYPE_LINELIST : SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
            info.rasterizer_state.fill_mode = key.isWireframe != 0 ? SDL_GPU_FILLMODE_LINE : SDL_GPU_FILLMODE_FILL;
            info.rasterizer_state.cull_mode = cull == Cull::NONE ? SDL_GPU_CULLMODE_NONE : cull == Cull::FRONT ? SDL_GPU_CULLMODE_FRONT : SDL_GPU_CULLMODE_BACK;
            // Pictures are stored upside down, which turns counterclockwise into clockwise
            info.rasterizer_state.front_face = key.target.isRightWayUp != 0 ? SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE : SDL_GPU_FRONTFACE_CLOCKWISE;
            info.rasterizer_state.enable_depth_clip = true;
            info.multisample_state.sample_count = toSampleCount(key.target.samples);
            info.depth_stencil_state.enable_depth_test = key.testsDepth != 0;
            info.depth_stencil_state.enable_depth_write = key.writesDepth != 0;
            info.depth_stencil_state.compare_op = key.isAlwaysInFront != 0 ? SDL_GPU_COMPAREOP_ALWAYS : SDL_GPU_COMPAREOP_LESS_OR_EQUAL;
            CORE_ASSERT(key.writesDepth == 0 || key.target.depthFormat != 0);
            CORE_ASSERT(key.target.colorFormat != 0 || key.target.depthFormat != 0);
            info.target_info.num_color_targets = key.target.colorFormat != 0 ? 1 : 0;
            info.target_info.has_depth_stencil_target = key.target.depthFormat != 0;
            info.target_info.depth_stencil_format = (SDL_GPUTextureFormat)key.target.depthFormat;
            return info;
        }

        SDL_GPUGraphicsPipeline* create(const PipelineKey& key, const Shader& shader)
        {
            std::array<SDL_GPUVertexBufferDescription, MAX_INPUTS> buffers{};
            std::array<SDL_GPUVertexAttribute, MAX_INPUTS> inputs{};
            Uint32 count = 0;
            CORE_ASSERT(shader.inputs.size() <= MAX_INPUTS);
            CORE_ASSERT(shader.halves[VERTEX] != nullptr && shader.halves[FRAGMENT] != nullptr);
            for (const std::pair<std::string, int>& input : shader.inputs)
            {
                const PipelineKey::KeyInput& given = key.inputs[(std::size_t)input.second];
                buffers[count] = { count, given.stride, given.isPerCopy != 0 ? SDL_GPU_VERTEXINPUTRATE_INSTANCE : SDL_GPU_VERTEXINPUTRATE_VERTEX, 0 };
                inputs[count] = { (Uint32)input.second, count, toSdl(given), 0 };
                count++;
            }
            const SDL_GPUColorTargetDescription color = describeColor(key);
            SDL_GPUGraphicsPipelineCreateInfo info = describeFixed(key);
            info.vertex_shader = shader.halves[VERTEX];
            info.fragment_shader = shader.halves[FRAGMENT];
            info.vertex_input_state = { buffers.data(), count, inputs.data(), count };
            info.target_info.color_target_descriptions = &color;
            SDL_GPUGraphicsPipeline* pPipeline = SDL_CreateGPUGraphicsPipeline(device().pDevice, &info);
            if (pPipeline == nullptr)
            {
                warn("The graphics card can't draw this way");
            }
            return pPipeline;
        }
    }

    TargetKind describeTarget()
    {
        const Target* pTarget = findTarget(device().target);
        const Texture* pColor = pTarget != nullptr ? findTexture(pTarget->color) : nullptr;
        const Texture* pDepth = pTarget != nullptr ? findTexture(pTarget->depth) : nullptr;
        TargetKind kind;
        CORE_ASSERT(pColor != nullptr || pDepth != nullptr);
        if (pDepth != nullptr)
        {
            kind.depthFormat = (std::uint32_t)toSdl(pDepth->shape.format);
            kind.samples = (std::uint8_t)pDepth->shape.samples;
        }
        if (pColor != nullptr)
        {
            kind.colorFormat = (std::uint32_t)toSdl(pColor->shape.format);
            kind.samples = (std::uint8_t)pColor->shape.samples;
        }
        CORE_ASSERT(kind.samples >= 1);
        return kind;
    }

    SDL_GPUGraphicsPipeline* findPipeline(const PipelineKey& key)
    {
        Device& gpu = device();
        const Shader* pShader = findShader(key.shader);
        if (!CORE_ASSERT(pShader != nullptr))
        {
            return nullptr;
        }
        const std::uint64_t place = hash(key);
        const auto range = gpu.pipelines.equal_range(place);
        for (auto it = range.first; it != range.second; ++it)
        {
            if (isSame(it->second.key, key))
            {
                return it->second.pPipeline;
            }
        }
        // One that couldn't be made is kept as well, so it isn't tried again every frame
        SDL_GPUGraphicsPipeline* pPipeline = create(key, *pShader);
        gpu.pipelines.insert({ place, { key, pPipeline } });
        CORE_ASSERT(gpu.pipelines.size() < MOST_PIPELINES);
        return pPipeline;
    }

    void freePipelines(unsigned int shader)
    {
        Device& gpu = device();
        CORE_ASSERT(gpu.pDevice != nullptr);
        std::erase_if(gpu.pipelines, [&gpu, shader](const std::pair<const std::uint64_t, Pipeline>& item)
        {
            const bool isDone = shader == 0 || item.second.key.shader == shader;
            if (isDone)
            {
                SDL_ReleaseGPUGraphicsPipeline(gpu.pDevice, item.second.pPipeline);
            }
            return isDone;
        });
        gpu.pPipelineInUse = nullptr;
    }
}
