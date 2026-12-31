// Made from grass.vert.hlsl by tools/build_shaders.py; edit that file instead. 8278a3146f69d2bb
float _184;

uniform mat4 mvp;
uniform mat4 matModel;
uniform mat4 lightViewProj;
uniform vec4 grassShape;
uniform vec4 grassReach;
uniform vec4 grassEye;
uniform vec4 grassPatch;
uniform vec4 grassArea;
uniform vec4 grassLook;
uniform vec4 grassRoot;
uniform vec4 grassTip;
uniform vec4 grassDry;
uniform vec4 grassFar;
uniform vec4 grassGround[25];
uniform vec4 grassAir[9];
uniform vec4 grassShade[9];
uniform vec4 grassBare[4];
uniform vec4 grassWet[7];
uniform vec4 grassSink[7];

layout(location = 1) in vec3 vertexTexCoord;
layout(location = 9) in vec4 instanceTransform;
layout(location = 10) in vec4 inputInstance1;
layout(location = 11) in vec4 inputInstance2;
layout(location = 12) in vec4 inputInstance3;
out vec3 pass_TEXCOORD0;
out vec2 pass_TEXCOORD1;
centroid out vec4 pass_TEXCOORD2;
centroid out vec3 pass_TEXCOORD3;
out vec4 pass_TEXCOORD4;
out vec2 pass_TEXCOORD5;

void main()
{
    vec3 _2311;
    vec2 _2312;
    vec4 _2313;
    vec3 _2314;
    vec4 _2315;
    vec2 _2316;
    vec4 _2317;
    do
    {
        if (grassArea.y > 1.5)
        {
            vec4 _211;
            if (vertexTexCoord.z < 1.5)
            {
                bvec4 _206 = bvec4(vertexTexCoord.z < 0.5);
                _211 = vec4(_206.x ? instanceTransform.x : inputInstance1.x, _206.y ? instanceTransform.y : inputInstance1.y, _206.z ? instanceTransform.z : inputInstance1.z, _206.w ? instanceTransform.w : inputInstance1.w);
            }
            else
            {
                bvec4 _209 = bvec4(vertexTexCoord.z < 2.5);
                _211 = vec4(_209.x ? inputInstance2.x : inputInstance3.x, _209.y ? inputInstance2.y : inputInstance3.y, _209.z ? inputInstance2.z : inputInstance3.z, _209.w ? inputInstance2.w : inputInstance3.w);
            }
            vec2 _213 = floor(_211.xy);
            uint _229;
            if (grassArea.z > 0.5)
            {
                _229 = uint((_213.y * 4.0) + _213.x);
            }
            else
            {
                _229 = uint(grassArea.x);
            }
            uint _236 = ((floatBitsToUint(grassPatch.z) + (_229 * 7919u)) * 747796405u) + 2891336453u;
            uint _242 = ((_236 >> (((_236 >> 28u) + 4u) & 31u)) ^ _236) * 277803737u;
            uint _246 = (((_242 >> 22u) ^ _242) * 747796405u) + 2891336453u;
            uint _252 = ((_246 >> (((_246 >> 28u) + 4u) & 31u)) ^ _246) * 277803737u;
            uint _254 = (_252 >> 22u) ^ _252;
            uint _259 = (_254 * 747796405u) + 2891336453u;
            uint _265 = ((_259 >> (((_259 >> 28u) + 4u) & 31u)) ^ _259) * 277803737u;
            uint _267 = (_265 >> 22u) ^ _265;
            uint _273 = (_267 * 747796405u) + 2891336453u;
            uint _279 = ((_273 >> (((_273 >> 28u) + 4u) & 31u)) ^ _273) * 277803737u;
            uint _281 = (_279 >> 22u) ^ _279;
            vec2 _283 = fract((_211.xy - _213) + vec2(float(_254 >> 8u) * 5.9604644775390625e-08, float(_267 >> 8u) * 5.9604644775390625e-08));
            vec2 _290;
            if ((_281 & 1u) != 0u)
            {
                _290 = vec2(1.0) - _283;
            }
            else
            {
                _290 = _283;
            }
            vec2 _297;
            if ((_281 & 2u) != 0u)
            {
                _297 = _290.yx;
            }
            else
            {
                _297 = _290;
            }
            float _306;
            if ((_281 & 4u) != 0u)
            {
                _306 = 1.0 - _297.x;
            }
            else
            {
                _306 = _297.x;
            }
            vec2 _307 = _297;
            _307.x = _306;
            vec2 _313 = vec2(float(_229 % 4u), float(_229 / 4u)) + _307;
            vec2 _314 = clamp(_313, vec2(0.0), vec2(3.999000072479248046875));
            ivec2 _315 = ivec2(_314);
            vec2 _317 = _314 - vec2(_315);
            int _321 = (_315.y * 5) + _315.x;
            int _324 = _321 + 1;
            float _327 = _317.x;
            vec4 _328 = vec4(_327);
            int _330 = _321 + 5;
            int _333 = _321 + 6;
            float _337 = _317.y;
            vec4 _339 = mix(mix(grassGround[_321], grassGround[_324], _328), mix(grassGround[_330], grassGround[_333], _328), vec4(_337));
            ivec2 _340 = _315 / ivec2(2);
            vec2 _343 = (_314 * 0.5) - vec2(_340);
            int _347 = (_340.y * 3) + _340.x;
            vec3 _356 = vec3(_343.x);
            float _370 = _339.x;
            float _379 = floor(_211.z);
            float _384 = grassPatch.x + _313.x;
            float _388 = grassPatch.y + _313.y;
            vec3 _389 = vec3(_384, _370, _388);
            vec3 _393 = grassEye.xyz - _389;
            float _396 = max(length(_393.xz), 0.001000000047497451305389404296875);
            float _399 = max(_393.y, 0.0) / _396;
            float _407 = clamp(_399 * grassShape.z, grassReach.y, grassReach.z);
            float _421 = (clamp((_407 - _379) / ((0.4000000059604644775390625 * _407) + 1.0), 0.0, 1.0) * (1.0 - smoothstep(0.699999988079071044921875, 1.60000002384185791015625, _399))) * (1.0 - smoothstep(0.60000002384185791015625, 1.0, _396 / grassReach.x));
            float _433 = (grassShape.x * (0.85000002384185791015625 + (0.3499999940395355224609375 * fract(_211.w * 5.30000019073486328125)))) * _421;
            vec2 _452 = mix(mix(grassAir[_347].xyz, grassAir[_347 + 1].xyz, _356), mix(grassAir[_347 + 3].xyz, grassAir[_347 + 4].xyz, _356), vec3(_343.y)).xy * ((((1.0 + (0.300000011920928955078125 * sin((grassTip.w * (5.0 + (4.0 * fract(_211.w * 3.7000000476837158203125)))) + dot((matModel * vec4(_384, _370, _388, 1.0)).xz, vec2(3.099999904632568359375, 2.2999999523162841796875))))) * 0.0900000035762786865234375) * grassShape.w) * _433);
            float _455 = _433 * _433;
            vec2 _460 = _452 * inversesqrt(1.0 + ((1.2999999523162841796875 * dot(_452, _452)) / max(_455, 9.9999999392252902907785028219223e-09)));
            float _471 = ((_211.z - _379) + (grassPatch.w * float(_229))) * 6.283185482025146484375;
            float _472 = sin(_471);
            float _473 = cos(_471);
            vec3 _476 = _389;
            _476.y = _370 - 0.0030000000260770320892333984375;
            vec3 _496 = (_476 + (vec3(_472, 0.0, _473) * (((vertexTexCoord.x * 0.5) * grassShape.y) * min(4.0 * _421, 1.0)))) + vec3((_460.x * vertexTexCoord.y) * vertexTexCoord.y, sqrt(max(_455 - dot(_460, _460), 0.0)) * vertexTexCoord.y, (_460.y * vertexTexCoord.y) * vertexTexCoord.y);
            vec3 _498 = vec3(_473, 0.0, -_472);
            vec3 _505;
            if (dot(_498, _393) < 0.0)
            {
                _505 = -_498;
            }
            else
            {
                _505 = _498;
            }
            int _506 = _321 / 4;
            int _509 = _321 - 4 * (_321 / 4);
            float _528;
            if (_509 < 2)
            {
                float _520;
                if (_509 < 1)
                {
                    _520 = grassWet[_506].x;
                }
                else
                {
                    _520 = grassWet[_506].y;
                }
                _528 = _520;
            }
            else
            {
                float _527;
                if (_509 < 3)
                {
                    _527 = grassWet[_506].z;
                }
                else
                {
                    _527 = grassWet[_506].w;
                }
                _528 = _527;
            }
            int _529 = _324 / 4;
            int _532 = _324 - 4 * (_324 / 4);
            float _551;
            if (_532 < 2)
            {
                float _543;
                if (_532 < 1)
                {
                    _543 = grassWet[_529].x;
                }
                else
                {
                    _543 = grassWet[_529].y;
                }
                _551 = _543;
            }
            else
            {
                float _550;
                if (_532 < 3)
                {
                    _550 = grassWet[_529].z;
                }
                else
                {
                    _550 = grassWet[_529].w;
                }
                _551 = _550;
            }
            int _553 = _330 / 4;
            int _556 = _330 - 4 * (_330 / 4);
            float _575;
            if (_556 < 2)
            {
                float _567;
                if (_556 < 1)
                {
                    _567 = grassWet[_553].x;
                }
                else
                {
                    _567 = grassWet[_553].y;
                }
                _575 = _567;
            }
            else
            {
                float _574;
                if (_556 < 3)
                {
                    _574 = grassWet[_553].z;
                }
                else
                {
                    _574 = grassWet[_553].w;
                }
                _575 = _574;
            }
            int _576 = _333 / 4;
            int _579 = _333 - 4 * (_333 / 4);
            float _598;
            if (_579 < 2)
            {
                float _590;
                if (_579 < 1)
                {
                    _590 = grassWet[_576].x;
                }
                else
                {
                    _590 = grassWet[_576].y;
                }
                _598 = _590;
            }
            else
            {
                float _597;
                if (_579 < 3)
                {
                    _597 = grassWet[_576].z;
                }
                else
                {
                    _597 = grassWet[_576].w;
                }
                _598 = _597;
            }
            vec3 _618 = ((mix(vec3(1.0), vec3(0.550000011920928955078125, 0.63999998569488525390625, 0.4699999988079071044921875), vec3(smoothstep(0.0500000007450580596923828125, 0.75, mix(mix(_528, _551, _327), mix(_575, _598, _327), _337) * (0.699999988079071044921875 + (0.60000002384185791015625 * _211.w))))) * grassReach.w) * (0.89999997615814208984375 + (0.20000000298023223876953125 * fract(_211.w * 11.8999996185302734375)))) * mix(vec3(0.949999988079071044921875, 0.89999997615814208984375, 0.9700000286102294921875), vec3(0.86000001430511474609375, 0.7799999713897705078125, 0.939999997615814208984375), vec3(smoothstep(2.0, 8.0, _396)));
            float _626;
            if (fract(_211.w * 17.299999237060546875) > 0.5)
            {
                _626 = vertexTexCoord.x;
            }
            else
            {
                _626 = -vertexTexCoord.x;
            }
            vec4 _640 = vec4(_496, 1.0);
            vec4 _641 = matModel * _640;
            vec4 _660 = mvp * _640;
            vec3 _661 = grassEye.xyz - _496;
            vec4 _673 = mvp * vec4(_496 + (_661 * min((0.699999988079071044921875 * grassShape.x) / max(length(_661), 0.001000000047497451305389404296875), 0.5)), 1.0);
            _660.z = (_673.z / max(_673.w, 0.001000000047497451305389404296875)) * _660.w;
            _2311 = _641.xyz;
            _2312 = vec2(((floor(_211.w * 4.0) + 0.5) + (0.5 * _626)) * 0.25, 1.0 - vertexTexCoord.y);
            _2313 = vec4(_618, 1.0);
            _2314 = mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * normalize(mix(_505, normalize(vec3(-_339.z, 1.0, -_339.w)), vec3(0.949999988079071044921875)));
            _2315 = lightViewProj * _641;
            _2316 = vec2(0.0);
            _2317 = _660;
            break;
        }
        if (grassArea.w > 0.5)
        {
            vec2 _687 = clamp(vertexTexCoord.xy, vec2(0.0), vec2(3.999000072479248046875));
            ivec2 _688 = ivec2(_687);
            vec2 _690 = _687 - vec2(_688);
            int _694 = (_688.y * 5) + _688.x;
            int _697 = _694 + 1;
            float _700 = _690.x;
            vec4 _701 = vec4(_700);
            int _703 = _694 + 5;
            int _706 = _694 + 6;
            float _710 = _690.y;
            vec4 _712 = mix(mix(grassGround[_694], grassGround[_697], _701), mix(grassGround[_703], grassGround[_706], _701), vec4(_710));
            ivec2 _713 = _688 / ivec2(2);
            vec2 _716 = (_687 * 0.5) - vec2(_713);
            int _720 = (_713.y * 3) + _713.x;
            vec3 _729 = vec3(_716.x);
            float _743 = _712.x;
            float _744 = _712.y;
            float _755 = grassPatch.x + vertexTexCoord.x;
            float _759 = grassPatch.y + vertexTexCoord.y;
            float _766 = max(length(vec3(_755, _743, _759) - grassEye.xyz), 0.001000000047497451305389404296875);
            float _771 = grassShape.x * _744;
            int _782 = (int(vertexTexCoord.y + 0.5) * 5) + int(vertexTexCoord.x + 0.5);
            int _783 = _782 / 4;
            int _786 = _782 - 4 * (_782 / 4);
            bool _787 = _786 < 2;
            float _805;
            if (_787)
            {
                float _797;
                if (_786 < 1)
                {
                    _797 = grassSink[_783].x;
                }
                else
                {
                    _797 = grassSink[_783].y;
                }
                _805 = _797;
            }
            else
            {
                float _804;
                if (_786 < 3)
                {
                    _804 = grassSink[_783].z;
                }
                else
                {
                    _804 = grassSink[_783].w;
                }
                _805 = _804;
            }
            float _825;
            if (_787)
            {
                float _817;
                if (_786 < 1)
                {
                    _817 = grassWet[_783].x;
                }
                else
                {
                    _817 = grassWet[_783].y;
                }
                _825 = _817;
            }
            else
            {
                float _824;
                if (_786 < 3)
                {
                    _824 = grassWet[_783].z;
                }
                else
                {
                    _824 = grassWet[_783].w;
                }
                _825 = _824;
            }
            float _829 = (_743 + ((0.006000000052154064178466796875 + (0.0003000000142492353916168212890625 * _766)) * mix(-2.0, 1.0, clamp(_771 * 50.0, 0.0, 1.0)))) - (_805 + (0.07999999821186065673828125 * smoothstep(0.699999988079071044921875, 1.0, _825)));
            float _832 = clamp(0.100000001490116119384765625 / max(_771, 9.9999997473787516355514526367188e-05), 0.5, 2.0);
            float _845 = min(1.0, ((_832 * grassReach.x) * grassReach.x) / (_766 * _766)) * min(1.0, grassLook.x * max(_832, 1.0));
            float _850 = _766 / grassReach.y;
            float _864;
            if (grassLook.z > 0.0)
            {
                _864 = grassLook.w;
            }
            else
            {
                _864 = grassLook.y;
            }
            vec4 _871 = vec4(_755, _829, _759, 1.0);
            vec4 _874 = matModel * _871;
            vec2 _875 = _874.xz;
            float _876 = smoothstep(0.4000000059604644775390625, 1.0, _850);
            vec2 _877 = _875 * vec2(2.857142925262451171875);
            vec2 _878 = floor(_877);
            vec2 _880 = smoothstep(vec2(0.0), vec2(1.0), _877 - _878);
            ivec2 _881 = ivec2(_878);
            int _882 = _881.x;
            uint _884 = uint(_882) * 73856093u;
            int _885 = _881.y;
            uint _887 = uint(_885) * 19349663u;
            uint _890 = ((_884 ^ _887) * 747796405u) + 2891336453u;
            uint _896 = ((_890 >> (((_890 >> 28u) + 4u) & 31u)) ^ _890) * 277803737u;
            uint _898 = (_896 >> 22u) ^ _896;
            uint _901 = uint(_882 + 1) * 73856093u;
            uint _904 = ((_901 ^ _887) * 747796405u) + 2891336453u;
            uint _910 = ((_904 >> (((_904 >> 28u) + 4u) & 31u)) ^ _904) * 277803737u;
            uint _912 = (_910 >> 22u) ^ _910;
            uint _915 = uint(_885 + 1) * 19349663u;
            uint _918 = ((_884 ^ _915) * 747796405u) + 2891336453u;
            uint _924 = ((_918 >> (((_918 >> 28u) + 4u) & 31u)) ^ _918) * 277803737u;
            uint _926 = (_924 >> 22u) ^ _924;
            uint _929 = ((_901 ^ _915) * 747796405u) + 2891336453u;
            uint _935 = ((_929 >> (((_929 >> 28u) + 4u) & 31u)) ^ _929) * 277803737u;
            uint _937 = (_935 >> 22u) ^ _935;
            vec3 _963 = vec3(_880.x);
            vec3 _971 = mix(mix(mix(vec3(float(_898 & 1023u), float((_898 >> 10u) & 1023u), _184), vec3(float(_912 & 1023u), float((_912 >> 10u) & 1023u), _184), _963), mix(vec3(float(_926 & 1023u), float((_926 >> 10u) & 1023u), _184), vec3(float(_937 & 1023u), float((_937 >> 10u) & 1023u), _184), _963), vec3(_880.y)) * vec3(0.000977517105638980865478515625), vec3(0.5), vec3(_876));
            float _983 = grassRoot.w * ((0.5 * _971.y) - 0.25);
            float _1004 = ((-0.5) * grassReach.w) * _744;
            vec3 _1025 = mix((mix((mix(grassRoot.xyz, grassTip.xyz, vec3(0.60000002384185791015625)) * (1.0 + (grassRoot.w * ((0.5 * _971.x) - 0.25)))) * vec3(1.0 + _983, 1.0, 1.0 - _983), grassDry.xyz * 0.87999999523162841796875, vec3(mix(mix(grassAir[_720].xyz, grassAir[_720 + 1].xyz, _729), mix(grassAir[_720 + 3].xyz, grassAir[_720 + 4].xyz, _729), vec3(_716.y)).z)) * exp(_1004 * 0.39999997615814208984375)) * mix(mix(grassFar.x, grassFar.y, smoothstep(0.0, 0.7200000286102294921875, (grassEye.y - _829) / _766)), grassFar.w, _876), grassRoot.xyz * exp(_1004), vec3(clamp((_845 * (1.0 - smoothstep(0.300000011920928955078125, 1.0, _850))) * min(1.0 / max(_845, 9.9999999747524270787835121154785e-07), _864), 0.0, 1.0) * grassFar.z));
            vec2 _1027 = clamp(vertexTexCoord.xy * 0.5, vec2(0.0), vec2(1.99899995326995849609375));
            ivec2 _1028 = ivec2(_1027);
            vec2 _1030 = _1027 - vec2(_1028);
            int _1034 = (_1028.y * 3) + _1028.x;
            vec3 _1043 = vec3(_1030.x);
            int _1058 = _694 / 4;
            int _1061 = _694 - 4 * (_694 / 4);
            float _1080;
            if (_1061 < 2)
            {
                float _1072;
                if (_1061 < 1)
                {
                    _1072 = grassWet[_1058].x;
                }
                else
                {
                    _1072 = grassWet[_1058].y;
                }
                _1080 = _1072;
            }
            else
            {
                float _1079;
                if (_1061 < 3)
                {
                    _1079 = grassWet[_1058].z;
                }
                else
                {
                    _1079 = grassWet[_1058].w;
                }
                _1080 = _1079;
            }
            int _1081 = _697 / 4;
            int _1084 = _697 - 4 * (_697 / 4);
            float _1103;
            if (_1084 < 2)
            {
                float _1095;
                if (_1084 < 1)
                {
                    _1095 = grassWet[_1081].x;
                }
                else
                {
                    _1095 = grassWet[_1081].y;
                }
                _1103 = _1095;
            }
            else
            {
                float _1102;
                if (_1084 < 3)
                {
                    _1102 = grassWet[_1081].z;
                }
                else
                {
                    _1102 = grassWet[_1081].w;
                }
                _1103 = _1102;
            }
            int _1105 = _703 / 4;
            int _1108 = _703 - 4 * (_703 / 4);
            float _1127;
            if (_1108 < 2)
            {
                float _1119;
                if (_1108 < 1)
                {
                    _1119 = grassWet[_1105].x;
                }
                else
                {
                    _1119 = grassWet[_1105].y;
                }
                _1127 = _1119;
            }
            else
            {
                float _1126;
                if (_1108 < 3)
                {
                    _1126 = grassWet[_1105].z;
                }
                else
                {
                    _1126 = grassWet[_1105].w;
                }
                _1127 = _1126;
            }
            int _1128 = _706 / 4;
            int _1131 = _706 - 4 * (_706 / 4);
            float _1150;
            if (_1131 < 2)
            {
                float _1142;
                if (_1131 < 1)
                {
                    _1142 = grassWet[_1128].x;
                }
                else
                {
                    _1142 = grassWet[_1128].y;
                }
                _1150 = _1142;
            }
            else
            {
                float _1149;
                if (_1131 < 3)
                {
                    _1149 = grassWet[_1128].z;
                }
                else
                {
                    _1149 = grassWet[_1128].w;
                }
                _1150 = _1149;
            }
            vec4 _1161 = vec4((_1025 * mix(mix(grassShade[_1034].xyz, grassShade[_1034 + 1].xyz, _1043), mix(grassShade[_1034 + 3].xyz, grassShade[_1034 + 4].xyz, _1043), vec3(_1030.y))) * mix(vec3(1.0), vec3(0.550000011920928955078125, 0.63999998569488525390625, 0.4699999988079071044921875), vec3(smoothstep(0.0500000007450580596923828125, 0.75, mix(mix(_1080, _1103, _700), mix(_1127, _1150, _700), _710)))), 1.0);
            _1161.w = 1.0 - _876;
            _2311 = _874.xyz;
            _2312 = _875;
            _2313 = _1161;
            _2314 = mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * normalize(vec3(-_712.z, 1.0, -_712.w));
            _2315 = lightViewProj * _874;
            _2316 = vec2(0.0);
            _2317 = mvp * _871;
            break;
        }
        vec3 _2304;
        vec2 _2305;
        vec4 _2306;
        vec3 _2307;
        vec4 _2308;
        vec2 _2309;
        vec4 _2310;
        do
        {
            vec4 _1191;
            if (vertexTexCoord.z < 1.5)
            {
                bvec4 _1186 = bvec4(vertexTexCoord.z < 0.5);
                _1191 = vec4(_1186.x ? instanceTransform.x : inputInstance1.x, _1186.y ? instanceTransform.y : inputInstance1.y, _1186.z ? instanceTransform.z : inputInstance1.z, _1186.w ? instanceTransform.w : inputInstance1.w);
            }
            else
            {
                bvec4 _1189 = bvec4(vertexTexCoord.z < 2.5);
                _1191 = vec4(_1189.x ? inputInstance2.x : inputInstance3.x, _1189.y ? inputInstance2.y : inputInstance3.y, _1189.z ? inputInstance2.z : inputInstance3.z, _1189.w ? inputInstance2.w : inputInstance3.w);
            }
            vec2 _1193 = floor(_1191.xy);
            uint _1209;
            if (grassArea.z > 0.5)
            {
                _1209 = uint((_1193.y * 4.0) + _1193.x);
            }
            else
            {
                _1209 = uint(grassArea.x);
            }
            uint _1216 = ((floatBitsToUint(grassPatch.z) + (_1209 * 7919u)) * 747796405u) + 2891336453u;
            uint _1222 = ((_1216 >> (((_1216 >> 28u) + 4u) & 31u)) ^ _1216) * 277803737u;
            uint _1226 = (((_1222 >> 22u) ^ _1222) * 747796405u) + 2891336453u;
            uint _1232 = ((_1226 >> (((_1226 >> 28u) + 4u) & 31u)) ^ _1226) * 277803737u;
            uint _1234 = (_1232 >> 22u) ^ _1232;
            uint _1239 = (_1234 * 747796405u) + 2891336453u;
            uint _1245 = ((_1239 >> (((_1239 >> 28u) + 4u) & 31u)) ^ _1239) * 277803737u;
            uint _1247 = (_1245 >> 22u) ^ _1245;
            uint _1253 = (_1247 * 747796405u) + 2891336453u;
            uint _1259 = ((_1253 >> (((_1253 >> 28u) + 4u) & 31u)) ^ _1253) * 277803737u;
            uint _1261 = (_1259 >> 22u) ^ _1259;
            vec2 _1263 = fract((_1191.xy - _1193) + vec2(float(_1234 >> 8u) * 5.9604644775390625e-08, float(_1247 >> 8u) * 5.9604644775390625e-08));
            vec2 _1270;
            if ((_1261 & 1u) != 0u)
            {
                _1270 = vec2(1.0) - _1263;
            }
            else
            {
                _1270 = _1263;
            }
            vec2 _1277;
            if ((_1261 & 2u) != 0u)
            {
                _1277 = _1270.yx;
            }
            else
            {
                _1277 = _1270;
            }
            float _1286;
            if ((_1261 & 4u) != 0u)
            {
                _1286 = 1.0 - _1277.x;
            }
            else
            {
                _1286 = _1277.x;
            }
            vec2 _1287 = _1277;
            _1287.x = _1286;
            vec2 _1293 = vec2(float(_1209 % 4u), float(_1209 / 4u)) + _1287;
            vec2 _1294 = clamp(_1293, vec2(0.0), vec2(3.999000072479248046875));
            ivec2 _1295 = ivec2(_1294);
            vec2 _1297 = _1294 - vec2(_1295);
            int _1301 = (_1295.y * 5) + _1295.x;
            int _1304 = _1301 + 1;
            float _1307 = _1297.x;
            vec4 _1308 = vec4(_1307);
            int _1310 = _1301 + 5;
            int _1313 = _1301 + 6;
            float _1317 = _1297.y;
            vec4 _1319 = mix(mix(grassGround[_1301], grassGround[_1304], _1308), mix(grassGround[_1310], grassGround[_1313], _1308), vec4(_1317));
            ivec2 _1320 = _1295 / ivec2(2);
            vec2 _1323 = (_1294 * 0.5) - vec2(_1320);
            int _1327 = (_1320.y * 3) + _1320.x;
            vec3 _1336 = vec3(_1323.x);
            vec3 _1349 = mix(mix(grassAir[_1327].xyz, grassAir[_1327 + 1].xyz, _1336), mix(grassAir[_1327 + 3].xyz, grassAir[_1327 + 4].xyz, _1336), vec3(_1323.y));
            float _1350 = _1319.x;
            float _1351 = _1319.y;
            vec3 _1357 = normalize(vec3(-_1319.z, 1.0, -_1319.w));
            float _1359 = _1349.z;
            float _1361 = floor(_1191.z);
            float _1369 = grassPatch.x + _1293.x;
            float _1373 = grassPatch.y + _1293.y;
            vec3 _1374 = vec3(_1369, _1350, _1373);
            float _1380 = max(length(_1374 - grassEye.xyz), 0.001000000047497451305389404296875);
            float _1383 = _1350 + ((0.0003000000142492353916168212890625 * _1380) + 0.003999999724328517913818359375);
            vec3 _1384 = _1374;
            _1384.y = _1383;
            float _1387 = grassShape.x * _1351;
            float _1390 = clamp(0.100000001490116119384765625 / max(_1387, 9.9999997473787516355514526367188e-05), 0.5, 2.0);
            float _1403 = min(1.0, ((_1390 * grassReach.x) * grassReach.x) / (_1380 * _1380)) * min(1.0, grassLook.x * max(_1390, 1.0));
            float _1408 = _1380 / grassReach.y;
            bool _1414 = grassLook.z > 0.0;
            float _1422;
            if (_1414)
            {
                _1422 = grassLook.w;
            }
            else
            {
                _1422 = grassLook.y;
            }
            float _1423 = min(1.0 / max(_1403, 9.9999999747524270787835121154785e-07), _1422);
            float _1426 = (_1403 * (1.0 - smoothstep(0.300000011920928955078125, 1.0, _1408))) * grassReach.z;
            bool _1427 = grassArea.y > 0.5;
            float _1435;
            if (grassArea.y < (-0.5))
            {
                _1435 = 0.0;
            }
            else
            {
                _1435 = smoothstep(4.0 * grassReach.x, 6.0 * grassReach.x, _1380);
            }
            float _1440;
            if (_1427)
            {
                _1440 = _1426 * 0.0625;
            }
            else
            {
                _1440 = _1426;
            }
            float _1450;
            if (_1427)
            {
                _1450 = _1435;
            }
            else
            {
                _1450 = 1.0 - _1435;
            }
            float _1451 = clamp((_1440 - _1361) / ((0.60000002384185791015625 * _1440) + 1.0), 0.0, 1.0) * _1450;
            bool _1497;
            if (_1451 > 0.0)
            {
                ivec2 _1465 = ivec2(clamp((_1293 + ((vec2(fract(_1191.w * 17.299999237060546875), fract(_1191.w * 29.1000003814697265625)) - vec2(0.5)) * 0.300000011920928955078125)) * 4.0, vec2(0.0), vec2(15.0)));
                int _1466 = _1465.y;
                int _1467 = _1466 / 4;
                int _1470 = _1466 - 4 * (_1466 / 4);
                float _1489;
                if (_1470 < 2)
                {
                    float _1481;
                    if (_1470 < 1)
                    {
                        _1481 = grassBare[_1467].x;
                    }
                    else
                    {
                        _1481 = grassBare[_1467].y;
                    }
                    _1489 = _1481;
                }
                else
                {
                    float _1488;
                    if (_1470 < 3)
                    {
                        _1488 = grassBare[_1467].z;
                    }
                    else
                    {
                        _1488 = grassBare[_1467].w;
                    }
                    _1489 = _1488;
                }
                _1497 = ((uint(_1489) >> (uint(_1465.x) & 31u)) & 1u) != 0u;
            }
            else
            {
                _1497 = true;
            }
            if (_1497)
            {
                _2304 = vec3(0.0);
                _2305 = vec2(0.0);
                _2306 = vec4(0.0);
                _2307 = vec3(0.0);
                _2308 = vec4(0.0);
                _2309 = vec2(0.0);
                _2310 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1504 = (matModel * vec4(_1369, _1383, _1373, 1.0)).xz;
            vec2 _1505 = _1504 * vec2(2.857142925262451171875);
            vec2 _1506 = floor(_1505);
            vec2 _1508 = smoothstep(vec2(0.0), vec2(1.0), _1505 - _1506);
            ivec2 _1509 = ivec2(_1506);
            int _1510 = _1509.x;
            uint _1512 = uint(_1510) * 73856093u;
            int _1513 = _1509.y;
            uint _1515 = uint(_1513) * 19349663u;
            uint _1518 = ((_1512 ^ _1515) * 747796405u) + 2891336453u;
            uint _1524 = ((_1518 >> (((_1518 >> 28u) + 4u) & 31u)) ^ _1518) * 277803737u;
            uint _1526 = (_1524 >> 22u) ^ _1524;
            uint _1529 = uint(_1510 + 1) * 73856093u;
            uint _1532 = ((_1529 ^ _1515) * 747796405u) + 2891336453u;
            uint _1538 = ((_1532 >> (((_1532 >> 28u) + 4u) & 31u)) ^ _1532) * 277803737u;
            uint _1540 = (_1538 >> 22u) ^ _1538;
            uint _1543 = uint(_1513 + 1) * 19349663u;
            uint _1546 = ((_1512 ^ _1543) * 747796405u) + 2891336453u;
            uint _1552 = ((_1546 >> (((_1546 >> 28u) + 4u) & 31u)) ^ _1546) * 277803737u;
            uint _1554 = (_1552 >> 22u) ^ _1552;
            uint _1557 = ((_1529 ^ _1543) * 747796405u) + 2891336453u;
            uint _1563 = ((_1557 >> (((_1557 >> 28u) + 4u) & 31u)) ^ _1557) * 277803737u;
            uint _1565 = (_1563 >> 22u) ^ _1563;
            vec3 _1599 = vec3(_1508.x);
            vec3 _1605 = mix(mix(vec3(float(_1526 & 1023u), float((_1526 >> 10u) & 1023u), float(_1526 >> 22u)), vec3(float(_1540 & 1023u), float((_1540 >> 10u) & 1023u), float(_1540 >> 22u)), _1599), mix(vec3(float(_1554 & 1023u), float((_1554 >> 10u) & 1023u), float(_1554 >> 22u)), vec3(float(_1565 & 1023u), float((_1565 >> 10u) & 1023u), float(_1565 >> 22u)), _1599), vec3(_1508.y)) * vec3(0.000977517105638980865478515625);
            float _1611;
            if (_1427)
            {
                _1611 = 1.39999997615814208984375;
            }
            else
            {
                _1611 = 0.60000002384185791015625 + (0.800000011920928955078125 * _1191.w);
            }
            float _1617 = ((_1387 * _1611) * _1451) * (0.699999988079071044921875 + (0.60000002384185791015625 * _1605.z));
            float _1620 = grassShape.y * _1423;
            float _1621 = _1620 * _1451;
            float _1627 = ((_1191.z - _1361) + (grassPatch.w * float(_1209))) * 6.283185482025146484375;
            float _1630 = _1605.y;
            float _1631 = _1630 * 12.56637096405029296875;
            vec3 _1640 = normalize(vec3((0.800000011920928955078125 * sin(_1631)) - sin(_1627), 0.0, cos(_1627) + (0.800000011920928955078125 * cos(_1631))) + vec3(9.9999997473787516355514526367188e-05, 0.0, 0.0));
            vec3 _1644 = vec3(_1640.z, 0.0, -_1640.x);
            vec2 _1658;
            if (_1427)
            {
                _1658 = vec2(0.0);
            }
            else
            {
                _1658 = _1640.xz * ((grassShape.z * _1617) * (0.4000000059604644775390625 + (0.60000002384185791015625 * fract(_1191.w * 7.30000019073486328125))));
            }
            vec2 _1678 = _1658 + (_1349.xy * ((((1.0 + (0.300000011920928955078125 * sin((grassTip.w * (5.0 + (4.0 * fract(_1191.w * 3.7000000476837158203125)))) + dot(_1504, vec2(3.099999904632568359375, 2.2999999523162841796875))))) * 0.0900000035762786865234375) * grassShape.w) * _1617));
            float _1681 = _1617 * _1617;
            vec2 _1686 = _1678 * inversesqrt(1.0 + ((1.2999999523162841796875 * dot(_1678, _1678)) / max(_1681, 9.9999999392252902907785028219223e-09)));
            float _1690 = sqrt(max(_1681 - dot(_1686, _1686), 0.0));
            vec3 _1691 = grassEye.xyz - _1384;
            vec3 _1695 = _1691 / vec3(max(length(_1691), 9.9999997473787516355514526367188e-05));
            vec3 _1696 = _1691;
            _1696.y = 0.0;
            vec3 _1698 = normalize(_1696 + vec3(9.9999997473787516355514526367188e-05, 0.0, 0.0));
            float _1703 = smoothstep(10.0, 3.0, (_1617 * grassEye.w) / _1380);
            if (_1427)
            {
                float _1706 = mix(vertexTexCoord.y, 0.60000002384185791015625, _1703);
                float _1717 = grassRoot.w * ((0.5 * _1630) - 0.25);
                float _1722 = min(_1706, 1.5);
                float _1748 = sqrt(16.0 / max(_1426, 0.001000000047497451305389404296875));
                vec2 _1750 = clamp(_1293 * 0.5, vec2(0.0), vec2(1.99899995326995849609375));
                ivec2 _1751 = ivec2(_1750);
                vec2 _1753 = _1750 - vec2(_1751);
                int _1757 = (_1751.y * 3) + _1751.x;
                vec3 _1766 = vec3(_1753.x);
                int _1781 = _1301 / 4;
                int _1784 = _1301 - 4 * (_1301 / 4);
                float _1803;
                if (_1784 < 2)
                {
                    float _1795;
                    if (_1784 < 1)
                    {
                        _1795 = grassWet[_1781].x;
                    }
                    else
                    {
                        _1795 = grassWet[_1781].y;
                    }
                    _1803 = _1795;
                }
                else
                {
                    float _1802;
                    if (_1784 < 3)
                    {
                        _1802 = grassWet[_1781].z;
                    }
                    else
                    {
                        _1802 = grassWet[_1781].w;
                    }
                    _1803 = _1802;
                }
                int _1804 = _1304 / 4;
                int _1807 = _1304 - 4 * (_1304 / 4);
                float _1826;
                if (_1807 < 2)
                {
                    float _1818;
                    if (_1807 < 1)
                    {
                        _1818 = grassWet[_1804].x;
                    }
                    else
                    {
                        _1818 = grassWet[_1804].y;
                    }
                    _1826 = _1818;
                }
                else
                {
                    float _1825;
                    if (_1807 < 3)
                    {
                        _1825 = grassWet[_1804].z;
                    }
                    else
                    {
                        _1825 = grassWet[_1804].w;
                    }
                    _1826 = _1825;
                }
                int _1828 = _1310 / 4;
                int _1831 = _1310 - 4 * (_1310 / 4);
                float _1850;
                if (_1831 < 2)
                {
                    float _1842;
                    if (_1831 < 1)
                    {
                        _1842 = grassWet[_1828].x;
                    }
                    else
                    {
                        _1842 = grassWet[_1828].y;
                    }
                    _1850 = _1842;
                }
                else
                {
                    float _1849;
                    if (_1831 < 3)
                    {
                        _1849 = grassWet[_1828].z;
                    }
                    else
                    {
                        _1849 = grassWet[_1828].w;
                    }
                    _1850 = _1849;
                }
                int _1851 = _1313 / 4;
                int _1854 = _1313 - 4 * (_1313 / 4);
                float _1873;
                if (_1854 < 2)
                {
                    float _1865;
                    if (_1854 < 1)
                    {
                        _1865 = grassWet[_1851].x;
                    }
                    else
                    {
                        _1865 = grassWet[_1851].y;
                    }
                    _1873 = _1865;
                }
                else
                {
                    float _1872;
                    if (_1854 < 3)
                    {
                        _1872 = grassWet[_1851].z;
                    }
                    else
                    {
                        _1872 = grassWet[_1851].w;
                    }
                    _1873 = _1872;
                }
                vec3 _1882 = ((mix((mix(grassRoot.xyz, grassTip.xyz, vec3(_1722)) * (1.0 + (grassRoot.w * ((0.5 * _1605.x) - 0.25)))) * vec3(1.0 + _1717, 1.0, 1.0 - _1717), grassDry.xyz * mix(0.699999988079071044921875, 1.0, _1722), vec3(_1359)) * exp((((-0.5) * grassReach.w) * _1351) * (1.0 - clamp(_1706, 0.0, 1.0)))) * mix(mix(grassShade[_1757].xyz, grassShade[_1757 + 1].xyz, _1766), mix(grassShade[_1757 + 3].xyz, grassShade[_1757 + 4].xyz, _1766), vec3(_1753.y))) * mix(vec3(1.0), vec3(0.550000011920928955078125, 0.63999998569488525390625, 0.4699999988079071044921875), vec3(smoothstep(0.0500000007450580596923828125, 0.75, mix(mix(_1803, _1826, _1307), mix(_1850, _1873, _1307), _1317) * (0.699999988079071044921875 + (0.60000002384185791015625 * _1191.w)))));
                bool _1886 = fract(vertexTexCoord.z) > 0.100000001490116119384765625;
                bvec3 _1887 = bvec3(_1886);
                vec3 _1888 = vec3(_1887.x ? _1640.x : _1644.x, _1887.y ? _1640.y : _1644.y, _1887.z ? _1640.z : _1644.z);
                vec3 _1904 = vec3(_1888.z, 0.0, -_1888.x);
                vec3 _1911;
                if (dot(_1904, _1698) < 0.0)
                {
                    _1911 = -_1904;
                }
                else
                {
                    _1911 = _1904;
                }
                float _1917;
                if (_1191.w > 0.5)
                {
                    _1917 = vertexTexCoord.x;
                }
                else
                {
                    _1917 = -vertexTexCoord.x;
                }
                vec4 _1936 = vec4((_1384 + (_1888 * (vertexTexCoord.x * ((0.5 * _1748) * _1451)))) + vec3((_1686.x * vertexTexCoord.y) * vertexTexCoord.y, _1690 * vertexTexCoord.y, (_1686.y * vertexTexCoord.y) * vertexTexCoord.y), 1.0);
                vec4 _1937 = matModel * _1936;
                _2304 = _1937.xyz;
                _2305 = vec2(((((_1917 * 0.5) * _1748) / (9.6000003814697265625 * max(_1620, 9.9999997473787516355514526367188e-06))) + (_1191.w * 7.0)) + (_1886 ? 0.5 : 0.0), 1.0 - vertexTexCoord.y);
                _2306 = vec4(_1882, 1.0);
                _2307 = mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * normalize(mix(_1911, _1357, vec3(mix(0.5, 0.89999997615814208984375, _1703))));
                _2308 = lightViewProj * _1937;
                _2309 = vec2(0.0);
                _2310 = mvp * _1936;
                break;
            }
            float _1957 = _1686.x;
            float _1958 = _1686.y;
            vec3 _1960 = _1384 + vec3(_1957, _1690, _1958);
            vec3 _1965 = _1384 + vec3(0.100000001490116119384765625 * _1957, 0.75 * _1690, 0.100000001490116119384765625 * _1958);
            vec3 _1972 = vec3(vertexTexCoord.y);
            vec3 _1977 = vec3(1.0 - smoothstep(0.25 * grassDry.w, grassDry.w, _1380));
            vec3 _1979 = _1960 - _1384;
            vec3 _1984 = mix(_1979 * 0.5, mix(_1965 - _1384, _1960 - _1965, _1972), _1977);
            vec3 _1988 = normalize(cross(_1644, _1984) + (_1640 * 9.9999997473787516355514526367188e-05));
            vec3 _1994;
            if (dot(_1988, _1698) < 0.0)
            {
                _1994 = -_1988;
            }
            else
            {
                _1994 = _1988;
            }
            float _2000 = 1.0 - vertexTexCoord.y;
            float _2001 = (0.5 * _1621) * _2000;
            bool _2005;
            if (_1414)
            {
                _2005 = _1423 > 2.5;
            }
            else
            {
                _2005 = false;
            }
            vec2 _2027;
            vec3 _2028;
            float _2029;
            if (_2005)
            {
                float _2013 = (vertexTexCoord.x * _1621) * _2000;
                _2027 = vec2(_2013 / (6.0 * max(grassShape.y, (grassLook.z * _1380) / grassEye.w)), mix(0.0078125, 0.9700000286102294921875, vertexTexCoord.y));
                _2028 = (_1384 + (_1644 * _2013)) + (_1979 * (2.0 * vertexTexCoord.y));
                _2029 = _1621 * _2000;
            }
            else
            {
                _2027 = vec2(0.75, 0.0078125);
                _2028 = mix(mix(_1384, _1960, _1972), mix(mix(_1384, _1965, _1972), mix(_1965, _1960, _1972), _1972), _1977) + (_1644 * (vertexTexCoord.x * _2001));
                _2029 = _2001;
            }
            float _2033 = _1695.y;
            vec3 _2038 = normalize(cross(_1984, _1695) + vec3(9.9999999747524270787835121154785e-07, 0.0, 0.0));
            vec3 _2045;
            if (dot(_1644, _2038) < 0.0)
            {
                _2045 = -_2038;
            }
            else
            {
                _2045 = _2038;
            }
            vec3 _2065 = _2028 + (_2045 * (vertexTexCoord.x * max(((_2029 * 0.60000002384185791015625) * (1.0 - abs(dot(_1640, _1698)))) * (1.0 - smoothstep(0.5, 0.89999997615814208984375, abs(_2033))), ((0.5 * min(((1.2000000476837158203125 * _1380) / grassEye.w) * _1451, 0.800000011920928955078125 * _1621)) * min(4.0 * _2000, 1.0)) - (_2029 * dot(_1644, _2045)))));
            float _2074;
            if (_2005)
            {
                _2074 = 2.0 * vertexTexCoord.y;
            }
            else
            {
                _2074 = vertexTexCoord.y;
            }
            float _2075 = 1.0 - _1703;
            float _2076 = mix(_2074, 0.60000002384185791015625, _1703);
            float _2098 = grassRoot.w * ((((_2075 * 0.800000011920928955078125) * (fract(_1191.w * 9.1000003814697265625) - 0.5)) + (0.5 * _1630)) - 0.25);
            float _2103 = min(_2076, 1.5);
            vec3 _2115 = vec3(_1359);
            float _2121 = ((-0.5) * grassReach.w) * _1351;
            float _2126 = smoothstep(0.4000000059604644775390625, 1.0, _1408);
            vec2 _2147 = clamp(_1293 * 0.5, vec2(0.0), vec2(1.99899995326995849609375));
            ivec2 _2148 = ivec2(_2147);
            vec2 _2150 = _2147 - vec2(_2148);
            int _2154 = (_2148.y * 3) + _2148.x;
            vec3 _2163 = vec3(_2150.x);
            vec3 _2177 = mix(mix((mix(grassRoot.xyz, grassTip.xyz, vec3(_2103)) * (1.0 + (grassRoot.w * (((_2075 * (fract(_1191.w * 13.69999980926513671875) - 0.5)) + (0.5 * _1605.x)) - 0.25)))) * vec3(1.0 + _2098, 1.0, 1.0 - _2098), grassDry.xyz * mix(0.699999988079071044921875, 1.0, _2103), _2115) * exp(_2121 * (1.0 - clamp(_2076, 0.0, 1.0))), (mix(mix(grassRoot.xyz, grassTip.xyz, vec3(0.60000002384185791015625)) * 1.0, grassDry.xyz * 0.87999999523162841796875, _2115) * exp(_2121 * 0.39999997615814208984375)) * mix(mix(grassFar.x, grassFar.y, smoothstep(0.0, 0.7200000286102294921875, _2033)), grassFar.w, _2126), vec3(_2126)) * mix(mix(grassShade[_2154].xyz, grassShade[_2154 + 1].xyz, _2163), mix(grassShade[_2154 + 3].xyz, grassShade[_2154 + 4].xyz, _2163), vec3(_2150.y));
            int _2178 = _1301 / 4;
            int _2181 = _1301 - 4 * (_1301 / 4);
            float _2200;
            if (_2181 < 2)
            {
                float _2192;
                if (_2181 < 1)
                {
                    _2192 = grassWet[_2178].x;
                }
                else
                {
                    _2192 = grassWet[_2178].y;
                }
                _2200 = _2192;
            }
            else
            {
                float _2199;
                if (_2181 < 3)
                {
                    _2199 = grassWet[_2178].z;
                }
                else
                {
                    _2199 = grassWet[_2178].w;
                }
                _2200 = _2199;
            }
            int _2201 = _1304 / 4;
            int _2204 = _1304 - 4 * (_1304 / 4);
            float _2223;
            if (_2204 < 2)
            {
                float _2215;
                if (_2204 < 1)
                {
                    _2215 = grassWet[_2201].x;
                }
                else
                {
                    _2215 = grassWet[_2201].y;
                }
                _2223 = _2215;
            }
            else
            {
                float _2222;
                if (_2204 < 3)
                {
                    _2222 = grassWet[_2201].z;
                }
                else
                {
                    _2222 = grassWet[_2201].w;
                }
                _2223 = _2222;
            }
            int _2225 = _1310 / 4;
            int _2228 = _1310 - 4 * (_1310 / 4);
            float _2247;
            if (_2228 < 2)
            {
                float _2239;
                if (_2228 < 1)
                {
                    _2239 = grassWet[_2225].x;
                }
                else
                {
                    _2239 = grassWet[_2225].y;
                }
                _2247 = _2239;
            }
            else
            {
                float _2246;
                if (_2228 < 3)
                {
                    _2246 = grassWet[_2225].z;
                }
                else
                {
                    _2246 = grassWet[_2225].w;
                }
                _2247 = _2246;
            }
            int _2248 = _1313 / 4;
            int _2251 = _1313 - 4 * (_1313 / 4);
            float _2270;
            if (_2251 < 2)
            {
                float _2262;
                if (_2251 < 1)
                {
                    _2262 = grassWet[_2248].x;
                }
                else
                {
                    _2262 = grassWet[_2248].y;
                }
                _2270 = _2262;
            }
            else
            {
                float _2269;
                if (_2251 < 3)
                {
                    _2269 = grassWet[_2248].z;
                }
                else
                {
                    _2269 = grassWet[_2248].w;
                }
                _2270 = _2269;
            }
            vec4 _2283 = vec4(_2065, 1.0);
            vec4 _2284 = matModel * _2283;
            _2304 = _2284.xyz;
            _2305 = _2027;
            _2306 = vec4(_2177 * mix(vec3(1.0), vec3(0.550000011920928955078125, 0.63999998569488525390625, 0.4699999988079071044921875), vec3(smoothstep(0.0500000007450580596923828125, 0.75, mix(mix(_2200, _2223, _1307), mix(_2247, _2270, _1307), _1317) * (0.699999988079071044921875 + (0.60000002384185791015625 * _1191.w))))), 1.0);
            _2307 = mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * normalize(mix(normalize(_1994 + (_1644 * (0.3499999940395355224609375 * vertexTexCoord.x))), _1357, vec3(mix(0.64999997615814208984375, 0.89999997615814208984375, _1703))));
            _2308 = lightViewProj * _2284;
            _2309 = vec2(0.0);
            _2310 = mvp * _2283;
            break;
        } while(false);
        _2311 = _2304;
        _2312 = _2305;
        _2313 = _2306;
        _2314 = _2307;
        _2315 = _2308;
        _2316 = _2309;
        _2317 = _2310;
        break;
    } while(false);
    pass_TEXCOORD0 = _2311;
    pass_TEXCOORD1 = _2312;
    pass_TEXCOORD2 = _2313;
    pass_TEXCOORD3 = _2314;
    pass_TEXCOORD4 = _2315;
    pass_TEXCOORD5 = _2316;
    gl_Position = _2317;
}
