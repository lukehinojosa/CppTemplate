#include "engine/Shader.h"

#include <algorithm>
#include <cstring>
#include <utility>

#include "BothEyes.h"
#include "LiveReload.h"
#include "Platform.h"
#include "RaylibResources.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        bool& areBothEyesDrawn()
        {
            static bool areDrawn = false;
            return areDrawn;
        }

        std::unique_ptr<ShaderProgram> makeProgram(const std::string& vertex, const std::string& fragment)
        {
            CORE_ASSERT(!vertex.empty() && !fragment.empty());
            const ::Shader loaded = LoadShaderFromMemory(vertex.c_str(), fragment.c_str());
            // raylib falls back to its own plain shader when there's a mistake
            if (loaded.id != 0 && loaded.id != rlGetShaderIdDefault())
            {
                return std::make_unique<ShaderProgram>(loaded);
            }
            if (loaded.id == 0)
            {
                MemFree(loaded.locs);
            }
            return nullptr;
        }

        constexpr int MATRIX = -1; // A kind of value raylib has no name for

        // Those that can be given an edited file
        std::vector<Shader::Data*>& getLiveShaders()
        {
            static std::vector<Shader::Data*> shaders;
            return shaders;
        }

        // False when there's a mistake in it
        [[nodiscard]] bool makePrograms(Shader::Data& data, const std::string& vertex, const std::string& fragment)
        {
            CORE_ASSERT(!vertex.empty() && !fragment.empty());
            const std::string header = platform::shaderHeader();
            std::unique_ptr<ShaderProgram> pOneEye = makeProgram(header + vertex, header + fragment);
            if (pOneEye == nullptr)
            {
                return false;
            }
            data.pOneEye = std::move(pOneEye);
            if (bothEyes::isPossible())
            {
                data.pBothEyes = makeProgram(bothEyes::makeVertex(vertex.c_str()), header + fragment);
            }
            CORE_ASSERT(data.pOneEye != nullptr);
            return true;
        }

        std::size_t getValueSize(int kind)
        {
            switch (kind)
            {
            case SHADER_UNIFORM_VEC2:
                return sizeof(Vector2);
            case SHADER_UNIFORM_VEC3:
                return sizeof(Vector3);
            case SHADER_UNIFORM_VEC4:
                return sizeof(Vector4);
            case MATRIX:
                return sizeof(Matrix);
            default:
                CORE_ASSERT(kind == SHADER_UNIFORM_INT || kind == SHADER_UNIFORM_FLOAT);
                return sizeof(float);
            }
        }

        // So a new version of the shader can be told the same
        void keep(Shader::Data& data, const char* pName, const void* pValues, int kind, std::size_t count)
        {
            CORE_ASSERT(pName != nullptr && pValues != nullptr);
            const auto it = data.kept.find(pName);
            Shader::Data::Kept& kept = it != data.kept.end() ? it->second : data.kept[pName];
            const std::byte* pBytes = static_cast<const std::byte*>(pValues);
            kept.kind = kind;
            kept.count = count;
            kept.values.assign(pBytes, pBytes + count * getValueSize(kind));
            CORE_ASSERT(kept.values.size() >= count);
        }

        void tellAgain(const Shader::Data& data)
        {
            for (ShaderProgram* pProgram : { data.pOneEye.get(), data.pBothEyes.get() })
            {
                for (const std::pair<const std::string, Shader::Data::Kept>& each : data.kept)
                {
                    const Shader::Data::Kept& kept = each.second;
                    const int place = pProgram != nullptr ? pProgram->findUniform(each.first.c_str()) : -1;
                    if (kept.kind != MATRIX && place >= 0)
                    {
                        SetShaderValueV(pProgram->shader, place, kept.values.data(), kept.kind, (int)kept.count);
                    }
                    else if (place >= 0 && CORE_ASSERT(kept.values.size() == sizeof(Matrix)))
                    {
                        Matrix matrix{};
                        std::memcpy(&matrix, kept.values.data(), sizeof(matrix));
                        SetShaderValueMatrix(pProgram->shader, place, matrix);
                    }
                }
            }
            CORE_ASSERT(data.pOneEye != nullptr);
        }

        // The first line of what's made from a file says which one it was
        [[nodiscard]] bool isMadeFrom(const std::string& made, const std::string& file)
        {
            CORE_ASSERT(!file.empty());
            const std::string beginning = "// Made from " + file + " ";
            return made.compare(0, beginning.size(), beginning) == 0 || made.compare(1, beginning.size(), beginning) == 0;
        }

        ShaderProgram* pickProgram(const Shader* pShader)
        {
            if (pShader == nullptr || !pShader->isLoaded())
            {
                return nullptr;
            }
            const Shader::Data& data = *pShader->getData();
            CORE_ASSERT(data.pOneEye != nullptr);
            return areBothEyesDrawn() ? data.pBothEyes.get() : data.pOneEye.get();
        }

        // Stands in for raylib's plain shader, which only draws one
        const Shader& getPlainForBothEyes()
        {
            CORE_ASSERT(bothEyes::isPossible());
            static const Shader plain(bothEyes::getPlainVertex(), bothEyes::getPlainFragment());
            CORE_ASSERT(plain.isLoaded());
            return plain;
        }
    }

    ShaderProgram::ShaderProgram(::Shader loaded) : shader(loaded)
    {
        CORE_ASSERT(loaded.id != 0);
        CORE_ASSERT(loaded.locs != nullptr);
        // Shapes are moved into place before they reach the shader, so raylib mustn't have it move them again
        shader.locs[SHADER_LOC_MAP_ROUGHNESS] = GetShaderLocation(shader, "texture3");
        shader.locs[SHADER_LOC_MAP_OCCLUSION] = GetShaderLocation(shader, "texture4");
        shader.locs[SHADER_LOC_MAP_EMISSION] = GetShaderLocation(shader, "texture5");
        std::copy_n(shader.locs, batchLocations.size(), batchLocations.begin());
        batchLocations[SHADER_LOC_MATRIX_MODEL] = -1;
        batchLocations[SHADER_LOC_MATRIX_NORMAL] = -1;
    }

    ShaderProgram::~ShaderProgram()
    {
        if (IsWindowReady())
        {
            UnloadShader(shader);
        }
        else
        {
            MemFree(shader.locs);
        }
    }

    int ShaderProgram::findUniform(const char* pName)
    {
        CORE_ASSERT(pName != nullptr);
        CORE_ASSERT(shader.id != 0);
        const auto found = uniforms.find(pName);
        if (found != uniforms.end())
        {
            return found->second;
        }
        const int location = GetShaderLocation(shader, pName);
        uniforms.emplace(pName, location);
        return location;
    }

    Shader::Shader() = default;
    Shader::~Shader() = default;
    Shader::Shader(Shader&& other) noexcept = default;
    Shader& Shader::operator=(Shader&& other) noexcept = default;

    Shader::Shader(const char* pVertex, const char* pFragment)
    {
        if (!CORE_ASSERT(pVertex != nullptr && pFragment != nullptr) || !CORE_ASSERT(IsWindowReady()))
        {
            return;
        }
        std::unique_ptr<Data> pData = std::make_unique<Data>();
        if (!makePrograms(*pData, pVertex, pFragment))
        {
            return;
        }
        mpData = std::move(pData);
        if (live::isOn())
        {
            mpData->vertex = pVertex;
            mpData->fragment = pFragment;
            getLiveShaders().push_back(mpData.get());
        }
    }

    Shader::Data::~Data()
    {
        if (!vertex.empty())
        {
            CORE_ASSERT(!fragment.empty());
            const std::size_t erased = std::erase(getLiveShaders(), this);
            CORE_ASSERT(erased == 1);
        }
    }

    void live::replaceShaders(const std::string& file, const std::string& made)
    {
        CORE_ASSERT(!made.empty());
        int count = 0;
        for (Shader::Data* pData : getLiveShaders())
        {
            const bool isVertex = isMadeFrom(pData->vertex, file);
            if (!isVertex && !isMadeFrom(pData->fragment, file))
            {
                continue;
            }
            const std::string vertex = isVertex ? made : pData->vertex;
            const std::string fragment = isVertex ? pData->fragment : made;
            if (!makePrograms(*pData, vertex, fragment))
            {
                TraceLog(LOG_WARNING, "LIVE: %s doesn't work, so the old one stays", file.c_str());
                continue;
            }
            pData->vertex = vertex;
            pData->fragment = fragment;
            tellAgain(*pData);
            count++;
        }
        CORE_ASSERT(count >= 0);
        TraceLog(LOG_INFO, "LIVE: %s is now in use in %d shaders", file.c_str(), count);
    }

    void Shader::send(const char* pName, const void* pValues, int kind, std::size_t count)
    {
        CORE_ASSERT(pValues != nullptr || count == 0);
        if (!CORE_ASSERT(isLoaded()) || count == 0)
        {
            return;
        }
        if (!mpData->vertex.empty())
        {
            keep(*mpData, pName, pValues, kind, count);
        }
        for (ShaderProgram* pProgram : { mpData->pOneEye.get(), mpData->pBothEyes.get() })
        {
            if (pProgram != nullptr)
            {
                SetShaderValueV(pProgram->shader, pProgram->findUniform(pName), pValues, kind, (int)count);
            }
        }
    }

    void Shader::set(const char* pName, int value)
    {
        send(pName, &value, SHADER_UNIFORM_INT, 1);
    }

    void Shader::set(const char* pName, float value)
    {
        send(pName, &value, SHADER_UNIFORM_FLOAT, 1);
    }

    void Shader::set(const char* pName, Vector2 value)
    {
        send(pName, &value, SHADER_UNIFORM_VEC2, 1);
    }

    void Shader::set(const char* pName, Vector3 value)
    {
        send(pName, &value, SHADER_UNIFORM_VEC3, 1);
    }

    void Shader::set(const char* pName, Vector4 value)
    {
        send(pName, &value, SHADER_UNIFORM_VEC4, 1);
    }

    void Shader::set(const char* pName, std::span<const float> values)
    {
        send(pName, values.data(), SHADER_UNIFORM_FLOAT, values.size());
    }

    void Shader::set(const char* pName, std::span<const Vector3> values)
    {
        send(pName, values.data(), SHADER_UNIFORM_VEC3, values.size());
    }

    void Shader::set(const char* pName, std::span<const Vector4> values)
    {
        send(pName, values.data(), SHADER_UNIFORM_VEC4, values.size());
    }

    void Shader::set(const char* pName, const Matrix& value)
    {
        if (!CORE_ASSERT(isLoaded()))
        {
            return;
        }
        if (!mpData->vertex.empty())
        {
            keep(*mpData, pName, &value, MATRIX, 1);
        }
        for (ShaderProgram* pProgram : { mpData->pOneEye.get(), mpData->pBothEyes.get() })
        {
            if (pProgram != nullptr)
            {
                SetShaderValueMatrix(pProgram->shader, pProgram->findUniform(pName), value);
            }
        }
    }

    void Shader::set(const char* pName, const TextureHandle& texture)
    {
        if (!CORE_ASSERT(isLoaded()) || !CORE_ASSERT(texture.id != 0))
        {
            return;
        }
        for (ShaderProgram* pProgram : { mpData->pOneEye.get(), mpData->pBothEyes.get() })
        {
            if (pProgram != nullptr)
            {
                SetShaderValueTexture(pProgram->shader, pProgram->findUniform(pName), texture);
            }
        }
    }

    void useForHoles(const Shader& shader, const Shader& holed)
    {
        if (CORE_ASSERT(shader.isLoaded() && holed.isLoaded()))
        {
            shader.getData()->pForHoles = &holed;
        }
    }

    void useForRaised(const Shader& shader, const Shader& raised)
    {
        if (CORE_ASSERT(shader.isLoaded() && raised.isLoaded()))
        {
            shader.getData()->pForRaised = &raised;
        }
    }

    void useForPainted(const Shader& shader, const Shader& painted)
    {
        if (CORE_ASSERT(shader.isLoaded() && painted.isLoaded()))
        {
            shader.getData()->pForPainted = &painted;
        }
    }

    const Shader* pickShader(const Shader* pShader, const Surface& surface)
    {
        if (surface.pPainted != nullptr && pShader != nullptr && pShader->isLoaded() && pShader->getData()->pForPainted != nullptr)
        {
            return pShader->getData()->pForPainted;
        }
        const bool isRaised = surface.raised.height > 0.0f && surface.bumpMap.id != 0 && surface.raised.steps.id != 0 && pShader != nullptr && pShader->isLoaded();
        if (isRaised && pShader->getData()->pForRaised != nullptr)
        {
            return pShader->getData()->pForRaised;
        }
        const bool hasHoles = surface.cutout > 0.0f && pShader != nullptr && pShader->isLoaded() && pShader->getData()->pForHoles != nullptr;
        return hasHoles ? pShader->getData()->pForHoles : pShader;
    }

    ::Shader toRaylib(const Shader* pShader)
    {
        const ShaderProgram* pProgram = pickProgram(pShader);
        if (pProgram == nullptr && areBothEyesDrawn())
        {
            pProgram = pickProgram(&getPlainForBothEyes());
        }
        if (pProgram != nullptr)
        {
            return pProgram->shader;
        }
        return { rlGetShaderIdDefault(), rlGetShaderLocsDefault() };
    }

    int findUniformInUse(const Shader& shader, const char* pName)
    {
        ShaderProgram* pProgram = pickProgram(&shader);
        return pProgram == nullptr ? -1 : pProgram->findUniform(pName);
    }

    void beginShader(const Shader& shader)
    {
        ShaderProgram* pProgram = pickProgram(&shader);
        if (!CORE_ASSERT(pProgram != nullptr))
        {
            return;
        }
        for (const int kind : { (int)SHADER_LOC_MATRIX_MODEL, (int)SHADER_LOC_MATRIX_NORMAL })
        {
            if (pProgram->shader.locs[kind] >= 0)
            {
                SetShaderValueMatrix(pProgram->shader, pProgram->shader.locs[kind], makeIdentity());
            }
        }
        BeginShaderMode({ pProgram->shader.id, pProgram->batchLocations.data() });
    }

    void endShader()
    {
        EndShaderMode();
        if (areBothEyesDrawn())
        {
            beginShader(getPlainForBothEyes());
        }
    }

    void beginBothEyes()
    {
        CORE_ASSERT(!areBothEyesDrawn());
        rlDrawRenderBatchActive();
        areBothEyesDrawn() = true;
        beginShader(getPlainForBothEyes());
    }

    void endBothEyes()
    {
        CORE_ASSERT(areBothEyesDrawn());
        areBothEyesDrawn() = false;
        endShader();
    }
}
