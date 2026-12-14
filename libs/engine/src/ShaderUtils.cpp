#include "engine/ShaderUtils.h"

#include <string>

#include <raylib.h>

#include "Platform.h"
#include "core/Assert.h"

namespace engine
{
    Shader loadPortableShader(const char* vertexBody, const char* fragmentBody)
    {
        if (!CORE_ASSERT(vertexBody != nullptr) || !CORE_ASSERT(fragmentBody != nullptr))
        {
            return Shader();
        }
        const std::string header = platform::shaderHeader();
        std::string vertex = header + vertexBody;
        std::string fragment = header + fragmentBody;
        return LoadShaderFromMemory(vertex.c_str(), fragment.c_str());
    }
}
