// Drops in the air, each on a square that faces the eye and is as long as it moves while a picture is taken
cbuffer Uniforms : register(b0, space1)
{
    float4x4 mvp;
    float4 eye; // From the water's middle, or the way they all face with 0 last
    float3 middle; // Where the water is in the world
    float pixel; // How wide one is, a metre away
};

struct Input
{
    [[vk::location(0)]] float4 place : POSITION; // And how large it is
    [[vk::location(1)]] float4 speed : TEXCOORD0; // And how long it has flown
    [[vk::location(2)]] float3 look : NORMAL; // How long it lasts, whether it's a clump, and a number of its own
    uint corner : SV_VertexID;
};

struct Output
{
    float4 place : TEXCOORD0; // And how solid it is
    float4 shape : TEXCOORD1; // Where on the square, whether it's a clump, and its number
    float3 right : TEXCOORD2;
    float3 up : TEXCOORD3;
    float4 clipPosition : SV_Position;
};

static const float SHUTTER = 0.006; // Seconds

Output main(Input input)
{
    static const float2 CORNERS[6] = { float2(-1, 1), float2(-1, -1), float2(1, -1), float2(-1, 1), float2(1, -1), float2(1, 1) };
    const float2 corner = CORNERS[input.corner];
    const float3 toEye = eye.xyz - input.place.xyz * eye.w;
    const float away = eye.w > 0.0 ? length(toEye) : 1.0;
    const float3 forward = normalize(toEye);
    const float3 along = input.speed.xyz - forward * dot(input.speed.xyz, forward);
    const float quick = length(along);
    const float3 up = quick > 0.05 ? along / quick : normalize(cross(forward, abs(forward.y) > 0.9 ? float3(1.0, 0.0, 0.0) : float3(forward.z, 0.0, -forward.x)));
    const float3 right = cross(up, forward);
    const bool isClump = input.look.y > 0.5;
    // What's thinner than a pixel is drawn as wide as one but fainter, or it would blink
    const float wide = max(input.place.w, 0.6 * pixel * away);
    const float tall = wide + (isClump ? 0.0 : quick * SHUTTER * 0.5);
    const float share = input.place.w / wide;
    const float left = saturate(1.0 - input.speed.w / input.look.x);
    Output output;
    output.place = float4(input.place.xyz + right * (corner.x * wide) + up * (corner.y * tall) + middle, share * (isClump ? left * sqrt(left) : 1.0) * saturate((away - 0.12) * 5.0));
    output.shape = float4(corner, input.look.yz);
    output.right = right;
    output.up = up;
    output.clipPosition = mul(float4(output.place.xyz - middle, 1.0), mvp);
    return output;
}
