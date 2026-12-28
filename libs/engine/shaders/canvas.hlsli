// For a picture that a ComputeShader in a scene paints on the Shape beside it. Write work(), which says what's kept of each
// pixel and is done 60 times a second, and show(), which says what colour it then has. at is counted from the top left.
float4 work(int2 at);
float4 show(int2 at);

Texture2D before : register(t0, space0);
SamplerState beforeSampler : register(s0, space0);
[[vk::image_format("rgba16f")]] RWTexture2D<float4> after : register(u0, space1);
[[vk::image_format("rgba8")]] RWTexture2D<float4> shown : register(u1, space1);

// What was kept of any of them: a step ago in work(), and just now in show(). Past an edge it goes on at the other side, and
// the first time there's nothing.
float4 get(int2 at)
{
    return turn == 0 && isShowing == 0 ? 0.0 : before.SampleLevel(beforeSampler, frac((float2(at) + 0.5) / size), 0.0);
}

// From 0 to 1, and always the same for the same two
float random(int2 at, uint which)
{
    uint mixed = (uint(at.x) * 747796405u + uint(at.y) * 2654435769u + which * 1103515245u) ^ 2891336453u;
    mixed = ((mixed >> ((mixed >> 28u) + 4u)) ^ mixed) * 277803737u;
    mixed = (mixed >> 22u) ^ mixed;
    mixed = mixed * 747796405u + 2891336453u;
    return float((mixed ^ (mixed >> 15u)) >> 8u) / 16777216.0;
}

[numthreads(8, 8, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    if (any(float2(id.xy) >= size))
    {
        return;
    }
    if (isShowing != 0)
    {
        shown[id.xy] = float4(saturate(show(int2(id.xy)).rgb), 1.0);
    }
    else
    {
        after[id.xy] = work(int2(id.xy));
    }
}
