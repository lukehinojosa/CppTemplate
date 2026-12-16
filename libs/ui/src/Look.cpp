#include "ui/Look.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

namespace ui
{
    namespace
    {
        unsigned char mixPart(unsigned char from, unsigned char to, float amount)
        {
            return (unsigned char)std::lround(engine::lerp((float)from, (float)to, amount));
        }

        Corners mix(const Corners& from, const Corners& to, float amount)
        {
            return { engine::lerp(from.topLeft, to.topLeft, amount), engine::lerp(from.topRight, to.topRight, amount),
                     engine::lerp(from.bottomRight, to.bottomRight, amount), engine::lerp(from.bottomLeft, to.bottomLeft, amount) };
        }
    }

    Color mix(Color from, Color to, float amount)
    {
        const float part = std::clamp(amount, 0.0f, 1.0f);
        CORE_ASSERT(std::isfinite(amount));
        // What can't be seen has no colour of its own to mix in
        const Color start = from.a == 0 ? Color{ to.r, to.g, to.b, 0 } : from;
        const Color end = to.a == 0 ? Color{ from.r, from.g, from.b, 0 } : to;
        return { mixPart(start.r, end.r, part), mixPart(start.g, end.g, part), mixPart(start.b, end.b, part), mixPart(start.a, end.a, part) };
    }

    Look mix(const Look& from, const Look& to, float amount)
    {
        CORE_ASSERT(std::isfinite(amount));
        CORE_ASSERT(from.scale > 0.0f && to.scale > 0.0f);
        if (amount <= 0.0f)
        {
            return from;
        }
        Look look;
        look.fill = mix(from.fill, to.fill, amount);
        look.fillEnd = mix(from.fillEnd, to.fillEnd, amount);
        look.fillAngle = engine::lerp(from.fillAngle, to.fillAngle, amount);
        look.corners = mix(from.corners, to.corners, amount);
        look.border = mix(from.border, to.border, amount);
        look.borderWidth = engine::lerp(from.borderWidth, to.borderWidth, amount);
        look.shadow = mix(from.shadow, to.shadow, amount);
        look.shadowSize = engine::lerp(from.shadowSize, to.shadowSize, amount);
        look.shadowShift = engine::lerp(from.shadowShift, to.shadowShift, amount);
        look.text = mix(from.text, to.text, amount);
        look.textEdge = mix(from.textEdge, to.textEdge, amount);
        look.textEdgeWidth = engine::lerp(from.textEdgeWidth, to.textEdgeWidth, amount);
        look.textShadow = mix(from.textShadow, to.textShadow, amount);
        look.textShadowShift = engine::lerp(from.textShadowShift, to.textShadowShift, amount);
        look.scale = engine::lerp(from.scale, to.scale, amount);
        look.shift = engine::lerp(from.shift, to.shift, amount);
        return look;
    }
}
