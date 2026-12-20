// Made from cloud_view.frag.hlsl by tools/build_shaders.py; edit that file instead. 5a0c34425e43892b
float _148;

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
    vec3 _194 = normalize((rayCorner + (rayAcross * pass_TEXCOORD0.x)) + (rayAlong * pass_TEXCOORD0.y));
    float _204 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy + vec2(5.588237762451171875 * cloudSeed), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
    float _207 = dot(_194, sunDirection);
    vec3 _240 = mix(vec3(0.074603877961635589599609375 / pow(max(1.0625 - ((-0.5) * _207), 9.9999997473787516355514526367188e-05), 1.5), 0.078431554138660430908203125 / pow(max(1.014400005340576171875 - ((-0.23999999463558197021484375) * _207), 9.9999997473787516355514526367188e-05), 1.5), 0.07929098606109619140625 / pow(max(1.00360000133514404296875 - ((-0.119999997317790985107421875) * _207), 9.9999997473787516355514526367188e-05), 1.5)), vec3(0.02864788472652435302734375 / pow(max(1.6400001049041748046875 - (1.60000002384185791015625 * _207), 9.9999997473787516355514526367188e-05), 1.5), 0.06684507429599761962890625 / pow(max(1.15999996662139892578125 - (0.800000011920928955078125 * _207), 9.9999997473787516355514526367188e-05), 1.5), 0.07639436423778533935546875 / pow(max(1.03999996185302734375 - (0.4000000059604644775390625 * _207), 9.9999997473787516355514526367188e-05), 1.5)), vec3(0.60000002384185791015625));
    vec4 _249;
    _249 = vec4(0.0);
    float _243;
    float _246;
    float _248;
    vec4 _250;
    float _242;
    float _245;
    float _247 = 1.0;
    int _251 = 0;
    for (; _251 < 4; _242 = _243, _245 = _246, _247 = _248, _249 = _250, _251++)
    {
        float _256 = _194.y;
        int _277 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _278 = _256 < 0.0;
        bool _282;
        if (_278)
        {
            _282 = _251 < _277;
        }
        else
        {
            _282 = false;
        }
        int _288;
        if (_282)
        {
            _288 = (_277 - 1) - _251;
        }
        else
        {
            _288 = _251;
        }
        bool _297;
        if (_288 < cloudCount)
        {
            _297 = cloudSpans[_288].z <= 0.0;
        }
        else
        {
            _297 = true;
        }
        bool _302;
        if (!_297)
        {
            _302 = _247 < 0.00999999977648258209228515625;
        }
        else
        {
            _302 = true;
        }
        bool _384;
        if (!_302)
        {
            float _310 = cloudSpans[_288].x + cloudSpans[_288].y;
            float _380;
            float _381;
            bool _382;
            do
            {
                float _316 = (cloudRadius + cloudHeight) * _256;
                float _319 = 2.0 * cloudRadius;
                float _321 = (cloudHeight - _310) * ((cloudHeight + _310) + _319);
                float _325 = (cloudHeight - cloudSpans[_288].x) * ((cloudHeight + cloudSpans[_288].x) + _319);
                float _326 = _316 * _316;
                float _330 = _326 - _321;
                float _331 = _326 - _325;
                if (_330 <= 0.0)
                {
                    _380 = 0.0;
                    _381 = 0.0;
                    _382 = false;
                    break;
                }
                if (cloudHeight < cloudSpans[_288].x)
                {
                    bool _341;
                    if (_278)
                    {
                        _341 = (_326 - (cloudHeight * (cloudHeight + _319))) > 0.0;
                    }
                    else
                    {
                        _341 = false;
                    }
                    if (_341)
                    {
                        _380 = 0.0;
                        _381 = 0.0;
                        _382 = false;
                        break;
                    }
                    _380 = (-_321) / (sqrt(_330) + _316);
                    _381 = (-_325) / (sqrt(_331) + _316);
                    _382 = true;
                    break;
                }
                bool _352 = cloudHeight > _310;
                bool _356;
                if (_352)
                {
                    _356 = _256 >= 0.0;
                }
                else
                {
                    _356 = false;
                }
                if (_356)
                {
                    _380 = 0.0;
                    _381 = 0.0;
                    _382 = false;
                    break;
                }
                float _365;
                if (_352)
                {
                    _365 = _321 / (sqrt(_330) - _316);
                }
                else
                {
                    _365 = 0.0;
                }
                bool _369;
                if (_278)
                {
                    _369 = _331 > 0.0;
                }
                else
                {
                    _369 = false;
                }
                float _378;
                if (_369)
                {
                    _378 = _325 / (sqrt(_331) - _316);
                }
                else
                {
                    _378 = sqrt(_330) - _316;
                }
                _380 = _378;
                _381 = _365;
                _382 = _378 > _365;
                break;
            } while(false);
            _243 = _380;
            _246 = _381;
            _384 = !_382;
        }
        else
        {
            _243 = _242;
            _246 = _245;
            _384 = true;
        }
        if (_384)
        {
            _248 = _247;
            _250 = _249;
            continue;
        }
        float _391 = min(cloudSpans[_288].y * 0.0333333350718021392822265625, 0.0599999986588954925537109375);
        float _403 = max(0.00999999977648258209228515625, min((1.0 + log(max((_243 * 0.0199999995529651641845703125) / _391, 1.0))) * 0.00434027798473834991455078125, log(_243 / max(_246, 0.001000000047497451305389404296875)) * 0.00434027798473834991455078125));
        float _405 = (_243 - _246) * 0.100000001490116119384765625;
        float _414 = _246 + ((min(min(max(_391, _246 * _403), max(_246 * 0.300000011920928955078125, 0.011999999172985553741455078125)), _405) * 1.60000002384185791015625) * _204);
        float _417 = cloudRadius + cloudHeight;
        float _424 = clamp(((_417 * sunDirection.y) + (_246 * _207)) / _417, -1.0, 1.0);
        float _433 = (((float(int(sign(_424))) * pow(abs(_424), 0.3333333432674407958984375)) * 0.5) + 0.5) * 7.0;
        int _435 = min(int(_433), 6);
        int _436 = _288 * 8;
        int _437 = _436 + _435;
        vec3 _448 = mix(cloudSuns[_437].xyz, cloudSuns[_437 + 1].xyz, vec3(_433 - float(_435)));
        vec2 _450;
        vec3 _453;
        float _459;
        _450 = vec2(0.0);
        _453 = vec3(0.0);
        _459 = 1.0;
        vec2 _451;
        vec3 _454;
        float _456;
        float _458;
        float _460;
        float _462;
        float _455 = _246;
        float _457 = 0.0;
        float _461 = _414;
        int _463 = 0;
        for (; _463 < 180; _450 = _451, _453 = _454, _455 = _456, _457 = _458, _459 = _460, _461 = _462, _463++)
        {
            bool _472;
            if (_461 < _243)
            {
                _472 = _459 < 0.00999999977648258209228515625;
            }
            else
            {
                _472 = true;
            }
            if (_472)
            {
                break;
            }
            float _480 = min(min(max(_391, _461 * _403), max(_461 * 0.300000011920928955078125, 0.011999999172985553741455078125)), _405);
            vec2 _482 = _194.xz * _461;
            float _928;
            do
            {
                if (_461 <= 70.0)
                {
                    _928 = 0.0;
                    break;
                }
                float _491 = _461 * 0.00179999996908009052276611328125;
                float _495 = clamp(_461 / max(abs(cloudHeight - cloudSpans[_288].x), 0.00999999977648258209228515625), 1.0, 10.0);
                vec2 _499 = _482 / vec2(max(length(_482), 0.001000000047497451305389404296875));
                float _507 = smoothstep(2.0, 5.0, (_491 * sqrt(_495)) / (0.0078125 / cloudMaps[_288].z));
                float _510 = _482.x;
                float _514 = _482.y;
                vec4 _520 = sin(((cloudWeather[0] * _510) + (cloudWeather[1] * _514)) + cloudWeather[2]);
                float _541 = (dot(_520, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _510) + (cloudWeather[4] * _514)) + cloudWeather[5]) + (_520.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_436 + 1].w;
                float _708;
                if (_507 < 1.0)
                {
                    vec2 _546 = _499 * (_491 * _495);
                    vec2 _551 = vec2(-_499.y, _499.x) * _491;
                    vec2 _552 = _546 * 0.375;
                    vec2 _554 = _551 * 0.125;
                    vec2 _555 = (_482 + _552) + _554;
                    bool _560 = _288 < 2;
                    vec4 _568;
                    if (_560)
                    {
                        _568 = cloudWays;
                    }
                    else
                    {
                        _568 = cloudMoreWays;
                    }
                    bool _570 = (_288 - 2 * (_288 / 2)) == 0;
                    vec2 _576;
                    if (_570)
                    {
                        _576 = _568.xy;
                    }
                    else
                    {
                        _576 = _568.zw;
                    }
                    vec4 _179 = textureLod(cloudMap, cloudMaps[_288].xy + (vec2(dot(_555, _576) * cloudMaps[_288].w, dot(_555, vec2(-_576.y, _576.x))) * cloudMaps[_288].z), 0.0);
                    uint _591 = uint(_288);
                    vec2 _598 = (_482 - _552) - _554;
                    vec4 _608;
                    if (_560)
                    {
                        _608 = cloudWays;
                    }
                    else
                    {
                        _608 = cloudMoreWays;
                    }
                    vec2 _614;
                    if (_570)
                    {
                        _614 = _608.xy;
                    }
                    else
                    {
                        _614 = _608.zw;
                    }
                    vec4 _178 = textureLod(cloudMap, cloudMaps[_288].xy + (vec2(dot(_598, _614) * cloudMaps[_288].w, dot(_598, vec2(-_614.y, _614.x))) * cloudMaps[_288].z), 0.0);
                    vec2 _633 = _546 * 0.125;
                    vec2 _635 = _551 * 0.375;
                    vec2 _636 = (_482 + _633) - _635;
                    vec4 _646;
                    if (_560)
                    {
                        _646 = cloudWays;
                    }
                    else
                    {
                        _646 = cloudMoreWays;
                    }
                    vec2 _652;
                    if (_570)
                    {
                        _652 = _646.xy;
                    }
                    else
                    {
                        _652 = _646.zw;
                    }
                    vec4 _177 = textureLod(cloudMap, cloudMaps[_288].xy + (vec2(dot(_636, _652) * cloudMaps[_288].w, dot(_636, vec2(-_652.y, _652.x))) * cloudMaps[_288].z), 0.0);
                    vec2 _672 = (_482 - _633) + _635;
                    vec4 _682;
                    if (_560)
                    {
                        _682 = cloudWays;
                    }
                    else
                    {
                        _682 = cloudMoreWays;
                    }
                    vec2 _688;
                    if (_570)
                    {
                        _688 = _682.xy;
                    }
                    else
                    {
                        _688 = _682.zw;
                    }
                    vec4 _176 = textureLod(cloudMap, cloudMaps[_288].xy + (vec2(dot(_672, _688) * cloudMaps[_288].w, dot(_672, vec2(-_688.y, _688.x))) * cloudMaps[_288].z), 0.0);
                    _708 = (((clamp((_179[_591] - 4.0) + _541, 0.0, 1.0) + clamp((_178[_591] - 4.0) + _541, 0.0, 1.0)) + clamp((_177[_591] - 4.0) + _541, 0.0, 1.0)) + clamp((_176[_591] - 4.0) + _541, 0.0, 1.0)) * 0.25;
                }
                else
                {
                    _708 = 0.0;
                }
                float _853;
                if (_507 > 0.0)
                {
                    vec4 _727;
                    if (_288 < 2)
                    {
                        _727 = cloudWays;
                    }
                    else
                    {
                        _727 = cloudMoreWays;
                    }
                    vec2 _735;
                    if ((_288 - 2 * (_288 / 2)) == 0)
                    {
                        _735 = _727.xy;
                    }
                    else
                    {
                        _735 = _727.zw;
                    }
                    vec3 _751 = vec3(vec2(cloudSuns[_436 + 5].w, cloudSuns[_436 + 6].w) + (vec2(dot(_482, _735) * cloudMaps[_288].w, dot(_482, vec2(-_735.y, _735.x))) * (cloudMaps[_288].z * 0.125)), 0.0);
                    vec3 _754 = fract((_751 * 12.0) + vec3(0.4000000059604644775390625));
                    float _756 = _754.z * 64.0;
                    float _758 = min(floor(_756), 63.0);
                    vec4 _772 = textureLod(cloudNoise, (((vec2(_758 - 8.0 * trunc(_758 / 8.0), floor(_758 * 0.125)) * 66.0) + vec2(1.0)) + (_754.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _781 = fract((_751 * 3.0) + vec3(0.2700000107288360595703125));
                    float _783 = _781.z * 64.0;
                    float _785 = min(floor(_783), 63.0);
                    vec4 _799 = textureLod(cloudNoise, (((vec2(_785 - 8.0 * trunc(_785 / 8.0), floor(_785 * 0.125)) * 66.0) + vec2(1.0)) + (_781.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _809 = fract(_751 + vec3(0.61000001430511474609375));
                    float _811 = _809.z * 64.0;
                    float _813 = min(floor(_811), 63.0);
                    vec4 _827 = textureLod(cloudNoise, (((vec2(_813 - 8.0 * trunc(_813 / 8.0), floor(_813 * 0.125)) * 66.0) + vec2(1.0)) + (_809.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _841 = max(cloudSuns[_436 + 4].w, 0.00999999977648258209228515625);
                    _853 = mix(_708, smoothstep(-_841, _841, ((cloudSuns[_436 + 3].w + _541) - 0.5) + ((((((mix(_772.xy, _772.zw, vec2(_756 - _758)).x + (mix(_799.xy, _799.zw, vec2(_783 - _785)).x * 0.800000011920928955078125)) + (mix(_827.xy, _827.zw, vec2(_811 - _813)).x * 0.60000002384185791015625)) * 0.4166666567325592041015625) - 0.5) * _841) * 3.0)), _507);
                }
                else
                {
                    _853 = _708;
                }
                vec4 _869;
                if (_288 < 2)
                {
                    _869 = cloudWays;
                }
                else
                {
                    _869 = cloudMoreWays;
                }
                vec2 _877;
                if ((_288 - 2 * (_288 / 2)) == 0)
                {
                    _877 = _869.xy;
                }
                else
                {
                    _877 = _869.zw;
                }
                vec3 _896 = fract((vec3(vec2(cloudSuns[_436 + 5].w, cloudSuns[_436 + 6].w) + (vec2(dot(_482, _877) * cloudMaps[_288].w, dot(_482, vec2(-_877.y, _877.x))) * (cloudMaps[_288].z * 0.125)), 0.0) * 39.0) + vec3(0.310000002384185791015625));
                float _898 = _896.z * 64.0;
                float _900 = min(floor(_898), 63.0);
                vec4 _914 = textureLod(cloudNoise, (((vec2(_900 - 8.0 * trunc(_900 / 8.0), floor(_900 * 0.125)) * 66.0) + vec2(1.0)) + (_896.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _928 = clamp(_853 + ((((mix(_914.xy, _914.zw, vec2(_898 - _900)).x - 0.5) * 2.400000095367431640625) * _853) * (1.0 - _853)), 0.0, 1.0);
                break;
            } while(false);
            vec4 _943;
            float _944;
            float _946;
            vec3 _929 = _194 * _461;
            float _931 = (2.0 * _417) * _256;
            float _933 = _461 * (_931 + _461);
            float _934 = _417 * _417;
            float _1220;
            do
            {
                _943 = cloudSpans[_288];
                _944 = _943.x;
                float _945 = (cloudHeight + (_933 / (sqrt(max(_934 + _933, 0.0)) + _417))) - _944;
                _946 = _943.y;
                float _947 = _945 / _946;
                bool _952;
                if (_947 > 0.0)
                {
                    _952 = _947 >= 1.0;
                }
                else
                {
                    _952 = true;
                }
                if (_952)
                {
                    _1220 = 0.0;
                    break;
                }
                vec2 _958 = _929.xz;
                bool _959 = _288 < 2;
                vec4 _967;
                if (_959)
                {
                    _967 = cloudWays;
                }
                else
                {
                    _967 = cloudMoreWays;
                }
                bool _969 = (_288 - 2 * (_288 / 2)) == 0;
                vec2 _975;
                if (_969)
                {
                    _975 = _967.xy;
                }
                else
                {
                    _975 = _967.zw;
                }
                vec3 _989 = cloudShapes[_288].xyz + (vec3(dot(_958, _975) * cloudMaps[_288].w, dot(_958, vec2(-_975.y, _975.x)), _945) * cloudShapes[_288].w);
                float _990 = smoothstep(70.0, 260.0, _461);
                float _1019;
                if (_990 > 0.0)
                {
                    float _995 = mix(0.4000000059604644775390625, 1.0, _928);
                    float _1004 = ((_928 * 0.949999988079071044921875) * clamp(_947 * 9.0, 0.0, 1.0)) * clamp((_995 - _947) / (_995 * 0.550000011920928955078125), 0.0, 1.0);
                    float _1005 = _1004 * 0.5;
                    _1019 = mix(min((-log(1.0 - (0.9900000095367431640625 * _1004))) / max((cloudSpans[_288].y * cloudSpans[_288].z) * 0.5, 0.001000000047497451305389404296875), _1005), _1005, pow(_1004, 8.0));
                }
                else
                {
                    _1019 = 0.0;
                }
                if (_990 >= 1.0)
                {
                    _1220 = _1019;
                    break;
                }
                float _1025 = _929.x;
                float _1029 = _929.z;
                vec4 _1035 = sin(((cloudWeather[0] * _1025) + (cloudWeather[1] * _1029)) + cloudWeather[2]);
                vec4 _1068;
                if (_959)
                {
                    _1068 = cloudWays;
                }
                else
                {
                    _1068 = cloudMoreWays;
                }
                vec2 _1074;
                if (_969)
                {
                    _1074 = _1068.xy;
                }
                else
                {
                    _1074 = _1068.zw;
                }
                vec4 _175 = textureLod(cloudMap, cloudMaps[_288].xy + (vec2(dot(_958, _1074) * cloudMaps[_288].w, dot(_958, vec2(-_1074.y, _1074.x))) * cloudMaps[_288].z), 0.0);
                float _1094 = clamp((_175[uint(_288)] - 4.0) + ((dot(_1035, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1025) + (cloudWeather[4] * _1029)) + cloudWeather[5]) + (_1035.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_436 + 1].w), 0.0, 1.0);
                float _1095 = mix(0.25, 1.0, _1094);
                float _1109 = (clamp(((_1094 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_436].w, 0.0, 1.0) * clamp(_947 * 9.0, 0.0, 1.0)) * clamp((_1095 - _947) / (_1095 * 0.550000011920928955078125), 0.0, 1.0);
                if (_1109 <= 0.0199999995529651641845703125)
                {
                    _1220 = _1019 * _990;
                    break;
                }
                vec3 _1114 = fract(_989);
                float _1116 = _1114.z * 64.0;
                float _1118 = min(floor(_1116), 63.0);
                vec4 _1132 = textureLod(cloudNoise, (((vec2(_1118 - 8.0 * trunc(_1118 / 8.0), floor(_1118 * 0.125)) * 66.0) + vec2(1.0)) + (_1114.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _1144 = mix(clamp(((mix(_1132.xy, _1132.zw, vec2(_1116 - _1118)).x - 1.0) + _1109) / max(_1109, 0.0500000007450580596923828125), 0.0, 1.0), _1019, _990);
                float _1219;
                if (_1144 > 0.0)
                {
                    vec3 _1153 = _989 * 5.0;
                    vec3 _1154 = fract(_1153);
                    float _1156 = _1154.z * 64.0;
                    float _1158 = min(floor(_1156), 63.0);
                    vec4 _1172 = textureLod(cloudNoise, (((vec2(_1158 - 8.0 * trunc(_1158 / 8.0), floor(_1158 * 0.125)) * 66.0) + vec2(1.0)) + (_1154.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _1182 = fract((_1153 * 3.0) + vec3(0.37000000476837158203125));
                    float _1184 = _1182.z * 64.0;
                    float _1186 = min(floor(_1184), 63.0);
                    vec4 _1200 = textureLod(cloudNoise, (((vec2(_1186 - 8.0 * trunc(_1186 / 8.0), floor(_1186 * 0.125)) * 66.0) + vec2(1.0)) + (_1182.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _1208 = (mix(_1172.xy, _1172.zw, vec2(_1156 - _1158)).y * 0.699999988079071044921875) + (mix(_1200.xy, _1200.zw, vec2(_1184 - _1186)).y * 0.300000011920928955078125);
                    float _1214 = (mix(1.0 - _1208, _1208, clamp(_947 * 5.0, 0.0, 1.0)) * (_943.w * clamp(2.0 - (_461 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                    _1219 = clamp((_1144 - _1214) / (1.0 - _1214), 0.0, 1.0);
                }
                else
                {
                    _1219 = _1144;
                }
                _1220 = _1219;
                break;
            } while(false);
            if (_1220 <= 0.0)
            {
                _451 = _450;
                _454 = _453;
                _456 = _461;
                _458 = 0.0;
                _460 = _459;
                _462 = _461 + (_480 * 1.60000002384185791015625);
                continue;
            }
            float _1232 = clamp(min(_480 / _391, cloudSpans[_288].z * _480) - 1.0, 0.0, 1.0);
            bool _1237;
            if (_457 <= 0.0)
            {
                _1237 = _1232 > 0.0;
            }
            else
            {
                _1237 = false;
            }
            float _1822;
            float _1823;
            if (_1237)
            {
                float _1244;
                _1244 = _461;
                float _1242;
                float _1245;
                float _1241 = _455;
                int _1246 = 0;
                for (; _1246 < 4; _1241 = _1242, _1244 = _1245, _1246++)
                {
                    float _1251 = _1241 + _1244;
                    float _1252 = _1251 * 0.5;
                    vec3 _1253 = _194 * _1252;
                    float _1255 = _1252 * (_931 + _1252);
                    float _1536;
                    do
                    {
                        float _1264 = (cloudHeight + (_1255 / (sqrt(max(_934 + _1255, 0.0)) + _417))) - _944;
                        float _1265 = _1264 / _946;
                        bool _1270;
                        if (_1265 > 0.0)
                        {
                            _1270 = _1265 >= 1.0;
                        }
                        else
                        {
                            _1270 = true;
                        }
                        if (_1270)
                        {
                            _1536 = 0.0;
                            break;
                        }
                        vec2 _1276 = _1253.xz;
                        bool _1277 = _288 < 2;
                        vec4 _1285;
                        if (_1277)
                        {
                            _1285 = cloudWays;
                        }
                        else
                        {
                            _1285 = cloudMoreWays;
                        }
                        bool _1287 = (_288 - 2 * (_288 / 2)) == 0;
                        vec2 _1293;
                        if (_1287)
                        {
                            _1293 = _1285.xy;
                        }
                        else
                        {
                            _1293 = _1285.zw;
                        }
                        vec3 _1307 = cloudShapes[_288].xyz + (vec3(dot(_1276, _1293) * cloudMaps[_288].w, dot(_1276, vec2(-_1293.y, _1293.x)), _1264) * cloudShapes[_288].w);
                        float _1308 = smoothstep(70.0, 260.0, _1252);
                        float _1335;
                        if (_1308 > 0.0)
                        {
                            float _1313 = mix(0.4000000059604644775390625, 1.0, _928);
                            float _1322 = ((_928 * 0.949999988079071044921875) * clamp(_1265 * 9.0, 0.0, 1.0)) * clamp((_1313 - _1265) / (_1313 * 0.550000011920928955078125), 0.0, 1.0);
                            float _1323 = _1322 * 0.5;
                            _1335 = mix(min((-log(1.0 - (0.9900000095367431640625 * _1322))) / max((cloudSpans[_288].y * cloudSpans[_288].z) * 0.5, 0.001000000047497451305389404296875), _1323), _1323, pow(_1322, 8.0));
                        }
                        else
                        {
                            _1335 = 0.0;
                        }
                        if (_1308 >= 1.0)
                        {
                            _1536 = _1335;
                            break;
                        }
                        float _1341 = _1253.x;
                        float _1345 = _1253.z;
                        vec4 _1351 = sin(((cloudWeather[0] * _1341) + (cloudWeather[1] * _1345)) + cloudWeather[2]);
                        vec4 _1384;
                        if (_1277)
                        {
                            _1384 = cloudWays;
                        }
                        else
                        {
                            _1384 = cloudMoreWays;
                        }
                        vec2 _1390;
                        if (_1287)
                        {
                            _1390 = _1384.xy;
                        }
                        else
                        {
                            _1390 = _1384.zw;
                        }
                        vec4 _174 = textureLod(cloudMap, cloudMaps[_288].xy + (vec2(dot(_1276, _1390) * cloudMaps[_288].w, dot(_1276, vec2(-_1390.y, _1390.x))) * cloudMaps[_288].z), 0.0);
                        float _1410 = clamp((_174[uint(_288)] - 4.0) + ((dot(_1351, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1341) + (cloudWeather[4] * _1345)) + cloudWeather[5]) + (_1351.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_436 + 1].w), 0.0, 1.0);
                        float _1411 = mix(0.25, 1.0, _1410);
                        float _1425 = (clamp(((_1410 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_436].w, 0.0, 1.0) * clamp(_1265 * 9.0, 0.0, 1.0)) * clamp((_1411 - _1265) / (_1411 * 0.550000011920928955078125), 0.0, 1.0);
                        if (_1425 <= 0.0199999995529651641845703125)
                        {
                            _1536 = _1335 * _1308;
                            break;
                        }
                        vec3 _1430 = fract(_1307);
                        float _1432 = _1430.z * 64.0;
                        float _1434 = min(floor(_1432), 63.0);
                        vec4 _1448 = textureLod(cloudNoise, (((vec2(_1434 - 8.0 * trunc(_1434 / 8.0), floor(_1434 * 0.125)) * 66.0) + vec2(1.0)) + (_1430.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        float _1460 = mix(clamp(((mix(_1448.xy, _1448.zw, vec2(_1432 - _1434)).x - 1.0) + _1425) / max(_1425, 0.0500000007450580596923828125), 0.0, 1.0), _1335, _1308);
                        float _1535;
                        if (_1460 > 0.0)
                        {
                            vec3 _1469 = _1307 * 5.0;
                            vec3 _1470 = fract(_1469);
                            float _1472 = _1470.z * 64.0;
                            float _1474 = min(floor(_1472), 63.0);
                            vec4 _1488 = textureLod(cloudNoise, (((vec2(_1474 - 8.0 * trunc(_1474 / 8.0), floor(_1474 * 0.125)) * 66.0) + vec2(1.0)) + (_1470.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                            vec3 _1498 = fract((_1469 * 3.0) + vec3(0.37000000476837158203125));
                            float _1500 = _1498.z * 64.0;
                            float _1502 = min(floor(_1500), 63.0);
                            vec4 _1516 = textureLod(cloudNoise, (((vec2(_1502 - 8.0 * trunc(_1502 / 8.0), floor(_1502 * 0.125)) * 66.0) + vec2(1.0)) + (_1498.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                            float _1524 = (mix(_1488.xy, _1488.zw, vec2(_1472 - _1474)).y * 0.699999988079071044921875) + (mix(_1516.xy, _1516.zw, vec2(_1500 - _1502)).y * 0.300000011920928955078125);
                            float _1530 = (mix(1.0 - _1524, _1524, clamp(_1265 * 5.0, 0.0, 1.0)) * (_943.w * clamp(2.0 - (_1251 * 0.0333333350718021392822265625), 0.0, 1.0))) * 0.699999988079071044921875;
                            _1535 = clamp((_1460 - _1530) / (1.0 - _1530), 0.0, 1.0);
                        }
                        else
                        {
                            _1535 = _1460;
                        }
                        _1536 = _1535;
                        break;
                    } while(false);
                    bool _1537 = _1536 > 0.0;
                    _1242 = _1537 ? _1241 : _1252;
                    _1245 = _1537 ? _1252 : _1244;
                }
                vec3 _1538 = _194 * _1244;
                float _1540 = _1244 * (_931 + _1244);
                float _1821;
                do
                {
                    float _1549 = (cloudHeight + (_1540 / (sqrt(max(_934 + _1540, 0.0)) + _417))) - _944;
                    float _1550 = _1549 / _946;
                    bool _1555;
                    if (_1550 > 0.0)
                    {
                        _1555 = _1550 >= 1.0;
                    }
                    else
                    {
                        _1555 = true;
                    }
                    if (_1555)
                    {
                        _1821 = 0.0;
                        break;
                    }
                    vec2 _1561 = _1538.xz;
                    bool _1562 = _288 < 2;
                    vec4 _1570;
                    if (_1562)
                    {
                        _1570 = cloudWays;
                    }
                    else
                    {
                        _1570 = cloudMoreWays;
                    }
                    bool _1572 = (_288 - 2 * (_288 / 2)) == 0;
                    vec2 _1578;
                    if (_1572)
                    {
                        _1578 = _1570.xy;
                    }
                    else
                    {
                        _1578 = _1570.zw;
                    }
                    vec3 _1592 = cloudShapes[_288].xyz + (vec3(dot(_1561, _1578) * cloudMaps[_288].w, dot(_1561, vec2(-_1578.y, _1578.x)), _1549) * cloudShapes[_288].w);
                    float _1593 = smoothstep(70.0, 260.0, _1244);
                    float _1620;
                    if (_1593 > 0.0)
                    {
                        float _1598 = mix(0.4000000059604644775390625, 1.0, _928);
                        float _1607 = ((_928 * 0.949999988079071044921875) * clamp(_1550 * 9.0, 0.0, 1.0)) * clamp((_1598 - _1550) / (_1598 * 0.550000011920928955078125), 0.0, 1.0);
                        float _1608 = _1607 * 0.5;
                        _1620 = mix(min((-log(1.0 - (0.9900000095367431640625 * _1607))) / max((cloudSpans[_288].y * cloudSpans[_288].z) * 0.5, 0.001000000047497451305389404296875), _1608), _1608, pow(_1607, 8.0));
                    }
                    else
                    {
                        _1620 = 0.0;
                    }
                    if (_1593 >= 1.0)
                    {
                        _1821 = _1620;
                        break;
                    }
                    float _1626 = _1538.x;
                    float _1630 = _1538.z;
                    vec4 _1636 = sin(((cloudWeather[0] * _1626) + (cloudWeather[1] * _1630)) + cloudWeather[2]);
                    vec4 _1669;
                    if (_1562)
                    {
                        _1669 = cloudWays;
                    }
                    else
                    {
                        _1669 = cloudMoreWays;
                    }
                    vec2 _1675;
                    if (_1572)
                    {
                        _1675 = _1669.xy;
                    }
                    else
                    {
                        _1675 = _1669.zw;
                    }
                    vec4 _173 = textureLod(cloudMap, cloudMaps[_288].xy + (vec2(dot(_1561, _1675) * cloudMaps[_288].w, dot(_1561, vec2(-_1675.y, _1675.x))) * cloudMaps[_288].z), 0.0);
                    float _1695 = clamp((_173[uint(_288)] - 4.0) + ((dot(_1636, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1626) + (cloudWeather[4] * _1630)) + cloudWeather[5]) + (_1636.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_436 + 1].w), 0.0, 1.0);
                    float _1696 = mix(0.25, 1.0, _1695);
                    float _1710 = (clamp(((_1695 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_436].w, 0.0, 1.0) * clamp(_1550 * 9.0, 0.0, 1.0)) * clamp((_1696 - _1550) / (_1696 * 0.550000011920928955078125), 0.0, 1.0);
                    if (_1710 <= 0.0199999995529651641845703125)
                    {
                        _1821 = _1620 * _1593;
                        break;
                    }
                    vec3 _1715 = fract(_1592);
                    float _1717 = _1715.z * 64.0;
                    float _1719 = min(floor(_1717), 63.0);
                    vec4 _1733 = textureLod(cloudNoise, (((vec2(_1719 - 8.0 * trunc(_1719 / 8.0), floor(_1719 * 0.125)) * 66.0) + vec2(1.0)) + (_1715.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _1745 = mix(clamp(((mix(_1733.xy, _1733.zw, vec2(_1717 - _1719)).x - 1.0) + _1710) / max(_1710, 0.0500000007450580596923828125), 0.0, 1.0), _1620, _1593);
                    float _1820;
                    if (_1745 > 0.0)
                    {
                        vec3 _1754 = _1592 * 5.0;
                        vec3 _1755 = fract(_1754);
                        float _1757 = _1755.z * 64.0;
                        float _1759 = min(floor(_1757), 63.0);
                        vec4 _1773 = textureLod(cloudNoise, (((vec2(_1759 - 8.0 * trunc(_1759 / 8.0), floor(_1759 * 0.125)) * 66.0) + vec2(1.0)) + (_1755.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec3 _1783 = fract((_1754 * 3.0) + vec3(0.37000000476837158203125));
                        float _1785 = _1783.z * 64.0;
                        float _1787 = min(floor(_1785), 63.0);
                        vec4 _1801 = textureLod(cloudNoise, (((vec2(_1787 - 8.0 * trunc(_1787 / 8.0), floor(_1787 * 0.125)) * 66.0) + vec2(1.0)) + (_1783.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        float _1809 = (mix(_1773.xy, _1773.zw, vec2(_1757 - _1759)).y * 0.699999988079071044921875) + (mix(_1801.xy, _1801.zw, vec2(_1785 - _1787)).y * 0.300000011920928955078125);
                        float _1815 = (mix(1.0 - _1809, _1809, clamp(_1550 * 5.0, 0.0, 1.0)) * (_943.w * clamp(2.0 - (_1244 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                        _1820 = clamp((_1745 - _1815) / (1.0 - _1815), 0.0, 1.0);
                    }
                    else
                    {
                        _1820 = _1745;
                    }
                    _1821 = _1820;
                    break;
                } while(false);
                _1822 = _1821;
                _1823 = _1244;
            }
            else
            {
                _1822 = _1220;
                _1823 = _461;
            }
            float _1834;
            if (_457 > 0.0)
            {
                _1834 = _457;
            }
            else
            {
                _1834 = mix(1.0, 0.20000000298023223876953125, _1232);
            }
            vec3 _1835 = _194 * _1823;
            float _1837 = _1823 * (_931 + _1823);
            float _1843 = cloudHeight + (_1837 / (sqrt(max(_934 + _1837, 0.0)) + _417));
            float _1846 = (_480 * _1834) * mix(1.0, 1.0, _459);
            float _1852 = exp(((-(_1822 * smoothstep(0.0, cloudSuns[2].w + 9.9999997473787516355514526367188e-06, _1823))) * cloudSpans[_288].z) * _1846);
            float _1854 = _459 * (1.0 - _1852);
            float _1857 = _946 * 0.0350000001490116119384765625;
            float _1859_copy;
            float _1863;
            _1863 = 0.0;
            float _1860;
            float _1864;
            float _1859 = _1857;
            float _1862 = 0.0;
            int _1865 = 0;
            for (; _1865 < 5; _1859_copy = _1859, _1859 = _1860, _1862 = _1859_copy, _1863 = _1864, _1865++)
            {
                float _1871 = (_1862 + _1859) * 0.5;
                vec3 _1873 = _1835 + (sunDirection * _1871);
                float _2154;
                do
                {
                    float _1879 = (_1843 + (sunDirection.y * _1871)) - _944;
                    float _1880 = _1879 / _946;
                    bool _1885;
                    if (_1880 > 0.0)
                    {
                        _1885 = _1880 >= 1.0;
                    }
                    else
                    {
                        _1885 = true;
                    }
                    if (_1885)
                    {
                        _2154 = 0.0;
                        break;
                    }
                    vec2 _1891 = _1873.xz;
                    bool _1892 = _288 < 2;
                    vec4 _1900;
                    if (_1892)
                    {
                        _1900 = cloudWays;
                    }
                    else
                    {
                        _1900 = cloudMoreWays;
                    }
                    bool _1902 = (_288 - 2 * (_288 / 2)) == 0;
                    vec2 _1908;
                    if (_1902)
                    {
                        _1908 = _1900.xy;
                    }
                    else
                    {
                        _1908 = _1900.zw;
                    }
                    vec3 _1922 = cloudShapes[_288].xyz + (vec3(dot(_1891, _1908) * cloudMaps[_288].w, dot(_1891, vec2(-_1908.y, _1908.x)), _1879) * cloudShapes[_288].w);
                    float _1923 = smoothstep(70.0, 260.0, _1823);
                    float _1950;
                    if (_1923 > 0.0)
                    {
                        float _1928 = mix(0.4000000059604644775390625, 1.0, _928);
                        float _1937 = ((_928 * 0.949999988079071044921875) * clamp(_1880 * 9.0, 0.0, 1.0)) * clamp((_1928 - _1880) / (_1928 * 0.550000011920928955078125), 0.0, 1.0);
                        float _1938 = _1937 * 0.5;
                        _1950 = mix(min((-log(1.0 - (0.9900000095367431640625 * _1937))) / max((cloudSpans[_288].y * cloudSpans[_288].z) * 0.5, 0.001000000047497451305389404296875), _1938), _1938, pow(_1937, 8.0));
                    }
                    else
                    {
                        _1950 = 0.0;
                    }
                    if (_1923 >= 1.0)
                    {
                        _2154 = _1950;
                        break;
                    }
                    float _1956 = _1873.x;
                    float _1960 = _1873.z;
                    vec4 _1966 = sin(((cloudWeather[0] * _1956) + (cloudWeather[1] * _1960)) + cloudWeather[2]);
                    vec4 _1999;
                    if (_1892)
                    {
                        _1999 = cloudWays;
                    }
                    else
                    {
                        _1999 = cloudMoreWays;
                    }
                    vec2 _2005;
                    if (_1902)
                    {
                        _2005 = _1999.xy;
                    }
                    else
                    {
                        _2005 = _1999.zw;
                    }
                    vec4 _172 = textureLod(cloudMap, cloudMaps[_288].xy + (vec2(dot(_1891, _2005) * cloudMaps[_288].w, dot(_1891, vec2(-_2005.y, _2005.x))) * cloudMaps[_288].z), 0.0);
                    float _2025 = clamp((_172[uint(_288)] - 4.0) + ((dot(_1966, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _1956) + (cloudWeather[4] * _1960)) + cloudWeather[5]) + (_1966.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_436 + 1].w), 0.0, 1.0);
                    float _2026 = mix(0.25, 1.0, _2025);
                    float _2040 = (clamp(((_2025 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_436].w, 0.0, 1.0) * clamp(_1880 * 9.0, 0.0, 1.0)) * clamp((_2026 - _1880) / (_2026 * 0.550000011920928955078125), 0.0, 1.0);
                    if (_2040 <= 0.0199999995529651641845703125)
                    {
                        _2154 = _1950 * _1923;
                        break;
                    }
                    vec3 _2045 = fract(_1922);
                    float _2047 = _2045.z * 64.0;
                    float _2049 = min(floor(_2047), 63.0);
                    vec4 _2063 = textureLod(cloudNoise, (((vec2(_2049 - 8.0 * trunc(_2049 / 8.0), floor(_2049 * 0.125)) * 66.0) + vec2(1.0)) + (_2045.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _2075 = mix(clamp(((mix(_2063.xy, _2063.zw, vec2(_2047 - _2049)).x - 1.0) + _2040) / max(_2040, 0.0500000007450580596923828125), 0.0, 1.0), _1950, _1923);
                    bool _2079;
                    if (_1865 < 2)
                    {
                        _2079 = _2075 > 0.0;
                    }
                    else
                    {
                        _2079 = false;
                    }
                    float _2153;
                    if (_2079)
                    {
                        vec3 _2087 = _1922 * 5.0;
                        vec3 _2088 = fract(_2087);
                        float _2090 = _2088.z * 64.0;
                        float _2092 = min(floor(_2090), 63.0);
                        vec4 _2106 = textureLod(cloudNoise, (((vec2(_2092 - 8.0 * trunc(_2092 / 8.0), floor(_2092 * 0.125)) * 66.0) + vec2(1.0)) + (_2088.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        vec3 _2116 = fract((_2087 * 3.0) + vec3(0.37000000476837158203125));
                        float _2118 = _2116.z * 64.0;
                        float _2120 = min(floor(_2118), 63.0);
                        vec4 _2134 = textureLod(cloudNoise, (((vec2(_2120 - 8.0 * trunc(_2120 / 8.0), floor(_2120 * 0.125)) * 66.0) + vec2(1.0)) + (_2116.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                        float _2142 = (mix(_2106.xy, _2106.zw, vec2(_2090 - _2092)).y * 0.699999988079071044921875) + (mix(_2134.xy, _2134.zw, vec2(_2118 - _2120)).y * 0.300000011920928955078125);
                        float _2148 = (mix(1.0 - _2142, _2142, clamp(_1880 * 5.0, 0.0, 1.0)) * (_943.w * clamp(2.0 - (_1823 * 0.066666670143604278564453125), 0.0, 1.0))) * 0.699999988079071044921875;
                        _2153 = clamp((_2075 - _2148) / (1.0 - _2148), 0.0, 1.0);
                    }
                    else
                    {
                        _2153 = _2075;
                    }
                    _2154 = _2153;
                    break;
                } while(false);
                _1864 = _1863 + (_2154 * (_1859 - _1862));
                _1860 = _1859 * 2.099999904632568359375;
            }
            float _2168 = clamp((_1843 - cloudSpans[_288].x) / cloudSpans[_288].y, 0.0, 1.0);
            _451 = _450 + (vec2(_1823 + (_1846 * 0.5), 1.0) * _1854);
            _454 = _453 + ((((_448 * dot(_240, vec3(1.0, 0.75, 0.60000002384185791015625) * exp(vec3(1.0, 0.300000011920928955078125, 0.07999999821186065673828125) * (-(_1863 * _943.z))))) * 0.89999997615814208984375) + (mix(cloudBelow, cloudAbove, vec3(0.25 + (0.75 * _2168))) * mix(0.550000011920928955078125, 1.0, _2168))) * _1854);
            _456 = _455;
            _458 = min(_1834 * 1.60000002384185791015625, 1.0);
            _460 = _459 * _1852;
            _462 = _1823 + _1846;
        }
        float _2303;
        vec4 _2304;
        if (_450.y > 0.0)
        {
            float _2192 = _450.x / _450.y;
            float _2197 = _2192 * (((2.0 * _417) * _256) + _2192);
            float _2205 = _2192 * 1000.0;
            float _2210 = eye.y + (((cloudHeight + (_2197 / (sqrt(max((_417 * _417) + _2197, 0.0)) + _417))) - cloudHeight) * 1000.0);
            vec3 _2254;
            if (airHides.y > 0.0)
            {
                float _2232 = max((eye.y - airFloor) * airThinning, -4.0);
                float _2235 = max((_2210 - airFloor) * airThinning, -4.0);
                float _2236 = _2235 - _2232;
                float _2250;
                if (abs(_2236) > 0.001000000047497451305389404296875)
                {
                    _2250 = (exp(-_2232) - exp(-_2235)) / _2236;
                }
                else
                {
                    _2250 = exp(-_2232);
                }
                _2254 = exp((-airHides) * (_2205 * _2250));
            }
            else
            {
                _2254 = vec3(exp((-cloudHaze) * _2192));
            }
            vec3 _2290;
            if (fogThickness > 0.0)
            {
                float _2268 = max((eye.y - fogFloor) * fogThinning, -4.0);
                float _2271 = max((_2210 - fogFloor) * fogThinning, -4.0);
                float _2272 = _2271 - _2268;
                float _2286;
                if (abs(_2272) > 0.001000000047497451305389404296875)
                {
                    _2286 = (exp(-_2268) - exp(-_2271)) / _2272;
                }
                else
                {
                    _2286 = exp(-_2268);
                }
                _2290 = _2254 * exp(((-fogThickness) * _2205) * _2286);
            }
            else
            {
                _2290 = _2254;
            }
            vec3 _2295 = _249.xyz + ((_453 * _247) * _2290);
            vec4 _2296 = vec4(_2295.x, _2295.y, _2295.z, _249.w);
            _2296.w = _249.w + ((_247 * (1.0 - _459)) * dot(_2290, vec3(0.3333333432674407958984375)));
            _2303 = _247 * _459;
            _2304 = _2296;
        }
        else
        {
            _2303 = _247;
            _2304 = _249;
        }
        _248 = _2303;
        _250 = _2304;
    }
    finalColor = _249;
}
