// Made from cloud_shade.frag.hlsl by tools/build_shaders.py; edit that file instead. d2953fc88dfcf102
uniform vec4 cloudSpans[4];
uniform vec4 cloudMaps[4];
uniform vec4 cloudShapes[4];
uniform vec4 cloudSuns[32];
uniform vec4 cloudWays;
uniform vec4 cloudMoreWays;
uniform vec4 cloudFronts;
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
    vec2 _88 = shadeArea.xy + (pass_TEXCOORD0 * shadeArea.z);
    float _94 = max(sunDirection.y, 0.0500000007450580596923828125);
    vec2 _96 = sunDirection.xz / vec2(_94);
    float _98 = min(1.0 / _94, 6.0);
    float _100;
    _100 = 0.0;
    float _101;
    int _103 = 0;
    for (;;)
    {
        bool _113;
        if (_103 < 4)
        {
            _113 = _103 < cloudCount;
        }
        else
        {
            _113 = false;
        }
        if (_113)
        {
            if (cloudSpans[_103].z <= 0.0)
            {
                _101 = _100;
                int _104 = _103 + 1;
                _100 = _101;
                _103 = _104;
                continue;
            }
            if (isFlat > 0.0)
            {
                vec2 _131 = _88 + (_96 * (cloudSpans[_103].x + (cloudSpans[_103].y * 0.4000000059604644775390625)));
                float _283;
                do
                {
                    bool _139 = _103 < 2;
                    vec4 _147;
                    if (_139)
                    {
                        _147 = cloudWays;
                    }
                    else
                    {
                        _147 = cloudMoreWays;
                    }
                    bool _149 = (_103 - 2 * (_103 / 2)) == 0;
                    vec2 _155;
                    if (_149)
                    {
                        _155 = _147.xy;
                    }
                    else
                    {
                        _155 = _147.zw;
                    }
                    vec4 _80 = textureLod(cloudMap, cloudMaps[_103].xy + (vec2(dot(_131, _155) * cloudMaps[_103].w, dot(_131, vec2(-_155.y, _155.x))) * cloudMaps[_103].z), 0.0);
                    float _181 = clamp(((_80[uint(_103)] * 1.5) - 0.3499999940395355224609375) + cloudSuns[_103 * 8].w, 0.0, 1.0);
                    if (_181 <= 0.0)
                    {
                        _283 = 0.0;
                        break;
                    }
                    vec4 _195;
                    if (_139)
                    {
                        _195 = cloudWays;
                    }
                    else
                    {
                        _195 = cloudMoreWays;
                    }
                    vec2 _201;
                    if (_149)
                    {
                        _201 = _195.xy;
                    }
                    else
                    {
                        _201 = _195.zw;
                    }
                    vec3 _214 = cloudShapes[_103].xyz + (vec3(dot(_131, _201) * cloudMaps[_103].w, dot(_131, vec2(-_201.y, _201.x)), cloudSpans[_103].y * 0.3499999940395355224609375) * cloudShapes[_103].w);
                    vec3 _215 = fract(_214);
                    float _217 = _215.z * 64.0;
                    float _219 = min(floor(_217), 63.0);
                    vec4 _233 = textureLod(cloudNoise, (((vec2(_219 - 8.0 * trunc(_219 / 8.0), floor(_219 * 0.125)) * 66.0) + vec2(1.0)) + (_215.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _272;
                    if (cloudSpans[_103].w > 0.0)
                    {
                        vec3 _246 = fract(_214 * 5.0);
                        float _248 = _246.z * 64.0;
                        float _250 = min(floor(_248), 63.0);
                        vec4 _264 = textureLod(cloudNoise, (((vec2(_250 - 8.0 * trunc(_250 / 8.0), floor(_250 * 0.125)) * 66.0) + vec2(1.0)) + (_246.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        _272 = mix(_264.xy, _264.zw, vec2(_248 - _250)).y - 0.4000000059604644775390625;
                    }
                    else
                    {
                        _272 = 0.0;
                    }
                    _283 = clamp((((mix(_233.xy, _233.zw, vec2(_217 - _219)).x - 1.0) + _181) * 1.5) - (((_272 * cloudSpans[_103].w) * 0.3499999940395355224609375) * (1.0 - (_181 * 0.60000002384185791015625))), 0.0, 1.0);
                    break;
                } while(false);
                _101 = _100 + ((min((cloudSpans[_103].z * cloudSpans[_103].y) * 0.60000002384185791015625, 20.0) * _283) * _283);
                int _104 = _103 + 1;
                _100 = _101;
                _103 = _104;
                continue;
            }
            float _295;
            _295 = _100;
            float _296;
            for (int _298 = 0; _298 < 10; _295 = _296, _298++)
            {
                float _309 = cloudSpans[_103].x + ((cloudSpans[_103].y * (float(_298) + 0.5)) * 0.100000001490116119384765625);
                vec2 _311 = _88 + (_96 * _309);
                float _445;
                do
                {
                    float _317 = _309 - cloudSpans[_103].x;
                    float _318 = _317 / cloudSpans[_103].y;
                    bool _323;
                    if (_318 > 0.0)
                    {
                        _323 = _318 >= 1.0;
                    }
                    else
                    {
                        _323 = true;
                    }
                    if (_323)
                    {
                        _445 = 0.0;
                        break;
                    }
                    vec2 _326 = vec3(_311.x, 0.0, _311.y).xz;
                    bool _332 = _103 < 2;
                    vec4 _340;
                    if (_332)
                    {
                        _340 = cloudWays;
                    }
                    else
                    {
                        _340 = cloudMoreWays;
                    }
                    bool _342 = (_103 - 2 * (_103 / 2)) == 0;
                    vec2 _348;
                    if (_342)
                    {
                        _348 = _340.xy;
                    }
                    else
                    {
                        _348 = _340.zw;
                    }
                    vec4 _79 = textureLod(cloudMap, cloudMaps[_103].xy + (vec2(dot(_326, _348) * cloudMaps[_103].w, dot(_326, vec2(-_348.y, _348.x))) * cloudMaps[_103].z), 0.0);
                    uint _365 = uint(_103);
                    float _368 = mix(0.25, 1.0, _79[_365]);
                    float _383 = (clamp(((_79[_365] * 1.5) - 0.3499999940395355224609375) + cloudSuns[_103 * 8].w, 0.0, 1.0) * clamp(_318 * 9.0, 0.0, 1.0)) * clamp((_368 - _318) / (_368 * 0.550000011920928955078125), 0.0, 1.0);
                    if (_383 <= 0.0199999995529651641845703125)
                    {
                        _445 = 0.0;
                        break;
                    }
                    vec4 _396;
                    if (_332)
                    {
                        _396 = cloudWays;
                    }
                    else
                    {
                        _396 = cloudMoreWays;
                    }
                    vec2 _402;
                    if (_342)
                    {
                        _402 = _396.xy;
                    }
                    else
                    {
                        _402 = _396.zw;
                    }
                    vec3 _415 = fract(cloudShapes[_103].xyz + (vec3(dot(_326, _402) * cloudMaps[_103].w, dot(_326, vec2(-_402.y, _402.x)), _317) * cloudShapes[_103].w));
                    float _417 = _415.z * 64.0;
                    float _419 = min(floor(_417), 63.0);
                    vec4 _433 = textureLod(cloudNoise, (((vec2(_419 - 8.0 * trunc(_419 / 8.0), floor(_419 * 0.125)) * 66.0) + vec2(1.0)) + (_415.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    _445 = clamp(((mix(_433.xy, _433.zw, vec2(_417 - _419)).x - 1.0) + _383) / max(_383, 0.0500000007450580596923828125), 0.0, 1.0);
                    break;
                } while(false);
                _296 = _295 + ((((_445 * cloudSpans[_103].z) * cloudSpans[_103].y) * _98) * 0.100000001490116119384765625);
            }
            _101 = _295;
            int _104 = _103 + 1;
            _100 = _101;
            _103 = _104;
            continue;
        }
        else
        {
            break;
        }
    }
    float _452 = mix(0.0599999986588954925537109375, 1.0, exp(-_100));
    finalColor = vec4(_452, _452, _452, 1.0);
}
