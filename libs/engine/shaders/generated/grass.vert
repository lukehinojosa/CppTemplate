// Made from grass.vert.hlsl by tools/build_shaders.py; edit that file instead. cb5fad8f50f703d8
float _176;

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
    vec3 _1875;
    vec2 _1876;
    vec4 _1877;
    vec3 _1878;
    vec4 _1879;
    vec2 _1880;
    vec4 _1881;
    do
    {
        if (grassArea.y > 1.5)
        {
            vec4 _203;
            if (vertexTexCoord.z < 1.5)
            {
                bvec4 _198 = bvec4(vertexTexCoord.z < 0.5);
                _203 = vec4(_198.x ? instanceTransform.x : inputInstance1.x, _198.y ? instanceTransform.y : inputInstance1.y, _198.z ? instanceTransform.z : inputInstance1.z, _198.w ? instanceTransform.w : inputInstance1.w);
            }
            else
            {
                bvec4 _201 = bvec4(vertexTexCoord.z < 2.5);
                _203 = vec4(_201.x ? inputInstance2.x : inputInstance3.x, _201.y ? inputInstance2.y : inputInstance3.y, _201.z ? inputInstance2.z : inputInstance3.z, _201.w ? inputInstance2.w : inputInstance3.w);
            }
            vec2 _205 = floor(_203.xy);
            uint _221;
            if (grassArea.z > 0.5)
            {
                _221 = uint((_205.y * 4.0) + _205.x);
            }
            else
            {
                _221 = uint(grassArea.x);
            }
            uint _228 = ((floatBitsToUint(grassPatch.z) + (_221 * 7919u)) * 747796405u) + 2891336453u;
            uint _234 = ((_228 >> (((_228 >> 28u) + 4u) & 31u)) ^ _228) * 277803737u;
            uint _238 = (((_234 >> 22u) ^ _234) * 747796405u) + 2891336453u;
            uint _244 = ((_238 >> (((_238 >> 28u) + 4u) & 31u)) ^ _238) * 277803737u;
            uint _246 = (_244 >> 22u) ^ _244;
            uint _251 = (_246 * 747796405u) + 2891336453u;
            uint _257 = ((_251 >> (((_251 >> 28u) + 4u) & 31u)) ^ _251) * 277803737u;
            uint _259 = (_257 >> 22u) ^ _257;
            uint _265 = (_259 * 747796405u) + 2891336453u;
            uint _271 = ((_265 >> (((_265 >> 28u) + 4u) & 31u)) ^ _265) * 277803737u;
            uint _273 = (_271 >> 22u) ^ _271;
            vec2 _275 = fract((_203.xy - _205) + vec2(float(_246 >> 8u) * 5.9604644775390625e-08, float(_259 >> 8u) * 5.9604644775390625e-08));
            vec2 _282;
            if ((_273 & 1u) != 0u)
            {
                _282 = vec2(1.0) - _275;
            }
            else
            {
                _282 = _275;
            }
            vec2 _289;
            if ((_273 & 2u) != 0u)
            {
                _289 = _282.yx;
            }
            else
            {
                _289 = _282;
            }
            float _298;
            if ((_273 & 4u) != 0u)
            {
                _298 = 1.0 - _289.x;
            }
            else
            {
                _298 = _289.x;
            }
            vec2 _299 = _289;
            _299.x = _298;
            vec2 _305 = vec2(float(_221 % 4u), float(_221 / 4u)) + _299;
            vec2 _306 = clamp(_305, vec2(0.0), vec2(3.999000072479248046875));
            ivec2 _307 = ivec2(_306);
            vec2 _309 = _306 - vec2(_307);
            int _313 = (_307.y * 5) + _307.x;
            vec4 _320 = vec4(_309.x);
            vec4 _331 = mix(mix(grassGround[_313], grassGround[_313 + 1], _320), mix(grassGround[_313 + 5], grassGround[_313 + 6], _320), vec4(_309.y));
            ivec2 _332 = _307 / ivec2(2);
            vec2 _335 = (_306 * 0.5) - vec2(_332);
            int _339 = (_332.y * 3) + _332.x;
            vec3 _348 = vec3(_335.x);
            float _362 = _331.x;
            float _371 = floor(_203.z);
            float _376 = grassPatch.x + _305.x;
            float _380 = grassPatch.y + _305.y;
            vec3 _381 = vec3(_376, _362, _380);
            vec3 _385 = grassEye.xyz - _381;
            float _388 = max(length(_385.xz), 0.001000000047497451305389404296875);
            float _391 = max(_385.y, 0.0) / _388;
            float _399 = clamp(_391 * grassShape.z, grassReach.y, grassReach.z);
            float _413 = (clamp((_399 - _371) / ((0.4000000059604644775390625 * _399) + 1.0), 0.0, 1.0) * (1.0 - smoothstep(0.699999988079071044921875, 1.60000002384185791015625, _391))) * (1.0 - smoothstep(0.60000002384185791015625, 1.0, _388 / grassReach.x));
            float _425 = (grassShape.x * (0.85000002384185791015625 + (0.3499999940395355224609375 * fract(_203.w * 5.30000019073486328125)))) * _413;
            vec2 _444 = mix(mix(grassAir[_339].xyz, grassAir[_339 + 1].xyz, _348), mix(grassAir[_339 + 3].xyz, grassAir[_339 + 4].xyz, _348), vec3(_335.y)).xy * ((((1.0 + (0.300000011920928955078125 * sin((grassTip.w * (5.0 + (4.0 * fract(_203.w * 3.7000000476837158203125)))) + dot((matModel * vec4(_376, _362, _380, 1.0)).xz, vec2(3.099999904632568359375, 2.2999999523162841796875))))) * 0.0900000035762786865234375) * grassShape.w) * _425);
            float _447 = _425 * _425;
            vec2 _452 = _444 * inversesqrt(1.0 + ((1.2999999523162841796875 * dot(_444, _444)) / max(_447, 9.9999999392252902907785028219223e-09)));
            float _463 = ((_203.z - _371) + (grassPatch.w * float(_221))) * 6.283185482025146484375;
            float _464 = sin(_463);
            float _465 = cos(_463);
            vec3 _468 = _381;
            _468.y = _362 - 0.0030000000260770320892333984375;
            vec3 _488 = (_468 + (vec3(_464, 0.0, _465) * (((vertexTexCoord.x * 0.5) * grassShape.y) * min(4.0 * _413, 1.0)))) + vec3((_452.x * vertexTexCoord.y) * vertexTexCoord.y, sqrt(max(_447 - dot(_452, _452), 0.0)) * vertexTexCoord.y, (_452.y * vertexTexCoord.y) * vertexTexCoord.y);
            vec3 _490 = vec3(_465, 0.0, -_464);
            vec3 _497;
            if (dot(_490, _385) < 0.0)
            {
                _497 = -_490;
            }
            else
            {
                _497 = _490;
            }
            float _516;
            if (fract(_203.w * 17.299999237060546875) > 0.5)
            {
                _516 = vertexTexCoord.x;
            }
            else
            {
                _516 = -vertexTexCoord.x;
            }
            vec4 _530 = vec4(_488, 1.0);
            vec4 _531 = matModel * _530;
            vec4 _550 = mvp * _530;
            vec3 _551 = grassEye.xyz - _488;
            vec4 _563 = mvp * vec4(_488 + (_551 * min((0.699999988079071044921875 * grassShape.x) / max(length(_551), 0.001000000047497451305389404296875), 0.5)), 1.0);
            _550.z = (_563.z / max(_563.w, 0.001000000047497451305389404296875)) * _550.w;
            _1875 = _531.xyz;
            _1876 = vec2(((floor(_203.w * 4.0) + 0.5) + (0.5 * _516)) * 0.25, 1.0 - vertexTexCoord.y);
            _1877 = vec4(mix(vec3(0.949999988079071044921875, 0.89999997615814208984375, 0.9700000286102294921875), vec3(0.86000001430511474609375, 0.7799999713897705078125, 0.939999997615814208984375), vec3(smoothstep(2.0, 8.0, _388))) * (grassReach.w * (0.89999997615814208984375 + (0.20000000298023223876953125 * fract(_203.w * 11.8999996185302734375)))), 1.0);
            _1878 = mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * normalize(mix(_497, normalize(vec3(-_331.z, 1.0, -_331.w)), vec3(0.949999988079071044921875)));
            _1879 = lightViewProj * _531;
            _1880 = vec2(0.0);
            _1881 = _550;
            break;
        }
        if (grassArea.w > 0.5)
        {
            vec2 _577 = clamp(vertexTexCoord.xy, vec2(0.0), vec2(3.999000072479248046875));
            ivec2 _578 = ivec2(_577);
            vec2 _580 = _577 - vec2(_578);
            int _584 = (_578.y * 5) + _578.x;
            vec4 _591 = vec4(_580.x);
            vec4 _602 = mix(mix(grassGround[_584], grassGround[_584 + 1], _591), mix(grassGround[_584 + 5], grassGround[_584 + 6], _591), vec4(_580.y));
            ivec2 _603 = _578 / ivec2(2);
            vec2 _606 = (_577 * 0.5) - vec2(_603);
            int _610 = (_603.y * 3) + _603.x;
            vec3 _619 = vec3(_606.x);
            float _633 = _602.x;
            float _634 = _602.y;
            float _645 = grassPatch.x + vertexTexCoord.x;
            float _649 = grassPatch.y + vertexTexCoord.y;
            float _656 = max(length(vec3(_645, _633, _649) - grassEye.xyz), 0.001000000047497451305389404296875);
            float _661 = grassShape.x * _634;
            int _672 = (int(vertexTexCoord.y + 0.5) * 5) + int(vertexTexCoord.x + 0.5);
            int _673 = _672 / 4;
            int _676 = _672 - 4 * (_672 / 4);
            float _695;
            if (_676 < 2)
            {
                float _687;
                if (_676 < 1)
                {
                    _687 = grassSink[_673].x;
                }
                else
                {
                    _687 = grassSink[_673].y;
                }
                _695 = _687;
            }
            else
            {
                float _694;
                if (_676 < 3)
                {
                    _694 = grassSink[_673].z;
                }
                else
                {
                    _694 = grassSink[_673].w;
                }
                _695 = _694;
            }
            float _696 = (_633 + ((0.006000000052154064178466796875 + (0.0003000000142492353916168212890625 * _656)) * mix(-2.0, 1.0, clamp(_661 * 50.0, 0.0, 1.0)))) - _695;
            float _699 = clamp(0.100000001490116119384765625 / max(_661, 9.9999997473787516355514526367188e-05), 0.5, 2.0);
            float _712 = min(1.0, ((_699 * grassReach.x) * grassReach.x) / (_656 * _656)) * min(1.0, grassLook.x * max(_699, 1.0));
            float _717 = _656 / grassReach.y;
            float _731;
            if (grassLook.z > 0.0)
            {
                _731 = grassLook.w;
            }
            else
            {
                _731 = grassLook.y;
            }
            vec4 _738 = vec4(_645, _696, _649, 1.0);
            vec4 _741 = matModel * _738;
            vec2 _742 = _741.xz;
            float _743 = smoothstep(0.4000000059604644775390625, 1.0, _717);
            vec2 _744 = _742 * vec2(2.857142925262451171875);
            vec2 _745 = floor(_744);
            vec2 _747 = smoothstep(vec2(0.0), vec2(1.0), _744 - _745);
            ivec2 _748 = ivec2(_745);
            int _749 = _748.x;
            uint _751 = uint(_749) * 73856093u;
            int _752 = _748.y;
            uint _754 = uint(_752) * 19349663u;
            uint _757 = ((_751 ^ _754) * 747796405u) + 2891336453u;
            uint _763 = ((_757 >> (((_757 >> 28u) + 4u) & 31u)) ^ _757) * 277803737u;
            uint _765 = (_763 >> 22u) ^ _763;
            uint _768 = uint(_749 + 1) * 73856093u;
            uint _771 = ((_768 ^ _754) * 747796405u) + 2891336453u;
            uint _777 = ((_771 >> (((_771 >> 28u) + 4u) & 31u)) ^ _771) * 277803737u;
            uint _779 = (_777 >> 22u) ^ _777;
            uint _782 = uint(_752 + 1) * 19349663u;
            uint _785 = ((_751 ^ _782) * 747796405u) + 2891336453u;
            uint _791 = ((_785 >> (((_785 >> 28u) + 4u) & 31u)) ^ _785) * 277803737u;
            uint _793 = (_791 >> 22u) ^ _791;
            uint _796 = ((_768 ^ _782) * 747796405u) + 2891336453u;
            uint _802 = ((_796 >> (((_796 >> 28u) + 4u) & 31u)) ^ _796) * 277803737u;
            uint _804 = (_802 >> 22u) ^ _802;
            vec3 _830 = vec3(_747.x);
            vec3 _838 = mix(mix(mix(vec3(float(_765 & 1023u), float((_765 >> 10u) & 1023u), _176), vec3(float(_779 & 1023u), float((_779 >> 10u) & 1023u), _176), _830), mix(vec3(float(_793 & 1023u), float((_793 >> 10u) & 1023u), _176), vec3(float(_804 & 1023u), float((_804 >> 10u) & 1023u), _176), _830), vec3(_747.y)) * vec3(0.000977517105638980865478515625), vec3(0.5), vec3(_743));
            float _850 = grassRoot.w * ((0.5 * _838.y) - 0.25);
            float _871 = ((-0.5) * grassReach.w) * _634;
            vec3 _892 = mix((mix((mix(grassRoot.xyz, grassTip.xyz, vec3(0.60000002384185791015625)) * (1.0 + (grassRoot.w * ((0.5 * _838.x) - 0.25)))) * vec3(1.0 + _850, 1.0, 1.0 - _850), grassDry.xyz * 0.87999999523162841796875, vec3(mix(mix(grassAir[_610].xyz, grassAir[_610 + 1].xyz, _619), mix(grassAir[_610 + 3].xyz, grassAir[_610 + 4].xyz, _619), vec3(_606.y)).z)) * exp(_871 * 0.39999997615814208984375)) * mix(mix(grassFar.x, grassFar.y, smoothstep(0.0, 0.7200000286102294921875, (grassEye.y - _696) / _656)), grassFar.w, _743), grassRoot.xyz * exp(_871), vec3(clamp((_712 * (1.0 - smoothstep(0.300000011920928955078125, 1.0, _717))) * min(1.0 / max(_712, 9.9999999747524270787835121154785e-07), _731), 0.0, 1.0) * grassFar.z));
            vec2 _894 = clamp(vertexTexCoord.xy * 0.5, vec2(0.0), vec2(1.99899995326995849609375));
            ivec2 _895 = ivec2(_894);
            vec2 _897 = _894 - vec2(_895);
            int _901 = (_895.y * 3) + _895.x;
            vec3 _910 = vec3(_897.x);
            vec3 _924 = _892 * mix(mix(grassShade[_901].xyz, grassShade[_901 + 1].xyz, _910), mix(grassShade[_901 + 3].xyz, grassShade[_901 + 4].xyz, _910), vec3(_897.y));
            vec4 _929 = vec4(_924, 1.0);
            _929.w = 1.0 - _743;
            _1875 = _741.xyz;
            _1876 = _742;
            _1877 = _929;
            _1878 = mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * normalize(vec3(-_602.z, 1.0, -_602.w));
            _1879 = lightViewProj * _741;
            _1880 = vec2(0.0);
            _1881 = mvp * _738;
            break;
        }
        vec3 _1868;
        vec2 _1869;
        vec4 _1870;
        vec3 _1871;
        vec4 _1872;
        vec2 _1873;
        vec4 _1874;
        do
        {
            vec4 _959;
            if (vertexTexCoord.z < 1.5)
            {
                bvec4 _954 = bvec4(vertexTexCoord.z < 0.5);
                _959 = vec4(_954.x ? instanceTransform.x : inputInstance1.x, _954.y ? instanceTransform.y : inputInstance1.y, _954.z ? instanceTransform.z : inputInstance1.z, _954.w ? instanceTransform.w : inputInstance1.w);
            }
            else
            {
                bvec4 _957 = bvec4(vertexTexCoord.z < 2.5);
                _959 = vec4(_957.x ? inputInstance2.x : inputInstance3.x, _957.y ? inputInstance2.y : inputInstance3.y, _957.z ? inputInstance2.z : inputInstance3.z, _957.w ? inputInstance2.w : inputInstance3.w);
            }
            vec2 _961 = floor(_959.xy);
            uint _977;
            if (grassArea.z > 0.5)
            {
                _977 = uint((_961.y * 4.0) + _961.x);
            }
            else
            {
                _977 = uint(grassArea.x);
            }
            uint _984 = ((floatBitsToUint(grassPatch.z) + (_977 * 7919u)) * 747796405u) + 2891336453u;
            uint _990 = ((_984 >> (((_984 >> 28u) + 4u) & 31u)) ^ _984) * 277803737u;
            uint _994 = (((_990 >> 22u) ^ _990) * 747796405u) + 2891336453u;
            uint _1000 = ((_994 >> (((_994 >> 28u) + 4u) & 31u)) ^ _994) * 277803737u;
            uint _1002 = (_1000 >> 22u) ^ _1000;
            uint _1007 = (_1002 * 747796405u) + 2891336453u;
            uint _1013 = ((_1007 >> (((_1007 >> 28u) + 4u) & 31u)) ^ _1007) * 277803737u;
            uint _1015 = (_1013 >> 22u) ^ _1013;
            uint _1021 = (_1015 * 747796405u) + 2891336453u;
            uint _1027 = ((_1021 >> (((_1021 >> 28u) + 4u) & 31u)) ^ _1021) * 277803737u;
            uint _1029 = (_1027 >> 22u) ^ _1027;
            vec2 _1031 = fract((_959.xy - _961) + vec2(float(_1002 >> 8u) * 5.9604644775390625e-08, float(_1015 >> 8u) * 5.9604644775390625e-08));
            vec2 _1038;
            if ((_1029 & 1u) != 0u)
            {
                _1038 = vec2(1.0) - _1031;
            }
            else
            {
                _1038 = _1031;
            }
            vec2 _1045;
            if ((_1029 & 2u) != 0u)
            {
                _1045 = _1038.yx;
            }
            else
            {
                _1045 = _1038;
            }
            float _1054;
            if ((_1029 & 4u) != 0u)
            {
                _1054 = 1.0 - _1045.x;
            }
            else
            {
                _1054 = _1045.x;
            }
            vec2 _1055 = _1045;
            _1055.x = _1054;
            vec2 _1061 = vec2(float(_977 % 4u), float(_977 / 4u)) + _1055;
            vec2 _1062 = clamp(_1061, vec2(0.0), vec2(3.999000072479248046875));
            ivec2 _1063 = ivec2(_1062);
            vec2 _1065 = _1062 - vec2(_1063);
            int _1069 = (_1063.y * 5) + _1063.x;
            vec4 _1076 = vec4(_1065.x);
            vec4 _1087 = mix(mix(grassGround[_1069], grassGround[_1069 + 1], _1076), mix(grassGround[_1069 + 5], grassGround[_1069 + 6], _1076), vec4(_1065.y));
            ivec2 _1088 = _1063 / ivec2(2);
            vec2 _1091 = (_1062 * 0.5) - vec2(_1088);
            int _1095 = (_1088.y * 3) + _1088.x;
            vec3 _1104 = vec3(_1091.x);
            vec3 _1117 = mix(mix(grassAir[_1095].xyz, grassAir[_1095 + 1].xyz, _1104), mix(grassAir[_1095 + 3].xyz, grassAir[_1095 + 4].xyz, _1104), vec3(_1091.y));
            float _1118 = _1087.x;
            float _1119 = _1087.y;
            vec3 _1125 = normalize(vec3(-_1087.z, 1.0, -_1087.w));
            float _1127 = _1117.z;
            float _1129 = floor(_959.z);
            float _1137 = grassPatch.x + _1061.x;
            float _1141 = grassPatch.y + _1061.y;
            vec3 _1142 = vec3(_1137, _1118, _1141);
            float _1148 = max(length(_1142 - grassEye.xyz), 0.001000000047497451305389404296875);
            float _1151 = _1118 + ((0.0003000000142492353916168212890625 * _1148) + 0.003999999724328517913818359375);
            vec3 _1152 = _1142;
            _1152.y = _1151;
            float _1155 = grassShape.x * _1119;
            float _1158 = clamp(0.100000001490116119384765625 / max(_1155, 9.9999997473787516355514526367188e-05), 0.5, 2.0);
            float _1171 = min(1.0, ((_1158 * grassReach.x) * grassReach.x) / (_1148 * _1148)) * min(1.0, grassLook.x * max(_1158, 1.0));
            float _1176 = _1148 / grassReach.y;
            bool _1182 = grassLook.z > 0.0;
            float _1190;
            if (_1182)
            {
                _1190 = grassLook.w;
            }
            else
            {
                _1190 = grassLook.y;
            }
            float _1191 = min(1.0 / max(_1171, 9.9999999747524270787835121154785e-07), _1190);
            float _1194 = (_1171 * (1.0 - smoothstep(0.300000011920928955078125, 1.0, _1176))) * grassReach.z;
            bool _1195 = grassArea.y > 0.5;
            float _1203;
            if (grassArea.y < (-0.5))
            {
                _1203 = 0.0;
            }
            else
            {
                _1203 = smoothstep(4.0 * grassReach.x, 6.0 * grassReach.x, _1148);
            }
            float _1208;
            if (_1195)
            {
                _1208 = _1194 * 0.0625;
            }
            else
            {
                _1208 = _1194;
            }
            float _1218;
            if (_1195)
            {
                _1218 = _1203;
            }
            else
            {
                _1218 = 1.0 - _1203;
            }
            float _1219 = clamp((_1208 - _1129) / ((0.60000002384185791015625 * _1208) + 1.0), 0.0, 1.0) * _1218;
            bool _1265;
            if (_1219 > 0.0)
            {
                ivec2 _1233 = ivec2(clamp((_1061 + ((vec2(fract(_959.w * 17.299999237060546875), fract(_959.w * 29.1000003814697265625)) - vec2(0.5)) * 0.300000011920928955078125)) * 4.0, vec2(0.0), vec2(15.0)));
                int _1234 = _1233.y;
                int _1235 = _1234 / 4;
                int _1238 = _1234 - 4 * (_1234 / 4);
                float _1257;
                if (_1238 < 2)
                {
                    float _1249;
                    if (_1238 < 1)
                    {
                        _1249 = grassBare[_1235].x;
                    }
                    else
                    {
                        _1249 = grassBare[_1235].y;
                    }
                    _1257 = _1249;
                }
                else
                {
                    float _1256;
                    if (_1238 < 3)
                    {
                        _1256 = grassBare[_1235].z;
                    }
                    else
                    {
                        _1256 = grassBare[_1235].w;
                    }
                    _1257 = _1256;
                }
                _1265 = ((uint(_1257) >> (uint(_1233.x) & 31u)) & 1u) != 0u;
            }
            else
            {
                _1265 = true;
            }
            if (_1265)
            {
                _1868 = vec3(0.0);
                _1869 = vec2(0.0);
                _1870 = vec4(0.0);
                _1871 = vec3(0.0);
                _1872 = vec4(0.0);
                _1873 = vec2(0.0);
                _1874 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1272 = (matModel * vec4(_1137, _1151, _1141, 1.0)).xz;
            vec2 _1273 = _1272 * vec2(2.857142925262451171875);
            vec2 _1274 = floor(_1273);
            vec2 _1276 = smoothstep(vec2(0.0), vec2(1.0), _1273 - _1274);
            ivec2 _1277 = ivec2(_1274);
            int _1278 = _1277.x;
            uint _1280 = uint(_1278) * 73856093u;
            int _1281 = _1277.y;
            uint _1283 = uint(_1281) * 19349663u;
            uint _1286 = ((_1280 ^ _1283) * 747796405u) + 2891336453u;
            uint _1292 = ((_1286 >> (((_1286 >> 28u) + 4u) & 31u)) ^ _1286) * 277803737u;
            uint _1294 = (_1292 >> 22u) ^ _1292;
            uint _1297 = uint(_1278 + 1) * 73856093u;
            uint _1300 = ((_1297 ^ _1283) * 747796405u) + 2891336453u;
            uint _1306 = ((_1300 >> (((_1300 >> 28u) + 4u) & 31u)) ^ _1300) * 277803737u;
            uint _1308 = (_1306 >> 22u) ^ _1306;
            uint _1311 = uint(_1281 + 1) * 19349663u;
            uint _1314 = ((_1280 ^ _1311) * 747796405u) + 2891336453u;
            uint _1320 = ((_1314 >> (((_1314 >> 28u) + 4u) & 31u)) ^ _1314) * 277803737u;
            uint _1322 = (_1320 >> 22u) ^ _1320;
            uint _1325 = ((_1297 ^ _1311) * 747796405u) + 2891336453u;
            uint _1331 = ((_1325 >> (((_1325 >> 28u) + 4u) & 31u)) ^ _1325) * 277803737u;
            uint _1333 = (_1331 >> 22u) ^ _1331;
            vec3 _1367 = vec3(_1276.x);
            vec3 _1373 = mix(mix(vec3(float(_1294 & 1023u), float((_1294 >> 10u) & 1023u), float(_1294 >> 22u)), vec3(float(_1308 & 1023u), float((_1308 >> 10u) & 1023u), float(_1308 >> 22u)), _1367), mix(vec3(float(_1322 & 1023u), float((_1322 >> 10u) & 1023u), float(_1322 >> 22u)), vec3(float(_1333 & 1023u), float((_1333 >> 10u) & 1023u), float(_1333 >> 22u)), _1367), vec3(_1276.y)) * vec3(0.000977517105638980865478515625);
            float _1379;
            if (_1195)
            {
                _1379 = 1.39999997615814208984375;
            }
            else
            {
                _1379 = 0.60000002384185791015625 + (0.800000011920928955078125 * _959.w);
            }
            float _1385 = ((_1155 * _1379) * _1219) * (0.699999988079071044921875 + (0.60000002384185791015625 * _1373.z));
            float _1388 = grassShape.y * _1191;
            float _1389 = _1388 * _1219;
            float _1395 = ((_959.z - _1129) + (grassPatch.w * float(_977))) * 6.283185482025146484375;
            float _1398 = _1373.y;
            float _1399 = _1398 * 12.56637096405029296875;
            vec3 _1408 = normalize(vec3((0.800000011920928955078125 * sin(_1399)) - sin(_1395), 0.0, cos(_1395) + (0.800000011920928955078125 * cos(_1399))) + vec3(9.9999997473787516355514526367188e-05, 0.0, 0.0));
            vec3 _1412 = vec3(_1408.z, 0.0, -_1408.x);
            vec2 _1426;
            if (_1195)
            {
                _1426 = vec2(0.0);
            }
            else
            {
                _1426 = _1408.xz * ((grassShape.z * _1385) * (0.4000000059604644775390625 + (0.60000002384185791015625 * fract(_959.w * 7.30000019073486328125))));
            }
            vec2 _1446 = _1426 + (_1117.xy * ((((1.0 + (0.300000011920928955078125 * sin((grassTip.w * (5.0 + (4.0 * fract(_959.w * 3.7000000476837158203125)))) + dot(_1272, vec2(3.099999904632568359375, 2.2999999523162841796875))))) * 0.0900000035762786865234375) * grassShape.w) * _1385));
            float _1449 = _1385 * _1385;
            vec2 _1454 = _1446 * inversesqrt(1.0 + ((1.2999999523162841796875 * dot(_1446, _1446)) / max(_1449, 9.9999999392252902907785028219223e-09)));
            float _1458 = sqrt(max(_1449 - dot(_1454, _1454), 0.0));
            vec3 _1459 = grassEye.xyz - _1152;
            vec3 _1463 = _1459 / vec3(max(length(_1459), 9.9999997473787516355514526367188e-05));
            vec3 _1464 = _1459;
            _1464.y = 0.0;
            vec3 _1466 = normalize(_1464 + vec3(9.9999997473787516355514526367188e-05, 0.0, 0.0));
            float _1471 = smoothstep(10.0, 3.0, (_1385 * grassEye.w) / _1148);
            if (_1195)
            {
                float _1474 = mix(vertexTexCoord.y, 0.60000002384185791015625, _1471);
                float _1485 = grassRoot.w * ((0.5 * _1398) - 0.25);
                float _1490 = min(_1474, 1.5);
                float _1516 = sqrt(16.0 / max(_1194, 0.001000000047497451305389404296875));
                vec2 _1518 = clamp(_1061 * 0.5, vec2(0.0), vec2(1.99899995326995849609375));
                ivec2 _1519 = ivec2(_1518);
                vec2 _1521 = _1518 - vec2(_1519);
                int _1525 = (_1519.y * 3) + _1519.x;
                vec3 _1534 = vec3(_1521.x);
                vec3 _1548 = (mix((mix(grassRoot.xyz, grassTip.xyz, vec3(_1490)) * (1.0 + (grassRoot.w * ((0.5 * _1373.x) - 0.25)))) * vec3(1.0 + _1485, 1.0, 1.0 - _1485), grassDry.xyz * mix(0.699999988079071044921875, 1.0, _1490), vec3(_1127)) * exp((((-0.5) * grassReach.w) * _1119) * (1.0 - clamp(_1474, 0.0, 1.0)))) * mix(mix(grassShade[_1525].xyz, grassShade[_1525 + 1].xyz, _1534), mix(grassShade[_1525 + 3].xyz, grassShade[_1525 + 4].xyz, _1534), vec3(_1521.y));
                bool _1552 = fract(vertexTexCoord.z) > 0.100000001490116119384765625;
                bvec3 _1553 = bvec3(_1552);
                vec3 _1554 = vec3(_1553.x ? _1408.x : _1412.x, _1553.y ? _1408.y : _1412.y, _1553.z ? _1408.z : _1412.z);
                vec3 _1570 = vec3(_1554.z, 0.0, -_1554.x);
                vec3 _1577;
                if (dot(_1570, _1466) < 0.0)
                {
                    _1577 = -_1570;
                }
                else
                {
                    _1577 = _1570;
                }
                float _1583;
                if (_959.w > 0.5)
                {
                    _1583 = vertexTexCoord.x;
                }
                else
                {
                    _1583 = -vertexTexCoord.x;
                }
                vec4 _1602 = vec4((_1152 + (_1554 * (vertexTexCoord.x * ((0.5 * _1516) * _1219)))) + vec3((_1454.x * vertexTexCoord.y) * vertexTexCoord.y, _1458 * vertexTexCoord.y, (_1454.y * vertexTexCoord.y) * vertexTexCoord.y), 1.0);
                vec4 _1603 = matModel * _1602;
                _1868 = _1603.xyz;
                _1869 = vec2(((((_1583 * 0.5) * _1516) / (9.6000003814697265625 * max(_1388, 9.9999997473787516355514526367188e-06))) + (_959.w * 7.0)) + (_1552 ? 0.5 : 0.0), 1.0 - vertexTexCoord.y);
                _1870 = vec4(_1548, 1.0);
                _1871 = mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * normalize(mix(_1577, _1125, vec3(mix(0.5, 0.89999997615814208984375, _1471))));
                _1872 = lightViewProj * _1603;
                _1873 = vec2(0.0);
                _1874 = mvp * _1602;
                break;
            }
            float _1623 = _1454.x;
            float _1624 = _1454.y;
            vec3 _1626 = _1152 + vec3(_1623, _1458, _1624);
            vec3 _1631 = _1152 + vec3(0.100000001490116119384765625 * _1623, 0.75 * _1458, 0.100000001490116119384765625 * _1624);
            vec3 _1638 = vec3(vertexTexCoord.y);
            vec3 _1643 = vec3(1.0 - smoothstep(0.25 * grassDry.w, grassDry.w, _1148));
            vec3 _1645 = _1626 - _1152;
            vec3 _1650 = mix(_1645 * 0.5, mix(_1631 - _1152, _1626 - _1631, _1638), _1643);
            vec3 _1654 = normalize(cross(_1412, _1650) + (_1408 * 9.9999997473787516355514526367188e-05));
            vec3 _1660;
            if (dot(_1654, _1466) < 0.0)
            {
                _1660 = -_1654;
            }
            else
            {
                _1660 = _1654;
            }
            float _1666 = 1.0 - vertexTexCoord.y;
            float _1667 = (0.5 * _1389) * _1666;
            bool _1671;
            if (_1182)
            {
                _1671 = _1191 > 2.5;
            }
            else
            {
                _1671 = false;
            }
            vec2 _1693;
            vec3 _1694;
            float _1695;
            if (_1671)
            {
                float _1679 = (vertexTexCoord.x * _1389) * _1666;
                _1693 = vec2(_1679 / (6.0 * max(grassShape.y, (grassLook.z * _1148) / grassEye.w)), mix(0.0078125, 0.9700000286102294921875, vertexTexCoord.y));
                _1694 = (_1152 + (_1412 * _1679)) + (_1645 * (2.0 * vertexTexCoord.y));
                _1695 = _1389 * _1666;
            }
            else
            {
                _1693 = vec2(0.75, 0.0078125);
                _1694 = mix(mix(_1152, _1626, _1638), mix(mix(_1152, _1631, _1638), mix(_1631, _1626, _1638), _1638), _1643) + (_1412 * (vertexTexCoord.x * _1667));
                _1695 = _1667;
            }
            float _1699 = _1463.y;
            vec3 _1704 = normalize(cross(_1650, _1463) + vec3(9.9999999747524270787835121154785e-07, 0.0, 0.0));
            vec3 _1711;
            if (dot(_1412, _1704) < 0.0)
            {
                _1711 = -_1704;
            }
            else
            {
                _1711 = _1704;
            }
            vec3 _1731 = _1694 + (_1711 * (vertexTexCoord.x * max(((_1695 * 0.60000002384185791015625) * (1.0 - abs(dot(_1408, _1466)))) * (1.0 - smoothstep(0.5, 0.89999997615814208984375, abs(_1699))), ((0.5 * min(((1.2000000476837158203125 * _1148) / grassEye.w) * _1219, 0.800000011920928955078125 * _1389)) * min(4.0 * _1666, 1.0)) - (_1695 * dot(_1412, _1711)))));
            float _1740;
            if (_1671)
            {
                _1740 = 2.0 * vertexTexCoord.y;
            }
            else
            {
                _1740 = vertexTexCoord.y;
            }
            float _1741 = 1.0 - _1471;
            float _1742 = mix(_1740, 0.60000002384185791015625, _1471);
            float _1764 = grassRoot.w * ((((_1741 * 0.800000011920928955078125) * (fract(_959.w * 9.1000003814697265625) - 0.5)) + (0.5 * _1398)) - 0.25);
            float _1769 = min(_1742, 1.5);
            vec3 _1781 = vec3(_1127);
            float _1787 = ((-0.5) * grassReach.w) * _1119;
            float _1792 = smoothstep(0.4000000059604644775390625, 1.0, _1176);
            vec2 _1813 = clamp(_1061 * 0.5, vec2(0.0), vec2(1.99899995326995849609375));
            ivec2 _1814 = ivec2(_1813);
            vec2 _1816 = _1813 - vec2(_1814);
            int _1820 = (_1814.y * 3) + _1814.x;
            vec3 _1829 = vec3(_1816.x);
            vec3 _1843 = mix(mix((mix(grassRoot.xyz, grassTip.xyz, vec3(_1769)) * (1.0 + (grassRoot.w * (((_1741 * (fract(_959.w * 13.69999980926513671875) - 0.5)) + (0.5 * _1373.x)) - 0.25)))) * vec3(1.0 + _1764, 1.0, 1.0 - _1764), grassDry.xyz * mix(0.699999988079071044921875, 1.0, _1769), _1781) * exp(_1787 * (1.0 - clamp(_1742, 0.0, 1.0))), (mix(mix(grassRoot.xyz, grassTip.xyz, vec3(0.60000002384185791015625)) * 1.0, grassDry.xyz * 0.87999999523162841796875, _1781) * exp(_1787 * 0.39999997615814208984375)) * mix(mix(grassFar.x, grassFar.y, smoothstep(0.0, 0.7200000286102294921875, _1699)), grassFar.w, _1792), vec3(_1792)) * mix(mix(grassShade[_1820].xyz, grassShade[_1820 + 1].xyz, _1829), mix(grassShade[_1820 + 3].xyz, grassShade[_1820 + 4].xyz, _1829), vec3(_1816.y));
            vec4 _1847 = vec4(_1731, 1.0);
            vec4 _1848 = matModel * _1847;
            _1868 = _1848.xyz;
            _1869 = _1693;
            _1870 = vec4(_1843, 1.0);
            _1871 = mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * normalize(mix(normalize(_1660 + (_1412 * (0.3499999940395355224609375 * vertexTexCoord.x))), _1125, vec3(mix(0.64999997615814208984375, 0.89999997615814208984375, _1471))));
            _1872 = lightViewProj * _1848;
            _1873 = vec2(0.0);
            _1874 = mvp * _1847;
            break;
        } while(false);
        _1875 = _1868;
        _1876 = _1869;
        _1877 = _1870;
        _1878 = _1871;
        _1879 = _1872;
        _1880 = _1873;
        _1881 = _1874;
        break;
    } while(false);
    pass_TEXCOORD0 = _1875;
    pass_TEXCOORD1 = _1876;
    pass_TEXCOORD2 = _1877;
    pass_TEXCOORD3 = _1878;
    pass_TEXCOORD4 = _1879;
    pass_TEXCOORD5 = _1880;
    gl_Position = _1881;
}
