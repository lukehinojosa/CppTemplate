#include "engine/Shader.h"

#include <algorithm>
#include <utility>

#include "BothEyes.h"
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
        const std::string header = platform::shaderHeader();
        std::unique_ptr<ShaderProgram> pOneEye = makeProgram(header + pVertex, header + pFragment);
        if (pOneEye == nullptr)
        {
            return;
        }
        mpData = std::make_unique<Data>();
        mpData->pOneEye = std::move(pOneEye);
        if (bothEyes::isPossible())
        {
            mpData->pBothEyes = makeProgram(bothEyes::makeVertex(pVertex), header + pFragment);
        }
    }

    void Shader::send(const char* pName, const void* pValues, int kind, std::size_t count)
    {
        CORE_ASSERT(pValues != nullptr || count == 0);
        if (!CORE_ASSERT(isLoaded()) || count == 0)
        {
            return;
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

    const Shader* pickShader(const Shader* pShader, const Surface& surface)
    {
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
