// Made from cloud_flat_over.frag.hlsl by tools/build_shaders.py; edit that file instead. 8dbf53d69659c6dc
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
    vec3 _195 = normalize(pass_TEXCOORD0);
    float _200 = dot(_195, sunDirection);
    float _201 = min(_200, 0.99940001964569091796875);
    vec3 _233 = vec3((0.00043010161607526242733001708984375 / pow(max(1.9892292022705078125 - (1.98919999599456787109375 * _201), 9.9999997473787516355514526367188e-05), 1.5)) + ((0.02566655538976192474365234375 / pow(max(1.3525984287261962890625 - (1.18760001659393310546875 * _201), 9.9999997473787516355514526367188e-05), 1.5)) * (0.0608999989926815032958984375 + ((1.6521999835968017578125 * _201) * _201))), (0.102192811667919158935546875 / pow(max(1.31337606906890869140625 - (1.1196000576019287109375 * _201), 9.9999997473787516355514526367188e-05), 1.5)) + (0.01720956526696681976318359375 / pow(max(1.05973136425018310546875 - ((-0.488799989223480224609375) * _201), 9.9999997473787516355514526367188e-05), 1.5)), 0.0291106365621089935302734375 / pow(max(1.01157772541046142578125 - (0.215200006961822509765625 * _201), 9.9999997473787516355514526367188e-05), 1.5));
    float _238;
    vec4 _240;
    _238 = 0.0;
    _240 = vec4(0.0);
    float _236;
    float _239;
    vec4 _241;
    float _235 = 1.0;
    int _242 = 0;
    for (; _242 < 4; _235 = _236, _238 = _239, _240 = _241, _242++)
    {
        float _247 = _195.y;
        int _268 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _269 = _247 < 0.0;
        bool _273;
        if (_269)
        {
            _273 = _242 < _268;
        }
        else
        {
            _273 = false;
        }
        int _279;
        if (_273)
        {
            _279 = (_268 - 1) - _242;
        }
        else
        {
            _279 = _242;
        }
        bool _288;
        if (_279 < cloudCount)
        {
            _288 = cloudSpans[_279].z <= 0.0;
        }
        else
        {
            _288 = true;
        }
        if (_288)
        {
            _236 = _235;
            _239 = _238;
            _241 = _240;
            continue;
        }
        float _303;
        float _310;
        float _297 = cloudSpans[_279].x + (cloudSpans[_279].y * 0.4000000059604644775390625);
        float _298 = _297 + 0.001000000047497451305389404296875;
        float _364;
        bool _365;
        do
        {
            _303 = cloudRadius + cloudHeight;
            float _304 = _303 * _247;
            float _307 = 2.0 * cloudRadius;
            float _309 = (cloudHeight - _298) * ((cloudHeight + _298) + _307);
            _310 = cloudHeight - _297;
            float _313 = _310 * ((cloudHeight + _297) + _307);
            float _314 = _304 * _304;
            float _318 = _314 - _309;
            float _319 = _314 - _313;
            if (_318 <= 0.0)
            {
                _364 = 0.0;
                _365 = false;
                break;
            }
            if (cloudHeight < _297)
            {
                bool _329;
                if (_269)
                {
                    _329 = (_314 - (cloudHeight * (cloudHeight + _307))) > 0.0;
                }
                else
                {
                    _329 = false;
                }
                if (_329)
                {
                    _364 = 0.0;
                    _365 = false;
                    break;
                }
                _364 = (-_313) / (sqrt(_319) + _304);
                _365 = true;
                break;
            }
            bool _336 = cloudHeight > _298;
            bool _340;
            if (_336)
            {
                _340 = _247 >= 0.0;
            }
            else
            {
                _340 = false;
            }
            if (_340)
            {
                _364 = 0.0;
                _365 = false;
                break;
            }
            float _349;
            if (_336)
            {
                _349 = _309 / (sqrt(_318) - _304);
            }
            else
            {
                _349 = 0.0;
            }
            bool _353;
            if (_269)
            {
                _353 = _319 > 0.0;
            }
            else
            {
                _353 = false;
            }
            float _362;
            if (_353)
            {
                _362 = _313 / (sqrt(_319) - _304);
            }
            else
            {
                _362 = sqrt(_318) - _304;
            }
            _364 = _349;
            _365 = _362 > _349;
            break;
        } while(false);
        if (!_365)
        {
            _236 = _235;
            _239 = _238;
            _241 = _240;
            continue;
        }
        vec2 _370 = _195.xz * _364;
        float _814;
        do
        {
            if (_364 <= 70.0)
            {
                _814 = 0.0;
                break;
            }
            float _376 = _364 * 0.00179999996908009052276611328125;
            float _380 = clamp(_364 / max(abs(_310), 0.00999999977648258209228515625), 1.0, 10.0);
            vec2 _384 = _370 / vec2(max(length(_370), 0.001000000047497451305389404296875));
            float _392 = smoothstep(2.0, 5.0, (_376 * sqrt(_380)) / (0.0078125 / cloudMaps[_279].z));
            float _395 = _370.x;
            float _399 = _370.y;
            vec4 _405 = sin(((cloudWeather[0] * _395) + (cloudWeather[1] * _399)) + cloudWeather[2]);
            int _423 = _279 * 8;
            float _427 = (dot(_405, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _395) + (cloudWeather[4] * _399)) + cloudWeather[5]) + (_405.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_423 + 1].w;
            float _594;
            if (_392 < 1.0)
            {
                vec2 _432 = _384 * (_376 * _380);
                vec2 _437 = vec2(-_384.y, _384.x) * _376;
                vec2 _438 = _432 * 0.375;
                vec2 _440 = _437 * 0.125;
                vec2 _441 = (_370 + _438) + _440;
                bool _446 = _279 < 2;
                vec4 _454;
                if (_446)
                {
                    _454 = cloudWays;
                }
                else
                {
                    _454 = cloudMoreWays;
                }
                bool _456 = (_279 - 2 * (_279 / 2)) == 0;
                vec2 _462;
                if (_456)
                {
                    _462 = _454.xy;
                }
                else
                {
                    _462 = _454.zw;
                }
                vec4 _192 = textureLod(texture0, cloudMaps[_279].xy + (vec2(dot(_441, _462) * cloudMaps[_279].w, dot(_441, vec2(-_462.y, _462.x))) * cloudMaps[_279].z), 0.0);
                uint _477 = uint(_279);
                vec2 _484 = (_370 - _438) - _440;
                vec4 _494;
                if (_446)
                {
                    _494 = cloudWays;
                }
                else
                {
                    _494 = cloudMoreWays;
                }
                vec2 _500;
                if (_456)
                {
                    _500 = _494.xy;
                }
                else
                {
                    _500 = _494.zw;
                }
                vec4 _191 = textureLod(texture0, cloudMaps[_279].xy + (vec2(dot(_484, _500) * cloudMaps[_279].w, dot(_484, vec2(-_500.y, _500.x))) * cloudMaps[_279].z), 0.0);
                vec2 _519 = _432 * 0.125;
                vec2 _521 = _437 * 0.375;
                vec2 _522 = (_370 + _519) - _521;
                vec4 _532;
                if (_446)
                {
                    _532 = cloudWays;
                }
                else
                {
                    _532 = cloudMoreWays;
                }
                vec2 _538;
                if (_456)
                {
                    _538 = _532.xy;
                }
                else
                {
                    _538 = _532.zw;
                }
                vec4 _190 = textureLod(texture0, cloudMaps[_279].xy + (vec2(dot(_522, _538) * cloudMaps[_279].w, dot(_522, vec2(-_538.y, _538.x))) * cloudMaps[_279].z), 0.0);
                vec2 _558 = (_370 - _519) + _521;
                vec4 _568;
                if (_446)
                {
                    _568 = cloudWays;
                }
                else
                {
                    _568 = cloudMoreWays;
                }
                vec2 _574;
                if (_456)
                {
                    _574 = _568.xy;
                }
                else
                {
                    _574 = _568.zw;
                }
                vec4 _189 = textureLod(texture0, cloudMaps[_279].xy + (vec2(dot(_558, _574) * cloudMaps[_279].w, dot(_558, vec2(-_574.y, _574.x))) * cloudMaps[_279].z), 0.0);
                _594 = (((clamp((_192[_477] - 4.0) + _427, 0.0, 1.0) + clamp((_191[_477] - 4.0) + _427, 0.0, 1.0)) + clamp((_190[_477] - 4.0) + _427, 0.0, 1.0)) + clamp((_189[_477] - 4.0) + _427, 0.0, 1.0)) * 0.25;
            }
            else
            {
                _594 = 0.0;
            }
            float _739;
            if (_392 > 0.0)
            {
                vec4 _613;
                if (_279 < 2)
                {
                    _613 = cloudWays;
                }
                else
                {
                    _613 = cloudMoreWays;
                }
                vec2 _621;
                if ((_279 - 2 * (_279 / 2)) == 0)
                {
                    _621 = _613.xy;
                }
                else
                {
                    _621 = _613.zw;
                }
                vec3 _637 = vec3(vec2(cloudSuns[_423 + 5].w, cloudSuns[_423 + 6].w) + (vec2(dot(_370, _621) * cloudMaps[_279].w, dot(_370, vec2(-_621.y, _621.x))) * (cloudMaps[_279].z * 0.125)), 0.0);
                vec3 _640 = fract((_637 * 12.0) + vec3(0.4000000059604644775390625));
                float _642 = _640.z * 64.0;
                float _644 = min(floor(_642), 63.0);
                vec4 _658 = textureLod(texture1, (((vec2(_644 - 8.0 * trunc(_644 / 8.0), floor(_644 * 0.125)) * 66.0) + vec2(1.0)) + (_640.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec3 _667 = fract((_637 * 3.0) + vec3(0.2700000107288360595703125));
                float _669 = _667.z * 64.0;
                float _671 = min(floor(_669), 63.0);
                vec4 _685 = textureLod(texture1, (((vec2(_671 - 8.0 * trunc(_671 / 8.0), floor(_671 * 0.125)) * 66.0) + vec2(1.0)) + (_667.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec3 _695 = fract(_637 + vec3(0.61000001430511474609375));
                float _697 = _695.z * 64.0;
                float _699 = min(floor(_697), 63.0);
                vec4 _713 = textureLod(texture1, (((vec2(_699 - 8.0 * trunc(_699 / 8.0), floor(_699 * 0.125)) * 66.0) + vec2(1.0)) + (_695.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _727 = max(cloudSuns[_423 + 4].w, 0.00999999977648258209228515625);
                _739 = mix(_594, smoothstep(-_727, _727, ((cloudSuns[_423 + 3].w + _427) - 0.5) + ((((((mix(_658.xy, _658.zw, vec2(_642 - _644)).x + (mix(_685.xy, _685.zw, vec2(_669 - _671)).x * 0.800000011920928955078125)) + (mix(_713.xy, _713.zw, vec2(_697 - _699)).x * 0.60000002384185791015625)) * 0.4166666567325592041015625) - 0.5) * _727) * 3.0)), _392);
            }
            else
            {
                _739 = _594;
            }
            vec4 _755;
            if (_279 < 2)
            {
                _755 = cloudWays;
            }
            else
            {
                _755 = cloudMoreWays;
            }
            vec2 _763;
            if ((_279 - 2 * (_279 / 2)) == 0)
            {
                _763 = _755.xy;
            }
            else
            {
                _763 = _755.zw;
            }
            vec3 _782 = fract((vec3(vec2(cloudSuns[_423 + 5].w, cloudSuns[_423 + 6].w) + (vec2(dot(_370, _763) * cloudMaps[_279].w, dot(_370, vec2(-_763.y, _763.x))) * (cloudMaps[_279].z * 0.125)), 0.0) * 39.0) + vec3(0.310000002384185791015625));
            float _784 = _782.z * 64.0;
            float _786 = min(floor(_784), 63.0);
            vec4 _800 = textureLod(texture1, (((vec2(_786 - 8.0 * trunc(_786 / 8.0), floor(_786 * 0.125)) * 66.0) + vec2(1.0)) + (_782.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            _814 = clamp(_739 + ((((mix(_800.xy, _800.zw, vec2(_784 - _786)).x - 0.5) * 2.400000095367431640625) * _739) * (1.0 - _739)), 0.0, 1.0);
            break;
        } while(false);
        vec4 _817;
        vec4 _819;
        vec4 _823;
        vec4 _828;
        vec4 _832;
        vec4 _835;
        vec4 _839;
        int _848;
        float _851;
        vec2 _857;
        bool _858;
        bool _868;
        float _877;
        float _886;
        uint _891;
        float _900;
        float _903;
        bool _904;
        float _1031;
        do
        {
            _817 = cloudSpans[_279];
            _819 = cloudWeather[0];
            float _820 = _370.x;
            _823 = cloudWeather[1];
            float _824 = _370.y;
            _828 = cloudWeather[2];
            vec4 _830 = sin(((_819 * _820) + (_823 * _824)) + _828);
            _832 = cloudWeather[3];
            _835 = cloudWeather[4];
            _839 = cloudWeather[5];
            _848 = _279 * 8;
            _851 = cloudSuns[_848 + 1].w;
            _857 = cloudMaps[_279].xy;
            _858 = _279 < 2;
            vec4 _866;
            if (_858)
            {
                _866 = cloudWays;
            }
            else
            {
                _866 = cloudMoreWays;
            }
            _868 = (_279 - 2 * (_279 / 2)) == 0;
            vec2 _874;
            if (_868)
            {
                _874 = _866.xy;
            }
            else
            {
                _874 = _866.zw;
            }
            _877 = cloudMaps[_279].w;
            _886 = cloudMaps[_279].z;
            vec4 _188 = textureLod(texture0, _857 + (vec2(dot(_370, _874) * _877, dot(_370, vec2(-_874.y, _874.x))) * _886), 0.0);
            _891 = uint(_279);
            _900 = cloudSuns[_848].w;
            float _902 = clamp(((clamp((_188[_891] - 4.0) + ((dot(_830, vec4(0.300000011920928955078125)) + dot(sin((((_832 * _820) + (_835 * _824)) + _839) + (_830.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * _851), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + _900, 0.0, 1.0);
            _903 = smoothstep(70.0, 260.0, _364);
            _904 = _903 > 0.0;
            float _918;
            if (_904)
            {
                _918 = sqrt((-log(1.0 - (0.89999997615814208984375 * _814))) / min((cloudSpans[_279].z * cloudSpans[_279].y) * 0.60000002384185791015625, 20.0));
            }
            else
            {
                _918 = 0.0;
            }
            if (_902 <= 0.0)
            {
                _1031 = _918 * _903;
                break;
            }
            vec4 _930;
            if (_858)
            {
                _930 = cloudWays;
            }
            else
            {
                _930 = cloudMoreWays;
            }
            vec2 _936;
            if (_868)
            {
                _936 = _930.xy;
            }
            else
            {
                _936 = _930.zw;
            }
            vec3 _950 = vec3(dot(_370, _936) * _877, dot(_370, vec2(-_936.y, _936.x)), _817.y * 0.3499999940395355224609375) * cloudShapes[_279].w;
            vec3 _957 = cloudShapes[_279].xyz + vec3(dot(_950, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_950, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_950, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
            vec3 _958 = fract(_957);
            float _960 = _958.z * 64.0;
            float _962 = min(floor(_960), 63.0);
            vec4 _976 = textureLod(texture1, (((vec2(_962 - 8.0 * trunc(_962 / 8.0), floor(_962 * 0.125)) * 66.0) + vec2(1.0)) + (_958.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            float _987 = _817.w * clamp(2.0 - (_364 * 0.066666670143604278564453125), 0.0, 1.0);
            float _1019;
            if (_987 > 0.0)
            {
                vec3 _993 = fract(_957 * 5.0);
                float _995 = _993.z * 64.0;
                float _997 = min(floor(_995), 63.0);
                vec4 _1011 = textureLod(texture1, (((vec2(_997 - 8.0 * trunc(_997 / 8.0), floor(_997 * 0.125)) * 66.0) + vec2(1.0)) + (_993.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _1019 = 0.60000002384185791015625 - mix(_1011.xy, _1011.zw, vec2(_995 - _997)).y;
            }
            else
            {
                _1019 = 0.0;
            }
            _1031 = mix(clamp((((mix(_976.xy, _976.zw, vec2(_960 - _962)).x - 1.0) + _902) * 1.5) - (((_1019 * _987) * 0.3499999940395355224609375) * (1.0 - (_902 * 0.60000002384185791015625))), 0.0, 1.0), _918, _903);
            break;
        } while(false);
        if (_1031 <= 0.0)
        {
            _236 = _235;
            _239 = _238;
            _241 = _240;
            continue;
        }
        float _1037 = cloudSpans[_279].z * cloudSpans[_279].y;
        float _1039 = min(_1037 * 0.60000002384185791015625, 20.0);
        float _1234;
        if (_1037 > 5.0)
        {
            vec2 _1053 = _370 + ((sunDirection.xz / vec2(max(length(sunDirection.xz), 0.001000000047497451305389404296875))) * (cloudSpans[_279].y * 0.25));
            float _1233;
            do
            {
                float _1056 = _1053.x;
                float _1058 = _1053.y;
                vec4 _1062 = sin(((_819 * _1056) + (_823 * _1058)) + _828);
                vec4 _1084;
                if (_858)
                {
                    _1084 = cloudWays;
                }
                else
                {
                    _1084 = cloudMoreWays;
                }
                vec2 _1090;
                if (_868)
                {
                    _1090 = _1084.xy;
                }
                else
                {
                    _1090 = _1084.zw;
                }
                vec4 _187 = textureLod(texture0, _857 + (vec2(dot(_1053, _1090) * _877, dot(_1053, vec2(-_1090.y, _1090.x))) * _886), 0.0);
                float _1111 = clamp(((clamp((_187[_891] - 4.0) + ((dot(_1062, vec4(0.300000011920928955078125)) + dot(sin((((_832 * _1056) + (_835 * _1058)) + _839) + (_1062.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * _851), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + _900, 0.0, 1.0);
                float _1120;
                if (_904)
                {
                    _1120 = sqrt((-log(1.0 - (0.89999997615814208984375 * _814))) / _1039);
                }
                else
                {
                    _1120 = 0.0;
                }
                if (_1111 <= 0.0)
                {
                    _1233 = _1120 * _903;
                    break;
                }
                vec4 _1132;
                if (_858)
                {
                    _1132 = cloudWays;
                }
                else
                {
                    _1132 = cloudMoreWays;
                }
                vec2 _1138;
                if (_868)
                {
                    _1138 = _1132.xy;
                }
                else
                {
                    _1138 = _1132.zw;
                }
                vec3 _1152 = vec3(dot(_1053, _1138) * _877, dot(_1053, vec2(-_1138.y, _1138.x)), _817.y * 0.3499999940395355224609375) * cloudShapes[_279].w;
                vec3 _1159 = cloudShapes[_279].xyz + vec3(dot(_1152, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_1152, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_1152, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
                vec3 _1160 = fract(_1159);
                float _1162 = _1160.z * 64.0;
                float _1164 = min(floor(_1162), 63.0);
                vec4 _1178 = textureLod(texture1, (((vec2(_1164 - 8.0 * trunc(_1164 / 8.0), floor(_1164 * 0.125)) * 66.0) + vec2(1.0)) + (_1160.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _1189 = _817.w * clamp(2.0 - (_364 * 0.066666670143604278564453125), 0.0, 1.0);
                float _1221;
                if (_1189 > 0.0)
                {
                    vec3 _1195 = fract(_1159 * 5.0);
                    float _1197 = _1195.z * 64.0;
                    float _1199 = min(floor(_1197), 63.0);
                    vec4 _1213 = textureLod(texture1, (((vec2(_1199 - 8.0 * trunc(_1199 / 8.0), floor(_1199 * 0.125)) * 66.0) + vec2(1.0)) + (_1195.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    _1221 = 0.60000002384185791015625 - mix(_1213.xy, _1213.zw, vec2(_1197 - _1199)).y;
                }
                else
                {
                    _1221 = 0.0;
                }
                _1233 = mix(clamp((((mix(_1178.xy, _1178.zw, vec2(_1162 - _1164)).x - 1.0) + _1111) * 1.5) - (((_1221 * _1189) * 0.3499999940395355224609375) * (1.0 - (_1111 * 0.60000002384185791015625))), 0.0, 1.0), _1120, _903);
                break;
            } while(false);
            _1234 = _1233;
        }
        else
        {
            _1234 = _1031;
        }
        float _1245;
        if (_279 < int(shownShare.z))
        {
            _1245 = smoothstep(shownShare.y * 0.699999988079071044921875, shownShare.y * 0.949999988079071044921875, _364);
        }
        else
        {
            _1245 = 1.0;
        }
        float _1252 = (1.0 - exp((-((_1039 * _1031) * _1031)) / max(abs(_247), 0.300000011920928955078125))) * _1245;
        bool _1264 = _247 >= 0.0;
        float _1274;
        if (_1264)
        {
            _1274 = 0.5 - (0.3499999940395355224609375 * _1031);
        }
        else
        {
            _1274 = 0.60000002384185791015625 + (0.4000000059604644775390625 * _1031);
        }
        float _1283 = clamp(((_303 * sunDirection.y) + (_364 * _200)) / _303, -1.0, 1.0);
        float _1292 = (((float(int(sign(_1283))) * pow(abs(_1283), 0.3333333432674407958984375)) * 0.5) + 0.5) * 7.0;
        int _1294 = min(int(_1292), 6);
        int _1295 = _848 + _1294;
        float _1326 = _364 * 1000.0;
        float _1331 = eye.y + ((_297 - cloudHeight) * 1000.0);
        vec3 _1375;
        if (airHides.y > 0.0)
        {
            float _1347 = max((eye.y - airFloor) * airThinning, -4.0);
            float _1350 = max((_1331 - airFloor) * airThinning, -4.0);
            float _1351 = _1350 - _1347;
            float _1365;
            if (abs(_1351) > 0.001000000047497451305389404296875)
            {
                _1365 = (exp(-_1347) - exp(-_1350)) / _1351;
            }
            else
            {
                _1365 = exp(-_1347);
            }
            _1375 = exp((-airHides) * (_1326 * _1365));
        }
        else
        {
            _1375 = vec3(exp((-cloudHaze) * _364));
        }
        vec3 _1411;
        if (fogThickness > 0.0)
        {
            float _1389 = max((eye.y - fogFloor) * fogThinning, -4.0);
            float _1392 = max((_1331 - fogFloor) * fogThinning, -4.0);
            float _1393 = _1392 - _1389;
            float _1407;
            if (abs(_1393) > 0.001000000047497451305389404296875)
            {
                _1407 = (exp(-_1389) - exp(-_1392)) / _1393;
            }
            else
            {
                _1407 = exp(-_1389);
            }
            _1411 = _1375 * exp(((-fogThickness) * _1326) * _1407);
        }
        else
        {
            _1411 = _1375;
        }
        vec3 _1416 = _240.xyz + (((((mix(cloudSuns[_1295].xyz, cloudSuns[_1295 + 1].xyz, vec3(_1292 - float(_1294))) * dot(_233, exp(vec3(1.0, 0.19689999520778656005859375, 0.01400000043213367462158203125) * (-(((min(_1037 * (0.1599999964237213134765625 + (0.300000011920928955078125 * _900)), 22.0) * _1031) * mix(1.39999997615814208984375, 0.5, clamp(0.5 + ((_1031 - _1234) * 1.2000000476837158203125), 0.0, 1.0))) * (_1264 ? 1.0 : 0.25)))))) + mix(cloudBelow, cloudAbove, vec3(clamp((0.2800000011920928955078125 + (0.550000011920928955078125 * clamp(_1274, 0.0, 1.0))) + (0.300000011920928955078125 * _247), 0.0, 1.0)))) * _1252) * _235) * _1411);
        vec4 _1417 = vec4(_1416.x, _1416.y, _1416.z, _240.w);
        _1417.w = _240.w + ((_235 * _1252) * dot(_1411, vec3(0.3333333432674407958984375)));
        _236 = _235 * (1.0 - _1252);
        _239 = (_238 > 0.0) ? _238 : _364;
        _241 = _1417;
    }
    if (_240.w < 0.00200000009499490261077880859375)
    {
        discard;
    }
    vec3 _1431 = _240.xyz / vec3(_240.w);
    vec3 _1475;
    if (isUnbounded != 0)
    {
        _1475 = _1431;
    }
    else
    {
        vec3 _1474;
        do
        {
            float _1450 = max(_1431.x, max(_1431.y, _1431.z));
            if (_1450 < 0.7599999904632568359375)
            {
                _1474 = _1431;
                break;
            }
            float _1456 = 1.0 - (0.0576000027358531951904296875 / (_1450 + (-0.519999980926513671875)));
            _1474 = mix(mix(vec3(_1456), (_1431 * _1456) / vec3(_1450), vec3(1.0 / ((0.1500000059604644775390625 * (_1450 - _1456)) + 1.0))), mix(_1431, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1431, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1431)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1475 = _1474;
    }
    float _1509;
    if (_238 > 0.0)
    {
        _1509 = clamp(cloudToDepth.y - (cloudToDepth.x / ((_238 * 1000.0) * max(dot(_195, cloudForward), 0.001000000047497451305389404296875))), 0.0, 1.0);
    }
    else
    {
        _1509 = 1.0;
    }
    finalColor = vec4((max((pow(max(_1475, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _240.w, _240.w) * shownShare.x;
    gl_FragDepth = _1509;
}
