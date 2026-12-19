// Made from cloud_view.frag.hlsl by tools/build_shaders.py; edit that file instead. 898d465b5aa46b7f
float _130;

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
    vec3 _173 = normalize((rayCorner + (rayAcross * pass_TEXCOORD0.x)) + (rayAlong * pass_TEXCOORD0.y));
    float _183 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy + vec2(5.588237762451171875 * cloudSeed), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _186 = dot(_173, sunDirection);
    vec3 _219 = mix(vec3(0.074603877961635589599609375 / pow(max(1.0625 - ((-0.5) * _186), 9.9999997473787516355514526367188e-05), 1.5), 0.078431554138660430908203125 / pow(max(1.014400005340576171875 - ((-0.23999999463558197021484375) * _186), 9.9999997473787516355514526367188e-05), 1.5), 0.07929098606109619140625 / pow(max(1.00360000133514404296875 - ((-0.119999997317790985107421875) * _186), 9.9999997473787516355514526367188e-05), 1.5)), vec3(0.02864788472652435302734375 / pow(max(1.6400001049041748046875 - (1.60000002384185791015625 * _186), 9.9999997473787516355514526367188e-05), 1.5), 0.06684507429599761962890625 / pow(max(1.15999996662139892578125 - (0.800000011920928955078125 * _186), 9.9999997473787516355514526367188e-05), 1.5), 0.07639436423778533935546875 / pow(max(1.03999996185302734375 - (0.4000000059604644775390625 * _186), 9.9999997473787516355514526367188e-05), 1.5)), vec3(0.60000002384185791015625));
    vec4 _228;
    _228 = vec4(0.0);
    float _222;
    float _225;
    float _227;
    vec4 _229;
    float _221;
    float _224;
    float _226 = 1.0;
    int _230 = 0;
    for (; _230 < 4; _221 = _222, _224 = _225, _226 = _227, _228 = _229, _230++)
    {
        float _235 = _173.y;
        int _256 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _257 = _235 < 0.0;
        bool _261;
        if (_257)
        {
            _261 = _230 < _256;
        }
        else
        {
            _261 = false;
        }
        int _267;
        if (_261)
        {
            _267 = (_256 - 1) - _230;
        }
        else
        {
            _267 = _230;
        }
        bool _276;
        if (_267 < cloudCount)
        {
            _276 = cloudSpans[_267].z <= 0.0;
        }
        else
        {
            _276 = true;
        }
        bool _281;
        if (!_276)
        {
            _281 = _226 < 0.00999999977648258209228515625;
        }
        else
        {
            _281 = true;
        }
        bool _363;
        if (!_281)
        {
            float _289 = cloudSpans[_267].x + cloudSpans[_267].y;
            float _359;
            float _360;
            bool _361;
            do
            {
                float _295 = (cloudRadius + cloudHeight) * _235;
                float _298 = 2.0 * cloudRadius;
                float _300 = (cloudHeight - _289) * ((cloudHeight + _289) + _298);
                float _304 = (cloudHeight - cloudSpans[_267].x) * ((cloudHeight + cloudSpans[_267].x) + _298);
                float _305 = _295 * _295;
                float _309 = _305 - _300;
                float _310 = _305 - _304;
                if (_309 <= 0.0)
                {
                    _359 = 0.0;
                    _360 = 0.0;
                    _361 = false;
                    break;
                }
                if (cloudHeight < cloudSpans[_267].x)
                {
                    bool _320;
                    if (_257)
                    {
                        _320 = (_305 - (cloudHeight * (cloudHeight + _298))) > 0.0;
                    }
                    else
                    {
                        _320 = false;
                    }
                    if (_320)
                    {
                        _359 = 0.0;
                        _360 = 0.0;
                        _361 = false;
                        break;
                    }
                    _359 = (-_300) / (sqrt(_309) + _295);
                    _360 = (-_304) / (sqrt(_310) + _295);
                    _361 = true;
                    break;
                }
                bool _331 = cloudHeight > _289;
                bool _335;
                if (_331)
                {
                    _335 = _235 >= 0.0;
                }
                else
                {
                    _335 = false;
                }
                if (_335)
                {
                    _359 = 0.0;
                    _360 = 0.0;
                    _361 = false;
                    break;
                }
                float _344;
                if (_331)
                {
                    _344 = _300 / (sqrt(_309) - _295);
                }
                else
                {
                    _344 = 0.0;
                }
                bool _348;
                if (_257)
                {
                    _348 = _310 > 0.0;
                }
                else
                {
                    _348 = false;
                }
                float _357;
                if (_348)
                {
                    _357 = _304 / (sqrt(_310) - _295);
                }
                else
                {
                    _357 = sqrt(_309) - _295;
                }
                _359 = _357;
                _360 = _344;
                _361 = _357 > _344;
                break;
            } while(false);
            _222 = _359;
            _225 = _360;
            _363 = !_361;
        }
        else
        {
            _222 = _221;
            _225 = _224;
            _363 = true;
        }
        if (_363)
        {
            _227 = _226;
            _229 = _228;
            continue;
        }
        float _370 = min(cloudSpans[_267].y * 0.0333333350718021392822265625, 0.0599999986588954925537109375);
        float _382 = max(0.00999999977648258209228515625, min((1.0 + log(max((_222 * 0.0199999995529651641845703125) / _370, 1.0))) * 0.00434027798473834991455078125, log(_222 / max(_225, 0.001000000047497451305389404296875)) * 0.00434027798473834991455078125));
        float _384 = (_222 - _225) * 0.100000001490116119384765625;
        float _393 = _225 + ((min(min(max(_370, _225 * _382), max(_225 * 0.300000011920928955078125, 0.011999999172985553741455078125)), _384) * 1.60000002384185791015625) * _183);
        float _396 = cloudRadius + cloudHeight;
        float _403 = clamp(((_396 * sunDirection.y) + (_225 * _186)) / _396, -1.0, 1.0);
        float _412 = (((float(int(sign(_403))) * pow(abs(_403), 0.3333333432674407958984375)) * 0.5) + 0.5) * 7.0;
        int _414 = min(int(_412), 6);
        int _415 = _267 * 8;
        int _416 = _415 + _414;
        vec3 _427 = mix(cloudSuns[_416].xyz, cloudSuns[_416 + 1].xyz, vec3(_412 - float(_414)));
        vec2 _429;
        vec3 _432;
        float _438;
        _429 = vec2(0.0);
        _432 = vec3(0.0);
        _438 = 1.0;
        vec2 _430;
        vec3 _433;
        float _435;
        float _437;
        float _439;
        float _441;
        float _434 = _225;
        float _436 = 0.0;
        float _440 = _393;
        int _442 = 0;
        for (; _442 < 180; _429 = _430, _432 = _433, _434 = _435, _436 = _437, _438 = _439, _440 = _441, _442++)
        {
            bool _451;
            if (_440 < _222)
            {
                _451 = _438 < 0.00999999977648258209228515625;
            }
            else
            {
                _451 = true;
            }
            if (_451)
            {
                break;
            }
            vec4 _474;
            float _475;
            float _477;
            float _459 = min(min(max(_370, _440 * _382), max(_440 * 0.300000011920928955078125, 0.011999999172985553741455078125)), _384);
            vec3 _460 = _173 * _440;
            float _462 = (2.0 * _396) * _235;
            float _464 = _440 * (_462 + _440);
            float _465 = _396 * _396;
            float _719;
            do
            {
                _474 = cloudSpans[_267];
                _475 = _474.x;
                float _476 = (cloudHeight + (_464 / (sqrt(max(_465 + _464, 0.0)) + _396))) - _475;
                _477 = _474.y;
                float _478 = _476 / _477;
                bool _483;
                if (_478 > 0.0)
                {
                    _483 = _478 >= 1.0;
                }
                else
                {
                    _483 = true;
                }
                if (_483)
                {
                    _719 = 0.0;
                    break;
                }
                vec2 _486 = _460.xz;
                bool _492 = _267 < 2;
                vec4 _500;
                if (_492)
                {
                    _500 = cloudWays;
                }
                else
                {
                    _500 = cloudMoreWays;
                }
                bool _502 = (_267 - 2 * (_267 / 2)) == 0;
                vec2 _508;
                if (_502)
                {
                    _508 = _500.xy;
                }
                else
                {
                    _508 = _500.zw;
                }
                vec4 _158 = textureLod(cloudMap, cloudMaps[_267].xy + (vec2(dot(_486, _508) * cloudMaps[_267].w, dot(_486, vec2(-_508.y, _508.x))) * cloudMaps[_267].z), 0.0);
                float _531 = _460.x;
                float _535 = _460.z;
                vec4 _541 = sin(((cloudWeather[0] * _531) + (cloudWeather[1] * _535)) + cloudWeather[2]);
                float _564 = clamp((_158[uint(_267)] - 4.0) + ((dot(_541, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _531) + (cloudWeather[4] * _535)) + cloudWeather[5]) + (_541.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_415 + 1].w), 0.0, 1.0);
                float _565 = mix(0.25, 1.0, _564);
                float _579 = (clamp(((_564 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_415].w, 0.0, 1.0) * clamp(_478 * 9.0, 0.0, 1.0)) * clamp((_565 - _478) / (_565 * 0.550000011920928955078125), 0.0, 1.0);
                if (_579 <= 0.0199999995529651641845703125)
                {
                    _719 = 0.0;
                    break;
                }
                vec4 _592;
                if (_492)
                {
                    _592 = cloudWays;
                }
                else
                {
                    _592 = cloudMoreWays;
                }
                vec2 _598;
                if (_502)
                {
                    _598 = _592.xy;
                }
                else
                {
                    _598 = _592.zw;
                }
                vec3 _610 = cloudShapes[_267].xyz + (vec3(dot(_486, _598) * cloudMaps[_267].w, dot(_486, vec2(-_598.y, _598.x)), _476) * cloudShapes[_267].w);
                vec3 _613 = fract(_610);
                float _615 = _613.z * 64.0;
                float _617 = min(floor(_615), 63.0);
                vec4 _631 = textureLod(cloudNoise, (((vec2(_617 - 8.0 * trunc(_617 / 8.0), floor(_617 * 0.125)) * 66.0) + vec2(1.0)) + (_613.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _643 = clamp(((mix(mix(_631.xy, _631.zw, vec2(_615 - _617)).x, 0.5, clamp(_440 * 0.0041666668839752674102783203125, 0.0, 1.0)) - 1.0) + _579) / max(_579, 0.0500000007450580596923828125), 0.0, 1.0);
                float _718;
                if (_643 > 0.0)
                {
                    vec3 _652 = _610 * 5.0;
                    vec3 _653 = fract(_652);
                    float _655 = _653.z * 64.0;
                    float _657 = min(floor(_655), 63.0);
                    vec4 _671 = textureLod(cloudNoise, (((vec2(_657 - 8.0 * trunc(_657 / 8.0), floor(_657 * 0.125)) * 66.0) + vec2(1.0)) + (_653.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _681 = fract((_652 * 3.0) + vec3(0.37000000476837158203125));
                    float _683 = _681.z * 64.0;
                    float _685 = min(floor(_683), 63.0);
                    vec4 _699 = textureLod(cloudNoise, (((vec2(_685 - 8.0 * trunc(_685 / 8.0), floor(_685 * 0.125)) * 66.0) + vec2(1.0)) + (_681.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _707 = (mix(_671.xy, _671.zw, vec2(_655 - _657)).y * 0.699999988079071044921875) + (mix(_699.xy, _699.zw, vec2(_683 - _685)).y * 0.300000011920928955078125);
                    float _713 = (mix(1.0 - _707, _707, clamp(_478 * 5.0, 0.0, 1.0)) * (_474.w * clamp(2.0 - (_440 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                    _718 = clamp((_643 - _713) / (1.0 - _713), 0.0, 1.0);
                }
                else
                {
                    _718 = _643;
                }
                _719 = _718;
                break;
            } while(false);
            if (_719 <= 0.0)
            {
                _430 = _429;
                _433 = _432;
                _435 = _440;
                _437 = 0.0;
                _439 = _438;
                _441 = _440 + (_459 * 1.60000002384185791015625);
                continue;
            }
            float _731 = clamp(min(_459 / _370, cloudSpans[_267].z * _459) - 1.0, 0.0, 1.0);
            bool _736;
            if (_436 <= 0.0)
            {
                _736 = _731 > 0.0;
            }
            else
            {
                _736 = false;
            }
            float _1261;
            float _1262;
            if (_736)
            {
                float _743;
                _743 = _440;
                float _741;
                float _744;
                float _740 = _434;
                int _745 = 0;
                for (; _745 < 4; _740 = _741, _743 = _744, _745++)
                {
                    float _750 = _740 + _743;
                    float _751 = _750 * 0.5;
                    vec3 _752 = _173 * _751;
                    float _754 = _751 * (_462 + _751);
                    float _1005;
                    do
                    {
                        float _763 = (cloudHeight + (_754 / (sqrt(max(_465 + _754, 0.0)) + _396))) - _475;
                        float _764 = _763 / _477;
                        bool _769;
                        if (_764 > 0.0)
                        {
                            _769 = _764 >= 1.0;
                        }
                        else
                        {
                            _769 = true;
                        }
                        if (_769)
                        {
                            _1005 = 0.0;
                            break;
                        }
                        vec2 _772 = _752.xz;
                        bool _778 = _267 < 2;
                        vec4 _786;
                        if (_778)
                        {
                            _786 = cloudWays;
                        }
                        else
                        {
                            _786 = cloudMoreWays;
                        }
                        bool _788 = (_267 - 2 * (_267 / 2)) == 0;
                        vec2 _794;
                        if (_788)
                        {
                            _794 = _786.xy;
                        }
                        else
                        {
                            _794 = _786.zw;
                        }
                        vec4 _157 = textureLod(cloudMap, cloudMaps[_267].xy + (vec2(dot(_772, _794) * cloudMaps[_267].w, dot(_772, vec2(-_794.y, _794.x))) * cloudMaps[_267].z), 0.0);
                        float _817 = _752.x;
                        float _821 = _752.z;
                        vec4 _827 = sin(((cloudWeather[0] * _817) + (cloudWeather[1] * _821)) + cloudWeather[2]);
                        float _850 = clamp((_157[uint(_267)] - 4.0) + ((dot(_827, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _817) + (cloudWeather[4] * _821)) + cloudWeather[5]) + (_827.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_415 + 1].w), 0.0, 1.0);
                        float _851 = mix(0.25, 1.0, _850);
                        float _865 = (clamp(((_850 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_415].w, 0.0, 1.0) * clamp(_764 * 9.0, 0.0, 1.0)) * clamp((_851 - _764) / (_851 * 0.550000011920928955078125), 0.0, 1.0);
                        if (_865 <= 0.0199999995529651641845703125)
                        {
                            _1005 = 0.0;
                            break;
                        }
                        vec4 _878;
                        if (_778)
                        {
                            _878 = cloudWays;
                        }
                        else
                        {
                            _878 = cloudMoreWays;
                        }
                        vec2 _884;
                        if (_788)
                        {
                            _884 = _878.xy;
                        }
                        else
                        {
                            _884 = _878.zw;
                        }
                        vec3 _896 = cloudShapes[_267].xyz + (vec3(dot(_772, _884) * cloudMaps[_267].w, dot(_772, vec2(-_884.y, _884.x)), _763) * cloudShapes[_267].w);
                        vec3 _899 = fract(_896);
                        float _901 = _899.z * 64.0;
                        float _903 = min(floor(_901), 63.0);
                        vec4 _917 = textureLod(cloudNoise, (((vec2(_903 - 8.0 * trunc(_903 / 8.0), floor(_903 * 0.125)) * 66.0) + vec2(1.0)) + (_899.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        float _929 = clamp(((mix(mix(_917.xy, _917.zw, vec2(_901 - _903)).x, 0.5, clamp(_750 * 0.00208333344198763370513916015625, 0.0, 1.0)) - 1.0) + _865) / max(_865, 0.0500000007450580596923828125), 0.0, 1.0);
                        float _1004;
                        if (_929 > 0.0)
                        {
                            vec3 _938 = _896 * 5.0;
                            vec3 _939 = fract(_938);
                            float _941 = _939.z * 64.0;
                            float _943 = min(floor(_941), 63.0);
                            vec4 _957 = textureLod(cloudNoise, (((vec2(_943 - 8.0 * trunc(_943 / 8.0), floor(_943 * 0.125)) * 66.0) + vec2(1.0)) + (_939.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                            vec3 _967 = fract((_938 * 3.0) + vec3(0.37000000476837158203125));
                            float _969 = _967.z * 64.0;
                            float _971 = min(floor(_969), 63.0);
                            vec4 _985 = textureLod(cloudNoise, (((vec2(_971 - 8.0 * trunc(_971 / 8.0), floor(_971 * 0.125)) * 66.0) + vec2(1.0)) + (_967.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                            float _993 = (mix(_957.xy, _957.zw, vec2(_941 - _943)).y * 0.699999988079071044921875) + (mix(_985.xy, _985.zw, vec2(_969 - _971)).y * 0.300000011920928955078125);
                            float _999 = (mix(1.0 - _993, _993, clamp(_764 * 5.0, 0.0, 1.0)) * (_474.w * clamp(2.0 - (_750 * 0.0333333350718021392822265625), 0.0, 1.0))) * 0.699999988079071044921875;
                            _1004 = clamp((_929 - _999) / (1.0 - _999), 0.0, 1.0);
                        }
                        else
                        {
                            _1004 = _929;
                        }
                        _1005 = _1004;
                        break;
                    } while(false);
                    bool _1006 = _1005 > 0.0;
                    _741 = _1006 ? _740 : _751;
                    _744 = _1006 ? _751 : _743;
                }
                vec3 _1007 = _173 * _743;
                float _1009 = _743 * (_462 + _743);
                float _1260;
                do
                {
                    float _1018 = (cloudHeight + (_1009 / (sqrt(max(_465 + _1009, 0.0)) + _396))) - _475;
                    float _1019 = _1018 / _477;
                    bool _1024;
                    if (_1019 > 0.0)
                    {
                        _1024 = _1019 >= 1.0;
                    }
                    else
                    {
                        _1024 = true;
                    }
                    if (_1024)
                    {
                        _1260 = 0.0;
                        break;
                    }
                    vec2 _1027 = _1007.xz;
                    bool _1033 = _267 < 2;
                    vec4 _1041;
                    if (_1033)
                    {
                        _1041 = cloudWays;
                    }
                    else
                    {
                        _1041 = cloudMoreWays;
                    }
                    bool _1043 = (_267 - 2 * (_267 / 2)) == 0;
                    vec2 _1049;
                    if (_1043)
                    {
                        _1049 = _1041.xy;
                    }
                    else
                    {
                        _1049 = _1041.zw;
                    }
                    vec4 _156 = textureLod(cloudMap, cloudMaps[_267].xy + (vec2(dot(_1027, _1049) * cloudMaps[_267].w, dot(_1027, vec2(-_1049.y, _1049.x))) * cloudMaps[_267].z), 0.0);
                    float _1072 = _1007.x;
                    float _1076 = _1007.z;
                    vec4 _1082 = sin(((cloudWeather[0] * _1072) + (cloudWeather[1] * _1076)) + cloudWeather[2]);
                    float _1105 = clamp((_156[uint(_267)] - 4.0) + ((dot(_1082, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1072) + (cloudWeather[4] * _1076)) + cloudWeather[5]) + (_1082.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_415 + 1].w), 0.0, 1.0);
                    float _1106 = mix(0.25, 1.0, _1105);
                    float _1120 = (clamp(((_1105 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_415].w, 0.0, 1.0) * clamp(_1019 * 9.0, 0.0, 1.0)) * clamp((_1106 - _1019) / (_1106 * 0.550000011920928955078125), 0.0, 1.0);
                    if (_1120 <= 0.0199999995529651641845703125)
                    {
                        _1260 = 0.0;
                        break;
                    }
                    vec4 _1133;
                    if (_1033)
                    {
                        _1133 = cloudWays;
                    }
                    else
                    {
                        _1133 = cloudMoreWays;
                    }
                    vec2 _1139;
                    if (_1043)
                    {
                        _1139 = _1133.xy;
                    }
                    else
                    {
                        _1139 = _1133.zw;
                    }
                    vec3 _1151 = cloudShapes[_267].xyz + (vec3(dot(_1027, _1139) * cloudMaps[_267].w, dot(_1027, vec2(-_1139.y, _1139.x)), _1018) * cloudShapes[_267].w);
                    vec3 _1154 = fract(_1151);
                    float _1156 = _1154.z * 64.0;
                    float _1158 = min(floor(_1156), 63.0);
                    vec4 _1172 = textureLod(cloudNoise, (((vec2(_1158 - 8.0 * trunc(_1158 / 8.0), floor(_1158 * 0.125)) * 66.0) + vec2(1.0)) + (_1154.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _1184 = clamp(((mix(mix(_1172.xy, _1172.zw, vec2(_1156 - _1158)).x, 0.5, clamp(_743 * 0.0041666668839752674102783203125, 0.0, 1.0)) - 1.0) + _1120) / max(_1120, 0.0500000007450580596923828125), 0.0, 1.0);
                    float _1259;
                    if (_1184 > 0.0)
                    {
                        vec3 _1193 = _1151 * 5.0;
                        vec3 _1194 = fract(_1193);
                        float _1196 = _1194.z * 64.0;
                        float _1198 = min(floor(_1196), 63.0);
                        vec4 _1212 = textureLod(cloudNoise, (((vec2(_1198 - 8.0 * trunc(_1198 / 8.0), floor(_1198 * 0.125)) * 66.0) + vec2(1.0)) + (_1194.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec3 _1222 = fract((_1193 * 3.0) + vec3(0.37000000476837158203125));
                        float _1224 = _1222.z * 64.0;
                        float _1226 = min(floor(_1224), 63.0);
                        vec4 _1240 = textureLod(cloudNoise, (((vec2(_1226 - 8.0 * trunc(_1226 / 8.0), floor(_1226 * 0.125)) * 66.0) + vec2(1.0)) + (_1222.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        float _1248 = (mix(_1212.xy, _1212.zw, vec2(_1196 - _1198)).y * 0.699999988079071044921875) + (mix(_1240.xy, _1240.zw, vec2(_1224 - _1226)).y * 0.300000011920928955078125);
                        float _1254 = (mix(1.0 - _1248, _1248, clamp(_1019 * 5.0, 0.0, 1.0)) * (_474.w * clamp(2.0 - (_743 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                        _1259 = clamp((_1184 - _1254) / (1.0 - _1254), 0.0, 1.0);
                    }
                    else
                    {
                        _1259 = _1184;
                    }
                    _1260 = _1259;
                    break;
                } while(false);
                _1261 = _1260;
                _1262 = _743;
            }
            else
            {
                _1261 = _719;
                _1262 = _440;
            }
            float _1273;
            if (_436 > 0.0)
            {
                _1273 = _436;
            }
            else
            {
                _1273 = mix(1.0, 0.20000000298023223876953125, _731);
            }
            vec3 _1274 = _173 * _1262;
            float _1276 = _1262 * (_462 + _1262);
            float _1282 = cloudHeight + (_1276 / (sqrt(max(_465 + _1276, 0.0)) + _396));
            float _1285 = (_459 * _1273) * mix(1.0, 1.0, _438);
            float _1291 = exp(((-(_1261 * smoothstep(0.0, cloudSuns[2].w + 9.9999997473787516355514526367188e-06, _1262))) * cloudSpans[_267].z) * _1285);
            float _1293 = _438 * (1.0 - _1291);
            float _1298 = _477 * 0.0350000001490116119384765625;
            float _1300_copy;
            float _1304;
            _1304 = 0.0;
            float _1301;
            float _1305;
            float _1300 = _1298;
            float _1303 = 0.0;
            int _1306 = 0;
            for (; _1306 < 5; _1300_copy = _1300, _1300 = _1301, _1303 = _1300_copy, _1304 = _1305, _1306++)
            {
                float _1312 = (_1303 + _1300) * 0.5;
                vec3 _1314 = _1274 + (sunDirection * _1312);
                float _1565;
                do
                {
                    float _1320 = (_1282 + (sunDirection.y * _1312)) - _475;
                    float _1321 = _1320 / _477;
                    bool _1326;
                    if (_1321 > 0.0)
                    {
                        _1326 = _1321 >= 1.0;
                    }
                    else
                    {
                        _1326 = true;
                    }
                    if (_1326)
                    {
                        _1565 = 0.0;
                        break;
                    }
                    vec2 _1329 = _1314.xz;
                    bool _1335 = _267 < 2;
                    vec4 _1343;
                    if (_1335)
                    {
                        _1343 = cloudWays;
                    }
                    else
                    {
                        _1343 = cloudMoreWays;
                    }
                    bool _1345 = (_267 - 2 * (_267 / 2)) == 0;
                    vec2 _1351;
                    if (_1345)
                    {
                        _1351 = _1343.xy;
                    }
                    else
                    {
                        _1351 = _1343.zw;
                    }
                    vec4 _155 = textureLod(cloudMap, cloudMaps[_267].xy + (vec2(dot(_1329, _1351) * cloudMaps[_267].w, dot(_1329, vec2(-_1351.y, _1351.x))) * cloudMaps[_267].z), 0.0);
                    float _1374 = _1314.x;
                    float _1378 = _1314.z;
                    vec4 _1384 = sin(((cloudWeather[0] * _1374) + (cloudWeather[1] * _1378)) + cloudWeather[2]);
                    float _1407 = clamp((_155[uint(_267)] - 4.0) + ((dot(_1384, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1374) + (cloudWeather[4] * _1378)) + cloudWeather[5]) + (_1384.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_415 + 1].w), 0.0, 1.0);
                    float _1408 = mix(0.25, 1.0, _1407);
                    float _1422 = (clamp(((_1407 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_415].w, 0.0, 1.0) * clamp(_1321 * 9.0, 0.0, 1.0)) * clamp((_1408 - _1321) / (_1408 * 0.550000011920928955078125), 0.0, 1.0);
                    if (_1422 <= 0.0199999995529651641845703125)
                    {
                        _1565 = 0.0;
                        break;
                    }
                    vec4 _1435;
                    if (_1335)
                    {
                        _1435 = cloudWays;
                    }
                    else
                    {
                        _1435 = cloudMoreWays;
                    }
                    vec2 _1441;
                    if (_1345)
                    {
                        _1441 = _1435.xy;
                    }
                    else
                    {
                        _1441 = _1435.zw;
                    }
                    vec3 _1453 = cloudShapes[_267].xyz + (vec3(dot(_1329, _1441) * cloudMaps[_267].w, dot(_1329, vec2(-_1441.y, _1441.x)), _1320) * cloudShapes[_267].w);
                    vec3 _1456 = fract(_1453);
                    float _1458 = _1456.z * 64.0;
                    float _1460 = min(floor(_1458), 63.0);
                    vec4 _1474 = textureLod(cloudNoise, (((vec2(_1460 - 8.0 * trunc(_1460 / 8.0), floor(_1460 * 0.125)) * 66.0) + vec2(1.0)) + (_1456.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _1486 = clamp(((mix(mix(_1474.xy, _1474.zw, vec2(_1458 - _1460)).x, 0.5, clamp(_1262 * 0.0041666668839752674102783203125, 0.0, 1.0)) - 1.0) + _1422) / max(_1422, 0.0500000007450580596923828125), 0.0, 1.0);
                    bool _1490;
                    if (_1306 < 2)
                    {
                        _1490 = _1486 > 0.0;
                    }
                    else
                    {
                        _1490 = false;
                    }
                    float _1564;
                    if (_1490)
                    {
                        vec3 _1498 = _1453 * 5.0;
                        vec3 _1499 = fract(_1498);
                        float _1501 = _1499.z * 64.0;
                        float _1503 = min(floor(_1501), 63.0);
                        vec4 _1517 = textureLod(cloudNoise, (((vec2(_1503 - 8.0 * trunc(_1503 / 8.0), floor(_1503 * 0.125)) * 66.0) + vec2(1.0)) + (_1499.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec3 _1527 = fract((_1498 * 3.0) + vec3(0.37000000476837158203125));
                        float _1529 = _1527.z * 64.0;
                        float _1531 = min(floor(_1529), 63.0);
                        vec4 _1545 = textureLod(cloudNoise, (((vec2(_1531 - 8.0 * trunc(_1531 / 8.0), floor(_1531 * 0.125)) * 66.0) + vec2(1.0)) + (_1527.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        float _1553 = (mix(_1517.xy, _1517.zw, vec2(_1501 - _1503)).y * 0.699999988079071044921875) + (mix(_1545.xy, _1545.zw, vec2(_1529 - _1531)).y * 0.300000011920928955078125);
                        float _1559 = (mix(1.0 - _1553, _1553, clamp(_1321 * 5.0, 0.0, 1.0)) * (_474.w * clamp(2.0 - (_1262 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                        _1564 = clamp((_1486 - _1559) / (1.0 - _1559), 0.0, 1.0);
                    }
                    else
                    {
                        _1564 = _1486;
                    }
                    _1565 = _1564;
                    break;
                } while(false);
                _1305 = _1304 + (_1565 * (_1300 - _1303));
                _1301 = _1300 * 2.099999904632568359375;
            }
            float _1579 = clamp((_1282 - cloudSpans[_267].x) / cloudSpans[_267].y, 0.0, 1.0);
            _430 = _429 + (vec2(_1262 + (_1285 * 0.5), 1.0) * _1293);
            _433 = _432 + ((((_427 * dot(_219, vec3(1.0, 0.75, 0.60000002384185791015625) * exp(vec3(1.0, 0.300000011920928955078125, 0.07999999821186065673828125) * (-(_1304 * _474.z))))) * 0.89999997615814208984375) + (mix(cloudBelow, cloudAbove, vec3(0.25 + (0.75 * _1579))) * mix(0.550000011920928955078125, 1.0, _1579))) * _1293);
            _435 = _434;
            _437 = min(_1273 * 1.60000002384185791015625, 1.0);
            _439 = _438 * _1291;
            _441 = _1262 + _1285;
        }
        float _1714;
        vec4 _1715;
        if (_429.y > 0.0)
        {
            float _1603 = _429.x / _429.y;
            float _1608 = _1603 * (((2.0 * _396) * _235) + _1603);
            float _1616 = _1603 * 1000.0;
            float _1621 = eye.y + (((cloudHeight + (_1608 / (sqrt(max((_396 * _396) + _1608, 0.0)) + _396))) - cloudHeight) * 1000.0);
            vec3 _1665;
            if (airHides.y > 0.0)
            {
                float _1643 = max((eye.y - airFloor) * airThinning, -4.0);
                float _1646 = max((_1621 - airFloor) * airThinning, -4.0);
                float _1647 = _1646 - _1643;
                float _1661;
                if (abs(_1647) > 0.001000000047497451305389404296875)
                {
                    _1661 = (exp(-_1643) - exp(-_1646)) / _1647;
                }
                else
                {
                    _1661 = exp(-_1643);
                }
                _1665 = exp((-airHides) * (_1616 * _1661));
            }
            else
            {
                _1665 = vec3(exp((-cloudHaze) * _1603));
            }
            vec3 _1701;
            if (fogThickness > 0.0)
            {
                float _1679 = max((eye.y - fogFloor) * fogThinning, -4.0);
                float _1682 = max((_1621 - fogFloor) * fogThinning, -4.0);
                float _1683 = _1682 - _1679;
                float _1697;
                if (abs(_1683) > 0.001000000047497451305389404296875)
                {
                    _1697 = (exp(-_1679) - exp(-_1682)) / _1683;
                }
                else
                {
                    _1697 = exp(-_1679);
                }
                _1701 = _1665 * exp(((-fogThickness) * _1616) * _1697);
            }
            else
            {
                _1701 = _1665;
            }
            vec3 _1706 = _228.xyz + ((_432 * _226) * _1701);
            vec4 _1707 = vec4(_1706.x, _1706.y, _1706.z, _228.w);
            _1707.w = _228.w + ((_226 * (1.0 - _438)) * dot(_1701, vec3(0.3333333432674407958984375)));
            _1714 = _226 * _438;
            _1715 = _1707;
        }
        else
        {
            _1714 = _226;
            _1715 = _228;
        }
        _227 = _1714;
        _229 = _1715;
    }
    finalColor = _228;
}
