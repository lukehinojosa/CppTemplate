// Made from ball.frag.hlsl by tools/build_shaders.py; edit that file instead. 5e9fe416f86f997c
uniform vec3 sunDirection;
uniform vec2 heightRange;

in vec3 pass_TEXCOORD0;
in float pass_TEXCOORD1;
layout(location = 0) out vec4 finalColor;

void main()
{
    finalColor = vec4(mix(vec3(0.1500000059604644775390625, 0.449999988079071044921875, 0.949999988079071044921875), vec3(1.0, 0.550000011920928955078125, 0.1500000059604644775390625), vec3(clamp((pass_TEXCOORD1 - heightRange.x) / (heightRange.y - heightRange.x), 0.0, 1.0))) * (0.300000011920928955078125 + (0.699999988079071044921875 * max(dot(normalize(pass_TEXCOORD0), normalize(sunDirection)), 0.0))), 1.0);
}
