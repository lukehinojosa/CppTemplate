// Made from mist.frag.hlsl by tools/build_shaders.py; edit that file instead. 2bea6bff8b84e7c2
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
uniform float start;
uniform float end;
uniform float amount;
uniform int coversSky;

uniform sampler2D distanceMap;
uniform sampler2D texture0;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _58 = vec2(1.0) - abs(vec2(1.0) - abs(pass_TEXCOORD0));
    vec2 _88;
    if (cameraBend != 0.0)
    {
        vec2 _70 = vec2(size.x / size.y, 1.0);
        vec2 _72 = (_58 * 2.0) - vec2(1.0);
        vec2 _73 = _72 * _70;
        _88 = ((_72 * ((1.0 + ((cameraBend * ((cameraBend > 0.0) ? 1.0 : 0.3499999940395355224609375)) * (dot(_73, _73) / dot(_70, _70)))) / (1.0 + max(cameraBend, 0.0)))) * 0.5) + vec2(0.5);
    }
    else
    {
        _88 = _58;
    }
    vec4 _92 = textureLod(distanceMap, _88, 0.0);
    float _93 = _92.x;
    bool _100;
    if (hasDistances != 0)
    {
        _100 = _93 < 1.0;
    }
    else
    {
        _100 = false;
    }
    float _111;
    if (_100)
    {
        _111 = depthScale / max(depthEnd - _93, 9.999999717180685365747194737196e-10);
    }
    else
    {
        _111 = 1000000.0;
    }
    bool _135;
    if (_111 > 900000.0)
    {
        _135 = coversSky == 0;
    }
    else
    {
        _135 = false;
    }
    finalColor = vec4(mix(textureLod(texture0, _58, 0.0).xyz, color, vec3(_135 ? 0.0 : (smoothstep(start, max(end, start + 0.00999999977648258209228515625), _111) * amount))), 1.0);
}
