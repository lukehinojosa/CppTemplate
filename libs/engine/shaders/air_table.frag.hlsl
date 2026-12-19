#include "picture.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "air_values.hlsli"
};

#define airTables texture0
#define airTablesSampler texture0Sampler
#include "air.hlsli"
#include "air_view.hlsli"

// The sky as it looks from one height, small enough to work out whenever the sun moves
float4 main(PictureVertex input) : SV_Target0
{
    float up;
    float aroundSun;
    bool isGround;
    fromViewPlace(input.place, up, aroundSun, isGround);
    const float towardsSun = up * airSunUp + sqrt(max(1.0 - up * up, 0.0) * max(1.0 - airSunUp * airSunUp, 0.0)) * aroundSun;
    const float ground = findGround(airHeight, up);
    const float far = isGround && ground >= 0.0 ? ground : findTop(airHeight, up);
    float3 light;
    float3 through;
    followAir(airHeight, up, airSunUp, towardsSun, far, true, light, through);
    return float4(light, 1.0);
}
