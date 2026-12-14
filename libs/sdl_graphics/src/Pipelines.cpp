#include "Device.h"

#include <cstring>

#include <core/Assert.h>

namespace sdl_graphics
{
    namespace
    {
        constexpr std::uint64_t HASH_START = 14695981039346656037u;
        constexpr std::uint64_t HASH_STEP = 1099511628211u;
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

        std::uint64_t hash(const PipelineKey& key)
        {
            std::array<std::uint32_t, sizeof(PipelineKey) / sizeof(std::uint32_t)> words{};
            static_assert(sizeof(words) == sizeof(PipelineKey));
            CORE_ASSERT(key.shader != 0);
            std::memcpy(words.data(), &key, sizeof(words));
            std::uint64_t result = HASH_START;
            for (const std::uint32_t word : words)
            {
                result = (result ^ word) * HASH_STEP;
            }
            return result;
        }

        SDL_GPUVertexElementFormat toSdl(const Input& input)
        {
            CORE_ASSERT(input.count >= 1 && input.count <= 4);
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

        void describeTarget(PipelineKey& key)
        {
            const Device& gpu = device();
            const Target* pTarget = findTarget(gpu.target);
            const Texture* pColor = pTarget != nullptr ? findTexture(pTarget->color) : nullptr;
            const Texture* pDepth = pTarget != nullptr ? findTexture(pTarget->depth) : nullptr;
            CORE_ASSERT(pColor != nullptr || pDepth != nullptr);
            key.samples = 1;
            if (pDepth != nullptr)
            {
                key.depthFormat = (std::uint32_t)toSdl(pDepth->shape.format);
                key.samples = (std::uint8_t)pDepth->shape.samples;
            }
            if (pColor != nullptr)
            {
                key.colorFormat = (std::uint32_t)toSdl(pColor->shape.format);
                key.samples = (std::uint8_t)pColor->shape.samples;
            }
            key.testsDepth = gpu.state.testsDepth && pDepth != nullptr;
            key.writesDepth = gpu.state.writesDepth && key.testsDepth != 0;
            CORE_ASSERT(key.samples >= 1);
        }

        PipelineKey describe(const Geometry& geometry, Primitive primitive, const Shader& shader)
        {
            const DrawState& state = device().state;
            PipelineKey key{};
            std::memset(&key, 0, sizeof(key)); // The gaps between its parts too, as keys are compared whole
            for (const std::pair<std::string, int>& input : shader.inputs)
            {
                const std::size_t place = (std::size_t)input.second;
                if (!CORE_ASSERT(place < MAX_INPUTS))
                {
                    continue;
                }
                const Input& given = geometry.inputs[place];
                const bool isConstant = given.element == Element::NONE;
                key.inputs[place] = { (std::uint32_t)toSdl(given), isConstant ? (std::uint16_t)0 : given.stride, (std::uint16_t)(given.isPerCopy && !isConstant) };
            }
            describeTarget(key);
            CORE_ASSERT(state.shader != 0);
            key.shader = state.shader;
            key.primitive = (std::uint8_t)primitive;
            key.cull = (std::uint8_t)state.cull;
            key.isWireframe = state.isWireframe;
            key.isAlwaysInFront = state.isAlwaysInFront;
            key.isBlending = state.isBlending;
            if (state.isBlending)
            {
                const Blend& blend = state.blend;
                key.blend = { (std::uint8_t)blend.sourceColor, (std::uint8_t)blend.targetColor, (std::uint8_t)blend.sourceAlpha,
                              (std::uint8_t)blend.targetAlpha, (std::uint8_t)blend.color, (std::uint8_t)blend.alpha };
            }
            return key;
        }

        SDL_GPUColorTargetDescription describeColor(const PipelineKey& key, const Blend& blend)
        {
            CORE_ASSERT(key.samples >= 1);
            CORE_ASSERT((std::size_t)blend.color < OPERATIONS.size() && (std::size_t)blend.alpha < OPERATIONS.size());
            SDL_GPUColorTargetDescription color{};
            color.format = (SDL_GPUTextureFormat)key.colorFormat;
            color.blend_state.enable_blend = key.isBlending != 0;
            color.blend_state.src_color_blendfactor = FACTORS[(std::size_t)blend.sourceColor];
            color.blend_state.dst_color_blendfactor = FACTORS[(std::size_t)blend.targetColor];
            color.blend_state.color_blend_op = OPERATIONS[(std::size_t)blend.color];
            color.blend_state.src_alpha_blendfactor = FACTORS[(std::size_t)forAlpha(blend.sourceAlpha)];
            color.blend_state.dst_alpha_blendfactor = FACTORS[(std::size_t)forAlpha(blend.targetAlpha)];
            color.blend_state.alpha_blend_op = OPERATIONS[(std::size_t)blend.alpha];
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
            info.rasterizer_state.front_face = SDL_GPU_FRONTFACE_CLOCKWISE;
            info.rasterizer_state.enable_depth_clip = true;
            info.multisample_state.sample_count = toSampleCount(key.samples);
            info.depth_stencil_state.enable_depth_test = key.testsDepth != 0;
            info.depth_stencil_state.enable_depth_write = key.writesDepth != 0;
            info.depth_stencil_state.compare_op = key.isAlwaysInFront != 0 ? SDL_GPU_COMPAREOP_ALWAYS : SDL_GPU_COMPAREOP_LESS_OR_EQUAL;
            CORE_ASSERT(key.writesDepth == 0 || key.depthFormat != 0);
            CORE_ASSERT(key.colorFormat != 0 || key.depthFormat != 0);
            info.target_info.num_color_targets = key.colorFormat != 0 ? 1 : 0;
            info.target_info.has_depth_stencil_target = key.depthFormat != 0;
            info.target_info.depth_stencil_format = (SDL_GPUTextureFormat)key.depthFormat;
            return info;
        }

        SDL_GPUGraphicsPipeline* create(const PipelineKey& key, const Shader& shader)
        {
            std::array<SDL_GPUVertexBufferDescription, MAX_INPUTS> buffers{};
            std::array<SDL_GPUVertexAttribute, MAX_INPUTS> inputs{};
            Uint32 count = 0;
            CORE_ASSERT(shader.inputs.size() <= MAX_INPUTS);
            CORE_ASSERT(shader.halves[0].pShader != nullptr && shader.halves[1].pShader != nullptr);
            for (const std::pair<std::string, int>& input : shader.inputs)
            {
                const PipelineKey::KeyInput& given = key.inputs[(std::size_t)input.second];
                buffers[count] = { count, given.stride, given.isPerCopy != 0 ? SDL_GPU_VERTEXINPUTRATE_INSTANCE : SDL_GPU_VERTEXINPUTRATE_VERTEX, 0 };
                inputs[count] = { (Uint32)input.second, count, (SDL_GPUVertexElementFormat)given.format, 0 };
                count++;
            }
            const SDL_GPUColorTargetDescription color = describeColor(key, device().state.blend);
            SDL_GPUGraphicsPipelineCreateInfo info = describeFixed(key);
            info.vertex_shader = shader.halves[0].pShader;
            info.fragment_shader = shader.halves[1].pShader;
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

    SDL_GPUGraphicsPipeline* findPipeline(const Geometry& geometry, Primitive primitive)
    {
        Device& gpu = device();
        const Shader* pShader = findShader(gpu.state.shader);
        if (!CORE_ASSERT(pShader != nullptr))
        {
            return nullptr;
        }
        const PipelineKey key = describe(geometry, primitive, *pShader);
        const std::uint64_t place = hash(key);
        const auto range = gpu.pipelines.equal_range(place);
        for (auto it = range.first; it != range.second; ++it)
        {
            if (std::memcmp(&it->second.key, &key, sizeof(key)) == 0)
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
