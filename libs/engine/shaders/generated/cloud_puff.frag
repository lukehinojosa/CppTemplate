// Made from cloud_puff.frag.hlsl by tools/build_shaders.py; edit that file instead. ce155a720ea5e8c8
uniform vec4 cloudSpans[4];
uniform vec4 cloudMaps[4];
uniform vec4 cloudShapes[4];
uniform vec4 cloudSuns[32];
uniform vec4 cloudWays;
uniform vec4 cloudMoreWays;
uniform vec4 cloudWeather[6];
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
layout(location = 0) out vec4 finalColor;

void main()
{
    float _102 = clamp(1.0 - dot(pass_TEXCOORD0, pass_TEXCOORD0), 0.0, 1.0);
    float _112 = (cloudHeight + pass_TEXCOORD1.y) - cloudSpans[puffLayer].x;
    float _114 = _112 / cloudSpans[puffLayer].y;
    bool _119;
    if (_102 > 0.0500000007450580596923828125)
    {
        _119 = _114 <= 0.0;
    }
    else
    {
        _119 = true;
    }
    bool _124;
    if (!_119)
    {
        _124 = _114 >= 1.0;
    }
    else
    {
        _124 = true;
    }
    if (_124)
    {
        discard;
    }
    bool _128 = puffLayer < 2;
    vec4 _136;
    if (_128)
    {
        _136 = cloudWays;
    }
    else
    {
        _136 = cloudMoreWays;
    }
    bool _138 = (puffLayer - 2 * (puffLayer / 2)) == 0;
    vec2 _144;
    if (_138)
    {
        _144 = _136.xy;
    }
    else
    {
        _144 = _136.zw;
    }
    float _149 = dot(pass_TEXCOORD1.xz, _144) * cloudMaps[puffLayer].w;
    float _154 = dot(pass_TEXCOORD1.xz, vec2(-_144.y, _144.x));
    float _176;
    if (pass_TEXCOORD2.z > 0.0)
    {
        vec4 _93 = textureLod(cloudMap, cloudMaps[puffLayer].xy + (vec2(_149, _154) * cloudMaps[puffLayer].z), 0.0);
        _176 = pass_TEXCOORD2.x + (_93[uint(puffLayer)] - 4.0);
    }
    else
    {
        _176 = pass_TEXCOORD2.x;
    }
    float _177 = clamp(_176, 0.0, 1.0);
    float _178 = mix(0.25, 1.0, _177);
    float _185 = clamp(((_177 * 1.5) - 0.3499999940395355224609375) + cloudSuns[puffLayer * 8].w, 0.0, 1.0);
    float _190 = _178 * 0.550000011920928955078125;
    float _193 = (_185 * clamp(_114 * 9.0, 0.0, 1.0)) * clamp((_178 - _114) / _190, 0.0, 1.0);
    if (_193 <= 0.0199999995529651641845703125)
    {
        discard;
    }
    vec3 _203 = cloudShapes[puffLayer].xyz + (vec3(_149, _154, _112) * cloudShapes[puffLayer].w);
    vec3 _204 = fract(_203);
    float _206 = _204.z * 64.0;
    float _208 = min(floor(_206), 63.0);
    vec4 _222 = textureLod(cloudNoise, (((vec2(_208 - 8.0 * trunc(_208 / 8.0), floor(_208 * 0.125)) * 66.0) + vec2(1.0)) + (_204.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
    float _233 = clamp(((mix(_222.xy, _222.zw, vec2(_206 - _208)).x - 1.0) + _193) / max(_193, 0.0500000007450580596923828125), 0.0, 1.0);
    if (_233 <= 0.0)
    {
        discard;
    }
    float _276;
    if (pass_TEXCOORD5.w > 0.0)
    {
        vec3 _242 = fract(_203 * 5.0);
        float _244 = _242.z * 64.0;
        float _246 = min(floor(_244), 63.0);
        vec4 _260 = textureLod(cloudNoise, (((vec2(_246 - 8.0 * trunc(_246 / 8.0), floor(_246 * 0.125)) * 66.0) + vec2(1.0)) + (_242.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
        vec2 _265 = mix(_260.xy, _260.zw, vec2(_244 - _246));
        float _266 = _265.y;
        float _271 = mix(1.0 - _266, _266, clamp(_114 * 5.0, 0.0, 1.0)) * pass_TEXCOORD5.w;
        _276 = clamp((_233 - _271) / (1.0 - _271), 0.0, 1.0);
    }
    else
    {
        _276 = _233;
    }
    float _285 = 1.0 - exp(((((-_276) * cloudSpans[puffLayer].z) * abs(pass_TEXCOORD2.z)) * _102) * _102);
    if (_285 < 0.0040000001899898052215576171875)
    {
        discard;
    }
    float _294 = _114 + ((sunDirection.y * 0.0900000035762786865234375) / cloudSpans[puffLayer].y);
    float _301 = (_185 * clamp(_294 * 9.0, 0.0, 1.0)) * clamp((_178 - _294) / _190, 0.0, 1.0);
    vec4 _311;
    if (_128)
    {
        _311 = cloudWays;
    }
    else
    {
        _311 = cloudMoreWays;
    }
    vec2 _317;
    if (_138)
    {
        _317 = _311.xy;
    }
    else
    {
        _317 = _311.zw;
    }
    vec3 _329 = fract(_203 + (vec3(dot(sunDirection.xz, _317) * cloudMaps[puffLayer].w, dot(sunDirection.xz, vec2(-_317.y, _317.x)), sunDirection.y) * (0.0900000035762786865234375 * cloudShapes[puffLayer].w)));
    float _331 = _329.z * 64.0;
    float _333 = min(floor(_331), 63.0);
    vec4 _347 = textureLod(cloudNoise, (((vec2(_333 - 8.0 * trunc(_333 / 8.0), floor(_333 * 0.125)) * 66.0) + vec2(1.0)) + (_329.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
    finalColor = vec4((((pass_TEXCOORD4.xyz * dot(pass_TEXCOORD3, vec3(1.0, 0.75, 0.60000002384185791015625) * exp(vec3(1.0, 0.300000011920928955078125, 0.07999999821186065673828125) * (-(((max(pass_TEXCOORD2.y, 0.0) * 1.10000002384185791015625) + (((clamp(((mix(_347.xy, _347.zw, vec2(_331 - _333)).x - 1.0) + _301) / max(_301, 0.0500000007450580596923828125), 0.0, 1.0) * 0.12999999523162841796875) + (_276 * 0.0199999995529651641845703125)) * cloudSpans[puffLayer].z)) * pass_TEXCOORD4.w))))) * 0.89999997615814208984375) + ((mix(cloudBelow, cloudAbove, vec3(0.25 + (0.75 * _114))) * mix(0.550000011920928955078125, 1.0, _114)) * pass_TEXCOORD5.xyz)) * _285, _285 * dot(pass_TEXCOORD5.xyz, vec3(0.3333333432674407958984375)));
}
