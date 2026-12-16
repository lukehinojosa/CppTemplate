#include "engine/BakedLight.h"

#include <algorithm>
#include <cmath>
#include <cstring>

#include <raylib.h>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int MOST_PLACES = 1 << 20;

        // How the file starts
        struct Header
        {
            std::array<char, 4> name{};
            float range = 0.0f;
            std::array<float, 3> start{};
            std::array<float, 3> step{};
            std::array<int, 3> counts{};
        };

        [[nodiscard]] bool isWhole(const Header& header, std::size_t bytes)
        {
            const bool isOurs = std::memcmp(header.name.data(), "LGT1", header.name.size()) == 0;
            if (!isOurs || !std::isfinite(header.range) || header.range <= 0.0f)
            {
                return false;
            }
            std::size_t places = 1;
            for (std::size_t i = 0; i < header.counts.size(); i++)
            {
                if (header.counts[i] < 1 || header.counts[i] > MOST_PLACES || !(header.step[i] > 0.0f) || !std::isfinite(header.start[i]))
                {
                    return false;
                }
                places *= (std::size_t)header.counts[i];
                if (places > (std::size_t)MOST_PLACES)
                {
                    return false;
                }
            }
            CORE_ASSERT(places > 0);
            return bytes == sizeof(Header) + places * sizeof(LightCube);
        }

        LightCube blend(const LightCube& a, const LightCube& b, float part)
        {
            CORE_ASSERT(part >= 0.0f && part <= 1.0f);
            LightCube blended;
            std::transform(a.begin(), a.end(), b.begin(), blended.begin(), [part](Vector3 from, Vector3 to) { return lerp(from, to, part); });
            CORE_ASSERT(std::isfinite(blended[0].x));
            return blended;
        }
    }

    void BakedLight::unload()
    {
        mUnfinished = Image();
        mPicture = Texture();
        mCubes.clear();
        CORE_ASSERT(!isLoaded());
    }

    bool BakedLight::readCubes(const std::string& path)
    {
        int size = 0;
        unsigned char* pBytes = LoadFileData(path.c_str(), &size);
        if (pBytes == nullptr || !CORE_ASSERT(size >= 0))
        {
            return false;
        }
        Header header;
        const std::size_t bytes = (std::size_t)size;
        if (bytes >= sizeof(Header))
        {
            std::memcpy(&header, pBytes, sizeof(Header));
        }
        const bool isGood = isWhole(header, bytes);
        if (isGood)
        {
            mRange = header.range;
            mStart = { header.start[0], header.start[1], header.start[2] };
            mStep = { header.step[0], header.step[1], header.step[2] };
            mCounts = header.counts;
            mCubes.resize((bytes - sizeof(Header)) / sizeof(LightCube));
            std::memcpy(mCubes.data(), pBytes + sizeof(Header), mCubes.size() * sizeof(LightCube));
        }
        UnloadFileData(pBytes);
        CORE_ASSERT(isGood == isLoaded());
        return isGood;
    }

    bool BakedLight::load(const std::string& levelPath)
    {
        return read(levelPath) && finish() && isLoaded();
    }

    bool BakedLight::read(const std::string& levelPath)
    {
        unload();
        const std::string start = levelPath.substr(0, levelPath.find_last_of('.')) + ".light";
        CORE_ASSERT(start.size() > 6);
        if (!FileExists((start + ".bin").c_str()))
        {
            return false;
        }
        if (!readCubes(start + ".bin"))
        {
            TraceLog(LOG_WARNING, "LEVEL: %s.bin isn't whole, so bake the light again", start.c_str());
            return false;
        }
        if (!IsWindowReady())
        {
            return true;
        }
        mUnfinished = Image(start + ".png");
        if (mUnfinished.isEmpty())
        {
            unload();
        }
        return isLoaded();
    }

    bool BakedLight::finish()
    {
        if (mUnfinished.isEmpty())
        {
            return true;
        }
        mPicture = Texture(mUnfinished);
        mUnfinished = Image();
        if (!CORE_ASSERT(mPicture.isLoaded()))
        {
            unload();
            return true;
        }
        mPicture.setSmoothing(Smoothing::SMOOTH);
        mPicture.setRepeating(false);
        CORE_ASSERT(isLoaded());
        return true;
    }

    const LightCube& BakedLight::getCube(int x, int y, int z) const
    {
        CORE_ASSERT(x >= 0 && y >= 0 && z >= 0);
        const std::size_t index = ((std::size_t)y * (std::size_t)mCounts[2] + (std::size_t)z) * (std::size_t)mCounts[0] + (std::size_t)x;
        CORE_ASSERT(index < mCubes.size());
        return mCubes[index];
    }

    LightCube BakedLight::measure(Vector3 place) const
    {
        if (!CORE_ASSERT(isLoaded()) || !CORE_ASSERT(std::isfinite(place.x + place.y + place.z)))
        {
            return {};
        }
        const std::array<float, 3> steps = { (place.x - mStart.x) / mStep.x, (place.y - mStart.y) / mStep.y, (place.z - mStart.z) / mStep.z };
        std::array<int, 3> low{};
        std::array<int, 3> high{};
        std::array<float, 3> part{};
        for (std::size_t i = 0; i < steps.size(); i++)
        {
            const float at = std::clamp(steps[i], 0.0f, (float)(mCounts[i] - 1));
            low[i] = (int)at;
            high[i] = std::min(low[i] + 1, mCounts[i] - 1);
            part[i] = at - (float)low[i];
        }
        const auto alongX = [this, &low, &high, &part](int y, int z) { return blend(getCube(low[0], y, z), getCube(high[0], y, z), part[0]); };
        const LightCube bottom = blend(alongX(low[1], low[2]), alongX(low[1], high[2]), part[2]);
        const LightCube top = blend(alongX(high[1], low[2]), alongX(high[1], high[2]), part[2]);
        return blend(bottom, top, part[1]);
    }
}
