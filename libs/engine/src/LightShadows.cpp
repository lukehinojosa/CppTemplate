#include "engine/LightShadows.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <rlgl.h>

#include "SixFaces.h"
#include "core/Assert.h"
#include "engine/Graphics.h"

namespace engine
{
    namespace
    {
        constexpr double NEAREST = 0.05; // The same number as in shadows.hlsli
        constexpr int ROWS = 4;
        constexpr float PANEL_ANGLE = 70.0f;

        [[nodiscard]] bool needsSix(const Light& light)
        {
            return light.kind == LightKind::POINT || light.kind == LightKind::TUBE;
        }
    }

    void LightShadows::unload()
    {
        if (mMap.id != 0)
        {
            rlUnloadFramebuffer(mMap.id);
            rlUnloadTexture(mMap.depth.id);
        }
        mMap = {};
        mSize = 0;
        mPictures.clear();
        mPlaces.clear();
    }

    void LightShadows::setSize(int size)
    {
        if (!CORE_ASSERT(size >= 0) || size == mSize)
        {
            return;
        }
        unload();
        if (size == 0)
        {
            return;
        }
        mMap.id = rlLoadFramebuffer();
        mMap.depth.id = rlLoadTextureDepth(size, size, false);
        mMap.texture.width = mMap.depth.width = size;
        mMap.texture.height = mMap.depth.height = size;
        mMap.depth.mipmaps = 1;
        rlFramebufferAttach(mMap.id, mMap.depth.id, RL_ATTACHMENT_DEPTH, RL_ATTACHMENT_TEXTURE2D, 0);
        graphics::compareDepthWhenRead(mMap.depth.id);
        if (!rlFramebufferComplete(mMap.id))
        {
            TraceLog(LOG_WARNING, "LIGHTING: couldn't make room for the shadows from lights, so there are none");
            unload();
        }
        mSize = size;
        CORE_ASSERT(mMap.id == 0 || mMap.depth.id != 0);
    }

    void LightShadows::addSix(const Light& light, int x, int y)
    {
        const int size = mSize / ROWS / 2;
        CORE_ASSERT(size > 0);
        for (std::size_t i = 0; i < six::COUNT; i++)
        {
            const int column = (int)i % six::ACROSS;
            const int row = (int)i / six::ACROSS;
            (void)mPictures.push({ six::makeCamera(light.position, i), x + column * size, y + row * size, size, light.range }); // Has room for every light's six
        }
        CORE_ASSERT(mPictures.size() >= six::COUNT);
    }

    void LightShadows::addOne(const Light& light, int x, int y)
    {
        CORE_ASSERT(length(light.direction) > 0.0f);
        const Vector3 ahead = normalize(light.direction);
        const Vector3 up = std::abs(ahead.y) > 0.99f ? Vector3{ 0.0f, 0.0f, 1.0f } : Vector3{ 0.0f, 1.0f, 0.0f };
        const float angle = light.kind == LightKind::PANEL ? PANEL_ANGLE : light.outerAngle;
        CORE_ASSERT(angle > 0.0f && angle <= 80.0f);
        const Camera3D camera = { light.position, light.position + ahead, up, angle * 2.0f, Projection::PERSPECTIVE };
        (void)mPictures.push({ camera, x, y, mSize / ROWS, light.range });
    }

    bool LightShadows::add(std::span<const Light> lights, std::size_t light, std::array<int, 4>& used)
    {
        CORE_ASSERT(light < lights.size());
        const int tall = mSize / ROWS;
        const bool isSix = needsSix(lights[light]);
        const int wide = isSix ? tall / 2 * six::ACROSS : tall;
        const auto row = std::find_if(used.begin(), used.end(), [this, wide](int taken) { return taken + wide <= mSize; });
        if (row == used.end() || mPlaces.isFull())
        {
            return false;
        }
        const int x = *row;
        const int y = (int)(row - used.begin()) * tall;
        *row += wide;
        isSix ? addSix(lights[light], x, y) : addOne(lights[light], x, y);
        const float whole = (float)mSize;
        const float angle = lights[light].kind == LightKind::PANEL ? PANEL_ANGLE : lights[light].outerAngle;
        const float reach = isSix ? six::REACH : std::tan(angle * DEG2RAD);
        CORE_ASSERT(reach > 0.0f);
        return mPlaces.push({ light, { (float)x / whole, (float)y / whole, (float)(isSix ? tall / 2 : tall) / whole, reach } });
    }

    std::size_t LightShadows::start(std::span<const Light> lights, Vector3 around)
    {
        mPictures.clear();
        mPlaces.clear();
        if (mMap.id == 0)
        {
            return 0;
        }
        struct Candidate
        {
            std::size_t light;
            float distance;
        };
        core::FixedVector<Candidate, MOST> nearest;
        for (std::size_t i = 0; i < lights.size(); i++)
        {
            if (!lights[i].castsShadows || lights[i].intensity <= 0.0f)
            {
                continue;
            }
            Candidate next = { i, distance(lights[i].position, around) - lights[i].range };
            for (Candidate& each : nearest)
            {
                if (next.distance < each.distance)
                {
                    std::swap(next, each);
                }
            }
            if (!nearest.isFull())
            {
                (void)nearest.push(next); // Just checked for room
            }
        }
        std::array<int, ROWS> used{};
        for (const Candidate& each : nearest)
        {
            (void)add(lights, each.light, used); // The furthest go without when it's full
        }
        CORE_ASSERT(mPlaces.size() <= nearest.size());
        CORE_ASSERT(mPictures.size() >= mPlaces.size());
        return mPictures.size();
    }

    void LightShadows::beginPicture(std::size_t picture)
    {
        CORE_ASSERT(mMap.id != 0);
        CORE_ASSERT(picture < mPictures.size());
        const Picture& wanted = mPictures[picture];
        BeginTextureMode(mMap);
        if (picture == 0)
        {
            ClearBackground(WHITE);
        }
        const double nearPlane = rlGetCullDistanceNear();
        const double farPlane = rlGetCullDistanceFar();
        rlSetClipPlanes(NEAREST, std::max((double)wanted.furthest, NEAREST * 2.0));
        BeginMode3D(wanted.camera);
        rlSetClipPlanes(nearPlane, farPlane);
        rlViewport(wanted.x, wanted.y, wanted.size, wanted.size);
    }

    void LightShadows::endPicture()
    {
        CORE_ASSERT(mMap.id != 0);
        EndMode3D();
        rlViewport(0, 0, mSize, mSize);
        EndTextureMode();
    }

    int LightShadows::findPlace(std::size_t light) const
    {
        const auto found = std::find_if(mPlaces.begin(), mPlaces.end(), [light](const Place& place) { return place.light == light; });
        return found == mPlaces.end() ? -1 : (int)(found - mPlaces.begin());
    }

    void LightShadows::upload(Shader& shader) const
    {
        CORE_ASSERT(shader.isLoaded());
        std::array<Vector4, MOST> homes{};
        std::transform(mPlaces.begin(), mPlaces.end(), homes.begin(), [](const Place& place) { return place.home; });
        shader.set("lightShadowPlace", std::span<const Vector4>(homes));
        shader.set("lightShadowTexel", 1.0f / (float)std::max(mSize, 1));
    }

    void LightShadows::bind(int slot) const
    {
        CORE_ASSERT(slot > 0);
        if (mMap.id != 0)
        {
            rlActiveTextureSlot(slot);
            rlEnableTexture(mMap.depth.id);
            rlActiveTextureSlot(0);
        }
    }
}
