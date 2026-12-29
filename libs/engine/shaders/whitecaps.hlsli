// Tops of small waves that break in the wind. The same numbers as in Whitecaps.cpp. Needs whitecap_values.hlsli in the
// block of values before it.

// How steep small waves are at a place next to elsewhere, as gusts go over the water
float findGusty(float2 blows)
{
    return capWind > 0.0 ? sqrt((0.0006 + 0.00512 * length(blows)) / (0.0006 + 0.00512 * 4.0)) * capWind : 1.0;
}

float3 hashCap(float3 at)
{
    at = frac(at * float3(0.1031, 0.1030, 0.0973));
    at += dot(at, at.yxz + 33.33);
    return frac((at.xxy + at.yxx) * at.zyx);
}

// One in each square of so many metres, or none, that breaks, leaves foam behind and fades, each in its own time
float findCap(float2 place, float2 way, float share, float wide, float lasts, float kind)
{
    const float around = 1024.0 / wide;
    const float2 at = place / wide;
    const float2 square = floor(at);
    const float2 counted = square - around * floor(square / around);
    const float when = capMoves.z / lasts + hashCap(float3(counted, kind)).x;
    const float age = frac(when);
    const float3 chance = hashCap(float3(counted, kind + 7.0 + fmod(floor(when), 1024.0 / lasts)));
    const float3 looks = hashCap(chance * 91.0 + kind);
    const float strength = saturate((share - chance.z) / (0.3 * share + 0.02)) * lerp(0.8, 1.0, looks.z);
    const float size = lerp(0.45, 1.0, looks.x);
    const float tilt = looks.y - 0.5;
    const float2 ahead = normalize(way + float2(-way.y, way.x) * tilt);
    const float2 away = (at - square - 0.5 - (chance.xy - 0.5) * 0.35) * wide;
    const float aside = dot(away, float2(-ahead.y, ahead.x)) / (0.32 * wide * size);
    const float reach = 0.36 * wide * size * (1.0 - exp(-age * 6.0));
    const float along = dot(away, ahead) + wide * size * (0.16 + 0.1 * aside * tilt + 0.05 * aside * aside);
    const float soft = 0.1 * wide * size;
    // It's thickest where it breaks, and thins out towards where it began
    const float body = saturate((reach - along) / (soft * 0.4)) * saturate(along / soft + 0.5) * lerp(0.5, 1.0, saturate(along / max(reach, 0.01)));
    return strength * body * saturate(2.5 * (1.0 - abs(aside))) * saturate(age * 14.0) * 1.5 * (1.0 - age);
}

// How much foam they leave at a place, and then the share of all of it that's white where they're too small to be seen one by one.
// The picture is the one of foam, which makes them ragged.
float2 findCaps(Texture2D picture, SamplerState pictureSampler, float2 place, float2 blows, float deep)
{
    const float2 across = ddx(place);
    const float2 down = ddy(place);
    const float speed = length(blows);
    const float cover = min(3.84e-6 * pow(max(speed, 0.01), 3.41), 0.22) * capMoves.w * smoothstep(0.3, 1.5, deep);
    const float2 way = blows / max(speed, 0.01);
    const float2 blown = place - capMoves.xy;
    const float share = saturate(cover / 0.07);
    const float isFar = saturate(sqrt(length(across) * length(down)) * 1.6 - 0.4);
    float amount = 0.0;
    const bool isAny = capWind > 0.0 && cover >= 0.0003;
    if (isAny && isFar < 1.0)
    {
        const float4 large = picture.SampleGrad(pictureSampler, blown * 0.13, across * 0.13, down * 0.13);
        const float4 small = picture.SampleGrad(pictureSampler, blown.yx * 0.41 + 0.3, across.yx * 0.41, down.yx * 0.41);
        const float2 ragged = (float2(large.r, small.r) - 0.42) * 0.6 + (float2(small.r, large.r) - 0.42) * float2(0.3, -0.3);
        const float2 turned = float2(blown.x * 0.8 - blown.y * 0.6, blown.x * 0.6 + blown.y * 0.8);
        const float2 wayTurned = float2(way.x * 0.8 - way.y * 0.6, way.x * 0.6 + way.y * 0.8);
        amount = findCap(blown + ragged, way, share, 4.0, 4.0, 1.0);
        amount = max(amount, findCap(turned + ragged * 0.8, wayTurned, share, 3.2, 3.2, 2.0));
        amount = max(amount, findCap(blown + 1.7 + ragged * 1.6, way, share * share, 8.0, 6.4, 3.0)); // Large ones only when it blows hard
        // Hard wind draws old foam out into long lines
        const float2 lines = float2(dot(blown, capLines.xy) * 0.04, dot(blown, float2(-capLines.y, capLines.x)) * 0.33 + (large.r - 0.42) * 0.25);
        const float2 linesAcross = float2(dot(across, capLines.xy) * 0.04, dot(across, float2(-capLines.y, capLines.x)) * 0.33);
        const float2 linesDown = float2(dot(down, capLines.xy) * 0.04, dot(down, float2(-capLines.y, capLines.x)) * 0.33);
        const float drawn = picture.SampleGrad(pictureSampler, lines, linesAcross, linesDown).r;
        amount = max(amount, saturate((capCover * capMoves.w * saturate(cover * 100.0) - 0.02) * 12.0) * saturate(drawn * 2.2 - 0.75) * 0.8);
    }
    return float2(amount * (1.0 - isFar), isAny ? cover * isFar * 1.5 : 0.0); // More of them show from the side, as they're on top of waves
}
