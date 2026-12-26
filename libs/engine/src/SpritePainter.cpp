#include "engine/SpritePainter.h"

#include "shaders/picture.vert.h"
#include "shaders/sprite.frag.h"

#include <core/Assert.h>

#include "engine/DrawSettings.h"
#include "engine/Lighting.h"
#include "engine/Mesh.h"
#include "engine/SpriteSheet.h"

namespace engine
{
    void SpritePainter::draw(const Job& job)
    {
        if (!CORE_ASSERT(job.pSheet != nullptr) || !job.pSheet->getTexture().isLoaded())
        {
            return;
        }
        if (!mShader.isLoaded())
        {
            mShader = Shader(shaders::PICTURE_VERT, shaders::SPRITE_FRAG);
        }
        if (!CORE_ASSERT(mShader.isLoaded()))
        {
            return;
        }
        const TextureHandle picture = job.pSheet->getTexture().getHandle();
        const Rectangle& part = job.pSheet->getFrame(job.frame).part;
        const Color& tint = job.tint;
        mShader.set("tint", Vector4{ (float)tint.r / 255.0f, (float)tint.g / 255.0f, (float)tint.b / 255.0f, (float)tint.a / 255.0f });
        mShader.set("part", Vector4{ part.x, part.y, part.x + part.width, part.y + part.height });
        mShader.set("size", Vector2{ (float)picture.width, (float)picture.height });
        mShader.set("isCrisp", job.pSheet->isCrisp() ? 1 : 0);
        Material material;
        material.pShader = &mShader;
        material.textures[0] = picture;
        setBothSides(true);
        drawMesh(job.pSheet->getMesh(job.frame), job.place, material);
        setBothSides(false);
    }

    void SpritePainter::draw(const Job& job, const Lighting& lighting)
    {
        constexpr float HOLES = 0.5f; // In its shadow, and in its outline
        if (!CORE_ASSERT(job.pSheet != nullptr) || !job.pSheet->getTexture().isLoaded())
        {
            return;
        }
        Material material;
        material.pShader = &lighting.getShader();
        material.color = job.tint;
        material.textures[0] = job.pSheet->getTexture().getHandle();
        material.surface.roughness = 1.0f;
        material.surface.cutout = lighting.isCasting() ? HOLES : 0.01f;
        setBothSides(true);
        drawMesh(job.pSheet->getMesh(job.frame), job.place, material);
        setBothSides(false);
        CORE_ASSERT(job.frame < job.pSheet->getFrameCount());
    }
}
