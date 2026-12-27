// Made from grass.vert.hlsl by tools/build_shaders.py; edit that file instead. bfb46713e0c85c03
float _166;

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
    vec3 _1790;
    vec2 _1791;
    vec4 _1792;
    vec3 _1793;
    vec4 _1794;
    vec2 _1795;
    vec4 _1796;
    do
    {
        if (grassArea.y > 1.5)
        {
            vec4 _193;
            if (vertexTexCoord.z < 1.5)
            {
                bvec4 _188 = bvec4(vertexTexCoord.z < 0.5);
                _193 = vec4(_188.x ? instanceTransform.x : inputInstance1.x, _188.y ? instanceTransform.y : inputInstance1.y, _188.z ? instanceTransform.z : inputInstance1.z, _188.w ? instanceTransform.w : inputInstance1.w);
            }
            else
            {
                bvec4 _191 = bvec4(vertexTexCoord.z < 2.5);
                _193 = vec4(_191.x ? inputInstance2.x : inputInstance3.x, _191.y ? inputInstance2.y : inputInstance3.y, _191.z ? inputInstance2.z : inputInstance3.z, _191.w ? inputInstance2.w : inputInstance3.w);
            }
            vec2 _195 = floor(_193.xy);
            uint _211;
            if (grassArea.z > 0.5)
            {
                _211 = uint((_195.y * 4.0) + _195.x);
            }
            else
            {
                _211 = uint(grassArea.x);
            }
            uint _218 = ((floatBitsToUint(grassPatch.z) + (_211 * 7919u)) * 747796405u) + 2891336453u;
            uint _224 = ((_218 >> (((_218 >> 28u) + 4u) & 31u)) ^ _218) * 277803737u;
            uint _228 = (((_224 >> 22u) ^ _224) * 747796405u) + 2891336453u;
            uint _234 = ((_228 >> (((_228 >> 28u) + 4u) & 31u)) ^ _228) * 277803737u;
            uint _236 = (_234 >> 22u) ^ _234;
            uint _241 = (_236 * 747796405u) + 2891336453u;
            uint _247 = ((_241 >> (((_241 >> 28u) + 4u) & 31u)) ^ _241) * 277803737u;
            uint _249 = (_247 >> 22u) ^ _247;
            uint _255 = (_249 * 747796405u) + 2891336453u;
            uint _261 = ((_255 >> (((_255 >> 28u) + 4u) & 31u)) ^ _255) * 277803737u;
            uint _263 = (_261 >> 22u) ^ _261;
            vec2 _265 = fract((_193.xy - _195) + vec2(float(_236 >> 8u) * 5.9604644775390625e-08, float(_249 >> 8u) * 5.9604644775390625e-08));
            vec2 _272;
            if ((_263 & 1u) != 0u)
            {
                _272 = vec2(1.0) - _265;
            }
            else
            {
                _272 = _265;
            }
            vec2 _279;
            if ((_263 & 2u) != 0u)
            {
                _279 = _272.yx;
            }
            else
            {
                _279 = _272;
            }
            float _288;
            if ((_263 & 4u) != 0u)
            {
                _288 = 1.0 - _279.x;
            }
            else
            {
                _288 = _279.x;
            }
            vec2 _289 = _279;
            _289.x = _288;
            vec2 _295 = vec2(float(_211 % 4u), float(_211 / 4u)) + _289;
            vec2 _296 = clamp(_295, vec2(0.0), vec2(3.999000072479248046875));
            ivec2 _297 = ivec2(_296);
            vec2 _299 = _296 - vec2(_297);
            int _303 = (_297.y * 5) + _297.x;
            vec4 _310 = vec4(_299.x);
            vec4 _321 = mix(mix(grassGround[_303], grassGround[_303 + 1], _310), mix(grassGround[_303 + 5], grassGround[_303 + 6], _310), vec4(_299.y));
            ivec2 _322 = _297 / ivec2(2);
            vec2 _325 = (_296 * 0.5) - vec2(_322);
            int _329 = (_322.y * 3) + _322.x;
            vec3 _338 = vec3(_325.x);
            float _352 = _321.x;
            float _361 = floor(_193.z);
            float _366 = grassPatch.x + _295.x;
            float _370 = grassPatch.y + _295.y;
            vec3 _371 = vec3(_366, _352, _370);
            vec3 _375 = grassEye.xyz - _371;
            float _378 = max(length(_375.xz), 0.001000000047497451305389404296875);
            float _381 = max(_375.y, 0.0) / _378;
            float _389 = clamp(_381 * grassShape.z, grassReach.y, grassReach.z);
            float _403 = (clamp((_389 - _361) / ((0.4000000059604644775390625 * _389) + 1.0), 0.0, 1.0) * (1.0 - smoothstep(0.699999988079071044921875, 1.60000002384185791015625, _381))) * (1.0 - smoothstep(0.60000002384185791015625, 1.0, _378 / grassReach.x));
            float _415 = (grassShape.x * (0.85000002384185791015625 + (0.3499999940395355224609375 * fract(_193.w * 5.30000019073486328125)))) * _403;
            vec2 _434 = mix(mix(grassAir[_329].xyz, grassAir[_329 + 1].xyz, _338), mix(grassAir[_329 + 3].xyz, grassAir[_329 + 4].xyz, _338), vec3(_325.y)).xy * ((((1.0 + (0.300000011920928955078125 * sin((grassTip.w * (5.0 + (4.0 * fract(_193.w * 3.7000000476837158203125)))) + dot((matModel * vec4(_366, _352, _370, 1.0)).xz, vec2(3.099999904632568359375, 2.2999999523162841796875))))) * 0.0900000035762786865234375) * grassShape.w) * _415);
            float _437 = _415 * _415;
            vec2 _442 = _434 * inversesqrt(1.0 + ((1.2999999523162841796875 * dot(_434, _434)) / max(_437, 9.9999999392252902907785028219223e-09)));
            float _453 = ((_193.z - _361) + (grassPatch.w * float(_211))) * 6.283185482025146484375;
            float _454 = sin(_453);
            float _455 = cos(_453);
            vec3 _458 = _371;
            _458.y = _352 - 0.0030000000260770320892333984375;
            vec3 _478 = (_458 + (vec3(_454, 0.0, _455) * (((vertexTexCoord.x * 0.5) * grassShape.y) * min(4.0 * _403, 1.0)))) + vec3((_442.x * vertexTexCoord.y) * vertexTexCoord.y, sqrt(max(_437 - dot(_442, _442), 0.0)) * vertexTexCoord.y, (_442.y * vertexTexCoord.y) * vertexTexCoord.y);
            vec3 _480 = vec3(_455, 0.0, -_454);
            vec3 _487;
            if (dot(_480, _375) < 0.0)
            {
                _487 = -_480;
            }
            else
            {
                _487 = _480;
            }
            float _506;
            if (fract(_193.w * 17.299999237060546875) > 0.5)
            {
                _506 = vertexTexCoord.x;
            }
            else
            {
                _506 = -vertexTexCoord.x;
            }
            vec4 _520 = vec4(_478, 1.0);
            vec4 _521 = matModel * _520;
            vec4 _540 = mvp * _520;
            vec3 _541 = grassEye.xyz - _478;
            vec4 _553 = mvp * vec4(_478 + (_541 * min((0.699999988079071044921875 * grassShape.x) / max(length(_541), 0.001000000047497451305389404296875), 0.5)), 1.0);
            _540.z = (_553.z / max(_553.w, 0.001000000047497451305389404296875)) * _540.w;
            _1790 = _521.xyz;
            _1791 = vec2(((floor(_193.w * 4.0) + 0.5) + (0.5 * _506)) * 0.25, 1.0 - vertexTexCoord.y);
            _1792 = vec4(mix(vec3(0.949999988079071044921875, 0.89999997615814208984375, 0.9700000286102294921875), vec3(0.86000001430511474609375, 0.7799999713897705078125, 0.939999997615814208984375), vec3(smoothstep(2.0, 8.0, _378))) * (grassReach.w * (0.89999997615814208984375 + (0.20000000298023223876953125 * fract(_193.w * 11.8999996185302734375)))), 1.0);
            _1793 = mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * normalize(mix(_487, normalize(vec3(-_321.z, 1.0, -_321.w)), vec3(0.949999988079071044921875)));
            _1794 = lightViewProj * _521;
            _1795 = vec2(0.0);
            _1796 = _540;
            break;
        }
        if (grassArea.w > 0.5)
        {
            vec2 _567 = clamp(vertexTexCoord.xy, vec2(0.0), vec2(3.999000072479248046875));
            ivec2 _568 = ivec2(_567);
            vec2 _570 = _567 - vec2(_568);
            int _574 = (_568.y * 5) + _568.x;
            vec4 _581 = vec4(_570.x);
            vec4 _592 = mix(mix(grassGround[_574], grassGround[_574 + 1], _581), mix(grassGround[_574 + 5], grassGround[_574 + 6], _581), vec4(_570.y));
            ivec2 _593 = _568 / ivec2(2);
            vec2 _596 = (_567 * 0.5) - vec2(_593);
            int _600 = (_593.y * 3) + _593.x;
            vec3 _609 = vec3(_596.x);
            float _623 = _592.x;
            float _624 = _592.y;
            float _635 = grassPatch.x + vertexTexCoord.x;
            float _639 = grassPatch.y + vertexTexCoord.y;
            float _646 = max(length(vec3(_635, _623, _639) - grassEye.xyz), 0.001000000047497451305389404296875);
            float _651 = grassShape.x * _624;
            float _656 = _623 + ((0.006000000052154064178466796875 + (0.0003000000142492353916168212890625 * _646)) * mix(-2.0, 1.0, clamp(_651 * 50.0, 0.0, 1.0)));
            float _659 = clamp(0.100000001490116119384765625 / max(_651, 9.9999997473787516355514526367188e-05), 0.5, 2.0);
            float _672 = min(1.0, ((_659 * grassReach.x) * grassReach.x) / (_646 * _646)) * min(1.0, grassLook.x * max(_659, 1.0));
            float _677 = _646 / grassReach.y;
            float _691;
            if (grassLook.z > 0.0)
            {
                _691 = grassLook.w;
            }
            else
            {
                _691 = grassLook.y;
            }
            vec4 _698 = vec4(_635, _656, _639, 1.0);
            vec4 _701 = matModel * _698;
            vec2 _702 = _701.xz;
            float _703 = smoothstep(0.4000000059604644775390625, 1.0, _677);
            vec2 _704 = _702 * vec2(2.857142925262451171875);
            vec2 _705 = floor(_704);
            vec2 _707 = smoothstep(vec2(0.0), vec2(1.0), _704 - _705);
            ivec2 _708 = ivec2(_705);
            int _709 = _708.x;
            uint _711 = uint(_709) * 73856093u;
            int _712 = _708.y;
            uint _714 = uint(_712) * 19349663u;
            uint _717 = ((_711 ^ _714) * 747796405u) + 2891336453u;
            uint _723 = ((_717 >> (((_717 >> 28u) + 4u) & 31u)) ^ _717) * 277803737u;
            uint _725 = (_723 >> 22u) ^ _723;
            uint _728 = uint(_709 + 1) * 73856093u;
            uint _731 = ((_728 ^ _714) * 747796405u) + 2891336453u;
            uint _737 = ((_731 >> (((_731 >> 28u) + 4u) & 31u)) ^ _731) * 277803737u;
            uint _739 = (_737 >> 22u) ^ _737;
            uint _742 = uint(_712 + 1) * 19349663u;
            uint _745 = ((_711 ^ _742) * 747796405u) + 2891336453u;
            uint _751 = ((_745 >> (((_745 >> 28u) + 4u) & 31u)) ^ _745) * 277803737u;
            uint _753 = (_751 >> 22u) ^ _751;
            uint _756 = ((_728 ^ _742) * 747796405u) + 2891336453u;
            uint _762 = ((_756 >> (((_756 >> 28u) + 4u) & 31u)) ^ _756) * 277803737u;
            uint _764 = (_762 >> 22u) ^ _762;
            vec3 _790 = vec3(_707.x);
            vec3 _798 = mix(mix(mix(vec3(float(_725 & 1023u), float((_725 >> 10u) & 1023u), _166), vec3(float(_739 & 1023u), float((_739 >> 10u) & 1023u), _166), _790), mix(vec3(float(_753 & 1023u), float((_753 >> 10u) & 1023u), _166), vec3(float(_764 & 1023u), float((_764 >> 10u) & 1023u), _166), _790), vec3(_707.y)) * vec3(0.000977517105638980865478515625), vec3(0.5), vec3(_703));
            float _810 = grassRoot.w * ((0.5 * _798.y) - 0.25);
            float _831 = ((-0.5) * grassReach.w) * _624;
            vec3 _852 = mix((mix((mix(grassRoot.xyz, grassTip.xyz, vec3(0.60000002384185791015625)) * (1.0 + (grassRoot.w * ((0.5 * _798.x) - 0.25)))) * vec3(1.0 + _810, 1.0, 1.0 - _810), grassDry.xyz * 0.87999999523162841796875, vec3(mix(mix(grassAir[_600].xyz, grassAir[_600 + 1].xyz, _609), mix(grassAir[_600 + 3].xyz, grassAir[_600 + 4].xyz, _609), vec3(_596.y)).z)) * exp(_831 * 0.39999997615814208984375)) * mix(mix(grassFar.x, grassFar.y, smoothstep(0.0, 0.7200000286102294921875, (grassEye.y - _656) / _646)), grassFar.w, _703), grassRoot.xyz * exp(_831), vec3(clamp((_672 * (1.0 - smoothstep(0.300000011920928955078125, 1.0, _677))) * min(1.0 / max(_672, 9.9999999747524270787835121154785e-07), _691), 0.0, 1.0) * grassFar.z));
            vec2 _854 = clamp(vertexTexCoord.xy * 0.5, vec2(0.0), vec2(1.99899995326995849609375));
            ivec2 _855 = ivec2(_854);
            vec2 _857 = _854 - vec2(_855);
            int _861 = (_855.y * 3) + _855.x;
            vec3 _870 = vec3(_857.x);
            vec3 _884 = _852 * mix(mix(grassShade[_861].xyz, grassShade[_861 + 1].xyz, _870), mix(grassShade[_861 + 3].xyz, grassShade[_861 + 4].xyz, _870), vec3(_857.y));
            vec4 _889 = vec4(_884, 1.0);
            _889.w = 1.0 - _703;
            _1790 = _701.xyz;
            _1791 = _702;
            _1792 = _889;
            _1793 = mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * normalize(vec3(-_592.z, 1.0, -_592.w));
            _1794 = lightViewProj * _701;
            _1795 = vec2(0.0);
            _1796 = mvp * _698;
            break;
        }
        vec3 _1783;
        vec2 _1784;
        vec4 _1785;
        vec3 _1786;
        vec4 _1787;
        vec2 _1788;
        vec4 _1789;
        do
        {
            vec4 _919;
            if (vertexTexCoord.z < 1.5)
            {
                bvec4 _914 = bvec4(vertexTexCoord.z < 0.5);
                _919 = vec4(_914.x ? instanceTransform.x : inputInstance1.x, _914.y ? instanceTransform.y : inputInstance1.y, _914.z ? instanceTransform.z : inputInstance1.z, _914.w ? instanceTransform.w : inputInstance1.w);
            }
            else
            {
                bvec4 _917 = bvec4(vertexTexCoord.z < 2.5);
                _919 = vec4(_917.x ? inputInstance2.x : inputInstance3.x, _917.y ? inputInstance2.y : inputInstance3.y, _917.z ? inputInstance2.z : inputInstance3.z, _917.w ? inputInstance2.w : inputInstance3.w);
            }
            vec2 _921 = floor(_919.xy);
            uint _937;
            if (grassArea.z > 0.5)
            {
                _937 = uint((_921.y * 4.0) + _921.x);
            }
            else
            {
                _937 = uint(grassArea.x);
            }
            uint _944 = ((floatBitsToUint(grassPatch.z) + (_937 * 7919u)) * 747796405u) + 2891336453u;
            uint _950 = ((_944 >> (((_944 >> 28u) + 4u) & 31u)) ^ _944) * 277803737u;
            uint _954 = (((_950 >> 22u) ^ _950) * 747796405u) + 2891336453u;
            uint _960 = ((_954 >> (((_954 >> 28u) + 4u) & 31u)) ^ _954) * 277803737u;
            uint _962 = (_960 >> 22u) ^ _960;
            uint _967 = (_962 * 747796405u) + 2891336453u;
            uint _973 = ((_967 >> (((_967 >> 28u) + 4u) & 31u)) ^ _967) * 277803737u;
            uint _975 = (_973 >> 22u) ^ _973;
            uint _981 = (_975 * 747796405u) + 2891336453u;
            uint _987 = ((_981 >> (((_981 >> 28u) + 4u) & 31u)) ^ _981) * 277803737u;
            uint _989 = (_987 >> 22u) ^ _987;
            vec2 _991 = fract((_919.xy - _921) + vec2(float(_962 >> 8u) * 5.9604644775390625e-08, float(_975 >> 8u) * 5.9604644775390625e-08));
            vec2 _998;
            if ((_989 & 1u) != 0u)
            {
                _998 = vec2(1.0) - _991;
            }
            else
            {
                _998 = _991;
            }
            vec2 _1005;
            if ((_989 & 2u) != 0u)
            {
                _1005 = _998.yx;
            }
            else
            {
                _1005 = _998;
            }
            float _1014;
            if ((_989 & 4u) != 0u)
            {
                _1014 = 1.0 - _1005.x;
            }
            else
            {
                _1014 = _1005.x;
            }
            vec2 _1015 = _1005;
            _1015.x = _1014;
            vec2 _1021 = vec2(float(_937 % 4u), float(_937 / 4u)) + _1015;
            vec2 _1022 = clamp(_1021, vec2(0.0), vec2(3.999000072479248046875));
            ivec2 _1023 = ivec2(_1022);
            vec2 _1025 = _1022 - vec2(_1023);
            int _1029 = (_1023.y * 5) + _1023.x;
            vec4 _1036 = vec4(_1025.x);
            vec4 _1047 = mix(mix(grassGround[_1029], grassGround[_1029 + 1], _1036), mix(grassGround[_1029 + 5], grassGround[_1029 + 6], _1036), vec4(_1025.y));
            ivec2 _1048 = _1023 / ivec2(2);
            vec2 _1051 = (_1022 * 0.5) - vec2(_1048);
            int _1055 = (_1048.y * 3) + _1048.x;
            vec3 _1064 = vec3(_1051.x);
            vec3 _1077 = mix(mix(grassAir[_1055].xyz, grassAir[_1055 + 1].xyz, _1064), mix(grassAir[_1055 + 3].xyz, grassAir[_1055 + 4].xyz, _1064), vec3(_1051.y));
            float _1078 = _1047.x;
            float _1079 = _1047.y;
            vec3 _1085 = normalize(vec3(-_1047.z, 1.0, -_1047.w));
            float _1087 = _1077.z;
            float _1089 = floor(_919.z);
            float _1097 = grassPatch.x + _1021.x;
            float _1101 = grassPatch.y + _1021.y;
            vec3 _1102 = vec3(_1097, _1078, _1101);
            float _1108 = max(length(_1102 - grassEye.xyz), 0.001000000047497451305389404296875);
            float _1111 = _1078 + ((0.0003000000142492353916168212890625 * _1108) + 0.003999999724328517913818359375);
            vec3 _1112 = _1102;
            _1112.y = _1111;
            float _1115 = grassShape.x * _1079;
            float _1118 = clamp(0.100000001490116119384765625 / max(_1115, 9.9999997473787516355514526367188e-05), 0.5, 2.0);
            float _1131 = min(1.0, ((_1118 * grassReach.x) * grassReach.x) / (_1108 * _1108)) * min(1.0, grassLook.x * max(_1118, 1.0));
            float _1136 = _1108 / grassReach.y;
            bool _1142 = grassLook.z > 0.0;
            float _1150;
            if (_1142)
            {
                _1150 = grassLook.w;
            }
            else
            {
                _1150 = grassLook.y;
            }
            float _1151 = min(1.0 / max(_1131, 9.9999999747524270787835121154785e-07), _1150);
            float _1154 = (_1131 * (1.0 - smoothstep(0.300000011920928955078125, 1.0, _1136))) * grassReach.z;
            bool _1155 = grassArea.y > 0.5;
            float _1163;
            if (grassArea.y < (-0.5))
            {
                _1163 = 0.0;
            }
            else
            {
                _1163 = smoothstep(4.0 * grassReach.x, 6.0 * grassReach.x, _1108);
            }
            float _1168;
            if (_1155)
            {
                _1168 = _1154 * 0.0625;
            }
            else
            {
                _1168 = _1154;
            }
            float _1178;
            if (_1155)
            {
                _1178 = _1163;
            }
            else
            {
                _1178 = 1.0 - _1163;
            }
            float _1179 = clamp((_1168 - _1089) / ((0.60000002384185791015625 * _1168) + 1.0), 0.0, 1.0) * _1178;
            if (_1179 <= 0.0)
            {
                _1783 = vec3(0.0);
                _1784 = vec2(0.0);
                _1785 = vec4(0.0);
                _1786 = vec3(0.0);
                _1787 = vec4(0.0);
                _1788 = vec2(0.0);
                _1789 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1187 = (matModel * vec4(_1097, _1111, _1101, 1.0)).xz;
            vec2 _1188 = _1187 * vec2(2.857142925262451171875);
            vec2 _1189 = floor(_1188);
            vec2 _1191 = smoothstep(vec2(0.0), vec2(1.0), _1188 - _1189);
            ivec2 _1192 = ivec2(_1189);
            int _1193 = _1192.x;
            uint _1195 = uint(_1193) * 73856093u;
            int _1196 = _1192.y;
            uint _1198 = uint(_1196) * 19349663u;
            uint _1201 = ((_1195 ^ _1198) * 747796405u) + 2891336453u;
            uint _1207 = ((_1201 >> (((_1201 >> 28u) + 4u) & 31u)) ^ _1201) * 277803737u;
            uint _1209 = (_1207 >> 22u) ^ _1207;
            uint _1212 = uint(_1193 + 1) * 73856093u;
            uint _1215 = ((_1212 ^ _1198) * 747796405u) + 2891336453u;
            uint _1221 = ((_1215 >> (((_1215 >> 28u) + 4u) & 31u)) ^ _1215) * 277803737u;
            uint _1223 = (_1221 >> 22u) ^ _1221;
            uint _1226 = uint(_1196 + 1) * 19349663u;
            uint _1229 = ((_1195 ^ _1226) * 747796405u) + 2891336453u;
            uint _1235 = ((_1229 >> (((_1229 >> 28u) + 4u) & 31u)) ^ _1229) * 277803737u;
            uint _1237 = (_1235 >> 22u) ^ _1235;
            uint _1240 = ((_1212 ^ _1226) * 747796405u) + 2891336453u;
            uint _1246 = ((_1240 >> (((_1240 >> 28u) + 4u) & 31u)) ^ _1240) * 277803737u;
            uint _1248 = (_1246 >> 22u) ^ _1246;
            vec3 _1282 = vec3(_1191.x);
            vec3 _1288 = mix(mix(vec3(float(_1209 & 1023u), float((_1209 >> 10u) & 1023u), float(_1209 >> 22u)), vec3(float(_1223 & 1023u), float((_1223 >> 10u) & 1023u), float(_1223 >> 22u)), _1282), mix(vec3(float(_1237 & 1023u), float((_1237 >> 10u) & 1023u), float(_1237 >> 22u)), vec3(float(_1248 & 1023u), float((_1248 >> 10u) & 1023u), float(_1248 >> 22u)), _1282), vec3(_1191.y)) * vec3(0.000977517105638980865478515625);
            float _1294;
            if (_1155)
            {
                _1294 = 1.39999997615814208984375;
            }
            else
            {
                _1294 = 0.60000002384185791015625 + (0.800000011920928955078125 * _919.w);
            }
            float _1300 = ((_1115 * _1294) * _1179) * (0.699999988079071044921875 + (0.60000002384185791015625 * _1288.z));
            float _1303 = grassShape.y * _1151;
            float _1304 = _1303 * _1179;
            float _1310 = ((_919.z - _1089) + (grassPatch.w * float(_937))) * 6.283185482025146484375;
            float _1313 = _1288.y;
            float _1314 = _1313 * 12.56637096405029296875;
            vec3 _1323 = normalize(vec3((0.800000011920928955078125 * sin(_1314)) - sin(_1310), 0.0, cos(_1310) + (0.800000011920928955078125 * cos(_1314))) + vec3(9.9999997473787516355514526367188e-05, 0.0, 0.0));
            vec3 _1327 = vec3(_1323.z, 0.0, -_1323.x);
            vec2 _1341;
            if (_1155)
            {
                _1341 = vec2(0.0);
            }
            else
            {
                _1341 = _1323.xz * ((grassShape.z * _1300) * (0.4000000059604644775390625 + (0.60000002384185791015625 * fract(_919.w * 7.30000019073486328125))));
            }
            vec2 _1361 = _1341 + (_1077.xy * ((((1.0 + (0.300000011920928955078125 * sin((grassTip.w * (5.0 + (4.0 * fract(_919.w * 3.7000000476837158203125)))) + dot(_1187, vec2(3.099999904632568359375, 2.2999999523162841796875))))) * 0.0900000035762786865234375) * grassShape.w) * _1300));
            float _1364 = _1300 * _1300;
            vec2 _1369 = _1361 * inversesqrt(1.0 + ((1.2999999523162841796875 * dot(_1361, _1361)) / max(_1364, 9.9999999392252902907785028219223e-09)));
            float _1373 = sqrt(max(_1364 - dot(_1369, _1369), 0.0));
            vec3 _1374 = grassEye.xyz - _1112;
            vec3 _1378 = _1374 / vec3(max(length(_1374), 9.9999997473787516355514526367188e-05));
            vec3 _1379 = _1374;
            _1379.y = 0.0;
            vec3 _1381 = normalize(_1379 + vec3(9.9999997473787516355514526367188e-05, 0.0, 0.0));
            float _1386 = smoothstep(10.0, 3.0, (_1300 * grassEye.w) / _1108);
            if (_1155)
            {
                float _1389 = mix(vertexTexCoord.y, 0.60000002384185791015625, _1386);
                float _1400 = grassRoot.w * ((0.5 * _1313) - 0.25);
                float _1405 = min(_1389, 1.5);
                float _1431 = sqrt(16.0 / max(_1154, 0.001000000047497451305389404296875));
                vec2 _1433 = clamp(_1021 * 0.5, vec2(0.0), vec2(1.99899995326995849609375));
                ivec2 _1434 = ivec2(_1433);
                vec2 _1436 = _1433 - vec2(_1434);
                int _1440 = (_1434.y * 3) + _1434.x;
                vec3 _1449 = vec3(_1436.x);
                vec3 _1463 = (mix((mix(grassRoot.xyz, grassTip.xyz, vec3(_1405)) * (1.0 + (grassRoot.w * ((0.5 * _1288.x) - 0.25)))) * vec3(1.0 + _1400, 1.0, 1.0 - _1400), grassDry.xyz * mix(0.699999988079071044921875, 1.0, _1405), vec3(_1087)) * exp((((-0.5) * grassReach.w) * _1079) * (1.0 - clamp(_1389, 0.0, 1.0)))) * mix(mix(grassShade[_1440].xyz, grassShade[_1440 + 1].xyz, _1449), mix(grassShade[_1440 + 3].xyz, grassShade[_1440 + 4].xyz, _1449), vec3(_1436.y));
                bool _1467 = fract(vertexTexCoord.z) > 0.100000001490116119384765625;
                bvec3 _1468 = bvec3(_1467);
                vec3 _1469 = vec3(_1468.x ? _1323.x : _1327.x, _1468.y ? _1323.y : _1327.y, _1468.z ? _1323.z : _1327.z);
                vec3 _1485 = vec3(_1469.z, 0.0, -_1469.x);
                vec3 _1492;
                if (dot(_1485, _1381) < 0.0)
                {
                    _1492 = -_1485;
                }
                else
                {
                    _1492 = _1485;
                }
                float _1498;
                if (_919.w > 0.5)
                {
                    _1498 = vertexTexCoord.x;
                }
                else
                {
                    _1498 = -vertexTexCoord.x;
                }
                vec4 _1517 = vec4((_1112 + (_1469 * (vertexTexCoord.x * ((0.5 * _1431) * _1179)))) + vec3((_1369.x * vertexTexCoord.y) * vertexTexCoord.y, _1373 * vertexTexCoord.y, (_1369.y * vertexTexCoord.y) * vertexTexCoord.y), 1.0);
                vec4 _1518 = matModel * _1517;
                _1783 = _1518.xyz;
                _1784 = vec2(((((_1498 * 0.5) * _1431) / (9.6000003814697265625 * max(_1303, 9.9999997473787516355514526367188e-06))) + (_919.w * 7.0)) + (_1467 ? 0.5 : 0.0), 1.0 - vertexTexCoord.y);
                _1785 = vec4(_1463, 1.0);
                _1786 = mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * normalize(mix(_1492, _1085, vec3(mix(0.5, 0.89999997615814208984375, _1386))));
                _1787 = lightViewProj * _1518;
                _1788 = vec2(0.0);
                _1789 = mvp * _1517;
                break;
            }
            float _1538 = _1369.x;
            float _1539 = _1369.y;
            vec3 _1541 = _1112 + vec3(_1538, _1373, _1539);
            vec3 _1546 = _1112 + vec3(0.100000001490116119384765625 * _1538, 0.75 * _1373, 0.100000001490116119384765625 * _1539);
            vec3 _1553 = vec3(vertexTexCoord.y);
            vec3 _1558 = vec3(1.0 - smoothstep(0.25 * grassDry.w, grassDry.w, _1108));
            vec3 _1560 = _1541 - _1112;
            vec3 _1565 = mix(_1560 * 0.5, mix(_1546 - _1112, _1541 - _1546, _1553), _1558);
            vec3 _1569 = normalize(cross(_1327, _1565) + (_1323 * 9.9999997473787516355514526367188e-05));
            vec3 _1575;
            if (dot(_1569, _1381) < 0.0)
            {
                _1575 = -_1569;
            }
            else
            {
                _1575 = _1569;
            }
            float _1581 = 1.0 - vertexTexCoord.y;
            float _1582 = (0.5 * _1304) * _1581;
            bool _1586;
            if (_1142)
            {
                _1586 = _1151 > 2.5;
            }
            else
            {
                _1586 = false;
            }
            vec2 _1608;
            vec3 _1609;
            float _1610;
            if (_1586)
            {
                float _1594 = (vertexTexCoord.x * _1304) * _1581;
                _1608 = vec2(_1594 / (6.0 * max(grassShape.y, (grassLook.z * _1108) / grassEye.w)), mix(0.0078125, 0.9700000286102294921875, vertexTexCoord.y));
                _1609 = (_1112 + (_1327 * _1594)) + (_1560 * (2.0 * vertexTexCoord.y));
                _1610 = _1304 * _1581;
            }
            else
            {
                _1608 = vec2(0.75, 0.0078125);
                _1609 = mix(mix(_1112, _1541, _1553), mix(mix(_1112, _1546, _1553), mix(_1546, _1541, _1553), _1553), _1558) + (_1327 * (vertexTexCoord.x * _1582));
                _1610 = _1582;
            }
            float _1614 = _1378.y;
            vec3 _1619 = normalize(cross(_1565, _1378) + vec3(9.9999999747524270787835121154785e-07, 0.0, 0.0));
            vec3 _1626;
            if (dot(_1327, _1619) < 0.0)
            {
                _1626 = -_1619;
            }
            else
            {
                _1626 = _1619;
            }
            vec3 _1646 = _1609 + (_1626 * (vertexTexCoord.x * max(((_1610 * 0.60000002384185791015625) * (1.0 - abs(dot(_1323, _1381)))) * (1.0 - smoothstep(0.5, 0.89999997615814208984375, abs(_1614))), ((0.5 * min(((1.2000000476837158203125 * _1108) / grassEye.w) * _1179, 0.800000011920928955078125 * _1304)) * min(4.0 * _1581, 1.0)) - (_1610 * dot(_1327, _1626)))));
            float _1655;
            if (_1586)
            {
                _1655 = 2.0 * vertexTexCoord.y;
            }
            else
            {
                _1655 = vertexTexCoord.y;
            }
            float _1656 = 1.0 - _1386;
            float _1657 = mix(_1655, 0.60000002384185791015625, _1386);
            float _1679 = grassRoot.w * ((((_1656 * 0.800000011920928955078125) * (fract(_919.w * 9.1000003814697265625) - 0.5)) + (0.5 * _1313)) - 0.25);
            float _1684 = min(_1657, 1.5);
            vec3 _1696 = vec3(_1087);
            float _1702 = ((-0.5) * grassReach.w) * _1079;
            float _1707 = smoothstep(0.4000000059604644775390625, 1.0, _1136);
            vec2 _1728 = clamp(_1021 * 0.5, vec2(0.0), vec2(1.99899995326995849609375));
            ivec2 _1729 = ivec2(_1728);
            vec2 _1731 = _1728 - vec2(_1729);
            int _1735 = (_1729.y * 3) + _1729.x;
            vec3 _1744 = vec3(_1731.x);
            vec3 _1758 = mix(mix((mix(grassRoot.xyz, grassTip.xyz, vec3(_1684)) * (1.0 + (grassRoot.w * (((_1656 * (fract(_919.w * 13.69999980926513671875) - 0.5)) + (0.5 * _1288.x)) - 0.25)))) * vec3(1.0 + _1679, 1.0, 1.0 - _1679), grassDry.xyz * mix(0.699999988079071044921875, 1.0, _1684), _1696) * exp(_1702 * (1.0 - clamp(_1657, 0.0, 1.0))), (mix(mix(grassRoot.xyz, grassTip.xyz, vec3(0.60000002384185791015625)) * 1.0, grassDry.xyz * 0.87999999523162841796875, _1696) * exp(_1702 * 0.39999997615814208984375)) * mix(mix(grassFar.x, grassFar.y, smoothstep(0.0, 0.7200000286102294921875, _1614)), grassFar.w, _1707), vec3(_1707)) * mix(mix(grassShade[_1735].xyz, grassShade[_1735 + 1].xyz, _1744), mix(grassShade[_1735 + 3].xyz, grassShade[_1735 + 4].xyz, _1744), vec3(_1731.y));
            vec4 _1762 = vec4(_1646, 1.0);
            vec4 _1763 = matModel * _1762;
            _1783 = _1763.xyz;
            _1784 = _1608;
            _1785 = vec4(_1758, 1.0);
            _1786 = mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * normalize(mix(normalize(_1575 + (_1327 * (0.3499999940395355224609375 * vertexTexCoord.x))), _1085, vec3(mix(0.64999997615814208984375, 0.89999997615814208984375, _1386))));
            _1787 = lightViewProj * _1763;
            _1788 = vec2(0.0);
            _1789 = mvp * _1762;
            break;
        } while(false);
        _1790 = _1783;
        _1791 = _1784;
        _1792 = _1785;
        _1793 = _1786;
        _1794 = _1787;
        _1795 = _1788;
        _1796 = _1789;
        break;
    } while(false);
    pass_TEXCOORD0 = _1790;
    pass_TEXCOORD1 = _1791;
    pass_TEXCOORD2 = _1792;
    pass_TEXCOORD3 = _1793;
    pass_TEXCOORD4 = _1794;
    pass_TEXCOORD5 = _1795;
    gl_Position = _1796;
}
