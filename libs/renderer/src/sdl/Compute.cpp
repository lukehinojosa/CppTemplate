#include <algorithm>
#include <cstring>
#include <utility>

#include <SDL3/SDL_error.h>

#include <core/Assert.h>

#include "Device.h"

namespace renderer
{
    namespace
    {
        constexpr std::size_t MOST_GIVEN = 8; // Of each kind to one shader
        using Given = ComputeParts::Given;

        ComputeShader* findComputeShader(unsigned int id)
        {
            std::unordered_map<unsigned int, ComputeShader>& shaders = device().computeShaders;
            const auto it = shaders.find(id);
            return it == shaders.end() ? nullptr : &it->second;
        }

        SDL_GPUComputePipeline* create(const std::vector<unsigned char>& code, SDL_GPUShaderFormat format, const ShaderText& shader)
        {
            const ComputeParts& parts = shader.compute;
            SDL_GPUComputePipelineCreateInfo info{};
            CORE_ASSERT(!code.empty());
            CORE_ASSERT(std::max({ parts.textures.size(), parts.read.size(), parts.pictures.size(), parts.written.size() }) <= MOST_GIVEN);
            info.code_size = code.size();
            info.code = code.data();
            info.entrypoint = "main";
            info.format = format;
            info.num_samplers = (Uint32)parts.textures.size();
            info.num_readonly_storage_buffers = (Uint32)parts.read.size();
            info.num_readwrite_storage_textures = (Uint32)parts.pictures.size();
            info.num_readwrite_storage_buffers = (Uint32)parts.written.size();
            info.num_uniform_buffers = shader.values[COMPUTE].empty() ? 0 : 1;
            info.threadcount_x = parts.threads[0];
            info.threadcount_y = parts.threads[1];
            info.threadcount_z = parts.threads[2];
            return SDL_CreateGPUComputePipeline(device().pDevice, &info);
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

        SDL_GPUComputePass* beginPass(SDL_GPUCommandBuffer* pCommands, const ComputeParts& parts)
        {
            const std::uint64_t batch = device().batch;
            std::array<SDL_GPUStorageTextureReadWriteBinding, MOST_GIVEN> pictures{};
            std::array<SDL_GPUStorageBufferReadWriteBinding, MOST_GIVEN> written{};
            CORE_ASSERT(pCommands != nullptr);
            std::transform(parts.pictures.begin(), parts.pictures.end(), pictures.begin(), [batch](const Given& given)
            {
                Texture& texture = *findTexture(given.id);
                SDL_GPUStorageTextureReadWriteBinding binding{};
                binding.texture = texture.pTexture;
                texture.lastUse = batch;
                texture.isBlank = false;
                return binding;
            });
            std::transform(parts.written.begin(), parts.written.end(), written.begin(), [batch](const Given& given)
            {
                Buffer& buffer = *findBuffer(given.id);
                SDL_GPUStorageBufferReadWriteBinding binding{};
                binding.buffer = buffer.pBuffer;
                buffer.lastUse = batch;
                return binding;
            });
            SDL_GPUComputePass* pPass = SDL_BeginGPUComputePass(pCommands, pictures.data(), (Uint32)parts.pictures.size(), written.data(), (Uint32)parts.written.size());
            CORE_ASSERT(pPass != nullptr);
            return pPass;
        }

        void bindRead(SDL_GPUComputePass* pPass, const ComputeParts& parts)
        {
            const std::uint64_t batch = device().batch;
            CORE_ASSERT(pPass != nullptr);
            for (std::size_t i = 0; i < parts.textures.size(); i++)
            {
                Texture& texture = *findTexture(parts.textures[i].id);
                const SDL_GPUTextureSamplerBinding binding{ texture.pTexture, texture.pSampler };
                texture.lastUse = batch;
                SDL_BindGPUComputeSamplers(pPass, (Uint32)i, &binding, 1);
            }
            for (std::size_t i = 0; i < parts.read.size(); i++)
            {
                Buffer& buffer = *findBuffer(parts.read[i].id);
                buffer.lastUse = batch;
                SDL_BindGPUComputeStorageBuffers(pPass, (Uint32)i, &buffer.pBuffer, 1);
            }
            CORE_ASSERT(parts.textures.size() <= MOST_GIVEN);
        }
    }

    unsigned int makeComputeShader(const char* pText)
    {
        Device& gpu = device();
        std::vector<unsigned char> code;
        ComputeShader shader;
        if (!CORE_ASSERT(gpu.pDevice != nullptr))
        {
            return 0;
        }
        const bool isDirect3D = (SDL_GetGPUShaderFormats(gpu.pDevice) & SDL_GPU_SHADERFORMAT_DXIL) != 0;
        SDL_ClearError();
        if (readCompute(pText, isDirect3D ? Code::DXIL : Code::SPIRV, shader, code))
        {
            shader.pPipeline = create(code, isDirect3D ? SDL_GPU_SHADERFORMAT_DXIL : SDL_GPU_SHADERFORMAT_SPIRV, shader);
        }
        if (shader.pPipeline == nullptr)
        {
            warn("Couldn't make a compute shader. It has to be a .gpu file from tools/build_shaders.py, not GLSL");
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
            CORE_ASSERT(pShader->pPipeline != nullptr);
            SDL_ReleaseGPUComputePipeline(device().pDevice, pShader->pPipeline);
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
        const ComputeShader* pShader = findComputeShader(id);
        if (!CORE_ASSERT(pShader != nullptr) || !isComplete(pShader->compute) || threads[0] * threads[1] * threads[2] == 0)
        {
            return;
        }
        endPass();
        SDL_GPUCommandBuffer* pCommands = commands();
        const std::vector<unsigned char>& values = pShader->values[COMPUTE];
        if (pCommands == nullptr)
        {
            return;
        }
        if (!values.empty())
        {
            SDL_PushGPUComputeUniformData(pCommands, 0, values.data(), (Uint32)values.size());
        }
        std::array<Uint32, 3> groups{};
        std::transform(threads.begin(), threads.end(), pShader->compute.threads.begin(), groups.begin(), [](std::uint32_t all, std::uint32_t each) { return (all + each - 1) / each; });
        SDL_GPUComputePass* pPass = beginPass(pCommands, pShader->compute);
        SDL_BindGPUComputePipeline(pPass, pShader->pPipeline);
        bindRead(pPass, pShader->compute);
        SDL_DispatchGPUCompute(pPass, groups[0], groups[1], groups[2]);
        SDL_EndGPUComputePass(pPass);
    }

    unsigned int makeBufferReader(std::size_t size)
    {
        Device& gpu = device();
        const SDL_GPUTransferBufferCreateInfo info{ SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, (Uint32)size, 0 };
        SDL_GPUTransferBuffer* pTransfer = CORE_ASSERT(size > 0) ? SDL_CreateGPUTransferBuffer(gpu.pDevice, &info) : nullptr;
        if (pTransfer == nullptr)
        {
            return 0;
        }
        const unsigned int id = nextId();
        CORE_ASSERT(id != 0);
        gpu.readers[id] = { pTransfer, size };
        return id;
    }

    void freeBufferReader(unsigned int id)
    {
        Device& gpu = device();
        const auto it = gpu.readers.find(id);
        if (it != gpu.readers.end())
        {
            CORE_ASSERT(it->second.pTransfer != nullptr);
            SDL_ReleaseGPUTransferBuffer(gpu.pDevice, it->second.pTransfer);
            gpu.readers.erase(it);
        }
    }

    bool startReadingBuffer(unsigned int id, unsigned int buffer, std::size_t offset, std::size_t size)
    {
        Device& gpu = device();
        const auto it = gpu.readers.find(id);
        Buffer* pBuffer = findBuffer(buffer);
        if (it == gpu.readers.end() || !CORE_ASSERT(pBuffer != nullptr) || !CORE_ASSERT(size > 0 && offset + size <= pBuffer->size && size <= it->second.size))
        {
            return false;
        }
        endPass();
        SDL_GPUCopyPass* pPass = commands() != nullptr ? SDL_BeginGPUCopyPass(gpu.pCommands) : nullptr;
        if (pPass == nullptr)
        {
            return false;
        }
        const SDL_GPUBufferRegion from{ pBuffer->pBuffer, (Uint32)offset, (Uint32)size };
        const SDL_GPUTransferBufferLocation to{ it->second.pTransfer, 0 };
        SDL_DownloadFromGPUBuffer(pPass, &from, &to);
        SDL_EndGPUCopyPass(pPass);
        pBuffer->lastUse = gpu.batch;
        it->second.batch = gpu.batch;
        CORE_ASSERT(it->second.batch != 0);
        return true;
    }

    bool finishReadingBuffer(unsigned int id, std::size_t size, bool waits, const std::function<void(const void* pFound)>& take)
    {
        Device& gpu = device();
        const auto it = gpu.readers.find(id);
        if (it == gpu.readers.end() || it->second.batch == 0 || !CORE_ASSERT(take != nullptr) || !CORE_ASSERT(size <= it->second.size))
        {
            return false;
        }
        if (waits)
        {
            submit(Wait::FOR_CARD);
        }
        // Those sent but not finished are the last few there were
        if (it->second.batch + gpu.submissions.size() >= gpu.batch)
        {
            return false;
        }
        const void* pFound = SDL_MapGPUTransferBuffer(gpu.pDevice, it->second.pTransfer, false);
        if (!CORE_ASSERT(pFound != nullptr))
        {
            return false;
        }
        take(pFound);
        SDL_UnmapGPUTransferBuffer(gpu.pDevice, it->second.pTransfer);
        it->second.batch = 0;
        return true;
    }
}
