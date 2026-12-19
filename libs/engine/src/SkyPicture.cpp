#include "engine/SkyPicture.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <iterator>
#include <numbers>
#include <span>
#include <utility>

#include <raylib.h>
#include <rlgl.h>

#include "HdrFile.h"
#include "core/Assert.h"
#include "engine/Texture.h"

namespace engine
{
    namespace
    {
        constexpr int SMALL_WIDTH = 64;
        constexpr int SMALL_HEIGHT = 32;
        constexpr float PI_ONCE = std::numbers::pi_v<float>;
        constexpr float MOST_LIGHT = 8.0f; // Anything brighter is the sun, the same number as in sky.frag.hlsl
        constexpr float SUN_AT_LEAST = 30.0f; // How bright a picture's brightest has to be to have one

        float getLuminance(Vector3 light)
        {
            return dot(light, Vector3{ 0.2126f, 0.7152f, 0.0722f });
        }

        Vector3 limit(Vector3 light)
        {
            return { std::min(light.x, MOST_LIGHT), std::min(light.y, MOST_LIGHT), std::min(light.z, MOST_LIGHT) };
        }

        // Which way a place in the picture is, from 0 to 1 across and down
        Vector3 toDirection(float across, float down)
        {
            const float turn = (across - 0.5f) * 2.0f * PI_ONCE;
            const float fall = down * PI_ONCE;
            CORE_ASSERT(down >= 0.0f && down <= 1.0f);
            return { std::sin(fall) * std::sin(turn), std::cos(fall), -std::sin(fall) * std::cos(turn) };
        }

        // The short kind of number that graphics cards keep bright colours in
        std::uint16_t toHalf(float value)
        {
            constexpr float MOST = 65000.0f;
            constexpr float LEAST = 0.0000611f;
            const float kept = std::min(value, MOST);
            if (!(kept >= LEAST))
            {
                return 0;
            }
            const std::uint32_t bits = std::bit_cast<std::uint32_t>(kept);
            return (std::uint16_t)((bits >> 13) - (112u << 10));
        }
    }

    SkyPicture::~SkyPicture()
    {
        unload();
    }

    void SkyPicture::unload()
    {
        if (mPicture.id != 0 && IsWindowReady())
        {
            rlUnloadTexture(mPicture.id);
        }
        mPicture = {};
        mPixels.clear();
        mSmall.clear();
        mSun = { .intensity = 0.0f };
        CORE_ASSERT(!isLoaded());
    }

    bool SkyPicture::load(const std::string& path)
    {
        return read(path) && finish();
    }

    bool SkyPicture::read(const std::string& path)
    {
        unload();
        int size = 0;
        unsigned char* pBytes = LoadFileData(path.c_str(), &size);
        if (pBytes == nullptr || !CORE_ASSERT(size >= 0))
        {
            return false;
        }
        HdrPicture picture;
        const bool isHdr = readHdr(std::span<const unsigned char>(pBytes, (std::size_t)size), picture);
        UnloadFileData(pBytes);
        if (!isHdr)
        {
            const Image image(path);
            picture = { image.getWidth(), image.getHeight(), {} };
            picture.pixels.reserve(image.getPixels().size());
            std::transform(image.getPixels().begin(), image.getPixels().end(), std::back_inserter(picture.pixels), [](Color color) { return toLight(color); });
        }
        if (picture.pixels.empty())
        {
            TraceLog(LOG_WARNING, "SKY: %s isn't a picture that can be read", path.c_str());
            return false;
        }
        mWidth = picture.width;
        mHeight = picture.height;
        mPixels = std::move(picture.pixels);
        findSun();
        shrink();
        CORE_ASSERT(isLoaded());
        return true;
    }

    void SkyPicture::shrink()
    {
        CORE_ASSERT(mPixels.size() == (std::size_t)mWidth * (std::size_t)mHeight);
        std::vector<float> counts((std::size_t)SMALL_WIDTH * (std::size_t)SMALL_HEIGHT, 0.0f);
        mSmall.assign(counts.size(), Vector3{});
        for (int y = 0; y < mHeight; y++)
        {
            for (int x = 0; x < mWidth; x++)
            {
                const std::size_t small = (std::size_t)(y * SMALL_HEIGHT / mHeight) * (std::size_t)SMALL_WIDTH + (std::size_t)(x * SMALL_WIDTH / mWidth);
                mSmall[small] += limit(mPixels[(std::size_t)y * (std::size_t)mWidth + (std::size_t)x]);
                counts[small] += 1.0f;
            }
        }
        for (std::size_t i = 0; i < mSmall.size(); i++)
        {
            // Pictures smaller than this leave gaps, which take after the one before
            mSmall[i] = counts[i] > 0.0f ? mSmall[i] / counts[i] : (i > 0 ? mSmall[i - 1] : Vector3{});
        }
        CORE_ASSERT(std::isfinite(mSmall.front().x + mSmall.back().x));
    }

    void SkyPicture::findSun()
    {
        CORE_ASSERT(!mPixels.empty());
        const auto brightest = std::max_element(mPixels.begin(), mPixels.end(), [](Vector3 a, Vector3 b) { return getLuminance(a) < getLuminance(b); });
        if (getLuminance(*brightest) < SUN_AT_LEAST)
        {
            return;
        }
        const auto toPlace = [this](std::size_t i)
        {
            const std::size_t width = (std::size_t)mWidth;
            const std::size_t row = i / width;
            return toDirection(((float)(i % width) + 0.5f) / (float)mWidth, ((float)row + 0.5f) / (float)mHeight);
        };
        const Vector3 middle = toPlace((std::size_t)(brightest - mPixels.begin()));
        Vector3 direction{};
        Vector3 total{};
        const float each = 2.0f * PI_ONCE * PI_ONCE / ((float)mWidth * (float)mHeight); // How much of everywhere a pixel at the horizon is
        for (std::size_t i = 0; i < mPixels.size(); i++)
        {
            const Vector3 light = mPixels[i] - limit(mPixels[i]);
            const Vector3 place = light.x + light.y + light.z > 0.0f ? toPlace(i) : Vector3{};
            // Only what's near it, as other things can be bright too
            if (dot(place, middle) > 0.97f)
            {
                const float size = each * std::sqrt(std::max(1.0f - place.y * place.y, 0.0f));
                direction += place * (getLuminance(light) * size);
                total += light * (size / PI_ONCE);
            }
        }
        const float most = std::max({ total.x, total.y, total.z });
        if (most <= 0.0f || !CORE_ASSERT(length(direction) > 0.0f))
        {
            return;
        }
        const auto toShown = [most](float light) { return (unsigned char)(std::pow(light / most, 1.0f / 2.2f) * 255.0f); };
        mSun.direction = normalize(direction);
        mSun.color = { toShown(total.x), toShown(total.y), toShown(total.z), 255 };
        mSun.intensity = most;
    }

    bool SkyPicture::finish()
    {
        if (mPixels.empty() || !IsWindowReady())
        {
            return isLoaded();
        }
        constexpr std::size_t PARTS = 4;
        constexpr std::uint16_t ONE = 0x3C00;
        std::vector<std::uint16_t> halves;
        halves.reserve(mPixels.size() * PARTS);
        for (const Vector3 light : mPixels)
        {
            halves.insert(halves.end(), { toHalf(light.x), toHalf(light.y), toHalf(light.z), ONE });
        }
        mPixels = {};
        const int format = PIXELFORMAT_UNCOMPRESSED_R16G16B16A16;
        mPicture = { rlLoadTexture(halves.data(), mWidth, mHeight, format, 1), mWidth, mHeight, 1, format };
        if (mPicture.id == 0)
        {
            TraceLog(LOG_WARNING, "SKY: the graphics driver can't keep bright pictures, or not one this large");
            unload();
            return false;
        }
        SetTextureFilter(mPicture, TEXTURE_FILTER_BILINEAR);
        rlTextureParameters(mPicture.id, RL_TEXTURE_WRAP_S, RL_TEXTURE_WRAP_REPEAT);
        rlTextureParameters(mPicture.id, RL_TEXTURE_WRAP_T, RL_TEXTURE_WRAP_CLAMP);
        CORE_ASSERT(isLoaded());
        return true;
    }

    Vector3 SkyPicture::look(Vector3 direction) const
    {
        if (!CORE_ASSERT(isLoaded()) || !CORE_ASSERT(length(direction) > 0.0f))
        {
            return {};
        }
        const Vector3 way = normalize(direction);
        const float across = std::atan2(way.x, -way.z) / (2.0f * PI_ONCE) + 0.5f;
        const float down = std::acos(std::clamp(way.y, -1.0f, 1.0f)) / PI_ONCE;
        const int x = std::clamp((int)(across * (float)SMALL_WIDTH), 0, SMALL_WIDTH - 1);
        const int y = std::clamp((int)(down * (float)SMALL_HEIGHT), 0, SMALL_HEIGHT - 1);
        return mSmall[(std::size_t)y * (std::size_t)SMALL_WIDTH + (std::size_t)x];
    }
}
