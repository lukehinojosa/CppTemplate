// Made from lit_plain_mist_rooms_capsules.frag.hlsl by tools/build_shaders.py; edit that file instead. 2bbeb749a703f190
vec3 _225;

uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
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
uniform sampler2D texture3;
uniform sampler2D texture4;
uniform sampler2D texture2;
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
    vec4 _245 = texture(texture0, pass_TEXCOORD1);
    vec4 _250 = (_245 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _251 = _250.xyz;
    vec3 _256 = _251 * ((_251 * ((_251 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _261 = normalize(pass_TEXCOORD3);
    vec3 _265 = normalize(viewPos - pass_TEXCOORD0);
    float _278;
    if ((surfaceMaps & 1) != 0)
    {
        _278 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _278 = surfaceNumbers.x;
    }
    float _289;
    if ((surfaceMaps & 4) != 0)
    {
        _289 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _289 = surfaceNumbers.y;
    }
    float _299;
    if ((surfaceMaps & 8) != 0)
    {
        _299 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _299 = 1.0;
    }
    vec3 _351;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _314 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _315 = dFdx(pass_TEXCOORD1);
        vec2 _316 = dFdy(pass_TEXCOORD1);
        vec3 _317 = dFdx(pass_TEXCOORD0);
        vec3 _319 = cross(dFdy(pass_TEXCOORD0), _261);
        vec3 _320 = cross(_261, _317);
        vec3 _325 = (_319 * _315.x) + (_320 * _316.x);
        vec3 _330 = (_319 * _315.y) + (_320 * _316.y);
        float _339 = inversesqrt(max(max(dot(_325, _325), dot(_330, _330)), 9.9999996826552253889678874634872e-21)) * ((dot(_317, _319) < 0.0) ? (-1.0) : 1.0);
        _351 = normalize((((_325 * _339) * _314.x) - ((_330 * _339) * _314.y)) + (_261 * _314.z));
    }
    else
    {
        _351 = _261;
    }
    float _352 = clamp(_289, 0.07999999821186065673828125, 1.0);
    vec3 _353 = dFdx(_351);
    vec3 _354 = dFdy(_351);
    float _359 = _352 * _352;
    float _365 = sqrt(sqrt(clamp((_359 * _359) + min(0.25 * (dot(_353, _353) + dot(_354, _354)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _367 = _256 * (1.0 - _278);
    vec3 _374 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _256, vec3(_278));
    vec3 _379 = normalize(sunDirection);
    float _380 = _365 * _365;
    float _381 = max(_380, 0.02999999932944774627685546875);
    vec3 _382 = _351 * _351;
    float _388 = _382.x;
    float _395 = _382.y;
    float _403 = _382.z;
    vec3 _406 = (((ambientCube[int(_351.x < 0.0)] * _388) + (ambientCube[(_351.y < 0.0) ? 3 : 2] * _395)) + (ambientCube[(_351.z < 0.0) ? 5 : 4] * _403)).xyz;
    float _454;
    vec3 _455;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _415 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _420 = _261 * _261;
        vec3 _448 = ((_415 * _415) * bakedRange) * clamp(_406 / max((((ambientCube[int(_261.x < 0.0)] * _420.x) + (ambientCube[(_261.y < 0.0) ? 3 : 2] * _420.y)) + (ambientCube[(_261.z < 0.0) ? 5 : 4] * _420.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _454 = clamp(dot(_448, vec3(0.333000004291534423828125)) / max(dot(_406, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _455 = _448;
    }
    else
    {
        _454 = 1.0;
        _455 = _406;
    }
    vec3 _461 = reflect(-_265, _351);
    vec4 _463 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _365) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _464 = _463.x;
    vec2 _474 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_464 * _464, exp2((-9.27999973297119140625) * max(dot(_351, _265), 0.001000000047497451305389404296875))) * _464) + _463.y)) + _463.zw;
    float _485;
    _485 = 0.0;
    float _486;
    int _488 = 0;
    for (;;)
    {
        bool _498;
        if (_488 < 16)
        {
            _498 = _488 < capsuleCount;
        }
        else
        {
            _498 = false;
        }
        if (_498)
        {
            vec3 _503 = capsuleBodies[_488].xyz - pass_TEXCOORD0;
            if (dot(_503, _503) > (capsuleBodies[_488].w * capsuleBodies[_488].w))
            {
                _486 = _485;
                int _489 = _488 + 1;
                _485 = _486;
                _488 = _489;
                continue;
            }
            int _513 = int(capsuleParts[_488].x);
            int _516 = int(capsuleParts[_488].y);
            float _518;
            _518 = _485;
            float _519;
            int _521 = _513;
            for (;;)
            {
                bool _530;
                if (_521 < (_513 + _516))
                {
                    _530 = _521 < 96;
                }
                else
                {
                    _530 = false;
                }
                if (_530)
                {
                    vec3 _540 = ((capsuleFrom[_521].xyz + capsuleTo[_521].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_540, _540) < (capsuleTo[_521].w * capsuleTo[_521].w))
                    {
                        vec3 _549 = capsuleFrom[_521].xyz - pass_TEXCOORD0;
                        vec3 _550 = capsuleTo[_521].xyz - pass_TEXCOORD0;
                        vec3 _551 = _550 - _549;
                        float _553 = max(dot(_551, _551), 9.9999999392252902907785028219223e-09);
                        float _556 = (-dot(_549, _551)) / _553;
                        vec3 _559 = _549 + (_551 * clamp(_556, 0.0, 1.0));
                        float _561 = max(length(_559), capsuleFrom[_521].w);
                        float _566 = inversesqrt(_553);
                        vec3 _567 = _551 * _566;
                        float _569 = max(length(_549), capsuleFrom[_521].w);
                        float _571 = max(length(_550), capsuleFrom[_521].w);
                        float _597 = capsuleTo[_521].w - ((0.5 * _553) * _566);
                        _519 = _518 + ((clamp((((dot(_351, _549) / _569) + (dot(_351, _550) / _571)) + ((2.0 * dot(_351, _559)) / _561)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _561) * _561) / max(_597 * _597, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_521].w * capsuleFrom[_521].w) / (_561 * _561)) + (((0.6366198062896728515625 * capsuleFrom[_521].w) / max(length(_549 + (_551 * _556)), capsuleFrom[_521].w)) * abs((dot(_550, _567) / _571) - (dot(_549, _567) / _569)))));
                    }
                    else
                    {
                        _519 = _518;
                    }
                    _518 = _519;
                    _521++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _486 = _518;
            int _489 = _488 + 1;
            _485 = _486;
            _488 = _489;
            continue;
        }
        else
        {
            break;
        }
    }
    float _611 = _299 * exp(-_485);
    vec3 _810;
    do
    {
        vec3 _757;
        bool _758;
        int _616 = 0;
        for (;;)
        {
            bool _627;
            if (_616 < 4)
            {
                _627 = _616 < roomCount;
            }
            else
            {
                _627 = false;
            }
            if (_627)
            {
                bool _643;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_616].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _643 = all(lessThan(pass_TEXCOORD0, roomHigh[_616].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _643 = false;
                }
                if (_643)
                {
                    float _650 = _461.x;
                    float _657;
                    if (_650 < 0.0)
                    {
                        _657 = min(_650, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _657 = max(_650, 9.9999997473787516355514526367188e-06);
                    }
                    float _658 = _461.y;
                    float _665;
                    if (_658 < 0.0)
                    {
                        _665 = min(_658, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _665 = max(_658, 9.9999997473787516355514526367188e-06);
                    }
                    float _666 = _461.z;
                    float _673;
                    if (_666 < 0.0)
                    {
                        _673 = min(_666, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _673 = max(_666, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _674 = vec3(_657, _665, _673);
                    vec3 _682 = max((roomLow[_616].xyz - pass_TEXCOORD0) / _674, (roomHigh[_616].xyz - pass_TEXCOORD0) / _674);
                    vec3 _695 = normalize((pass_TEXCOORD0 + (_674 * max(min(_682.x, min(_682.y, _682.z)), 0.0))) - roomPlace[_616].xyz);
                    float _699 = exp2(-floor((clamp((_365 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _705 = reflectionSize * _699;
                    vec3 _715 = _695 / vec3((abs(_695.x) + abs(_695.y)) + abs(_695.z));
                    vec2 _733;
                    if (_715.y >= 0.0)
                    {
                        _733 = _715.xz;
                    }
                    else
                    {
                        _733 = (vec2(1.0) - abs(_715.zx)) * vec2((_715.x < 0.0) ? (-1.0) : 1.0, (_715.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _757 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _699), float(_616)) + ((((((_733 * 0.5) + vec2(0.5)) * (_705 - 2.0)) + vec2(1.0)) / vec2(_705)) * _699)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _454, clamp(_365 * 2.0, 0.0, 1.0));
                    _758 = true;
                    break;
                }
                _616++;
                continue;
            }
            else
            {
                _757 = _225;
                _758 = false;
                break;
            }
        }
        if (_758)
        {
            _810 = _757;
            break;
        }
        vec3 _808;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _767 = _461 * _461;
                _808 = (((ambientCube[int(_461.x < 0.0)] * _767.x) + (ambientCube[(_461.y < 0.0) ? 3 : 2] * _767.y)) + (ambientCube[(_461.z < 0.0) ? 5 : 4] * _767.z)).xyz;
                break;
            }
            float _796 = _461.y;
            _808 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_796, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _380, 0.0199999995529651641845703125 + _380, _796)));
            break;
        } while(false);
        _810 = _808 * _454;
        break;
    } while(false);
    vec3 _813 = (((_455 * (1.0 + surfaceMoreSky)) * _367) + (_810 * ((_374 * _474.x) + vec3(_474.y * clamp(50.0 * _374.y, 0.0, 1.0))))) * _611;
    vec3 _845;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _819 = -_351;
        _845 = _813 + ((((((ambientCube[int(_819.x < 0.0)] * _388) + (ambientCube[(_819.y < 0.0) ? 3 : 2] * _395)) + (ambientCube[(_819.z < 0.0) ? 5 : 4] * _403)).xyz * surfaceGlow.w) * _367) * _611);
    }
    else
    {
        _845 = _813;
    }
    vec3 _1336;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _860;
        int _864;
        float _1091;
        do
        {
            _860 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _861 = dFdx(_860);
            vec3 _862 = dFdy(_860);
            _864 = shadowsEnabled;
            if (_864 == 0)
            {
                _1091 = 0.0;
                break;
            }
            float _868 = dot(_261, _379);
            if (_868 <= 0.0)
            {
                _1091 = 1.0;
                break;
            }
            if (_860.z > 1.0)
            {
                _1091 = 0.0;
                break;
            }
            float _879 = 1.0 - (32.0 * shadowTexel);
            vec2 _883 = _860.xy - vec2(0.5);
            vec2 _888 = abs((_883 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _892 = max(_888.x, _888.y) * 2.0;
            bool _899;
            if (_892 >= _879)
            {
                _899 = shadowCount > 1;
            }
            else
            {
                _899 = false;
            }
            int _900 = int(_899);
            bool _901 = false;
            bool _902 = true;
            float _918;
            if (!_899)
            {
                _918 = _892;
            }
            else
            {
                vec2 _913 = abs((_883 * shadowAreas[1].x) + shadowAreas[1].yz);
                _918 = max(_913.x, _913.y) * 2.0;
            }
            if (_918 >= _879)
            {
                _1091 = 0.0;
                break;
            }
            float _927 = _861.x;
            float _928 = _862.y;
            float _930 = _861.y;
            float _931 = _862.x;
            float _934 = _861.z;
            float _936 = _862.z;
            vec3 _966 = vec3(_861.xy * shadowAreas[_900].x, _934);
            vec3 _971 = vec3(_862.xy * shadowAreas[_900].x, _936);
            int _974 = 0;
            int _975 = 0;
            float _981 = shadowTexel * 0.75;
            float _982 = _860.z - ((shadowTexelDepth / shadowAreas[_900].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_868 * _868, 1.0)) / _868, ((length(vec2((_934 * _928) - (_930 * _936), (_927 * _936) - (_934 * _931))) / max(abs((_927 * _928) - (_930 * _931)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _988 = abs(_966.xy) + abs(_971.xy);
            float _992 = max(max(_988.x, _988.y), 1.0000000116860974230803549289703e-07);
            float _995 = min(1.0, (10.0 * shadowTexel) / _992);
            float _996 = 0.560000002384185791015625 * _995;
            vec3 _997 = _966 * _996;
            float _998 = 0.189999997615814208984375 * _995;
            vec3 _999 = _966 * _998;
            vec3 _1000 = _971 * _996;
            vec3 _1001 = _971 * _998;
            float _1003 = shadowTexel * (-0.75);
            vec3 _1005 = (_999 + _1000) + vec3(_1003, _1003, 0.0);
            vec2 _1009 = vec2(float(_900 - 2 * (_900 / 2)), 0.0) + vec3(((_883 * shadowAreas[_900].x) + vec2(0.5)) + shadowAreas[_900].yz, _982).xy;
            vec3 _1022 = (_997 - _1001) + vec3(_981, _1003, 0.0);
            vec3 _1036 = (_1001 - _997) + vec3(_1003, _981, 0.0);
            vec3 _1050 = (vec3(_981, _981, 0.0) - _999) - _1000;
            float _1063 = 2.5 * shadowTexel;
            float _1074 = clamp(((((((textureLod(shadowMap, vec3((_1009 + _1005.xy) * shadowSpace, _982 + min(_1005.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1009 + _1022.xy) * shadowSpace, _982 + min(_1022.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1009 + _1036.xy) * shadowSpace, _982 + min(_1036.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1009 + _1050.xy) * shadowSpace, _982 + min(_1050.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1063 / clamp(1.5 * _992, shadowTexel * 0.3125, _1063), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1075 = 2;
            int _1076 = 1;
            float _1090;
            if ((_899 ? 2 : 1) < shadowCount)
            {
                _1090 = 1.0 - _1074;
            }
            else
            {
                _1090 = (1.0 - _1074) * clamp((_879 - _918) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1091 = _1090;
            break;
        } while(false);
        float _1092 = 1.0 - _1091;
        bool _1099;
        if (_864 != 0)
        {
            _1099 = shadowCount == 0;
        }
        else
        {
            _1099 = true;
        }
        bool _1105;
        if (!_1099)
        {
            _1105 = _860.z > 1.0;
        }
        else
        {
            _1105 = true;
        }
        bool _1130;
        if (!_1105)
        {
            int _1111 = shadowCount - 1;
            vec2 _1120 = abs(((_860.xy - vec2(0.5)) * shadowAreas[_1111].x) + shadowAreas[_1111].yz);
            _1130 = (max(_1120.x, _1120.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1130 = true;
        }
        float _1254;
        if (_1130)
        {
            float _1136 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1138;
            _1138 = 1.0;
            float _1139;
            int _1141 = 0;
            for (;;)
            {
                bool _1151;
                if (_1141 < 16)
                {
                    _1151 = _1141 < capsuleCount;
                }
                else
                {
                    _1151 = false;
                }
                if (_1151)
                {
                    vec3 _1156 = capsuleBodies[_1141].xyz - pass_TEXCOORD0;
                    vec3 _1160 = _1156 - (_379 * clamp(dot(_1156, _379), 0.0, 10000.0));
                    if (dot(_1160, _1160) > (capsuleParts[_1141].z * capsuleParts[_1141].z))
                    {
                        _1139 = _1138;
                        int _1142 = _1141 + 1;
                        _1138 = _1139;
                        _1141 = _1142;
                        continue;
                    }
                    int _1170 = int(capsuleParts[_1141].x);
                    int _1173 = int(capsuleParts[_1141].y);
                    float _1175;
                    _1175 = _1138;
                    float _1176;
                    int _1178 = _1170;
                    for (;;)
                    {
                        bool _1187;
                        if (_1178 < (_1170 + _1173))
                        {
                            _1187 = _1178 < 96;
                        }
                        else
                        {
                            _1187 = false;
                        }
                        if (_1187)
                        {
                            float _1252;
                            do
                            {
                                vec3 _1195 = capsuleFrom[_1178].xyz - pass_TEXCOORD0;
                                vec3 _1199 = capsuleTo[_1178].xyz - capsuleFrom[_1178].xyz;
                                float _1201 = max(dot(_1199, _1199), 9.9999999392252902907785028219223e-09);
                                float _1202 = dot(_379, _1199);
                                float _1204 = dot(_1199, _1195);
                                float _1206 = _1201 - (_1202 * _1202);
                                vec3 _1211 = _1195 + (_1199 * clamp((-_1204) / _1201, 0.0, 1.0));
                                if (dot(_1211, _1211) < ((2.25 * capsuleFrom[_1178].w) * capsuleFrom[_1178].w))
                                {
                                    _1252 = 1.0;
                                    break;
                                }
                                float _1227;
                                if (_1206 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1227 = clamp(((dot(_379, _1195) * _1201) - (_1202 * _1204)) / _1206, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1227 = 0.0;
                                }
                                vec3 _1233 = _1195 + (_1199 * clamp(((_1202 * _1227) - _1204) / _1201, 0.0, 1.0));
                                float _1235 = clamp(dot(_379, _1233), 0.0, 10000.0);
                                float _1236 = max(_1235, capsuleFrom[_1178].w);
                                float _1240 = length(_1233 - (_379 * _1235)) / _1236;
                                float _1241 = capsuleFrom[_1178].w / _1236;
                                _1252 = 1.0 - clamp((min(_1240 + _1241, _1136) - max(_1240 - _1241, -_1136)) / (2.0 * _1136), 0.0, 1.0);
                                break;
                            } while(false);
                            _1176 = _1175 * _1252;
                            _1175 = _1176;
                            _1178++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1139 = _1175;
                    int _1142 = _1141 + 1;
                    _1138 = _1139;
                    _1141 = _1142;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1254 = _1092 * _1138;
        }
        else
        {
            _1254 = _1092;
        }
        float _1255 = dot(_351, _379);
        vec3 _1258 = normalize(_379 + _265);
        vec3 _1259 = cross(_351, _1258);
        float _1261 = clamp(dot(_379, _1258), 0.0, 1.0);
        float _1264 = clamp(dot(_351, _1258), 0.0, 1.0) * _381;
        float _1268 = _381 / (dot(_1259, _1259) + (_1264 * _1264));
        float _1332;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1332 = 1.0;
                break;
            }
            vec2 _1309 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1311 = abs(_1309 - vec2(0.5));
            _1332 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1309, 0.0).x, clamp((0.5 - max(_1311.x, _1311.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1336 = _845 + ((((sunColor * clamp(_1255, 0.0, 1.0)) * (_367 + (_374 * min((_1268 * _1268) / (max(_1261 * _1261, 0.100000001490116119384765625) * ((_381 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _367) * (surfaceGlow.w * clamp(-_1255, 0.0, 1.0)))) * (_1254 * _1332));
    }
    else
    {
        _1336 = _845;
    }
    vec3 _1338;
    _1338 = _1336;
    vec3 _1339;
    int _1341 = 0;
    for (;;)
    {
        bool _1351;
        if (_1341 < 32)
        {
            _1351 = _1341 < lightCount;
        }
        else
        {
            _1351 = false;
        }
        if (_1351)
        {
            vec3 _1356 = lightPlace[_1341].xyz - pass_TEXCOORD0;
            float _1357 = dot(_1356, _1356);
            float _1360 = lightPlace[_1341].w * lightPlace[_1341].w;
            if (_1357 < _1360)
            {
                int _1372 = int(lightColor[_1341].w) & 3;
                vec3 _1385;
                if (_1372 >= 2)
                {
                    _1385 = _1356 + (lightSide[_1341].xyz * clamp((-dot(_1356, lightSide[_1341].xyz)) / max(dot(lightSide[_1341].xyz, lightSide[_1341].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1385 = _1356;
                }
                float _1386 = dot(_1385, _1385);
                vec3 _1389 = _1385 * inversesqrt(max(_1386, 9.9999999747524270787835121154785e-07));
                float _1390 = _1357 / _1360;
                float _1393 = clamp(1.0 - (_1390 * _1390), 0.0, 1.0);
                float _1399 = (_1393 * _1393) / max(_1386, max(lightAim[_1341].w * lightAim[_1341].w, 0.00999999977648258209228515625));
                float _1423;
                if (_1372 == 1)
                {
                    float _1411 = clamp((dot(-_1389, lightAim[_1341].xyz) - lightSide[_1341].x) * lightSide[_1341].y, 0.0, 1.0);
                    _1423 = _1399 * (_1411 * _1411);
                }
                else
                {
                    float _1422;
                    if (_1372 == 2)
                    {
                        _1422 = _1399 * clamp(-dot(_1389, lightAim[_1341].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1422 = _1399;
                    }
                    _1423 = _1422;
                }
                bvec3 _1432 = bvec3((int(lightColor[_1341].w) & 64) != 0);
                vec3 _1437 = normalize(_1389 + _265);
                vec3 _1438 = cross(_351, _1437);
                float _1440 = clamp(dot(_1389, _1437), 0.0, 1.0);
                float _1443 = clamp(dot(_351, _1437), 0.0, 1.0) * _381;
                float _1447 = _381 / (dot(_1438, _1438) + (_1443 * _1443));
                vec3 _1459 = (min(lightColor[_1341].xyz * _1423, vec3(1000.0)) * clamp(dot(_351, _1389), 0.0, 1.0)) * (vec3(_1432.x ? vec3(0.0).x : _367.x, _1432.y ? vec3(0.0).y : _367.y, _1432.z ? vec3(0.0).z : _367.z) + (_374 * min((_1447 * _1447) / (max(_1440 * _1440, 0.100000001490116119384765625) * ((_381 * 4.0) + 2.0)), 64.0)));
                bool _1465;
                if (lightColor[_1341].w >= 128.0)
                {
                    _1465 = any(greaterThan(_1459, vec3(0.0)));
                }
                else
                {
                    _1465 = false;
                }
                vec3 _1594;
                if (_1465)
                {
                    float _1469 = max(length(_1356), 0.001000000047497451305389404296875);
                    vec3 _1471 = _1356 / vec3(_1469);
                    float _1476 = max(max(lightAim[_1341].w, 0.0199999995529651641845703125) / _1469, 0.00200000009499490261077880859375);
                    float _1478;
                    _1478 = 1.0;
                    float _1479;
                    int _1481 = 0;
                    for (;;)
                    {
                        bool _1491;
                        if (_1481 < 16)
                        {
                            _1491 = _1481 < capsuleCount;
                        }
                        else
                        {
                            _1491 = false;
                        }
                        if (_1491)
                        {
                            vec3 _1496 = capsuleBodies[_1481].xyz - pass_TEXCOORD0;
                            vec3 _1500 = _1496 - (_1471 * clamp(dot(_1496, _1471), 0.0, _1469));
                            if (dot(_1500, _1500) > (capsuleParts[_1481].z * capsuleParts[_1481].z))
                            {
                                _1479 = _1478;
                                int _1482 = _1481 + 1;
                                _1478 = _1479;
                                _1481 = _1482;
                                continue;
                            }
                            int _1510 = int(capsuleParts[_1481].x);
                            int _1513 = int(capsuleParts[_1481].y);
                            float _1515;
                            _1515 = _1478;
                            float _1516;
                            int _1518 = _1510;
                            for (;;)
                            {
                                bool _1527;
                                if (_1518 < (_1510 + _1513))
                                {
                                    _1527 = _1518 < 96;
                                }
                                else
                                {
                                    _1527 = false;
                                }
                                if (_1527)
                                {
                                    float _1592;
                                    do
                                    {
                                        vec3 _1535 = capsuleFrom[_1518].xyz - pass_TEXCOORD0;
                                        vec3 _1539 = capsuleTo[_1518].xyz - capsuleFrom[_1518].xyz;
                                        float _1541 = max(dot(_1539, _1539), 9.9999999392252902907785028219223e-09);
                                        float _1542 = dot(_1471, _1539);
                                        float _1544 = dot(_1539, _1535);
                                        float _1546 = _1541 - (_1542 * _1542);
                                        vec3 _1551 = _1535 + (_1539 * clamp((-_1544) / _1541, 0.0, 1.0));
                                        if (dot(_1551, _1551) < ((2.25 * capsuleFrom[_1518].w) * capsuleFrom[_1518].w))
                                        {
                                            _1592 = 1.0;
                                            break;
                                        }
                                        float _1567;
                                        if (_1546 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1567 = clamp(((dot(_1471, _1535) * _1541) - (_1542 * _1544)) / _1546, 0.0, _1469);
                                        }
                                        else
                                        {
                                            _1567 = 0.0;
                                        }
                                        vec3 _1573 = _1535 + (_1539 * clamp(((_1542 * _1567) - _1544) / _1541, 0.0, 1.0));
                                        float _1575 = clamp(dot(_1471, _1573), 0.0, _1469);
                                        float _1576 = max(_1575, capsuleFrom[_1518].w);
                                        float _1580 = length(_1573 - (_1471 * _1575)) / _1576;
                                        float _1581 = capsuleFrom[_1518].w / _1576;
                                        _1592 = 1.0 - clamp((min(_1580 + _1581, _1476) - max(_1580 - _1581, -_1476)) / (2.0 * _1476), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1516 = _1515 * _1592;
                                    _1515 = _1516;
                                    _1518++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1479 = _1515;
                            int _1482 = _1481 + 1;
                            _1478 = _1479;
                            _1481 = _1482;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1594 = _1459 * _1478;
                }
                else
                {
                    _1594 = _1459;
                }
                _1339 = _1338 + _1594;
            }
            else
            {
                _1339 = _1338;
            }
            _1338 = _1339;
            _1341++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1614;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1607 = texture(texture5, pass_TEXCOORD1).xyz;
        _1614 = surfaceGlow.xyz * (_1607 * ((_1607 * ((_1607 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1614 = surfaceGlow.xyz;
    }
    vec3 _1618 = (_1338 + _1614) * exposure;
    vec3 _1691;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1691 = _1618;
            break;
        }
        vec3 _1626 = pass_TEXCOORD0 - viewPos;
        float _1628 = max(length(_1626), 0.001000000047497451305389404296875);
        float _1630 = dot(_1626, sunDirection) / _1628;
        float _1633 = airAhead * airAhead;
        float _1639 = inversesqrt(max((1.0 + _1633) - ((2.0 * airAhead) * _1630), 9.9999997473787516355514526367188e-05));
        float _1668 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1671 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1672 = _1671 - _1668;
        float _1686;
        if (abs(_1672) > 0.001000000047497451305389404296875)
        {
            _1686 = (exp(-_1668) - exp(-_1671)) / _1672;
        }
        else
        {
            _1686 = exp(-_1668);
        }
        _1691 = mix(((airEven * (1.0 + (_1630 * _1630))) + (airForward * ((((1.0 - _1633) * _1639) * _1639) * _1639))) + airAround, _1618, exp((-airHides) * (_1628 * _1686)));
        break;
    } while(false);
    vec3 _1729;
    if (isUnbounded != 0)
    {
        _1729 = _1691;
    }
    else
    {
        vec3 _1728;
        do
        {
            float _1704 = max(_1691.x, max(_1691.y, _1691.z));
            if (_1704 < 0.7599999904632568359375)
            {
                _1728 = _1691;
                break;
            }
            float _1710 = 1.0 - (0.0576000027358531951904296875 / (_1704 + (-0.519999980926513671875)));
            _1728 = mix(mix(vec3(_1710), (_1691 * _1710) / vec3(_1704), vec3(1.0 / ((0.1500000059604644775390625 * (_1704 - _1710)) + 1.0))), mix(_1691, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1691, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1691)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1729 = _1728;
    }
    bool _1734;
    vec3 _1752;
    do
    {
        _1734 = mistAhead.w <= 0.0;
        if (_1734)
        {
            _1752 = viewPos;
            break;
        }
        vec3 _1739 = pass_TEXCOORD0 - mistEye;
        _1752 = mistEye + (_1739 * min(1.0 / max(dot(_1739, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1824;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1824 = _1729;
            break;
        }
        vec3 _1760 = pass_TEXCOORD0 - _1752;
        float _1765 = sqrt(dot(_1760, _1760) * dot(sunDirection.xz, sunDirection.xz));
        float _1774;
        if (_1765 > 9.9999997473787516355514526367188e-05)
        {
            _1774 = clamp(dot(_1760.xz, sunDirection.xz) / _1765, 0.0, 1.0);
        }
        else
        {
            _1774 = 0.0;
        }
        float _1801 = max((_1752.y - fogFloor) * fogThinning, -4.0);
        float _1804 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1805 = _1804 - _1801;
        float _1819;
        if (abs(_1805) > 0.001000000047497451305389404296875)
        {
            _1819 = (exp(-_1801) - exp(-_1804)) / _1805;
        }
        else
        {
            _1819 = exp(-_1801);
        }
        _1824 = mix(mix(fogColor, fogSunColor, vec3(_1774)) + (fogGlow * pow(clamp(dot(normalize(_1760), sunDirection), 0.0, 1.0), 12.0)), _1729, vec3(exp(((-fogThickness) * length(_1760)) * _1819)));
        break;
    } while(false);
    vec3 _1958;
    do
    {
        if (_1734)
        {
            _1958 = _1824;
            break;
        }
        vec3 _1831 = pass_TEXCOORD0 - mistEye;
        float _1835 = dot(_1831, mistAhead.xyz);
        vec2 _1849 = vec2(0.5) + ((vec2(dot(_1831, mistAcross.xyz), dot(_1831, mistUpward.xyz)) * 0.5) / vec2(max(_1835, 9.9999997473787516355514526367188e-05)));
        float _1857 = sqrt(clamp(_1835 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1860 = floor(_1857 + (-0.5));
        float _1861 = (_1857 - 1.0) - _1860;
        float _1862 = _1860 - 1.0;
        vec4 _1887;
        do
        {
            if (_1862 < 0.0)
            {
                _1887 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1877 = mistTile.xy * 0.5;
            _1887 = textureLod(mistMap, (vec2(_1862 - mistTile.z * trunc(_1862 / mistTile.z), floor(_1862 / mistTile.z)) + clamp(_1849, _1877, vec2(1.0) - _1877)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1888 = 0.5 - _1861;
        float _1894 = min(_1860 + 1.0, mistUpward.w - 1.0);
        vec4 _1919;
        do
        {
            if (_1894 < 0.0)
            {
                _1919 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1909 = mistTile.xy * 0.5;
            _1919 = textureLod(mistMap, (vec2(_1894 - mistTile.z * trunc(_1894 / mistTile.z), floor(_1894 / mistTile.z)) + clamp(_1849, _1909, vec2(1.0) - _1909)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1920 = 0.5 + _1861;
        vec4 _1948;
        do
        {
            if (_1860 < 0.0)
            {
                _1948 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1938 = mistTile.xy * 0.5;
            _1948 = textureLod(mistMap, (vec2(_1860 - mistTile.z * trunc(_1860 / mistTile.z), floor(_1860 / mistTile.z)) + clamp(_1849, _1938, vec2(1.0) - _1938)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1953 = ((_1887 * ((0.5 * _1888) * _1888)) + (_1948 * (0.75 - (_1861 * _1861)))) + (_1919 * ((0.5 * _1920) * _1920));
        _1958 = (_1824 * _1953.w) + _1953.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1958, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _250.w);
}
