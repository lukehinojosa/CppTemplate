#include "Device.h"

#include <algorithm>
#include <cstring>

#include <core/Assert.h>

namespace renderer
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
        bool describeView(Call& call)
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
            const bool isShifted = state.shift.target == device().target;
            const float x = isShifted ? state.shift.x : 0.0f;
            const float y = isShifted ? state.shift.y : 0.0f;
            call.viewport = { (float)view.x + x, (float)view.y + y, (float)view.width, (float)view.height, 0.0f, 1.0f };
            call.scissor = { left, low, right - left, high - low };
            return true;
        }

        bool describeTextures(Call& call, const Shader& shader)
        {
            Device& gpu = device();
            CORE_ASSERT(shader.textureKinds.size() <= MAX_TEXTURES);
            CORE_ASSERT(call.textureCount == 0);
            for (std::size_t i = 0; i < shader.textureKinds.size(); i++)
            {
                const TextureKind kind = shader.textureKinds[i];
                CORE_ASSERT(kind != TextureKind::EYES); // Only headsets draw those, without SDL
                Texture* pTexture = findTexture(gpu.boundTextures[shader.textures[i]]);
                const bool fits = pTexture != nullptr && pTexture->shape.samples == 1 && pTexture->shape.isCube == (kind == TextureKind::CUBE) &&
                                  pTexture->sampling.comparesDepth == (kind == TextureKind::COMPARED);
                pTexture = fits ? pTexture : findTexture(gpu.fallbacks[(std::size_t)kind]);
                if (!CORE_ASSERT(pTexture != nullptr))
                {
                    return false;
                }
                pTexture->lastUse = gpu.batch;
                call.textures[i] = { pTexture->pTexture, pTexture->pSampler };
            }
            call.textureCount = (Uint32)shader.textureKinds.size();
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
                call.buffers[call.bufferCount] = { pBuffer->pBuffer, (Uint32)given.offset };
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
                call.pCounts = pCounts->pBuffer;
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
            call.indices = { pIndices->pBuffer, 0 };
            return true;
        }

        void describeValues(Call& call, Shader& shader)
        {
            Device& gpu = device();
            CORE_ASSERT(gpu.state.shader != 0);
            call.firstValue = gpu.values.size();
            if (gpu.pushedShader == gpu.state.shader && !shader.hasChanged)
            {
                return;
            }
            for (std::size_t half = 0; half < call.valueCounts.size(); half++)
            {
                const std::vector<unsigned char>& values = shader.values[half];
                gpu.values.insert(gpu.values.end(), values.begin(), values.end());
                call.valueCounts[half] = values.size();
            }
            gpu.pushedShader = gpu.state.shader;
            shader.hasChanged = false;
            CORE_ASSERT(gpu.values.size() >= call.firstValue);
        }

        void sendValues(const Call& call)
        {
            Device& gpu = device();
            const std::size_t vertexCount = call.valueCounts[0];
            const std::size_t fragmentCount = call.valueCounts[1];
            CORE_ASSERT(gpu.pCommands != nullptr);
            CORE_ASSERT(call.firstValue + vertexCount + fragmentCount <= gpu.values.size());
            const unsigned char* pValues = gpu.values.data() + call.firstValue;
            if (vertexCount > 0)
            {
                SDL_PushGPUVertexUniformData(gpu.pCommands, 0, pValues, (Uint32)vertexCount);
            }
            if (fragmentCount > 0)
            {
                SDL_PushGPUFragmentUniformData(gpu.pCommands, 0, pValues + vertexCount, (Uint32)fragmentCount);
            }
        }

        void drawCall(const Call& call)
        {
            SDL_GPURenderPass* pPass = device().pPass;
            CORE_ASSERT(pPass != nullptr);
            CORE_ASSERT(call.what.count > 0 && call.what.copies > 0);
            sendValues(call);
            SDL_SetGPUViewport(pPass, &call.viewport);
            SDL_SetGPUScissor(pPass, &call.scissor);
            if (call.textureCount > 0)
            {
                SDL_BindGPUFragmentSamplers(pPass, 0, call.textures.data(), call.textureCount);
            }
            SDL_BindGPUVertexBuffers(pPass, 0, call.buffers.data(), call.bufferCount);
            const Draw& what = call.what;
            if (call.pCounts != nullptr)
            {
                SDL_DrawGPUPrimitivesIndirect(pPass, call.pCounts, (Uint32)what.countsOffset, 1);
                return;
            }
            if (what.indexSize == IndexSize::NONE)
            {
                SDL_DrawGPUPrimitives(pPass, what.count, what.copies, what.first, 0);
                return;
            }
            SDL_BindGPUIndexBuffer(pPass, &call.indices, what.indexSize == IndexSize::TWO_BYTES ? SDL_GPU_INDEXELEMENTSIZE_16BIT : SDL_GPU_INDEXELEMENTSIZE_32BIT);
            SDL_DrawGPUIndexedPrimitives(pPass, what.count, what.copies, what.first, what.firstVertex, 0);
        }

        void turnRightWayUp(Call& call, int height)
        {
            CORE_ASSERT(height > 0);
            CORE_ASSERT(call.key.target.isRightWayUp == 0);
            call.key.target.isRightWayUp = 1;
            call.viewport.y = (float)height - call.viewport.y;
            call.viewport.h = -call.viewport.h;
            call.scissor.y = height - call.scissor.y - call.scissor.h;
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

    void drawCalls(int screenHeight)
    {
        Device& gpu = device();
        CORE_ASSERT(gpu.pPass != nullptr);
        for (Call& call : gpu.calls)
        {
            if (screenHeight > 0)
            {
                turnRightWayUp(call, screenHeight);
            }
            SDL_GPUGraphicsPipeline* pPipeline = findPipeline(call.key);
            if (pPipeline == nullptr)
            {
                sendValues(call); // The draws after it may count on them
                continue;
            }
            if (pPipeline != gpu.pPipelineInUse)
            {
                SDL_BindGPUGraphicsPipeline(gpu.pPass, pPipeline);
                gpu.pPipelineInUse = pPipeline;
            }
            drawCall(call);
        }
        gpu.calls.clear();
        gpu.values.clear();
        CORE_ASSERT(gpu.calls.empty());
    }

    void draw(const Geometry& geometry, const Draw& what)
    {
        Device& gpu = device();
        Shader* pShader = findShader(gpu.state.shader);
        if (pShader == nullptr || what.count == 0 || what.copies == 0)
        {
            return;
        }
        const bool isLate = gpu.isWindowDrawnLate && gpu.target == WINDOW;
        if (isLate)
        {
            fitWindowTarget();
        }
        else if (pass() == nullptr)
        {
            return;
        }
        Call call{};
        call.what = what;
        if (!describeView(call) || !describeTextures(call, *pShader) || !describeBuffers(call, *pShader, geometry))
        {
            return;
        }
        call.key = describePipeline(gpu.state, geometry, what.primitive, *pShader, describeTarget());
        describeValues(call, *pShader);
        gpu.calls.push_back(call);
        if (!isLate)
        {
            drawCalls();
        }
    }
}
