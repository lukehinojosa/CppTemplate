#pragma once

#include <string>

#include "engine/Math.h"
#include "engine/Texture.h"

// The pictures particles come with; only for the engine's own files
namespace engine
{
    Image makeParticlePictures();
    [[nodiscard]] bool isUsualPicture(const std::string& name);
    // Where one is, from 0 to 1 across the texture. The seed, from 0 to 1, picks between those with several.
    Rectangle findUsualPicture(const std::string& name, float seed);
    // Colours by how solid they are, which is what particles are drawn with
    void multiplyBySolidity(Image& image);
}
