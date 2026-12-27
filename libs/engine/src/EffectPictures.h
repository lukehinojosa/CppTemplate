#pragma once

#include <string>

#include "engine/Math.h"
#include "engine/Texture.h"

// The pictures particles come with; only for the engine's own files
namespace engine
{
    [[nodiscard]] bool isUsualPicture(const std::string& name);
    // Colours by how solid they are, which is what particles are drawn with
    void multiplyBySolidity(Image& image);
}
