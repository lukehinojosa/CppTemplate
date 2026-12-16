#include <cstring>
#include <utility>

#include <core/Assert.h>

#include "Device.h"
#include "renderer/BothEyes.h"

namespace renderer
{
    namespace
    {
        bool makeHalf(const char* pText, Shader& shader, std::size_t half)
        {
            Device& gpu = device();
            if (pText == nullptr || !CORE_ASSERT(half <= FRAGMENT))
            {
                return false;
            }
            CORE_ASSERT(shader.halves[half] == VK_NULL_HANDLE);
            const std::size_t markSize = std::strlen(BOTH_EYES_MARK);
            const bool isForEyes = std::strncmp(pText, BOTH_EYES_MARK, markSize) == 0;
            std::vector<unsigned char> code;
            if (!readHalf(isForEyes ? pText + markSize : pText, half, isForEyes ? Code::SPIRV_BOTH_EYES : Code::SPIRV, shader, code))
            {
                return false;
            }
            std::vector<std::uint32_t> words(code.size() / sizeof(std::uint32_t));
            std::memcpy(words.data(), code.data(), words.size() * sizeof(std::uint32_t));
            VkShaderModuleCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
            info.codeSize = words.size() * sizeof(std::uint32_t);
            info.pCode = words.data();
            shader.drawsBothEyes = shader.drawsBothEyes || isForEyes;
            return worked(gpu.vk.createShaderModule(gpu.device, &info, nullptr, &shader.halves[half]), "Couldn't make a shader");
        }

        void release(const Shader& shader)
        {
            Garbage& garbage = getGarbage();
            CORE_ASSERT(isOpen());
            garbage.shaders.insert(garbage.shaders.end(), shader.halves.begin(), shader.halves.end());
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
