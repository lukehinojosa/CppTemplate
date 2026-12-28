// Made from lit_plain_mist_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 1d4233fe00415dee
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
    vec3 _240 = normalize(pass_TEXCOORD3);
    vec3 _241 = dFdx(pass_TEXCOORD0);
    vec3 _242 = dFdy(pass_TEXCOORD0);
    vec2 _246 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _248 = _241.xz * paintLook.x;
    vec2 _250 = _242.xz * paintLook.x;
    float _251 = _240.x;
    float _253 = _240.z;
    bool _255 = abs(_251) > abs(_253);
    vec2 _261;
    if (_255)
    {
        _261 = pass_TEXCOORD0.zy;
    }
    else
    {
        _261 = pass_TEXCOORD0.xy;
    }
    vec2 _262 = _261 * paintLook.x;
    vec2 _268;
    if (_255)
    {
        _268 = _241.zy;
    }
    else
    {
        _268 = _241.xy;
    }
    vec2 _269 = _268 * paintLook.x;
    vec2 _275;
    if (_255)
    {
        _275 = _242.zy;
    }
    else
    {
        _275 = _242.xy;
    }
    vec2 _276 = _275 * paintLook.x;
    float _277 = _240.y;
    float _278 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _277);
    float _279 = 1.0 - _278;
    float _280 = _246.x;
    float _282 = _246.y;
    vec2 _289 = vec2((_280 * 0.800000011920928955078125) - (_282 * 0.60000002384185791015625), (_280 * 0.60000002384185791015625) + (_282 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _290 = _248.x;
    float _292 = _248.y;
    vec2 _299 = vec2((_290 * 0.800000011920928955078125) - (_292 * 0.60000002384185791015625), (_290 * 0.60000002384185791015625) + (_292 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _300 = _250.x;
    float _302 = _250.y;
    vec2 _309 = vec2((_300 * 0.800000011920928955078125) - (_302 * 0.60000002384185791015625), (_300 * 0.60000002384185791015625) + (_302 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _231[5];
    _231[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _231[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _231[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _231[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _231[0] = clamp((((1.0 - _231[1]) - _231[2]) - _231[3]) - _231[4], 0.0, 1.0);
    float _337;
    _337 = 0.0;
    vec4 _232[5];
    vec3 _233[5];
    float _338;
    for (int _340 = 0; _340 < 5; _337 = _338, _340++)
    {
        _232[_340] = vec4(0.0);
        _233[_340] = vec3(0.0);
        if (_231[_340] > 0.0040000001899898052215576171875)
        {
            vec4 _391;
            if (_279 < 1.0)
            {
                vec4 _390;
                do
                {
                    if (_340 == 0)
                    {
                        _390 = textureGrad(texture0, _246, _248, _250);
                        break;
                    }
                    if (_340 == 1)
                    {
                        _390 = textureGrad(texture1, _246, _248, _250);
                        break;
                    }
                    if (_340 == 2)
                    {
                        _390 = textureGrad(texture2, _246, _248, _250);
                        break;
                    }
                    if (_340 == 3)
                    {
                        _390 = textureGrad(texture3, _246, _248, _250);
                        break;
                    }
                    _390 = textureGrad(texture4, _246, _248, _250);
                    break;
                } while(false);
                _391 = _390;
            }
            else
            {
                _391 = vec4(0.0);
            }
            vec4 _431;
            if (_279 > 0.0)
            {
                vec4 _430;
                do
                {
                    if (_340 == 0)
                    {
                        _430 = textureGrad(texture0, _262, _269, _276);
                        break;
                    }
                    if (_340 == 1)
                    {
                        _430 = textureGrad(texture1, _262, _269, _276);
                        break;
                    }
                    if (_340 == 2)
                    {
                        _430 = textureGrad(texture2, _262, _269, _276);
                        break;
                    }
                    if (_340 == 3)
                    {
                        _430 = textureGrad(texture3, _262, _269, _276);
                        break;
                    }
                    _430 = textureGrad(texture4, _262, _269, _276);
                    break;
                } while(false);
                _431 = _430;
            }
            else
            {
                _431 = vec4(0.0);
            }
            _232[_340] = mix(_391, _431, vec4(_279));
            vec4 _468;
            do
            {
                if (_340 == 0)
                {
                    _468 = textureGrad(texture0, _289, _299, _309);
                    break;
                }
                if (_340 == 1)
                {
                    _468 = textureGrad(texture1, _289, _299, _309);
                    break;
                }
                if (_340 == 2)
                {
                    _468 = textureGrad(texture2, _289, _299, _309);
                    break;
                }
                if (_340 == 3)
                {
                    _468 = textureGrad(texture3, _289, _299, _309);
                    break;
                }
                _468 = textureGrad(texture4, _289, _299, _309);
                break;
            } while(false);
            _232[_340].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _468.z));
            vec2 _479 = ((_391.xy * 2.0) - vec2(1.0)) * (_278 * 2.0);
            vec2 _484 = ((_431.xy * 2.0) - vec2(1.0)) * (_279 * 2.0);
            vec3 _497;
            if (_255)
            {
                _497 = vec3(0.0, _484.yx);
            }
            else
            {
                _497 = vec3(_484, 0.0);
            }
            _233[_340] = vec3(_479.x, 0.0, _479.y) + _497;
            _338 = max(_337, _232[_340].w + (_231[_340] * 1.60000002384185791015625));
        }
        else
        {
            _338 = _337;
        }
    }
    vec2 _506;
    vec3 _509;
    vec3 _511;
    float _513;
    _506 = vec2(0.0);
    _509 = vec3(0.0);
    _511 = vec3(0.0);
    _513 = 0.0;
    vec2 _507;
    vec3 _510;
    vec3 _512;
    float _514;
    for (int _515 = 0; _515 < 5; _506 = _507, _509 = _510, _511 = _512, _513 = _514, _515++)
    {
        float _534;
        if (_231[_515] > 0.0040000001899898052215576171875)
        {
            _534 = max(((_232[_515].w + (_231[_515] * 1.60000002384185791015625)) - _337) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _534 = 0.0;
        }
        _510 = _509 + (paintLayers[_515].xyz * ((_232[_515].z * 2.0) * _534));
        _512 = _511 + (_233[_515] * _534);
        _507 = _506 + (vec2(paintLayers[_515].w, _232[_515].w) * _534);
        _514 = _513 + _534;
    }
    float _552 = max(_513, 9.9999997473787516355514526367188e-05);
    float _555 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _556 = vec3(_552);
    float _558 = 1.0 - _555;
    vec3 _561 = normalize(_240 - ((_511 / _556) * _558));
    float _570 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _506.y / _552)), 1.0, _555);
    float _579;
    if (_231[0] > 0.0040000001899898052215576171875)
    {
        _579 = 0.5 + _232[0].z;
    }
    else
    {
        _579 = 1.0;
    }
    vec3 _581;
    _581 = vec3(0.0);
    for (int _584 = 0; _584 < 5; )
    {
        _581 += (max((pow(max(paintLayers[_584].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _231[_584]);
        _584++;
        continue;
    }
    vec3 _609 = clamp((pass_TEXCOORD2.xyz - (_581 * _558)) / vec3(max(_555, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _617 = mix(_509 / _556, (_609 * ((_609 * ((_609 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _579, vec3(_555));
    vec3 _623 = normalize(viewPos - pass_TEXCOORD0);
    float _636;
    if ((surfaceMaps & 1) != 0)
    {
        _636 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _636 = surfaceNumbers.x;
    }
    float _637 = clamp(mix(_506.x / _552, 1.0, _555), 0.07999999821186065673828125, 1.0);
    vec3 _638 = dFdx(_561);
    vec3 _639 = dFdy(_561);
    float _644 = _637 * _637;
    float _650 = sqrt(sqrt(clamp((_644 * _644) + min(0.25 * (dot(_638, _638) + dot(_639, _639)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _652 = _617 * (1.0 - _636);
    vec3 _660 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _617, vec3(_636)) * _558;
    vec3 _665 = normalize(sunDirection);
    float _666 = _650 * _650;
    float _667 = max(_666, 0.02999999932944774627685546875);
    vec3 _668 = _561 * _561;
    float _674 = _668.x;
    float _681 = _668.y;
    float _689 = _668.z;
    vec3 _692 = (((ambientCube[int(_561.x < 0.0)] * _674) + (ambientCube[(_561.y < 0.0) ? 3 : 2] * _681)) + (ambientCube[(_561.z < 0.0) ? 5 : 4] * _689)).xyz;
    float _737;
    vec3 _738;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _701 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _706 = _240 * _240;
        vec3 _731 = ((_701 * _701) * bakedRange) * clamp(_692 / max((((ambientCube[int(_251 < 0.0)] * _706.x) + (ambientCube[(_277 < 0.0) ? 3 : 2] * _706.y)) + (ambientCube[(_253 < 0.0) ? 5 : 4] * _706.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _737 = clamp(dot(_731, vec3(0.333000004291534423828125)) / max(dot(_692, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _738 = _731;
    }
    else
    {
        _737 = 1.0;
        _738 = _692;
    }
    vec3 _747 = -_561;
    vec3 _768 = (((ambientCube[int(_747.x < 0.0)] * _674) + (ambientCube[(_747.y < 0.0) ? 3 : 2] * _681)) + (ambientCube[(_747.z < 0.0) ? 5 : 4] * _689)).xyz;
    vec3 _775 = reflect(-_623, _561);
    vec4 _777 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _650) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _778 = _777.x;
    vec2 _788 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_778 * _778, exp2((-9.27999973297119140625) * max(dot(_561, _623), 0.001000000047497451305389404296875))) * _778) + _777.y)) + _777.zw;
    vec3 _847;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _806 = _775 * _775;
            _847 = (((ambientCube[int(_775.x < 0.0)] * _806.x) + (ambientCube[(_775.y < 0.0) ? 3 : 2] * _806.y)) + (ambientCube[(_775.z < 0.0) ? 5 : 4] * _806.z)).xyz;
            break;
        }
        float _835 = _775.y;
        _847 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_835, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _666, 0.0199999995529651641845703125 + _666, _835)));
        break;
    } while(false);
    vec3 _851 = ((((_738 * (1.0 + (surfaceMoreSky + (_555 * paintLook.z)))) + (_768 * (_555 * paintLook.w))) * _652) + ((_847 * _737) * ((_660 * _788.x) + vec3(_788.y * clamp(50.0 * _660.y, 0.0, 1.0))))) * _570;
    vec3 _861;
    if (surfaceGlow.w > 0.0)
    {
        _861 = _851 + (((_768 * surfaceGlow.w) * _652) * _570);
    }
    else
    {
        _861 = _851;
    }
    vec3 _1189;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1107;
        do
        {
            vec3 _876 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _877 = dFdx(_876);
            vec3 _878 = dFdy(_876);
            if (shadowsEnabled == 0)
            {
                _1107 = 0.0;
                break;
            }
            float _884 = dot(_240, _665);
            if (_884 <= 0.0)
            {
                _1107 = 1.0;
                break;
            }
            float _888 = _876.z;
            if (_888 > 1.0)
            {
                _1107 = 0.0;
                break;
            }
            float _895 = 1.0 - (32.0 * shadowTexel);
            vec2 _899 = _876.xy - vec2(0.5);
            vec2 _904 = abs((_899 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _908 = max(_904.x, _904.y) * 2.0;
            bool _915;
            if (_908 >= _895)
            {
                _915 = shadowCount > 1;
            }
            else
            {
                _915 = false;
            }
            int _916 = int(_915);
            bool _917 = false;
            bool _918 = true;
            float _934;
            if (!_915)
            {
                _934 = _908;
            }
            else
            {
                vec2 _929 = abs((_899 * shadowAreas[1].x) + shadowAreas[1].yz);
                _934 = max(_929.x, _929.y) * 2.0;
            }
            if (_934 >= _895)
            {
                _1107 = 0.0;
                break;
            }
            float _943 = _877.x;
            float _944 = _878.y;
            float _946 = _877.y;
            float _947 = _878.x;
            float _950 = _877.z;
            float _952 = _878.z;
            vec3 _982 = vec3(_877.xy * shadowAreas[_916].x, _950);
            vec3 _987 = vec3(_878.xy * shadowAreas[_916].x, _952);
            int _990 = 0;
            int _991 = 0;
            float _997 = shadowTexel * 0.75;
            float _998 = _888 - ((shadowTexelDepth / shadowAreas[_916].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_884 * _884, 1.0)) / _884, ((length(vec2((_950 * _944) - (_946 * _952), (_943 * _952) - (_950 * _947))) / max(abs((_943 * _944) - (_946 * _947)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1004 = abs(_982.xy) + abs(_987.xy);
            float _1008 = max(max(_1004.x, _1004.y), 1.0000000116860974230803549289703e-07);
            float _1011 = min(1.0, (10.0 * shadowTexel) / _1008);
            float _1012 = 0.560000002384185791015625 * _1011;
            vec3 _1013 = _982 * _1012;
            float _1014 = 0.189999997615814208984375 * _1011;
            vec3 _1015 = _982 * _1014;
            vec3 _1016 = _987 * _1012;
            vec3 _1017 = _987 * _1014;
            float _1019 = shadowTexel * (-0.75);
            vec3 _1021 = (_1015 + _1016) + vec3(_1019, _1019, 0.0);
            vec2 _1025 = vec2(float(_916 - 2 * (_916 / 2)), 0.0) + vec3(((_899 * shadowAreas[_916].x) + vec2(0.5)) + shadowAreas[_916].yz, _998).xy;
            vec3 _1038 = (_1013 - _1017) + vec3(_997, _1019, 0.0);
            vec3 _1052 = (_1017 - _1013) + vec3(_1019, _997, 0.0);
            vec3 _1066 = (vec3(_997, _997, 0.0) - _1015) - _1016;
            float _1079 = 2.5 * shadowTexel;
            float _1090 = clamp(((((((textureLod(shadowMap, vec3((_1025 + _1021.xy) * shadowSpace, _998 + min(_1021.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1025 + _1038.xy) * shadowSpace, _998 + min(_1038.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1025 + _1052.xy) * shadowSpace, _998 + min(_1052.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1025 + _1066.xy) * shadowSpace, _998 + min(_1066.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1079 / clamp(1.5 * _1008, shadowTexel * 0.3125, _1079), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1091 = 2;
            int _1092 = 1;
            float _1106;
            if ((_915 ? 2 : 1) < shadowCount)
            {
                _1106 = 1.0 - _1090;
            }
            else
            {
                _1106 = (1.0 - _1090) * clamp((_895 - _934) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1107 = _1106;
            break;
        } while(false);
        float _1109 = dot(_561, _665);
        vec3 _1112 = normalize(_665 + _623);
        vec3 _1113 = cross(_561, _1112);
        float _1115 = clamp(dot(_665, _1112), 0.0, 1.0);
        float _1118 = clamp(dot(_561, _1112), 0.0, 1.0) * _667;
        float _1122 = _667 / (dot(_1113, _1113) + (_1118 * _1118));
        float _1185;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1185 = 1.0;
                break;
            }
            vec2 _1162 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1164 = abs(_1162 - vec2(0.5));
            _1185 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1162, 0.0).x, clamp((0.5 - max(_1164.x, _1164.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1189 = _861 + ((((sunColor * clamp(_1109, 0.0, 1.0)) * (_652 + (_660 * min((_1122 * _1122) / (max(_1115 * _1115, 0.100000001490116119384765625) * ((_667 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _652) * (surfaceGlow.w * clamp(-_1109, 0.0, 1.0)))) * ((1.0 - _1107) * _1185));
    }
    else
    {
        _1189 = _861;
    }
    vec3 _1191;
    _1191 = _1189;
    vec3 _1192;
    int _1194 = 0;
    for (;;)
    {
        bool _1204;
        if (_1194 < 32)
        {
            _1204 = _1194 < lightCount;
        }
        else
        {
            _1204 = false;
        }
        if (_1204)
        {
            vec3 _1209 = lightPlace[_1194].xyz - pass_TEXCOORD0;
            float _1210 = dot(_1209, _1209);
            float _1213 = lightPlace[_1194].w * lightPlace[_1194].w;
            if (_1210 < _1213)
            {
                int _1225 = int(lightColor[_1194].w) & 3;
                vec3 _1238;
                if (_1225 >= 2)
                {
                    _1238 = _1209 + (lightSide[_1194].xyz * clamp((-dot(_1209, lightSide[_1194].xyz)) / max(dot(lightSide[_1194].xyz, lightSide[_1194].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1238 = _1209;
                }
                float _1239 = dot(_1238, _1238);
                vec3 _1242 = _1238 * inversesqrt(max(_1239, 9.9999999747524270787835121154785e-07));
                float _1243 = _1210 / _1213;
                float _1246 = clamp(1.0 - (_1243 * _1243), 0.0, 1.0);
                float _1252 = (_1246 * _1246) / max(_1239, max(lightAim[_1194].w * lightAim[_1194].w, 0.00999999977648258209228515625));
                float _1276;
                if (_1225 == 1)
                {
                    float _1264 = clamp((dot(-_1242, lightAim[_1194].xyz) - lightSide[_1194].x) * lightSide[_1194].y, 0.0, 1.0);
                    _1276 = _1252 * (_1264 * _1264);
                }
                else
                {
                    float _1275;
                    if (_1225 == 2)
                    {
                        _1275 = _1252 * clamp(-dot(_1242, lightAim[_1194].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1275 = _1252;
                    }
                    _1276 = _1275;
                }
                bvec3 _1285 = bvec3((int(lightColor[_1194].w) & 64) != 0);
                vec3 _1290 = normalize(_1242 + _623);
                vec3 _1291 = cross(_561, _1290);
                float _1293 = clamp(dot(_1242, _1290), 0.0, 1.0);
                float _1296 = clamp(dot(_561, _1290), 0.0, 1.0) * _667;
                float _1300 = _667 / (dot(_1291, _1291) + (_1296 * _1296));
                _1192 = _1191 + ((min(lightColor[_1194].xyz * _1276, vec3(1000.0)) * clamp(dot(_561, _1242), 0.0, 1.0)) * (vec3(_1285.x ? vec3(0.0).x : _652.x, _1285.y ? vec3(0.0).y : _652.y, _1285.z ? vec3(0.0).z : _652.z) + (_660 * min((_1300 * _1300) / (max(_1293 * _1293, 0.100000001490116119384765625) * ((_667 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _1192 = _1191;
            }
            _1191 = _1192;
            _1194++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1332;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1325 = texture(texture5, pass_TEXCOORD1).xyz;
        _1332 = surfaceGlow.xyz * (_1325 * ((_1325 * ((_1325 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1332 = surfaceGlow.xyz;
    }
    vec3 _1336 = (_1191 + _1332) * exposure;
    vec3 _1409;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1409 = _1336;
            break;
        }
        vec3 _1344 = pass_TEXCOORD0 - viewPos;
        float _1346 = max(length(_1344), 0.001000000047497451305389404296875);
        float _1348 = dot(_1344, sunDirection) / _1346;
        float _1351 = airAhead * airAhead;
        float _1357 = inversesqrt(max((1.0 + _1351) - ((2.0 * airAhead) * _1348), 9.9999997473787516355514526367188e-05));
        float _1386 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1389 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1390 = _1389 - _1386;
        float _1404;
        if (abs(_1390) > 0.001000000047497451305389404296875)
        {
            _1404 = (exp(-_1386) - exp(-_1389)) / _1390;
        }
        else
        {
            _1404 = exp(-_1386);
        }
        _1409 = mix(((airEven * (1.0 + (_1348 * _1348))) + (airForward * ((((1.0 - _1351) * _1357) * _1357) * _1357))) + airAround, _1336, exp((-airHides) * (_1346 * _1404)));
        break;
    } while(false);
    vec3 _1447;
    if (isUnbounded != 0)
    {
        _1447 = _1409;
    }
    else
    {
        vec3 _1446;
        do
        {
            float _1422 = max(_1409.x, max(_1409.y, _1409.z));
            if (_1422 < 0.7599999904632568359375)
            {
                _1446 = _1409;
                break;
            }
            float _1428 = 1.0 - (0.0576000027358531951904296875 / (_1422 + (-0.519999980926513671875)));
            _1446 = mix(mix(vec3(_1428), (_1409 * _1428) / vec3(_1422), vec3(1.0 / ((0.1500000059604644775390625 * (_1422 - _1428)) + 1.0))), mix(_1409, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1409, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1409)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1447 = _1446;
    }
    bool _1452;
    vec3 _1470;
    do
    {
        _1452 = mistAhead.w <= 0.0;
        if (_1452)
        {
            _1470 = viewPos;
            break;
        }
        vec3 _1457 = pass_TEXCOORD0 - mistEye;
        _1470 = mistEye + (_1457 * min(1.0 / max(dot(_1457, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1542;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1542 = _1447;
            break;
        }
        vec3 _1478 = pass_TEXCOORD0 - _1470;
        float _1483 = sqrt(dot(_1478, _1478) * dot(sunDirection.xz, sunDirection.xz));
        float _1492;
        if (_1483 > 9.9999997473787516355514526367188e-05)
        {
            _1492 = clamp(dot(_1478.xz, sunDirection.xz) / _1483, 0.0, 1.0);
        }
        else
        {
            _1492 = 0.0;
        }
        float _1519 = max((_1470.y - fogFloor) * fogThinning, -4.0);
        float _1522 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1523 = _1522 - _1519;
        float _1537;
        if (abs(_1523) > 0.001000000047497451305389404296875)
        {
            _1537 = (exp(-_1519) - exp(-_1522)) / _1523;
        }
        else
        {
            _1537 = exp(-_1519);
        }
        _1542 = mix(mix(fogColor, fogSunColor, vec3(_1492)) + (fogGlow * pow(clamp(dot(normalize(_1478), sunDirection), 0.0, 1.0), 12.0)), _1447, vec3(exp(((-fogThickness) * length(_1478)) * _1537)));
        break;
    } while(false);
    vec3 _1676;
    do
    {
        if (_1452)
        {
            _1676 = _1542;
            break;
        }
        vec3 _1549 = pass_TEXCOORD0 - mistEye;
        float _1553 = dot(_1549, mistAhead.xyz);
        vec2 _1567 = vec2(0.5) + ((vec2(dot(_1549, mistAcross.xyz), dot(_1549, mistUpward.xyz)) * 0.5) / vec2(max(_1553, 9.9999997473787516355514526367188e-05)));
        float _1575 = sqrt(clamp(_1553 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1578 = floor(_1575 + (-0.5));
        float _1579 = (_1575 - 1.0) - _1578;
        float _1580 = _1578 - 1.0;
        vec4 _1605;
        do
        {
            if (_1580 < 0.0)
            {
                _1605 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1595 = mistTile.xy * 0.5;
            _1605 = textureLod(mistMap, (vec2(_1580 - mistTile.z * trunc(_1580 / mistTile.z), floor(_1580 / mistTile.z)) + clamp(_1567, _1595, vec2(1.0) - _1595)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1606 = 0.5 - _1579;
        float _1612 = min(_1578 + 1.0, mistUpward.w - 1.0);
        vec4 _1637;
        do
        {
            if (_1612 < 0.0)
            {
                _1637 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1627 = mistTile.xy * 0.5;
            _1637 = textureLod(mistMap, (vec2(_1612 - mistTile.z * trunc(_1612 / mistTile.z), floor(_1612 / mistTile.z)) + clamp(_1567, _1627, vec2(1.0) - _1627)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1638 = 0.5 + _1579;
        vec4 _1666;
        do
        {
            if (_1578 < 0.0)
            {
                _1666 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1656 = mistTile.xy * 0.5;
            _1666 = textureLod(mistMap, (vec2(_1578 - mistTile.z * trunc(_1578 / mistTile.z), floor(_1578 / mistTile.z)) + clamp(_1567, _1656, vec2(1.0) - _1656)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1671 = ((_1605 * ((0.5 * _1606) * _1606)) + (_1666 * (0.75 - (_1579 * _1579)))) + (_1637 * ((0.5 * _1638) * _1638));
        _1676 = (_1542 * _1671.w) + _1671.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1676, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
