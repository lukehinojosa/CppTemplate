// Made from cloud_flat.frag.hlsl by tools/build_shaders.py; edit that file instead. 1e07958d4ad30fa9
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
    vec3 _192 = normalize(pass_TEXCOORD0);
    float _197 = dot(_192, sunDirection);
    float _198 = min(_197, 0.99940001964569091796875);
    vec3 _230 = vec3((0.00043010161607526242733001708984375 / pow(max(1.9892292022705078125 - (1.98919999599456787109375 * _198), 9.9999997473787516355514526367188e-05), 1.5)) + ((0.02566655538976192474365234375 / pow(max(1.3525984287261962890625 - (1.18760001659393310546875 * _198), 9.9999997473787516355514526367188e-05), 1.5)) * (0.0608999989926815032958984375 + ((1.6521999835968017578125 * _198) * _198))), (0.102192811667919158935546875 / pow(max(1.31337606906890869140625 - (1.1196000576019287109375 * _198), 9.9999997473787516355514526367188e-05), 1.5)) + (0.01720956526696681976318359375 / pow(max(1.05973136425018310546875 - ((-0.488799989223480224609375) * _198), 9.9999997473787516355514526367188e-05), 1.5)), 0.0291106365621089935302734375 / pow(max(1.01157772541046142578125 - (0.215200006961822509765625 * _198), 9.9999997473787516355514526367188e-05), 1.5));
    vec4 _235;
    _235 = vec4(0.0);
    float _233;
    vec4 _236;
    float _232 = 1.0;
    int _237 = 0;
    for (; _237 < 4; _232 = _233, _235 = _236, _237++)
    {
        float _242 = _192.y;
        int _263 = ((int(cloudSpans[0].x <= cloudHeight) + int(cloudSpans[1].x <= cloudHeight)) + int(cloudSpans[2].x <= cloudHeight)) + int(cloudSpans[3].x <= cloudHeight);
        bool _264 = _242 < 0.0;
        bool _268;
        if (_264)
        {
            _268 = _237 < _263;
        }
        else
        {
            _268 = false;
        }
        int _274;
        if (_268)
        {
            _274 = (_263 - 1) - _237;
        }
        else
        {
            _274 = _237;
        }
        bool _283;
        if (_274 < cloudCount)
        {
            _283 = cloudSpans[_274].z <= 0.0;
        }
        else
        {
            _283 = true;
        }
        if (_283)
        {
            _233 = _232;
            _236 = _235;
            continue;
        }
        float _298;
        float _305;
        float _292 = cloudSpans[_274].x + (cloudSpans[_274].y * 0.4000000059604644775390625);
        float _293 = _292 + 0.001000000047497451305389404296875;
        float _359;
        bool _360;
        do
        {
            _298 = cloudRadius + cloudHeight;
            float _299 = _298 * _242;
            float _302 = 2.0 * cloudRadius;
            float _304 = (cloudHeight - _293) * ((cloudHeight + _293) + _302);
            _305 = cloudHeight - _292;
            float _308 = _305 * ((cloudHeight + _292) + _302);
            float _309 = _299 * _299;
            float _313 = _309 - _304;
            float _314 = _309 - _308;
            if (_313 <= 0.0)
            {
                _359 = 0.0;
                _360 = false;
                break;
            }
            if (cloudHeight < _292)
            {
                bool _324;
                if (_264)
                {
                    _324 = (_309 - (cloudHeight * (cloudHeight + _302))) > 0.0;
                }
                else
                {
                    _324 = false;
                }
                if (_324)
                {
                    _359 = 0.0;
                    _360 = false;
                    break;
                }
                _359 = (-_308) / (sqrt(_314) + _299);
                _360 = true;
                break;
            }
            bool _331 = cloudHeight > _293;
            bool _335;
            if (_331)
            {
                _335 = _242 >= 0.0;
            }
            else
            {
                _335 = false;
            }
            if (_335)
            {
                _359 = 0.0;
                _360 = false;
                break;
            }
            float _344;
            if (_331)
            {
                _344 = _304 / (sqrt(_313) - _299);
            }
            else
            {
                _344 = 0.0;
            }
            bool _348;
            if (_264)
            {
                _348 = _314 > 0.0;
            }
            else
            {
                _348 = false;
            }
            float _357;
            if (_348)
            {
                _357 = _308 / (sqrt(_314) - _299);
            }
            else
            {
                _357 = sqrt(_313) - _299;
            }
            _359 = _344;
            _360 = _357 > _344;
            break;
        } while(false);
        if (!_360)
        {
            _233 = _232;
            _236 = _235;
            continue;
        }
        vec2 _365 = _192.xz * _359;
        float _809;
        do
        {
            if (_359 <= 70.0)
            {
                _809 = 0.0;
                break;
            }
            float _371 = _359 * 0.00179999996908009052276611328125;
            float _375 = clamp(_359 / max(abs(_305), 0.00999999977648258209228515625), 1.0, 10.0);
            vec2 _379 = _365 / vec2(max(length(_365), 0.001000000047497451305389404296875));
            float _387 = smoothstep(2.0, 5.0, (_371 * sqrt(_375)) / (0.0078125 / cloudMaps[_274].z));
            float _390 = _365.x;
            float _394 = _365.y;
            vec4 _400 = sin(((cloudWeather[0] * _390) + (cloudWeather[1] * _394)) + cloudWeather[2]);
            int _418 = _274 * 8;
            float _422 = (dot(_400, vec4(0.300000011920928955078125)) + dot(sin((((cloudWeather[3] * _390) + (cloudWeather[4] * _394)) + cloudWeather[5]) + (_400.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * cloudSuns[_418 + 1].w;
            float _589;
            if (_387 < 1.0)
            {
                vec2 _427 = _379 * (_371 * _375);
                vec2 _432 = vec2(-_379.y, _379.x) * _371;
                vec2 _433 = _427 * 0.375;
                vec2 _435 = _432 * 0.125;
                vec2 _436 = (_365 + _433) + _435;
                bool _441 = _274 < 2;
                vec4 _449;
                if (_441)
                {
                    _449 = cloudWays;
                }
                else
                {
                    _449 = cloudMoreWays;
                }
                bool _451 = (_274 - 2 * (_274 / 2)) == 0;
                vec2 _457;
                if (_451)
                {
                    _457 = _449.xy;
                }
                else
                {
                    _457 = _449.zw;
                }
                vec4 _189 = textureLod(texture0, cloudMaps[_274].xy + (vec2(dot(_436, _457) * cloudMaps[_274].w, dot(_436, vec2(-_457.y, _457.x))) * cloudMaps[_274].z), 0.0);
                uint _472 = uint(_274);
                vec2 _479 = (_365 - _433) - _435;
                vec4 _489;
                if (_441)
                {
                    _489 = cloudWays;
                }
                else
                {
                    _489 = cloudMoreWays;
                }
                vec2 _495;
                if (_451)
                {
                    _495 = _489.xy;
                }
                else
                {
                    _495 = _489.zw;
                }
                vec4 _188 = textureLod(texture0, cloudMaps[_274].xy + (vec2(dot(_479, _495) * cloudMaps[_274].w, dot(_479, vec2(-_495.y, _495.x))) * cloudMaps[_274].z), 0.0);
                vec2 _514 = _427 * 0.125;
                vec2 _516 = _432 * 0.375;
                vec2 _517 = (_365 + _514) - _516;
                vec4 _527;
                if (_441)
                {
                    _527 = cloudWays;
                }
                else
                {
                    _527 = cloudMoreWays;
                }
                vec2 _533;
                if (_451)
                {
                    _533 = _527.xy;
                }
                else
                {
                    _533 = _527.zw;
                }
                vec4 _187 = textureLod(texture0, cloudMaps[_274].xy + (vec2(dot(_517, _533) * cloudMaps[_274].w, dot(_517, vec2(-_533.y, _533.x))) * cloudMaps[_274].z), 0.0);
                vec2 _553 = (_365 - _514) + _516;
                vec4 _563;
                if (_441)
                {
                    _563 = cloudWays;
                }
                else
                {
                    _563 = cloudMoreWays;
                }
                vec2 _569;
                if (_451)
                {
                    _569 = _563.xy;
                }
                else
                {
                    _569 = _563.zw;
                }
                vec4 _186 = textureLod(texture0, cloudMaps[_274].xy + (vec2(dot(_553, _569) * cloudMaps[_274].w, dot(_553, vec2(-_569.y, _569.x))) * cloudMaps[_274].z), 0.0);
                _589 = (((clamp((_189[_472] - 4.0) + _422, 0.0, 1.0) + clamp((_188[_472] - 4.0) + _422, 0.0, 1.0)) + clamp((_187[_472] - 4.0) + _422, 0.0, 1.0)) + clamp((_186[_472] - 4.0) + _422, 0.0, 1.0)) * 0.25;
            }
            else
            {
                _589 = 0.0;
            }
            float _734;
            if (_387 > 0.0)
            {
                vec4 _608;
                if (_274 < 2)
                {
                    _608 = cloudWays;
                }
                else
                {
                    _608 = cloudMoreWays;
                }
                vec2 _616;
                if ((_274 - 2 * (_274 / 2)) == 0)
                {
                    _616 = _608.xy;
                }
                else
                {
                    _616 = _608.zw;
                }
                vec3 _632 = vec3(vec2(cloudSuns[_418 + 5].w, cloudSuns[_418 + 6].w) + (vec2(dot(_365, _616) * cloudMaps[_274].w, dot(_365, vec2(-_616.y, _616.x))) * (cloudMaps[_274].z * 0.125)), 0.0);
                vec3 _635 = fract((_632 * 12.0) + vec3(0.4000000059604644775390625));
                float _637 = _635.z * 64.0;
                float _639 = min(floor(_637), 63.0);
                vec4 _653 = textureLod(texture1, (((vec2(_639 - 8.0 * trunc(_639 / 8.0), floor(_639 * 0.125)) * 66.0) + vec2(1.0)) + (_635.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec3 _662 = fract((_632 * 3.0) + vec3(0.2700000107288360595703125));
                float _664 = _662.z * 64.0;
                float _666 = min(floor(_664), 63.0);
                vec4 _680 = textureLod(texture1, (((vec2(_666 - 8.0 * trunc(_666 / 8.0), floor(_666 * 0.125)) * 66.0) + vec2(1.0)) + (_662.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                vec3 _690 = fract(_632 + vec3(0.61000001430511474609375));
                float _692 = _690.z * 64.0;
                float _694 = min(floor(_692), 63.0);
                vec4 _708 = textureLod(texture1, (((vec2(_694 - 8.0 * trunc(_694 / 8.0), floor(_694 * 0.125)) * 66.0) + vec2(1.0)) + (_690.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _722 = max(cloudSuns[_418 + 4].w, 0.00999999977648258209228515625);
                _734 = mix(_589, smoothstep(-_722, _722, ((cloudSuns[_418 + 3].w + _422) - 0.5) + ((((((mix(_653.xy, _653.zw, vec2(_637 - _639)).x + (mix(_680.xy, _680.zw, vec2(_664 - _666)).x * 0.800000011920928955078125)) + (mix(_708.xy, _708.zw, vec2(_692 - _694)).x * 0.60000002384185791015625)) * 0.4166666567325592041015625) - 0.5) * _722) * 3.0)), _387);
            }
            else
            {
                _734 = _589;
            }
            vec4 _750;
            if (_274 < 2)
            {
                _750 = cloudWays;
            }
            else
            {
                _750 = cloudMoreWays;
            }
            vec2 _758;
            if ((_274 - 2 * (_274 / 2)) == 0)
            {
                _758 = _750.xy;
            }
            else
            {
                _758 = _750.zw;
            }
            vec3 _777 = fract((vec3(vec2(cloudSuns[_418 + 5].w, cloudSuns[_418 + 6].w) + (vec2(dot(_365, _758) * cloudMaps[_274].w, dot(_365, vec2(-_758.y, _758.x))) * (cloudMaps[_274].z * 0.125)), 0.0) * 39.0) + vec3(0.310000002384185791015625));
            float _779 = _777.z * 64.0;
            float _781 = min(floor(_779), 63.0);
            vec4 _795 = textureLod(texture1, (((vec2(_781 - 8.0 * trunc(_781 / 8.0), floor(_781 * 0.125)) * 66.0) + vec2(1.0)) + (_777.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            _809 = clamp(_734 + ((((mix(_795.xy, _795.zw, vec2(_779 - _781)).x - 0.5) * 2.400000095367431640625) * _734) * (1.0 - _734)), 0.0, 1.0);
            break;
        } while(false);
        vec4 _812;
        vec4 _814;
        vec4 _818;
        vec4 _823;
        vec4 _827;
        vec4 _830;
        vec4 _834;
        int _843;
        float _846;
        vec2 _852;
        bool _853;
        bool _863;
        float _872;
        float _881;
        uint _886;
        float _895;
        float _898;
        bool _899;
        float _1026;
        do
        {
            _812 = cloudSpans[_274];
            _814 = cloudWeather[0];
            float _815 = _365.x;
            _818 = cloudWeather[1];
            float _819 = _365.y;
            _823 = cloudWeather[2];
            vec4 _825 = sin(((_814 * _815) + (_818 * _819)) + _823);
            _827 = cloudWeather[3];
            _830 = cloudWeather[4];
            _834 = cloudWeather[5];
            _843 = _274 * 8;
            _846 = cloudSuns[_843 + 1].w;
            _852 = cloudMaps[_274].xy;
            _853 = _274 < 2;
            vec4 _861;
            if (_853)
            {
                _861 = cloudWays;
            }
            else
            {
                _861 = cloudMoreWays;
            }
            _863 = (_274 - 2 * (_274 / 2)) == 0;
            vec2 _869;
            if (_863)
            {
                _869 = _861.xy;
            }
            else
            {
                _869 = _861.zw;
            }
            _872 = cloudMaps[_274].w;
            _881 = cloudMaps[_274].z;
            vec4 _185 = textureLod(texture0, _852 + (vec2(dot(_365, _869) * _872, dot(_365, vec2(-_869.y, _869.x))) * _881), 0.0);
            _886 = uint(_274);
            _895 = cloudSuns[_843].w;
            float _897 = clamp(((clamp((_185[_886] - 4.0) + ((dot(_825, vec4(0.300000011920928955078125)) + dot(sin((((_827 * _815) + (_830 * _819)) + _834) + (_825.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * _846), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + _895, 0.0, 1.0);
            _898 = smoothstep(70.0, 260.0, _359);
            _899 = _898 > 0.0;
            float _913;
            if (_899)
            {
                _913 = sqrt((-log(1.0 - (0.89999997615814208984375 * _809))) / min((cloudSpans[_274].z * cloudSpans[_274].y) * 0.60000002384185791015625, 20.0));
            }
            else
            {
                _913 = 0.0;
            }
            if (_897 <= 0.0)
            {
                _1026 = _913 * _898;
                break;
            }
            vec4 _925;
            if (_853)
            {
                _925 = cloudWays;
            }
            else
            {
                _925 = cloudMoreWays;
            }
            vec2 _931;
            if (_863)
            {
                _931 = _925.xy;
            }
            else
            {
                _931 = _925.zw;
            }
            vec3 _945 = vec3(dot(_365, _931) * _872, dot(_365, vec2(-_931.y, _931.x)), _812.y * 0.3499999940395355224609375) * cloudShapes[_274].w;
            vec3 _952 = cloudShapes[_274].xyz + vec3(dot(_945, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_945, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_945, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
            vec3 _953 = fract(_952);
            float _955 = _953.z * 64.0;
            float _957 = min(floor(_955), 63.0);
            vec4 _971 = textureLod(texture1, (((vec2(_957 - 8.0 * trunc(_957 / 8.0), floor(_957 * 0.125)) * 66.0) + vec2(1.0)) + (_953.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
            float _982 = _812.w * clamp(2.0 - (_359 * 0.066666670143604278564453125), 0.0, 1.0);
            float _1014;
            if (_982 > 0.0)
            {
                vec3 _988 = fract(_952 * 5.0);
                float _990 = _988.z * 64.0;
                float _992 = min(floor(_990), 63.0);
                vec4 _1006 = textureLod(texture1, (((vec2(_992 - 8.0 * trunc(_992 / 8.0), floor(_992 * 0.125)) * 66.0) + vec2(1.0)) + (_988.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                _1014 = 0.60000002384185791015625 - mix(_1006.xy, _1006.zw, vec2(_990 - _992)).y;
            }
            else
            {
                _1014 = 0.0;
            }
            _1026 = mix(clamp((((mix(_971.xy, _971.zw, vec2(_955 - _957)).x - 1.0) + _897) * 1.5) - (((_1014 * _982) * 0.3499999940395355224609375) * (1.0 - (_897 * 0.60000002384185791015625))), 0.0, 1.0), _913, _898);
            break;
        } while(false);
        if (_1026 <= 0.0)
        {
            _233 = _232;
            _236 = _235;
            continue;
        }
        float _1032 = cloudSpans[_274].z * cloudSpans[_274].y;
        float _1034 = min(_1032 * 0.60000002384185791015625, 20.0);
        float _1229;
        if (_1032 > 5.0)
        {
            vec2 _1048 = _365 + ((sunDirection.xz / vec2(max(length(sunDirection.xz), 0.001000000047497451305389404296875))) * (cloudSpans[_274].y * 0.25));
            float _1228;
            do
            {
                float _1051 = _1048.x;
                float _1053 = _1048.y;
                vec4 _1057 = sin(((_814 * _1051) + (_818 * _1053)) + _823);
                vec4 _1079;
                if (_853)
                {
                    _1079 = cloudWays;
                }
                else
                {
                    _1079 = cloudMoreWays;
                }
                vec2 _1085;
                if (_863)
                {
                    _1085 = _1079.xy;
                }
                else
                {
                    _1085 = _1079.zw;
                }
                vec4 _184 = textureLod(texture0, _852 + (vec2(dot(_1048, _1085) * _872, dot(_1048, vec2(-_1085.y, _1085.x))) * _881), 0.0);
                float _1106 = clamp(((clamp((_184[_886] - 4.0) + ((dot(_1057, vec4(0.300000011920928955078125)) + dot(sin((((_827 * _1051) + (_830 * _1053)) + _834) + (_1057.yzwx * 1.10000002384185791015625)), vec4(0.300000011920928955078125))) * _846), 0.0, 1.0) * 1.5) - 0.3499999940395355224609375) + _895, 0.0, 1.0);
                float _1115;
                if (_899)
                {
                    _1115 = sqrt((-log(1.0 - (0.89999997615814208984375 * _809))) / _1034);
                }
                else
                {
                    _1115 = 0.0;
                }
                if (_1106 <= 0.0)
                {
                    _1228 = _1115 * _898;
                    break;
                }
                vec4 _1127;
                if (_853)
                {
                    _1127 = cloudWays;
                }
                else
                {
                    _1127 = cloudMoreWays;
                }
                vec2 _1133;
                if (_863)
                {
                    _1133 = _1127.xy;
                }
                else
                {
                    _1133 = _1127.zw;
                }
                vec3 _1147 = vec3(dot(_1048, _1133) * _872, dot(_1048, vec2(-_1133.y, _1133.x)), _812.y * 0.3499999940395355224609375) * cloudShapes[_274].w;
                vec3 _1154 = cloudShapes[_274].xyz + vec3(dot(_1147, vec3(0.994195401668548583984375, 0.0580856986343860626220703125, -0.090562202036380767822265625)), dot(_1147, vec3(-0.107589296996593475341796875, 0.536749303340911865234375, -0.83685398101806640625)), dot(_1147, vec3(0.0, 0.84174001216888427734375, 0.539883077144622802734375)));
                vec3 _1155 = fract(_1154);
                float _1157 = _1155.z * 64.0;
                float _1159 = min(floor(_1157), 63.0);
                vec4 _1173 = textureLod(texture1, (((vec2(_1159 - 8.0 * trunc(_1159 / 8.0), floor(_1159 * 0.125)) * 66.0) + vec2(1.0)) + (_1155.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                float _1184 = _812.w * clamp(2.0 - (_359 * 0.066666670143604278564453125), 0.0, 1.0);
                float _1216;
                if (_1184 > 0.0)
                {
                    vec3 _1190 = fract(_1154 * 5.0);
                    float _1192 = _1190.z * 64.0;
                    float _1194 = min(floor(_1192), 63.0);
                    vec4 _1208 = textureLod(texture1, (((vec2(_1194 - 8.0 * trunc(_1194 / 8.0), floor(_1194 * 0.125)) * 66.0) + vec2(1.0)) + (_1190.xy * 64.0)) * vec2(0.00189393945038318634033203125), 0.0);
                    _1216 = 0.60000002384185791015625 - mix(_1208.xy, _1208.zw, vec2(_1192 - _1194)).y;
                }
                else
                {
                    _1216 = 0.0;
                }
                _1228 = mix(clamp((((mix(_1173.xy, _1173.zw, vec2(_1157 - _1159)).x - 1.0) + _1106) * 1.5) - (((_1216 * _1184) * 0.3499999940395355224609375) * (1.0 - (_1106 * 0.60000002384185791015625))), 0.0, 1.0), _1115, _898);
                break;
            } while(false);
            _1229 = _1228;
        }
        else
        {
            _1229 = _1026;
        }
        float _1240;
        if (_274 < int(shownShare.z))
        {
            _1240 = smoothstep(shownShare.y * 0.699999988079071044921875, shownShare.y * 0.949999988079071044921875, _359);
        }
        else
        {
            _1240 = 1.0;
        }
        float _1247 = (1.0 - exp((-((_1034 * _1026) * _1026)) / max(abs(_242), 0.300000011920928955078125))) * _1240;
        bool _1259 = _242 >= 0.0;
        float _1269;
        if (_1259)
        {
            _1269 = 0.5 - (0.3499999940395355224609375 * _1026);
        }
        else
        {
            _1269 = 0.60000002384185791015625 + (0.4000000059604644775390625 * _1026);
        }
        float _1276 = clamp(((_298 * sunDirection.y) + (_359 * _197)) / _298, -1.0, 1.0);
        float _1285 = (((float(int(sign(_1276))) * pow(abs(_1276), 0.3333333432674407958984375)) * 0.5) + 0.5) * 7.0;
        int _1287 = min(int(_1285), 6);
        int _1288 = _843 + _1287;
        float _1319 = _359 * 1000.0;
        float _1324 = eye.y + ((_292 - cloudHeight) * 1000.0);
        vec3 _1368;
        if (airHides.y > 0.0)
        {
            float _1340 = max((eye.y - airFloor) * airThinning, -4.0);
            float _1343 = max((_1324 - airFloor) * airThinning, -4.0);
            float _1344 = _1343 - _1340;
            float _1358;
            if (abs(_1344) > 0.001000000047497451305389404296875)
            {
                _1358 = (exp(-_1340) - exp(-_1343)) / _1344;
            }
            else
            {
                _1358 = exp(-_1340);
            }
            _1368 = exp((-airHides) * (_1319 * _1358));
        }
        else
        {
            _1368 = vec3(exp((-cloudHaze) * _359));
        }
        vec3 _1404;
        if (fogThickness > 0.0)
        {
            float _1382 = max((eye.y - fogFloor) * fogThinning, -4.0);
            float _1385 = max((_1324 - fogFloor) * fogThinning, -4.0);
            float _1386 = _1385 - _1382;
            float _1400;
            if (abs(_1386) > 0.001000000047497451305389404296875)
            {
                _1400 = (exp(-_1382) - exp(-_1385)) / _1386;
            }
            else
            {
                _1400 = exp(-_1382);
            }
            _1404 = _1368 * exp(((-fogThickness) * _1319) * _1400);
        }
        else
        {
            _1404 = _1368;
        }
        vec3 _1409 = _235.xyz + (((((mix(cloudSuns[_1288].xyz, cloudSuns[_1288 + 1].xyz, vec3(_1285 - float(_1287))) * dot(_230, exp(vec3(1.0, 0.19689999520778656005859375, 0.01400000043213367462158203125) * (-(((min(_1032 * (0.1599999964237213134765625 + (0.300000011920928955078125 * _895)), 22.0) * _1026) * mix(1.39999997615814208984375, 0.5, clamp(0.5 + ((_1026 - _1229) * 1.2000000476837158203125), 0.0, 1.0))) * (_1259 ? 1.0 : 0.25)))))) + mix(cloudBelow, cloudAbove, vec3(clamp((0.2800000011920928955078125 + (0.550000011920928955078125 * clamp(_1269, 0.0, 1.0))) + (0.300000011920928955078125 * _242), 0.0, 1.0)))) * _1247) * _232) * _1404);
        vec4 _1410 = vec4(_1409.x, _1409.y, _1409.z, _235.w);
        _1410.w = _235.w + ((_232 * _1247) * dot(_1404, vec3(0.3333333432674407958984375)));
        _233 = _232 * (1.0 - _1247);
        _236 = _1410;
    }
    if (_235.w < 0.00200000009499490261077880859375)
    {
        discard;
    }
    vec3 _1424 = _235.xyz / vec3(_235.w);
    vec3 _1468;
    if (isUnbounded != 0)
    {
        _1468 = _1424;
    }
    else
    {
        vec3 _1467;
        do
        {
            float _1443 = max(_1424.x, max(_1424.y, _1424.z));
            if (_1443 < 0.7599999904632568359375)
            {
                _1467 = _1424;
                break;
            }
            float _1449 = 1.0 - (0.0576000027358531951904296875 / (_1443 + (-0.519999980926513671875)));
            _1467 = mix(mix(vec3(_1449), (_1424 * _1449) / vec3(_1443), vec3(1.0 / ((0.1500000059604644775390625 * (_1443 - _1449)) + 1.0))), mix(_1424, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1424, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1424)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1468 = _1467;
    }
    finalColor = vec4((max((pow(max(_1468, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) + vec3((fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125)))) - 0.5) * 0.0039215688593685626983642578125)) * _235.w, _235.w) * shownShare.x;
}
