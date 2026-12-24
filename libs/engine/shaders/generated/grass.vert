// Made from grass.vert.hlsl by tools/build_shaders.py; edit that file instead. 87661da6ecd27198
float _164;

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
    vec3 _1784;
    vec2 _1785;
    vec4 _1786;
    vec3 _1787;
    vec4 _1788;
    vec2 _1789;
    vec4 _1790;
    do
    {
        if (grassArea.y > 1.5)
        {
            vec4 _191;
            if (vertexTexCoord.z < 1.5)
            {
                bvec4 _186 = bvec4(vertexTexCoord.z < 0.5);
                _191 = vec4(_186.x ? instanceTransform.x : inputInstance1.x, _186.y ? instanceTransform.y : inputInstance1.y, _186.z ? instanceTransform.z : inputInstance1.z, _186.w ? instanceTransform.w : inputInstance1.w);
            }
            else
            {
                bvec4 _189 = bvec4(vertexTexCoord.z < 2.5);
                _191 = vec4(_189.x ? inputInstance2.x : inputInstance3.x, _189.y ? inputInstance2.y : inputInstance3.y, _189.z ? inputInstance2.z : inputInstance3.z, _189.w ? inputInstance2.w : inputInstance3.w);
            }
            vec2 _193 = floor(_191.xy);
            uint _209;
            if (grassArea.z > 0.5)
            {
                _209 = uint((_193.y * 4.0) + _193.x);
            }
            else
            {
                _209 = uint(grassArea.x);
            }
            uint _216 = ((floatBitsToUint(grassPatch.z) + (_209 * 7919u)) * 747796405u) + 2891336453u;
            uint _222 = ((_216 >> (((_216 >> 28u) + 4u) & 31u)) ^ _216) * 277803737u;
            uint _226 = (((_222 >> 22u) ^ _222) * 747796405u) + 2891336453u;
            uint _232 = ((_226 >> (((_226 >> 28u) + 4u) & 31u)) ^ _226) * 277803737u;
            uint _234 = (_232 >> 22u) ^ _232;
            uint _239 = (_234 * 747796405u) + 2891336453u;
            uint _245 = ((_239 >> (((_239 >> 28u) + 4u) & 31u)) ^ _239) * 277803737u;
            uint _247 = (_245 >> 22u) ^ _245;
            uint _253 = (_247 * 747796405u) + 2891336453u;
            uint _259 = ((_253 >> (((_253 >> 28u) + 4u) & 31u)) ^ _253) * 277803737u;
            uint _261 = (_259 >> 22u) ^ _259;
            vec2 _263 = fract((_191.xy - _193) + vec2(float(_234 >> 8u) * 5.9604644775390625e-08, float(_247 >> 8u) * 5.9604644775390625e-08));
            vec2 _270;
            if ((_261 & 1u) != 0u)
            {
                _270 = vec2(1.0) - _263;
            }
            else
            {
                _270 = _263;
            }
            vec2 _277;
            if ((_261 & 2u) != 0u)
            {
                _277 = _270.yx;
            }
            else
            {
                _277 = _270;
            }
            float _286;
            if ((_261 & 4u) != 0u)
            {
                _286 = 1.0 - _277.x;
            }
            else
            {
                _286 = _277.x;
            }
            vec2 _287 = _277;
            _287.x = _286;
            vec2 _293 = vec2(float(_209 % 4u), float(_209 / 4u)) + _287;
            vec2 _294 = clamp(_293, vec2(0.0), vec2(3.999000072479248046875));
            ivec2 _295 = ivec2(_294);
            vec2 _297 = _294 - vec2(_295);
            int _301 = (_295.y * 5) + _295.x;
            vec4 _308 = vec4(_297.x);
            vec4 _319 = mix(mix(grassGround[_301], grassGround[_301 + 1], _308), mix(grassGround[_301 + 5], grassGround[_301 + 6], _308), vec4(_297.y));
            ivec2 _320 = _295 / ivec2(2);
            vec2 _323 = (_294 * 0.5) - vec2(_320);
            int _327 = (_320.y * 3) + _320.x;
            vec3 _336 = vec3(_323.x);
            float _350 = _319.x;
            float _359 = floor(_191.z);
            float _364 = grassPatch.x + _293.x;
            float _368 = grassPatch.y + _293.y;
            vec3 _369 = vec3(_364, _350, _368);
            vec3 _373 = grassEye.xyz - _369;
            float _376 = max(length(_373.xz), 0.001000000047497451305389404296875);
            float _379 = max(_373.y, 0.0) / _376;
            float _387 = clamp(_379 * grassShape.z, grassReach.y, grassReach.z);
            float _401 = (clamp((_387 - _359) / ((0.4000000059604644775390625 * _387) + 1.0), 0.0, 1.0) * (1.0 - smoothstep(0.699999988079071044921875, 1.60000002384185791015625, _379))) * (1.0 - smoothstep(0.60000002384185791015625, 1.0, _376 / grassReach.x));
            float _413 = (grassShape.x * (0.85000002384185791015625 + (0.3499999940395355224609375 * fract(_191.w * 5.30000019073486328125)))) * _401;
            vec2 _432 = mix(mix(grassAir[_327].xyz, grassAir[_327 + 1].xyz, _336), mix(grassAir[_327 + 3].xyz, grassAir[_327 + 4].xyz, _336), vec3(_323.y)).xy * ((((1.0 + (0.300000011920928955078125 * sin((grassTip.w * (5.0 + (4.0 * fract(_191.w * 3.7000000476837158203125)))) + dot((matModel * vec4(_364, _350, _368, 1.0)).xz, vec2(3.099999904632568359375, 2.2999999523162841796875))))) * 0.0900000035762786865234375) * grassShape.w) * _413);
            float _435 = _413 * _413;
            vec2 _440 = _432 * inversesqrt(1.0 + ((1.2999999523162841796875 * dot(_432, _432)) / max(_435, 9.9999999392252902907785028219223e-09)));
            float _451 = ((_191.z - _359) + (grassPatch.w * float(_209))) * 6.283185482025146484375;
            float _452 = sin(_451);
            float _453 = cos(_451);
            vec3 _456 = _369;
            _456.y = _350 - 0.0030000000260770320892333984375;
            vec3 _476 = (_456 + (vec3(_452, 0.0, _453) * (((vertexTexCoord.x * 0.5) * grassShape.y) * min(4.0 * _401, 1.0)))) + vec3((_440.x * vertexTexCoord.y) * vertexTexCoord.y, sqrt(max(_435 - dot(_440, _440), 0.0)) * vertexTexCoord.y, (_440.y * vertexTexCoord.y) * vertexTexCoord.y);
            vec3 _478 = vec3(_453, 0.0, -_452);
            vec3 _485;
            if (dot(_478, _373) < 0.0)
            {
                _485 = -_478;
            }
            else
            {
                _485 = _478;
            }
            float _504;
            if (fract(_191.w * 17.299999237060546875) > 0.5)
            {
                _504 = vertexTexCoord.x;
            }
            else
            {
                _504 = -vertexTexCoord.x;
            }
            vec4 _518 = vec4(_476, 1.0);
            vec4 _519 = matModel * _518;
            vec4 _538 = mvp * _518;
            vec3 _539 = grassEye.xyz - _476;
            vec4 _551 = mvp * vec4(_476 + (_539 * min((0.699999988079071044921875 * grassShape.x) / max(length(_539), 0.001000000047497451305389404296875), 0.5)), 1.0);
            _538.z = (_551.z / max(_551.w, 0.001000000047497451305389404296875)) * _538.w;
            _1784 = _519.xyz;
            _1785 = vec2(((floor(_191.w * 4.0) + 0.5) + (0.5 * _504)) * 0.25, 1.0 - vertexTexCoord.y);
            _1786 = vec4(mix(vec3(0.949999988079071044921875, 0.89999997615814208984375, 0.9700000286102294921875), vec3(0.86000001430511474609375, 0.7799999713897705078125, 0.939999997615814208984375), vec3(smoothstep(2.0, 8.0, _376))) * (grassReach.w * (0.89999997615814208984375 + (0.20000000298023223876953125 * fract(_191.w * 11.8999996185302734375)))), 1.0);
            _1787 = mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * normalize(mix(_485, normalize(vec3(-_319.z, 1.0, -_319.w)), vec3(0.949999988079071044921875)));
            _1788 = lightViewProj * _519;
            _1789 = vec2(0.0);
            _1790 = _538;
            break;
        }
        if (grassArea.w > 0.5)
        {
            vec2 _565 = clamp(vertexTexCoord.xy, vec2(0.0), vec2(3.999000072479248046875));
            ivec2 _566 = ivec2(_565);
            vec2 _568 = _565 - vec2(_566);
            int _572 = (_566.y * 5) + _566.x;
            vec4 _579 = vec4(_568.x);
            vec4 _590 = mix(mix(grassGround[_572], grassGround[_572 + 1], _579), mix(grassGround[_572 + 5], grassGround[_572 + 6], _579), vec4(_568.y));
            ivec2 _591 = _566 / ivec2(2);
            vec2 _594 = (_565 * 0.5) - vec2(_591);
            int _598 = (_591.y * 3) + _591.x;
            vec3 _607 = vec3(_594.x);
            float _621 = _590.x;
            float _622 = _590.y;
            float _633 = grassPatch.x + vertexTexCoord.x;
            float _637 = grassPatch.y + vertexTexCoord.y;
            float _644 = max(length(vec3(_633, _621, _637) - grassEye.xyz), 0.001000000047497451305389404296875);
            float _647 = _621 + (0.006000000052154064178466796875 + (0.0003000000142492353916168212890625 * _644));
            float _653 = clamp(0.100000001490116119384765625 / max(grassShape.x * _622, 9.9999997473787516355514526367188e-05), 0.5, 2.0);
            float _666 = min(1.0, ((_653 * grassReach.x) * grassReach.x) / (_644 * _644)) * min(1.0, grassLook.x * max(_653, 1.0));
            float _671 = _644 / grassReach.y;
            float _685;
            if (grassLook.z > 0.0)
            {
                _685 = grassLook.w;
            }
            else
            {
                _685 = grassLook.y;
            }
            vec4 _692 = vec4(_633, _647, _637, 1.0);
            vec4 _695 = matModel * _692;
            vec2 _696 = _695.xz;
            float _697 = smoothstep(0.4000000059604644775390625, 1.0, _671);
            vec2 _698 = _696 * vec2(2.857142925262451171875);
            vec2 _699 = floor(_698);
            vec2 _701 = smoothstep(vec2(0.0), vec2(1.0), _698 - _699);
            ivec2 _702 = ivec2(_699);
            int _703 = _702.x;
            uint _705 = uint(_703) * 73856093u;
            int _706 = _702.y;
            uint _708 = uint(_706) * 19349663u;
            uint _711 = ((_705 ^ _708) * 747796405u) + 2891336453u;
            uint _717 = ((_711 >> (((_711 >> 28u) + 4u) & 31u)) ^ _711) * 277803737u;
            uint _719 = (_717 >> 22u) ^ _717;
            uint _722 = uint(_703 + 1) * 73856093u;
            uint _725 = ((_722 ^ _708) * 747796405u) + 2891336453u;
            uint _731 = ((_725 >> (((_725 >> 28u) + 4u) & 31u)) ^ _725) * 277803737u;
            uint _733 = (_731 >> 22u) ^ _731;
            uint _736 = uint(_706 + 1) * 19349663u;
            uint _739 = ((_705 ^ _736) * 747796405u) + 2891336453u;
            uint _745 = ((_739 >> (((_739 >> 28u) + 4u) & 31u)) ^ _739) * 277803737u;
            uint _747 = (_745 >> 22u) ^ _745;
            uint _750 = ((_722 ^ _736) * 747796405u) + 2891336453u;
            uint _756 = ((_750 >> (((_750 >> 28u) + 4u) & 31u)) ^ _750) * 277803737u;
            uint _758 = (_756 >> 22u) ^ _756;
            vec3 _784 = vec3(_701.x);
            vec3 _792 = mix(mix(mix(vec3(float(_719 & 1023u), float((_719 >> 10u) & 1023u), _164), vec3(float(_733 & 1023u), float((_733 >> 10u) & 1023u), _164), _784), mix(vec3(float(_747 & 1023u), float((_747 >> 10u) & 1023u), _164), vec3(float(_758 & 1023u), float((_758 >> 10u) & 1023u), _164), _784), vec3(_701.y)) * vec3(0.000977517105638980865478515625), vec3(0.5), vec3(_697));
            float _804 = grassRoot.w * ((0.5 * _792.y) - 0.25);
            float _825 = ((-0.5) * grassReach.w) * _622;
            vec3 _846 = mix((mix((mix(grassRoot.xyz, grassTip.xyz, vec3(0.60000002384185791015625)) * (1.0 + (grassRoot.w * ((0.5 * _792.x) - 0.25)))) * vec3(1.0 + _804, 1.0, 1.0 - _804), grassDry.xyz * 0.87999999523162841796875, vec3(mix(mix(grassAir[_598].xyz, grassAir[_598 + 1].xyz, _607), mix(grassAir[_598 + 3].xyz, grassAir[_598 + 4].xyz, _607), vec3(_594.y)).z)) * exp(_825 * 0.39999997615814208984375)) * mix(mix(grassFar.x, grassFar.y, smoothstep(0.0, 0.7200000286102294921875, (grassEye.y - _647) / _644)), grassFar.w, _697), grassRoot.xyz * exp(_825), vec3(clamp((_666 * (1.0 - smoothstep(0.300000011920928955078125, 1.0, _671))) * min(1.0 / max(_666, 9.9999999747524270787835121154785e-07), _685), 0.0, 1.0) * grassFar.z));
            vec2 _848 = clamp(vertexTexCoord.xy * 0.5, vec2(0.0), vec2(1.99899995326995849609375));
            ivec2 _849 = ivec2(_848);
            vec2 _851 = _848 - vec2(_849);
            int _855 = (_849.y * 3) + _849.x;
            vec3 _864 = vec3(_851.x);
            vec3 _878 = _846 * mix(mix(grassShade[_855].xyz, grassShade[_855 + 1].xyz, _864), mix(grassShade[_855 + 3].xyz, grassShade[_855 + 4].xyz, _864), vec3(_851.y));
            vec4 _883 = vec4(_878, 1.0);
            _883.w = 1.0 - _697;
            _1784 = _695.xyz;
            _1785 = _696;
            _1786 = _883;
            _1787 = mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * normalize(vec3(-_590.z, 1.0, -_590.w));
            _1788 = lightViewProj * _695;
            _1789 = vec2(0.0);
            _1790 = mvp * _692;
            break;
        }
        vec3 _1777;
        vec2 _1778;
        vec4 _1779;
        vec3 _1780;
        vec4 _1781;
        vec2 _1782;
        vec4 _1783;
        do
        {
            vec4 _913;
            if (vertexTexCoord.z < 1.5)
            {
                bvec4 _908 = bvec4(vertexTexCoord.z < 0.5);
                _913 = vec4(_908.x ? instanceTransform.x : inputInstance1.x, _908.y ? instanceTransform.y : inputInstance1.y, _908.z ? instanceTransform.z : inputInstance1.z, _908.w ? instanceTransform.w : inputInstance1.w);
            }
            else
            {
                bvec4 _911 = bvec4(vertexTexCoord.z < 2.5);
                _913 = vec4(_911.x ? inputInstance2.x : inputInstance3.x, _911.y ? inputInstance2.y : inputInstance3.y, _911.z ? inputInstance2.z : inputInstance3.z, _911.w ? inputInstance2.w : inputInstance3.w);
            }
            vec2 _915 = floor(_913.xy);
            uint _931;
            if (grassArea.z > 0.5)
            {
                _931 = uint((_915.y * 4.0) + _915.x);
            }
            else
            {
                _931 = uint(grassArea.x);
            }
            uint _938 = ((floatBitsToUint(grassPatch.z) + (_931 * 7919u)) * 747796405u) + 2891336453u;
            uint _944 = ((_938 >> (((_938 >> 28u) + 4u) & 31u)) ^ _938) * 277803737u;
            uint _948 = (((_944 >> 22u) ^ _944) * 747796405u) + 2891336453u;
            uint _954 = ((_948 >> (((_948 >> 28u) + 4u) & 31u)) ^ _948) * 277803737u;
            uint _956 = (_954 >> 22u) ^ _954;
            uint _961 = (_956 * 747796405u) + 2891336453u;
            uint _967 = ((_961 >> (((_961 >> 28u) + 4u) & 31u)) ^ _961) * 277803737u;
            uint _969 = (_967 >> 22u) ^ _967;
            uint _975 = (_969 * 747796405u) + 2891336453u;
            uint _981 = ((_975 >> (((_975 >> 28u) + 4u) & 31u)) ^ _975) * 277803737u;
            uint _983 = (_981 >> 22u) ^ _981;
            vec2 _985 = fract((_913.xy - _915) + vec2(float(_956 >> 8u) * 5.9604644775390625e-08, float(_969 >> 8u) * 5.9604644775390625e-08));
            vec2 _992;
            if ((_983 & 1u) != 0u)
            {
                _992 = vec2(1.0) - _985;
            }
            else
            {
                _992 = _985;
            }
            vec2 _999;
            if ((_983 & 2u) != 0u)
            {
                _999 = _992.yx;
            }
            else
            {
                _999 = _992;
            }
            float _1008;
            if ((_983 & 4u) != 0u)
            {
                _1008 = 1.0 - _999.x;
            }
            else
            {
                _1008 = _999.x;
            }
            vec2 _1009 = _999;
            _1009.x = _1008;
            vec2 _1015 = vec2(float(_931 % 4u), float(_931 / 4u)) + _1009;
            vec2 _1016 = clamp(_1015, vec2(0.0), vec2(3.999000072479248046875));
            ivec2 _1017 = ivec2(_1016);
            vec2 _1019 = _1016 - vec2(_1017);
            int _1023 = (_1017.y * 5) + _1017.x;
            vec4 _1030 = vec4(_1019.x);
            vec4 _1041 = mix(mix(grassGround[_1023], grassGround[_1023 + 1], _1030), mix(grassGround[_1023 + 5], grassGround[_1023 + 6], _1030), vec4(_1019.y));
            ivec2 _1042 = _1017 / ivec2(2);
            vec2 _1045 = (_1016 * 0.5) - vec2(_1042);
            int _1049 = (_1042.y * 3) + _1042.x;
            vec3 _1058 = vec3(_1045.x);
            vec3 _1071 = mix(mix(grassAir[_1049].xyz, grassAir[_1049 + 1].xyz, _1058), mix(grassAir[_1049 + 3].xyz, grassAir[_1049 + 4].xyz, _1058), vec3(_1045.y));
            float _1072 = _1041.x;
            float _1073 = _1041.y;
            vec3 _1079 = normalize(vec3(-_1041.z, 1.0, -_1041.w));
            float _1081 = _1071.z;
            float _1083 = floor(_913.z);
            float _1091 = grassPatch.x + _1015.x;
            float _1095 = grassPatch.y + _1015.y;
            vec3 _1096 = vec3(_1091, _1072, _1095);
            float _1102 = max(length(_1096 - grassEye.xyz), 0.001000000047497451305389404296875);
            float _1105 = _1072 + ((0.0003000000142492353916168212890625 * _1102) + 0.003999999724328517913818359375);
            vec3 _1106 = _1096;
            _1106.y = _1105;
            float _1109 = grassShape.x * _1073;
            float _1112 = clamp(0.100000001490116119384765625 / max(_1109, 9.9999997473787516355514526367188e-05), 0.5, 2.0);
            float _1125 = min(1.0, ((_1112 * grassReach.x) * grassReach.x) / (_1102 * _1102)) * min(1.0, grassLook.x * max(_1112, 1.0));
            float _1130 = _1102 / grassReach.y;
            bool _1136 = grassLook.z > 0.0;
            float _1144;
            if (_1136)
            {
                _1144 = grassLook.w;
            }
            else
            {
                _1144 = grassLook.y;
            }
            float _1145 = min(1.0 / max(_1125, 9.9999999747524270787835121154785e-07), _1144);
            float _1148 = (_1125 * (1.0 - smoothstep(0.300000011920928955078125, 1.0, _1130))) * grassReach.z;
            bool _1149 = grassArea.y > 0.5;
            float _1157;
            if (grassArea.y < (-0.5))
            {
                _1157 = 0.0;
            }
            else
            {
                _1157 = smoothstep(4.0 * grassReach.x, 6.0 * grassReach.x, _1102);
            }
            float _1162;
            if (_1149)
            {
                _1162 = _1148 * 0.0625;
            }
            else
            {
                _1162 = _1148;
            }
            float _1172;
            if (_1149)
            {
                _1172 = _1157;
            }
            else
            {
                _1172 = 1.0 - _1157;
            }
            float _1173 = clamp((_1162 - _1083) / ((0.60000002384185791015625 * _1162) + 1.0), 0.0, 1.0) * _1172;
            if (_1173 <= 0.0)
            {
                _1777 = vec3(0.0);
                _1778 = vec2(0.0);
                _1779 = vec4(0.0);
                _1780 = vec3(0.0);
                _1781 = vec4(0.0);
                _1782 = vec2(0.0);
                _1783 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1181 = (matModel * vec4(_1091, _1105, _1095, 1.0)).xz;
            vec2 _1182 = _1181 * vec2(2.857142925262451171875);
            vec2 _1183 = floor(_1182);
            vec2 _1185 = smoothstep(vec2(0.0), vec2(1.0), _1182 - _1183);
            ivec2 _1186 = ivec2(_1183);
            int _1187 = _1186.x;
            uint _1189 = uint(_1187) * 73856093u;
            int _1190 = _1186.y;
            uint _1192 = uint(_1190) * 19349663u;
            uint _1195 = ((_1189 ^ _1192) * 747796405u) + 2891336453u;
            uint _1201 = ((_1195 >> (((_1195 >> 28u) + 4u) & 31u)) ^ _1195) * 277803737u;
            uint _1203 = (_1201 >> 22u) ^ _1201;
            uint _1206 = uint(_1187 + 1) * 73856093u;
            uint _1209 = ((_1206 ^ _1192) * 747796405u) + 2891336453u;
            uint _1215 = ((_1209 >> (((_1209 >> 28u) + 4u) & 31u)) ^ _1209) * 277803737u;
            uint _1217 = (_1215 >> 22u) ^ _1215;
            uint _1220 = uint(_1190 + 1) * 19349663u;
            uint _1223 = ((_1189 ^ _1220) * 747796405u) + 2891336453u;
            uint _1229 = ((_1223 >> (((_1223 >> 28u) + 4u) & 31u)) ^ _1223) * 277803737u;
            uint _1231 = (_1229 >> 22u) ^ _1229;
            uint _1234 = ((_1206 ^ _1220) * 747796405u) + 2891336453u;
            uint _1240 = ((_1234 >> (((_1234 >> 28u) + 4u) & 31u)) ^ _1234) * 277803737u;
            uint _1242 = (_1240 >> 22u) ^ _1240;
            vec3 _1276 = vec3(_1185.x);
            vec3 _1282 = mix(mix(vec3(float(_1203 & 1023u), float((_1203 >> 10u) & 1023u), float(_1203 >> 22u)), vec3(float(_1217 & 1023u), float((_1217 >> 10u) & 1023u), float(_1217 >> 22u)), _1276), mix(vec3(float(_1231 & 1023u), float((_1231 >> 10u) & 1023u), float(_1231 >> 22u)), vec3(float(_1242 & 1023u), float((_1242 >> 10u) & 1023u), float(_1242 >> 22u)), _1276), vec3(_1185.y)) * vec3(0.000977517105638980865478515625);
            float _1288;
            if (_1149)
            {
                _1288 = 1.39999997615814208984375;
            }
            else
            {
                _1288 = 0.60000002384185791015625 + (0.800000011920928955078125 * _913.w);
            }
            float _1294 = ((_1109 * _1288) * _1173) * (0.699999988079071044921875 + (0.60000002384185791015625 * _1282.z));
            float _1297 = grassShape.y * _1145;
            float _1298 = _1297 * _1173;
            float _1304 = ((_913.z - _1083) + (grassPatch.w * float(_931))) * 6.283185482025146484375;
            float _1307 = _1282.y;
            float _1308 = _1307 * 12.56637096405029296875;
            vec3 _1317 = normalize(vec3((0.800000011920928955078125 * sin(_1308)) - sin(_1304), 0.0, cos(_1304) + (0.800000011920928955078125 * cos(_1308))) + vec3(9.9999997473787516355514526367188e-05, 0.0, 0.0));
            vec3 _1321 = vec3(_1317.z, 0.0, -_1317.x);
            vec2 _1335;
            if (_1149)
            {
                _1335 = vec2(0.0);
            }
            else
            {
                _1335 = _1317.xz * ((grassShape.z * _1294) * (0.4000000059604644775390625 + (0.60000002384185791015625 * fract(_913.w * 7.30000019073486328125))));
            }
            vec2 _1355 = _1335 + (_1071.xy * ((((1.0 + (0.300000011920928955078125 * sin((grassTip.w * (5.0 + (4.0 * fract(_913.w * 3.7000000476837158203125)))) + dot(_1181, vec2(3.099999904632568359375, 2.2999999523162841796875))))) * 0.0900000035762786865234375) * grassShape.w) * _1294));
            float _1358 = _1294 * _1294;
            vec2 _1363 = _1355 * inversesqrt(1.0 + ((1.2999999523162841796875 * dot(_1355, _1355)) / max(_1358, 9.9999999392252902907785028219223e-09)));
            float _1367 = sqrt(max(_1358 - dot(_1363, _1363), 0.0));
            vec3 _1368 = grassEye.xyz - _1106;
            vec3 _1372 = _1368 / vec3(max(length(_1368), 9.9999997473787516355514526367188e-05));
            vec3 _1373 = _1368;
            _1373.y = 0.0;
            vec3 _1375 = normalize(_1373 + vec3(9.9999997473787516355514526367188e-05, 0.0, 0.0));
            float _1380 = smoothstep(10.0, 3.0, (_1294 * grassEye.w) / _1102);
            if (_1149)
            {
                float _1383 = mix(vertexTexCoord.y, 0.60000002384185791015625, _1380);
                float _1394 = grassRoot.w * ((0.5 * _1307) - 0.25);
                float _1399 = min(_1383, 1.5);
                float _1425 = sqrt(16.0 / max(_1148, 0.001000000047497451305389404296875));
                vec2 _1427 = clamp(_1015 * 0.5, vec2(0.0), vec2(1.99899995326995849609375));
                ivec2 _1428 = ivec2(_1427);
                vec2 _1430 = _1427 - vec2(_1428);
                int _1434 = (_1428.y * 3) + _1428.x;
                vec3 _1443 = vec3(_1430.x);
                vec3 _1457 = (mix((mix(grassRoot.xyz, grassTip.xyz, vec3(_1399)) * (1.0 + (grassRoot.w * ((0.5 * _1282.x) - 0.25)))) * vec3(1.0 + _1394, 1.0, 1.0 - _1394), grassDry.xyz * mix(0.699999988079071044921875, 1.0, _1399), vec3(_1081)) * exp((((-0.5) * grassReach.w) * _1073) * (1.0 - clamp(_1383, 0.0, 1.0)))) * mix(mix(grassShade[_1434].xyz, grassShade[_1434 + 1].xyz, _1443), mix(grassShade[_1434 + 3].xyz, grassShade[_1434 + 4].xyz, _1443), vec3(_1430.y));
                bool _1461 = fract(vertexTexCoord.z) > 0.100000001490116119384765625;
                bvec3 _1462 = bvec3(_1461);
                vec3 _1463 = vec3(_1462.x ? _1317.x : _1321.x, _1462.y ? _1317.y : _1321.y, _1462.z ? _1317.z : _1321.z);
                vec3 _1479 = vec3(_1463.z, 0.0, -_1463.x);
                vec3 _1486;
                if (dot(_1479, _1375) < 0.0)
                {
                    _1486 = -_1479;
                }
                else
                {
                    _1486 = _1479;
                }
                float _1492;
                if (_913.w > 0.5)
                {
                    _1492 = vertexTexCoord.x;
                }
                else
                {
                    _1492 = -vertexTexCoord.x;
                }
                vec4 _1511 = vec4((_1106 + (_1463 * (vertexTexCoord.x * ((0.5 * _1425) * _1173)))) + vec3((_1363.x * vertexTexCoord.y) * vertexTexCoord.y, _1367 * vertexTexCoord.y, (_1363.y * vertexTexCoord.y) * vertexTexCoord.y), 1.0);
                vec4 _1512 = matModel * _1511;
                _1777 = _1512.xyz;
                _1778 = vec2(((((_1492 * 0.5) * _1425) / (9.6000003814697265625 * max(_1297, 9.9999997473787516355514526367188e-06))) + (_913.w * 7.0)) + (_1461 ? 0.5 : 0.0), 1.0 - vertexTexCoord.y);
                _1779 = vec4(_1457, 1.0);
                _1780 = mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * normalize(mix(_1486, _1079, vec3(mix(0.5, 0.89999997615814208984375, _1380))));
                _1781 = lightViewProj * _1512;
                _1782 = vec2(0.0);
                _1783 = mvp * _1511;
                break;
            }
            float _1532 = _1363.x;
            float _1533 = _1363.y;
            vec3 _1535 = _1106 + vec3(_1532, _1367, _1533);
            vec3 _1540 = _1106 + vec3(0.100000001490116119384765625 * _1532, 0.75 * _1367, 0.100000001490116119384765625 * _1533);
            vec3 _1547 = vec3(vertexTexCoord.y);
            vec3 _1552 = vec3(1.0 - smoothstep(0.25 * grassDry.w, grassDry.w, _1102));
            vec3 _1554 = _1535 - _1106;
            vec3 _1559 = mix(_1554 * 0.5, mix(_1540 - _1106, _1535 - _1540, _1547), _1552);
            vec3 _1563 = normalize(cross(_1321, _1559) + (_1317 * 9.9999997473787516355514526367188e-05));
            vec3 _1569;
            if (dot(_1563, _1375) < 0.0)
            {
                _1569 = -_1563;
            }
            else
            {
                _1569 = _1563;
            }
            float _1575 = 1.0 - vertexTexCoord.y;
            float _1576 = (0.5 * _1298) * _1575;
            bool _1580;
            if (_1136)
            {
                _1580 = _1145 > 2.5;
            }
            else
            {
                _1580 = false;
            }
            vec2 _1602;
            vec3 _1603;
            float _1604;
            if (_1580)
            {
                float _1588 = (vertexTexCoord.x * _1298) * _1575;
                _1602 = vec2(_1588 / (6.0 * max(grassShape.y, (grassLook.z * _1102) / grassEye.w)), mix(0.0078125, 0.9700000286102294921875, vertexTexCoord.y));
                _1603 = (_1106 + (_1321 * _1588)) + (_1554 * (2.0 * vertexTexCoord.y));
                _1604 = _1298 * _1575;
            }
            else
            {
                _1602 = vec2(0.75, 0.0078125);
                _1603 = mix(mix(_1106, _1535, _1547), mix(mix(_1106, _1540, _1547), mix(_1540, _1535, _1547), _1547), _1552) + (_1321 * (vertexTexCoord.x * _1576));
                _1604 = _1576;
            }
            float _1608 = _1372.y;
            vec3 _1613 = normalize(cross(_1559, _1372) + vec3(9.9999999747524270787835121154785e-07, 0.0, 0.0));
            vec3 _1620;
            if (dot(_1321, _1613) < 0.0)
            {
                _1620 = -_1613;
            }
            else
            {
                _1620 = _1613;
            }
            vec3 _1640 = _1603 + (_1620 * (vertexTexCoord.x * max(((_1604 * 0.60000002384185791015625) * (1.0 - abs(dot(_1317, _1375)))) * (1.0 - smoothstep(0.5, 0.89999997615814208984375, abs(_1608))), ((0.5 * min(((1.2000000476837158203125 * _1102) / grassEye.w) * _1173, 0.800000011920928955078125 * _1298)) * min(4.0 * _1575, 1.0)) - (_1604 * dot(_1321, _1620)))));
            float _1649;
            if (_1580)
            {
                _1649 = 2.0 * vertexTexCoord.y;
            }
            else
            {
                _1649 = vertexTexCoord.y;
            }
            float _1650 = 1.0 - _1380;
            float _1651 = mix(_1649, 0.60000002384185791015625, _1380);
            float _1673 = grassRoot.w * ((((_1650 * 0.800000011920928955078125) * (fract(_913.w * 9.1000003814697265625) - 0.5)) + (0.5 * _1307)) - 0.25);
            float _1678 = min(_1651, 1.5);
            vec3 _1690 = vec3(_1081);
            float _1696 = ((-0.5) * grassReach.w) * _1073;
            float _1701 = smoothstep(0.4000000059604644775390625, 1.0, _1130);
            vec2 _1722 = clamp(_1015 * 0.5, vec2(0.0), vec2(1.99899995326995849609375));
            ivec2 _1723 = ivec2(_1722);
            vec2 _1725 = _1722 - vec2(_1723);
            int _1729 = (_1723.y * 3) + _1723.x;
            vec3 _1738 = vec3(_1725.x);
            vec3 _1752 = mix(mix((mix(grassRoot.xyz, grassTip.xyz, vec3(_1678)) * (1.0 + (grassRoot.w * (((_1650 * (fract(_913.w * 13.69999980926513671875) - 0.5)) + (0.5 * _1282.x)) - 0.25)))) * vec3(1.0 + _1673, 1.0, 1.0 - _1673), grassDry.xyz * mix(0.699999988079071044921875, 1.0, _1678), _1690) * exp(_1696 * (1.0 - clamp(_1651, 0.0, 1.0))), (mix(mix(grassRoot.xyz, grassTip.xyz, vec3(0.60000002384185791015625)) * 1.0, grassDry.xyz * 0.87999999523162841796875, _1690) * exp(_1696 * 0.39999997615814208984375)) * mix(mix(grassFar.x, grassFar.y, smoothstep(0.0, 0.7200000286102294921875, _1608)), grassFar.w, _1701), vec3(_1701)) * mix(mix(grassShade[_1729].xyz, grassShade[_1729 + 1].xyz, _1738), mix(grassShade[_1729 + 3].xyz, grassShade[_1729 + 4].xyz, _1738), vec3(_1725.y));
            vec4 _1756 = vec4(_1640, 1.0);
            vec4 _1757 = matModel * _1756;
            _1777 = _1757.xyz;
            _1778 = _1602;
            _1779 = vec4(_1752, 1.0);
            _1780 = mat3(matModel[0].xyz, matModel[1].xyz, matModel[2].xyz) * normalize(mix(normalize(_1569 + (_1321 * (0.3499999940395355224609375 * vertexTexCoord.x))), _1079, vec3(mix(0.64999997615814208984375, 0.89999997615814208984375, _1380))));
            _1781 = lightViewProj * _1757;
            _1782 = vec2(0.0);
            _1783 = mvp * _1756;
            break;
        } while(false);
        _1784 = _1777;
        _1785 = _1778;
        _1786 = _1779;
        _1787 = _1780;
        _1788 = _1781;
        _1789 = _1782;
        _1790 = _1783;
        break;
    } while(false);
    pass_TEXCOORD0 = _1784;
    pass_TEXCOORD1 = _1785;
    pass_TEXCOORD2 = _1786;
    pass_TEXCOORD3 = _1787;
    pass_TEXCOORD4 = _1788;
    pass_TEXCOORD5 = _1789;
    gl_Position = _1790;
}
