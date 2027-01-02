// The surface that WaterSheet draws
cbuffer Uniforms : register(b0, space1)
{
    float4x4 mvp;
    float3 middle; // Where the water is in the world
    float keepsOff; // How far the surface stays under the eye, or over it when that's less than none, or 0 to leave it be
    float3 eye;
    float spare;
};

struct Input
{
    [[vk::location(0)]] float4 place : POSITION; // And how deep it is there
    [[vk::location(1)]] float4 drift : TEXCOORD0; // How far its water has come, since two moments
    [[vk::location(2)]] float3 normal : NORMAL;
    [[vk::location(3)]] float4 look : COLOR0; // How little foam there is, then which way it flows, and how much of it is seen
};

struct Output
{
    float4 place : TEXCOORD0;
    float3 normal : TEXCOORD1;
    float4 look : TEXCOORD2;
    float4 drift : TEXCOORD3;
    float4 clipPosition : SV_Position;
};

Output main(Input input)
{
    Output output;
    output.place = float4(input.place.xyz + middle, input.place.w);
    output.normal = input.normal;
    output.look = input.look;
    output.drift = input.drift;
    // What's too near to be drawn would be a hole in it
    const float beside = 1.0 - smoothstep(0.6, 1.4, distance(output.place.xz, eye.xz));
    const float off = keepsOff > 0.0 ? min(eye.y - keepsOff - output.place.y, 0.0) : keepsOff < 0.0 ? max(eye.y - keepsOff - output.place.y, 0.0) : 0.0;
    output.clipPosition = mul(float4(input.place.x, input.place.y + off * beside, input.place.z, 1.0), mvp);
    // The sea goes on to the horizon, however far the camera sees
    output.clipPosition.z = min(output.clipPosition.z, output.clipPosition.w);
    return output;
}
