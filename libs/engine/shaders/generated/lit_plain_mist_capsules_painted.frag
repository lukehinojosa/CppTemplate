// Made from lit_plain_mist_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 07e3bc0d2b15b5f4
uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
uniform vec4 paintLayers[5];
uniform vec4 paintLook;
uniform vec3 viewPos;
uniform int surfaceMaps;
uniform vec3 viewForward;
uniform float exposure;
uniform int isUnbounded;
uniform int shadowsEnabled;
uniform float shadowTexel;
uniform float shadowSharpness;
uniform vec4 nookPlace;
uniform vec2 nookTexel;
uniform float shadowTexelDepth;
uniform float lightShadowTexel;
uniform vec4 rayPlace;
uniform vec2 raySize;
uniform vec2 shadowSpace;
uniform vec4 shadowAreas[4];
uniform int shadowCount;
uniform int softShadows;
uniform int roomCount;
uniform float reflectionSize;
uniform float reflectionRows;
uniform int skyRow;
uniform float surfaceDullness;
uniform float surfaceMoreSky;
uniform vec4 roomPlace[4];
uniform vec4 roomLow[4];
uniform vec4 roomHigh[4];
uniform vec4 lightShadowPlace[8];
uniform vec4 cloudShadePlace;
uniform vec4 cloudShadeLook;
uniform vec4 capsuleFrom[96];
uniform vec4 capsuleTo[96];
uniform vec4 capsuleBodies[16];
uniform vec4 capsuleParts[16];
uniform int capsuleCount;
uniform vec3 patchCentre;
uniform float patchCell;
uniform vec4 mistAcross;
uniform vec4 mistUpward;
uniform vec4 mistAhead;
uniform vec4 mistTile;
uniform vec3 mistEye;
uniform float mistSpare;
uniform vec4 ambientCube[6];
uniform vec3 sunDirection;
uniform float sunSize;
uniform vec3 sunColor;
uniform float bakedRange;
uniform vec3 skyAbove;
uniform int lightCount;
uniform vec3 skyLevel;
uniform int rayParts;
uniform vec3 skyBelow;
uniform float raySeed;
uniform vec3 openAbove;
uniform float openAmount;
uniform vec3 openLevel;
uniform float openPad1;
uniform vec3 openBelow;
uniform float openPad2;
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
uniform vec4 lightPlace[32];
uniform vec4 lightColor[32];
uniform vec4 lightAim[32];
uniform vec4 lightSide[32];

uniform sampler2D texture0;
uniform sampler2D texture1;
uniform sampler2D texture2;
uniform sampler2D texture3;
uniform sampler2D texture4;
uniform sampler2D bakedMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2D texture5;
uniform sampler2D mistMap;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _252 = normalize(pass_TEXCOORD3);
    vec3 _253 = dFdx(pass_TEXCOORD0);
    vec3 _254 = dFdy(pass_TEXCOORD0);
    vec2 _258 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _260 = _253.xz * paintLook.x;
    vec2 _262 = _254.xz * paintLook.x;
    float _263 = _252.x;
    float _265 = _252.z;
    bool _267 = abs(_263) > abs(_265);
    vec2 _273;
    if (_267)
    {
        _273 = pass_TEXCOORD0.zy;
    }
    else
    {
        _273 = pass_TEXCOORD0.xy;
    }
    vec2 _274 = _273 * paintLook.x;
    vec2 _280;
    if (_267)
    {
        _280 = _253.zy;
    }
    else
    {
        _280 = _253.xy;
    }
    vec2 _281 = _280 * paintLook.x;
    vec2 _287;
    if (_267)
    {
        _287 = _254.zy;
    }
    else
    {
        _287 = _254.xy;
    }
    vec2 _288 = _287 * paintLook.x;
    float _289 = _252.y;
    float _290 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _289);
    float _291 = 1.0 - _290;
    float _292 = _258.x;
    float _294 = _258.y;
    vec2 _301 = vec2((_292 * 0.800000011920928955078125) - (_294 * 0.60000002384185791015625), (_292 * 0.60000002384185791015625) + (_294 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _302 = _260.x;
    float _304 = _260.y;
    vec2 _311 = vec2((_302 * 0.800000011920928955078125) - (_304 * 0.60000002384185791015625), (_302 * 0.60000002384185791015625) + (_304 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _312 = _262.x;
    float _314 = _262.y;
    vec2 _321 = vec2((_312 * 0.800000011920928955078125) - (_314 * 0.60000002384185791015625), (_312 * 0.60000002384185791015625) + (_314 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _243[5];
    _243[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _243[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _243[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _243[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _243[0] = clamp((((1.0 - _243[1]) - _243[2]) - _243[3]) - _243[4], 0.0, 1.0);
    float _349;
    _349 = 0.0;
    vec4 _244[5];
    vec3 _245[5];
    float _350;
    for (int _352 = 0; _352 < 5; _349 = _350, _352++)
    {
        _244[_352] = vec4(0.0);
        _245[_352] = vec3(0.0);
        if (_243[_352] > 0.0040000001899898052215576171875)
        {
            vec4 _403;
            if (_291 < 1.0)
            {
                vec4 _402;
                do
                {
                    if (_352 == 0)
                    {
                        _402 = textureGrad(texture0, _258, _260, _262);
                        break;
                    }
                    if (_352 == 1)
                    {
                        _402 = textureGrad(texture1, _258, _260, _262);
                        break;
                    }
                    if (_352 == 2)
                    {
                        _402 = textureGrad(texture2, _258, _260, _262);
                        break;
                    }
                    if (_352 == 3)
                    {
                        _402 = textureGrad(texture3, _258, _260, _262);
                        break;
                    }
                    _402 = textureGrad(texture4, _258, _260, _262);
                    break;
                } while(false);
                _403 = _402;
            }
            else
            {
                _403 = vec4(0.0);
            }
            vec4 _443;
            if (_291 > 0.0)
            {
                vec4 _442;
                do
                {
                    if (_352 == 0)
                    {
                        _442 = textureGrad(texture0, _274, _281, _288);
                        break;
                    }
                    if (_352 == 1)
                    {
                        _442 = textureGrad(texture1, _274, _281, _288);
                        break;
                    }
                    if (_352 == 2)
                    {
                        _442 = textureGrad(texture2, _274, _281, _288);
                        break;
                    }
                    if (_352 == 3)
                    {
                        _442 = textureGrad(texture3, _274, _281, _288);
                        break;
                    }
                    _442 = textureGrad(texture4, _274, _281, _288);
                    break;
                } while(false);
                _443 = _442;
            }
            else
            {
                _443 = vec4(0.0);
            }
            _244[_352] = mix(_403, _443, vec4(_291));
            vec4 _480;
            do
            {
                if (_352 == 0)
                {
                    _480 = textureGrad(texture0, _301, _311, _321);
                    break;
                }
                if (_352 == 1)
                {
                    _480 = textureGrad(texture1, _301, _311, _321);
                    break;
                }
                if (_352 == 2)
                {
                    _480 = textureGrad(texture2, _301, _311, _321);
                    break;
                }
                if (_352 == 3)
                {
                    _480 = textureGrad(texture3, _301, _311, _321);
                    break;
                }
                _480 = textureGrad(texture4, _301, _311, _321);
                break;
            } while(false);
            _244[_352].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _480.z));
            vec2 _491 = ((_403.xy * 2.0) - vec2(1.0)) * (_290 * 2.0);
            vec2 _496 = ((_443.xy * 2.0) - vec2(1.0)) * (_291 * 2.0);
            vec3 _509;
            if (_267)
            {
                _509 = vec3(0.0, _496.yx);
            }
            else
            {
                _509 = vec3(_496, 0.0);
            }
            _245[_352] = vec3(_491.x, 0.0, _491.y) + _509;
            _350 = max(_349, _244[_352].w + (_243[_352] * 1.60000002384185791015625));
        }
        else
        {
            _350 = _349;
        }
    }
    vec2 _518;
    vec3 _521;
    vec3 _523;
    float _525;
    _518 = vec2(0.0);
    _521 = vec3(0.0);
    _523 = vec3(0.0);
    _525 = 0.0;
    vec2 _519;
    vec3 _522;
    vec3 _524;
    float _526;
    for (int _527 = 0; _527 < 5; _518 = _519, _521 = _522, _523 = _524, _525 = _526, _527++)
    {
        float _546;
        if (_243[_527] > 0.0040000001899898052215576171875)
        {
            _546 = max(((_244[_527].w + (_243[_527] * 1.60000002384185791015625)) - _349) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _546 = 0.0;
        }
        _522 = _521 + (paintLayers[_527].xyz * ((_244[_527].z * 2.0) * _546));
        _524 = _523 + (_245[_527] * _546);
        _519 = _518 + (vec2(paintLayers[_527].w, _244[_527].w) * _546);
        _526 = _525 + _546;
    }
    float _564 = max(_525, 9.9999997473787516355514526367188e-05);
    float _567 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _568 = vec3(_564);
    float _570 = 1.0 - _567;
    vec3 _573 = normalize(_252 - ((_523 / _568) * _570));
    float _591;
    if (_243[0] > 0.0040000001899898052215576171875)
    {
        _591 = 0.5 + _244[0].z;
    }
    else
    {
        _591 = 1.0;
    }
    vec3 _593;
    _593 = vec3(0.0);
    for (int _596 = 0; _596 < 5; )
    {
        _593 += (max((pow(max(paintLayers[_596].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _243[_596]);
        _596++;
        continue;
    }
    vec3 _621 = clamp((pass_TEXCOORD2.xyz - (_593 * _570)) / vec3(max(_567, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _629 = mix(_521 / _568, (_621 * ((_621 * ((_621 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _591, vec3(_567));
    vec3 _635 = normalize(viewPos - pass_TEXCOORD0);
    float _648;
    if ((surfaceMaps & 1) != 0)
    {
        _648 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _648 = surfaceNumbers.x;
    }
    float _649 = clamp(mix(_518.x / _564, 1.0, _567), 0.07999999821186065673828125, 1.0);
    vec3 _650 = dFdx(_573);
    vec3 _651 = dFdy(_573);
    float _656 = _649 * _649;
    float _662 = sqrt(sqrt(clamp((_656 * _656) + min(0.25 * (dot(_650, _650) + dot(_651, _651)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _664 = _629 * (1.0 - _648);
    vec3 _672 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _629, vec3(_648)) * _570;
    vec3 _677 = normalize(sunDirection);
    float _678 = _662 * _662;
    float _679 = max(_678, 0.02999999932944774627685546875);
    vec3 _680 = _573 * _573;
    float _686 = _680.x;
    float _693 = _680.y;
    float _701 = _680.z;
    vec3 _704 = (((ambientCube[int(_573.x < 0.0)] * _686) + (ambientCube[(_573.y < 0.0) ? 3 : 2] * _693)) + (ambientCube[(_573.z < 0.0) ? 5 : 4] * _701)).xyz;
    float _749;
    vec3 _750;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _713 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _718 = _252 * _252;
        vec3 _743 = ((_713 * _713) * bakedRange) * clamp(_704 / max((((ambientCube[int(_263 < 0.0)] * _718.x) + (ambientCube[(_289 < 0.0) ? 3 : 2] * _718.y)) + (ambientCube[(_265 < 0.0) ? 5 : 4] * _718.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _749 = clamp(dot(_743, vec3(0.333000004291534423828125)) / max(dot(_704, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _750 = _743;
    }
    else
    {
        _749 = 1.0;
        _750 = _704;
    }
    vec3 _759 = -_573;
    vec3 _780 = (((ambientCube[int(_759.x < 0.0)] * _686) + (ambientCube[(_759.y < 0.0) ? 3 : 2] * _693)) + (ambientCube[(_759.z < 0.0) ? 5 : 4] * _701)).xyz;
    vec3 _787 = reflect(-_635, _573);
    vec4 _789 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _662) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _790 = _789.x;
    vec2 _800 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_790 * _790, exp2((-9.27999973297119140625) * max(dot(_573, _635), 0.001000000047497451305389404296875))) * _790) + _789.y)) + _789.zw;
    float _811;
    _811 = 0.0;
    float _812;
    int _814 = 0;
    for (;;)
    {
        bool _824;
        if (_814 < 16)
        {
            _824 = _814 < capsuleCount;
        }
        else
        {
            _824 = false;
        }
        if (_824)
        {
            vec3 _829 = capsuleBodies[_814].xyz - pass_TEXCOORD0;
            if (dot(_829, _829) > (capsuleBodies[_814].w * capsuleBodies[_814].w))
            {
                _812 = _811;
                int _815 = _814 + 1;
                _811 = _812;
                _814 = _815;
                continue;
            }
            int _839 = int(capsuleParts[_814].x);
            int _842 = int(capsuleParts[_814].y);
            float _844;
            _844 = _811;
            float _845;
            int _847 = _839;
            for (;;)
            {
                bool _856;
                if (_847 < (_839 + _842))
                {
                    _856 = _847 < 96;
                }
                else
                {
                    _856 = false;
                }
                if (_856)
                {
                    vec3 _866 = ((capsuleFrom[_847].xyz + capsuleTo[_847].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_866, _866) < (capsuleTo[_847].w * capsuleTo[_847].w))
                    {
                        vec3 _875 = capsuleFrom[_847].xyz - pass_TEXCOORD0;
                        vec3 _876 = capsuleTo[_847].xyz - pass_TEXCOORD0;
                        vec3 _877 = _876 - _875;
                        float _879 = max(dot(_877, _877), 9.9999999392252902907785028219223e-09);
                        float _882 = (-dot(_875, _877)) / _879;
                        vec3 _885 = _875 + (_877 * clamp(_882, 0.0, 1.0));
                        float _887 = max(length(_885), capsuleFrom[_847].w);
                        float _892 = inversesqrt(_879);
                        vec3 _893 = _877 * _892;
                        float _895 = max(length(_875), capsuleFrom[_847].w);
                        float _897 = max(length(_876), capsuleFrom[_847].w);
                        float _923 = capsuleTo[_847].w - ((0.5 * _879) * _892);
                        _845 = _844 + ((clamp((((dot(_573, _875) / _895) + (dot(_573, _876) / _897)) + ((2.0 * dot(_573, _885)) / _887)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _887) * _887) / max(_923 * _923, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_847].w * capsuleFrom[_847].w) / (_887 * _887)) + (((0.6366198062896728515625 * capsuleFrom[_847].w) / max(length(_875 + (_877 * _882)), capsuleFrom[_847].w)) * abs((dot(_876, _893) / _897) - (dot(_875, _893) / _895)))));
                    }
                    else
                    {
                        _845 = _844;
                    }
                    _844 = _845;
                    _847++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _812 = _844;
            int _815 = _814 + 1;
            _811 = _812;
            _814 = _815;
            continue;
        }
        else
        {
            break;
        }
    }
    float _937 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _518.y / _564)), 1.0, _567) * exp(-_811);
    vec3 _987;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _946 = _787 * _787;
            _987 = (((ambientCube[int(_787.x < 0.0)] * _946.x) + (ambientCube[(_787.y < 0.0) ? 3 : 2] * _946.y)) + (ambientCube[(_787.z < 0.0) ? 5 : 4] * _946.z)).xyz;
            break;
        }
        float _975 = _787.y;
        _987 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_975, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _678, 0.0199999995529651641845703125 + _678, _975)));
        break;
    } while(false);
    vec3 _991 = ((((_750 * (1.0 + (surfaceMoreSky + (_567 * paintLook.z)))) + (_780 * (_567 * paintLook.w))) * _664) + ((_987 * _749) * ((_672 * _800.x) + vec3(_800.y * clamp(50.0 * _672.y, 0.0, 1.0))))) * _937;
    vec3 _1001;
    if (surfaceGlow.w > 0.0)
    {
        _1001 = _991 + (((_780 * surfaceGlow.w) * _664) * _937);
    }
    else
    {
        _1001 = _991;
    }
    vec3 _1491;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1016;
        int _1020;
        float _1247;
        do
        {
            _1016 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1017 = dFdx(_1016);
            vec3 _1018 = dFdy(_1016);
            _1020 = shadowsEnabled;
            if (_1020 == 0)
            {
                _1247 = 0.0;
                break;
            }
            float _1024 = dot(_252, _677);
            if (_1024 <= 0.0)
            {
                _1247 = 1.0;
                break;
            }
            if (_1016.z > 1.0)
            {
                _1247 = 0.0;
                break;
            }
            float _1035 = 1.0 - (32.0 * shadowTexel);
            vec2 _1039 = _1016.xy - vec2(0.5);
            vec2 _1044 = abs((_1039 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1048 = max(_1044.x, _1044.y) * 2.0;
            bool _1055;
            if (_1048 >= _1035)
            {
                _1055 = shadowCount > 1;
            }
            else
            {
                _1055 = false;
            }
            int _1056 = int(_1055);
            bool _1057 = false;
            bool _1058 = true;
            float _1074;
            if (!_1055)
            {
                _1074 = _1048;
            }
            else
            {
                vec2 _1069 = abs((_1039 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1074 = max(_1069.x, _1069.y) * 2.0;
            }
            if (_1074 >= _1035)
            {
                _1247 = 0.0;
                break;
            }
            float _1083 = _1017.x;
            float _1084 = _1018.y;
            float _1086 = _1017.y;
            float _1087 = _1018.x;
            float _1090 = _1017.z;
            float _1092 = _1018.z;
            vec3 _1122 = vec3(_1017.xy * shadowAreas[_1056].x, _1090);
            vec3 _1127 = vec3(_1018.xy * shadowAreas[_1056].x, _1092);
            int _1130 = 0;
            int _1131 = 0;
            float _1137 = shadowTexel * 0.75;
            float _1138 = _1016.z - ((shadowTexelDepth / shadowAreas[_1056].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_1024 * _1024, 1.0)) / _1024, ((length(vec2((_1090 * _1084) - (_1086 * _1092), (_1083 * _1092) - (_1090 * _1087))) / max(abs((_1083 * _1084) - (_1086 * _1087)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1144 = abs(_1122.xy) + abs(_1127.xy);
            float _1148 = max(max(_1144.x, _1144.y), 1.0000000116860974230803549289703e-07);
            float _1151 = min(1.0, (10.0 * shadowTexel) / _1148);
            float _1152 = 0.560000002384185791015625 * _1151;
            vec3 _1153 = _1122 * _1152;
            float _1154 = 0.189999997615814208984375 * _1151;
            vec3 _1155 = _1122 * _1154;
            vec3 _1156 = _1127 * _1152;
            vec3 _1157 = _1127 * _1154;
            float _1159 = shadowTexel * (-0.75);
            vec3 _1161 = (_1155 + _1156) + vec3(_1159, _1159, 0.0);
            vec2 _1165 = vec2(float(_1056 - 2 * (_1056 / 2)), 0.0) + vec3(((_1039 * shadowAreas[_1056].x) + vec2(0.5)) + shadowAreas[_1056].yz, _1138).xy;
            vec3 _1178 = (_1153 - _1157) + vec3(_1137, _1159, 0.0);
            vec3 _1192 = (_1157 - _1153) + vec3(_1159, _1137, 0.0);
            vec3 _1206 = (vec3(_1137, _1137, 0.0) - _1155) - _1156;
            float _1219 = 2.5 * shadowTexel;
            float _1230 = clamp(((((((textureLod(shadowMap, vec3((_1165 + _1161.xy) * shadowSpace, _1138 + min(_1161.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1165 + _1178.xy) * shadowSpace, _1138 + min(_1178.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1165 + _1192.xy) * shadowSpace, _1138 + min(_1192.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1165 + _1206.xy) * shadowSpace, _1138 + min(_1206.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1219 / clamp(1.5 * _1148, shadowTexel * 0.3125, _1219), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1231 = 2;
            int _1232 = 1;
            float _1246;
            if ((_1055 ? 2 : 1) < shadowCount)
            {
                _1246 = 1.0 - _1230;
            }
            else
            {
                _1246 = (1.0 - _1230) * clamp((_1035 - _1074) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1247 = _1246;
            break;
        } while(false);
        float _1248 = 1.0 - _1247;
        bool _1255;
        if (_1020 != 0)
        {
            _1255 = shadowCount == 0;
        }
        else
        {
            _1255 = true;
        }
        bool _1261;
        if (!_1255)
        {
            _1261 = _1016.z > 1.0;
        }
        else
        {
            _1261 = true;
        }
        bool _1286;
        if (!_1261)
        {
            int _1267 = shadowCount - 1;
            vec2 _1276 = abs(((_1016.xy - vec2(0.5)) * shadowAreas[_1267].x) + shadowAreas[_1267].yz);
            _1286 = (max(_1276.x, _1276.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1286 = true;
        }
        float _1410;
        if (_1286)
        {
            float _1292 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1294;
            _1294 = 1.0;
            float _1295;
            int _1297 = 0;
            for (;;)
            {
                bool _1307;
                if (_1297 < 16)
                {
                    _1307 = _1297 < capsuleCount;
                }
                else
                {
                    _1307 = false;
                }
                if (_1307)
                {
                    vec3 _1312 = capsuleBodies[_1297].xyz - pass_TEXCOORD0;
                    vec3 _1316 = _1312 - (_677 * clamp(dot(_1312, _677), 0.0, 10000.0));
                    if (dot(_1316, _1316) > (capsuleParts[_1297].z * capsuleParts[_1297].z))
                    {
                        _1295 = _1294;
                        int _1298 = _1297 + 1;
                        _1294 = _1295;
                        _1297 = _1298;
                        continue;
                    }
                    int _1326 = int(capsuleParts[_1297].x);
                    int _1329 = int(capsuleParts[_1297].y);
                    float _1331;
                    _1331 = _1294;
                    float _1332;
                    int _1334 = _1326;
                    for (;;)
                    {
                        bool _1343;
                        if (_1334 < (_1326 + _1329))
                        {
                            _1343 = _1334 < 96;
                        }
                        else
                        {
                            _1343 = false;
                        }
                        if (_1343)
                        {
                            float _1408;
                            do
                            {
                                vec3 _1351 = capsuleFrom[_1334].xyz - pass_TEXCOORD0;
                                vec3 _1355 = capsuleTo[_1334].xyz - capsuleFrom[_1334].xyz;
                                float _1357 = max(dot(_1355, _1355), 9.9999999392252902907785028219223e-09);
                                float _1358 = dot(_677, _1355);
                                float _1360 = dot(_1355, _1351);
                                float _1362 = _1357 - (_1358 * _1358);
                                vec3 _1367 = _1351 + (_1355 * clamp((-_1360) / _1357, 0.0, 1.0));
                                if (dot(_1367, _1367) < ((2.25 * capsuleFrom[_1334].w) * capsuleFrom[_1334].w))
                                {
                                    _1408 = 1.0;
                                    break;
                                }
                                float _1383;
                                if (_1362 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1383 = clamp(((dot(_677, _1351) * _1357) - (_1358 * _1360)) / _1362, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1383 = 0.0;
                                }
                                vec3 _1389 = _1351 + (_1355 * clamp(((_1358 * _1383) - _1360) / _1357, 0.0, 1.0));
                                float _1391 = clamp(dot(_677, _1389), 0.0, 10000.0);
                                float _1392 = max(_1391, capsuleFrom[_1334].w);
                                float _1396 = length(_1389 - (_677 * _1391)) / _1392;
                                float _1397 = capsuleFrom[_1334].w / _1392;
                                _1408 = 1.0 - clamp((min(_1396 + _1397, _1292) - max(_1396 - _1397, -_1292)) / (2.0 * _1292), 0.0, 1.0);
                                break;
                            } while(false);
                            _1332 = _1331 * _1408;
                            _1331 = _1332;
                            _1334++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1295 = _1331;
                    int _1298 = _1297 + 1;
                    _1294 = _1295;
                    _1297 = _1298;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1410 = _1248 * _1294;
        }
        else
        {
            _1410 = _1248;
        }
        float _1411 = dot(_573, _677);
        vec3 _1414 = normalize(_677 + _635);
        vec3 _1415 = cross(_573, _1414);
        float _1417 = clamp(dot(_677, _1414), 0.0, 1.0);
        float _1420 = clamp(dot(_573, _1414), 0.0, 1.0) * _679;
        float _1424 = _679 / (dot(_1415, _1415) + (_1420 * _1420));
        float _1487;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1487 = 1.0;
                break;
            }
            vec2 _1464 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1466 = abs(_1464 - vec2(0.5));
            _1487 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1464, 0.0).x, clamp((0.5 - max(_1466.x, _1466.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1491 = _1001 + ((((sunColor * clamp(_1411, 0.0, 1.0)) * (_664 + (_672 * min((_1424 * _1424) / (max(_1417 * _1417, 0.100000001490116119384765625) * ((_679 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _664) * (surfaceGlow.w * clamp(-_1411, 0.0, 1.0)))) * (_1410 * _1487));
    }
    else
    {
        _1491 = _1001;
    }
    vec3 _1493;
    _1493 = _1491;
    vec3 _1494;
    int _1496 = 0;
    for (;;)
    {
        bool _1506;
        if (_1496 < 32)
        {
            _1506 = _1496 < lightCount;
        }
        else
        {
            _1506 = false;
        }
        if (_1506)
        {
            vec3 _1511 = lightPlace[_1496].xyz - pass_TEXCOORD0;
            float _1512 = dot(_1511, _1511);
            float _1515 = lightPlace[_1496].w * lightPlace[_1496].w;
            if (_1512 < _1515)
            {
                int _1527 = int(lightColor[_1496].w) & 3;
                vec3 _1540;
                if (_1527 >= 2)
                {
                    _1540 = _1511 + (lightSide[_1496].xyz * clamp((-dot(_1511, lightSide[_1496].xyz)) / max(dot(lightSide[_1496].xyz, lightSide[_1496].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1540 = _1511;
                }
                float _1541 = dot(_1540, _1540);
                vec3 _1544 = _1540 * inversesqrt(max(_1541, 9.9999999747524270787835121154785e-07));
                float _1545 = _1512 / _1515;
                float _1548 = clamp(1.0 - (_1545 * _1545), 0.0, 1.0);
                float _1554 = (_1548 * _1548) / max(_1541, max(lightAim[_1496].w * lightAim[_1496].w, 0.00999999977648258209228515625));
                float _1578;
                if (_1527 == 1)
                {
                    float _1566 = clamp((dot(-_1544, lightAim[_1496].xyz) - lightSide[_1496].x) * lightSide[_1496].y, 0.0, 1.0);
                    _1578 = _1554 * (_1566 * _1566);
                }
                else
                {
                    float _1577;
                    if (_1527 == 2)
                    {
                        _1577 = _1554 * clamp(-dot(_1544, lightAim[_1496].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1577 = _1554;
                    }
                    _1578 = _1577;
                }
                bvec3 _1587 = bvec3((int(lightColor[_1496].w) & 64) != 0);
                vec3 _1592 = normalize(_1544 + _635);
                vec3 _1593 = cross(_573, _1592);
                float _1595 = clamp(dot(_1544, _1592), 0.0, 1.0);
                float _1598 = clamp(dot(_573, _1592), 0.0, 1.0) * _679;
                float _1602 = _679 / (dot(_1593, _1593) + (_1598 * _1598));
                vec3 _1614 = (min(lightColor[_1496].xyz * _1578, vec3(1000.0)) * clamp(dot(_573, _1544), 0.0, 1.0)) * (vec3(_1587.x ? vec3(0.0).x : _664.x, _1587.y ? vec3(0.0).y : _664.y, _1587.z ? vec3(0.0).z : _664.z) + (_672 * min((_1602 * _1602) / (max(_1595 * _1595, 0.100000001490116119384765625) * ((_679 * 4.0) + 2.0)), 64.0)));
                bool _1620;
                if (lightColor[_1496].w >= 128.0)
                {
                    _1620 = any(greaterThan(_1614, vec3(0.0)));
                }
                else
                {
                    _1620 = false;
                }
                vec3 _1749;
                if (_1620)
                {
                    float _1624 = max(length(_1511), 0.001000000047497451305389404296875);
                    vec3 _1626 = _1511 / vec3(_1624);
                    float _1631 = max(max(lightAim[_1496].w, 0.0199999995529651641845703125) / _1624, 0.00200000009499490261077880859375);
                    float _1633;
                    _1633 = 1.0;
                    float _1634;
                    int _1636 = 0;
                    for (;;)
                    {
                        bool _1646;
                        if (_1636 < 16)
                        {
                            _1646 = _1636 < capsuleCount;
                        }
                        else
                        {
                            _1646 = false;
                        }
                        if (_1646)
                        {
                            vec3 _1651 = capsuleBodies[_1636].xyz - pass_TEXCOORD0;
                            vec3 _1655 = _1651 - (_1626 * clamp(dot(_1651, _1626), 0.0, _1624));
                            if (dot(_1655, _1655) > (capsuleParts[_1636].z * capsuleParts[_1636].z))
                            {
                                _1634 = _1633;
                                int _1637 = _1636 + 1;
                                _1633 = _1634;
                                _1636 = _1637;
                                continue;
                            }
                            int _1665 = int(capsuleParts[_1636].x);
                            int _1668 = int(capsuleParts[_1636].y);
                            float _1670;
                            _1670 = _1633;
                            float _1671;
                            int _1673 = _1665;
                            for (;;)
                            {
                                bool _1682;
                                if (_1673 < (_1665 + _1668))
                                {
                                    _1682 = _1673 < 96;
                                }
                                else
                                {
                                    _1682 = false;
                                }
                                if (_1682)
                                {
                                    float _1747;
                                    do
                                    {
                                        vec3 _1690 = capsuleFrom[_1673].xyz - pass_TEXCOORD0;
                                        vec3 _1694 = capsuleTo[_1673].xyz - capsuleFrom[_1673].xyz;
                                        float _1696 = max(dot(_1694, _1694), 9.9999999392252902907785028219223e-09);
                                        float _1697 = dot(_1626, _1694);
                                        float _1699 = dot(_1694, _1690);
                                        float _1701 = _1696 - (_1697 * _1697);
                                        vec3 _1706 = _1690 + (_1694 * clamp((-_1699) / _1696, 0.0, 1.0));
                                        if (dot(_1706, _1706) < ((2.25 * capsuleFrom[_1673].w) * capsuleFrom[_1673].w))
                                        {
                                            _1747 = 1.0;
                                            break;
                                        }
                                        float _1722;
                                        if (_1701 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1722 = clamp(((dot(_1626, _1690) * _1696) - (_1697 * _1699)) / _1701, 0.0, _1624);
                                        }
                                        else
                                        {
                                            _1722 = 0.0;
                                        }
                                        vec3 _1728 = _1690 + (_1694 * clamp(((_1697 * _1722) - _1699) / _1696, 0.0, 1.0));
                                        float _1730 = clamp(dot(_1626, _1728), 0.0, _1624);
                                        float _1731 = max(_1730, capsuleFrom[_1673].w);
                                        float _1735 = length(_1728 - (_1626 * _1730)) / _1731;
                                        float _1736 = capsuleFrom[_1673].w / _1731;
                                        _1747 = 1.0 - clamp((min(_1735 + _1736, _1631) - max(_1735 - _1736, -_1631)) / (2.0 * _1631), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1671 = _1670 * _1747;
                                    _1670 = _1671;
                                    _1673++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1634 = _1670;
                            int _1637 = _1636 + 1;
                            _1633 = _1634;
                            _1636 = _1637;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1749 = _1614 * _1633;
                }
                else
                {
                    _1749 = _1614;
                }
                _1494 = _1493 + _1749;
            }
            else
            {
                _1494 = _1493;
            }
            _1493 = _1494;
            _1496++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1769;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1762 = texture(texture5, pass_TEXCOORD1).xyz;
        _1769 = surfaceGlow.xyz * (_1762 * ((_1762 * ((_1762 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1769 = surfaceGlow.xyz;
    }
    vec3 _1773 = (_1493 + _1769) * exposure;
    vec3 _1846;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1846 = _1773;
            break;
        }
        vec3 _1781 = pass_TEXCOORD0 - viewPos;
        float _1783 = max(length(_1781), 0.001000000047497451305389404296875);
        float _1785 = dot(_1781, sunDirection) / _1783;
        float _1788 = airAhead * airAhead;
        float _1794 = inversesqrt(max((1.0 + _1788) - ((2.0 * airAhead) * _1785), 9.9999997473787516355514526367188e-05));
        float _1823 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1826 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1827 = _1826 - _1823;
        float _1841;
        if (abs(_1827) > 0.001000000047497451305389404296875)
        {
            _1841 = (exp(-_1823) - exp(-_1826)) / _1827;
        }
        else
        {
            _1841 = exp(-_1823);
        }
        _1846 = mix(((airEven * (1.0 + (_1785 * _1785))) + (airForward * ((((1.0 - _1788) * _1794) * _1794) * _1794))) + airAround, _1773, exp((-airHides) * (_1783 * _1841)));
        break;
    } while(false);
    vec3 _1884;
    if (isUnbounded != 0)
    {
        _1884 = _1846;
    }
    else
    {
        vec3 _1883;
        do
        {
            float _1859 = max(_1846.x, max(_1846.y, _1846.z));
            if (_1859 < 0.7599999904632568359375)
            {
                _1883 = _1846;
                break;
            }
            float _1865 = 1.0 - (0.0576000027358531951904296875 / (_1859 + (-0.519999980926513671875)));
            _1883 = mix(mix(vec3(_1865), (_1846 * _1865) / vec3(_1859), vec3(1.0 / ((0.1500000059604644775390625 * (_1859 - _1865)) + 1.0))), mix(_1846, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1846, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1846)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1884 = _1883;
    }
    bool _1889;
    vec3 _1907;
    do
    {
        _1889 = mistAhead.w <= 0.0;
        if (_1889)
        {
            _1907 = viewPos;
            break;
        }
        vec3 _1894 = pass_TEXCOORD0 - mistEye;
        _1907 = mistEye + (_1894 * min(1.0 / max(dot(_1894, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1979;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1979 = _1884;
            break;
        }
        vec3 _1915 = pass_TEXCOORD0 - _1907;
        float _1920 = sqrt(dot(_1915, _1915) * dot(sunDirection.xz, sunDirection.xz));
        float _1929;
        if (_1920 > 9.9999997473787516355514526367188e-05)
        {
            _1929 = clamp(dot(_1915.xz, sunDirection.xz) / _1920, 0.0, 1.0);
        }
        else
        {
            _1929 = 0.0;
        }
        float _1956 = max((_1907.y - fogFloor) * fogThinning, -4.0);
        float _1959 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1960 = _1959 - _1956;
        float _1974;
        if (abs(_1960) > 0.001000000047497451305389404296875)
        {
            _1974 = (exp(-_1956) - exp(-_1959)) / _1960;
        }
        else
        {
            _1974 = exp(-_1956);
        }
        _1979 = mix(mix(fogColor, fogSunColor, vec3(_1929)) + (fogGlow * pow(clamp(dot(normalize(_1915), sunDirection), 0.0, 1.0), 12.0)), _1884, vec3(exp(((-fogThickness) * length(_1915)) * _1974)));
        break;
    } while(false);
    vec3 _2113;
    do
    {
        if (_1889)
        {
            _2113 = _1979;
            break;
        }
        vec3 _1986 = pass_TEXCOORD0 - mistEye;
        float _1990 = dot(_1986, mistAhead.xyz);
        vec2 _2004 = vec2(0.5) + ((vec2(dot(_1986, mistAcross.xyz), dot(_1986, mistUpward.xyz)) * 0.5) / vec2(max(_1990, 9.9999997473787516355514526367188e-05)));
        float _2012 = sqrt(clamp(_1990 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2015 = floor(_2012 + (-0.5));
        float _2016 = (_2012 - 1.0) - _2015;
        float _2017 = _2015 - 1.0;
        vec4 _2042;
        do
        {
            if (_2017 < 0.0)
            {
                _2042 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2032 = mistTile.xy * 0.5;
            _2042 = textureLod(mistMap, (vec2(_2017 - mistTile.z * trunc(_2017 / mistTile.z), floor(_2017 / mistTile.z)) + clamp(_2004, _2032, vec2(1.0) - _2032)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2043 = 0.5 - _2016;
        float _2049 = min(_2015 + 1.0, mistUpward.w - 1.0);
        vec4 _2074;
        do
        {
            if (_2049 < 0.0)
            {
                _2074 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2064 = mistTile.xy * 0.5;
            _2074 = textureLod(mistMap, (vec2(_2049 - mistTile.z * trunc(_2049 / mistTile.z), floor(_2049 / mistTile.z)) + clamp(_2004, _2064, vec2(1.0) - _2064)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2075 = 0.5 + _2016;
        vec4 _2103;
        do
        {
            if (_2015 < 0.0)
            {
                _2103 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2093 = mistTile.xy * 0.5;
            _2103 = textureLod(mistMap, (vec2(_2015 - mistTile.z * trunc(_2015 / mistTile.z), floor(_2015 / mistTile.z)) + clamp(_2004, _2093, vec2(1.0) - _2093)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2108 = ((_2042 * ((0.5 * _2043) * _2043)) + (_2103 * (0.75 - (_2016 * _2016)))) + (_2074 * ((0.5 * _2075) * _2075));
        _2113 = (_1979 * _2108.w) + _2108.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2113, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
