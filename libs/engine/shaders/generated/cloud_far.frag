// Made from cloud_far.frag.hlsl by tools/build_shaders.py; edit that file instead. 721b71ae0719c62b
float _118;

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
    vec3 _146 = normalize((rayCorner + (rayAcross * pass_TEXCOORD0.x)) + (rayAlong * pass_TEXCOORD0.y));
    vec2 _155;
    vec2 _157;
    _155 = vec2(0.0);
    _157 = vec2(0.0);
    float _149;
    float _152;
    float _154;
    vec2 _156;
    vec2 _158;
    float _148;
    float _151;
    float _153 = 1.0;
    int _159 = 0;
    for (; _159 < 4; _148 = _149, _151 = _152, _153 = _154, _155 = _156, _157 = _158, _159++)
    {
        float _164 = _146.y;
        int _185 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _186 = _164 < 0.0;
        bool _190;
        if (_186)
        {
            _190 = _159 < _185;
        }
        else
        {
            _190 = false;
        }
        int _196;
        if (_190)
        {
            _196 = (_185 - 1) - _159;
        }
        else
        {
            _196 = _159;
        }
        bool _205;
        if (_196 < cloudCount)
        {
            _205 = cloudSpans[_196].z <= 0.0;
        }
        else
        {
            _205 = true;
        }
        bool _210;
        if (!_205)
        {
            _210 = _153 < 0.00999999977648258209228515625;
        }
        else
        {
            _210 = true;
        }
        bool _292;
        if (!_210)
        {
            float _218 = cloudSpans[_196].x + cloudSpans[_196].y;
            float _288;
            float _289;
            bool _290;
            do
            {
                float _224 = (cloudRadius + cloudHeight) * _164;
                float _227 = 2.0 * cloudRadius;
                float _229 = (cloudHeight - _218) * ((cloudHeight + _218) + _227);
                float _233 = (cloudHeight - cloudSpans[_196].x) * ((cloudHeight + cloudSpans[_196].x) + _227);
                float _234 = _224 * _224;
                float _238 = _234 - _229;
                float _239 = _234 - _233;
                if (_238 <= 0.0)
                {
                    _288 = 0.0;
                    _289 = 0.0;
                    _290 = false;
                    break;
                }
                if (cloudHeight < cloudSpans[_196].x)
                {
                    bool _249;
                    if (_186)
                    {
                        _249 = (_234 - (cloudHeight * (cloudHeight + _227))) > 0.0;
                    }
                    else
                    {
                        _249 = false;
                    }
                    if (_249)
                    {
                        _288 = 0.0;
                        _289 = 0.0;
                        _290 = false;
                        break;
                    }
                    _288 = (-_229) / (sqrt(_238) + _224);
                    _289 = (-_233) / (sqrt(_239) + _224);
                    _290 = true;
                    break;
                }
                bool _260 = cloudHeight > _218;
                bool _264;
                if (_260)
                {
                    _264 = _164 >= 0.0;
                }
                else
                {
                    _264 = false;
                }
                if (_264)
                {
                    _288 = 0.0;
                    _289 = 0.0;
                    _290 = false;
                    break;
                }
                float _273;
                if (_260)
                {
                    _273 = _229 / (sqrt(_238) - _224);
                }
                else
                {
                    _273 = 0.0;
                }
                bool _277;
                if (_186)
                {
                    _277 = _239 > 0.0;
                }
                else
                {
                    _277 = false;
                }
                float _286;
                if (_277)
                {
                    _286 = _233 / (sqrt(_239) - _224);
                }
                else
                {
                    _286 = sqrt(_238) - _224;
                }
                _288 = _286;
                _289 = _273;
                _290 = _286 > _273;
                break;
            } while(false);
            _149 = _288;
            _152 = _289;
            _292 = !_290;
        }
        else
        {
            _149 = _148;
            _152 = _151;
            _292 = true;
        }
        if (_292)
        {
            _154 = _153;
            _156 = _155;
            _158 = _157;
            continue;
        }
        float _298 = cloudSpans[_196].y * 0.071428574621677398681640625;
        float _310 = max(0.00999999977648258209228515625, min((1.0 + log(max(0.2799999713897705078125 * (_149 / cloudSpans[_196].y), 1.0))) * 0.00434027798473834991455078125, log(_149 / max(_152, 0.001000000047497451305389404296875)) * 0.00434027798473834991455078125));
        float _312 = (_149 - _152) * 0.16666667163372039794921875;
        float _320 = _152 + (min(min(max(_298, _152 * _310), max(_152 * 0.300000011920928955078125, 0.0059999995864927768707275390625)), _312) * 0.800000011920928955078125);
        vec2 _322;
        vec2 _325;
        float _329;
        _322 = _155;
        _325 = vec2(0.0);
        _329 = 1.0;
        vec2 _323;
        vec2 _326;
        float _328;
        float _330;
        float _332;
        float _327 = 0.0;
        float _331 = _320;
        int _333 = 0;
        for (; _333 < 180; _322 = _323, _325 = _326, _327 = _328, _329 = _330, _331 = _332, _333++)
        {
            bool _342;
            if (_331 < _149)
            {
                _342 = _329 < 0.00999999977648258209228515625;
            }
            else
            {
                _342 = true;
            }
            if (_342)
            {
                break;
            }
            float _350 = min(min(max(_298, _331 * _310), max(_331 * 0.300000011920928955078125, 0.0059999995864927768707275390625)), _312);
            vec2 _352 = _146.xz * _331;
            float _799;
            do
            {
                if (_331 <= 70.0)
                {
                    _799 = 0.0;
                    break;
                }
                float _361 = _331 * 0.00179999996908009052276611328125;
                float _365 = clamp(_331 / max(abs(cloudHeight - cloudSpans[_196].x), 0.00999999977648258209228515625), 1.0, 10.0);
                vec2 _369 = _352 / vec2(max(length(_352), 0.001000000047497451305389404296875));
                float _377 = smoothstep(2.0, 5.0, (_361 * sqrt(_365)) / (0.0078125 / cloudMaps[_196].z));
                float _380 = _352.x;
                float _384 = _352.y;
                vec4 _390 = sin(((cloudWeather[0] * _380) + (cloudWeather[1] * _384)) + cloudWeather[2]);
                int _408 = _196 * 8;
                float _412 = (dot(_390, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _380) + (cloudWeather[4] * _384)) + cloudWeather[5]) + (_390.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_408 + 1].w;
                float _579;
                if (_377 < 1.0)
                {
                    vec2 _417 = _369 * (_361 * _365);
                    vec2 _422 = vec2(-_369.y, _369.x) * _361;
                    vec2 _423 = _417 * 0.375;
                    vec2 _425 = _422 * 0.125;
                    vec2 _426 = (_352 + _423) + _425;
                    bool _431 = _196 < 2;
                    vec4 _439;
                    if (_431)
                    {
                        _439 = cloudWays;
                    }
                    else
                    {
                        _439 = cloudMoreWays;
                    }
                    bool _441 = (_196 - 2 * (_196 / 2)) == 0;
                    vec2 _447;
                    if (_441)
                    {
                        _447 = _439.xy;
                    }
                    else
                    {
                        _447 = _439.zw;
                    }
                    vec4 _132 = textureLod(cloudMap, cloudMaps[_196].xy + (vec2(dot(_426, _447) * cloudMaps[_196].w, dot(_426, vec2(-_447.y, _447.x))) * cloudMaps[_196].z), 0.0);
                    uint _462 = uint(_196);
                    vec2 _469 = (_352 - _423) - _425;
                    vec4 _479;
                    if (_431)
                    {
                        _479 = cloudWays;
                    }
                    else
                    {
                        _479 = cloudMoreWays;
                    }
                    vec2 _485;
                    if (_441)
                    {
                        _485 = _479.xy;
                    }
                    else
                    {
                        _485 = _479.zw;
                    }
                    vec4 _131 = textureLod(cloudMap, cloudMaps[_196].xy + (vec2(dot(_469, _485) * cloudMaps[_196].w, dot(_469, vec2(-_485.y, _485.x))) * cloudMaps[_196].z), 0.0);
                    vec2 _504 = _417 * 0.125;
                    vec2 _506 = _422 * 0.375;
                    vec2 _507 = (_352 + _504) - _506;
                    vec4 _517;
                    if (_431)
                    {
                        _517 = cloudWays;
                    }
                    else
                    {
                        _517 = cloudMoreWays;
                    }
                    vec2 _523;
                    if (_441)
                    {
                        _523 = _517.xy;
                    }
                    else
                    {
                        _523 = _517.zw;
                    }
                    vec4 _130 = textureLod(cloudMap, cloudMaps[_196].xy + (vec2(dot(_507, _523) * cloudMaps[_196].w, dot(_507, vec2(-_523.y, _523.x))) * cloudMaps[_196].z), 0.0);
                    vec2 _543 = (_352 - _504) + _506;
                    vec4 _553;
                    if (_431)
                    {
                        _553 = cloudWays;
                    }
                    else
                    {
                        _553 = cloudMoreWays;
                    }
                    vec2 _559;
                    if (_441)
                    {
                        _559 = _553.xy;
                    }
                    else
                    {
                        _559 = _553.zw;
                    }
                    vec4 _129 = textureLod(cloudMap, cloudMaps[_196].xy + (vec2(dot(_543, _559) * cloudMaps[_196].w, dot(_543, vec2(-_559.y, _559.x))) * cloudMaps[_196].z), 0.0);
                    _579 = (((clamp((_132[_462] - 4.0) + _412, 0.0, 1.0) + clamp((_131[_462] - 4.0) + _412, 0.0, 1.0)) + clamp((_130[_462] - 4.0) + _412, 0.0, 1.0)) + clamp((_129[_462] - 4.0) + _412, 0.0, 1.0)) * 0.25;
                }
                else
                {
                    _579 = 0.0;
                }
                float _724;
                if (_377 > 0.0)
                {
                    vec4 _598;
                    if (_196 < 2)
                    {
                        _598 = cloudWays;
                    }
                    else
                    {
                        _598 = cloudMoreWays;
                    }
                    vec2 _606;
                    if ((_196 - 2 * (_196 / 2)) == 0)
                    {
                        _606 = _598.xy;
                    }
                    else
                    {
                        _606 = _598.zw;
                    }
                    vec3 _622 = vec3(vec2(cloudSuns[_408 + 5].w, cloudSuns[_408 + 6].w) + (vec2(dot(_352, _606) * cloudMaps[_196].w, dot(_352, vec2(-_606.y, _606.x))) * (cloudMaps[_196].z * 0.125)), 0.0);
                    vec3 _625 = fract((_622 * 12.0) + vec3(0.4000000059604644775390625));
                    float _627 = _625.z * 64.0;
                    float _629 = min(floor(_627), 63.0);
                    vec4 _643 = textureLod(cloudNoise, (((vec2(_629 - 8.0 * trunc(_629 / 8.0), floor(_629 * 0.125)) * 66.0) + vec2(1.0)) + (_625.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _652 = fract((_622 * 3.0) + vec3(0.2700000107288360595703125));
                    float _654 = _652.z * 64.0;
                    float _656 = min(floor(_654), 63.0);
                    vec4 _670 = textureLod(cloudNoise, (((vec2(_656 - 8.0 * trunc(_656 / 8.0), floor(_656 * 0.125)) * 66.0) + vec2(1.0)) + (_652.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    vec3 _680 = fract(_622 + vec3(0.61000001430511474609375));
                    float _682 = _680.z * 64.0;
                    float _684 = min(floor(_682), 63.0);
                    vec4 _698 = textureLod(cloudNoise, (((vec2(_684 - 8.0 * trunc(_684 / 8.0), floor(_684 * 0.125)) * 66.0) + vec2(1.0)) + (_680.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    float _712 = max(cloudSuns[_408 + 4].w, 0.00999999977648258209228515625);
                    _724 = mix(_579, smoothstep(-_712, _712, ((cloudSuns[_408 + 3].w + _412) - 0.5) + ((((((mix(_643.xy, _643.zw, vec2(_627 - _629)).x + (mix(_670.xy, _670.zw, vec2(_654 - _656)).x * 0.800000011920928955078125)) + (mix(_698.xy, _698.zw, vec2(_682 - _684)).x * 0.60000002384185791015625)) * 0.4166666567325592041015625) - 0.5) * _712) * 3.0)), _377);
                }
                else
                {
                    _724 = _579;
                }
                vec4 _740;
                if (_196 < 2)
                {
                    _740 = cloudWays;
                }
                else
                {
                    _740 = cloudMoreWays;
                }
                vec2 _748;
                if ((_196 - 2 * (_196 / 2)) == 0)
                {
                    _748 = _740.xy;
                }
                else
                {
                    _748 = _740.zw;
                }
                vec3 _767 = fract((vec3(vec2(cloudSuns[_408 + 5].w, cloudSuns[_408 + 6].w) + (vec2(dot(_352, _748) * cloudMaps[_196].w, dot(_352, vec2(-_748.y, _748.x))) * (cloudMaps[_196].z * 0.125)), 0.0) * 39.0) + vec3(0.310000002384185791015625));
                float _769 = _767.z * 64.0;
                float _771 = min(floor(_769), 63.0);
                vec4 _785 = textureLod(cloudNoise, (((vec2(_771 - 8.0 * trunc(_771 / 8.0), floor(_771 * 0.125)) * 66.0) + vec2(1.0)) + (_767.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _799 = clamp(_724 + ((((mix(_785.xy, _785.zw, vec2(_769 - _771)).x - 0.5) * 2.400000095367431640625) * _724) * (1.0 - _724)), 0.0, 1.0);
                break;
            } while(false);
            vec3 _800 = _146 * _331;
            float _803 = cloudRadius + cloudHeight;
            float _807 = _331 * (((2.0 * _803) * _164) + _331);
            float _1025;
            do
            {
                float _819 = (cloudHeight + (_807 / (sqrt(max((_803 * _803) + _807, 0.0)) + _803))) - cloudSpans[_196].x;
                float _821 = _819 / cloudSpans[_196].y;
                bool _826;
                if (_821 > 0.0)
                {
                    _826 = _821 >= 1.0;
                }
                else
                {
                    _826 = true;
                }
                if (_826)
                {
                    _1025 = 0.0;
                    break;
                }
                vec2 _829 = _800.xz;
                bool _830 = _196 < 2;
                vec4 _838;
                if (_830)
                {
                    _838 = cloudWays;
                }
                else
                {
                    _838 = cloudMoreWays;
                }
                bool _840 = (_196 - 2 * (_196 / 2)) == 0;
                vec2 _846;
                if (_840)
                {
                    _846 = _838.xy;
                }
                else
                {
                    _846 = _838.zw;
                }
                vec3 _861 = vec3(dot(_829, _846) * cloudMaps[_196].w, dot(_829, vec2(-_846.y, _846.x)), _819) * cloudShapes[_196].w;
                float _869 = smoothstep(70.0, 260.0, _331);
                float _898;
                if (_869 > 0.0)
                {
                    float _874 = mix(0.4000000059604644775390625, 1.0, _799);
                    float _883 = ((_799 * 0.949999988079071044921875) * clamp(_821 * 9.0, 0.0, 1.0)) * clamp((_874 - _821) / (_874 * 0.550000011920928955078125), 0.0, 1.0);
                    float _884 = _883 * 0.5;
                    _898 = mix(min((-log(1.0 - (0.9900000095367431640625 * _883))) / max((cloudSpans[_196].y * cloudSpans[_196].z) * 0.5, 0.001000000047497451305389404296875), _884), _884, pow(_883, 8.0));
                }
                else
                {
                    _898 = 0.0;
                }
                if (_869 >= 1.0)
                {
                    _1025 = _898;
                    break;
                }
                float _904 = _800.x;
                float _908 = _800.z;
                vec4 _914 = sin(((cloudWeather[0] * _904) + (cloudWeather[1] * _908)) + cloudWeather[2]);
                int _932 = _196 * 8;
                vec4 _948;
                if (_830)
                {
                    _948 = cloudWays;
                }
                else
                {
                    _948 = cloudMoreWays;
                }
                vec2 _954;
                if (_840)
                {
                    _954 = _948.xy;
                }
                else
                {
                    _954 = _948.zw;
                }
                vec4 _128 = textureLod(cloudMap, cloudMaps[_196].xy + (vec2(dot(_829, _954) * cloudMaps[_196].w, dot(_829, vec2(-_954.y, _954.x))) * cloudMaps[_196].z), 0.0);
                float _974 = clamp((_128[uint(_196)] - 4.0) + ((dot(_914, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _904) + (cloudWeather[4] * _908)) + cloudWeather[5]) + (_914.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_932 + 1].w), 0.0, 1.0);
                float _975 = mix(0.25, 1.0, _974);
                float _989 = (clamp(((_974 * 1.5) - 0.3499999940395355224609375) + cloudSuns[_932].w, 0.0, 1.0) * clamp(_821 * 9.0, 0.0, 1.0)) * clamp((_975 - _821) / (_975 * 0.550000011920928955078125), 0.0, 1.0);
                if (_989 <= 0.0199999995529651641845703125)
                {
                    _1025 = _898 * _869;
                    break;
                }
                vec3 _994 = fract(cloudShapes[_196].xyz + vec3(dot(_861, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_861, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_861, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375))));
                float _996 = _994.z * 64.0;
                float _998 = min(floor(_996), 63.0);
                vec4 _1012 = textureLod(cloudNoise, (((vec2(_998 - 8.0 * trunc(_998 / 8.0), floor(_998 * 0.125)) * 66.0) + vec2(1.0)) + (_994.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _1025 = mix(clamp(((mix(_1012.xy, _1012.zw, vec2(_996 - _998)).x - 1.0) + _989) / max(_989, 0.0500000007450580596923828125), 0.0, 1.0), _898, _869);
                break;
            } while(false);
            if (_1025 <= 0.0)
            {
                _323 = _322;
                _326 = _325;
                _328 = 0.0;
                _330 = _329;
                _332 = _331 + (_350 * 1.60000002384185791015625);
                continue;
            }
            float _1037 = (_327 > 0.0) ? _327 : 1.0;
            float _1040 = (_350 * _1037) * mix(1.0, 1.0, _329);
            float _1048 = exp(((-(_1025 * smoothstep(0.0, cloudSuns[2].w + 9.9999997473787516355514526367188e-06, _331))) * cloudSpans[_196].z) * _1040);
            float _1050 = _329 * (1.0 - _1048);
            float _1063;
            if (_322.x > 0.0)
            {
                _1063 = _322.x;
            }
            else
            {
                _1063 = max(_331, 9.9999997473787516355514526367188e-05);
            }
            float _1064 = _331 + _1040;
            float _1071;
            if ((_1050 * _153) > 0.00999999977648258209228515625)
            {
                _1071 = _1064;
            }
            else
            {
                _1071 = _322.y;
            }
            _323 = vec2(_1063, _1071);
            _326 = _325 + (vec2(_331 + (_1040 * 0.5), 1.0) * _1050);
            _328 = min(_1037 * 1.60000002384185791015625, 1.0);
            _330 = _329 * _1048;
            _332 = _1064;
        }
        float _1084;
        vec2 _1085;
        if (_325.y > 0.0)
        {
            _1084 = _153 * _329;
            _1085 = _157 + ((vec2(_325.x / _325.y, 1.0) * _325.y) * _153);
        }
        else
        {
            _1084 = _153;
            _1085 = _157;
        }
        _154 = _1084;
        _156 = _322;
        _158 = _1085;
    }
    float _1093;
    if (_157.y > 0.001000000047497451305389404296875)
    {
        _1093 = _157.x / _157.y;
    }
    else
    {
        _1093 = 0.0;
    }
    finalColor = vec4(_1093, min(_155.x, _1093), max(_155.y, _1093), 1.0);
}
