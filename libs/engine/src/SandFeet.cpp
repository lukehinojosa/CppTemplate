#include "engine/SandFeet.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <string_view>

#include <core/Assert.h>

#include "engine/Skeleton.h"

namespace engine
{
    namespace
    {
        constexpr float DRY = 0.028f; // How far in someone treads, in metres
        constexpr float DAMP = 0.014f;
        constexpr float HEEL = 0.15f; // Half as wide, next to its length
        constexpr float BALL = 0.19f;

        // How deep it is at a place, from 0 beside it to 1, with the length of the foot as 1
        float findPrint(float along, float across)
        {
            constexpr float ARCH = 0.65f;
            const float heelAt = -0.5f + HEEL;
            const float ballAt = 0.5f - BALL;
            const float part = std::clamp((along - heelAt) / (ballAt - heelAt), 0.0f, 1.0f);
            const float middle = 1.0f - std::abs(part * 2.0f - 1.0f);
            const float wide = HEEL + (BALL - HEEL) * part - middle * 0.05f;
            const float out = std::hypot(along - (heelAt + (ballAt - heelAt) * part), across);
            CORE_ASSERT(wide > 0.0f);
            return out < wide ? 1.0f - (1.0f - ARCH) * middle : 0.0f;
        }
    }

    void pressSole(LooseSand& sand, const Sole& sole)
    {
        CORE_ASSERT(sole.length > 0.0f);
        CORE_ASSERT(std::isfinite(sole.middle.x + sole.middle.y));
        const Vector2 ahead = length(sole.ahead) > 0.0f ? normalize(sole.ahead) : Vector2{ 0.0f, 1.0f };
        const float level = sand.getHeightAt(sole.middle.x, sole.middle.y);
        const float damp = sand.getDamp(sand.findPoint(sole.middle.x, sole.middle.y));
        const float deep = std::lerp(DRY, DAMP, damp) * sole.deep;
        const float reach = sole.length * 0.6f;
        const GroundPoint low = sand.findPoint(sole.middle.x - reach, sole.middle.y - reach);
        const GroundPoint high = sand.findPoint(sole.middle.x + reach, sole.middle.y + reach);
        for (const bool isCovering : { true, false }) // All of it first, or it'd push some under itself
        {
            for (int z = low.z; z <= high.z; z++)
            {
                for (int x = low.x; x <= high.x; x++)
                {
                    const Vector2 out = Vector2{ (float)x, (float)z } * sand.getCell() - sole.middle;
                    const float across = out.x * ahead.y - out.y * ahead.x;
                    const float print = findPrint(dot(out, ahead) / sole.length, across / sole.length);
                    if (print <= 0.0f)
                    {
                        continue;
                    }
                    const Vector2 aside = Vector2{ ahead.y, -ahead.x } * (across >= 0.0f ? 1.0f : -1.0f) - ahead * 0.3f;
                    isCovering ? sand.cover({ x, z }, level - deep * print) : (void)sand.pushOut({ x, z }, aside);
                }
            }
        }
    }

    void pressHollow(LooseSand& sand, Vector2 middle, float radius, float depth)
    {
        CORE_ASSERT(radius > 0.0f);
        CORE_ASSERT(depth >= 0.0f);
        const float level = sand.getHeightAt(middle.x, middle.y);
        const GroundPoint low = sand.findPoint(middle.x - radius, middle.y - radius);
        const GroundPoint high = sand.findPoint(middle.x + radius, middle.y + radius);
        for (const bool isCovering : { true, false })
        {
            for (int z = low.z; z <= high.z; z++)
            {
                for (int x = low.x; x <= high.x; x++)
                {
                    const Vector2 out = Vector2{ (float)x, (float)z } * sand.getCell() - middle;
                    const float share = 1.0f - dot(out, out) / (radius * radius);
                    if (share > 0.0f)
                    {
                        isCovering ? sand.cover({ x, z }, level - depth * share) : (void)sand.pushOut({ x, z }, out);
                    }
                }
            }
        }
    }

    std::vector<int> findFeet(const Skeleton& skeleton)
    {
        std::vector<int> feet;
        const auto makeLow = [](const std::string& name)
        {
            std::string low(name.size(), ' ');
            std::transform(name.begin(), name.end(), low.begin(), [](char letter) { return (char)std::tolower((unsigned char)letter); });
            return low;
        };
        const auto isFoot = [](std::string_view name) { return name.find("foot") != std::string_view::npos || name.find("ankle") != std::string_view::npos; };
        for (int i = 0; i < skeleton.getBoneCount(); i++)
        {
            const std::string name = makeLow(skeleton.getBoneName(i));
            const int parent = skeleton.getParent(i);
            const bool isHelper = name.find("ik") != std::string::npos || name.find("pole") != std::string::npos || name.find("end") != std::string::npos;
            const bool isInFoot = parent >= 0 && isFoot(makeLow(skeleton.getBoneName(parent)));
            if (isFoot(name) && !isHelper && !isInFoot)
            {
                feet.push_back(i);
            }
        }
        CORE_ASSERT((int)feet.size() <= skeleton.getBoneCount());
        return feet;
    }
}
