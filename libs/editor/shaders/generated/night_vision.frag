// Made from night_vision.frag.hlsl by tools/build_shaders.py; edit that file instead. 87271c5efe215683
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
uniform vec3 color;
uniform float boost;
uniform float grain;
uniform float reach;
uniform int isRound;

uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    float _79 = floor(time * 24.0);
    float _111;
    if (isRound != 0)
    {
        _111 = 1.0 - smoothstep(reach * 0.85000002384185791015625, reach, length((pass_TEXCOORD0 - vec2(0.5)) * vec2(size.x / size.y, 1.0)));
    }
    else
    {
        _111 = 1.0;
    }
    finalColor = vec4((color * clamp((1.0 - pow(1.0 - clamp(dot(textureLod(texture0, vec2(1.0) - abs(vec2(1.0) - abs(pass_TEXCOORD0)), 0.0).xyz, vec3(0.2125999927520751953125, 0.715200006961822509765625, 0.072200000286102294921875)), 0.0, 1.0), boost)) + ((fract(sin(dot(floor((pass_TEXCOORD0 * size) * 0.5) + vec2(_79 - 97.0 * trunc(_79 / 97.0)), vec2(12.98980045318603515625, 78.233001708984375))) * 43758.546875) - 0.5) * grain), 0.0, 1.0)) * _111, 1.0);
}
