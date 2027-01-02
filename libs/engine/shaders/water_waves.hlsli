// The water's surface as both its sides are drawn: what the corners tell, and its small waves. Needs water_foam_look.hlsli and
// water_see.hlsli.
struct Input
{
    float4 place : TEXCOORD0; // And how deep it is there
    float3 normal : TEXCOORD1;
    float4 look : TEXCOORD2; // How little foam there is, then which way it flows, and how much of it is seen
    float4 drift : TEXCOORD3; // How far its water has come, since two moments
    float4 clipPosition : SV_Position;
    bool isFront : SV_IsFrontFace;
};

static const float SMOOTHEST = 0.0025; // Even where there are no waves
static const float ROUGHEST = 0.35; // Far off, where all waves are smaller than a pixel
static const float MOST_FLOW = 4.0; // Metres a second, the same as in water_corner.hlsli

// Slopes of the small waves and their squares, at three sizes so that repeats don't show
float4 readRipplesAt(float2 place)
{
    const float2 turned = float2(place.x * 0.79 - place.y * 0.613, place.x * 0.613 + place.y * 0.79);
    const float4 small = texture2.Sample(texture2Sampler, place / RIPPLES_WIDE);
    const float4 large = texture2.Sample(texture2Sampler, turned / (RIPPLES_WIDE * 3.7) + 0.37);
    const float2 back = float2(large.x * 0.79 + large.y * 0.613, large.y * 0.79 - large.x * 0.613);
    const float2 aside = float2(place.x * 0.36 + place.y * 0.933, place.y * 0.36 - place.x * 0.933);
    const float4 tiny = texture2.Sample(texture2Sampler, aside * 3.1 / RIPPLES_WIDE + 0.61);
    const float2 round = float2(tiny.x * 0.36 - tiny.y * 0.933, tiny.y * 0.36 + tiny.x * 0.933);
    return float4(small.xy + back * 0.8 + round * 0.6, small.zw + large.zw * 0.64 + tiny.zw * 0.36);
}

// They're carried along by the water, for a moment at a time as they would be pulled out of shape
float4 readRipples(float2 place, float4 drift)
{
    const float share = abs(frac(waterTurn) * 2.0 - 1.0);
    const float2 first = place - drift.xy + floor(waterTurn) * float2(0.73, 1.31);
    const float2 second = place - drift.zw + floor(waterTurn + 0.5) * float2(0.73, 1.31) + float2(1.1, 0.4);
    // Fainter where they're pulled long, or they'd be ribs
    return readRipplesAt(first) * ((1.0 - share) * (0.2 + 0.8 * findCalm(place, first))) + readRipplesAt(second) * (share * (0.2 + 0.8 * findCalm(place, second)));
}

// Whether it's water_below.frag.hlsl that draws it, which it does wherever the surface is seen from under water. The side of the
// triangle says so, as the smoothed slopes of a steep wave don't know which one that is.
bool isFromBelow(Input input)
{
    return insideNearest > 0.0 && !input.isFront;
}
