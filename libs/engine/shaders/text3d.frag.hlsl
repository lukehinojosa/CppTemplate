// The texture holds how far each spot is from the edge of its letter, so edges stay sharp however near they're seen
Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
    float4 colDiffuse;
    float2 edgeSize; // How much of the texture the distances around an edge take up
};

float4 main(float2 texturePlace : TEXCOORD0, float4 color : TEXCOORD1) : SV_Target0
{
    const float2 edge = edgeSize / max(fwidth(texturePlace), 0.000001);
    // In pixels on the screen, and never less than one so small letters fade rather than flicker
    const float pixels = max(0.5 * (edge.x + edge.y), 1.0);
    const float inside = texture0.Sample(texture0Sampler, texturePlace).a - 0.5;
    const float cover = saturate(inside * pixels + 0.5);
    return float4(color.rgb, color.a * cover) * colDiffuse;
}
