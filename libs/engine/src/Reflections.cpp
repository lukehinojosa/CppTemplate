#include "engine/Reflections.h"

#include "shaders/picture.vert.h"
#include "shaders/reflections.frag.h"

#include <algorithm>

#include <raylib.h>
#include <rlgl.h>

#include "PictureTarget.h"
#include "SixFaces.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int LEVELS = 6; // The same numbers as in rooms.hlsli
        constexpr float SHARPEST_ROUGHNESS = 0.08f;
    }

    void Reflections::freeTargets()
    {
        CORE_ASSERT(IsWindowReady());
        if (mFaces.id != 0)
        {
            rlUnloadFramebuffer(mFaces.id); // Along with its depths
            rlUnloadTexture(mFaces.texture.id);
        }
        mFaces = {};
        freePictureTarget(mMap);
        mRoomsFitted = 0;
        mRoomsReady = 0;
        CORE_ASSERT(mMap.id == 0);
    }

    void Reflections::unload()
    {
        freeTargets();
        mBlur = {};
        mRooms.clear();
        mHasFailed = false;
    }

    void Reflections::setSize(int size)
    {
        if (!CORE_ASSERT(size >= 0) || size == mSize)
        {
            return;
        }
        freeTargets();
        mSize = size;
        CORE_ASSERT(mSize == 0 || mSize >> LEVELS > 0);
    }

    bool Reflections::makeTargets(std::size_t rooms)
    {
        CORE_ASSERT(rooms > 0 && mSize > 0);
        if (mRoomsFitted == rooms)
        {
            return true;
        }
        freeTargets();
        if (!mBlur.isLoaded())
        {
            mBlur = Shader(shaders::PICTURE_VERT, shaders::REFLECTIONS_FRAG);
        }
        const int face = mSize / 2;
        mMap = makePictureTarget(mSize * 2, mSize * (int)rooms);
        mFaces = makePictureTarget(face * six::ACROSS, face * 2);
        if (mMap.id == 0 || mFaces.id == 0 || !mBlur.isLoaded())
        {
            return false;
        }
        const unsigned int depth = rlLoadTextureDepth(face * six::ACROSS, face * 2, true);
        rlFramebufferAttach(mFaces.id, depth, RL_ATTACHMENT_DEPTH, RL_ATTACHMENT_RENDERBUFFER, 0);
        CORE_ASSERT(depth != 0);
        mRoomsFitted = rooms;
        return rlFramebufferComplete(mFaces.id);
    }

    std::size_t Reflections::start(std::span<const Room> rooms)
    {
        mRooms.clear();
        for (const Room& room : rooms.first(std::min(rooms.size(), MOST_ROOMS)))
        {
            (void)mRooms.push(room); // Just checked for room
        }
        CORE_ASSERT(mRooms.size() <= rooms.size());
        if (mSize == 0 || mRooms.empty() || mHasFailed)
        {
            mRoomsReady = 0;
            return 0;
        }
        if (!makeTargets(mRooms.size()))
        {
            TraceLog(LOG_WARNING, "LIGHTING: the graphics driver can't keep reflections of rooms, so there are none");
            freeTargets();
            mHasFailed = true;
            return 0;
        }
        CORE_ASSERT(mMap.id != 0);
        return mRooms.size() * six::COUNT;
    }

    const View& Reflections::beginPicture(std::size_t picture)
    {
        CORE_ASSERT(picture < mRooms.size() * six::COUNT);
        CORE_ASSERT(mFaces.id != 0);
        const std::size_t face = picture % six::COUNT;
        const int half = mSize / 2;
        const int row = (int)face / six::ACROSS;
        const float size = (float)half;
        const Vector2 corner = { (float)((int)face % six::ACROSS) * size, (float)row * size };
        // Views count down from the top, and the shader up from the bottom
        mView = makeView(six::makeCamera(mRooms[picture / six::COUNT].eye, face), { corner.x, size - corner.y, size, size });
        mView.target = mFaces;
        mView.isUnbounded = true;
        beginView(mView, BLACK);
        return mView;
    }

    void Reflections::endPicture(std::size_t picture)
    {
        CORE_ASSERT(mFaces.id != 0);
        CORE_ASSERT(picture < mRooms.size() * six::COUNT);
        endView(mView);
        if (picture % six::COUNT == six::COUNT - 1)
        {
            blurRoom(picture / six::COUNT);
        }
    }

    void Reflections::blurRoom(std::size_t room)
    {
        CORE_ASSERT(room < mRooms.size());
        const Vector2 whole = { (float)mMap.texture.width, (float)mMap.texture.height };
        const Rectangle faces = { 0.0f, 0.0f, (float)mFaces.texture.width, (float)mFaces.texture.height };
        CORE_ASSERT(faces.width > 0.0f);
        rlDisableColorBlend();
        for (int level = 0; level < LEVELS; level++)
        {
            const int size = mSize >> level;
            mBlur.set("texel", Vector2{ 0.5f / faces.width, 0.5f / faces.height });
            mBlur.set("across", (float)size);
            mBlur.set("roughness", level == 0 ? 0.0f : SHARPEST_ROUGHNESS + (1.0f - SHARPEST_ROUGHNESS) * (float)level / (float)(LEVELS - 1));
            BeginTextureMode(mMap);
            rlViewport(mSize * 2 - size * 2, mSize * (int)room, size, size);
            beginShader(mBlur);
            fillWithPicture(mFaces.texture, faces, whole);
            endShader();
            EndTextureMode();
        }
        rlEnableColorBlend();
        mRoomsReady = std::max(mRoomsReady, room + 1);
    }

    void Reflections::upload(Shader& shader) const
    {
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(mRoomsReady <= mRooms.size() || mRooms.empty());
        const std::size_t count = areReady() ? mRooms.size() : 0;
        shader.set("roomCount", (int)count);
        if (count == 0)
        {
            return;
        }
        std::array<Vector4, MOST_ROOMS> places{};
        std::array<Vector4, MOST_ROOMS> lowest{};
        std::array<Vector4, MOST_ROOMS> highest{};
        const auto widen = [](Vector3 v) { return Vector4{ v.x, v.y, v.z, 0.0f }; };
        for (std::size_t i = 0; i < count; i++)
        {
            places[i] = widen(mRooms[i].eye);
            lowest[i] = widen(mRooms[i].box.lowest);
            highest[i] = widen(mRooms[i].box.highest);
        }
        shader.set("reflectionSize", (float)mSize);
        shader.set("roomPlace", std::span<const Vector4>(places));
        shader.set("roomLow", std::span<const Vector4>(lowest));
        shader.set("roomHigh", std::span<const Vector4>(highest));
    }

    void Reflections::bind(int slot) const
    {
        CORE_ASSERT(slot > 0);
        rlActiveTextureSlot(slot);
        mRoomsReady > 0 ? rlEnableTexture(mMap.texture.id) : rlDisableTexture();
        rlActiveTextureSlot(0);
        CORE_ASSERT(mRoomsReady == 0 || mMap.id != 0);
    }
}
