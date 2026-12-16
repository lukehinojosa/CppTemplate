// What the ui library gives every fragment shader. Include it in your own to draw an element with: getCover() gives its
// crisp rounded shape, and place goes from 0 to 1 across and down it.
Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);

struct Spot
{
    float2 place : TEXCOORD0;
    float3 shape : TEXCOORD1; // How far it is past where the corner starts to curve, then the corner's radius, in pixels
    float kind : TEXCOORD2; // 0 for filled, more for a border this wide, less for a shadow this soft
    float4 color : TEXCOORD3;
};

static const float SHEEN = 1000.0;

// In pixels from the edge, and negative inside
float getDistance(Spot spot)
{
    const float2 beyond = max(spot.shape.xy, 0.0);
    return length(beyond) + min(max(spot.shape.x, spot.shape.y), 0.0) - spot.shape.z;
}

// How much of the pixel the shape covers
float getCover(Spot spot)
{
    const float away = getDistance(spot);
    const float cover = saturate(0.5 - away);
    if (spot.kind < 0.0)
    {
        return 1.0 - smoothstep(spot.kind, -spot.kind, away);
    }
    if (spot.kind > 0.0 && spot.kind < SHEEN)
    {
        return cover - saturate(0.5 - away - spot.kind);
    }
    return cover;
}
