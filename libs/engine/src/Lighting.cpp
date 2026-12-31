#include "engine/Lighting.h"
#include "engine/Graphics.h"

#include "shaders/grass.frag.h"
#include "shaders/grass.vert.h"
#include "shaders/grass_capsules.frag.h"
#include "shaders/grass_choices.frag.h"
#include "shaders/grass_mist.frag.h"
#include "shaders/grass_mist_capsules.frag.h"
#include "shaders/lamp_marks.frag.h"
#include "shaders/lit.frag.h"
#include "shaders/lit_plain.frag.h"
#include "shaders/lit_plain_capsules.frag.h"
#include "shaders/lit_plain_capsules_holes.frag.h"
#include "shaders/lit_plain_holes.frag.h"
#include "shaders/lit_plain_mist.frag.h"
#include "shaders/lit_plain_mist_capsules.frag.h"
#include "shaders/lit_plain_mist_capsules_holes.frag.h"
#include "shaders/lit_plain_mist_holes.frag.h"
#include "shaders/lit_plain_mist_rooms.frag.h"
#include "shaders/lit_plain_mist_rooms_capsules.frag.h"
#include "shaders/lit_plain_mist_rooms_capsules_holes.frag.h"
#include "shaders/lit_plain_mist_rooms_holes.frag.h"
#include "shaders/lit_plain_rooms.frag.h"
#include "shaders/lit_plain_rooms_capsules.frag.h"
#include "shaders/lit_plain_rooms_capsules_holes.frag.h"
#include "shaders/lit_plain_rooms_holes.frag.h"
#include "shaders/lit.vert.h"
#include "shaders/lit_raised.frag.h"
#include "shaders/lit_painted.frag.h"
#include "shaders/lit_shown.frag.h"
#include "shaders/lit_shown_raised.frag.h"
#include "shaders/lit_shown_painted.frag.h"
#include "shaders/lit_shown_solid.frag.h"
#include "shaders/lit_solid.frag.h"
#include "shaders/page_marks.frag.h"
#include "shaders/page_marks_holes.frag.h"
#include "shaders/picture.vert.h"
#include "shaders/raised.vert.h"
#include "shaders/lit_plain_raised.frag.h"
#include "shaders/lit_plain_painted.frag.h"
#include "shaders/lit_plain_capsules_raised.frag.h"
#include "shaders/lit_plain_capsules_painted.frag.h"
#include "shaders/lit_plain_mist_raised.frag.h"
#include "shaders/lit_plain_mist_painted.frag.h"
#include "shaders/lit_plain_mist_capsules_raised.frag.h"
#include "shaders/lit_plain_mist_capsules_painted.frag.h"
#include "shaders/lit_plain_mist_rooms_raised.frag.h"
#include "shaders/lit_plain_mist_rooms_painted.frag.h"
#include "shaders/lit_plain_mist_rooms_capsules_raised.frag.h"
#include "shaders/lit_plain_mist_rooms_capsules_painted.frag.h"
#include "shaders/lit_plain_rooms_raised.frag.h"
#include "shaders/lit_plain_rooms_painted.frag.h"
#include "shaders/lit_plain_rooms_capsules_raised.frag.h"
#include "shaders/lit_plain_rooms_capsules_painted.frag.h"
#include "shaders/lit_animated.vert.h"
#include "shaders/lit_instanced.vert.h"
#include "shaders/shadow.frag.h"
#include "shaders/shadow.vert.h"
#include "shaders/shadow_animated.vert.h"
#include "shaders/shadow_holes.frag.h"
#include "shaders/shadow_holes.vert.h"
#include "shaders/shadow_instanced.vert.h"
#include "shaders/solid.frag.h"
#include "shaders/solid_holes.frag.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <numeric>
#include <span>
#include <type_traits>

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include "Changes.h"
#include "LightPatches.h"
#include "PatchScreen.h"
#include "RayGuides.h"
#include "RayScene.h"
#include "RaylibResources.h"
#include "core/Assert.h"
#include "engine/ComputeShader.h"
#include "engine/View.h"
#include "engine/Wind.h"

namespace engine
{
    namespace
    {
        // Above raylib's own texture slots, so materials never overwrite it
        constexpr int SHADOW_MAP_SLOT = 10;

        constexpr double SHADOW_NEAR = 0.01;
        constexpr int PLAIN_CASCADES = 2; // All that plain light can read
        constexpr int SHADOWS_ACROSS = 2; // The cascades are two by two in the map

        // The rest of the lit shader's pictures that aren't a material's
        constexpr int LIGHT_SHADOW_MAP_SLOT = 11;
        constexpr int BAKED_MAP_SLOT = 12;
        constexpr int NOOK_MAP_SLOT = 13;
        constexpr int REFLECTION_MAP_SLOT = 14;
        constexpr int RAY_MAP_SLOT = 6; // And the next three, which materials leave free

        constexpr int CLOUD_SHADE_SLOT = 15;
        constexpr int PAGE_TABLE_SLOT = 17; // After the mist's
        constexpr int WATER_LIGHT_SLOT = 18;
        constexpr int WATER_PATTERN_SLOT = 19;

        constexpr int NO_SOURCE = -2;
        constexpr int SUN_SOURCE = -1;

        // The shader is told the kind, the shadow and whether it's baked in one number
        constexpr int KINDS = 4;
        constexpr int BAKED = 64;
        constexpr int CASTS = 128;
        static_assert(KINDS * (std::max((int)LightShadows::MOST, ShadowLamp::MOST) + 1) <= BAKED);
        constexpr float SMALLEST = 0.001f;

        // Lights laid out the way the shader wants them
        struct LightValues
        {
            std::array<Vector4, Lighting::MOST_LIGHTS> places{};
            std::array<Vector4, Lighting::MOST_LIGHTS> colors{};
            std::array<Vector4, Lighting::MOST_LIGHTS> aims{};
            std::array<Vector4, Lighting::MOST_LIGHTS> sides{};
        };

        struct Candidate
        {
            std::size_t light = 0;
            float importance = 0.0f;
        };
        using Candidates = core::FixedVector<Candidate, Lighting::MOST_LIGHTS>;

        std::array<Vector4, 6> toValues(const LightCube& cube, float strength)
        {
            CORE_ASSERT(strength >= 0.0f);
            std::array<Vector4, 6> values{};
            std::transform(cube.begin(), cube.end(), values.begin(),
                           [strength](Vector3 light) { return Vector4{ light.x * strength, light.y * strength, light.z * strength, 0.0f }; });
            CORE_ASSERT(values[0].x >= 0.0f);
            return values;
        }

        LightCube makeCube(const Surroundings& from)
        {
            CORE_ASSERT(from.above.y >= 0.0f && from.below.y >= 0.0f);
            if (from.sides)
            {
                return *from.sides;
            }
            const Vector3 side = lerp(from.below, from.level, 0.6f);
            return { side, side, lerp(from.level, from.above, 0.6f), from.below, side, side };
        }

        Vector4 join(Vector3 values, float last)
        {
            return { values.x, values.y, values.z, last };
        }

        // Keeps those that light up the most around the eye, in the order they're given
        Candidates pickLights(std::span<const Light> lights, Vector3 eye, int most)
        {
            CORE_ASSERT(most >= 0 && most <= Lighting::MOST_LIGHTS);
            Candidates picked;
            for (std::size_t i = 0; i < lights.size(); i++)
            {
                const Light& light = lights[i];
                CORE_ASSERT(light.intensity >= 0.0f && light.range >= 0.0f);
                if (light.intensity <= 0.0f || most == 0)
                {
                    continue;
                }
                const float away = std::max(distance(light.position, eye) - light.range, 1.0f);
                const Candidate next = { i, light.intensity / (away * away) };
                if ((int)picked.size() < most)
                {
                    (void)picked.push(next); // Just checked for room
                    continue;
                }
                const auto least = std::min_element(picked.begin(), picked.end(),
                                                    [](const Candidate& a, const Candidate& b) { return a.importance < b.importance; });
                if (least->importance < next.importance)
                {
                    *least = next;
                }
            }
            return picked;
        }

        void addLight(LightValues& values, std::size_t place, const Light& light, int shadow, int marks)
        {
            CORE_ASSERT(place < values.places.size());
            CORE_ASSERT(light.kind == LightKind::POINT || length(light.kind == LightKind::TUBE ? light.across : light.direction) > 0.0f);
            const Vector3 ahead = length(light.direction) > 0.0f ? normalize(light.direction) : Vector3{ 0.0f, -1.0f, 0.0f };
            values.places[place] = join(light.position, std::max(light.range, 0.1f));
            values.colors[place] = join(toLight(light.color, light.intensity), (float)((int)light.kind + KINDS * (shadow + 1) + marks));
            values.aims[place] = join(ahead, light.size);
            if (light.kind == LightKind::SPOT)
            {
                CORE_ASSERT(light.outerAngle > 0.0f && light.outerAngle <= 80.0f);
                const float outer = std::cos(toRadians(light.outerAngle));
                const float inner = std::cos(toRadians(std::min(light.innerAngle, light.outerAngle - 0.1f)));
                values.sides[place] = { outer, 1.0f / std::max(inner - outer, SMALLEST), 0.0f, 0.0f };
                return;
            }
            Vector3 across = light.across;
            if (light.kind == LightKind::PANEL)
            {
                // Square to where it faces, whatever it was given
                across = across - ahead * dot(across, ahead);
                across = length(across) > SMALLEST ? across : cross(ahead, Vector3{ 0.31f, 0.52f, 0.79f });
            }
            values.sides[place] = join(normalize(across) * std::max(light.area.x * 0.5f, SMALLEST), std::max(light.area.y * 0.5f, SMALLEST));
        }
    }

    namespace
    {
        void setAround(const Shader& shader, const std::array<Vector4, 6>& cube)
        {
            Surface holed;
            holed.cutout = 1.0f;
            Surface raised;
            raised.raised.height = 1.0f;
            raised.bumpMap.id = 1;
            raised.raised.steps.id = 1;
            const PaintedSurfaces surfaces;
            Surface painted;
            painted.pPainted = &surfaces;
            for (const Shader* pShader : { &shader, pickShader(&shader, holed), pickShader(&shader, raised), pickShader(&shader, painted) })
            {
                const int uniform = findUniformInUse(*pShader, "ambientCube");
                if (uniform >= 0)
                {
                    SetShaderValueV(toRaylib(pShader), uniform, cube.data(), SHADER_UNIFORM_VEC4, (int)cube.size());
                }
            }
        }
    }

    Lighting::Lighting() = default;
    Lighting::~Lighting() = default;

    bool Lighting::init(int shadowMapSize)
    {
        if (!CORE_ASSERT(!mLitShaders.areLoaded()) || !CORE_ASSERT(shadowMapSize >= 0))
        {
            return false;
        }

        mLitShaders = { Shader(shaders::LIT_VERT, shaders::LIT_FRAG), Shader(shaders::LIT_INSTANCED_VERT, shaders::LIT_FRAG),
                        Shader(shaders::LIT_ANIMATED_VERT, shaders::LIT_FRAG), {}, {}, {}, {}, {}, {} };
        mCasterShaders = { Shader(shaders::SHADOW_VERT, shaders::SHADOW_FRAG), Shader(shaders::SHADOW_INSTANCED_VERT, shaders::SHADOW_FRAG),
                           Shader(shaders::SHADOW_ANIMATED_VERT, shaders::SHADOW_FRAG), {}, {}, {}, {}, {}, {} };
        mHoledCaster = Shader(shaders::SHADOW_HOLES_VERT, shaders::SHADOW_HOLES_FRAG);
        if (!mLitShaders.areLoaded() || !mCasterShaders.areLoaded() || !mHoledCaster.isLoaded())
        {
            return false;
        }
        useForHoles(mCasterShaders.plain, mHoledCaster);
        mLightViewProj = makeIdentity();
        setSlots(mLitShaders);
        if (shadowMapSize > 0)
        {
            createShadowMap(shadowMapSize, 1);
        }
        return true;
    }

    void Lighting::setSlots(Shader& shader)
    {
        // Even with shadows off, as they can't share a slot with ordinary textures
        shader.set("shadowMap", SHADOW_MAP_SLOT);
        shader.set("lightShadowMap", LIGHT_SHADOW_MAP_SLOT);
        shader.set("bakedMap", BAKED_MAP_SLOT);
        shader.set("nookMap", NOOK_MAP_SLOT);
        shader.set("reflectionMap", REFLECTION_MAP_SLOT);
        shader.set("rayShadowMap", RAY_MAP_SLOT);
        shader.set("moreRayShadowMap", RAY_MAP_SLOT + 1);
        shader.set("bounceMap", RAY_MAP_SLOT + 2);
        shader.set("raySolidMap", RAY_MAP_SLOT + 3);
        shader.set("cloudShadeMap", CLOUD_SHADE_SLOT);
        shader.set("pageTable", PAGE_TABLE_SLOT);
        shader.set("waterLightMap", WATER_LIGHT_SLOT);
        shader.set("waterPatternMap", WATER_PATTERN_SLOT);
        CORE_ASSERT(shader.isLoaded());
    }

    void Lighting::setSlots(Shaders& shaders)
    {
        CORE_ASSERT(shaders.areLoaded());
        for (Shader* pShader : { &shaders.plain, &shaders.instanced, &shaders.animated, &shaders.grass, &shaders.cutGrass, &shaders.raised, &shaders.choiceGrass, &shaders.rayedGrass, &shaders.painted })
        {
            pShader->isLoaded() ? setSlots(*pShader) : void(); // Only grass and what's raised or painted can be missing
        }
    }

    bool Lighting::loadPlain(PlainShaders& made, const char* pSolid, const char* pHoled)
    {
        CORE_ASSERT(pSolid != nullptr && pHoled != nullptr);
        if (made.solid.areLoaded() && made.holed.areLoaded())
        {
            return true;
        }
        made.solid = { Shader(shaders::LIT_VERT, pSolid), Shader(shaders::LIT_INSTANCED_VERT, pSolid), Shader(shaders::LIT_ANIMATED_VERT, pSolid), {}, {}, {}, {}, {}, {} };
        made.holed = { Shader(shaders::LIT_VERT, pHoled), Shader(shaders::LIT_INSTANCED_VERT, pHoled), Shader(shaders::LIT_ANIMATED_VERT, pHoled), {}, {}, {}, {}, {}, {} };
        if (!CORE_ASSERT(made.solid.areLoaded() && made.holed.areLoaded()))
        {
            return false;
        }
        setSlots(made.solid);
        setSlots(made.holed);
        useForHoles(made.solid.plain, made.holed.plain);
        useForHoles(made.solid.instanced, made.holed.instanced);
        useForHoles(made.solid.animated, made.holed.animated);
        return true;
    }

    void Lighting::setPlain(bool isPlain)
    {
        CORE_ASSERT(mLitShaders.areLoaded());
        CORE_ASSERT(!mIsCasting);
        if (isPlain && !loadPlain(mPlainShaders[0], shaders::LIT_PLAIN_FRAG, shaders::LIT_PLAIN_HOLES_FRAG))
        {
            return;
        }
        mIsPlain = isPlain;
        mHasRays = mHasRays && !isPlain;
    }

    void Lighting::createShadowMap(int size, int count)
    {
        CORE_ASSERT(size > 0 && count > 0);
        CORE_ASSERT(mShadowMap.id == 0);
        // Depth-only framebuffer: the light's view needs depth and nothing else
        mShadowMapSize = size;
        mShadowSpaces = count;
        const int width = size * std::min(count, SHADOWS_ACROSS);
        const int height = size * ((count + SHADOWS_ACROSS - 1) / SHADOWS_ACROSS);
        mShadowMap.id = rlLoadFramebuffer();
        mShadowMap.texture.width = width;
        mShadowMap.texture.height = height;
        mShadowMap.depth.id = rlLoadTextureDepth(width, height, false);
        mShadowMap.depth.width = width;
        mShadowMap.depth.height = height;
        mShadowMap.depth.mipmaps = 1;
        rlFramebufferAttach(mShadowMap.id, mShadowMap.depth.id, RL_ATTACHMENT_DEPTH, RL_ATTACHMENT_TEXTURE2D, 0);
        graphics::compareDepthWhenRead(mShadowMap.depth.id);
        mHasShadowMap = rlFramebufferComplete(mShadowMap.id);
        if (!mHasShadowMap)
        {
            TraceLog(LOG_WARNING, "LIGHTING: shadow framebuffer incomplete, shadows disabled");
        }
    }

    void Lighting::setShadowMapSize(int size)
    {
        if (!CORE_ASSERT(mLitShaders.areLoaded() && !mIsCasting) || !CORE_ASSERT(size >= 0) || size == mShadowMapSize)
        {
            return;
        }
        unloadShadowMap();
        mShadowMapSize = size;
        if (size > 0 && !mHasPages)
        {
            createShadowMap(size, 1);
        }
    }

    void Lighting::setLightShadowMapSize(int size)
    {
        if (CORE_ASSERT(!mIsCasting) && CORE_ASSERT(size >= 0))
        {
            mLightShadowSize = size;
        }
    }

    void Lighting::unloadShadowMap()
    {
        CORE_ASSERT(!mHasShadowMap || mShadowMap.id != 0);
        if (mShadowMap.id != 0)
        {
            rlUnloadFramebuffer(mShadowMap.id);
            rlUnloadTexture(mShadowMap.depth.id);
        }
        mShadowMap = RenderTexture2D{};
        mShadowSpaces = 0;
        mHasShadowMap = false;
    }

    void Lighting::unload()
    {
        unloadShadowMap();
        mShadowMapSize = 0;
        mVirtual.unload();
        mHasPages = false;
        mShownShaders = {};
        mMarkShaders = {};
        mHoledMark = {};
        mLampMark = {};
        mLightShadows.unload();
        mLightShadowSize = 0;
        mist.unload();
        mNooks.unload();
        mReflections.unload();
        mRays.unload();
        if (mpPatches != nullptr)
        {
            mpPatches->unload();
        }
        mpPatchScreen.reset();
        mpPatches.reset();
        mpChanges.reset();
        mPaths.unload();
        mHasRays = false;
        mLitShaders = {};
        mPlainShaders = {};
        mPlainInUse = 0;
        mIsPlain = false;
        mCasterShaders = {};
        mSolidShaders = {};
        mHoledCaster = {};
        mHoledSolid = {};
    }

    bool Lighting::loadMarks()
    {
        if (!mMarkShaders.areLoaded())
        {
            mMarkShaders = { Shader(shaders::SHADOW_VERT, shaders::PAGE_MARKS_FRAG), Shader(shaders::SHADOW_INSTANCED_VERT, shaders::PAGE_MARKS_FRAG),
                             Shader(shaders::SHADOW_ANIMATED_VERT, shaders::PAGE_MARKS_FRAG), {}, {}, {}, {}, {}, {} };
            mHoledMark = Shader(shaders::SHADOW_HOLES_VERT, shaders::PAGE_MARKS_HOLES_FRAG);
            mLampMark = Shader(shaders::PICTURE_VERT, shaders::LAMP_MARKS_FRAG);
            if (!mMarkShaders.areLoaded() || !mHoledMark.isLoaded() || !mLampMark.isLoaded())
            {
                return false;
            }
            useForHoles(mMarkShaders.plain, mHoledMark);
        }
        CORE_ASSERT(mMarkShaders.areLoaded());
        CORE_ASSERT(mHoledMark.isLoaded());
        return true;
    }

    bool Lighting::hasSunShadows() const
    {
        CORE_ASSERT(mShadowMapSize >= 0);
        CORE_ASSERT(sun.intensity >= 0.0f);
        return mShadowMapSize > 0 && length(sun.direction) > 0.0f && sun.intensity > 0.0f;
    }

    bool Lighting::beginPages()
    {
        CORE_ASSERT(!mIsCasting);
        CORE_ASSERT(shadowPages >= 0);
        mVirtual.setRoom(mIsPlain ? 0 : shadowPages);
        const bool hasLamps = mLightShadowSize > 0 && std::any_of(lights.begin(), lights.end(), [](const Light& light) { return light.castsShadows; });
        const bool isWanted = hasShadowMaps() && (hasSunShadows() || hasLamps);
        if (!isWanted || !mVirtual.begin())
        {
            if (mHasPages && mShadowMapSize > 0)
            {
                createShadowMap(mShadowMapSize, 1);
            }
            mHasPages = false;
            return false;
        }
        if (!mHasPages)
        {
            unloadShadowMap();
            mLightShadows.setSize(0);
        }
        mHasPages = true;
        Matrix everything{};
        everything.m15 = 1.0f;
        mCasterFrustum = Frustum(everything);
        mIsCasting = true;
        return true;
    }

    void Lighting::markPages(const View& view)
    {
        CORE_ASSERT(mIsCasting);
        CORE_ASSERT(mMarkShaders.areLoaded());
        uploadWind(mMarkShaders.instanced);
        mIsMarking = true;
        mVirtual.mark(*this, view, { &mMarkShaders.plain, &mMarkShaders.instanced, &mMarkShaders.animated, &mHoledMark }, mLampMark);
        mIsMarking = false;
    }

    void Lighting::endPages(const View& view, Vector3 focus)
    {
        CORE_ASSERT(mIsCasting && !mIsSun);
        CORE_ASSERT(mHasPages);
        mVirtual.end();
        for (const int slot : { SHADOW_MAP_SLOT, PAGE_TABLE_SLOT })
        {
            rlActiveTextureSlot(slot); // They can't be read while they're drawn into
            rlDisableTexture();
        }
        rlActiveTextureSlot(0);
        mVirtual.setPixels(mPixelsPerMetre);
        VirtualShadows::Scene scene;
        scene.hasSun = hasSunShadows();
        scene.focus = focus;
        scene.toSun = scene.hasSun ? normalize(sun.direction) : scene.toSun;
        scene.reach = std::max(shadowExtent + distance(view.position, focus), shadowReach); // At least all that one map would cover
        scene.lights = mLightShadowSize > 0 ? std::span<const Light>(lights) : scene.lights;
        mVirtual.look(scene, view);
        const bool canMark = loadMarks();
        if (canMark && mVirtual.hasJumped(view))
        {
            markPages(view);
            mVirtual.wait();
        }
        uploadWind(mCasterShaders.instanced);
        mVirtual.choose();
        mIsSun = true;
        mVirtual.draw(*this, VirtualShadows::Of::SUN);
        mIsSun = false;
        mVirtual.draw(*this, VirtualShadows::Of::LAMPS);
        const View next = mVirtual.foresee(view);
        mVirtual.finish(view);
        if (canMark)
        {
            markPages(next);
        }
        mIsCasting = false;
    }

    bool Lighting::beginShadowPass(Vector3 focus)
    {
        if (!CORE_ASSERT(mShadowMap.id != 0 || !mHasShadowMap))
        {
            return false;
        }
        if (!CORE_ASSERT(shadowExtent > 0.0f) || !CORE_ASSERT(length(sun.direction) > 0.0f))
        {
            return false;
        }
        if (!mHasShadowMap || !hasShadowMaps())
        {
            return false;
        }
        const int most = mIsPlain ? std::min(shadowCascades, PLAIN_CASCADES) : shadowCascades;
        mCascades.aim(normalize(sun.direction), focus, shadowExtent, shadowReach, most, mShadowMapSize);
        if (mCascades.getCount() != mShadowSpaces)
        {
            const int size = mShadowMapSize;
            unloadShadowMap();
            createShadowMap(size, mCascades.getCount());
            if (!mHasShadowMap)
            {
                return false;
            }
        }

        // Unbind the shadow map first: sampling a texture while rendering into it is a feedback loop (an error on WebGL)
        rlActiveTextureSlot(SHADOW_MAP_SLOT);
        rlDisableTexture();
        rlActiveTextureSlot(0);

        BeginTextureMode(mShadowMap);
        ClearBackground(WHITE);
        uploadWind(mCasterShaders.instanced);
        mIsCasting = true;
        mIsSun = true;
        return true;
    }

    void Lighting::beginCascade(int which)
    {
        CORE_ASSERT(mIsCasting && mIsSun);
        const Cascades::Area& area = mCascades.getArea(which);
        CORE_ASSERT(area.extent > 0.0f);
        BeginMode3D(area.camera);
        rlViewport(which % SHADOWS_ACROSS * mShadowMapSize, which / SHADOWS_ACROSS * mShadowMapSize, mShadowMapSize, mShadowMapSize);
        // The map isn't always square, which would stretch it
        rlSetMatrixProjection(MatrixOrtho(-area.extent, area.extent, -area.extent, area.extent, SHADOW_NEAR, mCascades.getDepth()));
        const Matrix toPicture = rlGetMatrixModelview() * rlGetMatrixProjection();
        mLightViewProj = which == 0 ? toPicture : mLightViewProj;
        mCasterFrustum = Frustum(toPicture);
    }

    void Lighting::endCascade()
    {
        CORE_ASSERT(mIsCasting && mIsSun);
        EndMode3D();
    }

    void Lighting::endShadowPass()
    {
        if (!CORE_ASSERT(mHasShadowMap))
        {
            return;
        }
        rlViewport(0, 0, mShadowMap.texture.width, mShadowMap.texture.height);
        EndTextureMode();
        mIsCasting = false;
        mIsSun = false;
    }

    void Lighting::beginLightShadow(std::size_t picture)
    {
        CORE_ASSERT(!mIsCasting);
        // As with the sun's, it can't be read while it's drawn into
        rlActiveTextureSlot(LIGHT_SHADOW_MAP_SLOT);
        rlDisableTexture();
        rlActiveTextureSlot(0);
        uploadWind(mCasterShaders.instanced);
        mLightShadows.beginPicture(picture);
        mCasterFrustum = Frustum(rlGetMatrixModelview() * rlGetMatrixProjection());
        mIsCasting = true;
        CORE_ASSERT(!mIsSun);
    }

    void Lighting::endLightShadow()
    {
        CORE_ASSERT(mIsCasting);
        mLightShadows.endPicture();
        mIsCasting = false;
    }

    Fog Lighting::getThinnestFog() const
    {
        constexpr float LEAST = 0.05f;
        Fog thinnest = fog;
        CORE_ASSERT(mist.patches >= 0.0f && mist.patches <= 1.0f);
        CORE_ASSERT(fog.visibility >= 0.0f);
        if (mist.isWanted(fog))
        {
            thinnest.visibility /= std::max(1.0f - mist.patches, LEAST);
        }
        return thinnest;
    }

    void Lighting::renderMist(const View& view)
    {
        const CostPart part("Mist");
        CORE_ASSERT(!mIsCasting);
        mist.watch(lights);
        if (!mist.isWanted(fog) || !mist.isInReach(fog, view.position) || !mist.begin(view))
        {
            mist.forget();
            return;
        }
        mAround = hasBakedLight() ? pBakedLight->measure(view.position) : makeCube(surroundings);
        Shader& shader = mist.getShader();
        uploadTo(shader, view);
        uploadLights(shader, view.position, ShadowsFrom::MAPS);
        uploadShadows(shader);
        shader.set("shadowMap", SHADOW_MAP_SLOT);
        shader.set("lightShadowMap", LIGHT_SHADOW_MAP_SLOT);
        shader.set("cloudShadeMap", CLOUD_SHADE_SLOT);
        shader.set("pageTable", PAGE_TABLE_SLOT);
        bindShadows();
        mist.end();
        CORE_ASSERT(mist.areFor(view));
    }

    bool Lighting::beginNooks(const View& view)
    {
        CORE_ASSERT(!mIsCasting);
        rlActiveTextureSlot(NOOK_MAP_SLOT);
        rlDisableTexture();
        rlActiveTextureSlot(0);
        uploadWind(mCasterShaders.instanced);
        mIsCasting = mNooks.begin(view);
        mCasterFrustum = Frustum(view.view * view.projection);
        return mIsCasting;
    }

    void Lighting::endNooks()
    {
        CORE_ASSERT(mIsCasting);
        mNooks.end();
        mIsCasting = false;
    }

    void Lighting::beginShapes(const View& view)
    {
        CORE_ASSERT(!mIsCasting);
        CORE_ASSERT(view.target.id != 0);
        uploadWind(mCasterShaders.instanced);
        beginView(view, BLANK);
        mIsCasting = true;
        mCasterFrustum = Frustum(view.view * view.projection);
    }

    void Lighting::endShapes(const View& view)
    {
        CORE_ASSERT(mIsCasting);
        endView(view);
        mIsCasting = false;
    }

    const View& Lighting::beginReflection(std::size_t picture)
    {
        CORE_ASSERT(!mIsCasting);
        mKeptExposure = exposure;
        mIsReflecting = true;
        exposure = 1.0f; // It's applied to what reflects them
        CORE_ASSERT(mKeptExposure >= 0.0f);
        return mReflections.beginPicture(picture);
    }

    void Lighting::blurSky()
    {
        CORE_ASSERT(!mIsCasting);
        // It can't be read while it's drawn into
        rlActiveTextureSlot(REFLECTION_MAP_SLOT);
        rlDisableTexture();
        rlActiveTextureSlot(0);
        mReflections.blurSky();
    }

    void Lighting::endReflection(std::size_t picture)
    {
        CORE_ASSERT(!mIsCasting);
        exposure = mKeptExposure;
        mIsReflecting = false;
        // It can't be read while the blurrier ones are drawn into it
        rlActiveTextureSlot(REFLECTION_MAP_SLOT);
        rlDisableTexture();
        rlActiveTextureSlot(0);
        mReflections.endPicture(picture);
        CORE_ASSERT(exposure >= 0.0f);
    }

    bool Lighting::canFollowRays()
    {
        return graphics::hasRays();
    }

    bool Lighting::beginGathering()
    {
        CORE_ASSERT(!mIsCasting);
        if (!canFollowRays() || mIsPlain)
        {
            return false;
        }
        mRays.getScene().begin();
        Matrix everything{};
        everything.m15 = 1.0f;
        mCasterFrustum = Frustum(everything);
        mIsCasting = true;
        return true;
    }

    void Lighting::endGathering()
    {
        CORE_ASSERT(mIsCasting);
        mRays.getScene().end();
        mIsCasting = false;
        mHasRays = !mRays.getScene().isEmpty();
        mHasPatches = false; // Until they've been worked out
    }

    void Lighting::pickSources(Vector3 eye)
    {
        const Candidates picked = pickLights(lights, eye, std::clamp(lightsAtOnce, 0, MOST_LIGHTS));
        std::array<Candidate, MOST_LIGHTS> casting{};
        const auto end = std::copy_if(picked.begin(), picked.end(), casting.begin(), [this](const Candidate& each) { return lights[each.light].castsShadows; });
        const std::size_t count = std::min((std::size_t)(end - casting.begin()), mSources.size() - 1);
        std::partial_sort(casting.begin(), casting.begin() + (std::ptrdiff_t)count, end,
                          [](const Candidate& a, const Candidate& b) { return a.importance > b.importance; });
        // In the order they're in, so each stays in its place from frame to frame
        std::sort(casting.begin(), casting.begin() + (std::ptrdiff_t)count, [](const Candidate& a, const Candidate& b) { return a.light < b.light; });
        std::array<int, Rays::MOST_SOURCES> sources{};
        sources.fill(NO_SOURCE);
        sources[0] = sun.intensity > 0.0f ? SUN_SOURCE : NO_SOURCE;
        std::transform(casting.begin(), casting.begin() + (std::ptrdiff_t)count, sources.begin() + 1, [](const Candidate& each) { return (int)each.light; });
        if (sources != mSources)
        {
            mRays.forgetShadows(); // They were other lights'
        }
        mSources = sources;
        CORE_ASSERT(count < mSources.size());
        CORE_ASSERT(mSources[0] == SUN_SOURCE || mSources[0] == NO_SOURCE);
    }

    bool Lighting::beginRays(const View& view, std::size_t eye)
    {
        CORE_ASSERT(!mIsCasting);
        for (int i = 0; i < 4; i++)
        {
            rlActiveTextureSlot(RAY_MAP_SLOT + i);
            rlDisableTexture();
        }
        rlActiveTextureSlot(0);
        const bool isCleaned = view.pGuides != nullptr && view.pGuides->isReady;
        if (!rays.hasShadows && !isCleaned && !wantsPatches())
        {
            mRays.forget();
            return false; // Reflections are followed while drawing
        }
        if (!mSolidShaders.areLoaded())
        {
            mSolidShaders = { Shader(shaders::SHADOW_VERT, shaders::SOLID_FRAG), Shader(shaders::SHADOW_INSTANCED_VERT, shaders::SOLID_FRAG),
                              Shader(shaders::SHADOW_ANIMATED_VERT, shaders::SOLID_FRAG), {}, {}, {}, {}, {}, {} };
            mHoledSolid = Shader(shaders::SHADOW_HOLES_VERT, shaders::SOLID_HOLES_FRAG);
            if (!mSolidShaders.areLoaded() || !mHoledSolid.isLoaded())
            {
                return false;
            }
            useForHoles(mSolidShaders.plain, mHoledSolid);
        }
        const std::array<Shader*, 4> shaders = { &mSolidShaders.plain, &mSolidShaders.instanced, &mSolidShaders.animated, &mHoledSolid };
        uploadWind(mSolidShaders.instanced);
        mIsCasting = mRays.beginSolids(view, shaders, eye);
        mIsFacing = mIsCasting;
        mCasterFrustum = Frustum(view.view * view.projection);
        return mIsCasting;
    }

    void Lighting::endRays(const View& view)
    {
        CORE_ASSERT(mIsCasting);
        mRays.endSolids();
        mIsCasting = false;
        mIsFacing = false;
        mAround = hasBakedLight() ? pBakedLight->measure(view.position) : makeCube(surroundings);
        graphics::followRays(true);
        mRays.findShared();
        mRays.fillGuides();
        renderPatches(view);
        if (hasRayShadows())
        {
            pickSources(view.head); // The same for both of a headset's eyes, which share them
            uploadTo(mRays.getShadowShader(), view);
            // The shader knows lamps by their place among those picked
            const Candidates picked = pickLights(lights, view.position, std::clamp(lightsAtOnce, 0, MOST_LIGHTS));
            std::array<int, Rays::MOST_SOURCES> places = mSources;
            for (int& place : places)
            {
                const auto found = std::find_if(picked.begin(), picked.end(), [place](const Candidate& each) { return (int)each.light == place; });
                place = place >= 0 ? (int)(found - picked.begin()) : place;
            }
            mRays.traceShadows(places);
        }
        if (getBounces() == Bounces::FINE)
        {
            const CostPart part("Bounced light");
            const CostPart screen("On the screen");
            uploadTo(mRays.getBounceShader(), view);
            uploadPatches(mRays.getBounceShader());
            mpPatches->bind();
            mRays.traceBounces(hasBakedLight() ? pBakedLight->getPicture() : TextureHandle{}, mpChanges->getLit());
        }
        graphics::followRays(false);
    }

    void Lighting::beginPatches(const ViewList& views)
    {
        CORE_ASSERT(!mIsCasting);
        if (!wantsPatches())
        {
            return;
        }
        if (mpPatches == nullptr)
        {
            mpPatches = std::make_unique<LightPatches>();
            mpChanges = std::make_unique<Changes>();
            mpPatchScreen = std::make_unique<PatchScreen>();
        }
        mpChanges->look(mRays.getScene().getSolids(), lights,
                        { normalize(sun.direction), toLight(sun.color, sun.intensity), surroundings.above * ambient, surroundings.level * ambient, surroundings.below * ambient });
        // Two eyes take turns, as patches outlast many frames. The first one can't wait for its turn when they aren't up to date.
        const bool areTwo = views.size() > 1 && views[0].area.width == views[1].area.width && views[0].area.height == views[1].area.height;
        mPatchEye = areTwo && mpPatches->areCurrent() ? 1 - mPatchEye : 0;
        mPatchCentre = areTwo ? (views[0].head + views[1].head) * 0.5f : views.empty() ? Vector3{} : views[0].head; // Two players' heads aren't in one place
        CORE_ASSERT(mPatchEye < Rays::MOST_EYES);
    }

    void Lighting::renderPatches(const View& view)
    {
        CORE_ASSERT(!mIsCasting);
        mHasPatches = false;
        if (!wantsPatches() || !CORE_ASSERT(mpPatches != nullptr))
        {
            return;
        }
        const CostPart part("Bounced light");
        if (!mpPatches->begin())
        {
            return;
        }
        const LightPatches::Sight sight = { mRays.getView(), mRays.getDepth(), mRays.getFacing(), mPatchCentre };
        const std::size_t eye = mRays.getEye();
        if (eye == mPatchEye)
        {
            uploadTo(mpPatches->getLightShader(), view);
            const TextureHandle none{ rlGetTextureIdDefault(), 1, 1, 1, RL_PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
            mpPatches->run(sight, hasBakedLight() ? pBakedLight->getPicture() : none, *mpChanges);
        }
        const CostPart screen("On the screen");
        if (getBounces() == Bounces::QUICK && mpPatchScreen->run(*mpPatches, sight, eye))
        {
            mRays.showBounces(mpPatchScreen->get(eye));
            mHasPatches = true;
        }
        CORE_ASSERT(mpPatches->areReady());
    }

    void Lighting::uploadPatches(Shader& shader) const
    {
        CORE_ASSERT(shader.isLoaded());
        if (wantsPatches() && mpPatches != nullptr)
        {
            mpPatches->upload(shader);
            return;
        }
        shader.set("patchCell", 0.0f); // It has none
    }

    void Lighting::addPaths(const View& view)
    {
        CORE_ASSERT(!mIsCasting);
        mAround = makeCube(surroundings);
        const auto mixIn = [](std::uint64_t hash, std::span<const float> values)
        {
            return std::accumulate(values.begin(), values.end(), hash,
                                   [](std::uint64_t so, float value) { return (so ^ std::bit_cast<std::uint32_t>(value)) * 1099511628211u; });
        };
        std::uint64_t hash = mixIn(mRays.getScene().getHash(), std::array{ sun.direction.x, sun.direction.y, sun.direction.z, sun.intensity, sun.size, ambient,
                                                                         surroundings.above.x, surroundings.level.x, surroundings.below.x,
                                                                         fog.visibility, fog.height, fog.floor, fog.color.x, fog.sunColor.x, fog.air.hides.y, fog.air.even.x, cloudShade.atEye });
        for (const Light& light : lights)
        {
            hash = mixIn(hash, std::array{ light.position.x, light.position.y, light.position.z, light.direction.x, light.direction.y, light.direction.z,
                                           light.intensity, light.range, light.size, (float)light.color.r, (float)light.color.g, (float)light.color.b });
        }
        if (!mHasRays || !mPaths.begin(view, hash))
        {
            return;
        }
        uploadTo(mPaths.getShader(), view);
        // Followed light has no room for the picture of their shadows
        mPaths.getShader().set("sunColor", toLight(sun.color, sun.intensity) * cloudShade.atEye);
        // Exposure is left for when they're shown, and fog isn't meant to change with it
        Fog undone = fog;
        const float undo = 1.0f / std::max(exposure, 0.001f);
        undone.color *= undo;
        undone.sunColor *= undo;
        undone.glow *= undo;
        undone.air.even *= undo;
        undone.air.ahead *= undo;
        undone.air.around *= undo;
        undone.upload(mPaths.getShader());
        graphics::followRays(true);
        mPaths.add();
        graphics::followRays(false);
        CORE_ASSERT(mPaths.getFrames() > 0);
    }

    void Lighting::drawPaths(const View& view)
    {
        CORE_ASSERT(!mIsCasting);
        CORE_ASSERT(exposure >= 0.0f);
        mPaths.draw(view, exposure);
    }

    void Lighting::askForGuides(const View& view) const
    {
        CORE_ASSERT(!mIsCasting);
        if (view.pGuides != nullptr)
        {
            CORE_ASSERT(!view.isBothEyes);
            view.pGuides->isAsked = rays.hasGrain() && canFollowRays() && !mIsPlain;
        }
    }

    template<typename AnyShader> void Lighting::uploadRays(AnyShader& shader, bool areRaw) const
    {
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(sun.size >= 0.0f);
        const int parts = mHasRays ? (hasRayShadows() ? 1 : 0) + (rays.hasReflections ? 2 : 0) + (getBounces() == Bounces::FINE ? 4 : 0) + (areRaw ? 8 : 0) + (mHasPatches ? 4 + 16 : 0) : 0;
        shader.set("rayParts", parts);
        shader.set("raySeed", mRays.getSeed());
        shader.set("sunSize", toRadians(sun.size * 0.5f));
        shader.set("openAbove", surroundings.above * ambient);
        shader.set("openLevel", surroundings.level * ambient);
        shader.set("openBelow", surroundings.below * ambient);
        shader.set("openAmount", ambient);
    }

    template<typename AnyShader> void Lighting::uploadLights(AnyShader& shader, Vector3 eye, ShadowsFrom from) const
    {
        const Candidates picked = pickLights(lights, eye, std::clamp(lightsAtOnce, 0, MOST_LIGHTS));
        LightValues values;
        for (std::size_t i = 0; i < picked.size(); i++)
        {
            const std::size_t light = picked[i].light;
            int shadow = mHasPages ? mVirtual.findLamp(light) : mHasLightShadows ? mLightShadows.findPlace(light) : -1;
            if (hasRayShadows() && from == ShadowsFrom::RAYS)
            {
                const auto source = std::find(mSources.begin() + 1, mSources.end(), (int)light);
                shadow = source != mSources.end() ? (int)(source - mSources.begin()) - 1 : -1;
            }
            const int marks = (lights[light].isBaked && hasBakedLight() ? BAKED : 0) + (lights[light].castsShadows && shadowsEnabled ? CASTS : 0);
            addLight(values, i, lights[light], shadow, marks);
        }
        CORE_ASSERT(picked.size() <= lights.size());
        shader.set("lightCount", (int)picked.size());
        if (picked.empty())
        {
            return;
        }
        shader.set("lightPlace", std::span<const Vector4>(values.places.data(), picked.size()));
        shader.set("lightColor", std::span<const Vector4>(values.colors.data(), picked.size()));
        shader.set("lightAim", std::span<const Vector4>(values.aims.data(), picked.size()));
        shader.set("lightSide", std::span<const Vector4>(values.sides.data(), picked.size()));
        if constexpr (std::is_same_v<AnyShader, Shader>)
        {
            mLightShadows.upload(shader);
        }
    }

    template<typename AnyShader> void Lighting::uploadSurroundings(AnyShader& shader) const
    {
        CORE_ASSERT(ambient >= 0.0f);
        CORE_ASSERT(shader.isLoaded());
        const std::array<Vector4, 6> cube = toValues(mAround, ambient);
        shader.set("ambientCube", std::span<const Vector4>(cube));
        const bool isBaked = hasBakedLight();
        shader.set("skyAbove", surroundings.above);
        shader.set("skyLevel", surroundings.level);
        shader.set("skyBelow", surroundings.below);
        shader.set("bakedRange", isBaked ? pBakedLight->getRange() * ambient : 0.0f);
    }

    bool Lighting::isHidden(const Box& box, const Matrix& place) const
    {
        if (mIsCasting)
        {
            return false;
        }
        const Vector3 middle = transform((box.lowest + box.highest) * 0.5f, place);
        const float reach = std::max({ length(Vector3{ place.m0, place.m1, place.m2 }), length(Vector3{ place.m4, place.m5, place.m6 }), length(Vector3{ place.m8, place.m9, place.m10 }) });
        CORE_ASSERT(std::isfinite(reach));
        return isLostInFog(middle, distance(box.lowest, box.highest) * 0.5f * reach) || blockers.hides(box, place);
    }

    void Lighting::moveOrigin(Vector3 by)
    {
        CORE_ASSERT(!isCasting());
        CORE_ASSERT(std::isfinite(length(by)));
        mEye -= by;
        blockers.move(by * -1.0f);
        mist.moveOrigin(by);
        mRays.moveOrigin(by);
        if (mpPatches != nullptr)
        {
            mpPatches->moveOrigin(by);
            mpChanges->moveOrigin(by);
        }
        mVirtual.moveOrigin(by);
        mReflections.moveOrigin(by);
    }

    void Lighting::uploadWind(Shader& shader) const
    {
        CORE_ASSERT(shader.isLoaded());
        if (pWind != nullptr)
        {
            pWind->upload(shader);
        }
        CORE_ASSERT(mCasterShaders.areLoaded());
    }

    void Lighting::lightFor(const Shader& shader, Vector3 place) const
    {
        CORE_ASSERT(shader.isLoaded());
        if (hasBakedLight() && !mIsCasting)
        {
            setAround(shader, toValues(pBakedLight->measure(place), ambient));
        }
    }

    void Lighting::lightForRest(const Shader& shader) const
    {
        CORE_ASSERT(shader.isLoaded());
        if (hasBakedLight() && !mIsCasting)
        {
            setAround(shader, toValues(mAround, ambient));
        }
    }

    void Lighting::uploadTo(Shader& shader, const View& view) const
    {
        tell(shader, view);
    }

    void Lighting::uploadTo(ComputeShader& shader, const View& view) const
    {
        tell(shader, view);
    }

    template<typename AnyShader> void Lighting::tell(AnyShader& shader, const View& view) const
    {
        if (!CORE_ASSERT(shader.isLoaded()) || !CORE_ASSERT(length(sun.direction) > 0.0f))
        {
            return;
        }
        shader.set("viewPos", view.position);
        shader.set("viewForward", normalize(Vector3{ -view.view.m2, -view.view.m6, -view.view.m10 }));
        shader.set("exposure", exposure);
        shader.set("isUnbounded", view.isUnbounded ? 1 : 0);
        shader.set("sunDirection", normalize(sun.direction));
        shader.set("sunColor", toLight(sun.color, sun.intensity));
        uploadSurroundings(shader);
        fog.upload(shader);
        uploadRays(shader, mRays.areRaw(view));
        uploadLights(shader, view.position);
    }

    void Lighting::uploadShadows(Shader& shader) const
    {
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(shadowSharpness >= 0.0f && shadowSharpness <= 1.0f);
        const bool isSunInPages = mHasPages && mVirtual.getPages().getLast() >= 0;
        shader.set("shadowsEnabled", (mHasShadowMap || isSunInPages) && shadowsEnabled ? 1 : 0);
        mVirtual.upload(shader, mHasPages && shadowsEnabled);
        shader.set("shadowTexel", 1.0f / (float)std::max(mShadowMapSize, 1));
        shader.set("shadowSharpness", shadowSharpness);
        const int count = mHasPages ? 0 : mCascades.getCount();
        shader.set("shadowCount", count);
        shader.set("softShadows", softShadows ? 1 : 0);
        if (count > 0)
        {
            const double texel = 2.0 * (double)mCascades.getArea(0).extent / std::max(mShadowMapSize, 1);
            shader.set("shadowTexelDepth", (float)(texel / ((double)mCascades.getDepth() - SHADOW_NEAR)));
            std::array<Vector4, Cascades::MOST> areas{};
            for (int i = 0; i < count; i++)
            {
                areas[(std::size_t)i] = mCascades.getArea(i).fromFirst;
            }
            shader.set("shadowAreas", std::span<const Vector4>(areas));
            const int rows = (count + SHADOWS_ACROSS - 1) / SHADOWS_ACROSS;
            shader.set("shadowSpace", Vector2{ 1.0f / (float)std::min(count, SHADOWS_ACROSS), 1.0f / (float)rows });
        }
        shader.set("lightViewProj", mLightViewProj);
        shader.set("cloudShadePlace", cloudShade.picture.id != 0 ? cloudShade.place : Vector4{});
        shader.set("cloudShadeLook", cloudShade.look);
        tellWaters(shader, -1);
    }

    void Lighting::tellWaters(Shader& shader, int first) const
    {
        std::array<Vector4, WaterShade::MOST> places{};
        std::array<Vector4, WaterShade::MOST> tiles{};
        std::array<Vector4, WaterShade::MOST> takes{};
        std::array<int, WaterShade::MOST> order{};
        CORE_ASSERT(first >= -1 && waterShade.count <= WaterShade::MOST);
        const int count = waterShade.isAny() && first < waterShade.count ? waterShade.count : 0;
        // Those that fade over others come before them
        std::iota(order.begin(), order.end(), 0);
        std::stable_sort(order.begin(), order.begin() + count, [this, first](int a, int b)
        {
            const auto rank = [this, first](int which) { return which == first ? 1000 : waterShade.all[(std::size_t)which].onto; };
            return rank(a) > rank(b);
        });
        for (int i = 0; i < count; i++)
        {
            const int which = order[(std::size_t)i];
            const WaterShade::One& one = waterShade.all[(std::size_t)which];
            places[(std::size_t)i] = one.place;
            tiles[(std::size_t)i] = waterShade.findTile(which);
            takes[(std::size_t)i] = { one.takes.x, one.takes.y, one.takes.z, one.strength };
        }
        shader.set("waterLightPlaces", std::span<const Vector4>(places));
        shader.set("waterTiles", std::span<const Vector4>(tiles));
        shader.set("waterTakes", std::span<const Vector4>(takes));
    }

    void Lighting::uploadAll(Shader& shader, const View& view) const
    {
        CORE_ASSERT(shader.isLoaded());
        uploadPatches(shader);
        uploadTo(shader, view);
        uploadShadows(shader);
        mRays.upload(shader, view);
        mNooks.upload(shader, view);
        mist.upload(shader, view);
        mReflections.upload(shader);
        capsules.upload(shader, view.position);
    }

    void Lighting::tellAll(Shader& shader, const View& view) const
    {
        CORE_ASSERT(!mIsCasting);
        setSlots(shader);
        uploadAll(shader, view);
        uploadLights(shader, view.position, ShadowsFrom::MAPS); // As there are no rays for what can be seen through
    }

    void Lighting::applyTo(Shaders& shaders, const View& view) const
    {
        CORE_ASSERT(shaders.areLoaded());
        for (Shader* pShader : { &shaders.plain, &shaders.instanced, &shaders.animated, &shaders.grass, &shaders.cutGrass, &shaders.raised, &shaders.choiceGrass, &shaders.rayedGrass, &shaders.painted })
        {
            if (!pShader->isLoaded())
            {
                continue;
            }
            pShader->set("shownPart", (int)shown);
            uploadAll(*pShader, view);
        }
        if (shaders.choiceGrass.isLoaded())
        {
            shaders.choiceGrass.set("grassShines", (int)grassLight.hasShine);
            shaders.choiceGrass.set("grassHasNooks", (int)grassLight.hasNooks);
            shaders.choiceGrass.set("grassHasLampShadows", (int)grassLight.hasLampShadows);
            shaders.choiceGrass.set("grassHasSoftShadows", (int)grassLight.hasSoftShadows);
        }
        if (shaders.raised.isLoaded())
        {
            shaders.raised.set("toClip", view.view * view.projection);
            shaders.raised.set("eyeApart", view.eyeApart);
        }
        uploadWind(shaders.instanced);
    }

    void Lighting::bindShadows() const
    {
        CORE_ASSERT(!mIsCasting);
        CORE_ASSERT(!mHasShadowMap || mShadowMap.depth.id != 0);
        if (mHasShadowMap && shadowsEnabled)
        {
            rlActiveTextureSlot(SHADOW_MAP_SLOT);
            rlEnableTexture(mShadowMap.depth.id);
        }
        if (mHasPages && shadowsEnabled)
        {
            mVirtual.bind(SHADOW_MAP_SLOT, PAGE_TABLE_SLOT);
        }
        if (cloudShade.picture.id != 0)
        {
            rlActiveTextureSlot(CLOUD_SHADE_SLOT);
            rlEnableTexture(cloudShade.picture.id);
        }
        if (waterShade.isAny())
        {
            rlActiveTextureSlot(WATER_LIGHT_SLOT);
            rlEnableTexture(waterShade.getLight().id);
            rlActiveTextureSlot(WATER_PATTERN_SLOT);
            rlEnableTexture(waterShade.pattern.id);
        }
        rlActiveTextureSlot(0);
        mLightShadows.bind(LIGHT_SHADOW_MAP_SLOT);
    }

    void Lighting::loadRaised(Shaders& made, const char* pFragment) const
    {
        CORE_ASSERT(pFragment != nullptr && made.plain.isLoaded());
        if (!mAllowsRaised || made.raised.isLoaded())
        {
            return;
        }
        made.raised = Shader(shaders::RAISED_VERT, pFragment);
        if (CORE_ASSERT(made.raised.isLoaded()))
        {
            setSlots(made);
            useForRaised(made.plain, made.raised);
        }
    }

    void Lighting::loadPainted(Shaders& made, const char* pFragment) const
    {
        CORE_ASSERT(pFragment != nullptr && made.plain.isLoaded());
        if (!mAllowsPainted || made.painted.isLoaded())
        {
            return;
        }
        made.painted = Shader(shaders::LIT_VERT, pFragment);
        if (CORE_ASSERT(made.painted.isLoaded()))
        {
            setSlots(made);
            useForPainted(made.plain, made.painted);
        }
    }

    void Lighting::loadGrass(Shaders& made, const char* pSolid, const char* pCut) const
    {
        CORE_ASSERT(pSolid != nullptr && pCut != nullptr);
        const bool needsChoices = grassLight.isAny() || !mIsPlain;
        const bool needsGrass = !needsChoices && mAllowsGrass && !made.grass.isLoaded();
        const bool needsCut = mWantsCutGrass && !made.cutGrass.isLoaded();
        if (needsGrass)
        {
            made.grass = Shader(shaders::GRASS_VERT, pSolid);
        }
        if (needsCut)
        {
            made.cutGrass = Shader(shaders::GRASS_VERT, pCut);
        }
        const bool makesChoices = needsChoices && mAllowsGrass && !made.choiceGrass.isLoaded();
        if (makesChoices)
        {
            made.choiceGrass = Shader(shaders::GRASS_VERT, shaders::GRASS_CHOICES_FRAG);
        }
        if (needsGrass || needsCut || makesChoices)
        {
            CORE_ASSERT(made.grass.isLoaded() || made.choiceGrass.isLoaded() || !mAllowsGrass);
            setSlots(made);
        }
    }

    void Lighting::loadRayedGrass()
    {
        CORE_ASSERT(!mIsPlain);
        CORE_ASSERT(mLitShaders.areLoaded());
        if (mHasRays && mLitShaders.choiceGrass.isLoaded() && !mLitShaders.rayedGrass.isLoaded())
        {
            mLitShaders.rayedGrass = Shader(shaders::GRASS_VERT, shaders::LIT_SOLID_FRAG);
            setSlots(mLitShaders);
        }
    }

    void Lighting::loadShown()
    {
        CORE_ASSERT(shown != SurfaceView::LIT);
        CORE_ASSERT(!mIsCasting);
        if (!mShownShaders.areLoaded())
        {
            mShownShaders = { Shader(shaders::LIT_VERT, shaders::LIT_SHOWN_FRAG), Shader(shaders::LIT_INSTANCED_VERT, shaders::LIT_SHOWN_FRAG),
                              Shader(shaders::LIT_ANIMATED_VERT, shaders::LIT_SHOWN_FRAG), {}, {}, {}, {}, {}, {} };
            if (!mShownShaders.areLoaded())
            {
                return; // It goes on as usual
            }
            setSlots(mShownShaders);
        }
        loadRaised(mShownShaders, shaders::LIT_SHOWN_RAISED_FRAG);
        loadPainted(mShownShaders, shaders::LIT_SHOWN_PAINTED_FRAG);
        const bool needsGrass = mAllowsGrass && !mShownShaders.grass.isLoaded();
        const bool needsCut = mWantsCutGrass && !mShownShaders.cutGrass.isLoaded();
        if (needsGrass)
        {
            mShownShaders.grass = Shader(shaders::GRASS_VERT, shaders::LIT_SHOWN_SOLID_FRAG);
        }
        if (needsCut)
        {
            mShownShaders.cutGrass = Shader(shaders::GRASS_VERT, shaders::LIT_SHOWN_FRAG);
        }
        if (needsGrass || needsCut)
        {
            setSlots(mShownShaders);
        }
    }

    // Each of these costs a little, so it only has what's there to show
    void Lighting::choosePlain(const View& view)
    {
        // Without holes, with them, raised and painted, numbered as mPlainShaders are
        static constexpr std::array<std::array<const char*, 4>, 8> NAMES = { {
            { shaders::LIT_PLAIN_FRAG, shaders::LIT_PLAIN_HOLES_FRAG, shaders::LIT_PLAIN_RAISED_FRAG, shaders::LIT_PLAIN_PAINTED_FRAG },
            { shaders::LIT_PLAIN_ROOMS_FRAG, shaders::LIT_PLAIN_ROOMS_HOLES_FRAG, shaders::LIT_PLAIN_ROOMS_RAISED_FRAG, shaders::LIT_PLAIN_ROOMS_PAINTED_FRAG },
            { shaders::LIT_PLAIN_MIST_FRAG, shaders::LIT_PLAIN_MIST_HOLES_FRAG, shaders::LIT_PLAIN_MIST_RAISED_FRAG, shaders::LIT_PLAIN_MIST_PAINTED_FRAG },
            { shaders::LIT_PLAIN_MIST_ROOMS_FRAG, shaders::LIT_PLAIN_MIST_ROOMS_HOLES_FRAG, shaders::LIT_PLAIN_MIST_ROOMS_RAISED_FRAG, shaders::LIT_PLAIN_MIST_ROOMS_PAINTED_FRAG },
            { shaders::LIT_PLAIN_CAPSULES_FRAG, shaders::LIT_PLAIN_CAPSULES_HOLES_FRAG, shaders::LIT_PLAIN_CAPSULES_RAISED_FRAG, shaders::LIT_PLAIN_CAPSULES_PAINTED_FRAG },
            { shaders::LIT_PLAIN_ROOMS_CAPSULES_FRAG, shaders::LIT_PLAIN_ROOMS_CAPSULES_HOLES_FRAG, shaders::LIT_PLAIN_ROOMS_CAPSULES_RAISED_FRAG, shaders::LIT_PLAIN_ROOMS_CAPSULES_PAINTED_FRAG },
            { shaders::LIT_PLAIN_MIST_CAPSULES_FRAG, shaders::LIT_PLAIN_MIST_CAPSULES_HOLES_FRAG, shaders::LIT_PLAIN_MIST_CAPSULES_RAISED_FRAG, shaders::LIT_PLAIN_MIST_CAPSULES_PAINTED_FRAG },
            { shaders::LIT_PLAIN_MIST_ROOMS_CAPSULES_FRAG, shaders::LIT_PLAIN_MIST_ROOMS_CAPSULES_HOLES_FRAG, shaders::LIT_PLAIN_MIST_ROOMS_CAPSULES_RAISED_FRAG, shaders::LIT_PLAIN_MIST_ROOMS_CAPSULES_PAINTED_FRAG },
        } };
        // Whatever rooms there are, as nothing is seen in blades
        static constexpr std::array<const char*, 4> GRASS_NAMES = { shaders::GRASS_FRAG, shaders::GRASS_MIST_FRAG, shaders::GRASS_CAPSULES_FRAG, shaders::GRASS_MIST_CAPSULES_FRAG };
        const std::size_t wanted = (mReflections.areReady() ? 1u : 0u) + (mist.areFor(view) ? 2u : 0u) + (capsules.isEmpty() ? 0u : 4u);
        CORE_ASSERT(wanted < NAMES.size());
        mPlainInUse = loadPlain(mPlainShaders[wanted], NAMES[wanted][0], NAMES[wanted][1]) ? wanted : 0;
        loadRaised(mPlainShaders[mPlainInUse].solid, NAMES[mPlainInUse][2]);
        loadPainted(mPlainShaders[mPlainInUse].solid, NAMES[mPlainInUse][3]);
        loadGrass(mPlainShaders[mPlainInUse].solid, GRASS_NAMES[mPlainInUse / 2u], NAMES[mPlainInUse][1]);
        CORE_ASSERT(mPlainShaders[mPlainInUse].solid.areLoaded());
        CORE_ASSERT(mPlainShaders[mPlainInUse].holed.areLoaded());
    }

    void Lighting::apply(const View& view)
    {
        if (!CORE_ASSERT(mLitShaders.areLoaded()) || !CORE_ASSERT(!mIsCasting))
        {
            return;
        }
        mEye = view.position;
        blockers.look(view);
        if (view.area.height > 0.0f && view.projection.m5 > 0.0f)
        {
            constexpr float USUAL_LENS = 1.7f; // For a flat view, as if its eye were as far back as it would usually be to see as much
            mPixelsPerMetre = view.area.height * view.finer * 0.5f * (isFlat(view) ? USUAL_LENS : view.projection.m5);
        }
        mAround = hasBakedLight() ? pBakedLight->measure(view.position) : makeCube(surroundings);
        if (shown != SurfaceView::LIT && !mIsReflecting)
        {
            loadShown();
        }
        if (isShowingPart())
        {
            applyTo(mShownShaders, view);
        }
        else if (mIsPlain)
        {
            choosePlain(view);
            applyTo(mPlainShaders[mPlainInUse].solid, view);
            applyTo(mPlainShaders[mPlainInUse].holed, view);
        }
        else
        {
            loadRaised(mLitShaders, shaders::LIT_RAISED_FRAG);
            loadPainted(mLitShaders, shaders::LIT_PAINTED_FRAG);
            loadGrass(mLitShaders, shaders::GRASS_FRAG, shaders::LIT_FRAG);
            loadRayedGrass();
            applyTo(mLitShaders, view);
        }
        bindShadows();
        graphics::followRays(mHasRays && wantsRays());
        if (wantsPatches() && mpPatches != nullptr)
        {
            mpPatches->bind();
        }
        mRays.bind(RAY_MAP_SLOT, view);
        mNooks.bind(NOOK_MAP_SLOT);
        mReflections.bind(REFLECTION_MAP_SLOT);
        if (hasBakedLight())
        {
            rlActiveTextureSlot(BAKED_MAP_SLOT);
            rlEnableTexture(pBakedLight->getPicture().id);
            rlActiveTextureSlot(0);
        }
    }
}
