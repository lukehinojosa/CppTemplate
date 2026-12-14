#include "engine/Shader.h"

#include <algorithm>

#include "Platform.h"
#include "RaylibResources.h"
#include "core/Assert.h"

namespace engine
{
    Shader::Data::Data(::Shader loaded) : shader(loaded)
    {
        CORE_ASSERT(loaded.id != 0);
        CORE_ASSERT(loaded.locs != nullptr);
        // Shapes are moved into place before they reach the shader, so raylib mustn't have it move them again
        std::copy_n(shader.locs, batchLocations.size(), batchLocations.begin());
        batchLocations[SHADER_LOC_MATRIX_MODEL] = -1;
        batchLocations[SHADER_LOC_MATRIX_NORMAL] = -1;
    }

    Shader::Data::~Data()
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

    int Shader::Data::findUniform(const char* pName)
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
        const ::Shader loaded = LoadShaderFromMemory((header + pVertex).c_str(), (header + pFragment).c_str());
        // raylib falls back to its own plain shader when there's a mistake
        if (loaded.id != 0 && loaded.id != rlGetShaderIdDefault())
        {
            mpData = std::make_unique<Data>(loaded);
        }
        else if (loaded.id == 0)
        {
            MemFree(loaded.locs);
        }
    }

    void Shader::send(const char* pName, const void* pValues, int kind, std::size_t count)
    {
        CORE_ASSERT(pValues != nullptr || count == 0);
        if (!CORE_ASSERT(isLoaded()) || count == 0)
        {
            return;
        }
        SetShaderValueV(mpData->shader, mpData->findUniform(pName), pValues, kind, (int)count);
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

    void Shader::set(const char* pName, const Matrix& value)
    {
        if (CORE_ASSERT(isLoaded()))
        {
            SetShaderValueMatrix(mpData->shader, mpData->findUniform(pName), value);
        }
    }

    void Shader::set(const char* pName, const TextureHandle& texture)
    {
        if (CORE_ASSERT(isLoaded()) && CORE_ASSERT(texture.id != 0))
        {
            SetShaderValueTexture(mpData->shader, mpData->findUniform(pName), texture);
        }
    }

    ::Shader toRaylib(const Shader* pShader)
    {
        if (pShader != nullptr && pShader->isLoaded())
        {
            return pShader->getData()->shader;
        }
        return { rlGetShaderIdDefault(), rlGetShaderLocsDefault() };
    }

    void beginShader(const Shader& shader)
    {
        if (!CORE_ASSERT(shader.isLoaded()))
        {
            return;
        }
        Shader::Data& data = *shader.getData();
        for (const int kind : { (int)SHADER_LOC_MATRIX_MODEL, (int)SHADER_LOC_MATRIX_NORMAL })
        {
            if (data.shader.locs[kind] >= 0)
            {
                SetShaderValueMatrix(data.shader, data.shader.locs[kind], makeIdentity());
            }
        }
        BeginShaderMode({ data.shader.id, data.batchLocations.data() });
    }

    void endShader()
    {
        EndShaderMode();
    }
}
