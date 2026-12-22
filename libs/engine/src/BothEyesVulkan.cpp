#include <raylib.h>
#include <raymath.h>

#include <renderer/BothEyes.h>
#include <renderer/Graphics.h>

#include "BothEyes.h"
#include "core/Assert.h"
#include "shaders/shape.frag.h"
#include "shaders/shape.vert.h"

namespace engine::bothEyes
{
    namespace
    {
        bool& getAllowed()
        {
            static bool isAllowed = false;
            return isAllowed;
        }
    }

    void allow()
    {
        CORE_ASSERT(!renderer::isOpen());
        getAllowed() = true;
    }

    bool isPossible()
    {
        return getAllowed() && CORE_ASSERT(IsWindowReady()) && renderer::canDrawBothEyes();
    }

    // Every shader was already converted with a version for this, which only has to be asked for
    std::string makeVertex(const char* pVertex)
    {
        CORE_ASSERT(pVertex != nullptr);
        return std::string(renderer::BOTH_EYES_MARK) + pVertex;
    }

    const char* getPlainVertex()
    {
        return shaders::SHAPE_VERT;
    }

    const char* getPlainFragment()
    {
        return shaders::SHAPE_FRAG;
    }

    unsigned int makeDepth(graphics::Part size)
    {
        CORE_ASSERT(isPossible());
        return renderer::makeEyeDepth(size.width, size.height);
    }

    void freeDepth(unsigned int depth)
    {
        renderer::freeTexture(depth); // Does nothing for 0
    }

    unsigned int wrapPictures(unsigned int texture, unsigned int depth, int samples)
    {
        CORE_ASSERT(texture != 0 && depth != 0);
        return renderer::wrapEyes(texture, depth, samples);
    }

    void placeEyes(const std::array<Matrix, 2>& moves)
    {
        CORE_ASSERT(isPossible());
        std::array<renderer::Matrix, 2> values{};
        for (std::size_t i = 0; i < values.size(); i++)
        {
            values[i] = std::to_array(MatrixToFloatV(moves[i]).v);
        }
        renderer::placeEyes(values);
    }

    // Depth never leaves the graphics chip as it is
    void endEyes() {}

    // Only the OpenGL ES version does it so far
    MotionKinds getMotionKinds()
    {
        return {};
    }

    void keepNearness(bool) {}

    void sayNearness() {}

    bool drawMotion(const Motion&)
    {
        return false;
    }
}
