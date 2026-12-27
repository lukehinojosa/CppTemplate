// Made from lit_plain_rooms_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 41fd785d0749c0d1
vec3 _225;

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
uniform sampler2D reflectionMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2D texture5;

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _244 = normalize(pass_TEXCOORD3);
    vec3 _245 = dFdx(pass_TEXCOORD0);
    vec3 _246 = dFdy(pass_TEXCOORD0);
    vec2 _250 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _252 = _245.xz * paintLook.x;
    vec2 _254 = _246.xz * paintLook.x;
    float _255 = _244.x;
    float _257 = _244.z;
    bool _259 = abs(_255) > abs(_257);
    vec2 _265;
    if (_259)
    {
        _265 = pass_TEXCOORD0.zy;
    }
    else
    {
        _265 = pass_TEXCOORD0.xy;
    }
    vec2 _266 = _265 * paintLook.x;
    vec2 _272;
    if (_259)
    {
        _272 = _245.zy;
    }
    else
    {
        _272 = _245.xy;
    }
    vec2 _273 = _272 * paintLook.x;
    vec2 _279;
    if (_259)
    {
        _279 = _246.zy;
    }
    else
    {
        _279 = _246.xy;
    }
    vec2 _280 = _279 * paintLook.x;
    float _281 = _244.y;
    float _282 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _281);
    float _283 = 1.0 - _282;
    float _284 = _250.x;
    float _286 = _250.y;
    vec2 _293 = vec2((_284 * 0.800000011920928955078125) - (_286 * 0.60000002384185791015625), (_284 * 0.60000002384185791015625) + (_286 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _294 = _252.x;
    float _296 = _252.y;
    vec2 _303 = vec2((_294 * 0.800000011920928955078125) - (_296 * 0.60000002384185791015625), (_294 * 0.60000002384185791015625) + (_296 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _304 = _254.x;
    float _306 = _254.y;
    vec2 _313 = vec2((_304 * 0.800000011920928955078125) - (_306 * 0.60000002384185791015625), (_304 * 0.60000002384185791015625) + (_306 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _235[5];
    _235[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _235[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _235[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _235[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _235[0] = clamp((((1.0 - _235[1]) - _235[2]) - _235[3]) - _235[4], 0.0, 1.0);
    float _341;
    _341 = 0.0;
    vec4 _236[5];
    vec3 _237[5];
    float _342;
    for (int _344 = 0; _344 < 5; _341 = _342, _344++)
    {
        _236[_344] = vec4(0.0);
        _237[_344] = vec3(0.0);
        if (_235[_344] > 0.0040000001899898052215576171875)
        {
            vec4 _395;
            if (_283 < 1.0)
            {
                vec4 _394;
                do
                {
                    if (_344 == 0)
                    {
                        _394 = textureGrad(texture0, _250, _252, _254);
                        break;
                    }
                    if (_344 == 1)
                    {
                        _394 = textureGrad(texture1, _250, _252, _254);
                        break;
                    }
                    if (_344 == 2)
                    {
                        _394 = textureGrad(texture2, _250, _252, _254);
                        break;
                    }
                    if (_344 == 3)
                    {
                        _394 = textureGrad(texture3, _250, _252, _254);
                        break;
                    }
                    _394 = textureGrad(texture4, _250, _252, _254);
                    break;
                } while(false);
                _395 = _394;
            }
            else
            {
                _395 = vec4(0.0);
            }
            vec4 _435;
            if (_283 > 0.0)
            {
                vec4 _434;
                do
                {
                    if (_344 == 0)
                    {
                        _434 = textureGrad(texture0, _266, _273, _280);
                        break;
                    }
                    if (_344 == 1)
                    {
                        _434 = textureGrad(texture1, _266, _273, _280);
                        break;
                    }
                    if (_344 == 2)
                    {
                        _434 = textureGrad(texture2, _266, _273, _280);
                        break;
                    }
                    if (_344 == 3)
                    {
                        _434 = textureGrad(texture3, _266, _273, _280);
                        break;
                    }
                    _434 = textureGrad(texture4, _266, _273, _280);
                    break;
                } while(false);
                _435 = _434;
            }
            else
            {
                _435 = vec4(0.0);
            }
            _236[_344] = mix(_395, _435, vec4(_283));
            vec4 _472;
            do
            {
                if (_344 == 0)
                {
                    _472 = textureGrad(texture0, _293, _303, _313);
                    break;
                }
                if (_344 == 1)
                {
                    _472 = textureGrad(texture1, _293, _303, _313);
                    break;
                }
                if (_344 == 2)
                {
                    _472 = textureGrad(texture2, _293, _303, _313);
                    break;
                }
                if (_344 == 3)
                {
                    _472 = textureGrad(texture3, _293, _303, _313);
                    break;
                }
                _472 = textureGrad(texture4, _293, _303, _313);
                break;
            } while(false);
            _236[_344].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _472.z));
            vec2 _483 = ((_395.xy * 2.0) - vec2(1.0)) * (_282 * 2.0);
            vec2 _488 = ((_435.xy * 2.0) - vec2(1.0)) * (_283 * 2.0);
            vec3 _501;
            if (_259)
            {
                _501 = vec3(0.0, _488.yx);
            }
            else
            {
                _501 = vec3(_488, 0.0);
            }
            _237[_344] = vec3(_483.x, 0.0, _483.y) + _501;
            _342 = max(_341, _236[_344].w + (_235[_344] * 1.60000002384185791015625));
        }
        else
        {
            _342 = _341;
        }
    }
    vec2 _510;
    vec3 _513;
    vec3 _515;
    float _517;
    _510 = vec2(0.0);
    _513 = vec3(0.0);
    _515 = vec3(0.0);
    _517 = 0.0;
    vec2 _511;
    vec3 _514;
    vec3 _516;
    float _518;
    for (int _519 = 0; _519 < 5; _510 = _511, _513 = _514, _515 = _516, _517 = _518, _519++)
    {
        float _538;
        if (_235[_519] > 0.0040000001899898052215576171875)
        {
            _538 = max(((_236[_519].w + (_235[_519] * 1.60000002384185791015625)) - _341) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _538 = 0.0;
        }
        _514 = _513 + (paintLayers[_519].xyz * ((_236[_519].z * 2.0) * _538));
        _516 = _515 + (_237[_519] * _538);
        _511 = _510 + (vec2(paintLayers[_519].w, _236[_519].w) * _538);
        _518 = _517 + _538;
    }
    float _556 = max(_517, 9.9999997473787516355514526367188e-05);
    float _559 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _560 = vec3(_556);
    float _562 = 1.0 - _559;
    vec3 _565 = normalize(_244 - ((_515 / _560) * _562));
    float _574 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _510.y / _556)), 1.0, _559);
    float _583;
    if (_235[0] > 0.0040000001899898052215576171875)
    {
        _583 = 0.5 + _236[0].z;
    }
    else
    {
        _583 = 1.0;
    }
    vec3 _585;
    _585 = vec3(0.0);
    for (int _588 = 0; _588 < 5; )
    {
        _585 += (max((pow(max(paintLayers[_588].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _235[_588]);
        _588++;
        continue;
    }
    vec3 _613 = clamp((pass_TEXCOORD2.xyz - (_585 * _562)) / vec3(max(_559, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _621 = mix(_513 / _560, (_613 * ((_613 * ((_613 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _583, vec3(_559));
    vec3 _627 = normalize(viewPos - pass_TEXCOORD0);
    float _640;
    if ((surfaceMaps & 1) != 0)
    {
        _640 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _640 = surfaceNumbers.x;
    }
    float _641 = clamp(mix(_510.x / _556, 1.0, _559), 0.07999999821186065673828125, 1.0);
    vec3 _642 = dFdx(_565);
    vec3 _643 = dFdy(_565);
    float _648 = _641 * _641;
    float _654 = sqrt(sqrt(clamp((_648 * _648) + min(0.25 * (dot(_642, _642) + dot(_643, _643)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _656 = _621 * (1.0 - _640);
    vec3 _664 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _621, vec3(_640)) * _562;
    vec3 _669 = normalize(sunDirection);
    float _670 = _654 * _654;
    float _671 = max(_670, 0.02999999932944774627685546875);
    vec3 _672 = _565 * _565;
    float _678 = _672.x;
    float _685 = _672.y;
    float _693 = _672.z;
    vec3 _696 = (((ambientCube[int(_565.x < 0.0)] * _678) + (ambientCube[(_565.y < 0.0) ? 3 : 2] * _685)) + (ambientCube[(_565.z < 0.0) ? 5 : 4] * _693)).xyz;
    float _741;
    vec3 _742;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _705 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _710 = _244 * _244;
        vec3 _735 = ((_705 * _705) * bakedRange) * clamp(_696 / max((((ambientCube[int(_255 < 0.0)] * _710.x) + (ambientCube[(_281 < 0.0) ? 3 : 2] * _710.y)) + (ambientCube[(_257 < 0.0) ? 5 : 4] * _710.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _741 = clamp(dot(_735, vec3(0.333000004291534423828125)) / max(dot(_696, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _742 = _735;
    }
    else
    {
        _741 = 1.0;
        _742 = _696;
    }
    vec3 _751 = -_565;
    vec3 _772 = (((ambientCube[int(_751.x < 0.0)] * _678) + (ambientCube[(_751.y < 0.0) ? 3 : 2] * _685)) + (ambientCube[(_751.z < 0.0) ? 5 : 4] * _693)).xyz;
    vec3 _779 = reflect(-_627, _565);
    vec4 _781 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _654) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _782 = _781.x;
    vec2 _792 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_782 * _782, exp2((-9.27999973297119140625) * max(dot(_565, _627), 0.001000000047497451305389404296875))) * _782) + _781.y)) + _781.zw;
    vec3 _1000;
    do
    {
        vec3 _947;
        bool _948;
        int _806 = 0;
        for (;;)
        {
            bool _817;
            if (_806 < 4)
            {
                _817 = _806 < roomCount;
            }
            else
            {
                _817 = false;
            }
            if (_817)
            {
                bool _833;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_806].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _833 = all(lessThan(pass_TEXCOORD0, roomHigh[_806].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _833 = false;
                }
                if (_833)
                {
                    float _840 = _779.x;
                    float _847;
                    if (_840 < 0.0)
                    {
                        _847 = min(_840, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _847 = max(_840, 9.9999997473787516355514526367188e-06);
                    }
                    float _848 = _779.y;
                    float _855;
                    if (_848 < 0.0)
                    {
                        _855 = min(_848, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _855 = max(_848, 9.9999997473787516355514526367188e-06);
                    }
                    float _856 = _779.z;
                    float _863;
                    if (_856 < 0.0)
                    {
                        _863 = min(_856, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _863 = max(_856, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _864 = vec3(_847, _855, _863);
                    vec3 _872 = max((roomLow[_806].xyz - pass_TEXCOORD0) / _864, (roomHigh[_806].xyz - pass_TEXCOORD0) / _864);
                    vec3 _885 = normalize((pass_TEXCOORD0 + (_864 * max(min(_872.x, min(_872.y, _872.z)), 0.0))) - roomPlace[_806].xyz);
                    float _889 = exp2(-floor((clamp((_654 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _895 = reflectionSize * _889;
                    vec3 _905 = _885 / vec3((abs(_885.x) + abs(_885.y)) + abs(_885.z));
                    vec2 _923;
                    if (_905.y >= 0.0)
                    {
                        _923 = _905.xz;
                    }
                    else
                    {
                        _923 = (vec2(1.0) - abs(_905.zx)) * vec2((_905.x < 0.0) ? (-1.0) : 1.0, (_905.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _947 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _889), float(_806)) + ((((((_923 * 0.5) + vec2(0.5)) * (_895 - 2.0)) + vec2(1.0)) / vec2(_895)) * _889)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _741, clamp(_654 * 2.0, 0.0, 1.0));
                    _948 = true;
                    break;
                }
                _806++;
                continue;
            }
            else
            {
                _947 = _225;
                _948 = false;
                break;
            }
        }
        if (_948)
        {
            _1000 = _947;
            break;
        }
        vec3 _998;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _957 = _779 * _779;
                _998 = (((ambientCube[int(_779.x < 0.0)] * _957.x) + (ambientCube[(_779.y < 0.0) ? 3 : 2] * _957.y)) + (ambientCube[(_779.z < 0.0) ? 5 : 4] * _957.z)).xyz;
                break;
            }
            float _986 = _779.y;
            _998 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_986, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _670, 0.0199999995529651641845703125 + _670, _986)));
            break;
        } while(false);
        _1000 = _998 * _741;
        break;
    } while(false);
    vec3 _1003 = ((((_742 * (1.0 + (surfaceMoreSky + (_559 * paintLook.z)))) + (_772 * (_559 * paintLook.w))) * _656) + (_1000 * ((_664 * _792.x) + vec3(_792.y * clamp(50.0 * _664.y, 0.0, 1.0))))) * _574;
    vec3 _1013;
    if (surfaceGlow.w > 0.0)
    {
        _1013 = _1003 + (((_772 * surfaceGlow.w) * _656) * _574);
    }
    else
    {
        _1013 = _1003;
    }
    vec3 _1341;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1259;
        do
        {
            vec3 _1028 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1029 = dFdx(_1028);
            vec3 _1030 = dFdy(_1028);
            if (shadowsEnabled == 0)
            {
                _1259 = 0.0;
                break;
            }
            float _1036 = dot(_244, _669);
            if (_1036 <= 0.0)
            {
                _1259 = 1.0;
                break;
            }
            float _1040 = _1028.z;
            if (_1040 > 1.0)
            {
                _1259 = 0.0;
                break;
            }
            float _1047 = 1.0 - (32.0 * shadowTexel);
            vec2 _1051 = _1028.xy - vec2(0.5);
            vec2 _1056 = abs((_1051 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1060 = max(_1056.x, _1056.y) * 2.0;
            bool _1067;
            if (_1060 >= _1047)
            {
                _1067 = shadowCount > 1;
            }
            else
            {
                _1067 = false;
            }
            int _1068 = int(_1067);
            bool _1069 = false;
            bool _1070 = true;
            float _1086;
            if (!_1067)
            {
                _1086 = _1060;
            }
            else
            {
                vec2 _1081 = abs((_1051 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1086 = max(_1081.x, _1081.y) * 2.0;
            }
            if (_1086 >= _1047)
            {
                _1259 = 0.0;
                break;
            }
            float _1095 = _1029.x;
            float _1096 = _1030.y;
            float _1098 = _1029.y;
            float _1099 = _1030.x;
            float _1102 = _1029.z;
            float _1104 = _1030.z;
            vec3 _1134 = vec3(_1029.xy * shadowAreas[_1068].x, _1102);
            vec3 _1139 = vec3(_1030.xy * shadowAreas[_1068].x, _1104);
            int _1142 = 0;
            int _1143 = 0;
            float _1149 = shadowTexel * 0.75;
            float _1150 = _1040 - ((shadowTexelDepth / shadowAreas[_1068].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_1036 * _1036, 1.0)) / _1036, ((length(vec2((_1102 * _1096) - (_1098 * _1104), (_1095 * _1104) - (_1102 * _1099))) / max(abs((_1095 * _1096) - (_1098 * _1099)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1156 = abs(_1134.xy) + abs(_1139.xy);
            float _1160 = max(max(_1156.x, _1156.y), 1.0000000116860974230803549289703e-07);
            float _1163 = min(1.0, (10.0 * shadowTexel) / _1160);
            float _1164 = 0.560000002384185791015625 * _1163;
            vec3 _1165 = _1134 * _1164;
            float _1166 = 0.189999997615814208984375 * _1163;
            vec3 _1167 = _1134 * _1166;
            vec3 _1168 = _1139 * _1164;
            vec3 _1169 = _1139 * _1166;
            float _1171 = shadowTexel * (-0.75);
            vec3 _1173 = (_1167 + _1168) + vec3(_1171, _1171, 0.0);
            vec2 _1177 = vec2(float(_1068 - 2 * (_1068 / 2)), 0.0) + vec3(((_1051 * shadowAreas[_1068].x) + vec2(0.5)) + shadowAreas[_1068].yz, _1150).xy;
            vec3 _1190 = (_1165 - _1169) + vec3(_1149, _1171, 0.0);
            vec3 _1204 = (_1169 - _1165) + vec3(_1171, _1149, 0.0);
            vec3 _1218 = (vec3(_1149, _1149, 0.0) - _1167) - _1168;
            float _1231 = 2.5 * shadowTexel;
            float _1242 = clamp(((((((textureLod(shadowMap, vec3((_1177 + _1173.xy) * shadowSpace, _1150 + min(_1173.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1177 + _1190.xy) * shadowSpace, _1150 + min(_1190.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1177 + _1204.xy) * shadowSpace, _1150 + min(_1204.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1177 + _1218.xy) * shadowSpace, _1150 + min(_1218.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1231 / clamp(1.5 * _1160, shadowTexel * 0.3125, _1231), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1243 = 2;
            int _1244 = 1;
            float _1258;
            if ((_1067 ? 2 : 1) < shadowCount)
            {
                _1258 = 1.0 - _1242;
            }
            else
            {
                _1258 = (1.0 - _1242) * clamp((_1047 - _1086) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1259 = _1258;
            break;
        } while(false);
        float _1261 = dot(_565, _669);
        vec3 _1264 = normalize(_669 + _627);
        vec3 _1265 = cross(_565, _1264);
        float _1267 = clamp(dot(_669, _1264), 0.0, 1.0);
        float _1270 = clamp(dot(_565, _1264), 0.0, 1.0) * _671;
        float _1274 = _671 / (dot(_1265, _1265) + (_1270 * _1270));
        float _1337;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1337 = 1.0;
                break;
            }
            vec2 _1314 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1316 = abs(_1314 - vec2(0.5));
            _1337 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1314, 0.0).x, clamp((0.5 - max(_1316.x, _1316.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1341 = _1013 + ((((sunColor * clamp(_1261, 0.0, 1.0)) * (_656 + (_664 * min((_1274 * _1274) / (max(_1267 * _1267, 0.100000001490116119384765625) * ((_671 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _656) * (surfaceGlow.w * clamp(-_1261, 0.0, 1.0)))) * ((1.0 - _1259) * _1337));
    }
    else
    {
        _1341 = _1013;
    }
    vec3 _1343;
    _1343 = _1341;
    vec3 _1344;
    int _1346 = 0;
    for (;;)
    {
        bool _1356;
        if (_1346 < 32)
        {
            _1356 = _1346 < lightCount;
        }
        else
        {
            _1356 = false;
        }
        if (_1356)
        {
            vec3 _1361 = lightPlace[_1346].xyz - pass_TEXCOORD0;
            float _1362 = dot(_1361, _1361);
            float _1365 = lightPlace[_1346].w * lightPlace[_1346].w;
            if (_1362 < _1365)
            {
                int _1377 = int(lightColor[_1346].w) & 3;
                vec3 _1390;
                if (_1377 >= 2)
                {
                    _1390 = _1361 + (lightSide[_1346].xyz * clamp((-dot(_1361, lightSide[_1346].xyz)) / max(dot(lightSide[_1346].xyz, lightSide[_1346].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1390 = _1361;
                }
                float _1391 = dot(_1390, _1390);
                vec3 _1394 = _1390 * inversesqrt(max(_1391, 9.9999999747524270787835121154785e-07));
                float _1395 = _1362 / _1365;
                float _1398 = clamp(1.0 - (_1395 * _1395), 0.0, 1.0);
                float _1404 = (_1398 * _1398) / max(_1391, max(lightAim[_1346].w * lightAim[_1346].w, 0.00999999977648258209228515625));
                float _1428;
                if (_1377 == 1)
                {
                    float _1416 = clamp((dot(-_1394, lightAim[_1346].xyz) - lightSide[_1346].x) * lightSide[_1346].y, 0.0, 1.0);
                    _1428 = _1404 * (_1416 * _1416);
                }
                else
                {
                    float _1427;
                    if (_1377 == 2)
                    {
                        _1427 = _1404 * clamp(-dot(_1394, lightAim[_1346].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1427 = _1404;
                    }
                    _1428 = _1427;
                }
                bvec3 _1437 = bvec3((int(lightColor[_1346].w) & 64) != 0);
                vec3 _1442 = normalize(_1394 + _627);
                vec3 _1443 = cross(_565, _1442);
                float _1445 = clamp(dot(_1394, _1442), 0.0, 1.0);
                float _1448 = clamp(dot(_565, _1442), 0.0, 1.0) * _671;
                float _1452 = _671 / (dot(_1443, _1443) + (_1448 * _1448));
                _1344 = _1343 + ((min(lightColor[_1346].xyz * _1428, vec3(1000.0)) * clamp(dot(_565, _1394), 0.0, 1.0)) * (vec3(_1437.x ? vec3(0.0).x : _656.x, _1437.y ? vec3(0.0).y : _656.y, _1437.z ? vec3(0.0).z : _656.z) + (_664 * min((_1452 * _1452) / (max(_1445 * _1445, 0.100000001490116119384765625) * ((_671 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1344 = _1343;
            }
            _1343 = _1344;
            _1346++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1484;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1477 = texture(texture5, pass_TEXCOORD1).xyz;
        _1484 = surfaceGlow.xyz * (_1477 * ((_1477 * ((_1477 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1484 = surfaceGlow.xyz;
    }
    vec3 _1488 = (_1343 + _1484) * exposure;
    vec3 _1561;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1561 = _1488;
            break;
        }
        vec3 _1496 = pass_TEXCOORD0 - viewPos;
        float _1498 = max(length(_1496), 0.001000000047497451305389404296875);
        float _1500 = dot(_1496, sunDirection) / _1498;
        float _1503 = airAhead * airAhead;
        float _1509 = inversesqrt(max((1.0 + _1503) - ((2.0 * airAhead) * _1500), 9.9999997473787516355514526367188e-05));
        float _1538 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1541 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1542 = _1541 - _1538;
        float _1556;
        if (abs(_1542) > 0.001000000047497451305389404296875)
        {
            _1556 = (exp(-_1538) - exp(-_1541)) / _1542;
        }
        else
        {
            _1556 = exp(-_1538);
        }
        _1561 = mix(((airEven * (1.0 + (_1500 * _1500))) + (airForward * ((((1.0 - _1503) * _1509) * _1509) * _1509))) + airAround, _1488, exp((-airHides) * (_1498 * _1556)));
        break;
    } while(false);
    vec3 _1599;
    if (isUnbounded != 0)
    {
        _1599 = _1561;
    }
    else
    {
        vec3 _1598;
        do
        {
            float _1574 = max(_1561.x, max(_1561.y, _1561.z));
            if (_1574 < 0.7599999904632568359375)
            {
                _1598 = _1561;
                break;
            }
            float _1580 = 1.0 - (0.0576000027358531951904296875 / (_1574 + (-0.519999980926513671875)));
            _1598 = mix(mix(vec3(_1580), (_1561 * _1580) / vec3(_1574), vec3(1.0 / ((0.1500000059604644775390625 * (_1574 - _1580)) + 1.0))), mix(_1561, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1561, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1561)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1599 = _1598;
    }
    vec3 _1671;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1671 = _1599;
            break;
        }
        vec3 _1607 = pass_TEXCOORD0 - viewPos;
        float _1612 = sqrt(dot(_1607, _1607) * dot(sunDirection.xz, sunDirection.xz));
        float _1621;
        if (_1612 > 9.9999997473787516355514526367188e-05)
        {
            _1621 = clamp(dot(_1607.xz, sunDirection.xz) / _1612, 0.0, 1.0);
        }
        else
        {
            _1621 = 0.0;
        }
        float _1648 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1651 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1652 = _1651 - _1648;
        float _1666;
        if (abs(_1652) > 0.001000000047497451305389404296875)
        {
            _1666 = (exp(-_1648) - exp(-_1651)) / _1652;
        }
        else
        {
            _1666 = exp(-_1648);
        }
        _1671 = mix(mix(fogColor, fogSunColor, vec3(_1621)) + (fogGlow * pow(clamp(dot(normalize(_1607), sunDirection), 0.0, 1.0), 12.0)), _1599, vec3(exp(((-fogThickness) * length(_1607)) * _1666)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1671, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
