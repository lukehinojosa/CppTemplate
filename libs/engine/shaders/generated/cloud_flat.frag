// Made from cloud_flat.frag.hlsl by tools/build_shaders.py; edit that file instead. 370cb66d30b09c0b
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
    vec3 _191 = normalize(pass_TEXCOORD0);
    float _196 = dot(_191, sunDirection);
    float _197 = min(_196, 0.99940001964569091796875);
    vec3 _229 = vec3((0.00043010161607526242733001708984375 / pow(max(1.9892292022705078125 - (1.98919999599456787109375 * _197), 9.9999997473787516355514526367188e-05), 1.5)) + ((0.02566655538976192474365234375 / pow(max(1.3525984287261962890625 - (1.18760001659393310546875 * _197), 9.9999997473787516355514526367188e-05), 1.5)) * (0.0608999989926815032958984375 + ((1.6521999835968017578125 * _197) * _197))), (0.102192811667919158935546875 / pow(max(1.31337606906890869140625 - (1.1196000576019287109375 * _197), 9.9999997473787516355514526367188e-05), 1.5)) + (0.01720956526696681976318359375 / pow(max(1.05973136425018310546875 - ((-0.488799989223480224609375) * _197), 9.9999997473787516355514526367188e-05), 1.5)), 0.0291106365621089935302734375 / pow(max(1.01157772541046142578125 - (0.215200006961822509765625 * _197), 9.9999997473787516355514526367188e-05), 1.5));
    vec4 _234;
    _234 = vec4(0.0);
    float _232;
    vec4 _235;
    float _231 = 1.0;
    int _236 = 0;
    for (; _236 < 4; _231 = _232, _234 = _235, _236++)
    {
        float _241 = _191.y;
        int _262 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _263 = _241 < 0.0;
        bool _267;
        if (_263)
        {
            _267 = _236 < _262;
        }
        else
        {
            _267 = false;
        }
        int _273;
        if (_267)
        {
            _273 = (_262 - 1) - _236;
        }
        else
        {
            _273 = _236;
        }
        bool _282;
        if (_273 < cloudCount)
        {
            _282 = cloudSpans[_273].z <= 0.0;
        }
        else
        {
            _282 = true;
        }
        if (_282)
        {
            _232 = _231;
            _235 = _234;
            continue;
        }
        float _297;
        float _304;
        float _291 = cloudSpans[_273].x + (cloudSpans[_273].y * 0.4000000059604644775390625);
        float _292 = _291 + 0.001000000047497451305389404296875;
        float _358;
        bool _359;
        do
        {
            _297 = cloudRadius + cloudHeight;
            float _298 = _297 * _241;
            float _301 = 2.0 * cloudRadius;
            float _303 = (cloudHeight - _292) * ((cloudHeight + _292) + _301);
            _304 = cloudHeight - _291;
            float _307 = _304 * ((cloudHeight + _291) + _301);
            float _308 = _298 * _298;
            float _312 = _308 - _303;
            float _313 = _308 - _307;
            if (_312 <= 0.0)
            {
                _358 = 0.0;
                _359 = false;
                break;
            }
            if (cloudHeight < _291)
            {
                bool _323;
                if (_263)
                {
                    _323 = (_308 - (cloudHeight * (cloudHeight + _301))) > 0.0;
                }
                else
                {
                    _323 = false;
                }
                if (_323)
                {
                    _358 = 0.0;
                    _359 = false;
                    break;
                }
                _358 = (-_307) / (sqrt(_313) + _298);
                _359 = true;
                break;
            }
            bool _330 = cloudHeight > _292;
            bool _334;
            if (_330)
            {
                _334 = _241 >= 0.0;
            }
            else
            {
                _334 = false;
            }
            if (_334)
            {
                _358 = 0.0;
                _359 = false;
                break;
            }
            float _343;
            if (_330)
            {
                _343 = _303 / (sqrt(_312) - _298);
            }
            else
            {
                _343 = 0.0;
            }
            bool _347;
            if (_263)
            {
                _347 = _313 > 0.0;
            }
            else
            {
                _347 = false;
            }
            float _356;
            if (_347)
            {
                _356 = _307 / (sqrt(_313) - _298);
            }
            else
            {
                _356 = sqrt(_312) - _298;
            }
            _358 = _343;
            _359 = _356 > _343;
            break;
        } while(false);
        if (!_359)
        {
            _232 = _231;
            _235 = _234;
            continue;
        }
        vec2 _364 = _191.xz * _358;
        float _808;
        do
        {
            if (_358 <= 70.0)
            {
                _808 = 0.0;
                break;
            }
            float _370 = _358 * 0.00179999996908009052276611328125;
            float _374 = clamp(_358 / max(abs(_304), 0.00999999977648258209228515625), 1.0, 10.0);
            vec2 _378 = _364 / vec2(max(length(_364), 0.001000000047497451305389404296875));
            float _386 = smoothstep(2.0, 5.0, (_370 * sqrt(_374)) / (0.0078125 / cloudMaps[_273].z));
            float _389 = _364.x;
            float _393 = _364.y;
            vec4 _399 = sin(((cloudWeather[0] * _389) + (cloudWeather[1] * _393)) + cloudWeather[2]);
            int _417 = _273 * 8;
            float _421 = (dot(_399, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _389) + (cloudWeather[4] * _393)) + cloudWeather[5]) + (_399.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_417 + 1].w;
            float _588;
            if (_386 < 1.0)
            {
                vec2 _426 = _378 * (_370 * _374);
                vec2 _431 = vec2(-_378.y, _378.x) * _370;
                vec2 _432 = _426 * 0.375;
                vec2 _434 = _431 * 0.125;
                vec2 _435 = (_364 + _432) + _434;
                bool _440 = _273 < 2;
                vec4 _448;
                if (_440)
                {
                    _448 = cloudWays;
                }
                else
                {
                    _448 = cloudMoreWays;
                }
                bool _450 = (_273 - 2 * (_273 / 2)) == 0;
                vec2 _456;
                if (_450)
                {
                    _456 = _448.xy;
                }
                else
                {
                    _456 = _448.zw;
                }
                vec4 _188 = textureLod(texture0, cloudMaps[_273].xy + (vec2(dot(_435, _456) * cloudMaps[_273].w, dot(_435, vec2(-_456.y, _456.x))) * cloudMaps[_273].z), 0.0);
                uint _471 = uint(_273);
                vec2 _478 = (_364 - _432) - _434;
                vec4 _488;
                if (_440)
                {
                    _488 = cloudWays;
                }
                else
                {
                    _488 = cloudMoreWays;
                }
                vec2 _494;
                if (_450)
                {
                    _494 = _488.xy;
                }
                else
                {
                    _494 = _488.zw;
                }
                vec4 _187 = textureLod(texture0, cloudMaps[_273].xy + (vec2(dot(_478, _494) * cloudMaps[_273].w, dot(_478, vec2(-_494.y, _494.x))) * cloudMaps[_273].z), 0.0);
                vec2 _513 = _426 * 0.125;
                vec2 _515 = _431 * 0.375;
                vec2 _516 = (_364 + _513) - _515;
                vec4 _526;
                if (_440)
                {
                    _526 = cloudWays;
                }
                else
                {
                    _526 = cloudMoreWays;
                }
                vec2 _532;
                if (_450)
                {
                    _532 = _526.xy;
                }
                else
                {
                    _532 = _526.zw;
                }
                vec4 _186 = textureLod(texture0, cloudMaps[_273].xy + (vec2(dot(_516, _532) * cloudMaps[_273].w, dot(_516, vec2(-_532.y, _532.x))) * cloudMaps[_273].z), 0.0);
                vec2 _552 = (_364 - _513) + _515;
                vec4 _562;
                if (_440)
                {
                    _562 = cloudWays;
                }
                else
                {
                    _562 = cloudMoreWays;
                }
                vec2 _568;
                if (_450)
                {
                    _568 = _562.xy;
                }
                else
                {
                    _568 = _562.zw;
                }
                vec4 _185 = textureLod(texture0, cloudMaps[_273].xy + (vec2(dot(_552, _568) * cloudMaps[_273].w, dot(_552, vec2(-_568.y, _568.x))) * cloudMaps[_273].z), 0.0);
                _588 = (((clamp((_188[_471] - 4.0) + _421, 0.0, 1.0) + clamp((_187[_471] - 4.0) + _421, 0.0, 1.0)) + clamp((_186[_471] - 4.0) + _421, 0.0, 1.0)) + clamp((_185[_471] - 4.0) + _421, 0.0, 1.0)) * 0.25;
            }
            else
            {
                _588 = 0.0;
            }
            float _733;
            if (_386 > 0.0)
            {
                vec4 _607;
                if (_273 < 2)
                {
                    _607 = cloudWays;
                }
                else
                {
                    _607 = cloudMoreWays;
                }
                vec2 _615;
                if ((_273 - 2 * (_273 / 2)) == 0)
                {
                    _615 = _607.xy;
                }
                else
                {
                    _615 = _607.zw;
                }
                vec3 _631 = vec3(vec2(cloudSuns[_417 + 5].w, cloudSuns[_417 + 6].w) + (vec2(dot(_364, _615) * cloudMaps[_273].w, dot(_364, vec2(-_615.y, _615.x))) * (cloudMaps[_273].z * 0.125)), 0.0);
                vec3 _634 = fract((_631 * 12.0) + vec3(0.4000000059604644775390625));
                float _636 = _634.z * 64.0;
                float _638 = min(floor(_636), 63.0);
                vec4 _652 = textureLod(texture1, (((vec2(_638 - 8.0 * trunc(_638 / 8.0), floor(_638 * 0.125)) * 66.0) + vec2(1.0)) + (_634.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec3 _661 = fract((_631 * 3.0) + vec3(0.2700000107288360595703125));
                float _663 = _661.z * 64.0;
                float _665 = min(floor(_663), 63.0);
                vec4 _679 = textureLod(texture1, (((vec2(_665 - 8.0 * trunc(_665 / 8.0), floor(_665 * 0.125)) * 66.0) + vec2(1.0)) + (_661.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec3 _689 = fract(_631 + vec3(0.61000001430511474609375));
                float _691 = _689.z * 64.0;
                float _693 = min(floor(_691), 63.0);
                vec4 _707 = textureLod(texture1, (((vec2(_693 - 8.0 * trunc(_693 / 8.0), floor(_693 * 0.125)) * 66.0) + vec2(1.0)) + (_689.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _721 = max(cloudSuns[_417 + 4].w, 0.00999999977648258209228515625);
                _733 = mix(_588, smoothstep(-_721, _721, ((cloudSuns[_417 + 3].w + _421) - 0.5) + ((((((mix(_652.xy, _652.zw, vec2(_636 - _638)).x + (mix(_679.xy, _679.zw, vec2(_663 - _665)).x * 0.800000011920928955078125)) + (mix(_707.xy, _707.zw, vec2(_691 - _693)).x * 0.60000002384185791015625)) * 0.4166666567325592041015625) - 0.5) * _721) * 3.0)), _386);
            }
            else
            {
                _733 = _588;
            }
            vec4 _749;
            if (_273 < 2)
            {
                _749 = cloudWays;
            }
            else
            {
                _749 = cloudMoreWays;
            }
            vec2 _757;
            if ((_273 - 2 * (_273 / 2)) == 0)
            {
                _757 = _749.xy;
            }
            else
            {
                _757 = _749.zw;
            }
            vec3 _776 = fract((vec3(vec2(cloudSuns[_417 + 5].w, cloudSuns[_417 + 6].w) + (vec2(dot(_364, _757) * cloudMaps[_273].w, dot(_364, vec2(-_757.y, _757.x))) * (cloudMaps[_273].z * 0.125)), 0.0) * 39.0) + vec3(0.310000002384185791015625));
            float _778 = _776.z * 64.0;
            float _780 = min(floor(_778), 63.0);
            vec4 _794 = textureLod(texture1, (((vec2(_780 - 8.0 * trunc(_780 / 8.0), floor(_780 * 0.125)) * 66.0) + vec2(1.0)) + (_776.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            _808 = clamp(_733 + ((((mix(_794.xy, _794.zw, vec2(_778 - _780)).x - 0.5) * 2.400000095367431640625) * _733) * (1.0 - _733)), 0.0, 1.0);
            break;
        } while(false);
        vec4 _811;
        vec4 _813;
        vec4 _817;
        vec4 _822;
        vec4 _826;
        vec4 _829;
        vec4 _833;
        int _842;
        float _845;
        vec2 _851;
        bool _852;
        bool _862;
        float _871;
        float _880;
        uint _885;
        float _894;
        float _897;
        bool _898;
        float _1025;
        do
        {
            _811 = cloudSpans[_273];
            _813 = cloudWeather[0];
            float _814 = _364.x;
            _817 = cloudWeather[1];
            float _818 = _364.y;
            _822 = cloudWeather[2];
            vec4 _824 = sin(((_813 * _814) + (_817 * _818)) + _822);
            _826 = cloudWeather[3];
            _829 = cloudWeather[4];
            _833 = cloudWeather[5];
            _842 = _273 * 8;
            _845 = cloudSuns[_842 + 1].w;
            _851 = cloudMaps[_273].xy;
            _852 = _273 < 2;
            vec4 _860;
            if (_852)
            {
                _860 = cloudWays;
            }
            else
            {
                _860 = cloudMoreWays;
            }
            _862 = (_273 - 2 * (_273 / 2)) == 0;
            vec2 _868;
            if (_862)
            {
                _868 = _860.xy;
            }
            else
            {
                _868 = _860.zw;
            }
            _871 = cloudMaps[_273].w;
            _880 = cloudMaps[_273].z;
            vec4 _184 = textureLod(texture0, _851 + (vec2(dot(_364, _868) * _871, dot(_364, vec2(-_868.y, _868.x))) * _880), 0.0);
            _885 = uint(_273);
            _894 = cloudSuns[_842].w;
            float _896 = clamp(((clamp((_184[_885] - 4.0) + ((dot(_824, vec4(0.300000011920928955078125)) + dot(sin((((_826 * _814) + (_829 * _818)) + _833) + (_824.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * _845), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + _894, 0.0, 1.0);
            _897 = smoothstep(70.0, 260.0, _358);
            _898 = _897 > 0.0;
            float _912;
            if (_898)
            {
                _912 = sqrt((-log(1.0 - (0.89999997615814208984375 * _808))) / min((cloudSpans[_273].z * cloudSpans[_273].y) * 0.60000002384185791015625, 20.0));
            }
            else
            {
                _912 = 0.0;
            }
            if (_896 <= 0.0)
            {
                _1025 = _912 * _897;
                break;
            }
            vec4 _924;
            if (_852)
            {
                _924 = cloudWays;
            }
            else
            {
                _924 = cloudMoreWays;
            }
            vec2 _930;
            if (_862)
            {
                _930 = _924.xy;
            }
            else
            {
                _930 = _924.zw;
            }
            vec3 _944 = vec3(dot(_364, _930) * _871, dot(_364, vec2(-_930.y, _930.x)), _811.y * 0.3499999940395355224609375) * cloudShapes[_273].w;
            vec3 _951 = cloudShapes[_273].xyz + vec3(dot(_944, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_944, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_944, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
            vec3 _952 = fract(_951);
            float _954 = _952.z * 64.0;
            float _956 = min(floor(_954), 63.0);
            vec4 _970 = textureLod(texture1, (((vec2(_956 - 8.0 * trunc(_956 / 8.0), floor(_956 * 0.125)) * 66.0) + vec2(1.0)) + (_952.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            float _981 = _811.w * clamp(2.0 - (_358 * 0.066666670143604278564453125), 0.0, 1.0);
            float _1013;
            if (_981 > 0.0)
            {
                vec3 _987 = fract(_951 * 5.0);
                float _989 = _987.z * 64.0;
                float _991 = min(floor(_989), 63.0);
                vec4 _1005 = textureLod(texture1, (((vec2(_991 - 8.0 * trunc(_991 / 8.0), floor(_991 * 0.125)) * 66.0) + vec2(1.0)) + (_987.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _1013 = 0.60000002384185791015625 - mix(_1005.xy, _1005.zw, vec2(_989 - _991)).y;
            }
            else
            {
                _1013 = 0.0;
            }
            _1025 = mix(clamp((((mix(_970.xy, _970.zw, vec2(_954 - _956)).x - 1.0) + _896) * 1.5) - (((_1013 * _981) * 0.3499999940395355224609375) * (1.0 - (_896 * 0.60000002384185791015625))), 0.0, 1.0), _912, _897);
            break;
        } while(false);
        if (_1025 <= 0.0)
        {
            _232 = _231;
            _235 = _234;
            continue;
        }
        float _1031 = cloudSpans[_273].z * cloudSpans[_273].y;
        float _1033 = min(_1031 * 0.60000002384185791015625, 20.0);
        float _1228;
        if (_1031 > 5.0)
        {
            vec2 _1047 = _364 + ((sunDirection.xz / vec2(max(length(sunDirection.xz), 0.001000000047497451305389404296875))) * (cloudSpans[_273].y * 0.25));
            float _1227;
            do
            {
                float _1050 = _1047.x;
                float _1052 = _1047.y;
                vec4 _1056 = sin(((_813 * _1050) + (_817 * _1052)) + _822);
                vec4 _1078;
                if (_852)
                {
                    _1078 = cloudWays;
                }
                else
                {
                    _1078 = cloudMoreWays;
                }
                vec2 _1084;
                if (_862)
                {
                    _1084 = _1078.xy;
                }
                else
                {
                    _1084 = _1078.zw;
                }
                vec4 _183 = textureLod(texture0, _851 + (vec2(dot(_1047, _1084) * _871, dot(_1047, vec2(-_1084.y, _1084.x))) * _880), 0.0);
                float _1105 = clamp(((clamp((_183[_885] - 4.0) + ((dot(_1056, vec4(0.300000011920928955078125)) + dot(sin((((_826 * _1050) + (_829 * _1052)) + _833) + (_1056.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * _845), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + _894, 0.0, 1.0);
                float _1114;
                if (_898)
                {
                    _1114 = sqrt((-log(1.0 - (0.89999997615814208984375 * _808))) / _1033);
                }
                else
                {
                    _1114 = 0.0;
                }
                if (_1105 <= 0.0)
                {
                    _1227 = _1114 * _897;
                    break;
                }
                vec4 _1126;
                if (_852)
                {
                    _1126 = cloudWays;
                }
                else
                {
                    _1126 = cloudMoreWays;
                }
                vec2 _1132;
                if (_862)
                {
                    _1132 = _1126.xy;
                }
                else
                {
                    _1132 = _1126.zw;
                }
                vec3 _1146 = vec3(dot(_1047, _1132) * _871, dot(_1047, vec2(-_1132.y, _1132.x)), _811.y * 0.3499999940395355224609375) * cloudShapes[_273].w;
                vec3 _1153 = cloudShapes[_273].xyz + vec3(dot(_1146, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_1146, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_1146, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
                vec3 _1154 = fract(_1153);
                float _1156 = _1154.z * 64.0;
                float _1158 = min(floor(_1156), 63.0);
                vec4 _1172 = textureLod(texture1, (((vec2(_1158 - 8.0 * trunc(_1158 / 8.0), floor(_1158 * 0.125)) * 66.0) + vec2(1.0)) + (_1154.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _1183 = _811.w * clamp(2.0 - (_358 * 0.066666670143604278564453125), 0.0, 1.0);
                float _1215;
                if (_1183 > 0.0)
                {
                    vec3 _1189 = fract(_1153 * 5.0);
                    float _1191 = _1189.z * 64.0;
                    float _1193 = min(floor(_1191), 63.0);
                    vec4 _1207 = textureLod(texture1, (((vec2(_1193 - 8.0 * trunc(_1193 / 8.0), floor(_1193 * 0.125)) * 66.0) + vec2(1.0)) + (_1189.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    _1215 = 0.60000002384185791015625 - mix(_1207.xy, _1207.zw, vec2(_1191 - _1193)).y;
                }
                else
                {
                    _1215 = 0.0;
                }
                _1227 = mix(clamp((((mix(_1172.xy, _1172.zw, vec2(_1156 - _1158)).x - 1.0) + _1105) * 1.5) - (((_1215 * _1183) * 0.3499999940395355224609375) * (1.0 - (_1105 * 0.60000002384185791015625))), 0.0, 1.0), _1114, _897);
                break;
            } while(false);
            _1228 = _1227;
        }
        else
        {
            _1228 = _1025;
        }
        float _1239;
        if (_273 < int(shownShare.z))
        {
            _1239 = smoothstep(shownShare.y * 0.699999988079071044921875, shownShare.y * 0.949999988079071044921875, _358);
        }
        else
        {
            _1239 = 1.0;
        }
        float _1246 = (1.0 - exp((-((_1033 * _1025) * _1025)) / max(abs(_241), 0.300000011920928955078125))) * _1239;
        bool _1258 = _241 >= 0.0;
        float _1268;
        if (_1258)
        {
            _1268 = 0.5 - (0.3499999940395355224609375 * _1025);
        }
        else
        {
            _1268 = 0.60000002384185791015625 + (0.4000000059604644775390625 * _1025);
        }
        float _1275 = clamp(((_297 * sunDirection.y) + (_358 * _196)) / _297, -1.0, 1.0);
        float _1284 = (((float(int(sign(_1275))) * pow(abs(_1275), 0.3333333432674407958984375)) * 0.5) + 0.5) * 7.0;
        int _1286 = min(int(_1284), 6);
        int _1287 = _842 + _1286;
        float _1318 = _358 * 1000.0;
        float _1323 = eye.y + ((_291 - cloudHeight) * 1000.0);
        vec3 _1367;
        if (airHides.y > 0.0)
        {
            float _1339 = max((eye.y - airFloor) * airThinning, -4.0);
            float _1342 = max((_1323 - airFloor) * airThinning, -4.0);
            float _1343 = _1342 - _1339;
            float _1357;
            if (abs(_1343) > 0.001000000047497451305389404296875)
            {
                _1357 = (exp(-_1339) - exp(-_1342)) / _1343;
            }
            else
            {
                _1357 = exp(-_1339);
            }
            _1367 = exp((-airHides) * (_1318 * _1357));
        }
        else
        {
            _1367 = vec3(exp((-cloudHaze) * _358));
        }
        vec3 _1403;
        if (fogThickness > 0.0)
        {
            float _1381 = max((eye.y - fogFloor) * fogThinning, -4.0);
            float _1384 = max((_1323 - fogFloor) * fogThinning, -4.0);
            float _1385 = _1384 - _1381;
            float _1399;
            if (abs(_1385) > 0.001000000047497451305389404296875)
            {
                _1399 = (exp(-_1381) - exp(-_1384)) / _1385;
            }
            else
            {
                _1399 = exp(-_1381);
            }
            _1403 = _1367 * exp(((-fogThickness) * _1318) * _1399);
        }
        else
        {
            _1403 = _1367;
        }
        vec3 _1408 = _234.xyz + (((((mix(cloudSuns[_1287].xyz, cloudSuns[_1287 + 1].xyz, vec3(_1284 - float(_1286))) * dot(_229, exp(vec3(1.0, 0.19689999520778656005859375, 0.01400000043213367462158203125) * (-(((min(_1031 * (0.1599999964237213134765625 + (0.300000011920928955078125 * _894)), 22.0) * _1025) * mix(1.39999997615814208984375, 0.5, clamp(0.5 + ((_1025 - _1228) * 1.2000000476837158203125), 0.0, 1.0))) * (_1258 ? 1.0 : 0.25)))))) + mix(cloudBelow, cloudAbove, vec3(clamp((0.2800000011920928955078125 + (0.550000011920928955078125 * clamp(_1268, 0.0, 1.0))) + (0.300000011920928955078125 * _241), 0.0, 1.0)))) * _1246) * _231) * _1403);
        vec4 _1409 = vec4(_1408.x, _1408.y, _1408.z, _234.w);
        _1409.w = _234.w + ((_231 * _1246) * dot(_1403, vec3(0.3333333432674407958984375)));
        _232 = _231 * (1.0 - _1246);
        _235 = _1409;
    }
    if (_234.w < 0.00200000009499490261077880859375)
    {
        discard;
    }
    vec3 _1423 = _234.xyz / vec3(_234.w);
    vec3 _1467;
    if (isUnbounded != 0)
    {
        _1467 = _1423;
    }
    else
    {
        vec3 _1466;
        do
        {
            float _1442 = max(_1423.x, max(_1423.y, _1423.z));
            if (_1442 < 0.7599999904632568359375)
            {
                _1466 = _1423;
                break;
            }
            float _1448 = 1.0 - (0.0576000027358531951904296875 / (_1442 + (-0.519999980926513671875)));
            _1466 = mix(mix(vec3(_1448), (_1423 * _1448) / vec3(_1442), vec3(1.0 / ((0.1500000059604644775390625 * (_1442 - _1448)) + 1.0))), mix(_1423, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1423, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1423)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1467 = _1466;
    }
    finalColor = vec4((max((pow(max(_1467, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _234.w, _234.w) * shownShare.x;
}
