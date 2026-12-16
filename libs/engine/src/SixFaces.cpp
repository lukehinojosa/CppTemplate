#include "SixFaces.h"

#include <cmath>

#include "core/Assert.h"

namespace engine::six
{
    namespace
    {
        struct Face
        {
            Vector3 ahead;
            Vector3 up;
        };
        constexpr std::array<Face, COUNT> FACES = { { { { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } },
                                                      { { -1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } },
                                                      { { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } },
                                                      { { 0.0f, -1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } },
                                                      { { 0.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 0.0f } },
                                                      { { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f } } } };
    }

    Camera3D makeCamera(Vector3 place, std::size_t face)
    {
        CORE_ASSERT(face < COUNT);
        CORE_ASSERT(std::isfinite(place.x + place.y + place.z));
        const Face& wanted = FACES[face % COUNT];
        return { place, place + wanted.ahead, wanted.up, 2.0f * toDegrees(std::atan(REACH)), Projection::PERSPECTIVE };
    }
}
