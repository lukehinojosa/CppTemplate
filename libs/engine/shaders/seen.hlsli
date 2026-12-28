// Which of the things that face the eye can be seen. Needs toPicture and margin in the block of values before it.
static const float TOO_NEAR = 0.15; // As in EffectDrawing.cpp

bool isInside(float3 place, float around)
{
    const float4 at = mul(float4(place, 1.0), toPicture);
    return at.w > -around && all(abs(at.xy) < abs(at.w) + margin * around);
}

// For sorting the furthest first, and those that aren't seen after them all
uint2 makeKey(bool isSeen, float away, uint number)
{
    return uint2(isSeen ? ~asuint(max(away, 1e-6)) : 0xffffffffu, number);
}
