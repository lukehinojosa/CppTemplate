#include <cstring>
#include <utility>

#include <core/Assert.h>

#include "Device.h"
#include "renderer/BothEyes.h"

namespace renderer
{
    namespace
    {
        bool makeModule(const std::vector<unsigned char>& code, VkShaderModule& made)
        {
            Device& gpu = device();
            std::vector<std::uint32_t> words(code.size() / sizeof(std::uint32_t));
            CORE_ASSERT(!words.empty());
            CORE_ASSERT(made == VK_NULL_HANDLE);
            std::memcpy(words.data(), code.data(), words.size() * sizeof(std::uint32_t));
            VkShaderModuleCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
            info.codeSize = words.size() * sizeof(std::uint32_t);
            info.pCode = words.data();
            return worked(gpu.vk.createShaderModule(gpu.device, &info, nullptr, &made), "Couldn't make a shader");
        }

        // What it's given then comes from the half that follows rays, which has all that the other one has
        bool makeRaysHalf(const char* pText, Shader& shader)
        {
            std::vector<unsigned char> code;
            CORE_ASSERT(pText != nullptr);
            CORE_ASSERT(shader.rays == VK_NULL_HANDLE);
            return readHalf(pText, FRAGMENT, Code::SPIRV_RAYS, shader, code) && makeModule(code, shader.rays);
        }

        bool makeHalf(const char* pText, Shader& shader, std::size_t half)
        {
            if (pText == nullptr || !CORE_ASSERT(half <= FRAGMENT))
            {
                return false;
            }
            CORE_ASSERT(shader.halves[half] == VK_NULL_HANDLE);
            const std::size_t markSize = std::strlen(BOTH_EYES_MARK);
            const bool isForEyes = std::strncmp(pText, BOTH_EYES_MARK, markSize) == 0;
            std::vector<unsigned char> code;
            const bool hasRays = half == FRAGMENT && device().hasRays && makeRaysHalf(pText, shader);
            ShaderText known;
            if (!readHalf(isForEyes ? pText + markSize : pText, half, isForEyes ? Code::SPIRV_BOTH_EYES : Code::SPIRV, hasRays ? known : shader, code))
            {
                return false;
            }
            shader.drawsBothEyes = shader.drawsBothEyes || isForEyes;
            return makeModule(code, shader.halves[half]);
        }

        void release(const Shader& shader)
        {
            Garbage& garbage = getGarbage();
            CORE_ASSERT(isOpen());
            garbage.shaders.insert(garbage.shaders.end(), shader.halves.begin(), shader.halves.end());
            garbage.shaders.push_back(shader.rays); // Freeing none does nothing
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
        if (!CORE_ASSERT(isOpen()))
        {
            return 0;
        }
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
        CORE_ASSERT(gpu.calls.empty());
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
