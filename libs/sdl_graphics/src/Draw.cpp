#include "Device.h"

#include <algorithm>
#include <cstring>

#include <core/Assert.h>

namespace sdl_graphics
{
    namespace
    {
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
        bool applyView(SDL_GPURenderPass* pPass)
        {
            const DrawState& state = device().state;
            const TextureShape shape = getTargetShape();
            const Region view = fitView(state.viewport, shape);
            CORE_ASSERT(shape.width > 0 && shape.height > 0);
            CORE_ASSERT(view.width >= 0 && view.height >= 0);
            const Region whole{ 0, 0, shape.width, shape.height };
            const Region& asked = state.hasScissor ? state.scissor : whole;
            const int left = std::clamp(asked.x, 0, shape.width);
            const int low = std::clamp(asked.y, 0, shape.height);
            const int right = std::clamp(asked.x + asked.width, left, shape.width);
            const int high = std::clamp(asked.y + asked.height, low, shape.height);
            if (right == left || high == low || view.width <= 0 || view.height <= 0)
            {
                return false;
            }
            const SDL_GPUViewport viewport{ (float)view.x, (float)view.y, (float)view.width, (float)view.height, 0.0f, 1.0f };
            const SDL_Rect scissor{ left, low, right - left, high - low };
            SDL_SetGPUViewport(pPass, &viewport);
            SDL_SetGPUScissor(pPass, &scissor);
            return true;
        }

        bool applyTextures(SDL_GPURenderPass* pPass, const Shader& shader)
        {
            Device& gpu = device();
            std::array<SDL_GPUTextureSamplerBinding, MAX_TEXTURES> bindings{};
            CORE_ASSERT(shader.textureKinds.size() <= MAX_TEXTURES);
            CORE_ASSERT(gpu.pPass == pPass);
            for (std::size_t i = 0; i < shader.textureKinds.size(); i++)
            {
                const TextureKind kind = shader.textureKinds[i];
                Texture* pTexture = findTexture(gpu.boundTextures[shader.textures[i]]);
                const bool fits = pTexture != nullptr && pTexture->shape.samples == 1 && pTexture->shape.isCube == (kind == TextureKind::CUBE) &&
                                  pTexture->sampling.comparesDepth == (kind == TextureKind::COMPARED);
                pTexture = fits ? pTexture : findTexture(gpu.fallbacks[(std::size_t)kind]);
                if (!CORE_ASSERT(pTexture != nullptr))
                {
                    return false;
                }
                pTexture->lastUse = gpu.batch;
                bindings[i] = { pTexture->pTexture, pTexture->pSampler };
            }
            if (!shader.textureKinds.empty())
            {
                SDL_BindGPUFragmentSamplers(pPass, 0, bindings.data(), (Uint32)shader.textureKinds.size());
            }
            return true;
        }

        // An input that's the same for every vertex still has to come from a buffer
        bool writeConstant(std::size_t input, Input& given)
        {
            CORE_ASSERT(input < MAX_INPUTS);
            CORE_ASSERT(given.element == Element::NONE);
            const Stream stream = streamVertices(sizeof(Color));
            if (stream.pData == nullptr)
            {
                return false;
            }
            std::memcpy(stream.pData, &device().constantInputs[input], sizeof(Color));
            given.buffer = stream.buffer;
            given.offset = stream.offset;
            return true;
        }

        bool applyBuffers(SDL_GPURenderPass* pPass, const Shader& shader, const Geometry& geometry, IndexSize indexSize)
        {
            Device& gpu = device();
            std::array<SDL_GPUBufferBinding, MAX_INPUTS> bindings{};
            Uint32 count = 0;
            CORE_ASSERT(shader.inputs.size() <= MAX_INPUTS);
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
                bindings[count] = { pBuffer->pBuffer, (Uint32)given.offset };
                count++;
            }
            SDL_BindGPUVertexBuffers(pPass, 0, bindings.data(), count);
            if (indexSize == IndexSize::NONE)
            {
                return true;
            }
            Buffer* pIndices = findBuffer(geometry.indices);
            if (!CORE_ASSERT(pIndices != nullptr))
            {
                return false;
            }
            pIndices->lastUse = gpu.batch;
            const SDL_GPUBufferBinding indices{ pIndices->pBuffer, 0 };
            SDL_BindGPUIndexBuffer(pPass, &indices, indexSize == IndexSize::TWO_BYTES ? SDL_GPU_INDEXELEMENTSIZE_16BIT : SDL_GPU_INDEXELEMENTSIZE_32BIT);
            return true;
        }

        void applyUniforms(Shader& shader)
        {
            Device& gpu = device();
            if (gpu.pushedShader == gpu.state.shader && !shader.hasChanged)
            {
                return;
            }
            CORE_ASSERT(gpu.pCommands != nullptr);
            CORE_ASSERT(gpu.state.shader != 0);
            const std::vector<unsigned char>& vertex = shader.halves[0].values;
            const std::vector<unsigned char>& fragment = shader.halves[1].values;
            if (!vertex.empty())
            {
                SDL_PushGPUVertexUniformData(gpu.pCommands, 0, vertex.data(), (Uint32)vertex.size());
            }
            if (!fragment.empty())
            {
                SDL_PushGPUFragmentUniformData(gpu.pCommands, 0, fragment.data(), (Uint32)fragment.size());
            }
            gpu.pushedShader = gpu.state.shader;
            shader.hasChanged = false;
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

    void clear(const Color& color)
    {
        (void)beginPass(Contents::CLEAR, color); // There's nothing to clear before a target has its textures
    }

    void draw(const Geometry& geometry, const Draw& what)
    {
        Device& gpu = device();
        Shader* pShader = findShader(gpu.state.shader);
        SDL_GPURenderPass* pPass = pShader != nullptr && what.count > 0 && what.copies > 0 ? pass() : nullptr;
        if (pPass == nullptr || !applyView(pPass))
        {
            return;
        }
        SDL_GPUGraphicsPipeline* pPipeline = findPipeline(geometry, what.primitive);
        if (pPipeline == nullptr)
        {
            return;
        }
        if (pPipeline != gpu.pPipelineInUse)
        {
            SDL_BindGPUGraphicsPipeline(pPass, pPipeline);
            gpu.pPipelineInUse = pPipeline;
        }
        applyUniforms(*pShader);
        if (!applyTextures(pPass, *pShader) || !applyBuffers(pPass, *pShader, geometry, what.indexSize))
        {
            return;
        }
        CORE_ASSERT(gpu.pPass == pPass);
        CORE_ASSERT(gpu.pushedShader == gpu.state.shader);
        if (what.indexSize == IndexSize::NONE)
        {
            SDL_DrawGPUPrimitives(pPass, what.count, what.copies, what.first, 0);
            return;
        }
        SDL_DrawGPUIndexedPrimitives(pPass, what.count, what.copies, what.first, what.firstVertex, 0);
    }
}
