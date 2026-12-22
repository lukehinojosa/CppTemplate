#include "BothEyes.h"

#include "core/Assert.h"

namespace engine::bothEyes
{
    void allow()
    {
    }

    bool isPossible()
    {
        return false;
    }

    std::string makeVertex(const char* pVertex)
    {
        CORE_ASSERT(!isPossible());
        return CORE_ASSERT(pVertex != nullptr) ? pVertex : "";
    }

    const char* getPlainVertex()
    {
        return "";
    }

    const char* getPlainFragment()
    {
        return "";
    }

    unsigned int makeDepth(graphics::Part)
    {
        return 0;
    }

    void freeDepth(unsigned int depth)
    {
        CORE_ASSERT(depth == 0);
    }

    unsigned int wrapPictures(unsigned int, unsigned int, int)
    {
        return 0;
    }

    void placeEyes(const std::array<Matrix, 2>&)
    {
    }

    void endEyes()
    {
    }

    MotionKinds getMotionKinds()
    {
        return {};
    }

    void keepNearness(bool)
    {
    }

    void sayNearness()
    {
    }

    bool drawMotion(const Motion&)
    {
        return false;
    }
}
