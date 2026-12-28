// Made from lit_plain_mist_rooms_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. e2b3402e00026cf5
vec3 _234;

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
uniform sampler2D reflectionMap;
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
    vec3 _254 = normalize(pass_TEXCOORD3);
    vec3 _255 = dFdx(pass_TEXCOORD0);
    vec3 _256 = dFdy(pass_TEXCOORD0);
    vec2 _260 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _262 = _255.xz * paintLook.x;
    vec2 _264 = _256.xz * paintLook.x;
    float _265 = _254.x;
    float _267 = _254.z;
    bool _269 = abs(_265) > abs(_267);
    vec2 _275;
    if (_269)
    {
        _275 = pass_TEXCOORD0.zy;
    }
    else
    {
        _275 = pass_TEXCOORD0.xy;
    }
    vec2 _276 = _275 * paintLook.x;
    vec2 _282;
    if (_269)
    {
        _282 = _255.zy;
    }
    else
    {
        _282 = _255.xy;
    }
    vec2 _283 = _282 * paintLook.x;
    vec2 _289;
    if (_269)
    {
        _289 = _256.zy;
    }
    else
    {
        _289 = _256.xy;
    }
    vec2 _290 = _289 * paintLook.x;
    float _291 = _254.y;
    float _292 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _291);
    float _293 = 1.0 - _292;
    float _294 = _260.x;
    float _296 = _260.y;
    vec2 _303 = vec2((_294 * 0.800000011920928955078125) - (_296 * 0.60000002384185791015625), (_294 * 0.60000002384185791015625) + (_296 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _304 = _262.x;
    float _306 = _262.y;
    vec2 _313 = vec2((_304 * 0.800000011920928955078125) - (_306 * 0.60000002384185791015625), (_304 * 0.60000002384185791015625) + (_306 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _314 = _264.x;
    float _316 = _264.y;
    vec2 _323 = vec2((_314 * 0.800000011920928955078125) - (_316 * 0.60000002384185791015625), (_314 * 0.60000002384185791015625) + (_316 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _245[5];
    _245[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _245[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _245[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _245[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _245[0] = clamp((((1.0 - _245[1]) - _245[2]) - _245[3]) - _245[4], 0.0, 1.0);
    float _351;
    _351 = 0.0;
    vec4 _246[5];
    vec3 _247[5];
    float _352;
    for (int _354 = 0; _354 < 5; _351 = _352, _354++)
    {
        _246[_354] = vec4(0.0);
        _247[_354] = vec3(0.0);
        if (_245[_354] > 0.0040000001899898052215576171875)
        {
            vec4 _405;
            if (_293 < 1.0)
            {
                vec4 _404;
                do
                {
                    if (_354 == 0)
                    {
                        _404 = textureGrad(texture0, _260, _262, _264);
                        break;
                    }
                    if (_354 == 1)
                    {
                        _404 = textureGrad(texture1, _260, _262, _264);
                        break;
                    }
                    if (_354 == 2)
                    {
                        _404 = textureGrad(texture2, _260, _262, _264);
                        break;
                    }
                    if (_354 == 3)
                    {
                        _404 = textureGrad(texture3, _260, _262, _264);
                        break;
                    }
                    _404 = textureGrad(texture4, _260, _262, _264);
                    break;
                } while(false);
                _405 = _404;
            }
            else
            {
                _405 = vec4(0.0);
            }
            vec4 _445;
            if (_293 > 0.0)
            {
                vec4 _444;
                do
                {
                    if (_354 == 0)
                    {
                        _444 = textureGrad(texture0, _276, _283, _290);
                        break;
                    }
                    if (_354 == 1)
                    {
                        _444 = textureGrad(texture1, _276, _283, _290);
                        break;
                    }
                    if (_354 == 2)
                    {
                        _444 = textureGrad(texture2, _276, _283, _290);
                        break;
                    }
                    if (_354 == 3)
                    {
                        _444 = textureGrad(texture3, _276, _283, _290);
                        break;
                    }
                    _444 = textureGrad(texture4, _276, _283, _290);
                    break;
                } while(false);
                _445 = _444;
            }
            else
            {
                _445 = vec4(0.0);
            }
            _246[_354] = mix(_405, _445, vec4(_293));
            vec4 _482;
            do
            {
                if (_354 == 0)
                {
                    _482 = textureGrad(texture0, _303, _313, _323);
                    break;
                }
                if (_354 == 1)
                {
                    _482 = textureGrad(texture1, _303, _313, _323);
                    break;
                }
                if (_354 == 2)
                {
                    _482 = textureGrad(texture2, _303, _313, _323);
                    break;
                }
                if (_354 == 3)
                {
                    _482 = textureGrad(texture3, _303, _313, _323);
                    break;
                }
                _482 = textureGrad(texture4, _303, _313, _323);
                break;
            } while(false);
            _246[_354].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _482.z));
            vec2 _493 = ((_405.xy * 2.0) - vec2(1.0)) * (_292 * 2.0);
            vec2 _498 = ((_445.xy * 2.0) - vec2(1.0)) * (_293 * 2.0);
            vec3 _511;
            if (_269)
            {
                _511 = vec3(0.0, _498.yx);
            }
            else
            {
                _511 = vec3(_498, 0.0);
            }
            _247[_354] = vec3(_493.x, 0.0, _493.y) + _511;
            _352 = max(_351, _246[_354].w + (_245[_354] * 1.60000002384185791015625));
        }
        else
        {
            _352 = _351;
        }
    }
    vec2 _520;
    vec3 _523;
    vec3 _525;
    float _527;
    _520 = vec2(0.0);
    _523 = vec3(0.0);
    _525 = vec3(0.0);
    _527 = 0.0;
    vec2 _521;
    vec3 _524;
    vec3 _526;
    float _528;
    for (int _529 = 0; _529 < 5; _520 = _521, _523 = _524, _525 = _526, _527 = _528, _529++)
    {
        float _548;
        if (_245[_529] > 0.0040000001899898052215576171875)
        {
            _548 = max(((_246[_529].w + (_245[_529] * 1.60000002384185791015625)) - _351) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _548 = 0.0;
        }
        _524 = _523 + (paintLayers[_529].xyz * ((_246[_529].z * 2.0) * _548));
        _526 = _525 + (_247[_529] * _548);
        _521 = _520 + (vec2(paintLayers[_529].w, _246[_529].w) * _548);
        _528 = _527 + _548;
    }
    float _566 = max(_527, 9.9999997473787516355514526367188e-05);
    float _569 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _570 = vec3(_566);
    float _572 = 1.0 - _569;
    vec3 _575 = normalize(_254 - ((_525 / _570) * _572));
    float _584 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _520.y / _566)), 1.0, _569);
    float _593;
    if (_245[0] > 0.0040000001899898052215576171875)
    {
        _593 = 0.5 + _246[0].z;
    }
    else
    {
        _593 = 1.0;
    }
    vec3 _595;
    _595 = vec3(0.0);
    for (int _598 = 0; _598 < 5; )
    {
        _595 += (max((pow(max(paintLayers[_598].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _245[_598]);
        _598++;
        continue;
    }
    vec3 _623 = clamp((pass_TEXCOORD2.xyz - (_595 * _572)) / vec3(max(_569, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _631 = mix(_523 / _570, (_623 * ((_623 * ((_623 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _593, vec3(_569));
    vec3 _637 = normalize(viewPos - pass_TEXCOORD0);
    float _650;
    if ((surfaceMaps & 1) != 0)
    {
        _650 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _650 = surfaceNumbers.x;
    }
    float _651 = clamp(mix(_520.x / _566, 1.0, _569), 0.07999999821186065673828125, 1.0);
    vec3 _652 = dFdx(_575);
    vec3 _653 = dFdy(_575);
    float _658 = _651 * _651;
    float _664 = sqrt(sqrt(clamp((_658 * _658) + min(0.25 * (dot(_652, _652) + dot(_653, _653)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _666 = _631 * (1.0 - _650);
    vec3 _674 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _631, vec3(_650)) * _572;
    vec3 _679 = normalize(sunDirection);
    float _680 = _664 * _664;
    float _681 = max(_680, 0.02999999932944774627685546875);
    vec3 _682 = _575 * _575;
    float _688 = _682.x;
    float _695 = _682.y;
    float _703 = _682.z;
    vec3 _706 = (((ambientCube[int(_575.x < 0.0)] * _688) + (ambientCube[(_575.y < 0.0) ? 3 : 2] * _695)) + (ambientCube[(_575.z < 0.0) ? 5 : 4] * _703)).xyz;
    float _751;
    vec3 _752;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _715 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _720 = _254 * _254;
        vec3 _745 = ((_715 * _715) * bakedRange) * clamp(_706 / max((((ambientCube[int(_265 < 0.0)] * _720.x) + (ambientCube[(_291 < 0.0) ? 3 : 2] * _720.y)) + (ambientCube[(_267 < 0.0) ? 5 : 4] * _720.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _751 = clamp(dot(_745, vec3(0.333000004291534423828125)) / max(dot(_706, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _752 = _745;
    }
    else
    {
        _751 = 1.0;
        _752 = _706;
    }
    vec3 _761 = -_575;
    vec3 _782 = (((ambientCube[int(_761.x < 0.0)] * _688) + (ambientCube[(_761.y < 0.0) ? 3 : 2] * _695)) + (ambientCube[(_761.z < 0.0) ? 5 : 4] * _703)).xyz;
    vec3 _789 = reflect(-_637, _575);
    vec4 _791 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _664) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _792 = _791.x;
    vec2 _802 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_792 * _792, exp2((-9.27999973297119140625) * max(dot(_575, _637), 0.001000000047497451305389404296875))) * _792) + _791.y)) + _791.zw;
    vec3 _1010;
    do
    {
        vec3 _957;
        bool _958;
        int _816 = 0;
        for (;;)
        {
            bool _827;
            if (_816 < 4)
            {
                _827 = _816 < roomCount;
            }
            else
            {
                _827 = false;
            }
            if (_827)
            {
                bool _843;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_816].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _843 = all(lessThan(pass_TEXCOORD0, roomHigh[_816].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _843 = false;
                }
                if (_843)
                {
                    float _850 = _789.x;
                    float _857;
                    if (_850 < 0.0)
                    {
                        _857 = min(_850, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _857 = max(_850, 9.9999997473787516355514526367188e-06);
                    }
                    float _858 = _789.y;
                    float _865;
                    if (_858 < 0.0)
                    {
                        _865 = min(_858, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _865 = max(_858, 9.9999997473787516355514526367188e-06);
                    }
                    float _866 = _789.z;
                    float _873;
                    if (_866 < 0.0)
                    {
                        _873 = min(_866, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _873 = max(_866, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _874 = vec3(_857, _865, _873);
                    vec3 _882 = max((roomLow[_816].xyz - pass_TEXCOORD0) / _874, (roomHigh[_816].xyz - pass_TEXCOORD0) / _874);
                    vec3 _895 = normalize((pass_TEXCOORD0 + (_874 * max(min(_882.x, min(_882.y, _882.z)), 0.0))) - roomPlace[_816].xyz);
                    float _899 = exp2(-floor((clamp((_664 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _905 = reflectionSize * _899;
                    vec3 _915 = _895 / vec3((abs(_895.x) + abs(_895.y)) + abs(_895.z));
                    vec2 _933;
                    if (_915.y >= 0.0)
                    {
                        _933 = _915.xz;
                    }
                    else
                    {
                        _933 = (vec2(1.0) - abs(_915.zx)) * vec2((_915.x < 0.0) ? (-1.0) : 1.0, (_915.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _957 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _899), float(_816)) + ((((((_933 * 0.5) + vec2(0.5)) * (_905 - 2.0)) + vec2(1.0)) / vec2(_905)) * _899)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _751, clamp(_664 * 2.0, 0.0, 1.0));
                    _958 = true;
                    break;
                }
                _816++;
                continue;
            }
            else
            {
                _957 = _234;
                _958 = false;
                break;
            }
        }
        if (_958)
        {
            _1010 = _957;
            break;
        }
        vec3 _1008;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _967 = _789 * _789;
                _1008 = (((ambientCube[int(_789.x < 0.0)] * _967.x) + (ambientCube[(_789.y < 0.0) ? 3 : 2] * _967.y)) + (ambientCube[(_789.z < 0.0) ? 5 : 4] * _967.z)).xyz;
                break;
            }
            float _996 = _789.y;
            _1008 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_996, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _680, 0.0199999995529651641845703125 + _680, _996)));
            break;
        } while(false);
        _1010 = _1008 * _751;
        break;
    } while(false);
    vec3 _1013 = ((((_752 * (1.0 + (surfaceMoreSky + (_569 * paintLook.z)))) + (_782 * (_569 * paintLook.w))) * _666) + (_1010 * ((_674 * _802.x) + vec3(_802.y * clamp(50.0 * _674.y, 0.0, 1.0))))) * _584;
    vec3 _1023;
    if (surfaceGlow.w > 0.0)
    {
        _1023 = _1013 + (((_782 * surfaceGlow.w) * _666) * _584);
    }
    else
    {
        _1023 = _1013;
    }
    vec3 _1351;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1269;
        do
        {
            vec3 _1038 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1039 = dFdx(_1038);
            vec3 _1040 = dFdy(_1038);
            if (shadowsEnabled == 0)
            {
                _1269 = 0.0;
                break;
            }
            float _1046 = dot(_254, _679);
            if (_1046 <= 0.0)
            {
                _1269 = 1.0;
                break;
            }
            float _1050 = _1038.z;
            if (_1050 > 1.0)
            {
                _1269 = 0.0;
                break;
            }
            float _1057 = 1.0 - (32.0 * shadowTexel);
            vec2 _1061 = _1038.xy - vec2(0.5);
            vec2 _1066 = abs((_1061 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1070 = max(_1066.x, _1066.y) * 2.0;
            bool _1077;
            if (_1070 >= _1057)
            {
                _1077 = shadowCount > 1;
            }
            else
            {
                _1077 = false;
            }
            int _1078 = int(_1077);
            bool _1079 = false;
            bool _1080 = true;
            float _1096;
            if (!_1077)
            {
                _1096 = _1070;
            }
            else
            {
                vec2 _1091 = abs((_1061 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1096 = max(_1091.x, _1091.y) * 2.0;
            }
            if (_1096 >= _1057)
            {
                _1269 = 0.0;
                break;
            }
            float _1105 = _1039.x;
            float _1106 = _1040.y;
            float _1108 = _1039.y;
            float _1109 = _1040.x;
            float _1112 = _1039.z;
            float _1114 = _1040.z;
            vec3 _1144 = vec3(_1039.xy * shadowAreas[_1078].x, _1112);
            vec3 _1149 = vec3(_1040.xy * shadowAreas[_1078].x, _1114);
            int _1152 = 0;
            int _1153 = 0;
            float _1159 = shadowTexel * 0.75;
            float _1160 = _1050 - ((shadowTexelDepth / shadowAreas[_1078].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_1046 * _1046, 1.0)) / _1046, ((length(vec2((_1112 * _1106) - (_1108 * _1114), (_1105 * _1114) - (_1112 * _1109))) / max(abs((_1105 * _1106) - (_1108 * _1109)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1166 = abs(_1144.xy) + abs(_1149.xy);
            float _1170 = max(max(_1166.x, _1166.y), 1.0000000116860974230803549289703e-07);
            float _1173 = min(1.0, (10.0 * shadowTexel) / _1170);
            float _1174 = 0.560000002384185791015625 * _1173;
            vec3 _1175 = _1144 * _1174;
            float _1176 = 0.189999997615814208984375 * _1173;
            vec3 _1177 = _1144 * _1176;
            vec3 _1178 = _1149 * _1174;
            vec3 _1179 = _1149 * _1176;
            float _1181 = shadowTexel * (-0.75);
            vec3 _1183 = (_1177 + _1178) + vec3(_1181, _1181, 0.0);
            vec2 _1187 = vec2(float(_1078 - 2 * (_1078 / 2)), 0.0) + vec3(((_1061 * shadowAreas[_1078].x) + vec2(0.5)) + shadowAreas[_1078].yz, _1160).xy;
            vec3 _1200 = (_1175 - _1179) + vec3(_1159, _1181, 0.0);
            vec3 _1214 = (_1179 - _1175) + vec3(_1181, _1159, 0.0);
            vec3 _1228 = (vec3(_1159, _1159, 0.0) - _1177) - _1178;
            float _1241 = 2.5 * shadowTexel;
            float _1252 = clamp(((((((textureLod(shadowMap, vec3((_1187 + _1183.xy) * shadowSpace, _1160 + min(_1183.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1187 + _1200.xy) * shadowSpace, _1160 + min(_1200.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1187 + _1214.xy) * shadowSpace, _1160 + min(_1214.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1187 + _1228.xy) * shadowSpace, _1160 + min(_1228.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1241 / clamp(1.5 * _1170, shadowTexel * 0.3125, _1241), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1253 = 2;
            int _1254 = 1;
            float _1268;
            if ((_1077 ? 2 : 1) < shadowCount)
            {
                _1268 = 1.0 - _1252;
            }
            else
            {
                _1268 = (1.0 - _1252) * clamp((_1057 - _1096) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1269 = _1268;
            break;
        } while(false);
        float _1271 = dot(_575, _679);
        vec3 _1274 = normalize(_679 + _637);
        vec3 _1275 = cross(_575, _1274);
        float _1277 = clamp(dot(_679, _1274), 0.0, 1.0);
        float _1280 = clamp(dot(_575, _1274), 0.0, 1.0) * _681;
        float _1284 = _681 / (dot(_1275, _1275) + (_1280 * _1280));
        float _1347;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1347 = 1.0;
                break;
            }
            vec2 _1324 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1326 = abs(_1324 - vec2(0.5));
            _1347 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1324, 0.0).x, clamp((0.5 - max(_1326.x, _1326.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1351 = _1023 + ((((sunColor * clamp(_1271, 0.0, 1.0)) * (_666 + (_674 * min((_1284 * _1284) / (max(_1277 * _1277, 0.100000001490116119384765625) * ((_681 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _666) * (surfaceGlow.w * clamp(-_1271, 0.0, 1.0)))) * ((1.0 - _1269) * _1347));
    }
    else
    {
        _1351 = _1023;
    }
    vec3 _1353;
    _1353 = _1351;
    vec3 _1354;
    int _1356 = 0;
    for (;;)
    {
        bool _1366;
        if (_1356 < 32)
        {
            _1366 = _1356 < lightCount;
        }
        else
        {
            _1366 = false;
        }
        if (_1366)
        {
            vec3 _1371 = lightPlace[_1356].xyz - pass_TEXCOORD0;
            float _1372 = dot(_1371, _1371);
            float _1375 = lightPlace[_1356].w * lightPlace[_1356].w;
            if (_1372 < _1375)
            {
                int _1387 = int(lightColor[_1356].w) & 3;
                vec3 _1400;
                if (_1387 >= 2)
                {
                    _1400 = _1371 + (lightSide[_1356].xyz * clamp((-dot(_1371, lightSide[_1356].xyz)) / max(dot(lightSide[_1356].xyz, lightSide[_1356].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1400 = _1371;
                }
                float _1401 = dot(_1400, _1400);
                vec3 _1404 = _1400 * inversesqrt(max(_1401, 9.9999999747524270787835121154785e-07));
                float _1405 = _1372 / _1375;
                float _1408 = clamp(1.0 - (_1405 * _1405), 0.0, 1.0);
                float _1414 = (_1408 * _1408) / max(_1401, max(lightAim[_1356].w * lightAim[_1356].w, 0.00999999977648258209228515625));
                float _1438;
                if (_1387 == 1)
                {
                    float _1426 = clamp((dot(-_1404, lightAim[_1356].xyz) - lightSide[_1356].x) * lightSide[_1356].y, 0.0, 1.0);
                    _1438 = _1414 * (_1426 * _1426);
                }
                else
                {
                    float _1437;
                    if (_1387 == 2)
                    {
                        _1437 = _1414 * clamp(-dot(_1404, lightAim[_1356].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1437 = _1414;
                    }
                    _1438 = _1437;
                }
                bvec3 _1447 = bvec3((int(lightColor[_1356].w) & 64) != 0);
                vec3 _1452 = normalize(_1404 + _637);
                vec3 _1453 = cross(_575, _1452);
                float _1455 = clamp(dot(_1404, _1452), 0.0, 1.0);
                float _1458 = clamp(dot(_575, _1452), 0.0, 1.0) * _681;
                float _1462 = _681 / (dot(_1453, _1453) + (_1458 * _1458));
                _1354 = _1353 + ((min(lightColor[_1356].xyz * _1438, vec3(1000.0)) * clamp(dot(_575, _1404), 0.0, 1.0)) * (vec3(_1447.x ? vec3(0.0).x : _666.x, _1447.y ? vec3(0.0).y : _666.y, _1447.z ? vec3(0.0).z : _666.z) + (_674 * min((_1462 * _1462) / (max(_1455 * _1455, 0.100000001490116119384765625) * ((_681 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1354 = _1353;
            }
            _1353 = _1354;
            _1356++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1494;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1487 = texture(texture5, pass_TEXCOORD1).xyz;
        _1494 = surfaceGlow.xyz * (_1487 * ((_1487 * ((_1487 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1494 = surfaceGlow.xyz;
    }
    vec3 _1498 = (_1353 + _1494) * exposure;
    vec3 _1571;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1571 = _1498;
            break;
        }
        vec3 _1506 = pass_TEXCOORD0 - viewPos;
        float _1508 = max(length(_1506), 0.001000000047497451305389404296875);
        float _1510 = dot(_1506, sunDirection) / _1508;
        float _1513 = airAhead * airAhead;
        float _1519 = inversesqrt(max((1.0 + _1513) - ((2.0 * airAhead) * _1510), 9.9999997473787516355514526367188e-05));
        float _1548 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1551 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1552 = _1551 - _1548;
        float _1566;
        if (abs(_1552) > 0.001000000047497451305389404296875)
        {
            _1566 = (exp(-_1548) - exp(-_1551)) / _1552;
        }
        else
        {
            _1566 = exp(-_1548);
        }
        _1571 = mix(((airEven * (1.0 + (_1510 * _1510))) + (airForward * ((((1.0 - _1513) * _1519) * _1519) * _1519))) + airAround, _1498, exp((-airHides) * (_1508 * _1566)));
        break;
    } while(false);
    vec3 _1609;
    if (isUnbounded != 0)
    {
        _1609 = _1571;
    }
    else
    {
        vec3 _1608;
        do
        {
            float _1584 = max(_1571.x, max(_1571.y, _1571.z));
            if (_1584 < 0.7599999904632568359375)
            {
                _1608 = _1571;
                break;
            }
            float _1590 = 1.0 - (0.0576000027358531951904296875 / (_1584 + (-0.519999980926513671875)));
            _1608 = mix(mix(vec3(_1590), (_1571 * _1590) / vec3(_1584), vec3(1.0 / ((0.1500000059604644775390625 * (_1584 - _1590)) + 1.0))), mix(_1571, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1571, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1571)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1609 = _1608;
    }
    bool _1614;
    vec3 _1632;
    do
    {
        _1614 = mistAhead.w <= 0.0;
        if (_1614)
        {
            _1632 = viewPos;
            break;
        }
        vec3 _1619 = pass_TEXCOORD0 - mistEye;
        _1632 = mistEye + (_1619 * min(1.0 / max(dot(_1619, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1704;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1704 = _1609;
            break;
        }
        vec3 _1640 = pass_TEXCOORD0 - _1632;
        float _1645 = sqrt(dot(_1640, _1640) * dot(sunDirection.xz, sunDirection.xz));
        float _1654;
        if (_1645 > 9.9999997473787516355514526367188e-05)
        {
            _1654 = clamp(dot(_1640.xz, sunDirection.xz) / _1645, 0.0, 1.0);
        }
        else
        {
            _1654 = 0.0;
        }
        float _1681 = max((_1632.y - fogFloor) * fogThinning, -4.0);
        float _1684 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1685 = _1684 - _1681;
        float _1699;
        if (abs(_1685) > 0.001000000047497451305389404296875)
        {
            _1699 = (exp(-_1681) - exp(-_1684)) / _1685;
        }
        else
        {
            _1699 = exp(-_1681);
        }
        _1704 = mix(mix(fogColor, fogSunColor, vec3(_1654)) + (fogGlow * pow(clamp(dot(normalize(_1640), sunDirection), 0.0, 1.0), 12.0)), _1609, vec3(exp(((-fogThickness) * length(_1640)) * _1699)));
        break;
    } while(false);
    vec3 _1838;
    do
    {
        if (_1614)
        {
            _1838 = _1704;
            break;
        }
        vec3 _1711 = pass_TEXCOORD0 - mistEye;
        float _1715 = dot(_1711, mistAhead.xyz);
        vec2 _1729 = vec2(0.5) + ((vec2(dot(_1711, mistAcross.xyz), dot(_1711, mistUpward.xyz)) * 0.5) / vec2(max(_1715, 9.9999997473787516355514526367188e-05)));
        float _1737 = sqrt(clamp(_1715 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1740 = floor(_1737 + (-0.5));
        float _1741 = (_1737 - 1.0) - _1740;
        float _1742 = _1740 - 1.0;
        vec4 _1767;
        do
        {
            if (_1742 < 0.0)
            {
                _1767 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1757 = mistTile.xy * 0.5;
            _1767 = textureLod(mistMap, (vec2(_1742 - mistTile.z * trunc(_1742 / mistTile.z), floor(_1742 / mistTile.z)) + clamp(_1729, _1757, vec2(1.0) - _1757)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1768 = 0.5 - _1741;
        float _1774 = min(_1740 + 1.0, mistUpward.w - 1.0);
        vec4 _1799;
        do
        {
            if (_1774 < 0.0)
            {
                _1799 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1789 = mistTile.xy * 0.5;
            _1799 = textureLod(mistMap, (vec2(_1774 - mistTile.z * trunc(_1774 / mistTile.z), floor(_1774 / mistTile.z)) + clamp(_1729, _1789, vec2(1.0) - _1789)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1800 = 0.5 + _1741;
        vec4 _1828;
        do
        {
            if (_1740 < 0.0)
            {
                _1828 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1818 = mistTile.xy * 0.5;
            _1828 = textureLod(mistMap, (vec2(_1740 - mistTile.z * trunc(_1740 / mistTile.z), floor(_1740 / mistTile.z)) + clamp(_1729, _1818, vec2(1.0) - _1818)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1833 = ((_1767 * ((0.5 * _1768) * _1768)) + (_1828 * (0.75 - (_1741 * _1741)))) + (_1799 * ((0.5 * _1800) * _1800));
        _1838 = (_1704 * _1833.w) + _1833.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1838, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
