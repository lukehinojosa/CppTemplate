// Made from cloud_flat.frag.hlsl by tools/build_shaders.py; edit that file instead. f6fe99eaa482b552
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
    vec3 _179 = normalize(pass_TEXCOORD0);
    float _184 = dot(_179, sunDirection);
    vec3 _217 = mix(vec3(0.074603877961635589599609375 / pow(max(1.0625 - ((-0.5) * _184), 9.9999997473787516355514526367188e-05), 1.5), 0.078431554138660430908203125 / pow(max(1.014400005340576171875 - ((-0.23999999463558197021484375) * _184), 9.9999997473787516355514526367188e-05), 1.5), 0.07929098606109619140625 / pow(max(1.00360000133514404296875 - ((-0.119999997317790985107421875) * _184), 9.9999997473787516355514526367188e-05), 1.5)), vec3(0.02864788472652435302734375 / pow(max(1.6400001049041748046875 - (1.60000002384185791015625 * _184), 9.9999997473787516355514526367188e-05), 1.5), 0.06684507429599761962890625 / pow(max(1.15999996662139892578125 - (0.800000011920928955078125 * _184), 9.9999997473787516355514526367188e-05), 1.5), 0.07639436423778533935546875 / pow(max(1.03999996185302734375 - (0.4000000059604644775390625 * _184), 9.9999997473787516355514526367188e-05), 1.5)), vec3(0.60000002384185791015625));
    vec4 _222;
    _222 = vec4(0.0);
    float _220;
    vec4 _223;
    float _219 = 1.0;
    int _224 = 0;
    for (; _224 < 4; _219 = _220, _222 = _223, _224++)
    {
        float _229 = _179.y;
        int _250 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _251 = _229 < 0.0;
        bool _255;
        if (_251)
        {
            _255 = _224 < _250;
        }
        else
        {
            _255 = false;
        }
        int _261;
        if (_255)
        {
            _261 = (_250 - 1) - _224;
        }
        else
        {
            _261 = _224;
        }
        bool _270;
        if (_261 < cloudCount)
        {
            _270 = cloudSpans[_261].z <= 0.0;
        }
        else
        {
            _270 = true;
        }
        if (_270)
        {
            _220 = _219;
            _223 = _222;
            continue;
        }
        float _285;
        float _292;
        float _279 = cloudSpans[_261].x + (cloudSpans[_261].y * 0.4000000059604644775390625);
        float _280 = _279 + 0.001000000047497451305389404296875;
        float _346;
        bool _347;
        do
        {
            _285 = cloudRadius + cloudHeight;
            float _286 = _285 * _229;
            float _289 = 2.0 * cloudRadius;
            float _291 = (cloudHeight - _280) * ((cloudHeight + _280) + _289);
            _292 = cloudHeight - _279;
            float _295 = _292 * ((cloudHeight + _279) + _289);
            float _296 = _286 * _286;
            float _300 = _296 - _291;
            float _301 = _296 - _295;
            if (_300 <= 0.0)
            {
                _346 = 0.0;
                _347 = false;
                break;
            }
            if (cloudHeight < _279)
            {
                bool _311;
                if (_251)
                {
                    _311 = (_296 - (cloudHeight * (cloudHeight + _289))) > 0.0;
                }
                else
                {
                    _311 = false;
                }
                if (_311)
                {
                    _346 = 0.0;
                    _347 = false;
                    break;
                }
                _346 = (-_295) / (sqrt(_301) + _286);
                _347 = true;
                break;
            }
            bool _318 = cloudHeight > _280;
            bool _322;
            if (_318)
            {
                _322 = _229 >= 0.0;
            }
            else
            {
                _322 = false;
            }
            if (_322)
            {
                _346 = 0.0;
                _347 = false;
                break;
            }
            float _331;
            if (_318)
            {
                _331 = _291 / (sqrt(_300) - _286);
            }
            else
            {
                _331 = 0.0;
            }
            bool _335;
            if (_251)
            {
                _335 = _301 > 0.0;
            }
            else
            {
                _335 = false;
            }
            float _344;
            if (_335)
            {
                _344 = _295 / (sqrt(_301) - _286);
            }
            else
            {
                _344 = sqrt(_300) - _286;
            }
            _346 = _331;
            _347 = _344 > _331;
            break;
        } while(false);
        if (!_347)
        {
            _220 = _219;
            _223 = _222;
            continue;
        }
        vec2 _352 = _179.xz * _346;
        float _796;
        do
        {
            if (_346 <= 70.0)
            {
                _796 = 0.0;
                break;
            }
            float _358 = _346 * 0.00179999996908009052276611328125;
            float _362 = clamp(_346 / max(abs(_292), 0.00999999977648258209228515625), 1.0, 10.0);
            vec2 _366 = _352 / vec2(max(length(_352), 0.001000000047497451305389404296875));
            float _374 = smoothstep(2.0, 5.0, (_358 * sqrt(_362)) / (0.0078125 / cloudMaps[_261].z));
            float _377 = _352.x;
            float _381 = _352.y;
            vec4 _387 = sin(((cloudWeather[0] * _377) + (cloudWeather[1] * _381)) + cloudWeather[2]);
            int _405 = _261 * 8;
            float _409 = (dot(_387, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _377) + (cloudWeather[4] * _381)) + cloudWeather[5]) + (_387.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_405 + 1].w;
            float _576;
            if (_374 < 1.0)
            {
                vec2 _414 = _366 * (_358 * _362);
                vec2 _419 = vec2(-_366.y, _366.x) * _358;
                vec2 _420 = _414 * 0.375;
                vec2 _422 = _419 * 0.125;
                vec2 _423 = (_352 + _420) + _422;
                bool _428 = _261 < 2;
                vec4 _436;
                if (_428)
                {
                    _436 = cloudWays;
                }
                else
                {
                    _436 = cloudMoreWays;
                }
                bool _438 = (_261 - 2 * (_261 / 2)) == 0;
                vec2 _444;
                if (_438)
                {
                    _444 = _436.xy;
                }
                else
                {
                    _444 = _436.zw;
                }
                vec4 _176 = textureLod(texture0, cloudMaps[_261].xy + (vec2(dot(_423, _444) * cloudMaps[_261].w, dot(_423, vec2(-_444.y, _444.x))) * cloudMaps[_261].z), 0.0);
                uint _459 = uint(_261);
                vec2 _466 = (_352 - _420) - _422;
                vec4 _476;
                if (_428)
                {
                    _476 = cloudWays;
                }
                else
                {
                    _476 = cloudMoreWays;
                }
                vec2 _482;
                if (_438)
                {
                    _482 = _476.xy;
                }
                else
                {
                    _482 = _476.zw;
                }
                vec4 _175 = textureLod(texture0, cloudMaps[_261].xy + (vec2(dot(_466, _482) * cloudMaps[_261].w, dot(_466, vec2(-_482.y, _482.x))) * cloudMaps[_261].z), 0.0);
                vec2 _501 = _414 * 0.125;
                vec2 _503 = _419 * 0.375;
                vec2 _504 = (_352 + _501) - _503;
                vec4 _514;
                if (_428)
                {
                    _514 = cloudWays;
                }
                else
                {
                    _514 = cloudMoreWays;
                }
                vec2 _520;
                if (_438)
                {
                    _520 = _514.xy;
                }
                else
                {
                    _520 = _514.zw;
                }
                vec4 _174 = textureLod(texture0, cloudMaps[_261].xy + (vec2(dot(_504, _520) * cloudMaps[_261].w, dot(_504, vec2(-_520.y, _520.x))) * cloudMaps[_261].z), 0.0);
                vec2 _540 = (_352 - _501) + _503;
                vec4 _550;
                if (_428)
                {
                    _550 = cloudWays;
                }
                else
                {
                    _550 = cloudMoreWays;
                }
                vec2 _556;
                if (_438)
                {
                    _556 = _550.xy;
                }
                else
                {
                    _556 = _550.zw;
                }
                vec4 _173 = textureLod(texture0, cloudMaps[_261].xy + (vec2(dot(_540, _556) * cloudMaps[_261].w, dot(_540, vec2(-_556.y, _556.x))) * cloudMaps[_261].z), 0.0);
                _576 = (((clamp((_176[_459] - 4.0) + _409, 0.0, 1.0) + clamp((_175[_459] - 4.0) + _409, 0.0, 1.0)) + clamp((_174[_459] - 4.0) + _409, 0.0, 1.0)) + clamp((_173[_459] - 4.0) + _409, 0.0, 1.0)) * 0.25;
            }
            else
            {
                _576 = 0.0;
            }
            float _721;
            if (_374 > 0.0)
            {
                vec4 _595;
                if (_261 < 2)
                {
                    _595 = cloudWays;
                }
                else
                {
                    _595 = cloudMoreWays;
                }
                vec2 _603;
                if ((_261 - 2 * (_261 / 2)) == 0)
                {
                    _603 = _595.xy;
                }
                else
                {
                    _603 = _595.zw;
                }
                vec3 _619 = vec3(vec2(cloudSuns[_405 + 5].w, cloudSuns[_405 + 6].w) + (vec2(dot(_352, _603) * cloudMaps[_261].w, dot(_352, vec2(-_603.y, _603.x))) * (cloudMaps[_261].z * 0.125)), 0.0);
                vec3 _622 = fract((_619 * 12.0) + vec3(0.4000000059604644775390625));
                float _624 = _622.z * 64.0;
                float _626 = min(floor(_624), 63.0);
                vec4 _640 = textureLod(texture1, (((vec2(_626 - 8.0 * trunc(_626 / 8.0), floor(_626 * 0.125)) * 66.0) + vec2(1.0)) + (_622.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec3 _649 = fract((_619 * 3.0) + vec3(0.2700000107288360595703125));
                float _651 = _649.z * 64.0;
                float _653 = min(floor(_651), 63.0);
                vec4 _667 = textureLod(texture1, (((vec2(_653 - 8.0 * trunc(_653 / 8.0), floor(_653 * 0.125)) * 66.0) + vec2(1.0)) + (_649.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec3 _677 = fract(_619 + vec3(0.61000001430511474609375));
                float _679 = _677.z * 64.0;
                float _681 = min(floor(_679), 63.0);
                vec4 _695 = textureLod(texture1, (((vec2(_681 - 8.0 * trunc(_681 / 8.0), floor(_681 * 0.125)) * 66.0) + vec2(1.0)) + (_677.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _709 = max(cloudSuns[_405 + 4].w, 0.00999999977648258209228515625);
                _721 = mix(_576, smoothstep(-_709, _709, ((cloudSuns[_405 + 3].w + _409) - 0.5) + ((((((mix(_640.xy, _640.zw, vec2(_624 - _626)).x + (mix(_667.xy, _667.zw, vec2(_651 - _653)).x * 0.800000011920928955078125)) + (mix(_695.xy, _695.zw, vec2(_679 - _681)).x * 0.60000002384185791015625)) * 0.4166666567325592041015625) - 0.5) * _709) * 3.0)), _374);
            }
            else
            {
                _721 = _576;
            }
            vec4 _737;
            if (_261 < 2)
            {
                _737 = cloudWays;
            }
            else
            {
                _737 = cloudMoreWays;
            }
            vec2 _745;
            if ((_261 - 2 * (_261 / 2)) == 0)
            {
                _745 = _737.xy;
            }
            else
            {
                _745 = _737.zw;
            }
            vec3 _764 = fract((vec3(vec2(cloudSuns[_405 + 5].w, cloudSuns[_405 + 6].w) + (vec2(dot(_352, _745) * cloudMaps[_261].w, dot(_352, vec2(-_745.y, _745.x))) * (cloudMaps[_261].z * 0.125)), 0.0) * 39.0) + vec3(0.310000002384185791015625));
            float _766 = _764.z * 64.0;
            float _768 = min(floor(_766), 63.0);
            vec4 _782 = textureLod(texture1, (((vec2(_768 - 8.0 * trunc(_768 / 8.0), floor(_768 * 0.125)) * 66.0) + vec2(1.0)) + (_764.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            _796 = clamp(_721 + ((((mix(_782.xy, _782.zw, vec2(_766 - _768)).x - 0.5) * 2.400000095367431640625) * _721) * (1.0 - _721)), 0.0, 1.0);
            break;
        } while(false);
        vec4 _799;
        vec4 _801;
        vec4 _805;
        vec4 _810;
        vec4 _814;
        vec4 _817;
        vec4 _821;
        int _830;
        float _833;
        vec2 _839;
        bool _840;
        bool _850;
        float _859;
        float _868;
        uint _873;
        float _882;
        float _885;
        bool _886;
        float _1009;
        do
        {
            _799 = cloudSpans[_261];
            _801 = cloudWeather[0];
            float _802 = _352.x;
            _805 = cloudWeather[1];
            float _806 = _352.y;
            _810 = cloudWeather[2];
            vec4 _812 = sin(((_801 * _802) + (_805 * _806)) + _810);
            _814 = cloudWeather[3];
            _817 = cloudWeather[4];
            _821 = cloudWeather[5];
            _830 = _261 * 8;
            _833 = cloudSuns[_830 + 1].w;
            _839 = cloudMaps[_261].xy;
            _840 = _261 < 2;
            vec4 _848;
            if (_840)
            {
                _848 = cloudWays;
            }
            else
            {
                _848 = cloudMoreWays;
            }
            _850 = (_261 - 2 * (_261 / 2)) == 0;
            vec2 _856;
            if (_850)
            {
                _856 = _848.xy;
            }
            else
            {
                _856 = _848.zw;
            }
            _859 = cloudMaps[_261].w;
            _868 = cloudMaps[_261].z;
            vec4 _172 = textureLod(texture0, _839 + (vec2(dot(_352, _856) * _859, dot(_352, vec2(-_856.y, _856.x))) * _868), 0.0);
            _873 = uint(_261);
            _882 = cloudSuns[_830].w;
            float _884 = clamp(((clamp((_172[_873] - 4.0) + ((dot(_812, vec4(0.300000011920928955078125)) + dot(sin((((_814 * _802) + (_817 * _806)) + _821) + (_812.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * _833), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + _882, 0.0, 1.0);
            _885 = smoothstep(70.0, 260.0, _346);
            _886 = _885 > 0.0;
            float _900;
            if (_886)
            {
                _900 = sqrt((-log(1.0 - (0.89999997615814208984375 * _796))) / min((cloudSpans[_261].z * cloudSpans[_261].y) * 0.60000002384185791015625, 20.0));
            }
            else
            {
                _900 = 0.0;
            }
            if (_884 <= 0.0)
            {
                _1009 = _900 * _885;
                break;
            }
            vec4 _915;
            if (_840)
            {
                _915 = cloudWays;
            }
            else
            {
                _915 = cloudMoreWays;
            }
            vec2 _921;
            if (_850)
            {
                _921 = _915.xy;
            }
            else
            {
                _921 = _915.zw;
            }
            vec3 _935 = cloudShapes[_261].xyz + (vec3(dot(_352, _921) * _859, dot(_352, vec2(-_921.y, _921.x)), _799.y * 0.3499999940395355224609375) * cloudShapes[_261].w);
            vec3 _936 = fract(_935);
            float _938 = _936.z * 64.0;
            float _940 = min(floor(_938), 63.0);
            vec4 _954 = textureLod(texture1, (((vec2(_940 - 8.0 * trunc(_940 / 8.0), floor(_940 * 0.125)) * 66.0) + vec2(1.0)) + (_936.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            float _965 = _799.w * clamp(2.0 - (_346 * 0.066666670143604278564453125), 0.0, 1.0);
            float _997;
            if (_965 > 0.0)
            {
                vec3 _971 = fract(_935 * 5.0);
                float _973 = _971.z * 64.0;
                float _975 = min(floor(_973), 63.0);
                vec4 _989 = textureLod(texture1, (((vec2(_975 - 8.0 * trunc(_975 / 8.0), floor(_975 * 0.125)) * 66.0) + vec2(1.0)) + (_971.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _997 = mix(_989.xy, _989.zw, vec2(_973 - _975)).y - 0.4000000059604644775390625;
            }
            else
            {
                _997 = 0.0;
            }
            _1009 = mix(clamp((((mix(_954.xy, _954.zw, vec2(_938 - _940)).x - 1.0) + _884) * 1.5) - (((_997 * _965) * 0.3499999940395355224609375) * (1.0 - (_884 * 0.60000002384185791015625))), 0.0, 1.0), _900, _885);
            break;
        } while(false);
        if (_1009 <= 0.0)
        {
            _220 = _219;
            _223 = _222;
            continue;
        }
        float _1015 = cloudSpans[_261].z * cloudSpans[_261].y;
        float _1017 = min(_1015 * 0.60000002384185791015625, 20.0);
        float _1208;
        if (_1015 > 5.0)
        {
            vec2 _1031 = _352 + ((sunDirection.xz / vec2(max(length(sunDirection.xz), 0.001000000047497451305389404296875))) * (cloudSpans[_261].y * 0.25));
            float _1207;
            do
            {
                float _1034 = _1031.x;
                float _1036 = _1031.y;
                vec4 _1040 = sin(((_801 * _1034) + (_805 * _1036)) + _810);
                vec4 _1062;
                if (_840)
                {
                    _1062 = cloudWays;
                }
                else
                {
                    _1062 = cloudMoreWays;
                }
                vec2 _1068;
                if (_850)
                {
                    _1068 = _1062.xy;
                }
                else
                {
                    _1068 = _1062.zw;
                }
                vec4 _171 = textureLod(texture0, _839 + (vec2(dot(_1031, _1068) * _859, dot(_1031, vec2(-_1068.y, _1068.x))) * _868), 0.0);
                float _1089 = clamp(((clamp((_171[_873] - 4.0) + ((dot(_1040, vec4(0.300000011920928955078125)) + dot(sin((((_814 * _1034) + (_817 * _1036)) + _821) + (_1040.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * _833), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + _882, 0.0, 1.0);
                float _1098;
                if (_886)
                {
                    _1098 = sqrt((-log(1.0 - (0.89999997615814208984375 * _796))) / _1017);
                }
                else
                {
                    _1098 = 0.0;
                }
                if (_1089 <= 0.0)
                {
                    _1207 = _1098 * _885;
                    break;
                }
                vec4 _1113;
                if (_840)
                {
                    _1113 = cloudWays;
                }
                else
                {
                    _1113 = cloudMoreWays;
                }
                vec2 _1119;
                if (_850)
                {
                    _1119 = _1113.xy;
                }
                else
                {
                    _1119 = _1113.zw;
                }
                vec3 _1133 = cloudShapes[_261].xyz + (vec3(dot(_1031, _1119) * _859, dot(_1031, vec2(-_1119.y, _1119.x)), _799.y * 0.3499999940395355224609375) * cloudShapes[_261].w);
                vec3 _1134 = fract(_1133);
                float _1136 = _1134.z * 64.0;
                float _1138 = min(floor(_1136), 63.0);
                vec4 _1152 = textureLod(texture1, (((vec2(_1138 - 8.0 * trunc(_1138 / 8.0), floor(_1138 * 0.125)) * 66.0) + vec2(1.0)) + (_1134.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _1163 = _799.w * clamp(2.0 - (_346 * 0.066666670143604278564453125), 0.0, 1.0);
                float _1195;
                if (_1163 > 0.0)
                {
                    vec3 _1169 = fract(_1133 * 5.0);
                    float _1171 = _1169.z * 64.0;
                    float _1173 = min(floor(_1171), 63.0);
                    vec4 _1187 = textureLod(texture1, (((vec2(_1173 - 8.0 * trunc(_1173 / 8.0), floor(_1173 * 0.125)) * 66.0) + vec2(1.0)) + (_1169.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    _1195 = mix(_1187.xy, _1187.zw, vec2(_1171 - _1173)).y - 0.4000000059604644775390625;
                }
                else
                {
                    _1195 = 0.0;
                }
                _1207 = mix(clamp((((mix(_1152.xy, _1152.zw, vec2(_1136 - _1138)).x - 1.0) + _1089) * 1.5) - (((_1195 * _1163) * 0.3499999940395355224609375) * (1.0 - (_1089 * 0.60000002384185791015625))), 0.0, 1.0), _1098, _885);
                break;
            } while(false);
            _1208 = _1207;
        }
        else
        {
            _1208 = _1009;
        }
        float _1219;
        if (_261 < int(shownShare.z))
        {
            _1219 = smoothstep(shownShare.y * 0.699999988079071044921875, shownShare.y * 0.949999988079071044921875, _346);
        }
        else
        {
            _1219 = 1.0;
        }
        float _1226 = (1.0 - exp((-((_1017 * _1009) * _1009)) / max(abs(_229), 0.300000011920928955078125))) * _1219;
        bool _1238 = _229 >= 0.0;
        float _1248;
        if (_1238)
        {
            _1248 = 0.5 - (0.3499999940395355224609375 * _1009);
        }
        else
        {
            _1248 = 0.60000002384185791015625 + (0.4000000059604644775390625 * _1009);
        }
        float _1255 = clamp(((_285 * sunDirection.y) + (_346 * _184)) / _285, -1.0, 1.0);
        float _1264 = (((float(int(sign(_1255))) * pow(abs(_1255), 0.3333333432674407958984375)) * 0.5) + 0.5) * 7.0;
        int _1266 = min(int(_1264), 6);
        int _1267 = _830 + _1266;
        float _1288 = clamp(_1248, 0.0, 1.0);
        float _1299 = _346 * 1000.0;
        float _1304 = eye.y + ((_279 - cloudHeight) * 1000.0);
        vec3 _1348;
        if (airHides.y > 0.0)
        {
            float _1320 = max((eye.y - airFloor) * airThinning, -4.0);
            float _1323 = max((_1304 - airFloor) * airThinning, -4.0);
            float _1324 = _1323 - _1320;
            float _1338;
            if (abs(_1324) > 0.001000000047497451305389404296875)
            {
                _1338 = (exp(-_1320) - exp(-_1323)) / _1324;
            }
            else
            {
                _1338 = exp(-_1320);
            }
            _1348 = exp((-airHides) * (_1299 * _1338));
        }
        else
        {
            _1348 = vec3(exp((-cloudHaze) * _346));
        }
        vec3 _1384;
        if (fogThickness > 0.0)
        {
            float _1362 = max((eye.y - fogFloor) * fogThinning, -4.0);
            float _1365 = max((_1304 - fogFloor) * fogThinning, -4.0);
            float _1366 = _1365 - _1362;
            float _1380;
            if (abs(_1366) > 0.001000000047497451305389404296875)
            {
                _1380 = (exp(-_1362) - exp(-_1365)) / _1366;
            }
            else
            {
                _1380 = exp(-_1362);
            }
            _1384 = _1348 * exp(((-fogThickness) * _1299) * _1380);
        }
        else
        {
            _1384 = _1348;
        }
        vec3 _1389 = _222.xyz + ((((((mix(cloudSuns[_1267].xyz, cloudSuns[_1267 + 1].xyz, vec3(_1264 - float(_1266))) * dot(_217, vec3(1.0, 0.75, 0.60000002384185791015625) * exp(vec3(1.0, 0.300000011920928955078125, 0.07999999821186065673828125) * (-(((min(_1015 * (0.1599999964237213134765625 + (0.300000011920928955078125 * _882)), 22.0) * _1009) * mix(1.39999997615814208984375, 0.5, clamp(0.5 + ((_1009 - _1208) * 1.2000000476837158203125), 0.0, 1.0))) * (_1238 ? 1.0 : 0.25)))))) * 0.89999997615814208984375) + (mix(cloudBelow, cloudAbove, vec3(0.25 + (0.75 * _1288))) * mix(0.550000011920928955078125, 1.0, _1288))) * _1226) * _219) * _1384);
        vec4 _1390 = vec4(_1389.x, _1389.y, _1389.z, _222.w);
        _1390.w = _222.w + ((_219 * _1226) * dot(_1384, vec3(0.3333333432674407958984375)));
        _220 = _219 * (1.0 - _1226);
        _223 = _1390;
    }
    if (_222.w < 0.00200000009499490261077880859375)
    {
        discard;
    }
    vec3 _1404 = _222.xyz / vec3(_222.w);
    vec3 _1448;
    if (isUnbounded != 0)
    {
        _1448 = _1404;
    }
    else
    {
        vec3 _1447;
        do
        {
            float _1423 = max(_1404.x, max(_1404.y, _1404.z));
            if (_1423 < 0.7599999904632568359375)
            {
                _1447 = _1404;
                break;
            }
            float _1429 = 1.0 - (0.0576000027358531951904296875 / (_1423 + (-0.519999980926513671875)));
            _1447 = mix(mix(vec3(_1429), (_1404 * _1429) / vec3(_1423), vec3(1.0 / ((0.1500000059604644775390625 * (_1423 - _1429)) + 1.0))), mix(_1404, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1404, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1404)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1448 = _1447;
    }
    finalColor = vec4((max((pow(max(_1448, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _222.w, _222.w) * shownShare.x;
}
