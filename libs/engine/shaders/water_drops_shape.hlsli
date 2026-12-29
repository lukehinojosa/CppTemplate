// What drops look like, whichever way they're lit. Needs water_foam.hlsli.
struct DropInput
{
    float4 place : TEXCOORD0; // And how solid it is
    float4 shape : TEXCOORD1; // Where on the square, whether it's a clump, and its number
    float3 right : TEXCOORD2;
    float3 up : TEXCOORD3;
    float4 clipPosition : SV_Position;
};

struct DropShape
{
    float solid;
    float3 normal;
    bool isClump;
};

DropShape findShape(DropInput input, Texture2D foam, SamplerState foamSampler)
{
    const float2 at = input.shape.xy;
    const float from = dot(at, at);
    DropShape made;
    made.isClump = input.shape.z > 0.5;
    made.normal = normalize(input.right * at.x + input.up * at.y + cross(input.right, input.up) * sqrt(max(1.0 - from, 0.0)));
    made.solid = input.place.w * (1.0 - smoothstep(0.7, 1.0, from)) * lerp(0.5, 0.95, from); // Clearer in its middle
    if (made.isClump)
    {
        // Ragged, and coming apart as it goes
        const float number = input.shape.w;
        const float2 spot = float2(frac(number * 17.0), frac(number * 91.0)) + float2(at.x * cos(number * 6.0) - at.y * sin(number * 6.0), at.x * sin(number * 6.0) + at.y * cos(number * 6.0)) * 0.05;
        const float shows = foam.Sample(foamSampler, spot).r;
        const float has = (1.0 - from) * (0.35 + 0.65 * input.place.w);
        made.solid = smoothstep(shows - 0.15, shows + 0.55, has) * saturate((1.0 - from) * 1.5) * saturate(input.place.w * 1.4) * 0.7;
    }
    return made;
}
