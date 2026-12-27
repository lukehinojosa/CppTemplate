// Made from blank.frag.hlsl by tools/build_shaders.py; edit that file instead. 3986794492e82a8e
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
uniform float amount;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _39 = textureLod(texture0, vec2(1.0) - abs(vec2(1.0) - abs(pass_TEXCOORD0)), 0.0).xyz;
    finalColor = vec4(mix(_39, _39, vec3(amount)), 1.0);
}
