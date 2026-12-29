// Small things that drift about in water, around the eye wherever it goes
cbuffer Uniforms : register(b0, space1)
{
    float4x4 mvp;
    float3 eye;
    float wide; // Metres of water that they fill each way, which goes around with the eye
    float3 drifted; // Metres that the water has come
    float level; // How high its surface is
    float3 takes; // How much of each colour a metre of it takes
    float pixel; // How wide one is, a metre away
    float3 right;
    float seconds;
    float3 up;
    float spare;
};

struct Input
{
    [[vk::location(0)]] float4 place : POSITION; // From 0 to 1, and a number of its own
    uint corner : SV_VertexID;
};

struct Output
{
    float2 across : TEXCOORD0;
    float4 look : TEXCOORD1; // How much of each colour gets here, and how solid it is
    float4 clipPosition : SV_Position;
};

Output main(Input input)
{
    static const float2 CORNERS[6] = { float2(-1, 1), float2(-1, -1), float2(1, -1), float2(-1, 1), float2(1, -1), float2(1, 1) };
    const float number = input.place.w;
    const float3 sways = 0.03 * float3(sin(seconds * (0.3 + number) + number * 40.0), sin(seconds * (0.4 + 0.5 * number) + number * 90.0), cos(seconds * (0.35 + number) + number * 60.0));
    const float3 from = input.place.xyz + (drifted + sways - eye) / wide;
    const float3 off = (frac(from) - 0.5) * wide;
    const float away = length(off);
    const float size = lerp(0.0005, 0.0018, number * number * number);
    const float shown = max(size, 0.7 * pixel * away);
    const float share = size / shown;
    const float edge = saturate((0.5 * wide - away) / (0.15 * wide)) * saturate((away - 0.15) * 6.0) * saturate((level - eye.y - off.y) * 20.0);
    const float2 corner = CORNERS[input.corner % 6];
    const float3 place = eye + off + (right * corner.x + up * corner.y) * (edge > 0.0 ? shown : 0.0);
    Output output;
    output.across = corner;
    output.look = float4(exp(-takes * away), share * edge * (0.35 + 0.65 * frac(number * 17.0)));
    output.clipPosition = mul(float4(place, 1.0), mvp);
    return output;
}
