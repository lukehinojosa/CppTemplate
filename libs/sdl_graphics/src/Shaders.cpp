#include "Device.h"

#include <algorithm>
#include <charconv>
#include <cstring>
#include <string_view>

#include <SDL3/SDL_error.h>

#include <core/Assert.h>

namespace sdl_graphics
{
    namespace
    {
        constexpr std::size_t VERTEX = 0;
        constexpr std::size_t FRAGMENT = 1;
        constexpr std::size_t MOST_LINES = 10000;
        constexpr std::string_view BEGINNING = "gpu-shader";

        // Goes through a .gpu file a word at a time
        struct Reader
        {
            std::string_view text;

            std::string_view word()
            {
                const std::size_t start = std::min(text.find_first_not_of(" \r\n"), text.size());
                const std::size_t end = std::min(text.find_first_of(" \r\n", start), text.size());
                CORE_ASSERT(end >= start);
                const std::string_view found = text.substr(start, end - start);
                text.remove_prefix(end);
                return found;
            }

            std::size_t number()
            {
                const std::string_view digits = word();
                std::size_t value = 0;
                CORE_ASSERT(std::from_chars(digits.data(), digits.data() + digits.size(), value).ec == std::errc{});
                return value;
            }
        };

        unsigned int decodeLetter(char letter)
        {
            constexpr std::string_view LETTERS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
            const std::size_t value = LETTERS.find(letter);
            return value == std::string_view::npos ? 0 : (unsigned int)value;
        }

        std::vector<unsigned char> readCode(Reader& reader)
        {
            const std::size_t size = reader.number();
            std::vector<unsigned char> code;
            CORE_ASSERT(size > 0);
            code.reserve(size + 3);
            for (std::size_t lines = 0; lines < MOST_LINES && code.size() < size; lines++)
            {
                const std::string_view line = reader.word();
                if (!CORE_ASSERT(!line.empty() && line.size() % 4 == 0))
                {
                    return {};
                }
                for (std::size_t i = 0; i < line.size(); i += 4)
                {
                    const unsigned int bits = decodeLetter(line[i]) << 18 | decodeLetter(line[i + 1]) << 12 | decodeLetter(line[i + 2]) << 6 | decodeLetter(line[i + 3]);
                    code.push_back((unsigned char)(bits >> 16));
                    code.push_back((unsigned char)(bits >> 8));
                    code.push_back((unsigned char)bits);
                }
            }
            CORE_ASSERT(code.size() >= size);
            code.resize(size);
            return code;
        }

        Uniform& addUniform(Shader& shader, std::string_view name)
        {
            CORE_ASSERT(!name.empty());
            const auto it = std::find_if(shader.uniforms.begin(), shader.uniforms.end(), [name](const Uniform& uniform) { return uniform.name == name; });
            if (it != shader.uniforms.end())
            {
                return *it;
            }
            Uniform uniform;
            uniform.name = name;
            shader.uniforms.push_back(uniform);
            return shader.uniforms.back();
        }

        void readUniform(Reader& reader, Shader& shader, std::size_t half)
        {
            Uniform::Place& place = addUniform(shader, reader.word()).places[half];
            place.isUsed = true;
            place.offset = reader.number();
            place.itemSize = reader.number();
            place.count = reader.number();
            place.stride = reader.number();
            CORE_ASSERT(place.count >= 1);
            CORE_ASSERT(place.offset + place.stride * (place.count - 1) + place.itemSize <= shader.halves[half].values.size());
        }

        void readTextureLine(Reader& reader, Shader& shader)
        {
            Uniform& uniform = addUniform(shader, reader.word());
            const std::size_t slot = reader.number();
            const std::string_view kind = reader.word();
            CORE_ASSERT(kind == "plain" || kind == "cube" || kind == "compared");
            if (!CORE_ASSERT(slot < MAX_TEXTURES))
            {
                return;
            }
            uniform.texture = (int)slot;
            shader.textureKinds.resize(std::max(shader.textureKinds.size(), slot + 1), TextureKind::PLAIN);
            shader.textureKinds[slot] = kind == "cube" ? TextureKind::CUBE : kind == "compared" ? TextureKind::COMPARED : TextureKind::PLAIN;
        }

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
            info.num_uniform_buffers = shader.halves[half].values.empty() ? 0 : 1;
            return SDL_CreateGPUShader(device().pDevice, &info);
        }

        // False for anything but the text of a .gpu file for this half
        bool readHalf(const char* pText, Shader& shader, std::size_t half)
        {
            CORE_ASSERT(half <= FRAGMENT);
            CORE_ASSERT(shader.halves[half].pShader == nullptr);
            const std::string_view text = pText != nullptr ? pText : "";
            const std::size_t start = text.find(BEGINNING);
            Reader reader{ start != std::string_view::npos ? text.substr(start + BEGINNING.size()) : "" };
            if (reader.word() != (half == VERTEX ? "vert" : "frag"))
            {
                return false;
            }
            const bool isDirect3D = (SDL_GetGPUShaderFormats(device().pDevice) & SDL_GPU_SHADERFORMAT_DXIL) != 0;
            const std::string_view wanted = isDirect3D ? "dxil" : "spirv";
            std::vector<unsigned char> code;
            for (std::size_t i = 0; i < MOST_LINES && code.empty(); i++)
            {
                const std::string_view what = reader.word();
                if (what == "block")
                {
                    shader.halves[half].values.assign(reader.number(), 0);
                }
                else if (what == "uniform")
                {
                    readUniform(reader, shader, half);
                }
                else if (what == "texture")
                {
                    readTextureLine(reader, shader);
                }
                else if (what == "input")
                {
                    const std::string name(reader.word());
                    shader.inputs.push_back({ name, (int)reader.number() });
                }
                else if (what == wanted)
                {
                    code = readCode(reader);
                }
                else if (what == "spirv")
                {
                    CORE_ASSERT(!readCode(reader).empty());
                }
                else
                {
                    return false;
                }
            }
            shader.halves[half].pShader = create(code, isDirect3D ? SDL_GPU_SHADERFORMAT_DXIL : SDL_GPU_SHADERFORMAT_SPIRV, shader, half);
            return shader.halves[half].pShader != nullptr;
        }

        void release(const Shader& shader)
        {
            CORE_ASSERT(device().pDevice != nullptr);
            for (const ShaderHalf& half : shader.halves)
            {
                SDL_ReleaseGPUShader(device().pDevice, half.pShader);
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
        if (!readHalf(pVertex, shader, VERTEX) || !readHalf(pFragment, shader, FRAGMENT))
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
        CORE_ASSERT(pName != nullptr);
        for (std::size_t i = 0; pShader != nullptr && pName != nullptr && i < pShader->uniforms.size(); i++)
        {
            if (pShader->uniforms[i].name == pName)
            {
                return (int)i;
            }
        }
        return -1;
    }

    int findInput(unsigned int shader, const char* pName)
    {
        const Shader* pShader = findShader(shader);
        CORE_ASSERT(pName != nullptr);
        for (std::size_t i = 0; pShader != nullptr && pName != nullptr && i < pShader->inputs.size(); i++)
        {
            if (pShader->inputs[i].first == pName)
            {
                return pShader->inputs[i].second;
            }
        }
        return -1;
    }

    void setUniform(unsigned int id, int uniform, const void* pItems, std::size_t itemSize, int count)
    {
        Shader* pShader = findShader(id);
        if (pShader == nullptr || uniform < 0)
        {
            return;
        }
        if (!CORE_ASSERT((std::size_t)uniform < pShader->uniforms.size()) || !CORE_ASSERT(pItems != nullptr && count >= 0))
        {
            return;
        }
        const Uniform& target = pShader->uniforms[(std::size_t)uniform];
        CORE_ASSERT(itemSize > 0);
        if (target.texture >= 0)
        {
            int place = 0;
            std::memcpy(&place, pItems, std::min(itemSize, sizeof(place)));
            if (CORE_ASSERT(place >= 0 && place < (int)MAX_TEXTURES))
            {
                pShader->textures[(std::size_t)target.texture] = (std::size_t)place;
            }
            return;
        }
        for (std::size_t half = 0; half < pShader->halves.size(); half++)
        {
            const Uniform::Place& place = target.places[half];
            const std::size_t fitting = place.isUsed ? std::min((std::size_t)count, place.count) : 0;
            unsigned char* pValues = pShader->halves[half].values.data() + place.offset;
            for (std::size_t i = 0; i < fitting; i++)
            {
                std::memcpy(pValues + i * place.stride, (const unsigned char*)pItems + i * itemSize, std::min(itemSize, place.itemSize));
            }
        }
        pShader->hasChanged = true;
    }
}
