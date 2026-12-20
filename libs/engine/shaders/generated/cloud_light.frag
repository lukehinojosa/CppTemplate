// Made from cloud_light.frag.hlsl by tools/build_shaders.py; edit that file instead. 53e25da7681cafda
float _139;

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
    vec2 _174 = (pass_TEXCOORD0 * 2.0) - vec2(1.0);
    float _175 = _174.x;
    vec2 _186;
    if (abs(_175) > 1.0)
    {
        _186 = vec2(((_175 < 0.0) ? (-2.0) : 2.0) - _175, -_174.y);
    }
    else
    {
        _186 = _174;
    }
    vec2 _198;
    if (abs(_186.y) > 1.0)
    {
        _198 = vec2(-_186.x, ((_186.y < 0.0) ? (-2.0) : 2.0) - _186.y);
    }
    else
    {
        _198 = _186;
    }
    float _204 = (1.0 - abs(_198.x)) - abs(_198.y);
    vec3 _205 = vec3(_198.x, _204, _198.y);
    vec3 _219;
    if (_204 < 0.0)
    {
        vec2 _217 = (vec2(1.0) - abs(_198.yx)) * vec2((_198.x < 0.0) ? (-1.0) : 1.0, (_198.y < 0.0) ? (-1.0) : 1.0);
        _219 = vec3(_217.x, _205.y, _217.y);
    }
    else
    {
        _219 = _205;
    }
    vec3 _220 = normalize(_219);
    float _221 = _220.y;
    float _227 = float(int(sign(_221))) * pow(abs(_221), 1.66666662693023681640625);
    float _235 = sqrt(max(1.0 - (_227 * _227), 0.0)) / max(length(_220.xz), 9.9999997473787516355514526367188e-06);
    vec3 _240 = vec3(_220.x * _235, _227, _220.z * _235);
    float _243 = dot(_240, sunDirection);
    vec3 _276 = mix(vec3(0.074603877961635589599609375 / pow(max(1.0625 - ((-0.5) * _243), 9.9999997473787516355514526367188e-05), 1.5), 0.078431554138660430908203125 / pow(max(1.014400005340576171875 - ((-0.23999999463558197021484375) * _243), 9.9999997473787516355514526367188e-05), 1.5), 0.07929098606109619140625 / pow(max(1.00360000133514404296875 - ((-0.119999997317790985107421875) * _243), 9.9999997473787516355514526367188e-05), 1.5)), vec3(0.02864788472652435302734375 / pow(max(1.6400001049041748046875 - (1.60000002384185791015625 * _243), 9.9999997473787516355514526367188e-05), 1.5), 0.06684507429599761962890625 / pow(max(1.15999996662139892578125 - (0.800000011920928955078125 * _243), 9.9999997473787516355514526367188e-05), 1.5), 0.07639436423778533935546875 / pow(max(1.03999996185302734375 - (0.4000000059604644775390625 * _243), 9.9999997473787516355514526367188e-05), 1.5)), vec3(0.60000002384185791015625));
    vec4 _285;
    _285 = vec4(0.0);
    float _279;
    float _282;
    float _284;
    vec4 _286;
    float _278;
    float _281;
    float _283 = 1.0;
    int _287 = 0;
    for (; _287 < 4; _278 = _279, _281 = _282, _283 = _284, _285 = _286, _287++)
    {
        int _312 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _313 = _227 < 0.0;
        bool _317;
        if (_313)
        {
            _317 = _287 < _312;
        }
        else
        {
            _317 = false;
        }
        int _323;
        if (_317)
        {
            _323 = (_312 - 1) - _287;
        }
        else
        {
            _323 = _287;
        }
        bool _332;
        if (_323 < cloudCount)
        {
            _332 = cloudSpans[_323].z <= 0.0;
        }
        else
        {
            _332 = true;
        }
        bool _337;
        if (!_332)
        {
            _337 = _283 < 0.00999999977648258209228515625;
        }
        else
        {
            _337 = true;
        }
        bool _419;
        if (!_337)
        {
            float _345 = cloudSpans[_323].x + cloudSpans[_323].y;
            float _415;
            float _416;
            bool _417;
            do
            {
                float _351 = (cloudRadius + cloudHeight) * _227;
                float _354 = 2.0 * cloudRadius;
                float _356 = (cloudHeight - _345) * ((cloudHeight + _345) + _354);
                float _360 = (cloudHeight - cloudSpans[_323].x) * ((cloudHeight + cloudSpans[_323].x) + _354);
                float _361 = _351 * _351;
                float _365 = _361 - _356;
                float _366 = _361 - _360;
                if (_365 <= 0.0)
                {
                    _415 = 0.0;
                    _416 = 0.0;
                    _417 = false;
                    break;
                }
                if (cloudHeight < cloudSpans[_323].x)
                {
                    bool _376;
                    if (_313)
                    {
                        _376 = (_361 - (cloudHeight * (cloudHeight + _354))) > 0.0;
                    }
                    else
                    {
                        _376 = false;
                    }
                    if (_376)
                    {
                        _415 = 0.0;
                        _416 = 0.0;
                        _417 = false;
                        break;
                    }
                    _415 = (-_356) / (sqrt(_365) + _351);
                    _416 = (-_360) / (sqrt(_366) + _351);
                    _417 = true;
                    break;
                }
                bool _387 = cloudHeight > _345;
                bool _391;
                if (_387)
                {
                    _391 = _227 >= 0.0;
                }
                else
                {
                    _391 = false;
                }
                if (_391)
                {
                    _415 = 0.0;
                    _416 = 0.0;
                    _417 = false;
                    break;
                }
                float _400;
                if (_387)
                {
                    _400 = _356 / (sqrt(_365) - _351);
                }
                else
                {
                    _400 = 0.0;
                }
                bool _404;
                if (_313)
                {
                    _404 = _366 > 0.0;
                }
                else
                {
                    _404 = false;
                }
                float _413;
                if (_404)
                {
                    _413 = _360 / (sqrt(_366) - _351);
                }
                else
                {
                    _413 = sqrt(_365) - _351;
                }
                _415 = _413;
                _416 = _400;
                _417 = _413 > _400;
                break;
            } while(false);
            _279 = _415;
            _282 = _416;
            _419 = !_417;
        }
        else
        {
            _279 = _278;
            _282 = _281;
            _419 = true;
        }
        if (_419)
        {
            _284 = _283;
            _286 = _285;
            continue;
        }
        float _426 = min(cloudSpans[_323].y * 0.0333333350718021392822265625, 0.0599999986588954925537109375);
        float _438 = max(0.00999999977648258209228515625, min((1.0 + log(max((_279 * 0.0199999995529651641845703125) / _426, 1.0))) * 0.00813802145421504974365234375, log(_279 / max(_282, 0.001000000047497451305389404296875)) * 0.00813802145421504974365234375));
        float _440 = (_279 - _282) * 0.100000001490116119384765625;
        float _448 = _282 + (min(min(max(_426, _282 * _438), max(_282 * 0.300000011920928955078125, 0.011999999172985553741455078125)), _440) * 0.800000011920928955078125);
        float _451 = cloudRadius + cloudHeight;
        float _458 = clamp(((_451 * sunDirection.y) + (_282 * _243)) / _451, -1.0, 1.0);
        float _467 = (((float(int(sign(_458))) * pow(abs(_458), 0.3333333432674407958984375)) * 0.5) + 0.5) * 7.0;
        int _469 = min(int(_467), 6);
        int _470 = _323 * 8;
        int _471 = _470 + _469;
        vec3 _482 = mix(cloudSuns[_471].xyz, cloudSuns[_471 + 1].xyz, vec3(_467 - float(_469)));
        vec2 _484;
        vec3 _487;
        float _493;
        _484 = vec2(0.0);
        _487 = vec3(0.0);
        _493 = 1.0;
        vec2 _485;
        vec3 _488;
        float _490;
        float _492;
        float _494;
        float _496;
        float _489 = _282;
        float _491 = 0.0;
        float _495 = _448;
        int _497 = 0;
        for (; _497 < 96; _484 = _485, _487 = _488, _489 = _490, _491 = _492, _493 = _494, _495 = _496, _497++)
        {
            bool _506;
            if (_495 < _279)
            {
                _506 = _493 < 0.039999999105930328369140625;
            }
            else
            {
                _506 = true;
            }
            if (_506)
            {
                break;
            }
            float _514 = min(min(max(_426, _495 * _438), max(_495 * 0.300000011920928955078125, 0.011999999172985553741455078125)), _440);
            vec2 _516 = _240.xz * _495;
            float _962;
            do
            {
                if (_495 <= 70.0)
                {
                    _962 = 0.0;
                    break;
                }
                float _525 = _495 * 0.0035000001080334186553955078125;
                float _529 = clamp(_495 / max(abs(cloudHeight - cloudSpans[_323].x), 0.00999999977648258209228515625), 1.0, 10.0);
                vec2 _533 = _516 / vec2(max(length(_516), 0.001000000047497451305389404296875));
                float _541 = smoothstep(2.0, 5.0, (_525 * sqrt(_529)) / (0.0078125 / cloudMaps[_323].z));
                float _544 = _516.x;
                float _548 = _516.y;
                vec4 _554 = sin(((cloudWeather[0] * _544) + (cloudWeather[1] * _548)) + cloudWeather[2]);
                float _575 = (dot(_554, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _544) + (cloudWeather[4] * _548)) + cloudWeather[5]) + (_554.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_470 + 1].w;
                float _742;
                if (_541 < 1.0)
                {
                    vec2 _580 = _533 * (_525 * _529);
                    vec2 _585 = vec2(-_533.y, _533.x) * _525;
                    vec2 _586 = _580 * 0.375;
                    vec2 _588 = _585 * 0.125;
                    vec2 _589 = (_516 + _586) + _588;
                    bool _594 = _323 < 2;
                    vec4 _602;
                    if (_594)
                    {
                        _602 = cloudWays;
                    }
                    else
                    {
                        _602 = cloudMoreWays;
                    }
                    bool _604 = (_323 - 2 * (_323 / 2)) == 0;
                    vec2 _610;
                    if (_604)
                    {
                        _610 = _602.xy;
                    }
                    else
                    {
                        _610 = _602.zw;
                    }
                    vec4 _171 = textureLod(cloudMap, cloudMaps[_323].xy + (vec2(dot(_589, _610) * cloudMaps[_323].w, dot(_589, vec2(-_610.y, _610.x))) * cloudMaps[_323].z), 0.0);
                    uint _625 = uint(_323);
                    vec2 _632 = (_516 - _586) - _588;
                    vec4 _642;
                    if (_594)
                    {
                        _642 = cloudWays;
                    }
                    else
                    {
                        _642 = cloudMoreWays;
                    }
                    vec2 _648;
                    if (_604)
                    {
                        _648 = _642.xy;
                    }
                    else
                    {
                        _648 = _642.zw;
                    }
                    vec4 _170 = textureLod(cloudMap, cloudMaps[_323].xy + (vec2(dot(_632, _648) * cloudMaps[_323].w, dot(_632, vec2(-_648.y, _648.x))) * cloudMaps[_323].z), 0.0);
                    vec2 _667 = _580 * 0.125;
                    vec2 _669 = _585 * 0.375;
                    vec2 _670 = (_516 + _667) - _669;
                    vec4 _680;
                    if (_594)
                    {
                        _680 = cloudWays;
                    }
                    else
                    {
                        _680 = cloudMoreWays;
                    }
                    vec2 _686;
                    if (_604)
                    {
                        _686 = _680.xy;
                    }
                    else
                    {
                        _686 = _680.zw;
                    }
                    vec4 _169 = textureLod(cloudMap, cloudMaps[_323].xy + (vec2(dot(_670, _686) * cloudMaps[_323].w, dot(_670, vec2(-_686.y, _686.x))) * cloudMaps[_323].z), 0.0);
                    vec2 _706 = (_516 - _667) + _669;
                    vec4 _716;
                    if (_594)
                    {
                        _716 = cloudWays;
                    }
                    else
                    {
                        _716 = cloudMoreWays;
                    }
                    vec2 _722;
                    if (_604)
                    {
                        _722 = _716.xy;
                    }
                    else
                    {
                        _722 = _716.zw;
                    }
                    vec4 _168 = textureLod(cloudMap, cloudMaps[_323].xy + (vec2(dot(_706, _722) * cloudMaps[_323].w, dot(_706, vec2(-_722.y, _722.x))) * cloudMaps[_323].z), 0.0);
                    _742 = (((clamp((_171[_625] - 4.0) + _575, 0.0, 1.0) + clamp((_170[_625] - 4.0) + _575, 0.0, 1.0)) + clamp((_169[_625] - 4.0) + _575, 0.0, 1.0)) + clamp((_168[_625] - 4.0) + _575, 0.0, 1.0)) * 0.25;
                }
                else
                {
                    _742 = 0.0;
                }
                float _887;
                if (_541 > 0.0)
                {
                    vec4 _761;
                    if (_323 < 2)
                    {
                        _761 = cloudWays;
                    }
                    else
                    {
                        _761 = cloudMoreWays;
                    }
                    vec2 _769;
                    if ((_323 - 2 * (_323 / 2)) == 0)
                    {
                        _769 = _761.xy;
                    }
                    else
                    {
                        _769 = _761.zw;
                    }
                    vec3 _785 = vec3(vec2(cloudSuns[_470 + 5].w, cloudSuns[_470 + 6].w) + (vec2(dot(_516, _769) * cloudMaps[_323].w, dot(_516, vec2(-_769.y, _769.x))) * (cloudMaps[_323].z * 0.125)), 0.0);
                    vec3 _788 = fract((_785 * 12.0) + vec3(0.4000000059604644775390625));
                    float _790 = _788.z * 64.0;
                    float _792 = min(floor(_790), 63.0);
                    vec4 _806 = textureLod(cloudNoise, (((vec2(_792 - 8.0 * trunc(_792 / 8.0), floor(_792 * 0.125)) * 66.0) + vec2(1.0)) + (_788.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _815 = fract((_785 * 3.0) + vec3(0.2700000107288360595703125));
                    float _817 = _815.z * 64.0;
                    float _819 = min(floor(_817), 63.0);
                    vec4 _833 = textureLod(cloudNoise, (((vec2(_819 - 8.0 * trunc(_819 / 8.0), floor(_819 * 0.125)) * 66.0) + vec2(1.0)) + (_815.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _843 = fract(_785 + vec3(0.61000001430511474609375));
                    float _845 = _843.z * 64.0;
                    float _847 = min(floor(_845), 63.0);
                    vec4 _861 = textureLod(cloudNoise, (((vec2(_847 - 8.0 * trunc(_847 / 8.0), floor(_847 * 0.125)) * 66.0) + vec2(1.0)) + (_843.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _875 = max(cloudSuns[_470 + 4].w, 0.00999999977648258209228515625);
                    _887 = mix(_742, smoothstep(-_875, _875, ((cloudSuns[_470 + 3].w + _575) - 0.5) + ((((((mix(_806.xy, _806.zw, vec2(_790 - _792)).x + (mix(_833.xy, _833.zw, vec2(_817 - _819)).x * 0.800000011920928955078125)) + (mix(_861.xy, _861.zw, vec2(_845 - _847)).x * 0.60000002384185791015625)) * 0.4166666567325592041015625) - 0.5) * _875) * 3.0)), _541);
                }
                else
                {
                    _887 = _742;
                }
                vec4 _903;
                if (_323 < 2)
                {
                    _903 = cloudWays;
                }
                else
                {
                    _903 = cloudMoreWays;
                }
                vec2 _911;
                if ((_323 - 2 * (_323 / 2)) == 0)
                {
                    _911 = _903.xy;
                }
                else
                {
                    _911 = _903.zw;
                }
                vec3 _930 = fract((vec3(vec2(cloudSuns[_470 + 5].w, cloudSuns[_470 + 6].w) + (vec2(dot(_516, _911) * cloudMaps[_323].w, dot(_516, vec2(-_911.y, _911.x))) * (cloudMaps[_323].z * 0.125)), 0.0) * 39.0) + vec3(0.310000002384185791015625));
                float _932 = _930.z * 64.0;
                float _934 = min(floor(_932), 63.0);
                vec4 _948 = textureLod(cloudNoise, (((vec2(_934 - 8.0 * trunc(_934 / 8.0), floor(_934 * 0.125)) * 66.0) + vec2(1.0)) + (_930.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _962 = clamp(_887 + ((((mix(_948.xy, _948.zw, vec2(_932 - _934)).x - 0.5) * 2.400000095367431640625) * _887) * (1.0 - _887)), 0.0, 1.0);
                break;
            } while(false);
            vec4 _977;
            float _978;
            float _980;
            vec3 _963 = _240 * _495;
            float _965 = (2.0 * _451) * _227;
            float _967 = _495 * (_965 + _495);
            float _968 = _451 * _451;
            float _1254;
            do
            {
                _977 = cloudSpans[_323];
                _978 = _977.x;
                float _979 = (cloudHeight + (_967 / (sqrt(max(_968 + _967, 0.0)) + _451))) - _978;
                _980 = _977.y;
                float _981 = _979 / _980;
                bool _986;
                if (_981 > 0.0)
                {
                    _986 = _981 >= 1.0;
                }
                else
                {
                    _986 = true;
                }
                if (_986)
                {
                    _1254 = 0.0;
                    break;
                }
                vec2 _992 = _963.xz;
                bool _993 = _323 < 2;
                vec4 _1001;
                if (_993)
                {
                    _1001 = cloudWays;
                }
                else
                {
                    _1001 = cloudMoreWays;
                }
                bool _1003 = (_323 - 2 * (_323 / 2)) == 0;
                vec2 _1009;
                if (_1003)
                {
                    _1009 = _1001.xy;
                }
                else
                {
                    _1009 = _1001.zw;
                }
                vec3 _1023 = cloudShapes[_323].xyz + (vec3(dot(_992, _1009) * cloudMaps[_323].w, dot(_992, vec2(-_1009.y, _1009.x)), _979) * cloudShapes[_323].w);
                float _1024 = smoothstep(70.0, 260.0, _495);
                float _1053;
                if (_1024 > 0.0)
                {
                    float _1029 = mix(0.4000000059604644775390625, 1.0, _962);
                    float _1038 = ((_962 * 0.949999988079071044921875) * clamp(_981 * 9.0, 0.0, 1.0)) * clamp((_1029 - _981) / (_1029 * 0.550000011920928955078125), 0.0, 1.0);
                    float _1039 = _1038 * 0.5;
                    _1053 = mix(min((-log(1.0 - (0.9900000095367431640625 * _1038))) / max((cloudSpans[_323].y * cloudSpans[_323].z) * 0.5, 0.001000000047497451305389404296875), _1039), _1039, pow(_1038, 8.0));
                }
                else
                {
                    _1053 = 0.0;
                }
                if (_1024 >= 1.0)
                {
                    _1254 = _1053;
                    break;
                }
                float _1059 = _963.x;
                float _1063 = _963.z;
                vec4 _1069 = sin(((cloudWeather[0] * _1059) + (cloudWeather[1] * _1063)) + cloudWeather[2]);
                vec4 _1102;
                if (_993)
                {
                    _1102 = cloudWays;
                }
                else
                {
                    _1102 = cloudMoreWays;
                }
                vec2 _1108;
                if (_1003)
                {
                    _1108 = _1102.xy;
                }
                else
                {
                    _1108 = _1102.zw;
                }
                vec4 _167 = textureLod(cloudMap, cloudMaps[_323].xy + (vec2(dot(_992, _1108) * cloudMaps[_323].w, dot(_992, vec2(-_1108.y, _1108.x))) * cloudMaps[_323].z), 0.0);
                float _1128 = clamp((_167[uint(_323)] - 4.0) + ((dot(_1069, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1059) + (cloudWeather[4] * _1063)) + cloudWeather[5]) + (_1069.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_470 + 1].w), 0.0, 1.0);
                float _1129 = mix(0.25, 1.0, _1128);
                float _1143 = (clamp(((_1128 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_470].w, 0.0, 1.0) * clamp(_981 * 9.0, 0.0, 1.0)) * clamp((_1129 - _981) / (_1129 * 0.550000011920928955078125), 0.0, 1.0);
                if (_1143 <= 0.0199999995529651641845703125)
                {
                    _1254 = _1053 * _1024;
                    break;
                }
                vec3 _1148 = fract(_1023);
                float _1150 = _1148.z * 64.0;
                float _1152 = min(floor(_1150), 63.0);
                vec4 _1166 = textureLod(cloudNoise, (((vec2(_1152 - 8.0 * trunc(_1152 / 8.0), floor(_1152 * 0.125)) * 66.0) + vec2(1.0)) + (_1148.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _1178 = mix(clamp(((mix(_1166.xy, _1166.zw, vec2(_1150 - _1152)).x - 1.0) + _1143) / max(_1143, 0.0500000007450580596923828125), 0.0, 1.0), _1053, _1024);
                float _1253;
                if (_1178 > 0.0)
                {
                    vec3 _1187 = _1023 * 5.0;
                    vec3 _1188 = fract(_1187);
                    float _1190 = _1188.z * 64.0;
                    float _1192 = min(floor(_1190), 63.0);
                    vec4 _1206 = textureLod(cloudNoise, (((vec2(_1192 - 8.0 * trunc(_1192 / 8.0), floor(_1192 * 0.125)) * 66.0) + vec2(1.0)) + (_1188.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _1216 = fract((_1187 * 3.0) + vec3(0.37000000476837158203125));
                    float _1218 = _1216.z * 64.0;
                    float _1220 = min(floor(_1218), 63.0);
                    vec4 _1234 = textureLod(cloudNoise, (((vec2(_1220 - 8.0 * trunc(_1220 / 8.0), floor(_1220 * 0.125)) * 66.0) + vec2(1.0)) + (_1216.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _1242 = (mix(_1206.xy, _1206.zw, vec2(_1190 - _1192)).y * 0.699999988079071044921875) + (mix(_1234.xy, _1234.zw, vec2(_1218 - _1220)).y * 0.300000011920928955078125);
                    float _1248 = (mix(1.0 - _1242, _1242, clamp(_981 * 5.0, 0.0, 1.0)) * (_977.w * clamp(2.0 - (_495 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                    _1253 = clamp((_1178 - _1248) / (1.0 - _1248), 0.0, 1.0);
                }
                else
                {
                    _1253 = _1178;
                }
                _1254 = _1253;
                break;
            } while(false);
            if (_1254 <= 0.0)
            {
                _485 = _484;
                _488 = _487;
                _490 = _495;
                _492 = 0.0;
                _494 = _493;
                _496 = _495 + (_514 * 1.60000002384185791015625);
                continue;
            }
            float _1266 = clamp(min(_514 / _426, cloudSpans[_323].z * _514) - 1.0, 0.0, 1.0);
            bool _1271;
            if (_491 <= 0.0)
            {
                _1271 = _1266 > 0.0;
            }
            else
            {
                _1271 = false;
            }
            float _1856;
            float _1857;
            if (_1271)
            {
                float _1278;
                _1278 = _495;
                float _1276;
                float _1279;
                float _1275 = _489;
                int _1280 = 0;
                for (; _1280 < 4; _1275 = _1276, _1278 = _1279, _1280++)
                {
                    float _1285 = _1275 + _1278;
                    float _1286 = _1285 * 0.5;
                    vec3 _1287 = _240 * _1286;
                    float _1289 = _1286 * (_965 + _1286);
                    float _1570;
                    do
                    {
                        float _1298 = (cloudHeight + (_1289 / (sqrt(max(_968 + _1289, 0.0)) + _451))) - _978;
                        float _1299 = _1298 / _980;
                        bool _1304;
                        if (_1299 > 0.0)
                        {
                            _1304 = _1299 >= 1.0;
                        }
                        else
                        {
                            _1304 = true;
                        }
                        if (_1304)
                        {
                            _1570 = 0.0;
                            break;
                        }
                        vec2 _1310 = _1287.xz;
                        bool _1311 = _323 < 2;
                        vec4 _1319;
                        if (_1311)
                        {
                            _1319 = cloudWays;
                        }
                        else
                        {
                            _1319 = cloudMoreWays;
                        }
                        bool _1321 = (_323 - 2 * (_323 / 2)) == 0;
                        vec2 _1327;
                        if (_1321)
                        {
                            _1327 = _1319.xy;
                        }
                        else
                        {
                            _1327 = _1319.zw;
                        }
                        vec3 _1341 = cloudShapes[_323].xyz + (vec3(dot(_1310, _1327) * cloudMaps[_323].w, dot(_1310, vec2(-_1327.y, _1327.x)), _1298) * cloudShapes[_323].w);
                        float _1342 = smoothstep(70.0, 260.0, _1286);
                        float _1369;
                        if (_1342 > 0.0)
                        {
                            float _1347 = mix(0.4000000059604644775390625, 1.0, _962);
                            float _1356 = ((_962 * 0.949999988079071044921875) * clamp(_1299 * 9.0, 0.0, 1.0)) * clamp((_1347 - _1299) / (_1347 * 0.550000011920928955078125), 0.0, 1.0);
                            float _1357 = _1356 * 0.5;
                            _1369 = mix(min((-log(1.0 - (0.9900000095367431640625 * _1356))) / max((cloudSpans[_323].y * cloudSpans[_323].z) * 0.5, 0.001000000047497451305389404296875), _1357), _1357, pow(_1356, 8.0));
                        }
                        else
                        {
                            _1369 = 0.0;
                        }
                        if (_1342 >= 1.0)
                        {
                            _1570 = _1369;
                            break;
                        }
                        float _1375 = _1287.x;
                        float _1379 = _1287.z;
                        vec4 _1385 = sin(((cloudWeather[0] * _1375) + (cloudWeather[1] * _1379)) + cloudWeather[2]);
                        vec4 _1418;
                        if (_1311)
                        {
                            _1418 = cloudWays;
                        }
                        else
                        {
                            _1418 = cloudMoreWays;
                        }
                        vec2 _1424;
                        if (_1321)
                        {
                            _1424 = _1418.xy;
                        }
                        else
                        {
                            _1424 = _1418.zw;
                        }
                        vec4 _166 = textureLod(cloudMap, cloudMaps[_323].xy + (vec2(dot(_1310, _1424) * cloudMaps[_323].w, dot(_1310, vec2(-_1424.y, _1424.x))) * cloudMaps[_323].z), 0.0);
                        float _1444 = clamp((_166[uint(_323)] - 4.0) + ((dot(_1385, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1375) + (cloudWeather[4] * _1379)) + cloudWeather[5]) + (_1385.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_470 + 1].w), 0.0, 1.0);
                        float _1445 = mix(0.25, 1.0, _1444);
                        float _1459 = (clamp(((_1444 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_470].w, 0.0, 1.0) * clamp(_1299 * 9.0, 0.0, 1.0)) * clamp((_1445 - _1299) / (_1445 * 0.550000011920928955078125), 0.0, 1.0);
                        if (_1459 <= 0.0199999995529651641845703125)
                        {
                            _1570 = _1369 * _1342;
                            break;
                        }
                        vec3 _1464 = fract(_1341);
                        float _1466 = _1464.z * 64.0;
                        float _1468 = min(floor(_1466), 63.0);
                        vec4 _1482 = textureLod(cloudNoise, (((vec2(_1468 - 8.0 * trunc(_1468 / 8.0), floor(_1468 * 0.125)) * 66.0) + vec2(1.0)) + (_1464.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        float _1494 = mix(clamp(((mix(_1482.xy, _1482.zw, vec2(_1466 - _1468)).x - 1.0) + _1459) / max(_1459, 0.0500000007450580596923828125), 0.0, 1.0), _1369, _1342);
                        float _1569;
                        if (_1494 > 0.0)
                        {
                            vec3 _1503 = _1341 * 5.0;
                            vec3 _1504 = fract(_1503);
                            float _1506 = _1504.z * 64.0;
                            float _1508 = min(floor(_1506), 63.0);
                            vec4 _1522 = textureLod(cloudNoise, (((vec2(_1508 - 8.0 * trunc(_1508 / 8.0), floor(_1508 * 0.125)) * 66.0) + vec2(1.0)) + (_1504.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                            vec3 _1532 = fract((_1503 * 3.0) + vec3(0.37000000476837158203125));
                            float _1534 = _1532.z * 64.0;
                            float _1536 = min(floor(_1534), 63.0);
                            vec4 _1550 = textureLod(cloudNoise, (((vec2(_1536 - 8.0 * trunc(_1536 / 8.0), floor(_1536 * 0.125)) * 66.0) + vec2(1.0)) + (_1532.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                            float _1558 = (mix(_1522.xy, _1522.zw, vec2(_1506 - _1508)).y * 0.699999988079071044921875) + (mix(_1550.xy, _1550.zw, vec2(_1534 - _1536)).y * 0.300000011920928955078125);
                            float _1564 = (mix(1.0 - _1558, _1558, clamp(_1299 * 5.0, 0.0, 1.0)) * (_977.w * clamp(2.0 - (_1285 * 0.0333333350718021392822265625), 0.0, 1.0))) * 0.699999988079071044921875;
                            _1569 = clamp((_1494 - _1564) / (1.0 - _1564), 0.0, 1.0);
                        }
                        else
                        {
                            _1569 = _1494;
                        }
                        _1570 = _1569;
                        break;
                    } while(false);
                    bool _1571 = _1570 > 0.0;
                    _1276 = _1571 ? _1275 : _1286;
                    _1279 = _1571 ? _1286 : _1278;
                }
                vec3 _1572 = _240 * _1278;
                float _1574 = _1278 * (_965 + _1278);
                float _1855;
                do
                {
                    float _1583 = (cloudHeight + (_1574 / (sqrt(max(_968 + _1574, 0.0)) + _451))) - _978;
                    float _1584 = _1583 / _980;
                    bool _1589;
                    if (_1584 > 0.0)
                    {
                        _1589 = _1584 >= 1.0;
                    }
                    else
                    {
                        _1589 = true;
                    }
                    if (_1589)
                    {
                        _1855 = 0.0;
                        break;
                    }
                    vec2 _1595 = _1572.xz;
                    bool _1596 = _323 < 2;
                    vec4 _1604;
                    if (_1596)
                    {
                        _1604 = cloudWays;
                    }
                    else
                    {
                        _1604 = cloudMoreWays;
                    }
                    bool _1606 = (_323 - 2 * (_323 / 2)) == 0;
                    vec2 _1612;
                    if (_1606)
                    {
                        _1612 = _1604.xy;
                    }
                    else
                    {
                        _1612 = _1604.zw;
                    }
                    vec3 _1626 = cloudShapes[_323].xyz + (vec3(dot(_1595, _1612) * cloudMaps[_323].w, dot(_1595, vec2(-_1612.y, _1612.x)), _1583) * cloudShapes[_323].w);
                    float _1627 = smoothstep(70.0, 260.0, _1278);
                    float _1654;
                    if (_1627 > 0.0)
                    {
                        float _1632 = mix(0.4000000059604644775390625, 1.0, _962);
                        float _1641 = ((_962 * 0.949999988079071044921875) * clamp(_1584 * 9.0, 0.0, 1.0)) * clamp((_1632 - _1584) / (_1632 * 0.550000011920928955078125), 0.0, 1.0);
                        float _1642 = _1641 * 0.5;
                        _1654 = mix(min((-log(1.0 - (0.9900000095367431640625 * _1641))) / max((cloudSpans[_323].y * cloudSpans[_323].z) * 0.5, 0.001000000047497451305389404296875), _1642), _1642, pow(_1641, 8.0));
                    }
                    else
                    {
                        _1654 = 0.0;
                    }
                    if (_1627 >= 1.0)
                    {
                        _1855 = _1654;
                        break;
                    }
                    float _1660 = _1572.x;
                    float _1664 = _1572.z;
                    vec4 _1670 = sin(((cloudWeather[0] * _1660) + (cloudWeather[1] * _1664)) + cloudWeather[2]);
                    vec4 _1703;
                    if (_1596)
                    {
                        _1703 = cloudWays;
                    }
                    else
                    {
                        _1703 = cloudMoreWays;
                    }
                    vec2 _1709;
                    if (_1606)
                    {
                        _1709 = _1703.xy;
                    }
                    else
                    {
                        _1709 = _1703.zw;
                    }
                    vec4 _165 = textureLod(cloudMap, cloudMaps[_323].xy + (vec2(dot(_1595, _1709) * cloudMaps[_323].w, dot(_1595, vec2(-_1709.y, _1709.x))) * cloudMaps[_323].z), 0.0);
                    float _1729 = clamp((_165[uint(_323)] - 4.0) + ((dot(_1670, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1660) + (cloudWeather[4] * _1664)) + cloudWeather[5]) + (_1670.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_470 + 1].w), 0.0, 1.0);
                    float _1730 = mix(0.25, 1.0, _1729);
                    float _1744 = (clamp(((_1729 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_470].w, 0.0, 1.0) * clamp(_1584 * 9.0, 0.0, 1.0)) * clamp((_1730 - _1584) / (_1730 * 0.550000011920928955078125), 0.0, 1.0);
                    if (_1744 <= 0.0199999995529651641845703125)
                    {
                        _1855 = _1654 * _1627;
                        break;
                    }
                    vec3 _1749 = fract(_1626);
                    float _1751 = _1749.z * 64.0;
                    float _1753 = min(floor(_1751), 63.0);
                    vec4 _1767 = textureLod(cloudNoise, (((vec2(_1753 - 8.0 * trunc(_1753 / 8.0), floor(_1753 * 0.125)) * 66.0) + vec2(1.0)) + (_1749.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _1779 = mix(clamp(((mix(_1767.xy, _1767.zw, vec2(_1751 - _1753)).x - 1.0) + _1744) / max(_1744, 0.0500000007450580596923828125), 0.0, 1.0), _1654, _1627);
                    float _1854;
                    if (_1779 > 0.0)
                    {
                        vec3 _1788 = _1626 * 5.0;
                        vec3 _1789 = fract(_1788);
                        float _1791 = _1789.z * 64.0;
                        float _1793 = min(floor(_1791), 63.0);
                        vec4 _1807 = textureLod(cloudNoise, (((vec2(_1793 - 8.0 * trunc(_1793 / 8.0), floor(_1793 * 0.125)) * 66.0) + vec2(1.0)) + (_1789.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec3 _1817 = fract((_1788 * 3.0) + vec3(0.37000000476837158203125));
                        float _1819 = _1817.z * 64.0;
                        float _1821 = min(floor(_1819), 63.0);
                        vec4 _1835 = textureLod(cloudNoise, (((vec2(_1821 - 8.0 * trunc(_1821 / 8.0), floor(_1821 * 0.125)) * 66.0) + vec2(1.0)) + (_1817.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        float _1843 = (mix(_1807.xy, _1807.zw, vec2(_1791 - _1793)).y * 0.699999988079071044921875) + (mix(_1835.xy, _1835.zw, vec2(_1819 - _1821)).y * 0.300000011920928955078125);
                        float _1849 = (mix(1.0 - _1843, _1843, clamp(_1584 * 5.0, 0.0, 1.0)) * (_977.w * clamp(2.0 - (_1278 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                        _1854 = clamp((_1779 - _1849) / (1.0 - _1849), 0.0, 1.0);
                    }
                    else
                    {
                        _1854 = _1779;
                    }
                    _1855 = _1854;
                    break;
                } while(false);
                _1856 = _1855;
                _1857 = _1278;
            }
            else
            {
                _1856 = _1254;
                _1857 = _495;
            }
            float _1863;
            if (_491 > 0.0)
            {
                _1863 = _491;
            }
            else
            {
                _1863 = mix(1.0, 0.20000000298023223876953125, _1266);
            }
            vec3 _1864 = _240 * _1857;
            float _1866 = _1857 * (_965 + _1857);
            float _1872 = cloudHeight + (_1866 / (sqrt(max(_968 + _1866, 0.0)) + _451));
            float _1875 = (_514 * _1863) * mix(4.0, 1.0, _493);
            float _1881 = exp(((-_1856) * cloudSpans[_323].z) * _1875);
            float _1883 = _493 * (1.0 - _1881);
            float _1886 = _980 * 0.0350000001490116119384765625;
            float _1888_copy;
            float _1892;
            _1892 = 0.0;
            float _1889;
            float _1893;
            float _1888 = _1886;
            float _1891 = 0.0;
            int _1894 = 0;
            for (; _1894 < 3; _1888_copy = _1888, _1888 = _1889, _1891 = _1888_copy, _1892 = _1893, _1894++)
            {
                float _1900 = (_1891 + _1888) * 0.5;
                vec3 _1902 = _1864 + (sunDirection * _1900);
                float _2183;
                do
                {
                    float _1908 = (_1872 + (sunDirection.y * _1900)) - _978;
                    float _1909 = _1908 / _980;
                    bool _1914;
                    if (_1909 > 0.0)
                    {
                        _1914 = _1909 >= 1.0;
                    }
                    else
                    {
                        _1914 = true;
                    }
                    if (_1914)
                    {
                        _2183 = 0.0;
                        break;
                    }
                    vec2 _1920 = _1902.xz;
                    bool _1921 = _323 < 2;
                    vec4 _1929;
                    if (_1921)
                    {
                        _1929 = cloudWays;
                    }
                    else
                    {
                        _1929 = cloudMoreWays;
                    }
                    bool _1931 = (_323 - 2 * (_323 / 2)) == 0;
                    vec2 _1937;
                    if (_1931)
                    {
                        _1937 = _1929.xy;
                    }
                    else
                    {
                        _1937 = _1929.zw;
                    }
                    vec3 _1951 = cloudShapes[_323].xyz + (vec3(dot(_1920, _1937) * cloudMaps[_323].w, dot(_1920, vec2(-_1937.y, _1937.x)), _1908) * cloudShapes[_323].w);
                    float _1952 = smoothstep(70.0, 260.0, _1857);
                    float _1979;
                    if (_1952 > 0.0)
                    {
                        float _1957 = mix(0.4000000059604644775390625, 1.0, _962);
                        float _1966 = ((_962 * 0.949999988079071044921875) * clamp(_1909 * 9.0, 0.0, 1.0)) * clamp((_1957 - _1909) / (_1957 * 0.550000011920928955078125), 0.0, 1.0);
                        float _1967 = _1966 * 0.5;
                        _1979 = mix(min((-log(1.0 - (0.9900000095367431640625 * _1966))) / max((cloudSpans[_323].y * cloudSpans[_323].z) * 0.5, 0.001000000047497451305389404296875), _1967), _1967, pow(_1966, 8.0));
                    }
                    else
                    {
                        _1979 = 0.0;
                    }
                    if (_1952 >= 1.0)
                    {
                        _2183 = _1979;
                        break;
                    }
                    float _1985 = _1902.x;
                    float _1989 = _1902.z;
                    vec4 _1995 = sin(((cloudWeather[0] * _1985) + (cloudWeather[1] * _1989)) + cloudWeather[2]);
                    vec4 _2028;
                    if (_1921)
                    {
                        _2028 = cloudWays;
                    }
                    else
                    {
                        _2028 = cloudMoreWays;
                    }
                    vec2 _2034;
                    if (_1931)
                    {
                        _2034 = _2028.xy;
                    }
                    else
                    {
                        _2034 = _2028.zw;
                    }
                    vec4 _164 = textureLod(cloudMap, cloudMaps[_323].xy + (vec2(dot(_1920, _2034) * cloudMaps[_323].w, dot(_1920, vec2(-_2034.y, _2034.x))) * cloudMaps[_323].z), 0.0);
                    float _2054 = clamp((_164[uint(_323)] - 4.0) + ((dot(_1995, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1985) + (cloudWeather[4] * _1989)) + cloudWeather[5]) + (_1995.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_470 + 1].w), 0.0, 1.0);
                    float _2055 = mix(0.25, 1.0, _2054);
                    float _2069 = (clamp(((_2054 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_470].w, 0.0, 1.0) * clamp(_1909 * 9.0, 0.0, 1.0)) * clamp((_2055 - _1909) / (_2055 * 0.550000011920928955078125), 0.0, 1.0);
                    if (_2069 <= 0.0199999995529651641845703125)
                    {
                        _2183 = _1979 * _1952;
                        break;
                    }
                    vec3 _2074 = fract(_1951);
                    float _2076 = _2074.z * 64.0;
                    float _2078 = min(floor(_2076), 63.0);
                    vec4 _2092 = textureLod(cloudNoise, (((vec2(_2078 - 8.0 * trunc(_2078 / 8.0), floor(_2078 * 0.125)) * 66.0) + vec2(1.0)) + (_2074.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _2104 = mix(clamp(((mix(_2092.xy, _2092.zw, vec2(_2076 - _2078)).x - 1.0) + _2069) / max(_2069, 0.0500000007450580596923828125), 0.0, 1.0), _1979, _1952);
                    bool _2108;
                    if (_1894 < 0)
                    {
                        _2108 = _2104 > 0.0;
                    }
                    else
                    {
                        _2108 = false;
                    }
                    float _2182;
                    if (_2108)
                    {
                        vec3 _2116 = _1951 * 5.0;
                        vec3 _2117 = fract(_2116);
                        float _2119 = _2117.z * 64.0;
                        float _2121 = min(floor(_2119), 63.0);
                        vec4 _2135 = textureLod(cloudNoise, (((vec2(_2121 - 8.0 * trunc(_2121 / 8.0), floor(_2121 * 0.125)) * 66.0) + vec2(1.0)) + (_2117.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec3 _2145 = fract((_2116 * 3.0) + vec3(0.37000000476837158203125));
                        float _2147 = _2145.z * 64.0;
                        float _2149 = min(floor(_2147), 63.0);
                        vec4 _2163 = textureLod(cloudNoise, (((vec2(_2149 - 8.0 * trunc(_2149 / 8.0), floor(_2149 * 0.125)) * 66.0) + vec2(1.0)) + (_2145.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        float _2171 = (mix(_2135.xy, _2135.zw, vec2(_2119 - _2121)).y * 0.699999988079071044921875) + (mix(_2163.xy, _2163.zw, vec2(_2147 - _2149)).y * 0.300000011920928955078125);
                        float _2177 = (mix(1.0 - _2171, _2171, clamp(_1909 * 5.0, 0.0, 1.0)) * (_977.w * clamp(2.0 - (_1857 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                        _2182 = clamp((_2104 - _2177) / (1.0 - _2177), 0.0, 1.0);
                    }
                    else
                    {
                        _2182 = _2104;
                    }
                    _2183 = _2182;
                    break;
                } while(false);
                _1893 = _1892 + (_2183 * (_1888 - _1891));
                _1889 = _1888 * 4.400000095367431640625;
            }
            float _2197 = clamp((_1872 - cloudSpans[_323].x) / cloudSpans[_323].y, 0.0, 1.0);
            _485 = _484 + (vec2(_1857 + (_1875 * 0.5), 1.0) * _1883);
            _488 = _487 + ((((_482 * dot(_276, vec3(1.0, 0.75, 0.60000002384185791015625) * exp(vec3(1.0, 0.300000011920928955078125, 0.07999999821186065673828125) * (-(_1892 * _977.z))))) * 0.89999997615814208984375) + (mix(cloudBelow, cloudAbove, vec3(0.25 + (0.75 * _2197))) * mix(0.550000011920928955078125, 1.0, _2197))) * _1883);
            _490 = _489;
            _492 = min(_1863 * 1.60000002384185791015625, 1.0);
            _494 = _493 * _1881;
            _496 = _1857 + _1875;
        }
        float _2341;
        vec4 _2342;
        if (_484.y > 0.0)
        {
            bool _2220 = _493 < 0.039999999105930328369140625;
            float _2226;
            if (_2220)
            {
                _2226 = 1.0 / (1.0 - _493);
            }
            else
            {
                _2226 = 1.0;
            }
            float _2228 = _2220 ? 0.0 : _493;
            float _2230 = _484.x / _484.y;
            float _2235 = _2230 * (((2.0 * _451) * _227) + _2230);
            float _2243 = _2230 * 1000.0;
            float _2248 = eye.y + (((cloudHeight + (_2235 / (sqrt(max((_451 * _451) + _2235, 0.0)) + _451))) - cloudHeight) * 1000.0);
            vec3 _2292;
            if (airHides.y > 0.0)
            {
                float _2270 = max((eye.y - airFloor) * airThinning, -4.0);
                float _2273 = max((_2248 - airFloor) * airThinning, -4.0);
                float _2274 = _2273 - _2270;
                float _2288;
                if (abs(_2274) > 0.001000000047497451305389404296875)
                {
                    _2288 = (exp(-_2270) - exp(-_2273)) / _2274;
                }
                else
                {
                    _2288 = exp(-_2270);
                }
                _2292 = exp((-airHides) * (_2243 * _2288));
            }
            else
            {
                _2292 = vec3(exp((-cloudHaze) * _2230));
            }
            vec3 _2328;
            if (fogThickness > 0.0)
            {
                float _2306 = max((eye.y - fogFloor) * fogThinning, -4.0);
                float _2309 = max((_2248 - fogFloor) * fogThinning, -4.0);
                float _2310 = _2309 - _2306;
                float _2324;
                if (abs(_2310) > 0.001000000047497451305389404296875)
                {
                    _2324 = (exp(-_2306) - exp(-_2309)) / _2310;
                }
                else
                {
                    _2324 = exp(-_2306);
                }
                _2328 = _2292 * exp(((-fogThickness) * _2243) * _2324);
            }
            else
            {
                _2328 = _2292;
            }
            vec3 _2333 = _285.xyz + (((_487 * _2226) * _283) * _2328);
            vec4 _2334 = vec4(_2333.x, _2333.y, _2333.z, _285.w);
            _2334.w = _285.w + ((_283 * (1.0 - _2228)) * dot(_2328, vec3(0.3333333432674407958984375)));
            _2341 = _283 * _2228;
            _2342 = _2334;
        }
        else
        {
            _2341 = _283;
            _2342 = _285;
        }
        _284 = _2341;
        _286 = _2342;
    }
    finalColor = _285;
}
