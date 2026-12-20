// Made from cloud_far.frag.hlsl by tools/build_shaders.py; edit that file instead. 43bdf608f459d135
float _107;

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
uniform float followPad;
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
uniform vec3 rayCorner;
uniform float depthScale;
uniform vec3 rayAcross;
uniform float depthEnd;
uniform vec3 rayAlong;
uniform float eyePad;
uniform vec3 eye;
uniform float eyePad2;

uniform sampler2D cloudMap;
uniform sampler2D cloudNoise;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _135 = normalize((rayCorner + (rayAcross * pass_TEXCOORD0.x)) + (rayAlong * pass_TEXCOORD0.y));
    vec2 _144;
    vec2 _146;
    _144 = vec2(0.0);
    _146 = vec2(0.0);
    float _138;
    float _141;
    float _143;
    vec2 _145;
    vec2 _147;
    float _137;
    float _140;
    float _142 = 1.0;
    int _148 = 0;
    for (; _148 < 4; _137 = _138, _140 = _141, _142 = _143, _144 = _145, _146 = _147, _148++)
    {
        float _153 = _135.y;
        int _174 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _175 = _153 < 0.0;
        bool _179;
        if (_175)
        {
            _179 = _148 < _174;
        }
        else
        {
            _179 = false;
        }
        int _185;
        if (_179)
        {
            _185 = (_174 - 1) - _148;
        }
        else
        {
            _185 = _148;
        }
        bool _194;
        if (_185 < cloudCount)
        {
            _194 = cloudSpans[_185].z <= 0.0;
        }
        else
        {
            _194 = true;
        }
        bool _199;
        if (!_194)
        {
            _199 = _142 < 0.00999999977648258209228515625;
        }
        else
        {
            _199 = true;
        }
        bool _281;
        if (!_199)
        {
            float _207 = cloudSpans[_185].x + cloudSpans[_185].y;
            float _277;
            float _278;
            bool _279;
            do
            {
                float _213 = (cloudRadius + cloudHeight) * _153;
                float _216 = 2.0 * cloudRadius;
                float _218 = (cloudHeight - _207) * ((cloudHeight + _207) + _216);
                float _222 = (cloudHeight - cloudSpans[_185].x) * ((cloudHeight + cloudSpans[_185].x) + _216);
                float _223 = _213 * _213;
                float _227 = _223 - _218;
                float _228 = _223 - _222;
                if (_227 <= 0.0)
                {
                    _277 = 0.0;
                    _278 = 0.0;
                    _279 = false;
                    break;
                }
                if (cloudHeight < cloudSpans[_185].x)
                {
                    bool _238;
                    if (_175)
                    {
                        _238 = (_223 - (cloudHeight * (cloudHeight + _216))) > 0.0;
                    }
                    else
                    {
                        _238 = false;
                    }
                    if (_238)
                    {
                        _277 = 0.0;
                        _278 = 0.0;
                        _279 = false;
                        break;
                    }
                    _277 = (-_218) / (sqrt(_227) + _213);
                    _278 = (-_222) / (sqrt(_228) + _213);
                    _279 = true;
                    break;
                }
                bool _249 = cloudHeight > _207;
                bool _253;
                if (_249)
                {
                    _253 = _153 >= 0.0;
                }
                else
                {
                    _253 = false;
                }
                if (_253)
                {
                    _277 = 0.0;
                    _278 = 0.0;
                    _279 = false;
                    break;
                }
                float _262;
                if (_249)
                {
                    _262 = _218 / (sqrt(_227) - _213);
                }
                else
                {
                    _262 = 0.0;
                }
                bool _266;
                if (_175)
                {
                    _266 = _228 > 0.0;
                }
                else
                {
                    _266 = false;
                }
                float _275;
                if (_266)
                {
                    _275 = _222 / (sqrt(_228) - _213);
                }
                else
                {
                    _275 = sqrt(_227) - _213;
                }
                _277 = _275;
                _278 = _262;
                _279 = _275 > _262;
                break;
            } while(false);
            _138 = _277;
            _141 = _278;
            _281 = !_279;
        }
        else
        {
            _138 = _137;
            _141 = _140;
            _281 = true;
        }
        if (_281)
        {
            _143 = _142;
            _145 = _144;
            _147 = _146;
            continue;
        }
        float _287 = cloudSpans[_185].y * 0.071428574621677398681640625;
        float _299 = max(0.00999999977648258209228515625, min((1.0 + log(max(0.2799999713897705078125 * (_138 / cloudSpans[_185].y), 1.0))) * 0.00434027798473834991455078125, log(_138 / max(_141, 0.001000000047497451305389404296875)) * 0.00434027798473834991455078125));
        float _301 = (_138 - _141) * 0.16666667163372039794921875;
        float _309 = _141 + (min(min(max(_287, _141 * _299), max(_141 * 0.300000011920928955078125, 0.0059999995864927768707275390625)), _301) * 0.800000011920928955078125);
        vec2 _311;
        vec2 _314;
        float _318;
        _311 = _144;
        _314 = vec2(0.0);
        _318 = 1.0;
        vec2 _312;
        vec2 _315;
        float _317;
        float _319;
        float _321;
        float _316 = 0.0;
        float _320 = _309;
        int _322 = 0;
        for (; _322 < 180; _311 = _312, _314 = _315, _316 = _317, _318 = _319, _320 = _321, _322++)
        {
            bool _331;
            if (_320 < _138)
            {
                _331 = _318 < 0.00999999977648258209228515625;
            }
            else
            {
                _331 = true;
            }
            if (_331)
            {
                break;
            }
            float _339 = min(min(max(_287, _320 * _299), max(_320 * 0.300000011920928955078125, 0.0059999995864927768707275390625)), _301);
            vec2 _341 = _135.xz * _320;
            float _788;
            do
            {
                if (_320 <= 70.0)
                {
                    _788 = 0.0;
                    break;
                }
                float _350 = _320 * 0.00179999996908009052276611328125;
                float _354 = clamp(_320 / max(abs(cloudHeight - cloudSpans[_185].x), 0.00999999977648258209228515625), 1.0, 10.0);
                vec2 _358 = _341 / vec2(max(length(_341), 0.001000000047497451305389404296875));
                float _366 = smoothstep(2.0, 5.0, (_350 * sqrt(_354)) / (0.0078125 / cloudMaps[_185].z));
                float _369 = _341.x;
                float _373 = _341.y;
                vec4 _379 = sin(((cloudWeather[0] * _369) + (cloudWeather[1] * _373)) + cloudWeather[2]);
                int _397 = _185 * 8;
                float _401 = (dot(_379, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _369) + (cloudWeather[4] * _373)) + cloudWeather[5]) + (_379.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_397 + 1].w;
                float _568;
                if (_366 < 1.0)
                {
                    vec2 _406 = _358 * (_350 * _354);
                    vec2 _411 = vec2(-_358.y, _358.x) * _350;
                    vec2 _412 = _406 * 0.375;
                    vec2 _414 = _411 * 0.125;
                    vec2 _415 = (_341 + _412) + _414;
                    bool _420 = _185 < 2;
                    vec4 _428;
                    if (_420)
                    {
                        _428 = cloudWays;
                    }
                    else
                    {
                        _428 = cloudMoreWays;
                    }
                    bool _430 = (_185 - 2 * (_185 / 2)) == 0;
                    vec2 _436;
                    if (_430)
                    {
                        _436 = _428.xy;
                    }
                    else
                    {
                        _436 = _428.zw;
                    }
                    vec4 _121 = textureLod(cloudMap, cloudMaps[_185].xy + (vec2(dot(_415, _436) * cloudMaps[_185].w, dot(_415, vec2(-_436.y, _436.x))) * cloudMaps[_185].z), 0.0);
                    uint _451 = uint(_185);
                    vec2 _458 = (_341 - _412) - _414;
                    vec4 _468;
                    if (_420)
                    {
                        _468 = cloudWays;
                    }
                    else
                    {
                        _468 = cloudMoreWays;
                    }
                    vec2 _474;
                    if (_430)
                    {
                        _474 = _468.xy;
                    }
                    else
                    {
                        _474 = _468.zw;
                    }
                    vec4 _120 = textureLod(cloudMap, cloudMaps[_185].xy + (vec2(dot(_458, _474) * cloudMaps[_185].w, dot(_458, vec2(-_474.y, _474.x))) * cloudMaps[_185].z), 0.0);
                    vec2 _493 = _406 * 0.125;
                    vec2 _495 = _411 * 0.375;
                    vec2 _496 = (_341 + _493) - _495;
                    vec4 _506;
                    if (_420)
                    {
                        _506 = cloudWays;
                    }
                    else
                    {
                        _506 = cloudMoreWays;
                    }
                    vec2 _512;
                    if (_430)
                    {
                        _512 = _506.xy;
                    }
                    else
                    {
                        _512 = _506.zw;
                    }
                    vec4 _119 = textureLod(cloudMap, cloudMaps[_185].xy + (vec2(dot(_496, _512) * cloudMaps[_185].w, dot(_496, vec2(-_512.y, _512.x))) * cloudMaps[_185].z), 0.0);
                    vec2 _532 = (_341 - _493) + _495;
                    vec4 _542;
                    if (_420)
                    {
                        _542 = cloudWays;
                    }
                    else
                    {
                        _542 = cloudMoreWays;
                    }
                    vec2 _548;
                    if (_430)
                    {
                        _548 = _542.xy;
                    }
                    else
                    {
                        _548 = _542.zw;
                    }
                    vec4 _118 = textureLod(cloudMap, cloudMaps[_185].xy + (vec2(dot(_532, _548) * cloudMaps[_185].w, dot(_532, vec2(-_548.y, _548.x))) * cloudMaps[_185].z), 0.0);
                    _568 = (((clamp((_121[_451] - 4.0) + _401, 0.0, 1.0) + clamp((_120[_451] - 4.0) + _401, 0.0, 1.0)) + clamp((_119[_451] - 4.0) + _401, 0.0, 1.0)) + clamp((_118[_451] - 4.0) + _401, 0.0, 1.0)) * 0.25;
                }
                else
                {
                    _568 = 0.0;
                }
                float _713;
                if (_366 > 0.0)
                {
                    vec4 _587;
                    if (_185 < 2)
                    {
                        _587 = cloudWays;
                    }
                    else
                    {
                        _587 = cloudMoreWays;
                    }
                    vec2 _595;
                    if ((_185 - 2 * (_185 / 2)) == 0)
                    {
                        _595 = _587.xy;
                    }
                    else
                    {
                        _595 = _587.zw;
                    }
                    vec3 _611 = vec3(vec2(cloudSuns[_397 + 5].w, cloudSuns[_397 + 6].w) + (vec2(dot(_341, _595) * cloudMaps[_185].w, dot(_341, vec2(-_595.y, _595.x))) * (cloudMaps[_185].z * 0.125)), 0.0);
                    vec3 _614 = fract((_611 * 12.0) + vec3(0.4000000059604644775390625));
                    float _616 = _614.z * 64.0;
                    float _618 = min(floor(_616), 63.0);
                    vec4 _632 = textureLod(cloudNoise, (((vec2(_618 - 8.0 * trunc(_618 / 8.0), floor(_618 * 0.125)) * 66.0) + vec2(1.0)) + (_614.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _641 = fract((_611 * 3.0) + vec3(0.2700000107288360595703125));
                    float _643 = _641.z * 64.0;
                    float _645 = min(floor(_643), 63.0);
                    vec4 _659 = textureLod(cloudNoise, (((vec2(_645 - 8.0 * trunc(_645 / 8.0), floor(_645 * 0.125)) * 66.0) + vec2(1.0)) + (_641.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _669 = fract(_611 + vec3(0.61000001430511474609375));
                    float _671 = _669.z * 64.0;
                    float _673 = min(floor(_671), 63.0);
                    vec4 _687 = textureLod(cloudNoise, (((vec2(_673 - 8.0 * trunc(_673 / 8.0), floor(_673 * 0.125)) * 66.0) + vec2(1.0)) + (_669.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _701 = max(cloudSuns[_397 + 4].w, 0.00999999977648258209228515625);
                    _713 = mix(_568, smoothstep(-_701, _701, ((cloudSuns[_397 + 3].w + _401) - 0.5) + ((((((mix(_632.xy, _632.zw, vec2(_616 - _618)).x + (mix(_659.xy, _659.zw, vec2(_643 - _645)).x * 0.800000011920928955078125)) + (mix(_687.xy, _687.zw, vec2(_671 - _673)).x * 0.60000002384185791015625)) * 0.4166666567325592041015625) - 0.5) * _701) * 3.0)), _366);
                }
                else
                {
                    _713 = _568;
                }
                vec4 _729;
                if (_185 < 2)
                {
                    _729 = cloudWays;
                }
                else
                {
                    _729 = cloudMoreWays;
                }
                vec2 _737;
                if ((_185 - 2 * (_185 / 2)) == 0)
                {
                    _737 = _729.xy;
                }
                else
                {
                    _737 = _729.zw;
                }
                vec3 _756 = fract((vec3(vec2(cloudSuns[_397 + 5].w, cloudSuns[_397 + 6].w) + (vec2(dot(_341, _737) * cloudMaps[_185].w, dot(_341, vec2(-_737.y, _737.x))) * (cloudMaps[_185].z * 0.125)), 0.0) * 39.0) + vec3(0.310000002384185791015625));
                float _758 = _756.z * 64.0;
                float _760 = min(floor(_758), 63.0);
                vec4 _774 = textureLod(cloudNoise, (((vec2(_760 - 8.0 * trunc(_760 / 8.0), floor(_760 * 0.125)) * 66.0) + vec2(1.0)) + (_756.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _788 = clamp(_713 + ((((mix(_774.xy, _774.zw, vec2(_758 - _760)).x - 0.5) * 2.400000095367431640625) * _713) * (1.0 - _713)), 0.0, 1.0);
                break;
            } while(false);
            vec3 _789 = _135 * _320;
            float _792 = cloudRadius + cloudHeight;
            float _796 = _320 * (((2.0 * _792) * _153) + _320);
            float _1009;
            do
            {
                float _808 = (cloudHeight + (_796 / (sqrt(max((_792 * _792) + _796, 0.0)) + _792))) - cloudSpans[_185].x;
                float _810 = _808 / cloudSpans[_185].y;
                bool _815;
                if (_810 > 0.0)
                {
                    _815 = _810 >= 1.0;
                }
                else
                {
                    _815 = true;
                }
                if (_815)
                {
                    _1009 = 0.0;
                    break;
                }
                vec2 _821 = _789.xz;
                bool _822 = _185 < 2;
                vec4 _830;
                if (_822)
                {
                    _830 = cloudWays;
                }
                else
                {
                    _830 = cloudMoreWays;
                }
                bool _832 = (_185 - 2 * (_185 / 2)) == 0;
                vec2 _838;
                if (_832)
                {
                    _838 = _830.xy;
                }
                else
                {
                    _838 = _830.zw;
                }
                float _853 = smoothstep(70.0, 260.0, _320);
                float _882;
                if (_853 > 0.0)
                {
                    float _858 = mix(0.4000000059604644775390625, 1.0, _788);
                    float _867 = ((_788 * 0.949999988079071044921875) * clamp(_810 * 9.0, 0.0, 1.0)) * clamp((_858 - _810) / (_858 * 0.550000011920928955078125), 0.0, 1.0);
                    float _868 = _867 * 0.5;
                    _882 = mix(min((-log(1.0 - (0.9900000095367431640625 * _867))) / max((cloudSpans[_185].y * cloudSpans[_185].z) * 0.5, 0.001000000047497451305389404296875), _868), _868, pow(_867, 8.0));
                }
                else
                {
                    _882 = 0.0;
                }
                if (_853 >= 1.0)
                {
                    _1009 = _882;
                    break;
                }
                float _888 = _789.x;
                float _892 = _789.z;
                vec4 _898 = sin(((cloudWeather[0] * _888) + (cloudWeather[1] * _892)) + cloudWeather[2]);
                int _916 = _185 * 8;
                vec4 _932;
                if (_822)
                {
                    _932 = cloudWays;
                }
                else
                {
                    _932 = cloudMoreWays;
                }
                vec2 _938;
                if (_832)
                {
                    _938 = _932.xy;
                }
                else
                {
                    _938 = _932.zw;
                }
                vec4 _117 = textureLod(cloudMap, cloudMaps[_185].xy + (vec2(dot(_821, _938) * cloudMaps[_185].w, dot(_821, vec2(-_938.y, _938.x))) * cloudMaps[_185].z), 0.0);
                float _958 = clamp((_117[uint(_185)] - 4.0) + ((dot(_898, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _888) + (cloudWeather[4] * _892)) + cloudWeather[5]) + (_898.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_916 + 1].w), 0.0, 1.0);
                float _959 = mix(0.25, 1.0, _958);
                float _973 = (clamp(((_958 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_916].w, 0.0, 1.0) * clamp(_810 * 9.0, 0.0, 1.0)) * clamp((_959 - _810) / (_959 * 0.550000011920928955078125), 0.0, 1.0);
                if (_973 <= 0.0199999995529651641845703125)
                {
                    _1009 = _882 * _853;
                    break;
                }
                vec3 _978 = fract(cloudShapes[_185].xyz + (vec3(dot(_821, _838) * cloudMaps[_185].w, dot(_821, vec2(-_838.y, _838.x)), _808) * cloudShapes[_185].w));
                float _980 = _978.z * 64.0;
                float _982 = min(floor(_980), 63.0);
                vec4 _996 = textureLod(cloudNoise, (((vec2(_982 - 8.0 * trunc(_982 / 8.0), floor(_982 * 0.125)) * 66.0) + vec2(1.0)) + (_978.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _1009 = mix(clamp(((mix(_996.xy, _996.zw, vec2(_980 - _982)).x - 1.0) + _973) / max(_973, 0.0500000007450580596923828125), 0.0, 1.0), _882, _853);
                break;
            } while(false);
            if (_1009 <= 0.0)
            {
                _312 = _311;
                _315 = _314;
                _317 = 0.0;
                _319 = _318;
                _321 = _320 + (_339 * 1.60000002384185791015625);
                continue;
            }
            float _1021 = (_316 > 0.0) ? _316 : 1.0;
            float _1024 = (_339 * _1021) * mix(1.0, 1.0, _318);
            float _1032 = exp(((-(_1009 * smoothstep(0.0, cloudSuns[2].w + 9.9999997473787516355514526367188e-06, _320))) * cloudSpans[_185].z) * _1024);
            float _1034 = _318 * (1.0 - _1032);
            float _1047;
            if (_311.x > 0.0)
            {
                _1047 = _311.x;
            }
            else
            {
                _1047 = max(_320, 9.9999997473787516355514526367188e-05);
            }
            float _1048 = _320 + _1024;
            float _1055;
            if ((_1034 * _142) > 0.00999999977648258209228515625)
            {
                _1055 = _1048;
            }
            else
            {
                _1055 = _311.y;
            }
            _312 = vec2(_1047, _1055);
            _315 = _314 + (vec2(_320 + (_1024 * 0.5), 1.0) * _1034);
            _317 = min(_1021 * 1.60000002384185791015625, 1.0);
            _319 = _318 * _1032;
            _321 = _1048;
        }
        float _1068;
        vec2 _1069;
        if (_314.y > 0.0)
        {
            _1068 = _142 * _318;
            _1069 = _146 + ((vec2(_314.x / _314.y, 1.0) * _314.y) * _142);
        }
        else
        {
            _1068 = _142;
            _1069 = _146;
        }
        _143 = _1068;
        _145 = _311;
        _147 = _1069;
    }
    float _1077;
    if (_146.y > 0.001000000047497451305389404296875)
    {
        _1077 = _146.x / _146.y;
    }
    else
    {
        _1077 = 0.0;
    }
    finalColor = vec4(_1077, min(_144.x, _1077), max(_144.y, _1077), 1.0);
}
