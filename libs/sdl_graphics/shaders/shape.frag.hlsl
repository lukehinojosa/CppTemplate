Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
    float4 colDiffuse;
};

float4 main(float2 texturePlace : TEXCOORD0, float4 color : TEXCOORD1) : SV_Target0
{
    return texture0.Sample(texture0Sampler, texturePlace) * colDiffuse * color;
}
