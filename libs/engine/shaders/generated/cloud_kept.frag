// Made from cloud_kept.frag.hlsl by tools/build_shaders.py; edit that file instead. 079c9f73606147ee
float _178;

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
uniform vec4 gridPlace;

uniform sampler2D cloudMap;
uniform sampler2D cloudNoise;
uniform sampler2D towerShapes;

in vec2 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec2 _219 = (pass_TEXCOORD0 * 2.0) - vec2(1.0);
    float _220 = _219.x;
    vec2 _231;
    if (abs(_220) > 1.0)
    {
        _231 = vec2(((_220 < 0.0) ? (-2.0) : 2.0) - _220, -_219.y);
    }
    else
    {
        _231 = _219;
    }
    vec2 _243;
    if (abs(_231.y) > 1.0)
    {
        _243 = vec2(-_231.x, ((_231.y < 0.0) ? (-2.0) : 2.0) - _231.y);
    }
    else
    {
        _243 = _231;
    }
    float _249 = (1.0 - abs(_243.x)) - abs(_243.y);
    vec3 _250 = vec3(_243.x, _249, _243.y);
    vec3 _264;
    if (_249 < 0.0)
    {
        vec2 _262 = (vec2(1.0) - abs(_243.yx)) * vec2((_243.x < 0.0) ? (-1.0) : 1.0, (_243.y < 0.0) ? (-1.0) : 1.0);
        _264 = vec3(_262.x, _250.y, _262.y);
    }
    else
    {
        _264 = _250;
    }
    vec3 _265 = normalize(_264);
    float _266 = _265.y;
    float _272 = float(int(sign(_266))) * pow(abs(_266), 1.66666662693023681640625);
    float _280 = sqrt(max(1.0 - (_272 * _272), 0.0)) / max(length(_265.xz), 9.9999997473787516355514526367188e-06);
    vec3 _285 = vec3(_265.x * _280, _272, _265.z * _280);
    float _288 = dot(_285, sunDirection);
    float _289 = min(_288, 0.99940001964569091796875);
    vec3 _321 = vec3((0.00043010161607526242733001708984375 / pow(max(1.9892292022705078125 - (1.98919999599456787109375 * _289), 9.9999997473787516355514526367188e-05), 1.5)) + ((0.02566655538976192474365234375 / pow(max(1.3525984287261962890625 - (1.18760001659393310546875 * _289), 9.9999997473787516355514526367188e-05), 1.5)) * (0.0608999989926815032958984375 + ((1.6521999835968017578125 * _289) * _289))), (0.102192811667919158935546875 / pow(max(1.31337606906890869140625 - (1.1196000576019287109375 * _289), 9.9999997473787516355514526367188e-05), 1.5)) + (0.01720956526696681976318359375 / pow(max(1.05973136425018310546875 - ((-0.488799989223480224609375) * _289), 9.9999997473787516355514526367188e-05), 1.5)), 0.0291106365621089935302734375 / pow(max(1.01157772541046142578125 - (0.215200006961822509765625 * _289), 9.9999997473787516355514526367188e-05), 1.5));
    vec4 _330;
    _330 = vec4(0.0);
    float _324;
    float _327;
    float _329;
    vec4 _331;
    float _323;
    float _326;
    float _328 = 1.0;
    int _332 = 0;
    for (; _332 < 4; _323 = _324, _326 = _327, _328 = _329, _330 = _331, _332++)
    {
        int _357 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _358 = _272 < 0.0;
        bool _362;
        if (_358)
        {
            _362 = _332 < _357;
        }
        else
        {
            _362 = false;
        }
        int _368;
        if (_362)
        {
            _368 = (_357 - 1) - _332;
        }
        else
        {
            _368 = _332;
        }
        bool _377;
        if (_368 < cloudCount)
        {
            _377 = cloudSpans[_368].z <= 0.0;
        }
        else
        {
            _377 = true;
        }
        bool _382;
        if (!_377)
        {
            _382 = _328 < 0.00999999977648258209228515625;
        }
        else
        {
            _382 = true;
        }
        bool _464;
        if (!_382)
        {
            float _390 = cloudSpans[_368].x + cloudSpans[_368].y;
            float _460;
            float _461;
            bool _462;
            do
            {
                float _396 = (cloudRadius + cloudHeight) * _272;
                float _399 = 2.0 * cloudRadius;
                float _401 = (cloudHeight - _390) * ((cloudHeight + _390) + _399);
                float _405 = (cloudHeight - cloudSpans[_368].x) * ((cloudHeight + cloudSpans[_368].x) + _399);
                float _406 = _396 * _396;
                float _410 = _406 - _401;
                float _411 = _406 - _405;
                if (_410 <= 0.0)
                {
                    _460 = 0.0;
                    _461 = 0.0;
                    _462 = false;
                    break;
                }
                if (cloudHeight < cloudSpans[_368].x)
                {
                    bool _421;
                    if (_358)
                    {
                        _421 = (_406 - (cloudHeight * (cloudHeight + _399))) > 0.0;
                    }
                    else
                    {
                        _421 = false;
                    }
                    if (_421)
                    {
                        _460 = 0.0;
                        _461 = 0.0;
                        _462 = false;
                        break;
                    }
                    _460 = (-_401) / (sqrt(_410) + _396);
                    _461 = (-_405) / (sqrt(_411) + _396);
                    _462 = true;
                    break;
                }
                bool _432 = cloudHeight > _390;
                bool _436;
                if (_432)
                {
                    _436 = _272 >= 0.0;
                }
                else
                {
                    _436 = false;
                }
                if (_436)
                {
                    _460 = 0.0;
                    _461 = 0.0;
                    _462 = false;
                    break;
                }
                float _445;
                if (_432)
                {
                    _445 = _401 / (sqrt(_410) - _396);
                }
                else
                {
                    _445 = 0.0;
                }
                bool _449;
                if (_358)
                {
                    _449 = _411 > 0.0;
                }
                else
                {
                    _449 = false;
                }
                float _458;
                if (_449)
                {
                    _458 = _405 / (sqrt(_411) - _396);
                }
                else
                {
                    _458 = sqrt(_410) - _396;
                }
                _460 = _458;
                _461 = _445;
                _462 = _458 > _445;
                break;
            } while(false);
            _324 = _460;
            _327 = _461;
            _464 = !_462;
        }
        else
        {
            _324 = _323;
            _327 = _326;
            _464 = true;
        }
        if (_464)
        {
            _329 = _328;
            _331 = _330;
            continue;
        }
        float _471 = min(cloudSpans[_368].y * 0.0333333350718021392822265625, 0.02500000037252902984619140625);
        float _483 = max(0.0041666668839752674102783203125, min((1.0 + log(max((_324 * 0.0199999995529651641845703125) / _471, 1.0))) * 0.00244140625, log(_324 / max(_327, 0.001000000047497451305389404296875)) * 0.00244140625));
        float _485 = (_324 - _327) * 0.100000001490116119384765625;
        float _493 = _327 + (min(min(max(_471, _327 * _483), max(_327 * 0.300000011920928955078125, 0.011999999172985553741455078125)), _485) * 0.800000011920928955078125);
        float _496 = cloudRadius + cloudHeight;
        float _503 = clamp(((_496 * sunDirection.y) + (_327 * _288)) / _496, -1.0, 1.0);
        float _512 = (((float(int(sign(_503))) * pow(abs(_503), 0.3333333432674407958984375)) * 0.5) + 0.5) * 7.0;
        int _514 = min(int(_512), 6);
        int _515 = _368 * 8;
        int _516 = _515 + _514;
        vec3 _527 = mix(cloudSuns[_516].xyz, cloudSuns[_516 + 1].xyz, vec3(_512 - float(_514)));
        vec2 _529;
        vec3 _532;
        float _546;
        _529 = vec2(0.0);
        _532 = vec3(0.0);
        _546 = 1.0;
        vec2 _530;
        vec3 _533;
        float _535;
        float _537;
        float _539;
        float _541;
        float _543;
        float _545;
        float _547;
        float _549;
        float _534 = _327;
        float _536 = 0.0;
        float _538 = -1.0;
        float _540 = 0.0;
        float _542 = 0.0;
        float _544 = -1.0;
        float _548 = _493;
        int _550 = 0;
        for (; _550 < 320; _529 = _530, _532 = _533, _534 = _535, _536 = _537, _538 = _539, _540 = _541, _542 = _543, _544 = _545, _546 = _547, _548 = _549, _550++)
        {
            bool _559;
            if (_548 < _324)
            {
                _559 = _546 < 0.00999999977648258209228515625;
            }
            else
            {
                _559 = true;
            }
            if (_559)
            {
                break;
            }
            float _567 = min(min(max(_471, _548 * _483), max(_548 * 0.300000011920928955078125, 0.011999999172985553741455078125)), _485);
            vec2 _568 = _285.xz;
            vec2 _569 = _568 * _548;
            float _1015;
            do
            {
                if (_548 <= 70.0)
                {
                    _1015 = 0.0;
                    break;
                }
                float _578 = _548 * 0.0035000001080334186553955078125;
                float _582 = clamp(_548 / max(abs(cloudHeight - cloudSpans[_368].x), 0.00999999977648258209228515625), 1.0, 10.0);
                vec2 _586 = _569 / vec2(max(length(_569), 0.001000000047497451305389404296875));
                float _594 = smoothstep(2.0, 5.0, (_578 * sqrt(_582)) / (0.0078125 / cloudMaps[_368].z));
                float _597 = _569.x;
                float _601 = _569.y;
                vec4 _607 = sin(((cloudWeather[0] * _597) + (cloudWeather[1] * _601)) + cloudWeather[2]);
                float _628 = (dot(_607, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _597) + (cloudWeather[4] * _601)) + cloudWeather[5]) + (_607.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_515 + 1].w;
                float _795;
                if (_594 < 1.0)
                {
                    vec2 _633 = _586 * (_578 * _582);
                    vec2 _638 = vec2(-_586.y, _586.x) * _578;
                    vec2 _639 = _633 * 0.375;
                    vec2 _641 = _638 * 0.125;
                    vec2 _642 = (_569 + _639) + _641;
                    bool _647 = _368 < 2;
                    vec4 _655;
                    if (_647)
                    {
                        _655 = cloudWays;
                    }
                    else
                    {
                        _655 = cloudMoreWays;
                    }
                    bool _657 = (_368 - 2 * (_368 / 2)) == 0;
                    vec2 _663;
                    if (_657)
                    {
                        _663 = _655.xy;
                    }
                    else
                    {
                        _663 = _655.zw;
                    }
                    vec4 _216 = textureLod(cloudMap, cloudMaps[_368].xy + (vec2(dot(_642, _663) * cloudMaps[_368].w, dot(_642, vec2(-_663.y, _663.x))) * cloudMaps[_368].z), 0.0);
                    uint _678 = uint(_368);
                    vec2 _685 = (_569 - _639) - _641;
                    vec4 _695;
                    if (_647)
                    {
                        _695 = cloudWays;
                    }
                    else
                    {
                        _695 = cloudMoreWays;
                    }
                    vec2 _701;
                    if (_657)
                    {
                        _701 = _695.xy;
                    }
                    else
                    {
                        _701 = _695.zw;
                    }
                    vec4 _215 = textureLod(cloudMap, cloudMaps[_368].xy + (vec2(dot(_685, _701) * cloudMaps[_368].w, dot(_685, vec2(-_701.y, _701.x))) * cloudMaps[_368].z), 0.0);
                    vec2 _720 = _633 * 0.125;
                    vec2 _722 = _638 * 0.375;
                    vec2 _723 = (_569 + _720) - _722;
                    vec4 _733;
                    if (_647)
                    {
                        _733 = cloudWays;
                    }
                    else
                    {
                        _733 = cloudMoreWays;
                    }
                    vec2 _739;
                    if (_657)
                    {
                        _739 = _733.xy;
                    }
                    else
                    {
                        _739 = _733.zw;
                    }
                    vec4 _214 = textureLod(cloudMap, cloudMaps[_368].xy + (vec2(dot(_723, _739) * cloudMaps[_368].w, dot(_723, vec2(-_739.y, _739.x))) * cloudMaps[_368].z), 0.0);
                    vec2 _759 = (_569 - _720) + _722;
                    vec4 _769;
                    if (_647)
                    {
                        _769 = cloudWays;
                    }
                    else
                    {
                        _769 = cloudMoreWays;
                    }
                    vec2 _775;
                    if (_657)
                    {
                        _775 = _769.xy;
                    }
                    else
                    {
                        _775 = _769.zw;
                    }
                    vec4 _213 = textureLod(cloudMap, cloudMaps[_368].xy + (vec2(dot(_759, _775) * cloudMaps[_368].w, dot(_759, vec2(-_775.y, _775.x))) * cloudMaps[_368].z), 0.0);
                    _795 = (((clamp((_216[_678] - 4.0) + _628, 0.0, 1.0) + clamp((_215[_678] - 4.0) + _628, 0.0, 1.0)) + clamp((_214[_678] - 4.0) + _628, 0.0, 1.0)) + clamp((_213[_678] - 4.0) + _628, 0.0, 1.0)) * 0.25;
                }
                else
                {
                    _795 = 0.0;
                }
                float _940;
                if (_594 > 0.0)
                {
                    vec4 _814;
                    if (_368 < 2)
                    {
                        _814 = cloudWays;
                    }
                    else
                    {
                        _814 = cloudMoreWays;
                    }
                    vec2 _822;
                    if ((_368 - 2 * (_368 / 2)) == 0)
                    {
                        _822 = _814.xy;
                    }
                    else
                    {
                        _822 = _814.zw;
                    }
                    vec3 _838 = vec3(vec2(cloudSuns[_515 + 5].w, cloudSuns[_515 + 6].w) + (vec2(dot(_569, _822) * cloudMaps[_368].w, dot(_569, vec2(-_822.y, _822.x))) * (cloudMaps[_368].z * 0.125)), 0.0);
                    vec3 _841 = fract((_838 * 12.0) + vec3(0.4000000059604644775390625));
                    float _843 = _841.z * 64.0;
                    float _845 = min(floor(_843), 63.0);
                    vec4 _859 = textureLod(cloudNoise, (((vec2(_845 - 8.0 * trunc(_845 / 8.0), floor(_845 * 0.125)) * 66.0) + vec2(1.0)) + (_841.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _868 = fract((_838 * 3.0) + vec3(0.2700000107288360595703125));
                    float _870 = _868.z * 64.0;
                    float _872 = min(floor(_870), 63.0);
                    vec4 _886 = textureLod(cloudNoise, (((vec2(_872 - 8.0 * trunc(_872 / 8.0), floor(_872 * 0.125)) * 66.0) + vec2(1.0)) + (_868.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _896 = fract(_838 + vec3(0.61000001430511474609375));
                    float _898 = _896.z * 64.0;
                    float _900 = min(floor(_898), 63.0);
                    vec4 _914 = textureLod(cloudNoise, (((vec2(_900 - 8.0 * trunc(_900 / 8.0), floor(_900 * 0.125)) * 66.0) + vec2(1.0)) + (_896.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _928 = max(cloudSuns[_515 + 4].w, 0.00999999977648258209228515625);
                    _940 = mix(_795, smoothstep(-_928, _928, ((cloudSuns[_515 + 3].w + _628) - 0.5) + ((((((mix(_859.xy, _859.zw, vec2(_843 - _845)).x + (mix(_886.xy, _886.zw, vec2(_870 - _872)).x * 0.800000011920928955078125)) + (mix(_914.xy, _914.zw, vec2(_898 - _900)).x * 0.60000002384185791015625)) * 0.4166666567325592041015625) - 0.5) * _928) * 3.0)), _594);
                }
                else
                {
                    _940 = _795;
                }
                vec4 _956;
                if (_368 < 2)
                {
                    _956 = cloudWays;
                }
                else
                {
                    _956 = cloudMoreWays;
                }
                vec2 _964;
                if ((_368 - 2 * (_368 / 2)) == 0)
                {
                    _964 = _956.xy;
                }
                else
                {
                    _964 = _956.zw;
                }
                vec3 _983 = fract((vec3(vec2(cloudSuns[_515 + 5].w, cloudSuns[_515 + 6].w) + (vec2(dot(_569, _964) * cloudMaps[_368].w, dot(_569, vec2(-_964.y, _964.x))) * (cloudMaps[_368].z * 0.125)), 0.0) * 39.0) + vec3(0.310000002384185791015625));
                float _985 = _983.z * 64.0;
                float _987 = min(floor(_985), 63.0);
                vec4 _1001 = textureLod(cloudNoise, (((vec2(_987 - 8.0 * trunc(_987 / 8.0), floor(_987 * 0.125)) * 66.0) + vec2(1.0)) + (_983.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _1015 = clamp(_940 + ((((mix(_1001.xy, _1001.zw, vec2(_985 - _987)).x - 0.5) * 2.400000095367431640625) * _940) * (1.0 - _940)), 0.0, 1.0);
                break;
            } while(false);
            if (_548 > _544)
            {
                bool _1020 = _548 > (_544 + _567);
                float _1054;
                if (_1020)
                {
                    float _1026 = _569.x;
                    float _1030 = _569.y;
                    vec4 _1036 = sin(((cloudWeather[0] * _1026) + (cloudWeather[1] * _1030)) + cloudWeather[2]);
                    _1054 = dot(_1036, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1026) + (cloudWeather[4] * _1030)) + cloudWeather[5]) + (_1036.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125));
                }
                else
                {
                    _1054 = _542;
                }
                float _1058 = _548 + max(4.0, _567 * 2.0);
                vec2 _1059 = _568 * _1058;
                float _1062 = _1059.x;
                float _1066 = _1059.y;
                vec4 _1072 = sin(((cloudWeather[0] * _1062) + (cloudWeather[1] * _1066)) + cloudWeather[2]);
                _545 = _1058;
                _539 = _1020 ? _548 : _544;
                _543 = dot(_1072, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1062) + (cloudWeather[4] * _1066)) + cloudWeather[5]) + (_1072.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125));
                _541 = _1054;
            }
            else
            {
                _545 = _544;
                _539 = _538;
                _543 = _542;
                _541 = _540;
            }
            float _1093 = mix(_541, _543, (_548 - _539) / (_545 - _539));
            bool _1094 = _368 == 0;
            bool _1100;
            if (_1094)
            {
                _1100 = cloudTowers.z > 0.0;
            }
            else
            {
                _1100 = false;
            }
            vec2 _1193;
            vec2 _1194;
            float _1195;
            float _1196;
            float _1197;
            vec2 _1198;
            float _1199;
            if (_1100)
            {
                vec2 _1110 = floor(cloudTowersAt.xy + (_569 * cloudTowers.y));
                vec4 _1121 = fract((roundEven(fract(_1110 * vec2(0.015625)) * 64.0) + vec2(cloudTowers.w)).xyxy * vec4(0.103100001811981201171875, 0.10300000011920928955078125, 0.097300000488758087158203125, 0.109899997711181640625));
                vec4 _1126 = _1121 + vec4(dot(_1121, _1121.wzxy + vec4(33.3300018310546875)));
                vec4 _1132 = fract((_1126.xxyz + _1126.yzzw) * _1126.zywx);
                vec4 _1134 = fract(_1132 * vec4(61.700000762939453125, 83.3000030517578125, 47.90000152587890625, 71.09999847412109375));
                float _1136 = mix(0.5, 0.7200000286102294921875, _1132.x);
                vec2 _1141 = vec2(0.5) + ((_1132.yz - vec2(0.5)) * (1.0 - _1136));
                float _1148 = _1134.z * 6.283185482025146484375;
                vec2 _1155 = ((_1110 + _1141) - cloudTowersAt.xy) / vec2(cloudTowers.y);
                _1193 = _1110;
                _1194 = _1141;
                _1195 = _1136;
                _1196 = mix(0.60000002384185791015625, 1.0, _1134.x);
                _1197 = floor(_1134.y * 3.999000072479248046875);
                _1198 = vec2(cos(_1148), sin(_1148));
                _1199 = min((((cloudTowers.z * 1.2999999523162841796875) - _1132.w) + ((clamp(textureLod(cloudMap, cloudMaps[0].xy + (vec2(dot(_1155, cloudWays.xy) * cloudMaps[0].w, dot(_1155, vec2(-cloudWays.y, cloudWays.x))) * cloudMaps[0].z), 0.0).x - 4.0, 0.0, 1.0) - 0.5) * 0.300000011920928955078125)) * 3.0, 1.0);
            }
            else
            {
                _1193 = vec2(0.0);
                _1194 = vec2(0.0);
                _1195 = 1.0;
                _1196 = 1.0;
                _1197 = 0.0;
                _1198 = vec2(0.0);
                _1199 = -1.0;
            }
            vec4 _1214;
            float _1215;
            vec3 _1200 = _285 * _548;
            float _1202 = (2.0 * _496) * _272;
            float _1204 = _548 * (_1202 + _548);
            float _1205 = _496 * _496;
            float _1211 = cloudHeight + (_1204 / (sqrt(max(_1205 + _1204, 0.0)) + _496));
            float _1597;
            do
            {
                _1214 = cloudSpans[_368];
                _1215 = _1214.x;
                float _1216 = _1211 - _1215;
                float _1222;
                if (_1094)
                {
                    _1222 = cloudTowers.x;
                }
                else
                {
                    _1222 = 1.0;
                }
                float _1224 = _1216 / (cloudSpans[_368].y * _1222);
                bool _1231;
                if (_1224 > 0.0)
                {
                    _1231 = _1211 >= (_1215 + _1214.y);
                }
                else
                {
                    _1231 = true;
                }
                if (_1231)
                {
                    _1597 = 0.0;
                    break;
                }
                float _1234 = smoothstep(70.0, 260.0, _548);
                bool _1239;
                if (_1234 > 0.0)
                {
                    _1239 = _1224 < 1.0;
                }
                else
                {
                    _1239 = false;
                }
                float _1267;
                if (_1239)
                {
                    float _1243 = mix(0.4000000059604644775390625, 1.0, _1015);
                    float _1252 = ((_1015 * 0.949999988079071044921875) * clamp(_1224 * 9.0, 0.0, 1.0)) * clamp((_1243 - _1224) / (_1243 * 0.550000011920928955078125), 0.0, 1.0);
                    float _1253 = _1252 * 0.5;
                    _1267 = mix(min((-log(1.0 - (0.9900000095367431640625 * _1252))) / max((cloudSpans[_368].y * cloudSpans[_368].z) * 0.5, 0.001000000047497451305389404296875), _1253), _1253, pow(_1252, 8.0));
                }
                else
                {
                    _1267 = 0.0;
                }
                if (_1234 >= 1.0)
                {
                    _1597 = _1267;
                    break;
                }
                float _1338;
                if (_1224 < 1.0)
                {
                    vec2 _1274 = _1200.xz;
                    vec4 _1292;
                    if (_368 < 2)
                    {
                        _1292 = cloudWays;
                    }
                    else
                    {
                        _1292 = cloudMoreWays;
                    }
                    vec2 _1300;
                    if ((_368 - 2 * (_368 / 2)) == 0)
                    {
                        _1300 = _1292.xy;
                    }
                    else
                    {
                        _1300 = _1292.zw;
                    }
                    vec4 _212 = textureLod(cloudMap, cloudMaps[_368].xy + (vec2(dot(_1274, _1300) * cloudMaps[_368].w, dot(_1274, vec2(-_1300.y, _1300.x))) * cloudMaps[_368].z), 0.0);
                    float _1322 = clamp((_212[uint(_368)] - 4.0) + (_1093 * cloudSuns[_515 + 1].w), 0.0, 1.0);
                    float _1323 = mix(0.25, 1.0, _1322);
                    _1338 = (clamp(((_1322 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_515].w, 0.0, 1.0) * clamp(_1224 * 9.0, 0.0, 1.0)) * clamp((_1323 - _1224) / (_1323 * 0.550000011920928955078125), 0.0, 1.0);
                }
                else
                {
                    _1338 = 0.0;
                }
                float _1421;
                if (_1199 > 0.0)
                {
                    float _1420;
                    do
                    {
                        vec2 _1357 = (((cloudTowersAt.xy + (_1200.xz * cloudTowers.y)) - _1193) - _1194) / vec2(_1195);
                        float _1358 = _1357.x;
                        float _1361 = _1357.y;
                        vec3 _1371 = vec3((_1358 * _1198.x) - (_1361 * _1198.y), (_1358 * _1198.y) + (_1361 * _1198.x), ((_1216 / _1214.y) / _1196) - 0.5) + vec3(0.5);
                        bool _1379;
                        if (!any(lessThan(_1371, vec3(0.0))))
                        {
                            _1379 = any(greaterThanEqual(_1371, vec3(1.0)));
                        }
                        else
                        {
                            _1379 = true;
                        }
                        if (_1379)
                        {
                            _1420 = -1.0;
                            break;
                        }
                        float _1385 = max((_1371.z * 64.0) - 0.5, 0.0);
                        float _1390 = floor(_1385) + (floor(_1197 * 0.5) * 64.0);
                        vec4 _1404 = textureLod(towerShapes, (((vec2(_1390 - 16.0 * trunc(_1390 / 16.0), floor(_1390 * 0.0625)) * 66.0) + vec2(1.0)) + (_1371.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                        vec2 _1412;
                        if ((_1197 - 2.0 * trunc(_1197 / 2.0)) < 0.5)
                        {
                            _1412 = _1404.xy;
                        }
                        else
                        {
                            _1412 = _1404.zw;
                        }
                        _1420 = (mix(_1412.x, _1412.y, fract(_1385)) - 1.0) + (_1199 * 0.5);
                        break;
                    } while(false);
                    _1421 = _1420;
                }
                else
                {
                    _1421 = -1.0;
                }
                bool _1426;
                if (_1338 <= 0.0199999995529651641845703125)
                {
                    _1426 = _1421 <= (-0.1500000059604644775390625);
                }
                else
                {
                    _1426 = false;
                }
                if (_1426)
                {
                    _1597 = _1267 * _1234;
                    break;
                }
                vec2 _1430 = _1200.xz;
                vec4 _1439;
                if (_368 < 2)
                {
                    _1439 = cloudWays;
                }
                else
                {
                    _1439 = cloudMoreWays;
                }
                vec2 _1447;
                if ((_368 - 2 * (_368 / 2)) == 0)
                {
                    _1447 = _1439.xy;
                }
                else
                {
                    _1447 = _1439.zw;
                }
                vec3 _1461 = vec3(dot(_1430, _1447) * cloudMaps[_368].w, dot(_1430, vec2(-_1447.y, _1447.x)), _1216) * cloudShapes[_368].w;
                vec3 _1468 = cloudShapes[_368].xyz + vec3(dot(_1461, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_1461, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_1461, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
                vec3 _1469 = fract(_1468);
                float _1471 = _1469.z * 64.0;
                float _1473 = min(floor(_1471), 63.0);
                vec4 _1487 = textureLod(cloudNoise, (((vec2(_1473 - 8.0 * trunc(_1473 / 8.0), floor(_1473 * 0.125)) * 66.0) + vec2(1.0)) + (_1469.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec2 _1492 = mix(_1487.xy, _1487.zw, vec2(_1471 - _1473));
                float _1503;
                if (_1338 > 0.0199999995529651641845703125)
                {
                    _1503 = clamp(((_1492.x - 1.0) + _1338) / max(_1338, 0.0500000007450580596923828125), 0.0, 1.0);
                }
                else
                {
                    _1503 = 0.0;
                }
                float _1514 = mix(max(_1503, clamp((_1421 + ((_1492.x - 0.5) * 0.300000011920928955078125)) * 4.0, 0.0, 1.0) * clamp(_1224 * 9.0, 0.0, 1.0)), _1267, _1234);
                float _1596;
                if (_1514 > 0.0)
                {
                    vec3 _1523 = _1468 * 5.0;
                    vec3 _1524 = fract(_1523);
                    float _1526 = _1524.z * 64.0;
                    float _1528 = min(floor(_1526), 63.0);
                    vec4 _1542 = textureLod(cloudNoise, (((vec2(_1528 - 8.0 * trunc(_1528 / 8.0), floor(_1528 * 0.125)) * 66.0) + vec2(1.0)) + (_1524.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _1551 = fract((_1523 * 3.0) + vec3(0.37000000476837158203125));
                    float _1553 = _1551.z * 64.0;
                    float _1555 = min(floor(_1553), 63.0);
                    vec4 _1569 = textureLod(cloudNoise, (((vec2(_1555 - 8.0 * trunc(_1555 / 8.0), floor(_1555 * 0.125)) * 66.0) + vec2(1.0)) + (_1551.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec2 _1576 = (mix(_1542.xy, _1542.zw, vec2(_1526 - _1528)) * 0.60000002384185791015625) + (mix(_1569.xy, _1569.zw, vec2(_1553 - _1555)) * 0.4000000059604644775390625);
                    float _1591 = (mix(abs((_1576.x * 2.0) - 1.0), 1.0 - ((_1492.y * 0.1500000059604644775390625) + (_1576.y * 0.85000002384185791015625)), clamp(_1224 * 4.0, 0.0, 1.0)) * (_1214.w * clamp(2.0 - (_548 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                    _1596 = clamp((_1514 - _1591) / (1.0 - _1591), 0.0, 1.0);
                }
                else
                {
                    _1596 = _1514;
                }
                _1597 = _1596;
                break;
            } while(false);
            if (_1597 <= 0.0)
            {
                _530 = _529;
                _533 = _532;
                _535 = _548;
                _537 = 0.0;
                _547 = _546;
                _549 = _548 + (_567 * 1.60000002384185791015625);
                continue;
            }
            float _1609 = clamp(min(_567 / _471, cloudSpans[_368].z * _567) - 1.0, 0.0, 1.0);
            bool _1614;
            if (_536 <= 0.0)
            {
                _1614 = _1609 > 0.0;
            }
            else
            {
                _1614 = false;
            }
            float _2413;
            float _2414;
            if (_1614)
            {
                float _1621;
                _1621 = _548;
                float _1619;
                float _1622;
                float _1618 = _534;
                int _1623 = 0;
                for (; _1623 < 4; _1618 = _1619, _1621 = _1622, _1623++)
                {
                    float _1628 = _1618 + _1621;
                    float _1629 = _1628 * 0.5;
                    vec3 _1630 = _285 * _1629;
                    float _1632 = _1629 * (_1202 + _1629);
                    float _1638 = cloudHeight + (_1632 / (sqrt(max(_1205 + _1632, 0.0)) + _496));
                    float _2020;
                    do
                    {
                        float _1641 = _1638 - _1215;
                        float _1647;
                        if (_1094)
                        {
                            _1647 = cloudTowers.x;
                        }
                        else
                        {
                            _1647 = 1.0;
                        }
                        float _1649 = _1641 / (cloudSpans[_368].y * _1647);
                        bool _1656;
                        if (_1649 > 0.0)
                        {
                            _1656 = _1638 >= (_1215 + _1214.y);
                        }
                        else
                        {
                            _1656 = true;
                        }
                        if (_1656)
                        {
                            _2020 = 0.0;
                            break;
                        }
                        float _1659 = smoothstep(70.0, 260.0, _1629);
                        bool _1664;
                        if (_1659 > 0.0)
                        {
                            _1664 = _1649 < 1.0;
                        }
                        else
                        {
                            _1664 = false;
                        }
                        float _1690;
                        if (_1664)
                        {
                            float _1668 = mix(0.4000000059604644775390625, 1.0, _1015);
                            float _1677 = ((_1015 * 0.949999988079071044921875) * clamp(_1649 * 9.0, 0.0, 1.0)) * clamp((_1668 - _1649) / (_1668 * 0.550000011920928955078125), 0.0, 1.0);
                            float _1678 = _1677 * 0.5;
                            _1690 = mix(min((-log(1.0 - (0.9900000095367431640625 * _1677))) / max((cloudSpans[_368].y * cloudSpans[_368].z) * 0.5, 0.001000000047497451305389404296875), _1678), _1678, pow(_1677, 8.0));
                        }
                        else
                        {
                            _1690 = 0.0;
                        }
                        if (_1659 >= 1.0)
                        {
                            _2020 = _1690;
                            break;
                        }
                        float _1761;
                        if (_1649 < 1.0)
                        {
                            vec2 _1697 = _1630.xz;
                            vec4 _1715;
                            if (_368 < 2)
                            {
                                _1715 = cloudWays;
                            }
                            else
                            {
                                _1715 = cloudMoreWays;
                            }
                            vec2 _1723;
                            if ((_368 - 2 * (_368 / 2)) == 0)
                            {
                                _1723 = _1715.xy;
                            }
                            else
                            {
                                _1723 = _1715.zw;
                            }
                            vec4 _211 = textureLod(cloudMap, cloudMaps[_368].xy + (vec2(dot(_1697, _1723) * cloudMaps[_368].w, dot(_1697, vec2(-_1723.y, _1723.x))) * cloudMaps[_368].z), 0.0);
                            float _1745 = clamp((_211[uint(_368)] - 4.0) + (_1093 * cloudSuns[_515 + 1].w), 0.0, 1.0);
                            float _1746 = mix(0.25, 1.0, _1745);
                            _1761 = (clamp(((_1745 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_515].w, 0.0, 1.0) * clamp(_1649 * 9.0, 0.0, 1.0)) * clamp((_1746 - _1649) / (_1746 * 0.550000011920928955078125), 0.0, 1.0);
                        }
                        else
                        {
                            _1761 = 0.0;
                        }
                        float _1844;
                        if (_1199 > 0.0)
                        {
                            float _1843;
                            do
                            {
                                vec2 _1780 = (((cloudTowersAt.xy + (_1630.xz * cloudTowers.y)) - _1193) - _1194) / vec2(_1195);
                                float _1781 = _1780.x;
                                float _1784 = _1780.y;
                                vec3 _1794 = vec3((_1781 * _1198.x) - (_1784 * _1198.y), (_1781 * _1198.y) + (_1784 * _1198.x), ((_1641 / _1214.y) / _1196) - 0.5) + vec3(0.5);
                                bool _1802;
                                if (!any(lessThan(_1794, vec3(0.0))))
                                {
                                    _1802 = any(greaterThanEqual(_1794, vec3(1.0)));
                                }
                                else
                                {
                                    _1802 = true;
                                }
                                if (_1802)
                                {
                                    _1843 = -1.0;
                                    break;
                                }
                                float _1808 = max((_1794.z * 64.0) - 0.5, 0.0);
                                float _1813 = floor(_1808) + (floor(_1197 * 0.5) * 64.0);
                                vec4 _1827 = textureLod(towerShapes, (((vec2(_1813 - 16.0 * trunc(_1813 / 16.0), floor(_1813 * 0.0625)) * 66.0) + vec2(1.0)) + (_1794.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                                vec2 _1835;
                                if ((_1197 - 2.0 * trunc(_1197 / 2.0)) < 0.5)
                                {
                                    _1835 = _1827.xy;
                                }
                                else
                                {
                                    _1835 = _1827.zw;
                                }
                                _1843 = (mix(_1835.x, _1835.y, fract(_1808)) - 1.0) + (_1199 * 0.5);
                                break;
                            } while(false);
                            _1844 = _1843;
                        }
                        else
                        {
                            _1844 = -1.0;
                        }
                        bool _1849;
                        if (_1761 <= 0.0199999995529651641845703125)
                        {
                            _1849 = _1844 <= (-0.1500000059604644775390625);
                        }
                        else
                        {
                            _1849 = false;
                        }
                        if (_1849)
                        {
                            _2020 = _1690 * _1659;
                            break;
                        }
                        vec2 _1853 = _1630.xz;
                        vec4 _1862;
                        if (_368 < 2)
                        {
                            _1862 = cloudWays;
                        }
                        else
                        {
                            _1862 = cloudMoreWays;
                        }
                        vec2 _1870;
                        if ((_368 - 2 * (_368 / 2)) == 0)
                        {
                            _1870 = _1862.xy;
                        }
                        else
                        {
                            _1870 = _1862.zw;
                        }
                        vec3 _1884 = vec3(dot(_1853, _1870) * cloudMaps[_368].w, dot(_1853, vec2(-_1870.y, _1870.x)), _1641) * cloudShapes[_368].w;
                        vec3 _1891 = cloudShapes[_368].xyz + vec3(dot(_1884, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_1884, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_1884, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
                        vec3 _1892 = fract(_1891);
                        float _1894 = _1892.z * 64.0;
                        float _1896 = min(floor(_1894), 63.0);
                        vec4 _1910 = textureLod(cloudNoise, (((vec2(_1896 - 8.0 * trunc(_1896 / 8.0), floor(_1896 * 0.125)) * 66.0) + vec2(1.0)) + (_1892.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec2 _1915 = mix(_1910.xy, _1910.zw, vec2(_1894 - _1896));
                        float _1926;
                        if (_1761 > 0.0199999995529651641845703125)
                        {
                            _1926 = clamp(((_1915.x - 1.0) + _1761) / max(_1761, 0.0500000007450580596923828125), 0.0, 1.0);
                        }
                        else
                        {
                            _1926 = 0.0;
                        }
                        float _1937 = mix(max(_1926, clamp((_1844 + ((_1915.x - 0.5) * 0.300000011920928955078125)) * 4.0, 0.0, 1.0) * clamp(_1649 * 9.0, 0.0, 1.0)), _1690, _1659);
                        float _2019;
                        if (_1937 > 0.0)
                        {
                            vec3 _1946 = _1891 * 5.0;
                            vec3 _1947 = fract(_1946);
                            float _1949 = _1947.z * 64.0;
                            float _1951 = min(floor(_1949), 63.0);
                            vec4 _1965 = textureLod(cloudNoise, (((vec2(_1951 - 8.0 * trunc(_1951 / 8.0), floor(_1951 * 0.125)) * 66.0) + vec2(1.0)) + (_1947.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                            vec3 _1974 = fract((_1946 * 3.0) + vec3(0.37000000476837158203125));
                            float _1976 = _1974.z * 64.0;
                            float _1978 = min(floor(_1976), 63.0);
                            vec4 _1992 = textureLod(cloudNoise, (((vec2(_1978 - 8.0 * trunc(_1978 / 8.0), floor(_1978 * 0.125)) * 66.0) + vec2(1.0)) + (_1974.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                            vec2 _1999 = (mix(_1965.xy, _1965.zw, vec2(_1949 - _1951)) * 0.60000002384185791015625) + (mix(_1992.xy, _1992.zw, vec2(_1976 - _1978)) * 0.4000000059604644775390625);
                            float _2014 = (mix(abs((_1999.x * 2.0) - 1.0), 1.0 - ((_1915.y * 0.1500000059604644775390625) + (_1999.y * 0.85000002384185791015625)), clamp(_1649 * 4.0, 0.0, 1.0)) * (_1214.w * clamp(2.0 - (_1628 * 0.0333333350718021392822265625), 0.0, 1.0))) * 0.699999988079071044921875;
                            _2019 = clamp((_1937 - _2014) / (1.0 - _2014), 0.0, 1.0);
                        }
                        else
                        {
                            _2019 = _1937;
                        }
                        _2020 = _2019;
                        break;
                    } while(false);
                    bool _2021 = _2020 > 0.0;
                    _1619 = _2021 ? _1618 : _1629;
                    _1622 = _2021 ? _1629 : _1621;
                }
                vec3 _2022 = _285 * _1621;
                float _2024 = _1621 * (_1202 + _1621);
                float _2030 = cloudHeight + (_2024 / (sqrt(max(_1205 + _2024, 0.0)) + _496));
                float _2412;
                do
                {
                    float _2033 = _2030 - _1215;
                    float _2039;
                    if (_1094)
                    {
                        _2039 = cloudTowers.x;
                    }
                    else
                    {
                        _2039 = 1.0;
                    }
                    float _2041 = _2033 / (cloudSpans[_368].y * _2039);
                    bool _2048;
                    if (_2041 > 0.0)
                    {
                        _2048 = _2030 >= (_1215 + _1214.y);
                    }
                    else
                    {
                        _2048 = true;
                    }
                    if (_2048)
                    {
                        _2412 = 0.0;
                        break;
                    }
                    float _2051 = smoothstep(70.0, 260.0, _1621);
                    bool _2056;
                    if (_2051 > 0.0)
                    {
                        _2056 = _2041 < 1.0;
                    }
                    else
                    {
                        _2056 = false;
                    }
                    float _2082;
                    if (_2056)
                    {
                        float _2060 = mix(0.4000000059604644775390625, 1.0, _1015);
                        float _2069 = ((_1015 * 0.949999988079071044921875) * clamp(_2041 * 9.0, 0.0, 1.0)) * clamp((_2060 - _2041) / (_2060 * 0.550000011920928955078125), 0.0, 1.0);
                        float _2070 = _2069 * 0.5;
                        _2082 = mix(min((-log(1.0 - (0.9900000095367431640625 * _2069))) / max((cloudSpans[_368].y * cloudSpans[_368].z) * 0.5, 0.001000000047497451305389404296875), _2070), _2070, pow(_2069, 8.0));
                    }
                    else
                    {
                        _2082 = 0.0;
                    }
                    if (_2051 >= 1.0)
                    {
                        _2412 = _2082;
                        break;
                    }
                    float _2153;
                    if (_2041 < 1.0)
                    {
                        vec2 _2089 = _2022.xz;
                        vec4 _2107;
                        if (_368 < 2)
                        {
                            _2107 = cloudWays;
                        }
                        else
                        {
                            _2107 = cloudMoreWays;
                        }
                        vec2 _2115;
                        if ((_368 - 2 * (_368 / 2)) == 0)
                        {
                            _2115 = _2107.xy;
                        }
                        else
                        {
                            _2115 = _2107.zw;
                        }
                        vec4 _210 = textureLod(cloudMap, cloudMaps[_368].xy + (vec2(dot(_2089, _2115) * cloudMaps[_368].w, dot(_2089, vec2(-_2115.y, _2115.x))) * cloudMaps[_368].z), 0.0);
                        float _2137 = clamp((_210[uint(_368)] - 4.0) + (_1093 * cloudSuns[_515 + 1].w), 0.0, 1.0);
                        float _2138 = mix(0.25, 1.0, _2137);
                        _2153 = (clamp(((_2137 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_515].w, 0.0, 1.0) * clamp(_2041 * 9.0, 0.0, 1.0)) * clamp((_2138 - _2041) / (_2138 * 0.550000011920928955078125), 0.0, 1.0);
                    }
                    else
                    {
                        _2153 = 0.0;
                    }
                    float _2236;
                    if (_1199 > 0.0)
                    {
                        float _2235;
                        do
                        {
                            vec2 _2172 = (((cloudTowersAt.xy + (_2022.xz * cloudTowers.y)) - _1193) - _1194) / vec2(_1195);
                            float _2173 = _2172.x;
                            float _2176 = _2172.y;
                            vec3 _2186 = vec3((_2173 * _1198.x) - (_2176 * _1198.y), (_2173 * _1198.y) + (_2176 * _1198.x), ((_2033 / _1214.y) / _1196) - 0.5) + vec3(0.5);
                            bool _2194;
                            if (!any(lessThan(_2186, vec3(0.0))))
                            {
                                _2194 = any(greaterThanEqual(_2186, vec3(1.0)));
                            }
                            else
                            {
                                _2194 = true;
                            }
                            if (_2194)
                            {
                                _2235 = -1.0;
                                break;
                            }
                            float _2200 = max((_2186.z * 64.0) - 0.5, 0.0);
                            float _2205 = floor(_2200) + (floor(_1197 * 0.5) * 64.0);
                            vec4 _2219 = textureLod(towerShapes, (((vec2(_2205 - 16.0 * trunc(_2205 / 16.0), floor(_2205 * 0.0625)) * 66.0) + vec2(1.0)) + (_2186.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                            vec2 _2227;
                            if ((_1197 - 2.0 * trunc(_1197 / 2.0)) < 0.5)
                            {
                                _2227 = _2219.xy;
                            }
                            else
                            {
                                _2227 = _2219.zw;
                            }
                            _2235 = (mix(_2227.x, _2227.y, fract(_2200)) - 1.0) + (_1199 * 0.5);
                            break;
                        } while(false);
                        _2236 = _2235;
                    }
                    else
                    {
                        _2236 = -1.0;
                    }
                    bool _2241;
                    if (_2153 <= 0.0199999995529651641845703125)
                    {
                        _2241 = _2236 <= (-0.1500000059604644775390625);
                    }
                    else
                    {
                        _2241 = false;
                    }
                    if (_2241)
                    {
                        _2412 = _2082 * _2051;
                        break;
                    }
                    vec2 _2245 = _2022.xz;
                    vec4 _2254;
                    if (_368 < 2)
                    {
                        _2254 = cloudWays;
                    }
                    else
                    {
                        _2254 = cloudMoreWays;
                    }
                    vec2 _2262;
                    if ((_368 - 2 * (_368 / 2)) == 0)
                    {
                        _2262 = _2254.xy;
                    }
                    else
                    {
                        _2262 = _2254.zw;
                    }
                    vec3 _2276 = vec3(dot(_2245, _2262) * cloudMaps[_368].w, dot(_2245, vec2(-_2262.y, _2262.x)), _2033) * cloudShapes[_368].w;
                    vec3 _2283 = cloudShapes[_368].xyz + vec3(dot(_2276, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_2276, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_2276, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
                    vec3 _2284 = fract(_2283);
                    float _2286 = _2284.z * 64.0;
                    float _2288 = min(floor(_2286), 63.0);
                    vec4 _2302 = textureLod(cloudNoise, (((vec2(_2288 - 8.0 * trunc(_2288 / 8.0), floor(_2288 * 0.125)) * 66.0) + vec2(1.0)) + (_2284.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec2 _2307 = mix(_2302.xy, _2302.zw, vec2(_2286 - _2288));
                    float _2318;
                    if (_2153 > 0.0199999995529651641845703125)
                    {
                        _2318 = clamp(((_2307.x - 1.0) + _2153) / max(_2153, 0.0500000007450580596923828125), 0.0, 1.0);
                    }
                    else
                    {
                        _2318 = 0.0;
                    }
                    float _2329 = mix(max(_2318, clamp((_2236 + ((_2307.x - 0.5) * 0.300000011920928955078125)) * 4.0, 0.0, 1.0) * clamp(_2041 * 9.0, 0.0, 1.0)), _2082, _2051);
                    float _2411;
                    if (_2329 > 0.0)
                    {
                        vec3 _2338 = _2283 * 5.0;
                        vec3 _2339 = fract(_2338);
                        float _2341 = _2339.z * 64.0;
                        float _2343 = min(floor(_2341), 63.0);
                        vec4 _2357 = textureLod(cloudNoise, (((vec2(_2343 - 8.0 * trunc(_2343 / 8.0), floor(_2343 * 0.125)) * 66.0) + vec2(1.0)) + (_2339.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec3 _2366 = fract((_2338 * 3.0) + vec3(0.37000000476837158203125));
                        float _2368 = _2366.z * 64.0;
                        float _2370 = min(floor(_2368), 63.0);
                        vec4 _2384 = textureLod(cloudNoise, (((vec2(_2370 - 8.0 * trunc(_2370 / 8.0), floor(_2370 * 0.125)) * 66.0) + vec2(1.0)) + (_2366.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec2 _2391 = (mix(_2357.xy, _2357.zw, vec2(_2341 - _2343)) * 0.60000002384185791015625) + (mix(_2384.xy, _2384.zw, vec2(_2368 - _2370)) * 0.4000000059604644775390625);
                        float _2406 = (mix(abs((_2391.x * 2.0) - 1.0), 1.0 - ((_2307.y * 0.1500000059604644775390625) + (_2391.y * 0.85000002384185791015625)), clamp(_2041 * 4.0, 0.0, 1.0)) * (_1214.w * clamp(2.0 - (_1621 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                        _2411 = clamp((_2329 - _2406) / (1.0 - _2406), 0.0, 1.0);
                    }
                    else
                    {
                        _2411 = _2329;
                    }
                    _2412 = _2411;
                    break;
                } while(false);
                _2413 = _2412;
                _2414 = _1621;
            }
            else
            {
                _2413 = _1597;
                _2414 = _548;
            }
            float _2420;
            if (_536 > 0.0)
            {
                _2420 = _536;
            }
            else
            {
                _2420 = mix(1.0, 0.20000000298023223876953125, _1609);
            }
            vec3 _2421 = _285 * _2414;
            float _2423 = _2414 * (_1202 + _2414);
            float _2429 = cloudHeight + (_2423 / (sqrt(max(_1205 + _2423, 0.0)) + _496));
            float _2432 = (_567 * _2420) * mix(1.0, 1.0, _546);
            float _2438 = exp(((-_2413) * cloudSpans[_368].z) * _2432);
            float _2440 = _546 * (1.0 - _2438);
            float _2447;
            if (_1094)
            {
                _2447 = cloudTowers.x;
            }
            else
            {
                _2447 = 1.0;
            }
            float _2451 = _1214.y * 0.0350000001490116119384765625;
            float _2453_copy;
            float _2457;
            _2457 = 0.0;
            float _2454;
            float _2458;
            float _2453 = _2451;
            float _2456 = 0.0;
            int _2459 = 0;
            for (; _2459 < 5; _2453_copy = _2453, _2453 = _2454, _2456 = _2453_copy, _2457 = _2458, _2459++)
            {
                float _2465 = (_2456 + _2453) * 0.5;
                vec3 _2467 = _2421 + (sunDirection * _2465);
                float _2469 = _2429 + (sunDirection.y * _2465);
                float _2853;
                do
                {
                    float _2473 = _2469 - _1215;
                    float _2479;
                    if (_1094)
                    {
                        _2479 = cloudTowers.x;
                    }
                    else
                    {
                        _2479 = 1.0;
                    }
                    float _2481 = _2473 / (cloudSpans[_368].y * _2479);
                    bool _2487;
                    if (_2481 > 0.0)
                    {
                        _2487 = _2469 >= (_1215 + _1214.y);
                    }
                    else
                    {
                        _2487 = true;
                    }
                    if (_2487)
                    {
                        _2853 = 0.0;
                        break;
                    }
                    float _2490 = smoothstep(70.0, 260.0, _2414);
                    bool _2495;
                    if (_2490 > 0.0)
                    {
                        _2495 = _2481 < 1.0;
                    }
                    else
                    {
                        _2495 = false;
                    }
                    float _2521;
                    if (_2495)
                    {
                        float _2499 = mix(0.4000000059604644775390625, 1.0, _1015);
                        float _2508 = ((_1015 * 0.949999988079071044921875) * clamp(_2481 * 9.0, 0.0, 1.0)) * clamp((_2499 - _2481) / (_2499 * 0.550000011920928955078125), 0.0, 1.0);
                        float _2509 = _2508 * 0.5;
                        _2521 = mix(min((-log(1.0 - (0.9900000095367431640625 * _2508))) / max((cloudSpans[_368].y * cloudSpans[_368].z) * 0.5, 0.001000000047497451305389404296875), _2509), _2509, pow(_2508, 8.0));
                    }
                    else
                    {
                        _2521 = 0.0;
                    }
                    if (_2490 >= 1.0)
                    {
                        _2853 = _2521;
                        break;
                    }
                    float _2592;
                    if (_2481 < 1.0)
                    {
                        vec2 _2528 = _2467.xz;
                        vec4 _2546;
                        if (_368 < 2)
                        {
                            _2546 = cloudWays;
                        }
                        else
                        {
                            _2546 = cloudMoreWays;
                        }
                        vec2 _2554;
                        if ((_368 - 2 * (_368 / 2)) == 0)
                        {
                            _2554 = _2546.xy;
                        }
                        else
                        {
                            _2554 = _2546.zw;
                        }
                        vec4 _209 = textureLod(cloudMap, cloudMaps[_368].xy + (vec2(dot(_2528, _2554) * cloudMaps[_368].w, dot(_2528, vec2(-_2554.y, _2554.x))) * cloudMaps[_368].z), 0.0);
                        float _2576 = clamp((_209[uint(_368)] - 4.0) + (_1093 * cloudSuns[_515 + 1].w), 0.0, 1.0);
                        float _2577 = mix(0.25, 1.0, _2576);
                        _2592 = (clamp(((_2576 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_515].w, 0.0, 1.0) * clamp(_2481 * 9.0, 0.0, 1.0)) * clamp((_2577 - _2481) / (_2577 * 0.550000011920928955078125), 0.0, 1.0);
                    }
                    else
                    {
                        _2592 = 0.0;
                    }
                    float _2674;
                    if (_1199 > 0.0)
                    {
                        float _2673;
                        do
                        {
                            vec2 _2610 = (((cloudTowersAt.xy + (_2467.xz * cloudTowers.y)) - _1193) - _1194) / vec2(_1195);
                            float _2611 = _2610.x;
                            float _2614 = _2610.y;
                            vec3 _2624 = vec3((_2611 * _1198.x) - (_2614 * _1198.y), (_2611 * _1198.y) + (_2614 * _1198.x), ((_2473 / _1214.y) / _1196) - 0.5) + vec3(0.5);
                            bool _2632;
                            if (!any(lessThan(_2624, vec3(0.0))))
                            {
                                _2632 = any(greaterThanEqual(_2624, vec3(1.0)));
                            }
                            else
                            {
                                _2632 = true;
                            }
                            if (_2632)
                            {
                                _2673 = -1.0;
                                break;
                            }
                            float _2638 = max((_2624.z * 64.0) - 0.5, 0.0);
                            float _2643 = floor(_2638) + (floor(_1197 * 0.5) * 64.0);
                            vec4 _2657 = textureLod(towerShapes, (((vec2(_2643 - 16.0 * trunc(_2643 / 16.0), floor(_2643 * 0.0625)) * 66.0) + vec2(1.0)) + (_2624.xy * 64.0)) * vec2(0.000946969725191593170166015625, 0.00189393945038318634033203125), 0.0);
                            vec2 _2665;
                            if ((_1197 - 2.0 * trunc(_1197 / 2.0)) < 0.5)
                            {
                                _2665 = _2657.xy;
                            }
                            else
                            {
                                _2665 = _2657.zw;
                            }
                            _2673 = (mix(_2665.x, _2665.y, fract(_2638)) - 1.0) + (_1199 * 0.5);
                            break;
                        } while(false);
                        _2674 = _2673;
                    }
                    else
                    {
                        _2674 = -1.0;
                    }
                    bool _2679;
                    if (_2592 <= 0.0199999995529651641845703125)
                    {
                        _2679 = _2674 <= (-0.1500000059604644775390625);
                    }
                    else
                    {
                        _2679 = false;
                    }
                    if (_2679)
                    {
                        _2853 = _2521 * _2490;
                        break;
                    }
                    vec2 _2683 = _2467.xz;
                    vec4 _2692;
                    if (_368 < 2)
                    {
                        _2692 = cloudWays;
                    }
                    else
                    {
                        _2692 = cloudMoreWays;
                    }
                    vec2 _2700;
                    if ((_368 - 2 * (_368 / 2)) == 0)
                    {
                        _2700 = _2692.xy;
                    }
                    else
                    {
                        _2700 = _2692.zw;
                    }
                    vec3 _2714 = vec3(dot(_2683, _2700) * cloudMaps[_368].w, dot(_2683, vec2(-_2700.y, _2700.x)), _2473) * cloudShapes[_368].w;
                    vec3 _2721 = cloudShapes[_368].xyz + vec3(dot(_2714, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_2714, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_2714, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
                    vec3 _2722 = fract(_2721);
                    float _2724 = _2722.z * 64.0;
                    float _2726 = min(floor(_2724), 63.0);
                    vec4 _2740 = textureLod(cloudNoise, (((vec2(_2726 - 8.0 * trunc(_2726 / 8.0), floor(_2726 * 0.125)) * 66.0) + vec2(1.0)) + (_2722.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec2 _2745 = mix(_2740.xy, _2740.zw, vec2(_2724 - _2726));
                    float _2756;
                    if (_2592 > 0.0199999995529651641845703125)
                    {
                        _2756 = clamp(((_2745.x - 1.0) + _2592) / max(_2592, 0.0500000007450580596923828125), 0.0, 1.0);
                    }
                    else
                    {
                        _2756 = 0.0;
                    }
                    float _2767 = mix(max(_2756, clamp((_2674 + ((_2745.x - 0.5) * 0.300000011920928955078125)) * 4.0, 0.0, 1.0) * clamp(_2481 * 9.0, 0.0, 1.0)), _2521, _2490);
                    bool _2771;
                    if (_2459 < 2)
                    {
                        _2771 = _2767 > 0.0;
                    }
                    else
                    {
                        _2771 = false;
                    }
                    float _2852;
                    if (_2771)
                    {
                        vec3 _2779 = _2721 * 5.0;
                        vec3 _2780 = fract(_2779);
                        float _2782 = _2780.z * 64.0;
                        float _2784 = min(floor(_2782), 63.0);
                        vec4 _2798 = textureLod(cloudNoise, (((vec2(_2784 - 8.0 * trunc(_2784 / 8.0), floor(_2784 * 0.125)) * 66.0) + vec2(1.0)) + (_2780.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec3 _2807 = fract((_2779 * 3.0) + vec3(0.37000000476837158203125));
                        float _2809 = _2807.z * 64.0;
                        float _2811 = min(floor(_2809), 63.0);
                        vec4 _2825 = textureLod(cloudNoise, (((vec2(_2811 - 8.0 * trunc(_2811 / 8.0), floor(_2811 * 0.125)) * 66.0) + vec2(1.0)) + (_2807.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec2 _2832 = (mix(_2798.xy, _2798.zw, vec2(_2782 - _2784)) * 0.60000002384185791015625) + (mix(_2825.xy, _2825.zw, vec2(_2809 - _2811)) * 0.4000000059604644775390625);
                        float _2847 = (mix(abs((_2832.x * 2.0) - 1.0), 1.0 - ((_2745.y * 0.1500000059604644775390625) + (_2832.y * 0.85000002384185791015625)), clamp(_2481 * 4.0, 0.0, 1.0)) * (_1214.w * clamp(2.0 - (_2414 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                        _2852 = clamp((_2767 - _2847) / (1.0 - _2847), 0.0, 1.0);
                    }
                    else
                    {
                        _2852 = _2767;
                    }
                    _2853 = _2852;
                    break;
                } while(false);
                _2458 = _2457 + (_2853 * (_2453 - _2456));
                _2454 = _2453 * 2.099999904632568359375;
            }
            _530 = _529 + (vec2(_2414 + (_2432 * 0.5), 1.0) * _2440);
            _533 = _532 + (((_527 * dot(_321, exp(vec3(1.0, 0.19689999520778656005859375, 0.01400000043213367462158203125) * (-(_2457 * _1214.z))))) + mix(cloudBelow, cloudAbove, vec3(clamp((0.2800000011920928955078125 + (0.550000011920928955078125 * clamp((_2429 - cloudSpans[_368].x) / (cloudSpans[_368].y * _2447), 0.0, 1.0))) + (0.300000011920928955078125 * _272), 0.0, 1.0)))) * _2440);
            _535 = _534;
            _537 = min(_2420 * 1.60000002384185791015625, 1.0);
            _547 = _546 * _2438;
            _549 = _2414 + _2432;
        }
        float _3001;
        vec4 _3002;
        if (_529.y > 0.0)
        {
            float _2890 = _529.x / _529.y;
            float _2895 = _2890 * (((2.0 * _496) * _272) + _2890);
            float _2903 = _2890 * 1000.0;
            float _2908 = eye.y + (((cloudHeight + (_2895 / (sqrt(max((_496 * _496) + _2895, 0.0)) + _496))) - cloudHeight) * 1000.0);
            vec3 _2952;
            if (airHides.y > 0.0)
            {
                float _2930 = max((eye.y - airFloor) * airThinning, -4.0);
                float _2933 = max((_2908 - airFloor) * airThinning, -4.0);
                float _2934 = _2933 - _2930;
                float _2948;
                if (abs(_2934) > 0.001000000047497451305389404296875)
                {
                    _2948 = (exp(-_2930) - exp(-_2933)) / _2934;
                }
                else
                {
                    _2948 = exp(-_2930);
                }
                _2952 = exp((-airHides) * (_2903 * _2948));
            }
            else
            {
                _2952 = vec3(exp((-cloudHaze) * _2890));
            }
            vec3 _2988;
            if (fogThickness > 0.0)
            {
                float _2966 = max((eye.y - fogFloor) * fogThinning, -4.0);
                float _2969 = max((_2908 - fogFloor) * fogThinning, -4.0);
                float _2970 = _2969 - _2966;
                float _2984;
                if (abs(_2970) > 0.001000000047497451305389404296875)
                {
                    _2984 = (exp(-_2966) - exp(-_2969)) / _2970;
                }
                else
                {
                    _2984 = exp(-_2966);
                }
                _2988 = _2952 * exp(((-fogThickness) * _2903) * _2984);
            }
            else
            {
                _2988 = _2952;
            }
            vec3 _2993 = _330.xyz + ((_532 * _328) * _2988);
            vec4 _2994 = vec4(_2993.x, _2993.y, _2993.z, _330.w);
            _2994.w = _330.w + ((_328 * (1.0 - _546)) * dot(_2988, vec3(0.3333333432674407958984375)));
            _3001 = _328 * _546;
            _3002 = _2994;
        }
        else
        {
            _3001 = _328;
            _3002 = _330;
        }
        _329 = _3001;
        _331 = _3002;
    }
    finalColor = _330;
}
