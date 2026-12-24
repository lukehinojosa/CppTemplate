#include "engine/GroundGrid.h"

#include "shaders/ground_grid.frag.h"
#include "shaders/picture.vert.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <rlgl.h>

#include <core/Assert.h>

#include "engine/DrawSettings.h"

namespace engine
{
    namespace
    {
        constexpr float REACH = 90.0f; // How many times as far as the eye is high
        constexpr float NEARER = 0.002f; // So that it's seen on ground at the same height, as a share of how far off it is

        // Where the middle of the view meets the ground, or right below when it doesn't nearby
        Vector3 findMiddle(const View& view, float up)
        {
            const Vector3 forward = { -view.view.m2, -view.view.m6, -view.view.m10 };
            const float away = std::abs(forward.y) > 0.05f ? -up / forward.y : 0.0f;
            const Vector3 middle = view.position + forward * std::clamp(away, 0.0f, std::abs(up) * 20.0f);
            CORE_ASSERT(std::isfinite(middle.x) && std::isfinite(middle.z));
            return middle;
        }
    }

    void GroundGrid::draw(const View& view)
    {
        CORE_ASSERT(spacing > 0.0f);
        if (!mShader.isLoaded())
        {
            mShader = Shader(shaders::PICTURE_VERT, shaders::GROUND_GRID_FRAG);
        }
        if (!CORE_ASSERT(mShader.isLoaded()))
        {
            return;
        }
        const bool isFlat = engine::isFlat(view);
        const float up = view.position.y - height;
        const float seen = isFlat ? 2.0f / std::max(view.projection.m5, 1e-6f) : std::max(std::abs(up), 0.5f);
        const float reach = seen * (isFlat ? 8.0f : REACH);
        const Vector3 middle = isFlat ? findMiddle(view, up) : view.position;
        const Vector3 toEye = normalize(Vector3{ view.view.m2, view.view.m6, view.view.m10 });
        const float level = std::max(0.0f, std::log10(seen / (spacing * 6.0f)));
        mShader.set("step", spacing * std::pow(10.0f, std::floor(level)));
        mShader.set("toNext", level - std::floor(level));
        mShader.set("middle", Vector2{ middle.x, middle.z });
        mShader.set("reach", reach);
        mShader.set("color", Vector4{ (float)color.r / 255.0f, (float)color.g / 255.0f, (float)color.b / 255.0f, std::clamp(strength, 0.0f, 1.0f) });
        rlDrawRenderBatchActive();
        setBothSides(true);
        setDepthWrite(false);
        beginShader(mShader);
        rlBegin(RL_QUADS);
        for (const Vector2 side : { Vector2{ -1.0f, -1.0f }, Vector2{ -1.0f, 1.0f }, Vector2{ 1.0f, 1.0f }, Vector2{ 1.0f, -1.0f } })
        {
            const Vector3 place = { middle.x + side.x * reach, height, middle.z + side.y * reach };
            const Vector3 drawn = isFlat ? place + toEye * (seen * NEARER) : lerp(place, view.position, NEARER);
            rlTexCoord2f(place.x, place.z);
            rlVertex3f(drawn.x, drawn.y, drawn.z);
        }
        rlEnd();
        endShader();
        setDepthWrite(true);
        setBothSides(false);
    }
}
