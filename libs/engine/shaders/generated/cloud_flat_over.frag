// Made from cloud_flat_over.frag.hlsl by tools/build_shaders.py; edit that file instead. 992489bce36fa5d0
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
    vec3 _183 = normalize(pass_TEXCOORD0);
    float _188 = dot(_183, sunDirection);
    vec3 _221 = mix(vec3(0.074603877961635589599609375 / pow(max(1.0625 - ((-0.5) * _188), 9.9999997473787516355514526367188e-05), 1.5), 0.078431554138660430908203125 / pow(max(1.014400005340576171875 - ((-0.23999999463558197021484375) * _188), 9.9999997473787516355514526367188e-05), 1.5), 0.07929098606109619140625 / pow(max(1.00360000133514404296875 - ((-0.119999997317790985107421875) * _188), 9.9999997473787516355514526367188e-05), 1.5)), vec3(0.02864788472652435302734375 / pow(max(1.6400001049041748046875 - (1.60000002384185791015625 * _188), 9.9999997473787516355514526367188e-05), 1.5), 0.06684507429599761962890625 / pow(max(1.15999996662139892578125 - (0.800000011920928955078125 * _188), 9.9999997473787516355514526367188e-05), 1.5), 0.07639436423778533935546875 / pow(max(1.03999996185302734375 - (0.4000000059604644775390625 * _188), 9.9999997473787516355514526367188e-05), 1.5)), vec3(0.60000002384185791015625));
    float _226;
    vec4 _228;
    _226 = 0.0;
    _228 = vec4(0.0);
    float _224;
    float _227;
    vec4 _229;
    float _223 = 1.0;
    int _230 = 0;
    for (; _230 < 4; _223 = _224, _226 = _227, _228 = _229, _230++)
    {
        float _235 = _183.y;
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
        if (_276)
        {
            _224 = _223;
            _227 = _226;
            _229 = _228;
            continue;
        }
        float _291;
        float _298;
        float _285 = cloudSpans[_267].x + (cloudSpans[_267].y * 0.4000000059604644775390625);
        float _286 = _285 + 0.001000000047497451305389404296875;
        float _352;
        bool _353;
        do
        {
            _291 = cloudRadius + cloudHeight;
            float _292 = _291 * _235;
            float _295 = 2.0 * cloudRadius;
            float _297 = (cloudHeight - _286) * ((cloudHeight + _286) + _295);
            _298 = cloudHeight - _285;
            float _301 = _298 * ((cloudHeight + _285) + _295);
            float _302 = _292 * _292;
            float _306 = _302 - _297;
            float _307 = _302 - _301;
            if (_306 <= 0.0)
            {
                _352 = 0.0;
                _353 = false;
                break;
            }
            if (cloudHeight < _285)
            {
                bool _317;
                if (_257)
                {
                    _317 = (_302 - (cloudHeight * (cloudHeight + _295))) > 0.0;
                }
                else
                {
                    _317 = false;
                }
                if (_317)
                {
                    _352 = 0.0;
                    _353 = false;
                    break;
                }
                _352 = (-_301) / (sqrt(_307) + _292);
                _353 = true;
                break;
            }
            bool _324 = cloudHeight > _286;
            bool _328;
            if (_324)
            {
                _328 = _235 >= 0.0;
            }
            else
            {
                _328 = false;
            }
            if (_328)
            {
                _352 = 0.0;
                _353 = false;
                break;
            }
            float _337;
            if (_324)
            {
                _337 = _297 / (sqrt(_306) - _292);
            }
            else
            {
                _337 = 0.0;
            }
            bool _341;
            if (_257)
            {
                _341 = _307 > 0.0;
            }
            else
            {
                _341 = false;
            }
            float _350;
            if (_341)
            {
                _350 = _301 / (sqrt(_307) - _292);
            }
            else
            {
                _350 = sqrt(_306) - _292;
            }
            _352 = _337;
            _353 = _350 > _337;
            break;
        } while(false);
        if (!_353)
        {
            _224 = _223;
            _227 = _226;
            _229 = _228;
            continue;
        }
        vec2 _358 = _183.xz * _352;
        float _802;
        do
        {
            if (_352 <= 70.0)
            {
                _802 = 0.0;
                break;
            }
            float _364 = _352 * 0.00179999996908009052276611328125;
            float _368 = clamp(_352 / max(abs(_298), 0.00999999977648258209228515625), 1.0, 10.0);
            vec2 _372 = _358 / vec2(max(length(_358), 0.001000000047497451305389404296875));
            float _380 = smoothstep(2.0, 5.0, (_364 * sqrt(_368)) / (0.0078125 / cloudMaps[_267].z));
            float _383 = _358.x;
            float _387 = _358.y;
            vec4 _393 = sin(((cloudWeather[0] * _383) + (cloudWeather[1] * _387)) + cloudWeather[2]);
            int _411 = _267 * 8;
            float _415 = (dot(_393, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _383) + (cloudWeather[4] * _387)) + cloudWeather[5]) + (_393.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_411 + 1].w;
            float _582;
            if (_380 < 1.0)
            {
                vec2 _420 = _372 * (_364 * _368);
                vec2 _425 = vec2(-_372.y, _372.x) * _364;
                vec2 _426 = _420 * 0.375;
                vec2 _428 = _425 * 0.125;
                vec2 _429 = (_358 + _426) + _428;
                bool _434 = _267 < 2;
                vec4 _442;
                if (_434)
                {
                    _442 = cloudWays;
                }
                else
                {
                    _442 = cloudMoreWays;
                }
                bool _444 = (_267 - 2 * (_267 / 2)) == 0;
                vec2 _450;
                if (_444)
                {
                    _450 = _442.xy;
                }
                else
                {
                    _450 = _442.zw;
                }
                vec4 _180 = textureLod(texture0, cloudMaps[_267].xy + (vec2(dot(_429, _450) * cloudMaps[_267].w, dot(_429, vec2(-_450.y, _450.x))) * cloudMaps[_267].z), 0.0);
                uint _465 = uint(_267);
                vec2 _472 = (_358 - _426) - _428;
                vec4 _482;
                if (_434)
                {
                    _482 = cloudWays;
                }
                else
                {
                    _482 = cloudMoreWays;
                }
                vec2 _488;
                if (_444)
                {
                    _488 = _482.xy;
                }
                else
                {
                    _488 = _482.zw;
                }
                vec4 _179 = textureLod(texture0, cloudMaps[_267].xy + (vec2(dot(_472, _488) * cloudMaps[_267].w, dot(_472, vec2(-_488.y, _488.x))) * cloudMaps[_267].z), 0.0);
                vec2 _507 = _420 * 0.125;
                vec2 _509 = _425 * 0.375;
                vec2 _510 = (_358 + _507) - _509;
                vec4 _520;
                if (_434)
                {
                    _520 = cloudWays;
                }
                else
                {
                    _520 = cloudMoreWays;
                }
                vec2 _526;
                if (_444)
                {
                    _526 = _520.xy;
                }
                else
                {
                    _526 = _520.zw;
                }
                vec4 _178 = textureLod(texture0, cloudMaps[_267].xy + (vec2(dot(_510, _526) * cloudMaps[_267].w, dot(_510, vec2(-_526.y, _526.x))) * cloudMaps[_267].z), 0.0);
                vec2 _546 = (_358 - _507) + _509;
                vec4 _556;
                if (_434)
                {
                    _556 = cloudWays;
                }
                else
                {
                    _556 = cloudMoreWays;
                }
                vec2 _562;
                if (_444)
                {
                    _562 = _556.xy;
                }
                else
                {
                    _562 = _556.zw;
                }
                vec4 _177 = textureLod(texture0, cloudMaps[_267].xy + (vec2(dot(_546, _562) * cloudMaps[_267].w, dot(_546, vec2(-_562.y, _562.x))) * cloudMaps[_267].z), 0.0);
                _582 = (((clamp((_180[_465] - 4.0) + _415, 0.0, 1.0) + clamp((_179[_465] - 4.0) + _415, 0.0, 1.0)) + clamp((_178[_465] - 4.0) + _415, 0.0, 1.0)) + clamp((_177[_465] - 4.0) + _415, 0.0, 1.0)) * 0.25;
            }
            else
            {
                _582 = 0.0;
            }
            float _727;
            if (_380 > 0.0)
            {
                vec4 _601;
                if (_267 < 2)
                {
                    _601 = cloudWays;
                }
                else
                {
                    _601 = cloudMoreWays;
                }
                vec2 _609;
                if ((_267 - 2 * (_267 / 2)) == 0)
                {
                    _609 = _601.xy;
                }
                else
                {
                    _609 = _601.zw;
                }
                vec3 _625 = vec3(vec2(cloudSuns[_411 + 5].w, cloudSuns[_411 + 6].w) + (vec2(dot(_358, _609) * cloudMaps[_267].w, dot(_358, vec2(-_609.y, _609.x))) * (cloudMaps[_267].z * 0.125)), 0.0);
                vec3 _628 = fract((_625 * 12.0) + vec3(0.4000000059604644775390625));
                float _630 = _628.z * 64.0;
                float _632 = min(floor(_630), 63.0);
                vec4 _646 = textureLod(texture1, (((vec2(_632 - 8.0 * trunc(_632 / 8.0), floor(_632 * 0.125)) * 66.0) + vec2(1.0)) + (_628.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec3 _655 = fract((_625 * 3.0) + vec3(0.2700000107288360595703125));
                float _657 = _655.z * 64.0;
                float _659 = min(floor(_657), 63.0);
                vec4 _673 = textureLod(texture1, (((vec2(_659 - 8.0 * trunc(_659 / 8.0), floor(_659 * 0.125)) * 66.0) + vec2(1.0)) + (_655.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec3 _683 = fract(_625 + vec3(0.61000001430511474609375));
                float _685 = _683.z * 64.0;
                float _687 = min(floor(_685), 63.0);
                vec4 _701 = textureLod(texture1, (((vec2(_687 - 8.0 * trunc(_687 / 8.0), floor(_687 * 0.125)) * 66.0) + vec2(1.0)) + (_683.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _715 = max(cloudSuns[_411 + 4].w, 0.00999999977648258209228515625);
                _727 = mix(_582, smoothstep(-_715, _715, ((cloudSuns[_411 + 3].w + _415) - 0.5) + ((((((mix(_646.xy, _646.zw, vec2(_630 - _632)).x + (mix(_673.xy, _673.zw, vec2(_657 - _659)).x * 0.800000011920928955078125)) + (mix(_701.xy, _701.zw, vec2(_685 - _687)).x * 0.60000002384185791015625)) * 0.4166666567325592041015625) - 0.5) * _715) * 3.0)), _380);
            }
            else
            {
                _727 = _582;
            }
            vec4 _743;
            if (_267 < 2)
            {
                _743 = cloudWays;
            }
            else
            {
                _743 = cloudMoreWays;
            }
            vec2 _751;
            if ((_267 - 2 * (_267 / 2)) == 0)
            {
                _751 = _743.xy;
            }
            else
            {
                _751 = _743.zw;
            }
            vec3 _770 = fract((vec3(vec2(cloudSuns[_411 + 5].w, cloudSuns[_411 + 6].w) + (vec2(dot(_358, _751) * cloudMaps[_267].w, dot(_358, vec2(-_751.y, _751.x))) * (cloudMaps[_267].z * 0.125)), 0.0) * 39.0) + vec3(0.310000002384185791015625));
            float _772 = _770.z * 64.0;
            float _774 = min(floor(_772), 63.0);
            vec4 _788 = textureLod(texture1, (((vec2(_774 - 8.0 * trunc(_774 / 8.0), floor(_774 * 0.125)) * 66.0) + vec2(1.0)) + (_770.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            _802 = clamp(_727 + ((((mix(_788.xy, _788.zw, vec2(_772 - _774)).x - 0.5) * 2.400000095367431640625) * _727) * (1.0 - _727)), 0.0, 1.0);
            break;
        } while(false);
        vec4 _805;
        vec4 _807;
        vec4 _811;
        vec4 _816;
        vec4 _820;
        vec4 _823;
        vec4 _827;
        int _836;
        float _839;
        vec2 _845;
        bool _846;
        bool _856;
        float _865;
        float _874;
        uint _879;
        float _888;
        float _891;
        bool _892;
        float _1015;
        do
        {
            _805 = cloudSpans[_267];
            _807 = cloudWeather[0];
            float _808 = _358.x;
            _811 = cloudWeather[1];
            float _812 = _358.y;
            _816 = cloudWeather[2];
            vec4 _818 = sin(((_807 * _808) + (_811 * _812)) + _816);
            _820 = cloudWeather[3];
            _823 = cloudWeather[4];
            _827 = cloudWeather[5];
            _836 = _267 * 8;
            _839 = cloudSuns[_836 + 1].w;
            _845 = cloudMaps[_267].xy;
            _846 = _267 < 2;
            vec4 _854;
            if (_846)
            {
                _854 = cloudWays;
            }
            else
            {
                _854 = cloudMoreWays;
            }
            _856 = (_267 - 2 * (_267 / 2)) == 0;
            vec2 _862;
            if (_856)
            {
                _862 = _854.xy;
            }
            else
            {
                _862 = _854.zw;
            }
            _865 = cloudMaps[_267].w;
            _874 = cloudMaps[_267].z;
            vec4 _176 = textureLod(texture0, _845 + (vec2(dot(_358, _862) * _865, dot(_358, vec2(-_862.y, _862.x))) * _874), 0.0);
            _879 = uint(_267);
            _888 = cloudSuns[_836].w;
            float _890 = clamp(((clamp((_176[_879] - 4.0) + ((dot(_818, vec4(0.300000011920928955078125)) + dot(sin((((_820 * _808) + (_823 * _812)) + _827) + (_818.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * _839), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + _888, 0.0, 1.0);
            _891 = smoothstep(70.0, 260.0, _352);
            _892 = _891 > 0.0;
            float _906;
            if (_892)
            {
                _906 = sqrt((-log(1.0 - (0.89999997615814208984375 * _802))) / min((cloudSpans[_267].z * cloudSpans[_267].y) * 0.60000002384185791015625, 20.0));
            }
            else
            {
                _906 = 0.0;
            }
            if (_890 <= 0.0)
            {
                _1015 = _906 * _891;
                break;
            }
            vec4 _921;
            if (_846)
            {
                _921 = cloudWays;
            }
            else
            {
                _921 = cloudMoreWays;
            }
            vec2 _927;
            if (_856)
            {
                _927 = _921.xy;
            }
            else
            {
                _927 = _921.zw;
            }
            vec3 _941 = cloudShapes[_267].xyz + (vec3(dot(_358, _927) * _865, dot(_358, vec2(-_927.y, _927.x)), _805.y * 0.3499999940395355224609375) * cloudShapes[_267].w);
            vec3 _942 = fract(_941);
            float _944 = _942.z * 64.0;
            float _946 = min(floor(_944), 63.0);
            vec4 _960 = textureLod(texture1, (((vec2(_946 - 8.0 * trunc(_946 / 8.0), floor(_946 * 0.125)) * 66.0) + vec2(1.0)) + (_942.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            float _971 = _805.w * clamp(2.0 - (_352 * 0.066666670143604278564453125), 0.0, 1.0);
            float _1003;
            if (_971 > 0.0)
            {
                vec3 _977 = fract(_941 * 5.0);
                float _979 = _977.z * 64.0;
                float _981 = min(floor(_979), 63.0);
                vec4 _995 = textureLod(texture1, (((vec2(_981 - 8.0 * trunc(_981 / 8.0), floor(_981 * 0.125)) * 66.0) + vec2(1.0)) + (_977.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _1003 = mix(_995.xy, _995.zw, vec2(_979 - _981)).y - 0.4000000059604644775390625;
            }
            else
            {
                _1003 = 0.0;
            }
            _1015 = mix(clamp((((mix(_960.xy, _960.zw, vec2(_944 - _946)).x - 1.0) + _890) * 1.5) - (((_1003 * _971) * 0.3499999940395355224609375) * (1.0 - (_890 * 0.60000002384185791015625))), 0.0, 1.0), _906, _891);
            break;
        } while(false);
        if (_1015 <= 0.0)
        {
            _224 = _223;
            _227 = _226;
            _229 = _228;
            continue;
        }
        float _1021 = cloudSpans[_267].z * cloudSpans[_267].y;
        float _1023 = min(_1021 * 0.60000002384185791015625, 20.0);
        float _1214;
        if (_1021 > 5.0)
        {
            vec2 _1037 = _358 + ((sunDirection.xz / vec2(max(length(sunDirection.xz), 0.001000000047497451305389404296875))) * (cloudSpans[_267].y * 0.25));
            float _1213;
            do
            {
                float _1040 = _1037.x;
                float _1042 = _1037.y;
                vec4 _1046 = sin(((_807 * _1040) + (_811 * _1042)) + _816);
                vec4 _1068;
                if (_846)
                {
                    _1068 = cloudWays;
                }
                else
                {
                    _1068 = cloudMoreWays;
                }
                vec2 _1074;
                if (_856)
                {
                    _1074 = _1068.xy;
                }
                else
                {
                    _1074 = _1068.zw;
                }
                vec4 _175 = textureLod(texture0, _845 + (vec2(dot(_1037, _1074) * _865, dot(_1037, vec2(-_1074.y, _1074.x))) * _874), 0.0);
                float _1095 = clamp(((clamp((_175[_879] - 4.0) + ((dot(_1046, vec4(0.300000011920928955078125)) + dot(sin((((_820 * _1040) + (_823 * _1042)) + _827) + (_1046.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * _839), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + _888, 0.0, 1.0);
                float _1104;
                if (_892)
                {
                    _1104 = sqrt((-log(1.0 - (0.89999997615814208984375 * _802))) / _1023);
                }
                else
                {
                    _1104 = 0.0;
                }
                if (_1095 <= 0.0)
                {
                    _1213 = _1104 * _891;
                    break;
                }
                vec4 _1119;
                if (_846)
                {
                    _1119 = cloudWays;
                }
                else
                {
                    _1119 = cloudMoreWays;
                }
                vec2 _1125;
                if (_856)
                {
                    _1125 = _1119.xy;
                }
                else
                {
                    _1125 = _1119.zw;
                }
                vec3 _1139 = cloudShapes[_267].xyz + (vec3(dot(_1037, _1125) * _865, dot(_1037, vec2(-_1125.y, _1125.x)), _805.y * 0.3499999940395355224609375) * cloudShapes[_267].w);
                vec3 _1140 = fract(_1139);
                float _1142 = _1140.z * 64.0;
                float _1144 = min(floor(_1142), 63.0);
                vec4 _1158 = textureLod(texture1, (((vec2(_1144 - 8.0 * trunc(_1144 / 8.0), floor(_1144 * 0.125)) * 66.0) + vec2(1.0)) + (_1140.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _1169 = _805.w * clamp(2.0 - (_352 * 0.066666670143604278564453125), 0.0, 1.0);
                float _1201;
                if (_1169 > 0.0)
                {
                    vec3 _1175 = fract(_1139 * 5.0);
                    float _1177 = _1175.z * 64.0;
                    float _1179 = min(floor(_1177), 63.0);
                    vec4 _1193 = textureLod(texture1, (((vec2(_1179 - 8.0 * trunc(_1179 / 8.0), floor(_1179 * 0.125)) * 66.0) + vec2(1.0)) + (_1175.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    _1201 = mix(_1193.xy, _1193.zw, vec2(_1177 - _1179)).y - 0.4000000059604644775390625;
                }
                else
                {
                    _1201 = 0.0;
                }
                _1213 = mix(clamp((((mix(_1158.xy, _1158.zw, vec2(_1142 - _1144)).x - 1.0) + _1095) * 1.5) - (((_1201 * _1169) * 0.3499999940395355224609375) * (1.0 - (_1095 * 0.60000002384185791015625))), 0.0, 1.0), _1104, _891);
                break;
            } while(false);
            _1214 = _1213;
        }
        else
        {
            _1214 = _1015;
        }
        float _1225;
        if (_267 < int(shownShare.z))
        {
            _1225 = smoothstep(shownShare.y * 0.699999988079071044921875, shownShare.y * 0.949999988079071044921875, _352);
        }
        else
        {
            _1225 = 1.0;
        }
        float _1232 = (1.0 - exp((-((_1023 * _1015) * _1015)) / max(abs(_235), 0.300000011920928955078125))) * _1225;
        bool _1244 = _235 >= 0.0;
        float _1254;
        if (_1244)
        {
            _1254 = 0.5 - (0.3499999940395355224609375 * _1015);
        }
        else
        {
            _1254 = 0.60000002384185791015625 + (0.4000000059604644775390625 * _1015);
        }
        float _1263 = clamp(((_291 * sunDirection.y) + (_352 * _188)) / _291, -1.0, 1.0);
        float _1272 = (((float(int(sign(_1263))) * pow(abs(_1263), 0.3333333432674407958984375)) * 0.5) + 0.5) * 7.0;
        int _1274 = min(int(_1272), 6);
        int _1275 = _836 + _1274;
        float _1296 = clamp(_1254, 0.0, 1.0);
        float _1307 = _352 * 1000.0;
        float _1312 = eye.y + ((_285 - cloudHeight) * 1000.0);
        vec3 _1356;
        if (airHides.y > 0.0)
        {
            float _1328 = max((eye.y - airFloor) * airThinning, -4.0);
            float _1331 = max((_1312 - airFloor) * airThinning, -4.0);
            float _1332 = _1331 - _1328;
            float _1346;
            if (abs(_1332) > 0.001000000047497451305389404296875)
            {
                _1346 = (exp(-_1328) - exp(-_1331)) / _1332;
            }
            else
            {
                _1346 = exp(-_1328);
            }
            _1356 = exp((-airHides) * (_1307 * _1346));
        }
        else
        {
            _1356 = vec3(exp((-cloudHaze) * _352));
        }
        vec3 _1392;
        if (fogThickness > 0.0)
        {
            float _1370 = max((eye.y - fogFloor) * fogThinning, -4.0);
            float _1373 = max((_1312 - fogFloor) * fogThinning, -4.0);
            float _1374 = _1373 - _1370;
            float _1388;
            if (abs(_1374) > 0.001000000047497451305389404296875)
            {
                _1388 = (exp(-_1370) - exp(-_1373)) / _1374;
            }
            else
            {
                _1388 = exp(-_1370);
            }
            _1392 = _1356 * exp(((-fogThickness) * _1307) * _1388);
        }
        else
        {
            _1392 = _1356;
        }
        vec3 _1397 = _228.xyz + ((((((mix(cloudSuns[_1275].xyz, cloudSuns[_1275 + 1].xyz, vec3(_1272 - float(_1274))) * dot(_221, vec3(1.0, 0.75, 0.60000002384185791015625) * exp(vec3(1.0, 0.300000011920928955078125, 0.07999999821186065673828125) * (-(((min(_1021 * (0.1599999964237213134765625 + (0.300000011920928955078125 * _888)), 22.0) * _1015) * mix(1.39999997615814208984375, 0.5, clamp(0.5 + ((_1015 - _1214) * 1.2000000476837158203125), 0.0, 1.0))) * (_1244 ? 1.0 : 0.25)))))) * 0.89999997615814208984375) + (mix(cloudBelow, cloudAbove, vec3(0.25 + (0.75 * _1296))) * mix(0.550000011920928955078125, 1.0, _1296))) * _1232) * _223) * _1392);
        vec4 _1398 = vec4(_1397.x, _1397.y, _1397.z, _228.w);
        _1398.w = _228.w + ((_223 * _1232) * dot(_1392, vec3(0.3333333432674407958984375)));
        _224 = _223 * (1.0 - _1232);
        _227 = (_226 > 0.0) ? _226 : _352;
        _229 = _1398;
    }
    if (_228.w < 0.00200000009499490261077880859375)
    {
        discard;
    }
    vec3 _1412 = _228.xyz / vec3(_228.w);
    vec3 _1456;
    if (isUnbounded != 0)
    {
        _1456 = _1412;
    }
    else
    {
        vec3 _1455;
        do
        {
            float _1431 = max(_1412.x, max(_1412.y, _1412.z));
            if (_1431 < 0.7599999904632568359375)
            {
                _1455 = _1412;
                break;
            }
            float _1437 = 1.0 - (0.0576000027358531951904296875 / (_1431 + (-0.519999980926513671875)));
            _1455 = mix(mix(vec3(_1437), (_1412 * _1437) / vec3(_1431), vec3(1.0 / ((0.1500000059604644775390625 * (_1431 - _1437)) + 1.0))), mix(_1412, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1412, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1412)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1456 = _1455;
    }
    float _1490;
    if (_226 > 0.0)
    {
        _1490 = clamp(cloudToDepth.y - (cloudToDepth.x / ((_226 * 1000.0) * max(dot(_183, cloudForward), 0.001000000047497451305389404296875))), 0.0, 1.0);
    }
    else
    {
        _1490 = 1.0;
    }
    finalColor = vec4((max((pow(max(_1456, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _228.w, _228.w) * shownShare.x;
    gl_FragDepth = _1490;
}
