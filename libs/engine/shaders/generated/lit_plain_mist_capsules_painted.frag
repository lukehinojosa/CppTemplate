// Made from lit_plain_mist_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. d224451ba0d8ea0a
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
    vec3 _251 = normalize(pass_TEXCOORD3);
    vec3 _252 = dFdx(pass_TEXCOORD0);
    vec3 _253 = dFdy(pass_TEXCOORD0);
    vec2 _257 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _259 = _252.xz * paintLook.x;
    vec2 _261 = _253.xz * paintLook.x;
    float _262 = _251.x;
    float _264 = _251.z;
    bool _266 = abs(_262) > abs(_264);
    vec2 _272;
    if (_266)
    {
        _272 = pass_TEXCOORD0.zy;
    }
    else
    {
        _272 = pass_TEXCOORD0.xy;
    }
    vec2 _273 = _272 * paintLook.x;
    vec2 _279;
    if (_266)
    {
        _279 = _252.zy;
    }
    else
    {
        _279 = _252.xy;
    }
    vec2 _280 = _279 * paintLook.x;
    vec2 _286;
    if (_266)
    {
        _286 = _253.zy;
    }
    else
    {
        _286 = _253.xy;
    }
    vec2 _287 = _286 * paintLook.x;
    float _288 = _251.y;
    float _289 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _288);
    float _290 = 1.0 - _289;
    float _291 = _257.x;
    float _293 = _257.y;
    vec2 _300 = vec2((_291 * 0.800000011920928955078125) - (_293 * 0.60000002384185791015625), (_291 * 0.60000002384185791015625) + (_293 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _301 = _259.x;
    float _303 = _259.y;
    vec2 _310 = vec2((_301 * 0.800000011920928955078125) - (_303 * 0.60000002384185791015625), (_301 * 0.60000002384185791015625) + (_303 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _311 = _261.x;
    float _313 = _261.y;
    vec2 _320 = vec2((_311 * 0.800000011920928955078125) - (_313 * 0.60000002384185791015625), (_311 * 0.60000002384185791015625) + (_313 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _242[5];
    _242[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _242[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _242[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _242[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _242[0] = clamp((((1.0 - _242[1]) - _242[2]) - _242[3]) - _242[4], 0.0, 1.0);
    float _348;
    _348 = 0.0;
    vec4 _243[5];
    vec3 _244[5];
    float _349;
    for (int _351 = 0; _351 < 5; _348 = _349, _351++)
    {
        _243[_351] = vec4(0.0);
        _244[_351] = vec3(0.0);
        if (_242[_351] > 0.0040000001899898052215576171875)
        {
            vec4 _402;
            if (_290 < 1.0)
            {
                vec4 _401;
                do
                {
                    if (_351 == 0)
                    {
                        _401 = textureGrad(texture0, _257, _259, _261);
                        break;
                    }
                    if (_351 == 1)
                    {
                        _401 = textureGrad(texture1, _257, _259, _261);
                        break;
                    }
                    if (_351 == 2)
                    {
                        _401 = textureGrad(texture2, _257, _259, _261);
                        break;
                    }
                    if (_351 == 3)
                    {
                        _401 = textureGrad(texture3, _257, _259, _261);
                        break;
                    }
                    _401 = textureGrad(texture4, _257, _259, _261);
                    break;
                } while(false);
                _402 = _401;
            }
            else
            {
                _402 = vec4(0.0);
            }
            vec4 _442;
            if (_290 > 0.0)
            {
                vec4 _441;
                do
                {
                    if (_351 == 0)
                    {
                        _441 = textureGrad(texture0, _273, _280, _287);
                        break;
                    }
                    if (_351 == 1)
                    {
                        _441 = textureGrad(texture1, _273, _280, _287);
                        break;
                    }
                    if (_351 == 2)
                    {
                        _441 = textureGrad(texture2, _273, _280, _287);
                        break;
                    }
                    if (_351 == 3)
                    {
                        _441 = textureGrad(texture3, _273, _280, _287);
                        break;
                    }
                    _441 = textureGrad(texture4, _273, _280, _287);
                    break;
                } while(false);
                _442 = _441;
            }
            else
            {
                _442 = vec4(0.0);
            }
            _243[_351] = mix(_402, _442, vec4(_290));
            vec4 _479;
            do
            {
                if (_351 == 0)
                {
                    _479 = textureGrad(texture0, _300, _310, _320);
                    break;
                }
                if (_351 == 1)
                {
                    _479 = textureGrad(texture1, _300, _310, _320);
                    break;
                }
                if (_351 == 2)
                {
                    _479 = textureGrad(texture2, _300, _310, _320);
                    break;
                }
                if (_351 == 3)
                {
                    _479 = textureGrad(texture3, _300, _310, _320);
                    break;
                }
                _479 = textureGrad(texture4, _300, _310, _320);
                break;
            } while(false);
            _243[_351].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _479.z));
            vec2 _490 = ((_402.xy * 2.0) - vec2(1.0)) * (_289 * 2.0);
            vec2 _495 = ((_442.xy * 2.0) - vec2(1.0)) * (_290 * 2.0);
            vec3 _508;
            if (_266)
            {
                _508 = vec3(0.0, _495.yx);
            }
            else
            {
                _508 = vec3(_495, 0.0);
            }
            _244[_351] = vec3(_490.x, 0.0, _490.y) + _508;
            _349 = max(_348, _243[_351].w + (_242[_351] * 1.60000002384185791015625));
        }
        else
        {
            _349 = _348;
        }
    }
    vec2 _517;
    vec3 _520;
    vec3 _522;
    float _524;
    _517 = vec2(0.0);
    _520 = vec3(0.0);
    _522 = vec3(0.0);
    _524 = 0.0;
    vec2 _518;
    vec3 _521;
    vec3 _523;
    float _525;
    for (int _526 = 0; _526 < 5; _517 = _518, _520 = _521, _522 = _523, _524 = _525, _526++)
    {
        float _545;
        if (_242[_526] > 0.0040000001899898052215576171875)
        {
            _545 = max(((_243[_526].w + (_242[_526] * 1.60000002384185791015625)) - _348) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _545 = 0.0;
        }
        _521 = _520 + (paintLayers[_526].xyz * ((_243[_526].z * 2.0) * _545));
        _523 = _522 + (_244[_526] * _545);
        _518 = _517 + (vec2(paintLayers[_526].w, _243[_526].w) * _545);
        _525 = _524 + _545;
    }
    float _563 = max(_524, 9.9999997473787516355514526367188e-05);
    float _566 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _567 = vec3(_563);
    float _569 = 1.0 - _566;
    vec3 _572 = normalize(_251 - ((_522 / _567) * _569));
    float _590;
    if (_242[0] > 0.0040000001899898052215576171875)
    {
        _590 = 0.5 + _243[0].z;
    }
    else
    {
        _590 = 1.0;
    }
    vec3 _592;
    _592 = vec3(0.0);
    for (int _595 = 0; _595 < 5; )
    {
        _592 += (max((pow(max(paintLayers[_595].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _242[_595]);
        _595++;
        continue;
    }
    vec3 _620 = clamp((pass_TEXCOORD2.xyz - (_592 * _569)) / vec3(max(_566, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _628 = mix(_520 / _567, (_620 * ((_620 * ((_620 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _590, vec3(_566));
    vec3 _634 = normalize(viewPos - pass_TEXCOORD0);
    float _647;
    if ((surfaceMaps & 1) != 0)
    {
        _647 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _647 = surfaceNumbers.x;
    }
    float _648 = clamp(mix(_517.x / _563, 1.0, _566), 0.07999999821186065673828125, 1.0);
    vec3 _649 = dFdx(_572);
    vec3 _650 = dFdy(_572);
    float _655 = _648 * _648;
    float _661 = sqrt(sqrt(clamp((_655 * _655) + min(0.25 * (dot(_649, _649) + dot(_650, _650)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _663 = _628 * (1.0 - _647);
    vec3 _671 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _628, vec3(_647)) * _569;
    vec3 _676 = normalize(sunDirection);
    float _677 = _661 * _661;
    float _678 = max(_677, 0.02999999932944774627685546875);
    vec3 _679 = _572 * _572;
    float _685 = _679.x;
    float _692 = _679.y;
    float _700 = _679.z;
    vec3 _703 = (((ambientCube[int(_572.x < 0.0)] * _685) + (ambientCube[(_572.y < 0.0) ? 3 : 2] * _692)) + (ambientCube[(_572.z < 0.0) ? 5 : 4] * _700)).xyz;
    float _748;
    vec3 _749;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _712 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _717 = _251 * _251;
        vec3 _742 = ((_712 * _712) * bakedRange) * clamp(_703 / max((((ambientCube[int(_262 < 0.0)] * _717.x) + (ambientCube[(_288 < 0.0) ? 3 : 2] * _717.y)) + (ambientCube[(_264 < 0.0) ? 5 : 4] * _717.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _748 = clamp(dot(_742, vec3(0.333000004291534423828125)) / max(dot(_703, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _749 = _742;
    }
    else
    {
        _748 = 1.0;
        _749 = _703;
    }
    vec3 _758 = -_572;
    vec3 _779 = (((ambientCube[int(_758.x < 0.0)] * _685) + (ambientCube[(_758.y < 0.0) ? 3 : 2] * _692)) + (ambientCube[(_758.z < 0.0) ? 5 : 4] * _700)).xyz;
    vec3 _786 = reflect(-_634, _572);
    vec4 _788 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _661) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _789 = _788.x;
    vec2 _799 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_789 * _789, exp2((-9.27999973297119140625) * max(dot(_572, _634), 0.001000000047497451305389404296875))) * _789) + _788.y)) + _788.zw;
    float _810;
    _810 = 0.0;
    float _811;
    int _813 = 0;
    for (;;)
    {
        bool _823;
        if (_813 < 16)
        {
            _823 = _813 < capsuleCount;
        }
        else
        {
            _823 = false;
        }
        if (_823)
        {
            vec3 _828 = capsuleBodies[_813].xyz - pass_TEXCOORD0;
            if (dot(_828, _828) > (capsuleBodies[_813].w * capsuleBodies[_813].w))
            {
                _811 = _810;
                int _814 = _813 + 1;
                _810 = _811;
                _813 = _814;
                continue;
            }
            int _838 = int(capsuleParts[_813].x);
            int _841 = int(capsuleParts[_813].y);
            float _843;
            _843 = _810;
            float _844;
            int _846 = _838;
            for (;;)
            {
                bool _855;
                if (_846 < (_838 + _841))
                {
                    _855 = _846 < 96;
                }
                else
                {
                    _855 = false;
                }
                if (_855)
                {
                    vec3 _865 = ((capsuleFrom[_846].xyz + capsuleTo[_846].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_865, _865) < (capsuleTo[_846].w * capsuleTo[_846].w))
                    {
                        vec3 _874 = capsuleFrom[_846].xyz - pass_TEXCOORD0;
                        vec3 _875 = capsuleTo[_846].xyz - pass_TEXCOORD0;
                        vec3 _876 = _875 - _874;
                        float _878 = max(dot(_876, _876), 9.9999999392252902907785028219223e-09);
                        float _881 = (-dot(_874, _876)) / _878;
                        vec3 _884 = _874 + (_876 * clamp(_881, 0.0, 1.0));
                        float _886 = max(length(_884), capsuleFrom[_846].w);
                        float _891 = inversesqrt(_878);
                        vec3 _892 = _876 * _891;
                        float _894 = max(length(_874), capsuleFrom[_846].w);
                        float _896 = max(length(_875), capsuleFrom[_846].w);
                        float _922 = capsuleTo[_846].w - ((0.5 * _878) * _891);
                        _844 = _843 + ((clamp((((dot(_572, _874) / _894) + (dot(_572, _875) / _896)) + ((2.0 * dot(_572, _884)) / _886)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _886) * _886) / max(_922 * _922, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_846].w * capsuleFrom[_846].w) / (_886 * _886)) + (((0.6366198062896728515625 * capsuleFrom[_846].w) / max(length(_874 + (_876 * _881)), capsuleFrom[_846].w)) * abs((dot(_875, _892) / _896) - (dot(_874, _892) / _894)))));
                    }
                    else
                    {
                        _844 = _843;
                    }
                    _843 = _844;
                    _846++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _811 = _843;
            int _814 = _813 + 1;
            _810 = _811;
            _813 = _814;
            continue;
        }
        else
        {
            break;
        }
    }
    float _936 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _517.y / _563)), 1.0, _566) * exp(-_810);
    vec3 _986;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _945 = _786 * _786;
            _986 = (((ambientCube[int(_786.x < 0.0)] * _945.x) + (ambientCube[(_786.y < 0.0) ? 3 : 2] * _945.y)) + (ambientCube[(_786.z < 0.0) ? 5 : 4] * _945.z)).xyz;
            break;
        }
        float _974 = _786.y;
        _986 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_974, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _677, 0.0199999995529651641845703125 + _677, _974)));
        break;
    } while(false);
    vec3 _990 = ((((_749 * (1.0 + (surfaceMoreSky + (_566 * paintLook.z)))) + (_779 * (_566 * paintLook.w))) * _663) + ((_986 * _748) * ((_671 * _799.x) + vec3(_799.y * clamp(50.0 * _671.y, 0.0, 1.0))))) * _936;
    vec3 _1000;
    if (surfaceGlow.w > 0.0)
    {
        _1000 = _990 + (((_779 * surfaceGlow.w) * _663) * _936);
    }
    else
    {
        _1000 = _990;
    }
    vec3 _1490;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1015;
        int _1019;
        float _1246;
        do
        {
            _1015 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1016 = dFdx(_1015);
            vec3 _1017 = dFdy(_1015);
            _1019 = shadowsEnabled;
            if (_1019 == 0)
            {
                _1246 = 0.0;
                break;
            }
            float _1023 = dot(_251, _676);
            if (_1023 <= 0.0)
            {
                _1246 = 1.0;
                break;
            }
            if (_1015.z > 1.0)
            {
                _1246 = 0.0;
                break;
            }
            float _1034 = 1.0 - (32.0 * shadowTexel);
            vec2 _1038 = _1015.xy - vec2(0.5);
            vec2 _1043 = abs((_1038 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1047 = max(_1043.x, _1043.y) * 2.0;
            bool _1054;
            if (_1047 >= _1034)
            {
                _1054 = shadowCount > 1;
            }
            else
            {
                _1054 = false;
            }
            int _1055 = int(_1054);
            bool _1056 = false;
            bool _1057 = true;
            float _1073;
            if (!_1054)
            {
                _1073 = _1047;
            }
            else
            {
                vec2 _1068 = abs((_1038 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1073 = max(_1068.x, _1068.y) * 2.0;
            }
            if (_1073 >= _1034)
            {
                _1246 = 0.0;
                break;
            }
            float _1082 = _1016.x;
            float _1083 = _1017.y;
            float _1085 = _1016.y;
            float _1086 = _1017.x;
            float _1089 = _1016.z;
            float _1091 = _1017.z;
            vec3 _1121 = vec3(_1016.xy * shadowAreas[_1055].x, _1089);
            vec3 _1126 = vec3(_1017.xy * shadowAreas[_1055].x, _1091);
            int _1129 = 0;
            int _1130 = 0;
            float _1136 = shadowTexel * 0.75;
            float _1137 = _1015.z - ((shadowTexelDepth / shadowAreas[_1055].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_1023 * _1023, 1.0)) / _1023, ((length(vec2((_1089 * _1083) - (_1085 * _1091), (_1082 * _1091) - (_1089 * _1086))) / max(abs((_1082 * _1083) - (_1085 * _1086)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1143 = abs(_1121.xy) + abs(_1126.xy);
            float _1147 = max(max(_1143.x, _1143.y), 1.0000000116860974230803549289703e-07);
            float _1150 = min(1.0, (10.0 * shadowTexel) / _1147);
            float _1151 = 0.560000002384185791015625 * _1150;
            vec3 _1152 = _1121 * _1151;
            float _1153 = 0.189999997615814208984375 * _1150;
            vec3 _1154 = _1121 * _1153;
            vec3 _1155 = _1126 * _1151;
            vec3 _1156 = _1126 * _1153;
            float _1158 = shadowTexel * (-0.75);
            vec3 _1160 = (_1154 + _1155) + vec3(_1158, _1158, 0.0);
            vec2 _1164 = vec2(float(_1055 - 2 * (_1055 / 2)), 0.0) + vec3(((_1038 * shadowAreas[_1055].x) + vec2(0.5)) + shadowAreas[_1055].yz, _1137).xy;
            vec3 _1177 = (_1152 - _1156) + vec3(_1136, _1158, 0.0);
            vec3 _1191 = (_1156 - _1152) + vec3(_1158, _1136, 0.0);
            vec3 _1205 = (vec3(_1136, _1136, 0.0) - _1154) - _1155;
            float _1218 = 2.5 * shadowTexel;
            float _1229 = clamp(((((((textureLod(shadowMap, vec3((_1164 + _1160.xy) * shadowSpace, _1137 + min(_1160.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1164 + _1177.xy) * shadowSpace, _1137 + min(_1177.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1164 + _1191.xy) * shadowSpace, _1137 + min(_1191.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1164 + _1205.xy) * shadowSpace, _1137 + min(_1205.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1218 / clamp(1.5 * _1147, shadowTexel * 0.3125, _1218), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1230 = 2;
            int _1231 = 1;
            float _1245;
            if ((_1054 ? 2 : 1) < shadowCount)
            {
                _1245 = 1.0 - _1229;
            }
            else
            {
                _1245 = (1.0 - _1229) * clamp((_1034 - _1073) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1246 = _1245;
            break;
        } while(false);
        float _1247 = 1.0 - _1246;
        bool _1254;
        if (_1019 != 0)
        {
            _1254 = shadowCount == 0;
        }
        else
        {
            _1254 = true;
        }
        bool _1260;
        if (!_1254)
        {
            _1260 = _1015.z > 1.0;
        }
        else
        {
            _1260 = true;
        }
        bool _1285;
        if (!_1260)
        {
            int _1266 = shadowCount - 1;
            vec2 _1275 = abs(((_1015.xy - vec2(0.5)) * shadowAreas[_1266].x) + shadowAreas[_1266].yz);
            _1285 = (max(_1275.x, _1275.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1285 = true;
        }
        float _1409;
        if (_1285)
        {
            float _1291 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1293;
            _1293 = 1.0;
            float _1294;
            int _1296 = 0;
            for (;;)
            {
                bool _1306;
                if (_1296 < 16)
                {
                    _1306 = _1296 < capsuleCount;
                }
                else
                {
                    _1306 = false;
                }
                if (_1306)
                {
                    vec3 _1311 = capsuleBodies[_1296].xyz - pass_TEXCOORD0;
                    vec3 _1315 = _1311 - (_676 * clamp(dot(_1311, _676), 0.0, 10000.0));
                    if (dot(_1315, _1315) > (capsuleParts[_1296].z * capsuleParts[_1296].z))
                    {
                        _1294 = _1293;
                        int _1297 = _1296 + 1;
                        _1293 = _1294;
                        _1296 = _1297;
                        continue;
                    }
                    int _1325 = int(capsuleParts[_1296].x);
                    int _1328 = int(capsuleParts[_1296].y);
                    float _1330;
                    _1330 = _1293;
                    float _1331;
                    int _1333 = _1325;
                    for (;;)
                    {
                        bool _1342;
                        if (_1333 < (_1325 + _1328))
                        {
                            _1342 = _1333 < 96;
                        }
                        else
                        {
                            _1342 = false;
                        }
                        if (_1342)
                        {
                            float _1407;
                            do
                            {
                                vec3 _1350 = capsuleFrom[_1333].xyz - pass_TEXCOORD0;
                                vec3 _1354 = capsuleTo[_1333].xyz - capsuleFrom[_1333].xyz;
                                float _1356 = max(dot(_1354, _1354), 9.9999999392252902907785028219223e-09);
                                float _1357 = dot(_676, _1354);
                                float _1359 = dot(_1354, _1350);
                                float _1361 = _1356 - (_1357 * _1357);
                                vec3 _1366 = _1350 + (_1354 * clamp((-_1359) / _1356, 0.0, 1.0));
                                if (dot(_1366, _1366) < ((2.25 * capsuleFrom[_1333].w) * capsuleFrom[_1333].w))
                                {
                                    _1407 = 1.0;
                                    break;
                                }
                                float _1382;
                                if (_1361 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1382 = clamp(((dot(_676, _1350) * _1356) - (_1357 * _1359)) / _1361, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1382 = 0.0;
                                }
                                vec3 _1388 = _1350 + (_1354 * clamp(((_1357 * _1382) - _1359) / _1356, 0.0, 1.0));
                                float _1390 = clamp(dot(_676, _1388), 0.0, 10000.0);
                                float _1391 = max(_1390, capsuleFrom[_1333].w);
                                float _1395 = length(_1388 - (_676 * _1390)) / _1391;
                                float _1396 = capsuleFrom[_1333].w / _1391;
                                _1407 = 1.0 - clamp((min(_1395 + _1396, _1291) - max(_1395 - _1396, -_1291)) / (2.0 * _1291), 0.0, 1.0);
                                break;
                            } while(false);
                            _1331 = _1330 * _1407;
                            _1330 = _1331;
                            _1333++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1294 = _1330;
                    int _1297 = _1296 + 1;
                    _1293 = _1294;
                    _1296 = _1297;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1409 = _1247 * _1293;
        }
        else
        {
            _1409 = _1247;
        }
        float _1410 = dot(_572, _676);
        vec3 _1413 = normalize(_676 + _634);
        vec3 _1414 = cross(_572, _1413);
        float _1416 = clamp(dot(_676, _1413), 0.0, 1.0);
        float _1419 = clamp(dot(_572, _1413), 0.0, 1.0) * _678;
        float _1423 = _678 / (dot(_1414, _1414) + (_1419 * _1419));
        float _1486;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1486 = 1.0;
                break;
            }
            vec2 _1463 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1465 = abs(_1463 - vec2(0.5));
            _1486 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1463, 0.0).x, clamp((0.5 - max(_1465.x, _1465.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1490 = _1000 + ((((sunColor * clamp(_1410, 0.0, 1.0)) * (_663 + (_671 * min((_1423 * _1423) / (max(_1416 * _1416, 0.100000001490116119384765625) * ((_678 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _663) * (surfaceGlow.w * clamp(-_1410, 0.0, 1.0)))) * (_1409 * _1486));
    }
    else
    {
        _1490 = _1000;
    }
    vec3 _1492;
    _1492 = _1490;
    vec3 _1493;
    int _1495 = 0;
    for (;;)
    {
        bool _1505;
        if (_1495 < 32)
        {
            _1505 = _1495 < lightCount;
        }
        else
        {
            _1505 = false;
        }
        if (_1505)
        {
            vec3 _1510 = lightPlace[_1495].xyz - pass_TEXCOORD0;
            float _1511 = dot(_1510, _1510);
            float _1514 = lightPlace[_1495].w * lightPlace[_1495].w;
            if (_1511 < _1514)
            {
                int _1526 = int(lightColor[_1495].w) & 3;
                vec3 _1539;
                if (_1526 >= 2)
                {
                    _1539 = _1510 + (lightSide[_1495].xyz * clamp((-dot(_1510, lightSide[_1495].xyz)) / max(dot(lightSide[_1495].xyz, lightSide[_1495].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1539 = _1510;
                }
                float _1540 = dot(_1539, _1539);
                vec3 _1543 = _1539 * inversesqrt(max(_1540, 9.9999999747524270787835121154785e-07));
                float _1544 = _1511 / _1514;
                float _1547 = clamp(1.0 - (_1544 * _1544), 0.0, 1.0);
                float _1553 = (_1547 * _1547) / max(_1540, max(lightAim[_1495].w * lightAim[_1495].w, 0.00999999977648258209228515625));
                float _1577;
                if (_1526 == 1)
                {
                    float _1565 = clamp((dot(-_1543, lightAim[_1495].xyz) - lightSide[_1495].x) * lightSide[_1495].y, 0.0, 1.0);
                    _1577 = _1553 * (_1565 * _1565);
                }
                else
                {
                    float _1576;
                    if (_1526 == 2)
                    {
                        _1576 = _1553 * clamp(-dot(_1543, lightAim[_1495].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1576 = _1553;
                    }
                    _1577 = _1576;
                }
                bvec3 _1586 = bvec3((int(lightColor[_1495].w) & 64) != 0);
                vec3 _1591 = normalize(_1543 + _634);
                vec3 _1592 = cross(_572, _1591);
                float _1594 = clamp(dot(_1543, _1591), 0.0, 1.0);
                float _1597 = clamp(dot(_572, _1591), 0.0, 1.0) * _678;
                float _1601 = _678 / (dot(_1592, _1592) + (_1597 * _1597));
                vec3 _1613 = (min(lightColor[_1495].xyz * _1577, vec3(1000.0)) * clamp(dot(_572, _1543), 0.0, 1.0)) * (vec3(_1586.x ? vec3(0.0).x : _663.x, _1586.y ? vec3(0.0).y : _663.y, _1586.z ? vec3(0.0).z : _663.z) + (_671 * min((_1601 * _1601) / (max(_1594 * _1594, 0.100000001490116119384765625) * ((_678 * 4.0) + 2.0)), 64.0)));
                bool _1619;
                if (lightColor[_1495].w >= 128.0)
                {
                    _1619 = any(greaterThan(_1613, vec3(0.0)));
                }
                else
                {
                    _1619 = false;
                }
                vec3 _1748;
                if (_1619)
                {
                    float _1623 = max(length(_1510), 0.001000000047497451305389404296875);
                    vec3 _1625 = _1510 / vec3(_1623);
                    float _1630 = max(max(lightAim[_1495].w, 0.0199999995529651641845703125) / _1623, 0.00200000009499490261077880859375);
                    float _1632;
                    _1632 = 1.0;
                    float _1633;
                    int _1635 = 0;
                    for (;;)
                    {
                        bool _1645;
                        if (_1635 < 16)
                        {
                            _1645 = _1635 < capsuleCount;
                        }
                        else
                        {
                            _1645 = false;
                        }
                        if (_1645)
                        {
                            vec3 _1650 = capsuleBodies[_1635].xyz - pass_TEXCOORD0;
                            vec3 _1654 = _1650 - (_1625 * clamp(dot(_1650, _1625), 0.0, _1623));
                            if (dot(_1654, _1654) > (capsuleParts[_1635].z * capsuleParts[_1635].z))
                            {
                                _1633 = _1632;
                                int _1636 = _1635 + 1;
                                _1632 = _1633;
                                _1635 = _1636;
                                continue;
                            }
                            int _1664 = int(capsuleParts[_1635].x);
                            int _1667 = int(capsuleParts[_1635].y);
                            float _1669;
                            _1669 = _1632;
                            float _1670;
                            int _1672 = _1664;
                            for (;;)
                            {
                                bool _1681;
                                if (_1672 < (_1664 + _1667))
                                {
                                    _1681 = _1672 < 96;
                                }
                                else
                                {
                                    _1681 = false;
                                }
                                if (_1681)
                                {
                                    float _1746;
                                    do
                                    {
                                        vec3 _1689 = capsuleFrom[_1672].xyz - pass_TEXCOORD0;
                                        vec3 _1693 = capsuleTo[_1672].xyz - capsuleFrom[_1672].xyz;
                                        float _1695 = max(dot(_1693, _1693), 9.9999999392252902907785028219223e-09);
                                        float _1696 = dot(_1625, _1693);
                                        float _1698 = dot(_1693, _1689);
                                        float _1700 = _1695 - (_1696 * _1696);
                                        vec3 _1705 = _1689 + (_1693 * clamp((-_1698) / _1695, 0.0, 1.0));
                                        if (dot(_1705, _1705) < ((2.25 * capsuleFrom[_1672].w) * capsuleFrom[_1672].w))
                                        {
                                            _1746 = 1.0;
                                            break;
                                        }
                                        float _1721;
                                        if (_1700 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1721 = clamp(((dot(_1625, _1689) * _1695) - (_1696 * _1698)) / _1700, 0.0, _1623);
                                        }
                                        else
                                        {
                                            _1721 = 0.0;
                                        }
                                        vec3 _1727 = _1689 + (_1693 * clamp(((_1696 * _1721) - _1698) / _1695, 0.0, 1.0));
                                        float _1729 = clamp(dot(_1625, _1727), 0.0, _1623);
                                        float _1730 = max(_1729, capsuleFrom[_1672].w);
                                        float _1734 = length(_1727 - (_1625 * _1729)) / _1730;
                                        float _1735 = capsuleFrom[_1672].w / _1730;
                                        _1746 = 1.0 - clamp((min(_1734 + _1735, _1630) - max(_1734 - _1735, -_1630)) / (2.0 * _1630), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1670 = _1669 * _1746;
                                    _1669 = _1670;
                                    _1672++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1633 = _1669;
                            int _1636 = _1635 + 1;
                            _1632 = _1633;
                            _1635 = _1636;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1748 = _1613 * _1632;
                }
                else
                {
                    _1748 = _1613;
                }
                _1493 = _1492 + _1748;
            }
            else
            {
                _1493 = _1492;
            }
            _1492 = _1493;
            _1495++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1768;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1761 = texture(texture5, pass_TEXCOORD1).xyz;
        _1768 = surfaceGlow.xyz * (_1761 * ((_1761 * ((_1761 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1768 = surfaceGlow.xyz;
    }
    vec3 _1772 = (_1492 + _1768) * exposure;
    vec3 _1845;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1845 = _1772;
            break;
        }
        vec3 _1780 = pass_TEXCOORD0 - viewPos;
        float _1782 = max(length(_1780), 0.001000000047497451305389404296875);
        float _1784 = dot(_1780, sunDirection) / _1782;
        float _1787 = airAhead * airAhead;
        float _1793 = inversesqrt(max((1.0 + _1787) - ((2.0 * airAhead) * _1784), 9.9999997473787516355514526367188e-05));
        float _1822 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1825 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1826 = _1825 - _1822;
        float _1840;
        if (abs(_1826) > 0.001000000047497451305389404296875)
        {
            _1840 = (exp(-_1822) - exp(-_1825)) / _1826;
        }
        else
        {
            _1840 = exp(-_1822);
        }
        _1845 = mix(((airEven * (1.0 + (_1784 * _1784))) + (airForward * ((((1.0 - _1787) * _1793) * _1793) * _1793))) + airAround, _1772, exp((-airHides) * (_1782 * _1840)));
        break;
    } while(false);
    vec3 _1883;
    if (isUnbounded != 0)
    {
        _1883 = _1845;
    }
    else
    {
        vec3 _1882;
        do
        {
            float _1858 = max(_1845.x, max(_1845.y, _1845.z));
            if (_1858 < 0.7599999904632568359375)
            {
                _1882 = _1845;
                break;
            }
            float _1864 = 1.0 - (0.0576000027358531951904296875 / (_1858 + (-0.519999980926513671875)));
            _1882 = mix(mix(vec3(_1864), (_1845 * _1864) / vec3(_1858), vec3(1.0 / ((0.1500000059604644775390625 * (_1858 - _1864)) + 1.0))), mix(_1845, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1845, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1845)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1883 = _1882;
    }
    bool _1888;
    vec3 _1906;
    do
    {
        _1888 = mistAhead.w <= 0.0;
        if (_1888)
        {
            _1906 = viewPos;
            break;
        }
        vec3 _1893 = pass_TEXCOORD0 - mistEye;
        _1906 = mistEye + (_1893 * min(1.0 / max(dot(_1893, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1978;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1978 = _1883;
            break;
        }
        vec3 _1914 = pass_TEXCOORD0 - _1906;
        float _1919 = sqrt(dot(_1914, _1914) * dot(sunDirection.xz, sunDirection.xz));
        float _1928;
        if (_1919 > 9.9999997473787516355514526367188e-05)
        {
            _1928 = clamp(dot(_1914.xz, sunDirection.xz) / _1919, 0.0, 1.0);
        }
        else
        {
            _1928 = 0.0;
        }
        float _1955 = max((_1906.y - fogFloor) * fogThinning, -4.0);
        float _1958 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1959 = _1958 - _1955;
        float _1973;
        if (abs(_1959) > 0.001000000047497451305389404296875)
        {
            _1973 = (exp(-_1955) - exp(-_1958)) / _1959;
        }
        else
        {
            _1973 = exp(-_1955);
        }
        _1978 = mix(mix(fogColor, fogSunColor, vec3(_1928)) + (fogGlow * pow(clamp(dot(normalize(_1914), sunDirection), 0.0, 1.0), 12.0)), _1883, vec3(exp(((-fogThickness) * length(_1914)) * _1973)));
        break;
    } while(false);
    vec3 _2112;
    do
    {
        if (_1888)
        {
            _2112 = _1978;
            break;
        }
        vec3 _1985 = pass_TEXCOORD0 - mistEye;
        float _1989 = dot(_1985, mistAhead.xyz);
        vec2 _2003 = vec2(0.5) + ((vec2(dot(_1985, mistAcross.xyz), dot(_1985, mistUpward.xyz)) * 0.5) / vec2(max(_1989, 9.9999997473787516355514526367188e-05)));
        float _2011 = sqrt(clamp(_1989 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2014 = floor(_2011 + (-0.5));
        float _2015 = (_2011 - 1.0) - _2014;
        float _2016 = _2014 - 1.0;
        vec4 _2041;
        do
        {
            if (_2016 < 0.0)
            {
                _2041 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2031 = mistTile.xy * 0.5;
            _2041 = textureLod(mistMap, (vec2(_2016 - mistTile.z * trunc(_2016 / mistTile.z), floor(_2016 / mistTile.z)) + clamp(_2003, _2031, vec2(1.0) - _2031)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2042 = 0.5 - _2015;
        float _2048 = min(_2014 + 1.0, mistUpward.w - 1.0);
        vec4 _2073;
        do
        {
            if (_2048 < 0.0)
            {
                _2073 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2063 = mistTile.xy * 0.5;
            _2073 = textureLod(mistMap, (vec2(_2048 - mistTile.z * trunc(_2048 / mistTile.z), floor(_2048 / mistTile.z)) + clamp(_2003, _2063, vec2(1.0) - _2063)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2074 = 0.5 + _2015;
        vec4 _2102;
        do
        {
            if (_2014 < 0.0)
            {
                _2102 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2092 = mistTile.xy * 0.5;
            _2102 = textureLod(mistMap, (vec2(_2014 - mistTile.z * trunc(_2014 / mistTile.z), floor(_2014 / mistTile.z)) + clamp(_2003, _2092, vec2(1.0) - _2092)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2107 = ((_2041 * ((0.5 * _2042) * _2042)) + (_2102 * (0.75 - (_2015 * _2015)))) + (_2073 * ((0.5 * _2074) * _2074));
        _2112 = (_1978 * _2107.w) + _2107.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2112, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
