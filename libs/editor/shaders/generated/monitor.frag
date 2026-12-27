// Made from monitor.frag.hlsl by tools/build_shaders.py; edit that file instead. e7e8fad1b1b886a6
uniform vec2 pixel;
uniform vec2 size;
uniform float time;
uniform int hasDistances;
uniform float cameraBend;
uniform float valuePad;
uniform vec3 rayCorner;
uniform float depthScale;
uniform vec3 rayAcross;
uniform float depthEnd;
uniform vec3 rayAlong;
uniform float eyePad;
uniform vec3 eye;
uniform float eyePad2;
uniform float lines;
uniform float darkness;
uniform float stripes;
uniform float glow;
uniform float flicker;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    float _51 = pass_TEXCOORD0.y * lines;
    float _93 = floor(pass_TEXCOORD0.x * size.x);
    float _94 = _93 - 3.0 * trunc(_93 / 3.0);
    vec3 _124 = (((mix(textureLod(texture0, vec2(1.0) - abs(vec2(1.0) - abs(pass_TEXCOORD0)), 0.0).xyz, textureLod(texture0, vec2(1.0) - abs(vec2(1.0) - abs(vec2(pass_TEXCOORD0.x, (floor(_51) + 0.5) / lines))), 0.0).xyz, vec3(0.60000002384185791015625)) * (1.0 - ((darkness * clamp((size.y / lines) - 1.0, 0.0, 1.0)) * (0.5 + (0.5 * cos(_51 * 6.283185482025146484375)))))) * mix(vec3(1.0), vec3(float(_94 < 0.5), float(abs(_94 - 1.0) < 0.5), float(_94 > 1.5)) * 1.7999999523162841796875, vec3(stripes))) * glow) * (1.0 - (flicker * (0.5 + (0.5 * sin(time * 50.0)))));
    finalColor = vec4(_124, 1.0);
}
