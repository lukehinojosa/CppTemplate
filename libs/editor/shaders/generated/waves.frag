// Made from waves.frag.hlsl by tools/build_shaders.py; edit that file instead. db24e6abaf9a70be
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
uniform float height;
uniform float between;
uniform float speed;
uniform vec3 tint;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    float _44 = time * speed;
    vec2 _52 = (pass_TEXCOORD0.yx / vec2(max(between, 0.00999999977648258209228515625))) * 6.283185482025146484375;
    finalColor = vec4(textureLod(texture0, vec2(1.0) - abs(vec2(1.0) - abs(pass_TEXCOORD0 + (vec2(sin(_52.x + (_44 * 6.283185482025146484375)), cos((_52.y * 0.800000011920928955078125) + (_44 * 5.654866695404052734375))) * height))), 0.0).xyz * tint, 1.0);
}
