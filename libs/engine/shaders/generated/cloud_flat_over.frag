// Made from cloud_flat_over.frag.hlsl by tools/build_shaders.py; edit that file instead. b338b1f17b05c07b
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
uniform int isUnbounded;
uniform vec3 eye;
uniform float exposure;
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
uniform vec4 shownShare;

uniform sampler2D texture0;
uniform sampler2D texture1;

in vec3 pass_TEXCOORD0;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _196 = normalize(pass_TEXCOORD0);
    float _201 = dot(_196, sunDirection);
    float _202 = min(_201, 0.99940001964569091796875);
    vec3 _234 = vec3((0.00043010161607526242733001708984375 / pow(max(1.9892292022705078125 - (1.98919999599456787109375 * _202), 9.9999997473787516355514526367188e-05), 1.5)) + ((0.02566655538976192474365234375 / pow(max(1.3525984287261962890625 - (1.18760001659393310546875 * _202), 9.9999997473787516355514526367188e-05), 1.5)) * (0.0608999989926815032958984375 + ((1.6521999835968017578125 * _202) * _202))), (0.102192811667919158935546875 / pow(max(1.31337606906890869140625 - (1.1196000576019287109375 * _202), 9.9999997473787516355514526367188e-05), 1.5)) + (0.01720956526696681976318359375 / pow(max(1.05973136425018310546875 - ((-0.488799989223480224609375) * _202), 9.9999997473787516355514526367188e-05), 1.5)), 0.0291106365621089935302734375 / pow(max(1.01157772541046142578125 - (0.215200006961822509765625 * _202), 9.9999997473787516355514526367188e-05), 1.5));
    float _239;
    vec4 _241;
    _239 = 0.0;
    _241 = vec4(0.0);
    float _237;
    float _240;
    vec4 _242;
    float _236 = 1.0;
    int _243 = 0;
    for (; _243 < 4; _236 = _237, _239 = _240, _241 = _242, _243++)
    {
        float _248 = _196.y;
        int _269 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _270 = _248 < 0.0;
        bool _274;
        if (_270)
        {
            _274 = _243 < _269;
        }
        else
        {
            _274 = false;
        }
        int _280;
        if (_274)
        {
            _280 = (_269 - 1) - _243;
        }
        else
        {
            _280 = _243;
        }
        bool _289;
        if (_280 < cloudCount)
        {
            _289 = cloudSpans[_280].z <= 0.0;
        }
        else
        {
            _289 = true;
        }
        if (_289)
        {
            _237 = _236;
            _240 = _239;
            _242 = _241;
            continue;
        }
        float _304;
        float _311;
        float _298 = cloudSpans[_280].x + (cloudSpans[_280].y * 0.4000000059604644775390625);
        float _299 = _298 + 0.001000000047497451305389404296875;
        float _365;
        bool _366;
        do
        {
            _304 = cloudRadius + cloudHeight;
            float _305 = _304 * _248;
            float _308 = 2.0 * cloudRadius;
            float _310 = (cloudHeight - _299) * ((cloudHeight + _299) + _308);
            _311 = cloudHeight - _298;
            float _314 = _311 * ((cloudHeight + _298) + _308);
            float _315 = _305 * _305;
            float _319 = _315 - _310;
            float _320 = _315 - _314;
            if (_319 <= 0.0)
            {
                _365 = 0.0;
                _366 = false;
                break;
            }
            if (cloudHeight < _298)
            {
                bool _330;
                if (_270)
                {
                    _330 = (_315 - (cloudHeight * (cloudHeight + _308))) > 0.0;
                }
                else
                {
                    _330 = false;
                }
                if (_330)
                {
                    _365 = 0.0;
                    _366 = false;
                    break;
                }
                _365 = (-_314) / (sqrt(_320) + _305);
                _366 = true;
                break;
            }
            bool _337 = cloudHeight > _299;
            bool _341;
            if (_337)
            {
                _341 = _248 >= 0.0;
            }
            else
            {
                _341 = false;
            }
            if (_341)
            {
                _365 = 0.0;
                _366 = false;
                break;
            }
            float _350;
            if (_337)
            {
                _350 = _310 / (sqrt(_319) - _305);
            }
            else
            {
                _350 = 0.0;
            }
            bool _354;
            if (_270)
            {
                _354 = _320 > 0.0;
            }
            else
            {
                _354 = false;
            }
            float _363;
            if (_354)
            {
                _363 = _314 / (sqrt(_320) - _305);
            }
            else
            {
                _363 = sqrt(_319) - _305;
            }
            _365 = _350;
            _366 = _363 > _350;
            break;
        } while(false);
        if (!_366)
        {
            _237 = _236;
            _240 = _239;
            _242 = _241;
            continue;
        }
        vec2 _371 = _196.xz * _365;
        float _815;
        do
        {
            if (_365 <= 70.0)
            {
                _815 = 0.0;
                break;
            }
            float _377 = _365 * 0.00179999996908009052276611328125;
            float _381 = clamp(_365 / max(abs(_311), 0.00999999977648258209228515625), 1.0, 10.0);
            vec2 _385 = _371 / vec2(max(length(_371), 0.001000000047497451305389404296875));
            float _393 = smoothstep(2.0, 5.0, (_377 * sqrt(_381)) / (0.0078125 / cloudMaps[_280].z));
            float _396 = _371.x;
            float _400 = _371.y;
            vec4 _406 = sin(((cloudWeather[0] * _396) + (cloudWeather[1] * _400)) + cloudWeather[2]);
            int _424 = _280 * 8;
            float _428 = (dot(_406, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _396) + (cloudWeather[4] * _400)) + cloudWeather[5]) + (_406.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_424 + 1].w;
            float _595;
            if (_393 < 1.0)
            {
                vec2 _433 = _385 * (_377 * _381);
                vec2 _438 = vec2(-_385.y, _385.x) * _377;
                vec2 _439 = _433 * 0.375;
                vec2 _441 = _438 * 0.125;
                vec2 _442 = (_371 + _439) + _441;
                bool _447 = _280 < 2;
                vec4 _455;
                if (_447)
                {
                    _455 = cloudWays;
                }
                else
                {
                    _455 = cloudMoreWays;
                }
                bool _457 = (_280 - 2 * (_280 / 2)) == 0;
                vec2 _463;
                if (_457)
                {
                    _463 = _455.xy;
                }
                else
                {
                    _463 = _455.zw;
                }
                vec4 _193 = textureLod(texture0, cloudMaps[_280].xy + (vec2(dot(_442, _463) * cloudMaps[_280].w, dot(_442, vec2(-_463.y, _463.x))) * cloudMaps[_280].z), 0.0);
                uint _478 = uint(_280);
                vec2 _485 = (_371 - _439) - _441;
                vec4 _495;
                if (_447)
                {
                    _495 = cloudWays;
                }
                else
                {
                    _495 = cloudMoreWays;
                }
                vec2 _501;
                if (_457)
                {
                    _501 = _495.xy;
                }
                else
                {
                    _501 = _495.zw;
                }
                vec4 _192 = textureLod(texture0, cloudMaps[_280].xy + (vec2(dot(_485, _501) * cloudMaps[_280].w, dot(_485, vec2(-_501.y, _501.x))) * cloudMaps[_280].z), 0.0);
                vec2 _520 = _433 * 0.125;
                vec2 _522 = _438 * 0.375;
                vec2 _523 = (_371 + _520) - _522;
                vec4 _533;
                if (_447)
                {
                    _533 = cloudWays;
                }
                else
                {
                    _533 = cloudMoreWays;
                }
                vec2 _539;
                if (_457)
                {
                    _539 = _533.xy;
                }
                else
                {
                    _539 = _533.zw;
                }
                vec4 _191 = textureLod(texture0, cloudMaps[_280].xy + (vec2(dot(_523, _539) * cloudMaps[_280].w, dot(_523, vec2(-_539.y, _539.x))) * cloudMaps[_280].z), 0.0);
                vec2 _559 = (_371 - _520) + _522;
                vec4 _569;
                if (_447)
                {
                    _569 = cloudWays;
                }
                else
                {
                    _569 = cloudMoreWays;
                }
                vec2 _575;
                if (_457)
                {
                    _575 = _569.xy;
                }
                else
                {
                    _575 = _569.zw;
                }
                vec4 _190 = textureLod(texture0, cloudMaps[_280].xy + (vec2(dot(_559, _575) * cloudMaps[_280].w, dot(_559, vec2(-_575.y, _575.x))) * cloudMaps[_280].z), 0.0);
                _595 = (((clamp((_193[_478] - 4.0) + _428, 0.0, 1.0) + clamp((_192[_478] - 4.0) + _428, 0.0, 1.0)) + clamp((_191[_478] - 4.0) + _428, 0.0, 1.0)) + clamp((_190[_478] - 4.0) + _428, 0.0, 1.0)) * 0.25;
            }
            else
            {
                _595 = 0.0;
            }
            float _740;
            if (_393 > 0.0)
            {
                vec4 _614;
                if (_280 < 2)
                {
                    _614 = cloudWays;
                }
                else
                {
                    _614 = cloudMoreWays;
                }
                vec2 _622;
                if ((_280 - 2 * (_280 / 2)) == 0)
                {
                    _622 = _614.xy;
                }
                else
                {
                    _622 = _614.zw;
                }
                vec3 _638 = vec3(vec2(cloudSuns[_424 + 5].w, cloudSuns[_424 + 6].w) + (vec2(dot(_371, _622) * cloudMaps[_280].w, dot(_371, vec2(-_622.y, _622.x))) * (cloudMaps[_280].z * 0.125)), 0.0);
                vec3 _641 = fract((_638 * 12.0) + vec3(0.4000000059604644775390625));
                float _643 = _641.z * 64.0;
                float _645 = min(floor(_643), 63.0);
                vec4 _659 = textureLod(texture1, (((vec2(_645 - 8.0 * trunc(_645 / 8.0), floor(_645 * 0.125)) * 66.0) + vec2(1.0)) + (_641.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec3 _668 = fract((_638 * 3.0) + vec3(0.2700000107288360595703125));
                float _670 = _668.z * 64.0;
                float _672 = min(floor(_670), 63.0);
                vec4 _686 = textureLod(texture1, (((vec2(_672 - 8.0 * trunc(_672 / 8.0), floor(_672 * 0.125)) * 66.0) + vec2(1.0)) + (_668.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec3 _696 = fract(_638 + vec3(0.61000001430511474609375));
                float _698 = _696.z * 64.0;
                float _700 = min(floor(_698), 63.0);
                vec4 _714 = textureLod(texture1, (((vec2(_700 - 8.0 * trunc(_700 / 8.0), floor(_700 * 0.125)) * 66.0) + vec2(1.0)) + (_696.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _728 = max(cloudSuns[_424 + 4].w, 0.00999999977648258209228515625);
                _740 = mix(_595, smoothstep(-_728, _728, ((cloudSuns[_424 + 3].w + _428) - 0.5) + ((((((mix(_659.xy, _659.zw, vec2(_643 - _645)).x + (mix(_686.xy, _686.zw, vec2(_670 - _672)).x * 0.800000011920928955078125)) + (mix(_714.xy, _714.zw, vec2(_698 - _700)).x * 0.60000002384185791015625)) * 0.4166666567325592041015625) - 0.5) * _728) * 3.0)), _393);
            }
            else
            {
                _740 = _595;
            }
            vec4 _756;
            if (_280 < 2)
            {
                _756 = cloudWays;
            }
            else
            {
                _756 = cloudMoreWays;
            }
            vec2 _764;
            if ((_280 - 2 * (_280 / 2)) == 0)
            {
                _764 = _756.xy;
            }
            else
            {
                _764 = _756.zw;
            }
            vec3 _783 = fract((vec3(vec2(cloudSuns[_424 + 5].w, cloudSuns[_424 + 6].w) + (vec2(dot(_371, _764) * cloudMaps[_280].w, dot(_371, vec2(-_764.y, _764.x))) * (cloudMaps[_280].z * 0.125)), 0.0) * 39.0) + vec3(0.310000002384185791015625));
            float _785 = _783.z * 64.0;
            float _787 = min(floor(_785), 63.0);
            vec4 _801 = textureLod(texture1, (((vec2(_787 - 8.0 * trunc(_787 / 8.0), floor(_787 * 0.125)) * 66.0) + vec2(1.0)) + (_783.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            _815 = clamp(_740 + ((((mix(_801.xy, _801.zw, vec2(_785 - _787)).x - 0.5) * 2.400000095367431640625) * _740) * (1.0 - _740)), 0.0, 1.0);
            break;
        } while(false);
        vec4 _818;
        vec4 _820;
        vec4 _824;
        vec4 _829;
        vec4 _833;
        vec4 _836;
        vec4 _840;
        int _849;
        float _852;
        vec2 _858;
        bool _859;
        bool _869;
        float _878;
        float _887;
        uint _892;
        float _901;
        float _904;
        bool _905;
        float _1032;
        do
        {
            _818 = cloudSpans[_280];
            _820 = cloudWeather[0];
            float _821 = _371.x;
            _824 = cloudWeather[1];
            float _825 = _371.y;
            _829 = cloudWeather[2];
            vec4 _831 = sin(((_820 * _821) + (_824 * _825)) + _829);
            _833 = cloudWeather[3];
            _836 = cloudWeather[4];
            _840 = cloudWeather[5];
            _849 = _280 * 8;
            _852 = cloudSuns[_849 + 1].w;
            _858 = cloudMaps[_280].xy;
            _859 = _280 < 2;
            vec4 _867;
            if (_859)
            {
                _867 = cloudWays;
            }
            else
            {
                _867 = cloudMoreWays;
            }
            _869 = (_280 - 2 * (_280 / 2)) == 0;
            vec2 _875;
            if (_869)
            {
                _875 = _867.xy;
            }
            else
            {
                _875 = _867.zw;
            }
            _878 = cloudMaps[_280].w;
            _887 = cloudMaps[_280].z;
            vec4 _189 = textureLod(texture0, _858 + (vec2(dot(_371, _875) * _878, dot(_371, vec2(-_875.y, _875.x))) * _887), 0.0);
            _892 = uint(_280);
            _901 = cloudSuns[_849].w;
            float _903 = clamp(((clamp((_189[_892] - 4.0) + ((dot(_831, vec4(0.300000011920928955078125)) + dot(sin((((_833 * _821) + (_836 * _825)) + _840) + (_831.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * _852), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + _901, 0.0, 1.0);
            _904 = smoothstep(70.0, 260.0, _365);
            _905 = _904 > 0.0;
            float _919;
            if (_905)
            {
                _919 = sqrt((-log(1.0 - (0.89999997615814208984375 * _815))) / min((cloudSpans[_280].z * cloudSpans[_280].y) * 0.60000002384185791015625, 20.0));
            }
            else
            {
                _919 = 0.0;
            }
            if (_903 <= 0.0)
            {
                _1032 = _919 * _904;
                break;
            }
            vec4 _931;
            if (_859)
            {
                _931 = cloudWays;
            }
            else
            {
                _931 = cloudMoreWays;
            }
            vec2 _937;
            if (_869)
            {
                _937 = _931.xy;
            }
            else
            {
                _937 = _931.zw;
            }
            vec3 _951 = vec3(dot(_371, _937) * _878, dot(_371, vec2(-_937.y, _937.x)), _818.y * 0.3499999940395355224609375) * cloudShapes[_280].w;
            vec3 _958 = cloudShapes[_280].xyz + vec3(dot(_951, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_951, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_951, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
            vec3 _959 = fract(_958);
            float _961 = _959.z * 64.0;
            float _963 = min(floor(_961), 63.0);
            vec4 _977 = textureLod(texture1, (((vec2(_963 - 8.0 * trunc(_963 / 8.0), floor(_963 * 0.125)) * 66.0) + vec2(1.0)) + (_959.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            float _988 = _818.w * clamp(2.0 - (_365 * 0.066666670143604278564453125), 0.0, 1.0);
            float _1020;
            if (_988 > 0.0)
            {
                vec3 _994 = fract(_958 * 5.0);
                float _996 = _994.z * 64.0;
                float _998 = min(floor(_996), 63.0);
                vec4 _1012 = textureLod(texture1, (((vec2(_998 - 8.0 * trunc(_998 / 8.0), floor(_998 * 0.125)) * 66.0) + vec2(1.0)) + (_994.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _1020 = 0.60000002384185791015625 - mix(_1012.xy, _1012.zw, vec2(_996 - _998)).y;
            }
            else
            {
                _1020 = 0.0;
            }
            _1032 = mix(clamp((((mix(_977.xy, _977.zw, vec2(_961 - _963)).x - 1.0) + _903) * 1.5) - (((_1020 * _988) * 0.3499999940395355224609375) * (1.0 - (_903 * 0.60000002384185791015625))), 0.0, 1.0), _919, _904);
            break;
        } while(false);
        if (_1032 <= 0.0)
        {
            _237 = _236;
            _240 = _239;
            _242 = _241;
            continue;
        }
        float _1038 = cloudSpans[_280].z * cloudSpans[_280].y;
        float _1040 = min(_1038 * 0.60000002384185791015625, 20.0);
        float _1235;
        if (_1038 > 5.0)
        {
            vec2 _1054 = _371 + ((sunDirection.xz / vec2(max(length(sunDirection.xz), 0.001000000047497451305389404296875))) * (cloudSpans[_280].y * 0.25));
            float _1234;
            do
            {
                float _1057 = _1054.x;
                float _1059 = _1054.y;
                vec4 _1063 = sin(((_820 * _1057) + (_824 * _1059)) + _829);
                vec4 _1085;
                if (_859)
                {
                    _1085 = cloudWays;
                }
                else
                {
                    _1085 = cloudMoreWays;
                }
                vec2 _1091;
                if (_869)
                {
                    _1091 = _1085.xy;
                }
                else
                {
                    _1091 = _1085.zw;
                }
                vec4 _188 = textureLod(texture0, _858 + (vec2(dot(_1054, _1091) * _878, dot(_1054, vec2(-_1091.y, _1091.x))) * _887), 0.0);
                float _1112 = clamp(((clamp((_188[_892] - 4.0) + ((dot(_1063, vec4(0.300000011920928955078125)) + dot(sin((((_833 * _1057) + (_836 * _1059)) + _840) + (_1063.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * _852), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + _901, 0.0, 1.0);
                float _1121;
                if (_905)
                {
                    _1121 = sqrt((-log(1.0 - (0.89999997615814208984375 * _815))) / _1040);
                }
                else
                {
                    _1121 = 0.0;
                }
                if (_1112 <= 0.0)
                {
                    _1234 = _1121 * _904;
                    break;
                }
                vec4 _1133;
                if (_859)
                {
                    _1133 = cloudWays;
                }
                else
                {
                    _1133 = cloudMoreWays;
                }
                vec2 _1139;
                if (_869)
                {
                    _1139 = _1133.xy;
                }
                else
                {
                    _1139 = _1133.zw;
                }
                vec3 _1153 = vec3(dot(_1054, _1139) * _878, dot(_1054, vec2(-_1139.y, _1139.x)), _818.y * 0.3499999940395355224609375) * cloudShapes[_280].w;
                vec3 _1160 = cloudShapes[_280].xyz + vec3(dot(_1153, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_1153, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_1153, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
                vec3 _1161 = fract(_1160);
                float _1163 = _1161.z * 64.0;
                float _1165 = min(floor(_1163), 63.0);
                vec4 _1179 = textureLod(texture1, (((vec2(_1165 - 8.0 * trunc(_1165 / 8.0), floor(_1165 * 0.125)) * 66.0) + vec2(1.0)) + (_1161.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _1190 = _818.w * clamp(2.0 - (_365 * 0.066666670143604278564453125), 0.0, 1.0);
                float _1222;
                if (_1190 > 0.0)
                {
                    vec3 _1196 = fract(_1160 * 5.0);
                    float _1198 = _1196.z * 64.0;
                    float _1200 = min(floor(_1198), 63.0);
                    vec4 _1214 = textureLod(texture1, (((vec2(_1200 - 8.0 * trunc(_1200 / 8.0), floor(_1200 * 0.125)) * 66.0) + vec2(1.0)) + (_1196.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    _1222 = 0.60000002384185791015625 - mix(_1214.xy, _1214.zw, vec2(_1198 - _1200)).y;
                }
                else
                {
                    _1222 = 0.0;
                }
                _1234 = mix(clamp((((mix(_1179.xy, _1179.zw, vec2(_1163 - _1165)).x - 1.0) + _1112) * 1.5) - (((_1222 * _1190) * 0.3499999940395355224609375) * (1.0 - (_1112 * 0.60000002384185791015625))), 0.0, 1.0), _1121, _904);
                break;
            } while(false);
            _1235 = _1234;
        }
        else
        {
            _1235 = _1032;
        }
        float _1246;
        if (_280 < int(shownShare.z))
        {
            _1246 = smoothstep(shownShare.y * 0.699999988079071044921875, shownShare.y * 0.949999988079071044921875, _365);
        }
        else
        {
            _1246 = 1.0;
        }
        float _1253 = (1.0 - exp((-((_1040 * _1032) * _1032)) / max(abs(_248), 0.300000011920928955078125))) * _1246;
        bool _1265 = _248 >= 0.0;
        float _1275;
        if (_1265)
        {
            _1275 = 0.5 - (0.3499999940395355224609375 * _1032);
        }
        else
        {
            _1275 = 0.60000002384185791015625 + (0.4000000059604644775390625 * _1032);
        }
        float _1284 = clamp(((_304 * sunDirection.y) + (_365 * _201)) / _304, -1.0, 1.0);
        float _1293 = (((float(int(sign(_1284))) * pow(abs(_1284), 0.3333333432674407958984375)) * 0.5) + 0.5) * 7.0;
        int _1295 = min(int(_1293), 6);
        int _1296 = _849 + _1295;
        float _1327 = _365 * 1000.0;
        float _1332 = eye.y + ((_298 - cloudHeight) * 1000.0);
        vec3 _1376;
        if (airHides.y > 0.0)
        {
            float _1348 = max((eye.y - airFloor) * airThinning, -4.0);
            float _1351 = max((_1332 - airFloor) * airThinning, -4.0);
            float _1352 = _1351 - _1348;
            float _1366;
            if (abs(_1352) > 0.001000000047497451305389404296875)
            {
                _1366 = (exp(-_1348) - exp(-_1351)) / _1352;
            }
            else
            {
                _1366 = exp(-_1348);
            }
            _1376 = exp((-airHides) * (_1327 * _1366));
        }
        else
        {
            _1376 = vec3(exp((-cloudHaze) * _365));
        }
        vec3 _1412;
        if (fogThickness > 0.0)
        {
            float _1390 = max((eye.y - fogFloor) * fogThinning, -4.0);
            float _1393 = max((_1332 - fogFloor) * fogThinning, -4.0);
            float _1394 = _1393 - _1390;
            float _1408;
            if (abs(_1394) > 0.001000000047497451305389404296875)
            {
                _1408 = (exp(-_1390) - exp(-_1393)) / _1394;
            }
            else
            {
                _1408 = exp(-_1390);
            }
            _1412 = _1376 * exp(((-fogThickness) * _1327) * _1408);
        }
        else
        {
            _1412 = _1376;
        }
        vec3 _1417 = _241.xyz + (((((mix(cloudSuns[_1296].xyz, cloudSuns[_1296 + 1].xyz, vec3(_1293 - float(_1295))) * dot(_234, exp(vec3(1.0, 0.19689999520778656005859375, 0.01400000043213367462158203125) * (-(((min(_1038 * (0.1599999964237213134765625 + (0.300000011920928955078125 * _901)), 22.0) * _1032) * mix(1.39999997615814208984375, 0.5, clamp(0.5 + ((_1032 - _1235) * 1.2000000476837158203125), 0.0, 1.0))) * (_1265 ? 1.0 : 0.25)))))) + mix(cloudBelow, cloudAbove, vec3(clamp((0.2800000011920928955078125 + (0.550000011920928955078125 * clamp(_1275, 0.0, 1.0))) + (0.300000011920928955078125 * _248), 0.0, 1.0)))) * _1253) * _236) * _1412);
        vec4 _1418 = vec4(_1417.x, _1417.y, _1417.z, _241.w);
        _1418.w = _241.w + ((_236 * _1253) * dot(_1412, vec3(0.3333333432674407958984375)));
        _237 = _236 * (1.0 - _1253);
        _240 = (_239 > 0.0) ? _239 : _365;
        _242 = _1418;
    }
    if (_241.w < 0.00200000009499490261077880859375)
    {
        discard;
    }
    vec3 _1432 = _241.xyz / vec3(_241.w);
    vec3 _1476;
    if (isUnbounded != 0)
    {
        _1476 = _1432;
    }
    else
    {
        vec3 _1475;
        do
        {
            float _1451 = max(_1432.x, max(_1432.y, _1432.z));
            if (_1451 < 0.7599999904632568359375)
            {
                _1475 = _1432;
                break;
            }
            float _1457 = 1.0 - (0.0576000027358531951904296875 / (_1451 + (-0.519999980926513671875)));
            _1475 = mix(mix(vec3(_1457), (_1432 * _1457) / vec3(_1451), vec3(1.0 / ((0.1500000059604644775390625 * (_1451 - _1457)) + 1.0))), mix(_1432, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1432, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1432)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1476 = _1475;
    }
    float _1510;
    if (_239 > 0.0)
    {
        _1510 = clamp(cloudToDepth.y - (cloudToDepth.x / ((_239 * 1000.0) * max(dot(_196, cloudForward), 0.001000000047497451305389404296875))), 0.0, 1.0);
    }
    else
    {
        _1510 = 1.0;
    }
    finalColor = vec4((max((pow(max(_1476, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _241.w, _241.w) * shownShare.x;
    gl_FragDepth = _1510;
}
