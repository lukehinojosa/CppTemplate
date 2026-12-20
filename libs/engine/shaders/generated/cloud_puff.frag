// Made from cloud_puff.frag.hlsl by tools/build_shaders.py; edit that file instead. 58f3ca3b51d67a52
uniform vec4 cloudSpans[4];
uniform vec4 cloudMaps[4];
uniform vec4 cloudShapes[4];
uniform vec4 cloudSuns[32];
uniform vec4 cloudWays;
uniform vec4 cloudMoreWays;
uniform vec4 cloudWeather[6];
uniform vec4 cloudTowers;
uniform vec4 cloudTowersAt;
uniform vec3 cloudAbove;
uniform float cloudRadius;
uniform vec3 cloudBelow;
uniform float cloudHeight;
uniform vec3 cloudForward;
uniform int cloudCount;
uniform vec2 cloudToDepth;
uniform float cloudHaze;
uniform float cloudSeed;
uniform vec3 sunDirection;
uniform int puffLayer;
uniform vec3 fogColor;
uniform float fogThickness;
uniform vec3 fogSunColor;
uniform float fogThinning;
uniform vec3 fogGlow;
uniform float fogFloor;
uniform vec3 airHides;
uniform float airThinning;
uniform vec3 airEven;
uniform float airFloor;
uniform vec3 airForward;
uniform float airAhead;
uniform vec3 airAround;
uniform float airSpare;
uniform vec3 eye;
uniform float puffPad;

uniform sampler2D cloudMap;
uniform sampler2D cloudNoise;

in vec2 pass_TEXCOORD0;
in vec3 pass_TEXCOORD1;
in vec3 pass_TEXCOORD2;
in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec4 pass_TEXCOORD5;
in vec4 pass_TEXCOORD6;
in vec3 pass_TEXCOORD7;
layout(location = 0) out vec4 finalColor;

void main()
{
    float _107 = clamp(1.0 - dot(pass_TEXCOORD0, pass_TEXCOORD0), 0.0, 1.0);
    float _119 = ((cloudHeight + pass_TEXCOORD1.y) - cloudSpans[puffLayer].x) / cloudSpans[puffLayer].y;
    bool _124;
    if (_107 > 0.0500000007450580596923828125)
    {
        _124 = _119 <= 0.0;
    }
    else
    {
        _124 = true;
    }
    bool _129;
    if (!_124)
    {
        _129 = _119 >= 1.0;
    }
    else
    {
        _129 = true;
    }
    if (_129)
    {
        discard;
    }
    float _181;
    if (pass_TEXCOORD2.z > 0.0)
    {
        vec4 _151;
        if (puffLayer < 2)
        {
            _151 = cloudWays;
        }
        else
        {
            _151 = cloudMoreWays;
        }
        vec2 _159;
        if ((puffLayer - 2 * (puffLayer / 2)) == 0)
        {
            _159 = _151.xy;
        }
        else
        {
            _159 = _151.zw;
        }
        vec4 _96 = textureLod(cloudMap, cloudMaps[puffLayer].xy + (vec2(dot(pass_TEXCOORD1.xz, _159) * cloudMaps[puffLayer].w, dot(pass_TEXCOORD1.xz, vec2(-_159.y, _159.x))) * cloudMaps[puffLayer].z), 0.0);
        _181 = pass_TEXCOORD2.x + (_96[uint(puffLayer)] - 4.0);
    }
    else
    {
        _181 = pass_TEXCOORD2.x;
    }
    float _182 = clamp(_181, 0.0, 1.0);
    float _183 = mix(0.25, 1.0, _182);
    float _190 = clamp(((_182 * 1.5) - 0.3499999940395355224609375) + cloudSuns[puffLayer * 8].w, 0.0, 1.0);
    float _195 = _183 * 0.550000011920928955078125;
    float _198 = (_190 * clamp(_119 * 9.0, 0.0, 1.0)) * clamp((_183 - _119) / _195, 0.0, 1.0);
    if (_198 <= 0.0199999995529651641845703125)
    {
        discard;
    }
    vec3 _203 = fract(pass_TEXCOORD6.xyz);
    float _205 = _203.z * 64.0;
    float _207 = min(floor(_205), 63.0);
    vec4 _221 = textureLod(cloudNoise, (((vec2(_207 - 8.0 * trunc(_207 / 8.0), floor(_207 * 0.125)) * 66.0) + vec2(1.0)) + (_203.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
    vec2 _226 = mix(_221.xy, _221.zw, vec2(_205 - _207));
    float _232 = clamp(((_226.x - 1.0) + _198) / max(_198, 0.0500000007450580596923828125), 0.0, 1.0);
    if (_232 <= 0.0)
    {
        discard;
    }
    float _283;
    if (pass_TEXCOORD5.w > 0.0)
    {
        vec3 _241 = fract(pass_TEXCOORD6.xyz * 5.0);
        float _243 = _241.z * 64.0;
        float _245 = min(floor(_243), 63.0);
        vec4 _259 = textureLod(cloudNoise, (((vec2(_245 - 8.0 * trunc(_245 / 8.0), floor(_245 * 0.125)) * 66.0) + vec2(1.0)) + (_241.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
        vec2 _264 = mix(_259.xy, _259.zw, vec2(_243 - _245));
        float _278 = mix(abs((_264.x * 2.0) - 1.0), 1.0 - ((_226.y * 0.1500000059604644775390625) + (_264.y * 0.85000002384185791015625)), clamp(_119 * 4.0, 0.0, 1.0)) * pass_TEXCOORD5.w;
        _283 = clamp((_232 - _278) / (1.0 - _278), 0.0, 1.0);
    }
    else
    {
        _283 = _232;
    }
    float _292 = 1.0 - exp(((((-_283) * cloudSpans[puffLayer].z) * abs(pass_TEXCOORD2.z)) * _107) * _107);
    if (_292 < 0.0040000001899898052215576171875)
    {
        discard;
    }
    float _300 = _119 + ((sunDirection.y * 0.0900000035762786865234375) / cloudSpans[puffLayer].y);
    float _307 = (_190 * clamp(_300 * 9.0, 0.0, 1.0)) * clamp((_183 - _300) / _195, 0.0, 1.0);
    vec3 _309 = fract(pass_TEXCOORD6.xyz + pass_TEXCOORD7);
    float _311 = _309.z * 64.0;
    float _313 = min(floor(_311), 63.0);
    vec4 _327 = textureLod(cloudNoise, (((vec2(_313 - 8.0 * trunc(_313 / 8.0), floor(_313 * 0.125)) * 66.0) + vec2(1.0)) + (_309.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
    vec3 _371 = ((pass_TEXCOORD4.xyz * dot(pass_TEXCOORD3, exp(vec3(1.0, 0.19689999520778656005859375, 0.01400000043213367462158203125) * (-(((max(pass_TEXCOORD2.y, 0.0) * 1.10000002384185791015625) + (((clamp(((mix(_327.xy, _327.zw, vec2(_311 - _313)).x - 1.0) + _307) / max(_307, 0.0500000007450580596923828125), 0.0, 1.0) * 0.12999999523162841796875) + (_283 * 0.0199999995529651641845703125)) * cloudSpans[puffLayer].z)) * pass_TEXCOORD4.w))))) + (mix(cloudBelow, cloudAbove, vec3(clamp((0.2800000011920928955078125 + (0.550000011920928955078125 * clamp(_119, 0.0, 1.0))) + (0.300000011920928955078125 * pass_TEXCOORD6.w), 0.0, 1.0))) * pass_TEXCOORD5.xyz)) * _292;
    finalColor = vec4(_371, _292 * dot(pass_TEXCOORD5.xyz, vec3(0.3333333432674407958984375)));
}
