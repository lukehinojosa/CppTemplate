#include "creatures/Frame.h"

#include "core/Assert.h"

namespace creatures
{
    Frame makeFrame(engine::Vector3 position, engine::Vector3 up, engine::Vector3 forward)
    {
        CORE_ASSERT(length(up) > 0.5f);
        const engine::Quaternion upright = engine::fromTo({ 0.0f, 1.0f, 0.0f }, up);
        const engine::Vector3 ahead = flatten(forward, up);
        if (length(ahead) < 1e-5f)
        {
            return { position, upright }; // Straight up or down says nothing of where to face
        }
        const engine::Vector3 now = rotate({ 0.0f, 0.0f, 1.0f }, upright);
        const float angle = std::atan2(dot(cross(now, ahead), up), dot(now, ahead));
        CORE_ASSERT(std::isfinite(angle));
        return { position, normalize(engine::fromAxisAngle(up, angle) * upright) };
    }
}
