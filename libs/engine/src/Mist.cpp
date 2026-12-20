#include "engine/Mist.h"

#include "shaders/mist_blur.frag.h"
#include "shaders/mist_light.frag.h"
#include "shaders/mist_sum.frag.h"
#include "shaders/picture.vert.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <span>

#include <raylib.h>
#include <rlgl.h>

#include "CloudNoise.h"
#include "PictureTarget.h"
#include "RaylibResources.h"
#include "core/Assert.h"
#include "engine/Fog.h"
#include "engine/Wind.h"

namespace engine
{
    namespace
    {
        constexpr int MIST_MAP_SLOT = 16; // After all of those in Lighting.cpp
        constexpr float ALL_BUT_GONE = 3.912f; // The same number as in Fog.cpp
        constexpr float PATCHES_ACROSS = 5.0f; // How many there are in the block of noise
        constexpr float SMALLER = 3.1f; // The same number as in mist_light.frag.hlsl
        constexpr float KEPT = 0.95f; // How much of each frame comes from those before it
        constexpr float KEPT_WHILE_MOVING = 0.8f; // While lamps do, so that less is left of where they were
        constexpr float TO_CORNER = 1.6f; // How much further the corners of a wide view are than its middle
        constexpr int SHIFTS = 64; // Before they start again

        // Evenly spread, however many are taken
        float spread(int which, int base)
        {
            CORE_ASSERT(which >= 0 && base >= 2);
            float part = 1.0f;
            float at = 0.0f;
            for (int left = which; left > 0; left /= base) // Bounded: it gets smaller each time
            {
                part /= (float)base;
                at += part * (float)(left % base);
            }
            CORE_ASSERT(at < 1.0f);
            return at;
        }

        float wrap(double value)
        {
            return (float)(value - std::floor(value));
        }
    }

    Mist::Shape Mist::getShape(MistDetail detail)
    {
        CORE_ASSERT(detail != MistDetail::NONE);
        return detail == MistDetail::FULL ? Shape{ 160, 90, 64, 8, 1 } : Shape{ 64, 48, 32, 8, 2 };
    }

    bool Mist::isWanted(const Fog& fog) const
    {
        CORE_ASSERT(range > 0.0f);
        return detail != MistDetail::NONE && (fog.visibility > 0.0f || !banks.empty());
    }

    bool Mist::isInReach(const MistBank& bank, Vector3 eye) const
    {
        CORE_ASSERT(range > 0.0f);
        // Patches can push its edge out by almost as much again
        const float wide = std::max({ bank.size.x, bank.size.y, bank.size.z }) * 1.8f;
        return distance(bank.place, eye) < range * TO_CORNER + wide;
    }

    bool Mist::isInReach(const Fog& fog, Vector3 eye) const
    {
        constexpr float TOO_LITTLE = 0.002f; // Of what's behind it, hidden
        CORE_ASSERT(fog.height > 0.0f);
        const float far = range * TO_CORNER;
        const float thickest = fog.visibility > 0.0f ? ALL_BUT_GONE / fog.visibility * std::exp(std::min((fog.floor + far - eye.y) / fog.height, 4.0f)) : 0.0f;
        CORE_ASSERT(thickest >= 0.0f);
        return thickest * far > TOO_LITTLE || std::any_of(banks.begin(), banks.end(), [this, eye](const MistBank& bank) { return isInReach(bank, eye); });
    }

    void Mist::freeTargets()
    {
        CORE_ASSERT(IsWindowReady());
        std::for_each(mCells.begin(), mCells.end(), freePictureTarget);
        freePictureTarget(mSmooth);
        freePictureTarget(mSum);
        mShape = {};
        mIsReady = false;
        mHasLast = false;
    }

    void Mist::unload()
    {
        freeTargets();
        if (mNoise.id != 0)
        {
            rlUnloadTexture(mNoise.id);
        }
        mNoise = {};
        mCellShader = {};
        mBlurShader = {};
        mSumShader = {};
        mHasFailed = false;
    }

    bool Mist::fit()
    {
        const Shape wanted = getShape(detail);
        CORE_ASSERT(wanted.slices % wanted.across == 0);
        if (mSum.id != 0 && mShape.width == wanted.width && mShape.slices == wanted.slices)
        {
            return true;
        }
        freeTargets();
        if (mNoise.id == 0)
        {
            mCellShader = Shader(shaders::PICTURE_VERT, shaders::MIST_LIGHT_FRAG);
            mBlurShader = Shader(shaders::PICTURE_VERT, shaders::MIST_BLUR_FRAG);
            mSumShader = Shader(shaders::PICTURE_VERT, shaders::MIST_SUM_FRAG);
            const std::vector<std::uint8_t> noise = cloudNoise::make();
            const int format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
            mNoise = { rlLoadTexture(noise.data(), cloudNoise::PICTURE, cloudNoise::PICTURE, format, 1), cloudNoise::PICTURE, cloudNoise::PICTURE, 1, format };
            SetTextureFilter(mNoise, TEXTURE_FILTER_BILINEAR);
            SetTextureWrap(mNoise, TEXTURE_WRAP_CLAMP);
        }
        mShape = wanted;
        const int width = wanted.width * wanted.across;
        const int height = wanted.height * (wanted.slices / wanted.across);
        std::generate(mCells.begin(), mCells.end(), [width, height]() { return makePictureTarget(width, height); });
        mSmooth = makePictureTarget(width * wanted.finer, height * wanted.finer);
        mSum = makePictureTarget(width, height);
        CORE_ASSERT(width > 0 && height > 0);
        const bool hasTargets = mCells[0].id != 0 && mCells[1].id != 0 && mSmooth.id != 0 && mSum.id != 0;
        return mNoise.id != 0 && hasTargets && mCellShader.isLoaded() && mBlurShader.isLoaded() && mSumShader.isLoaded();
    }

    void Mist::update(float dt, const Wind& wind)
    {
        constexpr float SLOWER = 0.72f; // The smaller ones fall behind, so the shapes change
        constexpr float RISE = 0.12f; // Metres a second
        CORE_ASSERT(dt >= 0.0f);
        const Vector3 blowing = wind.getSteady(wind.floor);
        const Vector3 moved = blowing * dt;
        const Vector3 smaller = moved * SLOWER + Vector3{ 0.0f, RISE * dt, 0.0f };
        mDrift = { mDrift[0] + moved.x, mDrift[1] + moved.y, mDrift[2] + moved.z };
        mSmallDrift = { mSmallDrift[0] + smaller.x, mSmallDrift[1] + smaller.y, mSmallDrift[2] + smaller.z };
        CORE_ASSERT(std::isfinite(mDrift[0] + mDrift[2]));
    }

    void Mist::moveOrigin(Vector3 by)
    {
        CORE_ASSERT(std::isfinite(length(by)));
        mDrift = { mDrift[0] - by.x, mDrift[1] - by.y, mDrift[2] - by.z };
        mSmallDrift = { mSmallDrift[0] - by.x, mSmallDrift[1] - by.y, mSmallDrift[2] - by.z };
        mNow.eye -= by;
        mLast.eye -= by;
        mView.position -= by;
        mView.head -= by;
        CORE_ASSERT(std::isfinite(mDrift[0] + mDrift[2]));
    }

    void Mist::place(const View& view)
    {
        const Matrix& seen = view.view;
        const Matrix& lens = view.projection;
        CORE_ASSERT(lens.m0 != 0.0f && lens.m5 != 0.0f);
        const Vector3 right = { seen.m0, seen.m4, seen.m8 };
        const Vector3 up = { seen.m1, seen.m5, seen.m9 };
        const Vector3 ahead = { -seen.m2, -seen.m6, -seen.m10 };
        mLast = mNow;
        const Vector3 across = right * lens.m0 - ahead * lens.m8;
        const Vector3 upward = up * lens.m5 - ahead * lens.m9;
        mNow.eye = view.position;
        mNow.across = { across.x, across.y, across.z, 1.0f / range };
        mNow.upward = { upward.x, upward.y, upward.z, (float)mShape.slices };
        mNow.ahead = { ahead.x, ahead.y, ahead.z, 1.0f };
        mCorner = ahead + right * ((lens.m8 - 1.0f) / lens.m0) + up * ((lens.m9 - 1.0f) / lens.m5);
        mRight = right * (2.0f / lens.m0);
        mUp = up * (2.0f / lens.m5);
        CORE_ASSERT(std::isfinite(length(mCorner)));
    }

    void Mist::watch(const std::vector<Light>& lights)
    {
        constexpr float STILL = 0.002f;
        mAreLampsMoving = mSeen.size() != lights.size();
        mSeen.resize(lights.size());
        for (std::size_t i = 0; i < lights.size(); i++)
        {
            const Light& lamp = lights[i];
            const Seen now = { lamp.position, lamp.direction, toLight(lamp.color, lamp.intensity) };
            const Seen& then = mSeen[i];
            const float change = distance(now.position, then.position) + distance(now.direction, then.direction) +
                                 distance(now.light, then.light) / std::max(length(now.light), 0.01f);
            mAreLampsMoving = mAreLampsMoving || (change > STILL && length(now.light) + length(then.light) > 0.0f);
            mSeen[i] = now;
        }
        CORE_ASSERT(mSeen.size() == lights.size());
    }

    bool Mist::begin(const View& view)
    {
        mIsReady = false;
        if (mHasFailed || view.projection.m0 == 0.0f || !CORE_ASSERT(range > 0.0f))
        {
            mHasLast = false;
            return false;
        }
        if (!fit())
        {
            TraceLog(LOG_WARNING, "LIGHTING: the graphics driver can't light mist, so fog stays even");
            freeTargets();
            mHasFailed = true;
            return false;
        }
        mView = view;
        place(view);
        mWhich = 1 - mWhich;
        mFrame = (mFrame + 1) % SHIFTS;
        uploadPlace(mCellShader, 1);
        uploadPatches();
        uploadBanks();
        // It can't be read while it's drawn into
        rlActiveTextureSlot(MIST_MAP_SLOT);
        rlDisableTexture();
        rlActiveTextureSlot(0);
        CORE_ASSERT(mSum.id != 0);
        return true;
    }

    void Mist::uploadPlace(Shader& shader, int finer) const
    {
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(mShape.across > 0 && finer > 0);
        const int down = mShape.slices / mShape.across;
        shader.set("mistAcross", mNow.across);
        shader.set("mistUpward", mNow.upward);
        shader.set("mistAhead", mNow.ahead);
        shader.set("mistTile", Vector4{ 1.0f / (float)(mShape.width * finer), 1.0f / (float)(mShape.height * finer), (float)mShape.across, (float)down });
        shader.set("mistEye", mNow.eye);
        shader.set("mistCorner", mCorner);
        shader.set("mistRight", mRight);
        shader.set("mistUp", mUp);
    }

    void Mist::uploadPatches()
    {
        constexpr float GOLDEN = 0.61803399f; // What's left after each lands furthest from those before
        const float finer = 1.0f / (std::max(patchSize, 0.5f) * PATCHES_ACROSS);
        CORE_ASSERT(patches >= 0.0f && patches <= 1.0f);
        CORE_ASSERT(forwards >= 0.0f && forwards < 1.0f);
        // Turned as the shader turns places, and only what's left past whole blocks
        const auto turn = [](const std::array<double, 3>& drift, double scale)
        {
            return std::array<double, 3>{ -(drift[0] * 0.96 + drift[2] * 0.28) * scale, -(drift[2] * 0.96 - drift[0] * 0.28) * scale,
                                          -(drift[1] * 1.9 + drift[0] * 0.17) * scale };
        };
        const std::array<double, 3> large = turn(mDrift, finer);
        const std::array<double, 3> small = turn(mSmallDrift, (double)finer * SMALLER);
        mCellShader.set("mistFiner", finer);
        mCellShader.set("mistDrift", Vector3{ wrap(large[0]), wrap(large[1]), wrap(large[2]) });
        mCellShader.set("mistSmallDrift", Vector3{ wrap(small[1]), wrap(small[0]), wrap(small[2]) });
        mCellShader.set("mistPatches", patches);
        mCellShader.set("mistLamps", lamps);
        mCellShader.set("mistForwards", forwards);
        mCellShader.set("mistSeed", wrap((double)mFrame * GOLDEN));
        mCellShader.set("mistShift", Vector2{ spread(mFrame + 1, 2), spread(mFrame + 1, 3) });
        mCellShader.set("lastAcross", mLast.across);
        const float kept = mAreLampsMoving ? KEPT_WHILE_MOVING : KEPT;
        mCellShader.set("lastUpward", mLast.upward);
        mCellShader.set("lastAhead", Vector4{ mLast.ahead.x, mLast.ahead.y, mLast.ahead.z, mHasLast ? kept : 0.0f });
        mCellShader.set("lastEye", mLast.eye);
    }

    void Mist::uploadBanks()
    {
        std::array<Vector4, MOST_BANKS> places{};
        std::array<Vector4, MOST_BANKS> sizes{};
        std::size_t count = 0;
        for (const MistBank& bank : banks)
        {
            CORE_ASSERT(bank.size.x > 0.0f && bank.size.y > 0.0f && bank.size.z > 0.0f);
            if (count < MOST_BANKS && isInReach(bank, mNow.eye))
            {
                places[count] = { bank.place.x, bank.place.y, bank.place.z, ALL_BUT_GONE / std::max(bank.visibility, 0.5f) };
                sizes[count] = { 1.0f / bank.size.x, 1.0f / bank.size.y, 1.0f / bank.size.z, 0.0f };
                count++;
            }
        }
        CORE_ASSERT(count <= MOST_BANKS);
        mCellShader.set("mistBankCount", (int)count);
        mCellShader.set("mistBankPlace", std::span<const Vector4>(places));
        mCellShader.set("mistBankSize", std::span<const Vector4>(sizes));
    }

    void Mist::fill(Shader& shader, const TargetHandle& to, const TextureHandle& from, const char* pFrom)
    {
        CORE_ASSERT(to.id != 0 && from.id != 0);
        CORE_ASSERT(to.texture.id != from.id);
        const Vector2 size = { (float)to.texture.width, (float)to.texture.height };
        BeginTextureMode(to);
        beginShader(shader);
        shader.set(pFrom, from);
        if (&shader == &mCellShader)
        {
            shader.set("cloudNoise", mNoise);
        }
        // What it's filled with isn't read, but places are counted in its size
        const Texture2D sized = { mNoise.id, to.texture.width, to.texture.height, 1, mNoise.format };
        fillWithPicture(sized, { 0.0f, 0.0f, size.x, size.y }, size);
        endShader();
        EndTextureMode();
    }

    void Mist::end()
    {
        CORE_ASSERT(mSum.id != 0);
        CORE_ASSERT(mWhich < mCells.size());
        rlDisableColorBlend();
        fill(mCellShader, mCells[mWhich], mCells[1 - mWhich].texture, "lastMap");
        uploadPlace(mSumShader, 1);
        fill(mSumShader, mSum, mCells[mWhich].texture, "mistCells");
        uploadPlace(mBlurShader, mShape.finer);
        mBlurShader.set("cellTile", Vector2{ 1.0f / (float)mShape.width, 1.0f / (float)mShape.height });
        fill(mBlurShader, mSmooth, mSum.texture, "mistSum");
        rlEnableColorBlend();
        mHasLast = true;
        mIsReady = true;
    }

    bool Mist::areFor(const View& view) const
    {
        constexpr float CLOSE = 0.2f; // Metres, which a headset's eyes are within
        if (!mIsReady)
        {
            return false;
        }
        CORE_ASSERT(mSum.id != 0);
        const float facing = view.view.m2 * mView.view.m2 + view.view.m6 * mView.view.m6 + view.view.m10 * mView.view.m10;
        return distance(view.head, mView.head) < CLOSE && facing > 0.99f;
    }

    void Mist::uploadNone(Shader& shader)
    {
        CORE_ASSERT(shader.isLoaded());
        shader.set("mistMap", MIST_MAP_SLOT); // Even so, as it can't share a slot with other kinds
        shader.set("mistAhead", Vector4{});
    }

    void Mist::upload(Shader& shader, const View& view) const
    {
        CORE_ASSERT(shader.isLoaded());
        if (!areFor(view))
        {
            uploadNone(shader);
            return;
        }
        shader.set("mistMap", MIST_MAP_SLOT);
        uploadPlace(shader, mShape.finer);
        rlActiveTextureSlot(MIST_MAP_SLOT);
        rlEnableTexture(mSmooth.texture.id);
        rlActiveTextureSlot(0);
        CORE_ASSERT(mSmooth.texture.id != 0);
    }
}
