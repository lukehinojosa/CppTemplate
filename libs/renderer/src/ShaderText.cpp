#include "ShaderText.h"

#include <algorithm>
#include <charconv>
#include <cstring>
#include <string_view>

#include <core/Assert.h>

namespace renderer
{
    namespace
    {
        constexpr std::size_t MOST_LINES = 10000;
        constexpr std::string_view BEGINNING = "gpu-shader";
        constexpr std::string_view RAYS_BEGINNING = "rays-shader"; // Of a second part, with a description of its own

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

        Uniform& addUniform(ShaderText& shader, std::string_view name)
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

        void readUniform(Reader& reader, ShaderText& shader, std::size_t half)
        {
            Uniform::Place& place = addUniform(shader, reader.word()).places[half];
            place.isUsed = true;
            place.offset = reader.number();
            place.itemSize = reader.number();
            place.count = reader.number();
            place.stride = reader.number();
            CORE_ASSERT(place.count >= 1);
            CORE_ASSERT(place.offset + place.stride * (place.count - 1) + place.itemSize <= shader.values[half].size());
        }

        void readTextureLine(Reader& reader, ShaderText& shader)
        {
            Uniform& uniform = addUniform(shader, reader.word());
            const std::size_t slot = reader.number();
            const std::string_view kind = reader.word();
            CORE_ASSERT(kind == "plain" || kind == "cube" || kind == "compared" || kind == "eyes");
            if (!CORE_ASSERT(slot < MAX_TEXTURES))
            {
                return;
            }
            uniform.texture = (int)slot;
            shader.textureKinds.resize(std::max(shader.textureKinds.size(), slot + 1), TextureKind::PLAIN);
            shader.textureKinds[slot] = kind == "cube"       ? TextureKind::CUBE
                                        : kind == "compared" ? TextureKind::COMPARED
                                        : kind == "eyes"     ? TextureKind::EYES
                                                             : TextureKind::PLAIN;
        }

        std::string_view getName(Code code)
        {
            return code == Code::DXIL ? "dxil" : code == Code::SPIRV_BOTH_EYES ? "spirv-both-eyes" : "spirv";
        }

        void readGiven(Reader& reader, std::vector<ComputeParts::Given>& all)
        {
            const std::string name(reader.word());
            const std::size_t place = reader.number();
            CORE_ASSERT(!name.empty());
            CORE_ASSERT(place >= all.size());
            all.push_back({ name });
        }

        // False for one that only compute shaders have, and isn't one of theirs either
        bool readComputeLine(std::string_view what, Reader& reader, ComputeParts& parts)
        {
            CORE_ASSERT(!what.empty());
            if (what == "threads")
            {
                std::generate(parts.threads.begin(), parts.threads.end(), [&reader]() { return (std::uint32_t)reader.number(); });
                return CORE_ASSERT(parts.threads[0] * parts.threads[1] * parts.threads[2] > 0);
            }
            if (what == "texture" || what == "picture")
            {
                readGiven(reader, what == "texture" ? parts.textures : parts.pictures);
                return what == "picture" || reader.word() == "plain";
            }
            if (what == "buffer")
            {
                std::vector<ComputeParts::Given> one;
                readGiven(reader, one);
                (reader.word() == "written" ? parts.written : parts.read).push_back(one.front());
                return true;
            }
            return false;
        }

        // False for a line that shouldn't be there
        bool readLine(std::string_view what, Reader& reader, std::size_t half, ShaderText& shader)
        {
            CORE_ASSERT(half <= FRAGMENT);
            if (what == "block")
            {
                shader.values[half].assign(reader.number(), 0);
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
            else
            {
                // Another kind of code than the one that's wanted
                return (what == "spirv" || what == "dxil" || what == "spirv-both-eyes") && CORE_ASSERT(!readCode(reader).empty());
            }
            return true;
        }
    }

    bool readHalf(const char* pText, std::size_t half, Code wanted, ShaderText& shader, std::vector<unsigned char>& code)
    {
        CORE_ASSERT(half <= FRAGMENT);
        CORE_ASSERT(code.empty());
        const std::string_view text = pText != nullptr ? pText : "";
        const std::string_view beginning = wanted == Code::SPIRV_RAYS ? RAYS_BEGINNING : BEGINNING;
        const std::size_t start = text.find(beginning);
        Reader reader{ start != std::string_view::npos ? text.substr(start + beginning.size()) : "" };
        if (reader.word() != (half == VERTEX ? "vert" : "frag"))
        {
            return false;
        }
        for (std::size_t i = 0; i < MOST_LINES && code.empty(); i++)
        {
            const std::string_view what = reader.word();
            if (what == getName(wanted))
            {
                code = readCode(reader);
            }
            else if (!readLine(what, reader, half, shader))
            {
                return false;
            }
        }
        return !code.empty();
    }

    bool readCompute(const char* pText, Code wanted, ShaderText& shader, std::vector<unsigned char>& code)
    {
        const std::string_view text = pText != nullptr ? pText : "";
        const std::string_view beginning = wanted == Code::SPIRV_RAYS ? RAYS_BEGINNING : BEGINNING;
        const std::size_t start = text.find(beginning);
        Reader reader{ start != std::string_view::npos ? text.substr(start + beginning.size()) : "" };
        CORE_ASSERT(wanted != Code::SPIRV_BOTH_EYES);
        CORE_ASSERT(code.empty());
        if (reader.word() != "comp")
        {
            return false;
        }
        for (std::size_t i = 0; i < MOST_LINES && code.empty(); i++)
        {
            const std::string_view what = reader.word();
            if (what == getName(wanted))
            {
                code = readCode(reader);
            }
            else if (what.empty() || (!readComputeLine(what, reader, shader.compute) && !readLine(what, reader, COMPUTE, shader)))
            {
                return false;
            }
        }
        return !code.empty();
    }

    bool give(std::vector<ComputeParts::Given>& all, const char* pName, unsigned int id)
    {
        CORE_ASSERT(pName != nullptr);
        const auto it = std::find_if(all.begin(), all.end(), [pName](const ComputeParts::Given& given) { return given.name == pName; });
        if (it == all.end())
        {
            return false;
        }
        CORE_ASSERT(!it->name.empty());
        it->id = id;
        return true;
    }

    int findUniform(const ShaderText& shader, const char* pName)
    {
        CORE_ASSERT(pName != nullptr);
        for (std::size_t i = 0; pName != nullptr && i < shader.uniforms.size(); i++)
        {
            if (shader.uniforms[i].name == pName)
            {
                return (int)i;
            }
        }
        return -1;
    }

    int findInput(const ShaderText& shader, const char* pName)
    {
        CORE_ASSERT(pName != nullptr);
        for (std::size_t i = 0; pName != nullptr && i < shader.inputs.size(); i++)
        {
            if (shader.inputs[i].first == pName)
            {
                return shader.inputs[i].second;
            }
        }
        return -1;
    }

    void setUniform(ShaderText& shader, int uniform, const void* pItems, std::size_t itemSize, int count)
    {
        if (uniform < 0)
        {
            return;
        }
        if (!CORE_ASSERT((std::size_t)uniform < shader.uniforms.size()) || !CORE_ASSERT(pItems != nullptr && count >= 0))
        {
            return;
        }
        const Uniform& target = shader.uniforms[(std::size_t)uniform];
        CORE_ASSERT(itemSize > 0);
        if (target.texture >= 0)
        {
            int place = 0;
            std::memcpy(&place, pItems, std::min(itemSize, sizeof(place)));
            if (CORE_ASSERT(place >= 0 && place < (int)MAX_TEXTURES))
            {
                shader.textures[(std::size_t)target.texture] = (std::size_t)place;
            }
            return;
        }
        for (std::size_t half = 0; half < shader.values.size(); half++)
        {
            const Uniform::Place& place = target.places[half];
            const std::size_t fitting = place.isUsed ? std::min((std::size_t)count, place.count) : 0;
            unsigned char* pValues = shader.values[half].data() + place.offset;
            const std::size_t size = std::min(itemSize, place.itemSize);
            for (std::size_t i = 0; i < fitting; i++)
            {
                const unsigned char* pItem = (const unsigned char*)pItems + i * itemSize;
                shader.hasChanged = shader.hasChanged || std::memcmp(pValues + i * place.stride, pItem, size) != 0;
                std::memcpy(pValues + i * place.stride, pItem, size);
            }
        }
    }
}
