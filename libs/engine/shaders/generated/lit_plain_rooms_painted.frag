// Made from lit_plain_rooms_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 07487953d7df1b3b
vec3 _226;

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

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
centroid in vec4 pass_TEXCOORD2;
centroid in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec3 _245 = normalize(pass_TEXCOORD3);
    vec3 _246 = dFdx(pass_TEXCOORD0);
    vec3 _247 = dFdy(pass_TEXCOORD0);
    vec2 _251 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _253 = _246.xz * paintLook.x;
    vec2 _255 = _247.xz * paintLook.x;
    float _256 = _245.x;
    float _258 = _245.z;
    bool _260 = abs(_256) > abs(_258);
    vec2 _266;
    if (_260)
    {
        _266 = pass_TEXCOORD0.zy;
    }
    else
    {
        _266 = pass_TEXCOORD0.xy;
    }
    vec2 _267 = _266 * paintLook.x;
    vec2 _273;
    if (_260)
    {
        _273 = _246.zy;
    }
    else
    {
        _273 = _246.xy;
    }
    vec2 _274 = _273 * paintLook.x;
    vec2 _280;
    if (_260)
    {
        _280 = _247.zy;
    }
    else
    {
        _280 = _247.xy;
    }
    vec2 _281 = _280 * paintLook.x;
    float _282 = _245.y;
    float _283 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _282);
    float _284 = 1.0 - _283;
    float _285 = _251.x;
    float _287 = _251.y;
    vec2 _294 = vec2((_285 * 0.800000011920928955078125) - (_287 * 0.60000002384185791015625), (_285 * 0.60000002384185791015625) + (_287 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _295 = _253.x;
    float _297 = _253.y;
    vec2 _304 = vec2((_295 * 0.800000011920928955078125) - (_297 * 0.60000002384185791015625), (_295 * 0.60000002384185791015625) + (_297 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _305 = _255.x;
    float _307 = _255.y;
    vec2 _314 = vec2((_305 * 0.800000011920928955078125) - (_307 * 0.60000002384185791015625), (_305 * 0.60000002384185791015625) + (_307 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _236[5];
    _236[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _236[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _236[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _236[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _236[0] = clamp((((1.0 - _236[1]) - _236[2]) - _236[3]) - _236[4], 0.0, 1.0);
    float _342;
    _342 = 0.0;
    vec4 _237[5];
    vec3 _238[5];
    float _343;
    for (int _345 = 0; _345 < 5; _342 = _343, _345++)
    {
        _237[_345] = vec4(0.0);
        _238[_345] = vec3(0.0);
        if (_236[_345] > 0.0040000001899898052215576171875)
        {
            vec4 _396;
            if (_284 < 1.0)
            {
                vec4 _395;
                do
                {
                    if (_345 == 0)
                    {
                        _395 = textureGrad(texture0, _251, _253, _255);
                        break;
                    }
                    if (_345 == 1)
                    {
                        _395 = textureGrad(texture1, _251, _253, _255);
                        break;
                    }
                    if (_345 == 2)
                    {
                        _395 = textureGrad(texture2, _251, _253, _255);
                        break;
                    }
                    if (_345 == 3)
                    {
                        _395 = textureGrad(texture3, _251, _253, _255);
                        break;
                    }
                    _395 = textureGrad(texture4, _251, _253, _255);
                    break;
                } while(false);
                _396 = _395;
            }
            else
            {
                _396 = vec4(0.0);
            }
            vec4 _436;
            if (_284 > 0.0)
            {
                vec4 _435;
                do
                {
                    if (_345 == 0)
                    {
                        _435 = textureGrad(texture0, _267, _274, _281);
                        break;
                    }
                    if (_345 == 1)
                    {
                        _435 = textureGrad(texture1, _267, _274, _281);
                        break;
                    }
                    if (_345 == 2)
                    {
                        _435 = textureGrad(texture2, _267, _274, _281);
                        break;
                    }
                    if (_345 == 3)
                    {
                        _435 = textureGrad(texture3, _267, _274, _281);
                        break;
                    }
                    _435 = textureGrad(texture4, _267, _274, _281);
                    break;
                } while(false);
                _436 = _435;
            }
            else
            {
                _436 = vec4(0.0);
            }
            _237[_345] = mix(_396, _436, vec4(_284));
            vec4 _473;
            do
            {
                if (_345 == 0)
                {
                    _473 = textureGrad(texture0, _294, _304, _314);
                    break;
                }
                if (_345 == 1)
                {
                    _473 = textureGrad(texture1, _294, _304, _314);
                    break;
                }
                if (_345 == 2)
                {
                    _473 = textureGrad(texture2, _294, _304, _314);
                    break;
                }
                if (_345 == 3)
                {
                    _473 = textureGrad(texture3, _294, _304, _314);
                    break;
                }
                _473 = textureGrad(texture4, _294, _304, _314);
                break;
            } while(false);
            _237[_345].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _473.z));
            vec2 _484 = ((_396.xy * 2.0) - vec2(1.0)) * (_283 * 2.0);
            vec2 _489 = ((_436.xy * 2.0) - vec2(1.0)) * (_284 * 2.0);
            vec3 _502;
            if (_260)
            {
                _502 = vec3(0.0, _489.yx);
            }
            else
            {
                _502 = vec3(_489, 0.0);
            }
            _238[_345] = vec3(_484.x, 0.0, _484.y) + _502;
            _343 = max(_342, _237[_345].w + (_236[_345] * 1.60000002384185791015625));
        }
        else
        {
            _343 = _342;
        }
    }
    vec2 _511;
    vec3 _514;
    vec3 _516;
    float _518;
    _511 = vec2(0.0);
    _514 = vec3(0.0);
    _516 = vec3(0.0);
    _518 = 0.0;
    vec2 _512;
    vec3 _515;
    vec3 _517;
    float _519;
    for (int _520 = 0; _520 < 5; _511 = _512, _514 = _515, _516 = _517, _518 = _519, _520++)
    {
        float _539;
        if (_236[_520] > 0.0040000001899898052215576171875)
        {
            _539 = max(((_237[_520].w + (_236[_520] * 1.60000002384185791015625)) - _342) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _539 = 0.0;
        }
        _515 = _514 + (paintLayers[_520].xyz * ((_237[_520].z * 2.0) * _539));
        _517 = _516 + (_238[_520] * _539);
        _512 = _511 + (vec2(paintLayers[_520].w, _237[_520].w) * _539);
        _519 = _518 + _539;
    }
    float _557 = max(_518, 9.9999997473787516355514526367188e-05);
    float _560 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _561 = vec3(_557);
    float _563 = 1.0 - _560;
    vec3 _566 = normalize(_245 - ((_516 / _561) * _563));
    float _575 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _511.y / _557)), 1.0, _560);
    float _584;
    if (_236[0] > 0.0040000001899898052215576171875)
    {
        _584 = 0.5 + _237[0].z;
    }
    else
    {
        _584 = 1.0;
    }
    vec3 _586;
    _586 = vec3(0.0);
    for (int _589 = 0; _589 < 5; )
    {
        _586 += (max((pow(max(paintLayers[_589].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _236[_589]);
        _589++;
        continue;
    }
    vec3 _614 = clamp((pass_TEXCOORD2.xyz - (_586 * _563)) / vec3(max(_560, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _622 = mix(_514 / _561, (_614 * ((_614 * ((_614 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _584, vec3(_560));
    vec3 _628 = normalize(viewPos - pass_TEXCOORD0);
    float _641;
    if ((surfaceMaps & 1) != 0)
    {
        _641 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _641 = surfaceNumbers.x;
    }
    float _642 = clamp(mix(_511.x / _557, 1.0, _560), 0.07999999821186065673828125, 1.0);
    vec3 _643 = dFdx(_566);
    vec3 _644 = dFdy(_566);
    float _649 = _642 * _642;
    float _655 = sqrt(sqrt(clamp((_649 * _649) + min(0.25 * (dot(_643, _643) + dot(_644, _644)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _657 = _622 * (1.0 - _641);
    vec3 _665 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _622, vec3(_641)) * _563;
    vec3 _670 = normalize(sunDirection);
    float _671 = _655 * _655;
    float _672 = max(_671, 0.02999999932944774627685546875);
    vec3 _673 = _566 * _566;
    float _679 = _673.x;
    float _686 = _673.y;
    float _694 = _673.z;
    vec3 _697 = (((ambientCube[int(_566.x < 0.0)] * _679) + (ambientCube[(_566.y < 0.0) ? 3 : 2] * _686)) + (ambientCube[(_566.z < 0.0) ? 5 : 4] * _694)).xyz;
    float _742;
    vec3 _743;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _706 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _711 = _245 * _245;
        vec3 _736 = ((_706 * _706) * bakedRange) * clamp(_697 / max((((ambientCube[int(_256 < 0.0)] * _711.x) + (ambientCube[(_282 < 0.0) ? 3 : 2] * _711.y)) + (ambientCube[(_258 < 0.0) ? 5 : 4] * _711.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _742 = clamp(dot(_736, vec3(0.333000004291534423828125)) / max(dot(_697, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _743 = _736;
    }
    else
    {
        _742 = 1.0;
        _743 = _697;
    }
    vec3 _752 = -_566;
    vec3 _773 = (((ambientCube[int(_752.x < 0.0)] * _679) + (ambientCube[(_752.y < 0.0) ? 3 : 2] * _686)) + (ambientCube[(_752.z < 0.0) ? 5 : 4] * _694)).xyz;
    vec3 _780 = reflect(-_628, _566);
    vec4 _782 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _655) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _783 = _782.x;
    vec2 _793 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_783 * _783, exp2((-9.27999973297119140625) * max(dot(_566, _628), 0.001000000047497451305389404296875))) * _783) + _782.y)) + _782.zw;
    vec3 _1001;
    do
    {
        vec3 _948;
        bool _949;
        int _807 = 0;
        for (;;)
        {
            bool _818;
            if (_807 < 4)
            {
                _818 = _807 < roomCount;
            }
            else
            {
                _818 = false;
            }
            if (_818)
            {
                bool _834;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_807].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _834 = all(lessThan(pass_TEXCOORD0, roomHigh[_807].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _834 = false;
                }
                if (_834)
                {
                    float _841 = _780.x;
                    float _848;
                    if (_841 < 0.0)
                    {
                        _848 = min(_841, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _848 = max(_841, 9.9999997473787516355514526367188e-06);
                    }
                    float _849 = _780.y;
                    float _856;
                    if (_849 < 0.0)
                    {
                        _856 = min(_849, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _856 = max(_849, 9.9999997473787516355514526367188e-06);
                    }
                    float _857 = _780.z;
                    float _864;
                    if (_857 < 0.0)
                    {
                        _864 = min(_857, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _864 = max(_857, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _865 = vec3(_848, _856, _864);
                    vec3 _873 = max((roomLow[_807].xyz - pass_TEXCOORD0) / _865, (roomHigh[_807].xyz - pass_TEXCOORD0) / _865);
                    vec3 _886 = normalize((pass_TEXCOORD0 + (_865 * max(min(_873.x, min(_873.y, _873.z)), 0.0))) - roomPlace[_807].xyz);
                    float _890 = exp2(-floor((clamp((_655 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _896 = reflectionSize * _890;
                    vec3 _906 = _886 / vec3((abs(_886.x) + abs(_886.y)) + abs(_886.z));
                    vec2 _924;
                    if (_906.y >= 0.0)
                    {
                        _924 = _906.xz;
                    }
                    else
                    {
                        _924 = (vec2(1.0) - abs(_906.zx)) * vec2((_906.x < 0.0) ? (-1.0) : 1.0, (_906.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _948 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _890), float(_807)) + ((((((_924 * 0.5) + vec2(0.5)) * (_896 - 2.0)) + vec2(1.0)) / vec2(_896)) * _890)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _742, clamp(_655 * 2.0, 0.0, 1.0));
                    _949 = true;
                    break;
                }
                _807++;
                continue;
            }
            else
            {
                _948 = _226;
                _949 = false;
                break;
            }
        }
        if (_949)
        {
            _1001 = _948;
            break;
        }
        vec3 _999;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _958 = _780 * _780;
                _999 = (((ambientCube[int(_780.x < 0.0)] * _958.x) + (ambientCube[(_780.y < 0.0) ? 3 : 2] * _958.y)) + (ambientCube[(_780.z < 0.0) ? 5 : 4] * _958.z)).xyz;
                break;
            }
            float _987 = _780.y;
            _999 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_987, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _671, 0.0199999995529651641845703125 + _671, _987)));
            break;
        } while(false);
        _1001 = _999 * _742;
        break;
    } while(false);
    vec3 _1004 = ((((_743 * (1.0 + (surfaceMoreSky + (_560 * paintLook.z)))) + (_773 * (_560 * paintLook.w))) * _657) + (_1001 * ((_665 * _793.x) + vec3(_793.y * clamp(50.0 * _665.y, 0.0, 1.0))))) * _575;
    vec3 _1014;
    if (surfaceGlow.w > 0.0)
    {
        _1014 = _1004 + (((_773 * surfaceGlow.w) * _657) * _575);
    }
    else
    {
        _1014 = _1004;
    }
    vec3 _1342;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1260;
        do
        {
            vec3 _1029 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1030 = dFdx(_1029);
            vec3 _1031 = dFdy(_1029);
            if (shadowsEnabled == 0)
            {
                _1260 = 0.0;
                break;
            }
            float _1037 = dot(_245, _670);
            if (_1037 <= 0.0)
            {
                _1260 = 1.0;
                break;
            }
            float _1041 = _1029.z;
            if (_1041 > 1.0)
            {
                _1260 = 0.0;
                break;
            }
            float _1048 = 1.0 - (32.0 * shadowTexel);
            vec2 _1052 = _1029.xy - vec2(0.5);
            vec2 _1057 = abs((_1052 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1061 = max(_1057.x, _1057.y) * 2.0;
            bool _1068;
            if (_1061 >= _1048)
            {
                _1068 = shadowCount > 1;
            }
            else
            {
                _1068 = false;
            }
            int _1069 = int(_1068);
            bool _1070 = false;
            bool _1071 = true;
            float _1087;
            if (!_1068)
            {
                _1087 = _1061;
            }
            else
            {
                vec2 _1082 = abs((_1052 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1087 = max(_1082.x, _1082.y) * 2.0;
            }
            if (_1087 >= _1048)
            {
                _1260 = 0.0;
                break;
            }
            float _1096 = _1030.x;
            float _1097 = _1031.y;
            float _1099 = _1030.y;
            float _1100 = _1031.x;
            float _1103 = _1030.z;
            float _1105 = _1031.z;
            vec3 _1135 = vec3(_1030.xy * shadowAreas[_1069].x, _1103);
            vec3 _1140 = vec3(_1031.xy * shadowAreas[_1069].x, _1105);
            int _1143 = 0;
            int _1144 = 0;
            float _1150 = shadowTexel * 0.75;
            float _1151 = _1041 - ((shadowTexelDepth / shadowAreas[_1069].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_1037 * _1037, 1.0)) / _1037, ((length(vec2((_1103 * _1097) - (_1099 * _1105), (_1096 * _1105) - (_1103 * _1100))) / max(abs((_1096 * _1097) - (_1099 * _1100)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1157 = abs(_1135.xy) + abs(_1140.xy);
            float _1161 = max(max(_1157.x, _1157.y), 1.0000000116860974230803549289703e-07);
            float _1164 = min(1.0, (10.0 * shadowTexel) / _1161);
            float _1165 = 0.560000002384185791015625 * _1164;
            vec3 _1166 = _1135 * _1165;
            float _1167 = 0.189999997615814208984375 * _1164;
            vec3 _1168 = _1135 * _1167;
            vec3 _1169 = _1140 * _1165;
            vec3 _1170 = _1140 * _1167;
            float _1172 = shadowTexel * (-0.75);
            vec3 _1174 = (_1168 + _1169) + vec3(_1172, _1172, 0.0);
            vec2 _1178 = vec2(float(_1069 - 2 * (_1069 / 2)), 0.0) + vec3(((_1052 * shadowAreas[_1069].x) + vec2(0.5)) + shadowAreas[_1069].yz, _1151).xy;
            vec3 _1191 = (_1166 - _1170) + vec3(_1150, _1172, 0.0);
            vec3 _1205 = (_1170 - _1166) + vec3(_1172, _1150, 0.0);
            vec3 _1219 = (vec3(_1150, _1150, 0.0) - _1168) - _1169;
            float _1232 = 2.5 * shadowTexel;
            float _1243 = clamp(((((((textureLod(shadowMap, vec3((_1178 + _1174.xy) * shadowSpace, _1151 + min(_1174.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1178 + _1191.xy) * shadowSpace, _1151 + min(_1191.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1178 + _1205.xy) * shadowSpace, _1151 + min(_1205.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1178 + _1219.xy) * shadowSpace, _1151 + min(_1219.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1232 / clamp(1.5 * _1161, shadowTexel * 0.3125, _1232), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1244 = 2;
            int _1245 = 1;
            float _1259;
            if ((_1068 ? 2 : 1) < shadowCount)
            {
                _1259 = 1.0 - _1243;
            }
            else
            {
                _1259 = (1.0 - _1243) * clamp((_1048 - _1087) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1260 = _1259;
            break;
        } while(false);
        float _1262 = dot(_566, _670);
        vec3 _1265 = normalize(_670 + _628);
        vec3 _1266 = cross(_566, _1265);
        float _1268 = clamp(dot(_670, _1265), 0.0, 1.0);
        float _1271 = clamp(dot(_566, _1265), 0.0, 1.0) * _672;
        float _1275 = _672 / (dot(_1266, _1266) + (_1271 * _1271));
        float _1338;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1338 = 1.0;
                break;
            }
            vec2 _1315 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1317 = abs(_1315 - vec2(0.5));
            _1338 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1315, 0.0).x, clamp((0.5 - max(_1317.x, _1317.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1342 = _1014 + ((((sunColor * clamp(_1262, 0.0, 1.0)) * (_657 + (_665 * min((_1275 * _1275) / (max(_1268 * _1268, 0.100000001490116119384765625) * ((_672 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _657) * (surfaceGlow.w * clamp(-_1262, 0.0, 1.0)))) * ((1.0 - _1260) * _1338));
    }
    else
    {
        _1342 = _1014;
    }
    vec3 _1344;
    _1344 = _1342;
    vec3 _1345;
    int _1347 = 0;
    for (;;)
    {
        bool _1357;
        if (_1347 < 32)
        {
            _1357 = _1347 < lightCount;
        }
        else
        {
            _1357 = false;
        }
        if (_1357)
        {
            vec3 _1362 = lightPlace[_1347].xyz - pass_TEXCOORD0;
            float _1363 = dot(_1362, _1362);
            float _1366 = lightPlace[_1347].w * lightPlace[_1347].w;
            if (_1363 < _1366)
            {
                int _1378 = int(lightColor[_1347].w) & 3;
                vec3 _1391;
                if (_1378 >= 2)
                {
                    _1391 = _1362 + (lightSide[_1347].xyz * clamp((-dot(_1362, lightSide[_1347].xyz)) / max(dot(lightSide[_1347].xyz, lightSide[_1347].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1391 = _1362;
                }
                float _1392 = dot(_1391, _1391);
                vec3 _1395 = _1391 * inversesqrt(max(_1392, 9.9999999747524270787835121154785e-07));
                float _1396 = _1363 / _1366;
                float _1399 = clamp(1.0 - (_1396 * _1396), 0.0, 1.0);
                float _1405 = (_1399 * _1399) / max(_1392, max(lightAim[_1347].w * lightAim[_1347].w, 0.00999999977648258209228515625));
                float _1429;
                if (_1378 == 1)
                {
                    float _1417 = clamp((dot(-_1395, lightAim[_1347].xyz) - lightSide[_1347].x) * lightSide[_1347].y, 0.0, 1.0);
                    _1429 = _1405 * (_1417 * _1417);
                }
                else
                {
                    float _1428;
                    if (_1378 == 2)
                    {
                        _1428 = _1405 * clamp(-dot(_1395, lightAim[_1347].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1428 = _1405;
                    }
                    _1429 = _1428;
                }
                bvec3 _1438 = bvec3((int(lightColor[_1347].w) & 64) != 0);
                vec3 _1443 = normalize(_1395 + _628);
                vec3 _1444 = cross(_566, _1443);
                float _1446 = clamp(dot(_1395, _1443), 0.0, 1.0);
                float _1449 = clamp(dot(_566, _1443), 0.0, 1.0) * _672;
                float _1453 = _672 / (dot(_1444, _1444) + (_1449 * _1449));
                _1345 = _1344 + ((min(lightColor[_1347].xyz * _1429, vec3(1000.0)) * clamp(dot(_566, _1395), 0.0, 1.0)) * (vec3(_1438.x ? vec3(0.0).x : _657.x, _1438.y ? vec3(0.0).y : _657.y, _1438.z ? vec3(0.0).z : _657.z) + (_665 * min((_1453 * _1453) / (max(_1446 * _1446, 0.100000001490116119384765625) * ((_672 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1345 = _1344;
            }
            _1344 = _1345;
            _1347++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1485;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1478 = texture(texture5, pass_TEXCOORD1).xyz;
        _1485 = surfaceGlow.xyz * (_1478 * ((_1478 * ((_1478 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1485 = surfaceGlow.xyz;
    }
    vec3 _1489 = (_1344 + _1485) * exposure;
    vec3 _1562;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1562 = _1489;
            break;
        }
        vec3 _1497 = pass_TEXCOORD0 - viewPos;
        float _1499 = max(length(_1497), 0.001000000047497451305389404296875);
        float _1501 = dot(_1497, sunDirection) / _1499;
        float _1504 = airAhead * airAhead;
        float _1510 = inversesqrt(max((1.0 + _1504) - ((2.0 * airAhead) * _1501), 9.9999997473787516355514526367188e-05));
        float _1539 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1542 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1543 = _1542 - _1539;
        float _1557;
        if (abs(_1543) > 0.001000000047497451305389404296875)
        {
            _1557 = (exp(-_1539) - exp(-_1542)) / _1543;
        }
        else
        {
            _1557 = exp(-_1539);
        }
        _1562 = mix(((airEven * (1.0 + (_1501 * _1501))) + (airForward * ((((1.0 - _1504) * _1510) * _1510) * _1510))) + airAround, _1489, exp((-airHides) * (_1499 * _1557)));
        break;
    } while(false);
    vec3 _1600;
    if (isUnbounded != 0)
    {
        _1600 = _1562;
    }
    else
    {
        vec3 _1599;
        do
        {
            float _1575 = max(_1562.x, max(_1562.y, _1562.z));
            if (_1575 < 0.7599999904632568359375)
            {
                _1599 = _1562;
                break;
            }
            float _1581 = 1.0 - (0.0576000027358531951904296875 / (_1575 + (-0.519999980926513671875)));
            _1599 = mix(mix(vec3(_1581), (_1562 * _1581) / vec3(_1575), vec3(1.0 / ((0.1500000059604644775390625 * (_1575 - _1581)) + 1.0))), mix(_1562, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1562, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1562)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1600 = _1599;
    }
    vec3 _1672;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1672 = _1600;
            break;
        }
        vec3 _1608 = pass_TEXCOORD0 - viewPos;
        float _1613 = sqrt(dot(_1608, _1608) * dot(sunDirection.xz, sunDirection.xz));
        float _1622;
        if (_1613 > 9.9999997473787516355514526367188e-05)
        {
            _1622 = clamp(dot(_1608.xz, sunDirection.xz) / _1613, 0.0, 1.0);
        }
        else
        {
            _1622 = 0.0;
        }
        float _1649 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1652 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1653 = _1652 - _1649;
        float _1667;
        if (abs(_1653) > 0.001000000047497451305389404296875)
        {
            _1667 = (exp(-_1649) - exp(-_1652)) / _1653;
        }
        else
        {
            _1667 = exp(-_1649);
        }
        _1672 = mix(mix(fogColor, fogSunColor, vec3(_1622)) + (fogGlow * pow(clamp(dot(normalize(_1608), sunDirection), 0.0, 1.0), 12.0)), _1600, vec3(exp(((-fogThickness) * length(_1608)) * _1667)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1672, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
