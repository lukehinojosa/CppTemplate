// Made from cloud_puff.frag.hlsl by tools/build_shaders.py; edit that file instead. d20f033c1d077f2f
uniform vec4 cloudSpans[4];
uniform vec4 cloudMaps[4];
uniform vec4 cloudShapes[4];
uniform vec4 cloudSuns[32];
uniform vec4 cloudWays;
uniform vec4 cloudMoreWays;
uniform vec4 cloudWeather[6];
uniform vec4 cloudPainted[32];
uniform int cloudPaintedCount;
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
    float _122 = clamp(1.0 - dot(pass_TEXCOORD0, pass_TEXCOORD0), 0.0, 1.0);
    vec3 _124 = fwidth(pass_TEXCOORD6.xyz);
    float _137 = ((cloudHeight + pass_TEXCOORD1.y) - cloudSpans[puffLayer].x) / cloudSpans[puffLayer].y;
    bool _142;
    if (_122 > 0.0500000007450580596923828125)
    {
        _142 = _137 <= 0.0;
    }
    else
    {
        _142 = true;
    }
    bool _147;
    if (!_142)
    {
        _147 = _137 >= 1.0;
    }
    else
    {
        _147 = true;
    }
    if (_147)
    {
        discard;
    }
    float _234;
    if (pass_TEXCOORD2.z > 0.0)
    {
        vec4 _167;
        if (puffLayer < 2)
        {
            _167 = cloudWays;
        }
        else
        {
            _167 = cloudMoreWays;
        }
        vec2 _175;
        if ((puffLayer - 2 * (puffLayer / 2)) == 0)
        {
            _175 = _167.xy;
        }
        else
        {
            _175 = _167.zw;
        }
        vec2 _189 = cloudMaps[puffLayer].xy + (vec2(dot(pass_TEXCOORD1.xz, _175) * cloudMaps[puffLayer].w, dot(pass_TEXCOORD1.xz, vec2(-_175.y, _175.x))) * cloudMaps[puffLayer].z);
        vec4 _111 = textureLod(cloudMap, _189, 0.0);
        float _232;
        do
        {
            int _203 = (puffLayer * 8) + 7;
            if (cloudSuns[_203].w <= 0.0)
            {
                _232 = 1.0;
                break;
            }
            float _209 = _189.x;
            float _211 = _189.y;
            _232 = 1.0 - ((cloudSuns[_203].w * 0.800000011920928955078125) * (0.5 - (0.5 * sin((295.309722900390625 * _211) + (1.7000000476837158203125 * (sin(6.283185482025146484375 * ((7.0 * _209) + (3.0 * _211))) + (0.60000002384185791015625 * sin(6.283185482025146484375 * ((17.0 * _209) - (5.0 * _211))))))))));
            break;
        } while(false);
        _234 = clamp((pass_TEXCOORD2.x + _111[uint(puffLayer)]) - 4.0, 0.0, 1.0) * _232;
    }
    else
    {
        _234 = pass_TEXCOORD2.x;
    }
    float _235 = clamp(_234, 0.0, 1.0);
    float _236 = mix(0.25, 1.0, _235);
    float _243 = clamp(((_235 * 1.5) - 0.3499999940395355224609375) + cloudSuns[puffLayer * 8].w, 0.0, 1.0);
    float _245 = 0.100000001490116119384765625 * (1.0 - _235);
    float _251 = _236 * 0.550000011920928955078125;
    float _254 = (_243 * clamp((_137 - _245) * 9.0, 0.0, 1.0)) * clamp((_236 - _137) / _251, 0.0, 1.0);
    if (_254 <= 0.0199999995529651641845703125)
    {
        discard;
    }
    vec3 _258 = fract(pass_TEXCOORD6.xyz);
    float _260 = _258.z * 64.0;
    float _262 = min(floor(_260), 63.0);
    vec4 _276 = textureLod(cloudNoise, (((vec2(_262 - 8.0 * trunc(_262 / 8.0), floor(_262 * 0.125)) * 66.0) + vec2(1.0)) + (_258.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
    vec2 _281 = mix(_276.xy, _276.zw, vec2(_260 - _262));
    float _284 = (_281.x - 1.0) + _254;
    float _287 = clamp(_284 / max(_254, 0.3499999940395355224609375), 0.0, 1.0);
    if (_287 <= 0.0)
    {
        discard;
    }
    float _348;
    if (pass_TEXCOORD5.w > 0.0)
    {
        vec3 _300 = fract(pass_TEXCOORD6.xyz * 5.0);
        float _302 = _300.z * 64.0;
        float _304 = min(floor(_302), 63.0);
        vec4 _318 = textureLod(cloudNoise, (((vec2(_304 - 8.0 * trunc(_304 / 8.0), floor(_304 * 0.125)) * 66.0) + vec2(1.0)) + (_300.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
        vec2 _323 = mix(_318.xy, _318.zw, vec2(_302 - _304));
        float _343 = mix(abs((_323.x * 2.0) - 1.0), 1.0 - ((_281.y * 0.550000011920928955078125) + (_323.y * 0.449999988079071044921875)), clamp((clamp(_137 * 3.0, 0.0, 1.0) * clamp((_235 * 1.60000002384185791015625) - 0.100000001490116119384765625, 0.0, 1.0)) * 1.60000002384185791015625, 0.0, 1.0)) * pass_TEXCOORD5.w;
        _348 = clamp((_287 - _343) / (1.0 - _343), 0.0, 1.0);
    }
    else
    {
        _348 = _287;
    }
    float _358 = (1.0 - exp(((((-_348) * cloudSpans[puffLayer].z) * abs(pass_TEXCOORD2.z)) * _122) * _122)) * clamp(_284 / max(length(_124) * 5.0, 9.9999997473787516355514526367188e-06), 0.0, 1.0);
    if (_358 < 0.0040000001899898052215576171875)
    {
        discard;
    }
    float _366 = _137 + ((sunDirection.y * 0.0900000035762786865234375) / cloudSpans[puffLayer].y);
    float _374 = (_243 * clamp((_366 - _245) * 9.0, 0.0, 1.0)) * clamp((_236 - _366) / _251, 0.0, 1.0);
    vec3 _376 = fract(pass_TEXCOORD6.xyz + pass_TEXCOORD7);
    float _378 = _376.z * 64.0;
    float _380 = min(floor(_378), 63.0);
    vec4 _394 = textureLod(cloudNoise, (((vec2(_380 - 8.0 * trunc(_380 / 8.0), floor(_380 * 0.125)) * 66.0) + vec2(1.0)) + (_376.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
    vec3 _445 = ((pass_TEXCOORD4.xyz * dot(pass_TEXCOORD3, exp(vec3(1.0, 0.19689999520778656005859375, 0.01400000043213367462158203125) * (-(((max(pass_TEXCOORD2.y, 0.0) * 1.10000002384185791015625) + (((clamp(((mix(_394.xy, _394.zw, vec2(_378 - _380)).x - 1.0) + _374) / max(_374, 0.3499999940395355224609375), 0.0, 1.0) * 0.12999999523162841796875) + (_348 * 0.0199999995529651641845703125)) * cloudSpans[puffLayer].z)) * pass_TEXCOORD4.w))))) + (((cloudAbove * ((0.1500000059604644775390625 + (0.60000002384185791015625 * clamp(_137, 0.0, 1.0))) * 1.25)) + (cloudBelow * ((0.180000007152557373046875 * clamp(1.0 - (_137 * 1.5), 0.0, 1.0)) + (0.300000011920928955078125 * clamp(1.0 - (_137 * 7.0), 0.0, 1.0))))) * pass_TEXCOORD5.xyz)) * _358;
    finalColor = vec4(_445, _358 * dot(pass_TEXCOORD5.xyz, vec3(0.3333333432674407958984375)));
}
