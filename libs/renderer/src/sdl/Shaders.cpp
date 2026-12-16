#include "Device.h"

#include <utility>

#include <SDL3/SDL_error.h>

#include <core/Assert.h>

namespace renderer
{
    namespace
    {
        SDL_GPUShader* create(const std::vector<unsigned char>& code, SDL_GPUShaderFormat format, const Shader& shader, std::size_t half)
        {
            CORE_ASSERT(!code.empty());
            CORE_ASSERT(half <= FRAGMENT);
            SDL_GPUShaderCreateInfo info{};
            info.code_size = code.size();
            info.code = code.data();
            info.entrypoint = "main";
            info.format = format;
            info.stage = half == VERTEX ? SDL_GPU_SHADERSTAGE_VERTEX : SDL_GPU_SHADERSTAGE_FRAGMENT;
            info.num_samplers = half == VERTEX ? 0 : (Uint32)shader.textureKinds.size();
            info.num_uniform_buffers = shader.values[half].empty() ? 0 : 1;
            return SDL_CreateGPUShader(device().pDevice, &info);
        }

        bool makeHalf(const char* pText, Shader& shader, std::size_t half)
        {
            CORE_ASSERT(half <= FRAGMENT);
            CORE_ASSERT(shader.halves[half] == nullptr);
            const bool isDirect3D = (SDL_GetGPUShaderFormats(device().pDevice) & SDL_GPU_SHADERFORMAT_DXIL) != 0;
            std::vector<unsigned char> code;
            if (!readHalf(pText, half, isDirect3D ? Code::DXIL : Code::SPIRV, shader, code))
            {
                return false;
            }
            shader.halves[half] = create(code, isDirect3D ? SDL_GPU_SHADERFORMAT_DXIL : SDL_GPU_SHADERFORMAT_SPIRV, shader, half);
            return shader.halves[half] != nullptr;
        }

        void release(const Shader& shader)
        {
            CORE_ASSERT(device().pDevice != nullptr);
            for (SDL_GPUShader* pHalf : shader.halves)
            {
                SDL_ReleaseGPUShader(device().pDevice, pHalf);
            }
        }
    }

    Shader* findShader(unsigned int id)
    {
        std::unordered_map<unsigned int, Shader>& shaders = device().shaders;
        const auto it = shaders.find(id);
        return it == shaders.end() ? nullptr : &it->second;
    }

    unsigned int makeShader(const char* pVertex, const char* pFragment)
    {
        Device& gpu = device();
        if (!CORE_ASSERT(gpu.pDevice != nullptr))
        {
            return 0;
        }
        SDL_ClearError();
        Shader shader;
        if (!makeHalf(pVertex, shader, VERTEX) || !makeHalf(pFragment, shader, FRAGMENT))
        {
            warn("Couldn't make a shader. It has to be a .gpu file from tools/build_shaders.py, not GLSL");
            release(shader);
            return 0;
        }
        const unsigned int id = nextId();
        CORE_ASSERT(id != 0);
        gpu.shaders[id] = std::move(shader);
        return id;
    }

    void freeShader(unsigned int id)
    {
        Device& gpu = device();
        const Shader* pShader = findShader(id);
        if (pShader == nullptr)
        {
            return;
        }
        CORE_ASSERT(id != 0);
        endPass(); // Does the draws still waiting to use it
        freePipelines(id);
        release(*pShader);
        gpu.shaders.erase(id);
        gpu.state.shader = gpu.state.shader == id ? 0 : gpu.state.shader;
        CORE_ASSERT(gpu.pPipelineInUse == nullptr);
        gpu.pushedShader = gpu.pushedShader == id ? 0 : gpu.pushedShader;
    }

    int findUniform(unsigned int shader, const char* pName)
    {
        const Shader* pShader = findShader(shader);
        return pShader != nullptr ? findUniform(*pShader, pName) : -1;
    }

    int findInput(unsigned int shader, const char* pName)
    {
        const Shader* pShader = findShader(shader);
        return pShader != nullptr ? findInput(*pShader, pName) : -1;
    }

    void setUniform(unsigned int shader, int uniform, const void* pItems, std::size_t itemSize, int count)
    {
        Shader* pShader = findShader(shader);
        if (pShader != nullptr)
        {
            setUniform(*pShader, uniform, pItems, itemSize, count);
        }
    }
}
