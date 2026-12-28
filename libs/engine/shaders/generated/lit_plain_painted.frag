// Made from lit_plain_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 9a2c97346fa84090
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

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _231 = normalize(pass_TEXCOORD3);
    vec3 _232 = dFdx(pass_TEXCOORD0);
    vec3 _233 = dFdy(pass_TEXCOORD0);
    vec2 _237 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _239 = _232.xz * paintLook.x;
    vec2 _241 = _233.xz * paintLook.x;
    float _242 = _231.x;
    float _244 = _231.z;
    bool _246 = abs(_242) > abs(_244);
    vec2 _252;
    if (_246)
    {
        _252 = pass_TEXCOORD0.zy;
    }
    else
    {
        _252 = pass_TEXCOORD0.xy;
    }
    vec2 _253 = _252 * paintLook.x;
    vec2 _259;
    if (_246)
    {
        _259 = _232.zy;
    }
    else
    {
        _259 = _232.xy;
    }
    vec2 _260 = _259 * paintLook.x;
    vec2 _266;
    if (_246)
    {
        _266 = _233.zy;
    }
    else
    {
        _266 = _233.xy;
    }
    vec2 _267 = _266 * paintLook.x;
    float _268 = _231.y;
    float _269 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _268);
    float _270 = 1.0 - _269;
    float _271 = _237.x;
    float _273 = _237.y;
    vec2 _280 = vec2((_271 * 0.800000011920928955078125) - (_273 * 0.60000002384185791015625), (_271 * 0.60000002384185791015625) + (_273 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _281 = _239.x;
    float _283 = _239.y;
    vec2 _290 = vec2((_281 * 0.800000011920928955078125) - (_283 * 0.60000002384185791015625), (_281 * 0.60000002384185791015625) + (_283 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _291 = _241.x;
    float _293 = _241.y;
    vec2 _300 = vec2((_291 * 0.800000011920928955078125) - (_293 * 0.60000002384185791015625), (_291 * 0.60000002384185791015625) + (_293 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _222[5];
    _222[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _222[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _222[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _222[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _222[0] = clamp((((1.0 - _222[1]) - _222[2]) - _222[3]) - _222[4], 0.0, 1.0);
    float _328;
    _328 = 0.0;
    vec4 _223[5];
    vec3 _224[5];
    float _329;
    for (int _331 = 0; _331 < 5; _328 = _329, _331++)
    {
        _223[_331] = vec4(0.0);
        _224[_331] = vec3(0.0);
        if (_222[_331] > 0.0040000001899898052215576171875)
        {
            vec4 _382;
            if (_270 < 1.0)
            {
                vec4 _381;
                do
                {
                    if (_331 == 0)
                    {
                        _381 = textureGrad(texture0, _237, _239, _241);
                        break;
                    }
                    if (_331 == 1)
                    {
                        _381 = textureGrad(texture1, _237, _239, _241);
                        break;
                    }
                    if (_331 == 2)
                    {
                        _381 = textureGrad(texture2, _237, _239, _241);
                        break;
                    }
                    if (_331 == 3)
                    {
                        _381 = textureGrad(texture3, _237, _239, _241);
                        break;
                    }
                    _381 = textureGrad(texture4, _237, _239, _241);
                    break;
                } while(false);
                _382 = _381;
            }
            else
            {
                _382 = vec4(0.0);
            }
            vec4 _422;
            if (_270 > 0.0)
            {
                vec4 _421;
                do
                {
                    if (_331 == 0)
                    {
                        _421 = textureGrad(texture0, _253, _260, _267);
                        break;
                    }
                    if (_331 == 1)
                    {
                        _421 = textureGrad(texture1, _253, _260, _267);
                        break;
                    }
                    if (_331 == 2)
                    {
                        _421 = textureGrad(texture2, _253, _260, _267);
                        break;
                    }
                    if (_331 == 3)
                    {
                        _421 = textureGrad(texture3, _253, _260, _267);
                        break;
                    }
                    _421 = textureGrad(texture4, _253, _260, _267);
                    break;
                } while(false);
                _422 = _421;
            }
            else
            {
                _422 = vec4(0.0);
            }
            _223[_331] = mix(_382, _422, vec4(_270));
            vec4 _459;
            do
            {
                if (_331 == 0)
                {
                    _459 = textureGrad(texture0, _280, _290, _300);
                    break;
                }
                if (_331 == 1)
                {
                    _459 = textureGrad(texture1, _280, _290, _300);
                    break;
                }
                if (_331 == 2)
                {
                    _459 = textureGrad(texture2, _280, _290, _300);
                    break;
                }
                if (_331 == 3)
                {
                    _459 = textureGrad(texture3, _280, _290, _300);
                    break;
                }
                _459 = textureGrad(texture4, _280, _290, _300);
                break;
            } while(false);
            _223[_331].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _459.z));
            vec2 _470 = ((_382.xy * 2.0) - vec2(1.0)) * (_269 * 2.0);
            vec2 _475 = ((_422.xy * 2.0) - vec2(1.0)) * (_270 * 2.0);
            vec3 _488;
            if (_246)
            {
                _488 = vec3(0.0, _475.yx);
            }
            else
            {
                _488 = vec3(_475, 0.0);
            }
            _224[_331] = vec3(_470.x, 0.0, _470.y) + _488;
            _329 = max(_328, _223[_331].w + (_222[_331] * 1.60000002384185791015625));
        }
        else
        {
            _329 = _328;
        }
    }
    vec2 _497;
    vec3 _500;
    vec3 _502;
    float _504;
    _497 = vec2(0.0);
    _500 = vec3(0.0);
    _502 = vec3(0.0);
    _504 = 0.0;
    vec2 _498;
    vec3 _501;
    vec3 _503;
    float _505;
    for (int _506 = 0; _506 < 5; _497 = _498, _500 = _501, _502 = _503, _504 = _505, _506++)
    {
        float _525;
        if (_222[_506] > 0.0040000001899898052215576171875)
        {
            _525 = max(((_223[_506].w + (_222[_506] * 1.60000002384185791015625)) - _328) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _525 = 0.0;
        }
        _501 = _500 + (paintLayers[_506].xyz * ((_223[_506].z * 2.0) * _525));
        _503 = _502 + (_224[_506] * _525);
        _498 = _497 + (vec2(paintLayers[_506].w, _223[_506].w) * _525);
        _505 = _504 + _525;
    }
    float _543 = max(_504, 9.9999997473787516355514526367188e-05);
    float _546 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _547 = vec3(_543);
    float _549 = 1.0 - _546;
    vec3 _552 = normalize(_231 - ((_502 / _547) * _549));
    float _561 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _497.y / _543)), 1.0, _546);
    float _570;
    if (_222[0] > 0.0040000001899898052215576171875)
    {
        _570 = 0.5 + _223[0].z;
    }
    else
    {
        _570 = 1.0;
    }
    vec3 _572;
    _572 = vec3(0.0);
    for (int _575 = 0; _575 < 5; )
    {
        _572 += (max((pow(max(paintLayers[_575].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _222[_575]);
        _575++;
        continue;
    }
    vec3 _600 = clamp((pass_TEXCOORD2.xyz - (_572 * _549)) / vec3(max(_546, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _608 = mix(_500 / _547, (_600 * ((_600 * ((_600 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _570, vec3(_546));
    vec3 _614 = normalize(viewPos - pass_TEXCOORD0);
    float _627;
    if ((surfaceMaps & 1) != 0)
    {
        _627 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _627 = surfaceNumbers.x;
    }
    float _628 = clamp(mix(_497.x / _543, 1.0, _546), 0.07999999821186065673828125, 1.0);
    vec3 _629 = dFdx(_552);
    vec3 _630 = dFdy(_552);
    float _635 = _628 * _628;
    float _641 = sqrt(sqrt(clamp((_635 * _635) + min(0.25 * (dot(_629, _629) + dot(_630, _630)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _643 = _608 * (1.0 - _627);
    vec3 _651 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _608, vec3(_627)) * _549;
    vec3 _656 = normalize(sunDirection);
    float _657 = _641 * _641;
    float _658 = max(_657, 0.02999999932944774627685546875);
    vec3 _659 = _552 * _552;
    float _665 = _659.x;
    float _672 = _659.y;
    float _680 = _659.z;
    vec3 _683 = (((ambientCube[int(_552.x < 0.0)] * _665) + (ambientCube[(_552.y < 0.0) ? 3 : 2] * _672)) + (ambientCube[(_552.z < 0.0) ? 5 : 4] * _680)).xyz;
    float _728;
    vec3 _729;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _692 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _697 = _231 * _231;
        vec3 _722 = ((_692 * _692) * bakedRange) * clamp(_683 / max((((ambientCube[int(_242 < 0.0)] * _697.x) + (ambientCube[(_268 < 0.0) ? 3 : 2] * _697.y)) + (ambientCube[(_244 < 0.0) ? 5 : 4] * _697.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _728 = clamp(dot(_722, vec3(0.333000004291534423828125)) / max(dot(_683, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _729 = _722;
    }
    else
    {
        _728 = 1.0;
        _729 = _683;
    }
    vec3 _738 = -_552;
    vec3 _759 = (((ambientCube[int(_738.x < 0.0)] * _665) + (ambientCube[(_738.y < 0.0) ? 3 : 2] * _672)) + (ambientCube[(_738.z < 0.0) ? 5 : 4] * _680)).xyz;
    vec3 _766 = reflect(-_614, _552);
    vec4 _768 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _641) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _769 = _768.x;
    vec2 _779 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_769 * _769, exp2((-9.27999973297119140625) * max(dot(_552, _614), 0.001000000047497451305389404296875))) * _769) + _768.y)) + _768.zw;
    vec3 _838;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _797 = _766 * _766;
            _838 = (((ambientCube[int(_766.x < 0.0)] * _797.x) + (ambientCube[(_766.y < 0.0) ? 3 : 2] * _797.y)) + (ambientCube[(_766.z < 0.0) ? 5 : 4] * _797.z)).xyz;
            break;
        }
        float _826 = _766.y;
        _838 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_826, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _657, 0.0199999995529651641845703125 + _657, _826)));
        break;
    } while(false);
    vec3 _842 = ((((_729 * (1.0 + (surfaceMoreSky + (_546 * paintLook.z)))) + (_759 * (_546 * paintLook.w))) * _643) + ((_838 * _728) * ((_651 * _779.x) + vec3(_779.y * clamp(50.0 * _651.y, 0.0, 1.0))))) * _561;
    vec3 _852;
    if (surfaceGlow.w > 0.0)
    {
        _852 = _842 + (((_759 * surfaceGlow.w) * _643) * _561);
    }
    else
    {
        _852 = _842;
    }
    vec3 _1180;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1098;
        do
        {
            vec3 _867 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _868 = dFdx(_867);
            vec3 _869 = dFdy(_867);
            if (shadowsEnabled == 0)
            {
                _1098 = 0.0;
                break;
            }
            float _875 = dot(_231, _656);
            if (_875 <= 0.0)
            {
                _1098 = 1.0;
                break;
            }
            float _879 = _867.z;
            if (_879 > 1.0)
            {
                _1098 = 0.0;
                break;
            }
            float _886 = 1.0 - (32.0 * shadowTexel);
            vec2 _890 = _867.xy - vec2(0.5);
            vec2 _895 = abs((_890 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _899 = max(_895.x, _895.y) * 2.0;
            bool _906;
            if (_899 >= _886)
            {
                _906 = shadowCount > 1;
            }
            else
            {
                _906 = false;
            }
            int _907 = int(_906);
            bool _908 = false;
            bool _909 = true;
            float _925;
            if (!_906)
            {
                _925 = _899;
            }
            else
            {
                vec2 _920 = abs((_890 * shadowAreas[1].x) + shadowAreas[1].yz);
                _925 = max(_920.x, _920.y) * 2.0;
            }
            if (_925 >= _886)
            {
                _1098 = 0.0;
                break;
            }
            float _934 = _868.x;
            float _935 = _869.y;
            float _937 = _868.y;
            float _938 = _869.x;
            float _941 = _868.z;
            float _943 = _869.z;
            vec3 _973 = vec3(_868.xy * shadowAreas[_907].x, _941);
            vec3 _978 = vec3(_869.xy * shadowAreas[_907].x, _943);
            int _981 = 0;
            int _982 = 0;
            float _988 = shadowTexel * 0.75;
            float _989 = _879 - ((shadowTexelDepth / shadowAreas[_907].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_875 * _875, 1.0)) / _875, ((length(vec2((_941 * _935) - (_937 * _943), (_934 * _943) - (_941 * _938))) / max(abs((_934 * _935) - (_937 * _938)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _995 = abs(_973.xy) + abs(_978.xy);
            float _999 = max(max(_995.x, _995.y), 1.0000000116860974230803549289703e-07);
            float _1002 = min(1.0, (10.0 * shadowTexel) / _999);
            float _1003 = 0.560000002384185791015625 * _1002;
            vec3 _1004 = _973 * _1003;
            float _1005 = 0.189999997615814208984375 * _1002;
            vec3 _1006 = _973 * _1005;
            vec3 _1007 = _978 * _1003;
            vec3 _1008 = _978 * _1005;
            float _1010 = shadowTexel * (-0.75);
            vec3 _1012 = (_1006 + _1007) + vec3(_1010, _1010, 0.0);
            vec2 _1016 = vec2(float(_907 - 2 * (_907 / 2)), 0.0) + vec3(((_890 * shadowAreas[_907].x) + vec2(0.5)) + shadowAreas[_907].yz, _989).xy;
            vec3 _1029 = (_1004 - _1008) + vec3(_988, _1010, 0.0);
            vec3 _1043 = (_1008 - _1004) + vec3(_1010, _988, 0.0);
            vec3 _1057 = (vec3(_988, _988, 0.0) - _1006) - _1007;
            float _1070 = 2.5 * shadowTexel;
            float _1081 = clamp(((((((textureLod(shadowMap, vec3((_1016 + _1012.xy) * shadowSpace, _989 + min(_1012.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1016 + _1029.xy) * shadowSpace, _989 + min(_1029.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1016 + _1043.xy) * shadowSpace, _989 + min(_1043.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1016 + _1057.xy) * shadowSpace, _989 + min(_1057.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1070 / clamp(1.5 * _999, shadowTexel * 0.3125, _1070), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1082 = 2;
            int _1083 = 1;
            float _1097;
            if ((_906 ? 2 : 1) < shadowCount)
            {
                _1097 = 1.0 - _1081;
            }
            else
            {
                _1097 = (1.0 - _1081) * clamp((_886 - _925) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1098 = _1097;
            break;
        } while(false);
        float _1100 = dot(_552, _656);
        vec3 _1103 = normalize(_656 + _614);
        vec3 _1104 = cross(_552, _1103);
        float _1106 = clamp(dot(_656, _1103), 0.0, 1.0);
        float _1109 = clamp(dot(_552, _1103), 0.0, 1.0) * _658;
        float _1113 = _658 / (dot(_1104, _1104) + (_1109 * _1109));
        float _1176;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1176 = 1.0;
                break;
            }
            vec2 _1153 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1155 = abs(_1153 - vec2(0.5));
            _1176 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1153, 0.0).x, clamp((0.5 - max(_1155.x, _1155.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1180 = _852 + ((((sunColor * clamp(_1100, 0.0, 1.0)) * (_643 + (_651 * min((_1113 * _1113) / (max(_1106 * _1106, 0.100000001490116119384765625) * ((_658 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _643) * (surfaceGlow.w * clamp(-_1100, 0.0, 1.0)))) * ((1.0 - _1098) * _1176));
    }
    else
    {
        _1180 = _852;
    }
    vec3 _1182;
    _1182 = _1180;
    vec3 _1183;
    int _1185 = 0;
    for (;;)
    {
        bool _1195;
        if (_1185 < 32)
        {
            _1195 = _1185 < lightCount;
        }
        else
        {
            _1195 = false;
        }
        if (_1195)
        {
            vec3 _1200 = lightPlace[_1185].xyz - pass_TEXCOORD0;
            float _1201 = dot(_1200, _1200);
            float _1204 = lightPlace[_1185].w * lightPlace[_1185].w;
            if (_1201 < _1204)
            {
                int _1216 = int(lightColor[_1185].w) & 3;
                vec3 _1229;
                if (_1216 >= 2)
                {
                    _1229 = _1200 + (lightSide[_1185].xyz * clamp((-dot(_1200, lightSide[_1185].xyz)) / max(dot(lightSide[_1185].xyz, lightSide[_1185].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1229 = _1200;
                }
                float _1230 = dot(_1229, _1229);
                vec3 _1233 = _1229 * inversesqrt(max(_1230, 9.9999999747524270787835121154785e-07));
                float _1234 = _1201 / _1204;
                float _1237 = clamp(1.0 - (_1234 * _1234), 0.0, 1.0);
                float _1243 = (_1237 * _1237) / max(_1230, max(lightAim[_1185].w * lightAim[_1185].w, 0.00999999977648258209228515625));
                float _1267;
                if (_1216 == 1)
                {
                    float _1255 = clamp((dot(-_1233, lightAim[_1185].xyz) - lightSide[_1185].x) * lightSide[_1185].y, 0.0, 1.0);
                    _1267 = _1243 * (_1255 * _1255);
                }
                else
                {
                    float _1266;
                    if (_1216 == 2)
                    {
                        _1266 = _1243 * clamp(-dot(_1233, lightAim[_1185].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1266 = _1243;
                    }
                    _1267 = _1266;
                }
                bvec3 _1276 = bvec3((int(lightColor[_1185].w) & 64) != 0);
                vec3 _1281 = normalize(_1233 + _614);
                vec3 _1282 = cross(_552, _1281);
                float _1284 = clamp(dot(_1233, _1281), 0.0, 1.0);
                float _1287 = clamp(dot(_552, _1281), 0.0, 1.0) * _658;
                float _1291 = _658 / (dot(_1282, _1282) + (_1287 * _1287));
                _1183 = _1182 + ((min(lightColor[_1185].xyz * _1267, vec3(1000.0)) * clamp(dot(_552, _1233), 0.0, 1.0)) * (vec3(_1276.x ? vec3(0.0).x : _643.x, _1276.y ? vec3(0.0).y : _643.y, _1276.z ? vec3(0.0).z : _643.z) + (_651 * min((_1291 * _1291) / (max(_1284 * _1284, 0.100000001490116119384765625) * ((_658 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1183 = _1182;
            }
            _1182 = _1183;
            _1185++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1323;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1316 = texture(texture5, pass_TEXCOORD1).xyz;
        _1323 = surfaceGlow.xyz * (_1316 * ((_1316 * ((_1316 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1323 = surfaceGlow.xyz;
    }
    vec3 _1327 = (_1182 + _1323) * exposure;
    vec3 _1400;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1400 = _1327;
            break;
        }
        vec3 _1335 = pass_TEXCOORD0 - viewPos;
        float _1337 = max(length(_1335), 0.001000000047497451305389404296875);
        float _1339 = dot(_1335, sunDirection) / _1337;
        float _1342 = airAhead * airAhead;
        float _1348 = inversesqrt(max((1.0 + _1342) - ((2.0 * airAhead) * _1339), 9.9999997473787516355514526367188e-05));
        float _1377 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1380 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1381 = _1380 - _1377;
        float _1395;
        if (abs(_1381) > 0.001000000047497451305389404296875)
        {
            _1395 = (exp(-_1377) - exp(-_1380)) / _1381;
        }
        else
        {
            _1395 = exp(-_1377);
        }
        _1400 = mix(((airEven * (1.0 + (_1339 * _1339))) + (airForward * ((((1.0 - _1342) * _1348) * _1348) * _1348))) + airAround, _1327, exp((-airHides) * (_1337 * _1395)));
        break;
    } while(false);
    vec3 _1438;
    if (isUnbounded != 0)
    {
        _1438 = _1400;
    }
    else
    {
        vec3 _1437;
        do
        {
            float _1413 = max(_1400.x, max(_1400.y, _1400.z));
            if (_1413 < 0.7599999904632568359375)
            {
                _1437 = _1400;
                break;
            }
            float _1419 = 1.0 - (0.0576000027358531951904296875 / (_1413 + (-0.519999980926513671875)));
            _1437 = mix(mix(vec3(_1419), (_1400 * _1419) / vec3(_1413), vec3(1.0 / ((0.1500000059604644775390625 * (_1413 - _1419)) + 1.0))), mix(_1400, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1400, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1400)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1438 = _1437;
    }
    vec3 _1510;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1510 = _1438;
            break;
        }
        vec3 _1446 = pass_TEXCOORD0 - viewPos;
        float _1451 = sqrt(dot(_1446, _1446) * dot(sunDirection.xz, sunDirection.xz));
        float _1460;
        if (_1451 > 9.9999997473787516355514526367188e-05)
        {
            _1460 = clamp(dot(_1446.xz, sunDirection.xz) / _1451, 0.0, 1.0);
        }
        else
        {
            _1460 = 0.0;
        }
        float _1487 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1490 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1491 = _1490 - _1487;
        float _1505;
        if (abs(_1491) > 0.001000000047497451305389404296875)
        {
            _1505 = (exp(-_1487) - exp(-_1490)) / _1491;
        }
        else
        {
            _1505 = exp(-_1487);
        }
        _1510 = mix(mix(fogColor, fogSunColor, vec3(_1460)) + (fogGlow * pow(clamp(dot(normalize(_1446), sunDirection), 0.0, 1.0), 12.0)), _1438, vec3(exp(((-fogThickness) * length(_1446)) * _1505)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1510, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
