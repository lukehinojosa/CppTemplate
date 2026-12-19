// Made from cloud_shade.frag.hlsl by tools/build_shaders.py; edit that file instead. 85f9fb121df7fe08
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
uniform float isFlat;
uniform vec3 eye;
uniform float shadePad;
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
uniform vec4 shadeArea;

uniform sampler2D cloudMap;
uniform sampler2D cloudNoise;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _95 = shadeArea.xy + (pass_TEXCOORD0 * shadeArea.z);
    float _101 = max(sunDirection.y, 0.0500000007450580596923828125);
    vec2 _103 = sunDirection.xz / vec2(_101);
    float _105 = min(1.0 / _101, 6.0);
    float _107;
    _107 = 0.0;
    float _108;
    int _110 = 0;
    for (;;)
    {
        bool _120;
        if (_110 < 4)
        {
            _120 = _110 < cloudCount;
        }
        else
        {
            _120 = false;
        }
        if (_120)
        {
            if (cloudSpans[_110].z <= 0.0)
            {
                _108 = _107;
                int _111 = _110 + 1;
                _107 = _108;
                _110 = _111;
                continue;
            }
            if (isFlat > 0.0)
            {
                vec2 _138 = _95 + (_103 * (cloudSpans[_110].x + (cloudSpans[_110].y * 0.4000000059604644775390625)));
                float _327;
                do
                {
                    bool _146 = _110 < 2;
                    vec4 _154;
                    if (_146)
                    {
                        _154 = cloudWays;
                    }
                    else
                    {
                        _154 = cloudMoreWays;
                    }
                    bool _156 = (_110 - 2 * (_110 / 2)) == 0;
                    vec2 _162;
                    if (_156)
                    {
                        _162 = _154.xy;
                    }
                    else
                    {
                        _162 = _154.zw;
                    }
                    vec4 _87 = textureLod(cloudMap, cloudMaps[_110].xy + (vec2(dot(_138, _162) * cloudMaps[_110].w, dot(_138, vec2(-_162.y, _162.x))) * cloudMaps[_110].z), 0.0);
                    float _185 = _138.x;
                    float _189 = _138.y;
                    vec4 _195 = sin(((cloudWeather[0] * _185) + (cloudWeather[1] * _189)) + cloudWeather[2]);
                    int _213 = _110 * 8;
                    float _225 = clamp(((clamp((_87[uint(_110)] - 4.0) + ((dot(_195, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _185) + (cloudWeather[4] * _189)) + cloudWeather[5]) + (_195.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_213 + 1].w), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + cloudSuns[_213].w, 0.0, 1.0);
                    if (_225 <= 0.0)
                    {
                        _327 = 0.0;
                        break;
                    }
                    vec4 _239;
                    if (_146)
                    {
                        _239 = cloudWays;
                    }
                    else
                    {
                        _239 = cloudMoreWays;
                    }
                    vec2 _245;
                    if (_156)
                    {
                        _245 = _239.xy;
                    }
                    else
                    {
                        _245 = _239.zw;
                    }
                    vec3 _258 = cloudShapes[_110].xyz + (vec3(dot(_138, _245) * cloudMaps[_110].w, dot(_138, vec2(-_245.y, _245.x)), cloudSpans[_110].y * 0.3499999940395355224609375) * cloudShapes[_110].w);
                    vec3 _259 = fract(_258);
                    float _261 = _259.z * 64.0;
                    float _263 = min(floor(_261), 63.0);
                    vec4 _277 = textureLod(cloudNoise, (((vec2(_263 - 8.0 * trunc(_263 / 8.0), floor(_263 * 0.125)) * 66.0) + vec2(1.0)) + (_259.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _316;
                    if (cloudSpans[_110].w > 0.0)
                    {
                        vec3 _290 = fract(_258 * 5.0);
                        float _292 = _290.z * 64.0;
                        float _294 = min(floor(_292), 63.0);
                        vec4 _308 = textureLod(cloudNoise, (((vec2(_294 - 8.0 * trunc(_294 / 8.0), floor(_294 * 0.125)) * 66.0) + vec2(1.0)) + (_290.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        _316 = mix(_308.xy, _308.zw, vec2(_292 - _294)).y - 0.4000000059604644775390625;
                    }
                    else
                    {
                        _316 = 0.0;
                    }
                    _327 = clamp((((mix(_277.xy, _277.zw, vec2(_261 - _263)).x - 1.0) + _225) * 1.5) - (((_316 * cloudSpans[_110].w) * 0.3499999940395355224609375) * (1.0 - (_225 * 0.60000002384185791015625))), 0.0, 1.0);
                    break;
                } while(false);
                _108 = _107 + ((min((cloudSpans[_110].z * cloudSpans[_110].y) * 0.60000002384185791015625, 20.0) * _327) * _327);
                int _111 = _110 + 1;
                _107 = _108;
                _110 = _111;
                continue;
            }
            float _339;
            _339 = _107;
            float _340;
            for (int _342 = 0; _342 < 10; _339 = _340, _342++)
            {
                float _353 = cloudSpans[_110].x + ((cloudSpans[_110].y * (float(_342) + 0.5)) * 0.100000001490116119384765625);
                vec2 _355 = _95 + (_103 * _353);
                float _356 = _355.x;
                float _357 = _355.y;
                float _524;
                do
                {
                    float _361 = _353 - cloudSpans[_110].x;
                    float _362 = _361 / cloudSpans[_110].y;
                    bool _367;
                    if (_362 > 0.0)
                    {
                        _367 = _362 >= 1.0;
                    }
                    else
                    {
                        _367 = true;
                    }
                    if (_367)
                    {
                        _524 = 0.0;
                        break;
                    }
                    vec2 _370 = vec3(_356, 0.0, _357).xz;
                    bool _376 = _110 < 2;
                    vec4 _384;
                    if (_376)
                    {
                        _384 = cloudWays;
                    }
                    else
                    {
                        _384 = cloudMoreWays;
                    }
                    bool _386 = (_110 - 2 * (_110 / 2)) == 0;
                    vec2 _392;
                    if (_386)
                    {
                        _392 = _384.xy;
                    }
                    else
                    {
                        _392 = _384.zw;
                    }
                    vec4 _86 = textureLod(cloudMap, cloudMaps[_110].xy + (vec2(dot(_370, _392) * cloudMaps[_110].w, dot(_370, vec2(-_392.y, _392.x))) * cloudMaps[_110].z), 0.0);
                    vec4 _423 = sin(((cloudWeather[0] * _356) + (cloudWeather[1] * _357)) + cloudWeather[2]);
                    int _441 = _110 * 8;
                    float _447 = clamp((_86[uint(_110)] - 4.0) + ((dot(_423, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _356) + (cloudWeather[4] * _357)) + cloudWeather[5]) + (_423.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_441 + 1].w), 0.0, 1.0);
                    float _448 = mix(0.25, 1.0, _447);
                    float _462 = (clamp(((_447 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_441].w, 0.0, 1.0) * clamp(_362 * 9.0, 0.0, 1.0)) * clamp((_448 - _362) / (_448 * 0.550000011920928955078125), 0.0, 1.0);
                    if (_462 <= 0.0199999995529651641845703125)
                    {
                        _524 = 0.0;
                        break;
                    }
                    vec4 _475;
                    if (_376)
                    {
                        _475 = cloudWays;
                    }
                    else
                    {
                        _475 = cloudMoreWays;
                    }
                    vec2 _481;
                    if (_386)
                    {
                        _481 = _475.xy;
                    }
                    else
                    {
                        _481 = _475.zw;
                    }
                    vec3 _494 = fract(cloudShapes[_110].xyz + (vec3(dot(_370, _481) * cloudMaps[_110].w, dot(_370, vec2(-_481.y, _481.x)), _361) * cloudShapes[_110].w));
                    float _496 = _494.z * 64.0;
                    float _498 = min(floor(_496), 63.0);
                    vec4 _512 = textureLod(cloudNoise, (((vec2(_498 - 8.0 * trunc(_498 / 8.0), floor(_498 * 0.125)) * 66.0) + vec2(1.0)) + (_494.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    _524 = clamp(((mix(_512.xy, _512.zw, vec2(_496 - _498)).x - 1.0) + _462) / max(_462, 0.0500000007450580596923828125), 0.0, 1.0);
                    break;
                } while(false);
                _340 = _339 + ((((_524 * cloudSpans[_110].z) * cloudSpans[_110].y) * _105) * 0.100000001490116119384765625);
            }
            _108 = _339;
            int _111 = _110 + 1;
            _107 = _108;
            _110 = _111;
            continue;
        }
        else
        {
            break;
        }
    }
    float _531 = mix(0.0599999986588954925537109375, 1.0, exp(-_107));
    finalColor = vec4(_531, _531, _531, 1.0);
}
