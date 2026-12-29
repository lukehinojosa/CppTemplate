// How foam looks at a spot. Needs water_foam.hlsli.
struct Foam
{
    float cover; // How much of what's under it is hidden
    float thick; // From 0 to 1, with its bubbles
    float2 slope;
};

// From 1 where a picture lies as it was made to 0 where it's pulled far longer one way than the other
float findCalm(float2 place, float2 at)
{
    const float2 across = ddx(place);
    const float2 down = ddy(place);
    const float area = across.x * down.y - across.y * down.x;
    const float2 first = (ddx(at) * down.y - ddy(at) * across.y) / (abs(area) > 1e-12 ? area : 1e-12);
    const float2 second = (ddy(at) * across.x - ddx(at) * down.x) / (abs(area) > 1e-12 ? area : 1e-12);
    const float even = 2.0 * abs(first.x * second.y - first.y * second.x) / max(dot(first, first) + dot(second, second), 1e-6);
    return smoothstep(0.25, 0.75, even);
}

Foam findFoam(Texture2D picture, SamplerState pictureSampler, float2 place, float4 drift, float turn, float amount)
{
    // Two of them as they were carried along, each fading out before it starts over
    const float share = abs(frac(turn) * 2.0 - 1.0);
    const float2 first = (place - drift.xy + floor(turn) * float2(0.37, 0.71)) / FOAM_WIDE;
    const float2 second = (place - drift.zw + floor(turn + 0.5) * float2(0.59, 0.23) + 0.8) / FOAM_WIDE;
    const float4 one = picture.Sample(pictureSampler, first);
    const float4 other = picture.Sample(pictureSampler, second);
    // Blending evens them out, which is made up for
    const float even = rsqrt(share * share + (1.0 - share) * (1.0 - share));
    const float shows = FOAM_MIDDLE + (lerp(one.r, other.r, share) - FOAM_MIDDLE) * even;
    float4 bubbles = lerp(one, other, share > 0.5 ? 1.0 : 0.0);
    bubbles = lerp(float4(0.0, 0.6, 0.5, 0.5), bubbles, share > 0.5 ? findCalm(place, second) : findCalm(place, first));
    // Uneven over metres too, or its repeats would show
    const float patchy = picture.Sample(pictureSampler, float2(place.x * 0.8 - place.y * 0.6, place.x * 0.6 + place.y * 0.8) * 0.137).r;
    const float has = amount * lerp(1.0, 0.45 + 1.3 * patchy, saturate(1.6 - amount)) + 0.06 * saturate(amount * 2.0);
    const float pixel = max(length(ddx(place)), length(ddy(place)));
    const float sharp = lerp(0.22, 0.12, saturate(amount)) + 0.4 * saturate(pixel * 12.0);
    Foam foam;
    foam.cover = smoothstep(shows, shows + sharp * 2.0, has) * saturate(amount * 6.0 - 0.2);
    foam.thick = saturate((has - shows) * 1.0 + 0.2) * lerp(0.7, 1.0, bubbles.g);
    foam.slope = (bubbles.ba * 2.0 - 1.0) * (1.0 - foam.thick * 0.4);
    // The last of it is single bubbles
    foam.cover *= lerp(bubbles.g > 0.15 ? 1.0 : 0.35, 1.0, saturate(foam.thick * 2.0 + pixel * 300.0));
    return foam;
}
