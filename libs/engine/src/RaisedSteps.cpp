#include "engine/RaisedSteps.h"

#include "shaders/picture.vert.h"
#include "shaders/raised_steps.frag.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <rlgl.h>

#include "Canvas.h"
#include "PictureTarget.h"
#include "core/Assert.h"
#include "engine/DrawSettings.h"
#include "engine/Mesh.h"
#include "engine/Shader.h"

namespace engine
{
    namespace
    {
        constexpr int REPEATS = 4; // Each way in pictures that are picked from

        // One pass over the picture, along one way
        Texture drawPass(Shader& shader, const Texture& from, int size, bool isFirst)
        {
            CORE_ASSERT(from.isLoaded() && size > 0);
            const Canvas canvas(size);
            Texture drawn(canvas.picture);
            if (canvas.buffer == 0)
            {
                return {};
            }
            shader.set("along", isFirst ? Vector2{ 1.0f, 0.0f } : Vector2{ 0.0f, 1.0f });
            shader.set("isFirst", isFirst ? 1 : 0);
            const TextureHandle read = from.getHandle();
            rlDisableColorBlend();
            BeginTextureMode({ canvas.buffer, canvas.picture, {} });
            beginShader(shader);
            fillWithPicture({ read.id, read.width, read.height, read.mipmaps, read.format }, { 0.0f, 0.0f, (float)read.width, (float)read.height }, { (float)size, (float)size });
            endShader();
            EndTextureMode();
            rlEnableColorBlend();
            rlUnloadFramebuffer(canvas.buffer);
            drawn.setRepeating(true);
            CORE_ASSERT(drawn.getWidth() == size);
            return drawn;
        }
    }

    Texture makeRaisedSteps(const Texture& bumps, int size, bool picksRepeats)
    {
        const int around = picksRepeats ? Surface::Raised::COMES_ROUND : 1;
        if (!CORE_ASSERT(bumps.isLoaded()) || !CORE_ASSERT(size >= around))
        {
            return {};
        }
        Shader shader(shaders::PICTURE_VERT, shaders::RAISED_STEPS_FRAG);
        if (!shader.isLoaded())
        {
            return {};
        }
        const float inRepeat = (float)size / (float)around;
        const float readInRepeat = (float)bumps.getWidth() / (float)(picksRepeats ? REPEATS : 1);
        shader.set("across", (float)size);
        shader.set("repeats", (float)around);
        shader.set("level", std::max(std::log2(readInRepeat / inRepeat), 0.0f));
        const Texture along = drawPass(shader, bumps, size, true);
        if (!along.isLoaded())
        {
            return {};
        }
        shader.set("level", 0.0f);
        Texture steps = drawPass(shader, along, size, false);
        if (steps.isLoaded())
        {
            steps.setSmoothing(Smoothing::MIPMAPS);
        }
        return steps;
    }
}
