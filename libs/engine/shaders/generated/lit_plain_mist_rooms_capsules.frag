// Made from lit_plain_mist_rooms_capsules.frag.hlsl by tools/build_shaders.py; edit that file instead. 66e534730197e0aa
vec3 _224;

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
INSIDE in vec4 pass_TEXCOORD2;
INSIDE in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _244 = texture(texture0, pass_TEXCOORD1);
    vec4 _249 = (_244 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _250 = _249.xyz;
    vec3 _255 = _250 * ((_250 * ((_250 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _260 = normalize(pass_TEXCOORD3);
    vec3 _264 = normalize(viewPos - pass_TEXCOORD0);
    float _277;
    if ((surfaceMaps & 1) != 0)
    {
        _277 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _277 = surfaceNumbers.x;
    }
    float _288;
    if ((surfaceMaps & 4) != 0)
    {
        _288 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _288 = surfaceNumbers.y;
    }
    float _298;
    if ((surfaceMaps & 8) != 0)
    {
        _298 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _298 = 1.0;
    }
    vec3 _350;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _313 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _314 = dFdx(pass_TEXCOORD0);
        vec2 _316 = dFdx(pass_TEXCOORD1);
        vec2 _317 = dFdy(pass_TEXCOORD1);
        vec3 _318 = cross(dFdy(pass_TEXCOORD0), _260);
        vec3 _319 = cross(_260, _314);
        vec3 _324 = (_318 * _316.x) + (_319 * _317.x);
        vec3 _329 = (_318 * _316.y) + (_319 * _317.y);
        float _338 = inversesqrt(max(max(dot(_324, _324), dot(_329, _329)), 9.9999996826552253889678874634872e-21)) * ((dot(_314, _318) < 0.0) ? (-1.0) : 1.0);
        _350 = normalize((((_324 * _338) * _313.x) - ((_329 * _338) * _313.y)) + (_260 * _313.z));
    }
    else
    {
        _350 = _260;
    }
    float _351 = clamp(_288, 0.07999999821186065673828125, 1.0);
    vec3 _352 = dFdx(_350);
    vec3 _353 = dFdy(_350);
    float _358 = _351 * _351;
    float _364 = sqrt(sqrt(clamp((_358 * _358) + min(0.25 * (dot(_352, _352) + dot(_353, _353)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _366 = _255 * (1.0 - _277);
    vec3 _368 = mix(vec3(0.039999999105930328369140625), _255, vec3(_277));
    vec3 _373 = normalize(sunDirection);
    float _374 = _364 * _364;
    float _375 = max(_374, 0.02999999932944774627685546875);
    vec3 _376 = _350 * _350;
    vec3 _400 = (((ambientCube[int(_350.x < 0.0)] * _376.x) + (ambientCube[(_350.y < 0.0) ? 3 : 2] * _376.y)) + (ambientCube[(_350.z < 0.0) ? 5 : 4] * _376.z)).xyz;
    float _448;
    vec3 _449;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _409 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _414 = _260 * _260;
        vec3 _442 = ((_409 * _409) * bakedRange) * clamp(_400 / max((((ambientCube[int(_260.x < 0.0)] * _414.x) + (ambientCube[(_260.y < 0.0) ? 3 : 2] * _414.y)) + (ambientCube[(_260.z < 0.0) ? 5 : 4] * _414.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _448 = clamp(dot(_442, vec3(0.333000004291534423828125)) / max(dot(_400, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _449 = _442;
    }
    else
    {
        _448 = 1.0;
        _449 = _400;
    }
    vec3 _451 = reflect(-_264, _350);
    vec4 _453 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _364) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _454 = _453.x;
    vec2 _464 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_454 * _454, exp2((-9.27999973297119140625) * max(dot(_350, _264), 0.001000000047497451305389404296875))) * _454) + _453.y)) + _453.zw;
    float _475;
    _475 = 0.0;
    float _476;
    int _478 = 0;
    for (;;)
    {
        bool _488;
        if (_478 < 16)
        {
            _488 = _478 < capsuleCount;
        }
        else
        {
            _488 = false;
        }
        if (_488)
        {
            vec3 _493 = capsuleBodies[_478].xyz - pass_TEXCOORD0;
            if (dot(_493, _493) > (capsuleBodies[_478].w * capsuleBodies[_478].w))
            {
                _476 = _475;
                int _479 = _478 + 1;
                _475 = _476;
                _478 = _479;
                continue;
            }
            int _503 = int(capsuleParts[_478].x);
            int _506 = int(capsuleParts[_478].y);
            float _508;
            _508 = _475;
            float _509;
            int _511 = _503;
            for (;;)
            {
                bool _520;
                if (_511 < (_503 + _506))
                {
                    _520 = _511 < 96;
                }
                else
                {
                    _520 = false;
                }
                if (_520)
                {
                    vec3 _530 = ((capsuleFrom[_511].xyz + capsuleTo[_511].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_530, _530) < (capsuleTo[_511].w * capsuleTo[_511].w))
                    {
                        vec3 _539 = capsuleFrom[_511].xyz - pass_TEXCOORD0;
                        vec3 _540 = capsuleTo[_511].xyz - pass_TEXCOORD0;
                        vec3 _541 = _540 - _539;
                        float _543 = max(dot(_541, _541), 9.9999999392252902907785028219223e-09);
                        float _546 = (-dot(_539, _541)) / _543;
                        vec3 _549 = _539 + (_541 * clamp(_546, 0.0, 1.0));
                        float _551 = max(length(_549), capsuleFrom[_511].w);
                        float _556 = inversesqrt(_543);
                        vec3 _557 = _541 * _556;
                        float _559 = max(length(_539), capsuleFrom[_511].w);
                        float _561 = max(length(_540), capsuleFrom[_511].w);
                        float _587 = capsuleTo[_511].w - ((0.5 * _543) * _556);
                        _509 = _508 + ((clamp((((dot(_350, _539) / _559) + (dot(_350, _540) / _561)) + ((2.0 * dot(_350, _549)) / _551)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _551) * _551) / max(_587 * _587, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_511].w * capsuleFrom[_511].w) / (_551 * _551)) + (((0.6366198062896728515625 * capsuleFrom[_511].w) / max(length(_539 + (_541 * _546)), capsuleFrom[_511].w)) * abs((dot(_540, _557) / _561) - (dot(_539, _557) / _559)))));
                    }
                    else
                    {
                        _509 = _508;
                    }
                    _508 = _509;
                    _511++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _476 = _508;
            int _479 = _478 + 1;
            _475 = _476;
            _478 = _479;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _800;
    do
    {
        vec3 _747;
        bool _748;
        int _606 = 0;
        for (;;)
        {
            bool _617;
            if (_606 < 4)
            {
                _617 = _606 < roomCount;
            }
            else
            {
                _617 = false;
            }
            if (_617)
            {
                bool _633;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_606].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _633 = all(lessThan(pass_TEXCOORD0, roomHigh[_606].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _633 = false;
                }
                if (_633)
                {
                    float _640 = _451.x;
                    float _647;
                    if (_640 < 0.0)
                    {
                        _647 = min(_640, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _647 = max(_640, 9.9999997473787516355514526367188e-06);
                    }
                    float _648 = _451.y;
                    float _655;
                    if (_648 < 0.0)
                    {
                        _655 = min(_648, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _655 = max(_648, 9.9999997473787516355514526367188e-06);
                    }
                    float _656 = _451.z;
                    float _663;
                    if (_656 < 0.0)
                    {
                        _663 = min(_656, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _663 = max(_656, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _664 = vec3(_647, _655, _663);
                    vec3 _672 = max((roomLow[_606].xyz - pass_TEXCOORD0) / _664, (roomHigh[_606].xyz - pass_TEXCOORD0) / _664);
                    vec3 _685 = normalize((pass_TEXCOORD0 + (_664 * max(min(_672.x, min(_672.y, _672.z)), 0.0))) - roomPlace[_606].xyz);
                    float _689 = exp2(-floor((clamp((_364 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _695 = reflectionSize * _689;
                    vec3 _705 = _685 / vec3((abs(_685.x) + abs(_685.y)) + abs(_685.z));
                    vec2 _723;
                    if (_705.y >= 0.0)
                    {
                        _723 = _705.xz;
                    }
                    else
                    {
                        _723 = (vec2(1.0) - abs(_705.zx)) * vec2((_705.x < 0.0) ? (-1.0) : 1.0, (_705.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _747 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _689), float(_606)) + ((((((_723 * 0.5) + vec2(0.5)) * (_695 - 2.0)) + vec2(1.0)) / vec2(_695)) * _689)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _448, clamp(_364 * 2.0, 0.0, 1.0));
                    _748 = true;
                    break;
                }
                _606++;
                continue;
            }
            else
            {
                _747 = _224;
                _748 = false;
                break;
            }
        }
        if (_748)
        {
            _800 = _747;
            break;
        }
        vec3 _798;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _757 = _451 * _451;
                _798 = (((ambientCube[int(_451.x < 0.0)] * _757.x) + (ambientCube[(_451.y < 0.0) ? 3 : 2] * _757.y)) + (ambientCube[(_451.z < 0.0) ? 5 : 4] * _757.z)).xyz;
                break;
            }
            float _786 = _451.y;
            _798 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_786, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _374, 0.0199999995529651641845703125 + _374, _786)));
            break;
        } while(false);
        _800 = _798 * _448;
        break;
    } while(false);
    vec3 _803 = ((_449 * _366) + (_800 * ((_368 * _464.x) + vec3(_464.y * clamp(50.0 * _368.y, 0.0, 1.0))))) * (_298 * exp(-_475));
    vec3 _1288;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _818;
        int _822;
        float _1049;
        do
        {
            _818 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _819 = dFdx(_818);
            vec3 _820 = dFdy(_818);
            _822 = shadowsEnabled;
            if (_822 == 0)
            {
                _1049 = 0.0;
                break;
            }
            float _826 = dot(_260, _373);
            if (_826 <= 0.0)
            {
                _1049 = 1.0;
                break;
            }
            if (_818.z > 1.0)
            {
                _1049 = 0.0;
                break;
            }
            float _837 = 1.0 - (32.0 * shadowTexel);
            vec2 _841 = _818.xy - vec2(0.5);
            vec2 _846 = abs((_841 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _850 = max(_846.x, _846.y) * 2.0;
            bool _857;
            if (_850 >= _837)
            {
                _857 = shadowCount > 1;
            }
            else
            {
                _857 = false;
            }
            int _858 = int(_857);
            bool _859 = false;
            bool _860 = true;
            float _876;
            if (!_857)
            {
                _876 = _850;
            }
            else
            {
                vec2 _871 = abs((_841 * shadowAreas[1].x) + shadowAreas[1].yz);
                _876 = max(_871.x, _871.y) * 2.0;
            }
            if (_876 >= _837)
            {
                _1049 = 0.0;
                break;
            }
            float _885 = _819.x;
            float _886 = _820.y;
            float _888 = _819.y;
            float _889 = _820.x;
            float _892 = _819.z;
            float _894 = _820.z;
            vec3 _924 = vec3(_819.xy * shadowAreas[_858].x, _892);
            vec3 _929 = vec3(_820.xy * shadowAreas[_858].x, _894);
            int _932 = 0;
            int _933 = 0;
            float _939 = shadowTexel * 0.75;
            float _940 = _818.z - ((shadowTexelDepth / shadowAreas[_858].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_826 * _826, 1.0)) / _826, ((length(vec2((_892 * _886) - (_888 * _894), (_885 * _894) - (_892 * _889))) / max(abs((_885 * _886) - (_888 * _889)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _946 = abs(_924.xy) + abs(_929.xy);
            float _950 = max(max(_946.x, _946.y), 1.0000000116860974230803549289703e-07);
            float _953 = min(1.0, (10.0 * shadowTexel) / _950);
            float _954 = 0.560000002384185791015625 * _953;
            vec3 _955 = _924 * _954;
            float _956 = 0.189999997615814208984375 * _953;
            vec3 _957 = _924 * _956;
            vec3 _958 = _929 * _954;
            vec3 _959 = _929 * _956;
            float _961 = shadowTexel * (-0.75);
            vec3 _963 = (_957 + _958) + vec3(_961, _961, 0.0);
            vec2 _967 = vec2(float(_858 - 2 * (_858 / 2)), 0.0) + vec3(((_841 * shadowAreas[_858].x) + vec2(0.5)) + shadowAreas[_858].yz, _940).xy;
            vec3 _980 = (_955 - _959) + vec3(_939, _961, 0.0);
            vec3 _994 = (_959 - _955) + vec3(_961, _939, 0.0);
            vec3 _1008 = (vec3(_939, _939, 0.0) - _957) - _958;
            float _1021 = 2.5 * shadowTexel;
            float _1032 = clamp(((((((textureLod(shadowMap, vec3((_967 + _963.xy) * shadowSpace, _940 + min(_963.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_967 + _980.xy) * shadowSpace, _940 + min(_980.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_967 + _994.xy) * shadowSpace, _940 + min(_994.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_967 + _1008.xy) * shadowSpace, _940 + min(_1008.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1021 / clamp(1.5 * _950, shadowTexel * 0.3125, _1021), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1033 = 2;
            int _1034 = 1;
            float _1048;
            if ((_857 ? 2 : 1) < shadowCount)
            {
                _1048 = 1.0 - _1032;
            }
            else
            {
                _1048 = (1.0 - _1032) * clamp((_837 - _876) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1049 = _1048;
            break;
        } while(false);
        float _1050 = 1.0 - _1049;
        bool _1057;
        if (_822 != 0)
        {
            _1057 = shadowCount == 0;
        }
        else
        {
            _1057 = true;
        }
        bool _1063;
        if (!_1057)
        {
            _1063 = _818.z > 1.0;
        }
        else
        {
            _1063 = true;
        }
        bool _1088;
        if (!_1063)
        {
            int _1069 = shadowCount - 1;
            vec2 _1078 = abs(((_818.xy - vec2(0.5)) * shadowAreas[_1069].x) + shadowAreas[_1069].yz);
            _1088 = (max(_1078.x, _1078.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1088 = true;
        }
        float _1212;
        if (_1088)
        {
            float _1094 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1096;
            _1096 = 1.0;
            float _1097;
            int _1099 = 0;
            for (;;)
            {
                bool _1109;
                if (_1099 < 16)
                {
                    _1109 = _1099 < capsuleCount;
                }
                else
                {
                    _1109 = false;
                }
                if (_1109)
                {
                    vec3 _1114 = capsuleBodies[_1099].xyz - pass_TEXCOORD0;
                    vec3 _1118 = _1114 - (_373 * clamp(dot(_1114, _373), 0.0, 10000.0));
                    if (dot(_1118, _1118) > (capsuleParts[_1099].z * capsuleParts[_1099].z))
                    {
                        _1097 = _1096;
                        int _1100 = _1099 + 1;
                        _1096 = _1097;
                        _1099 = _1100;
                        continue;
                    }
                    int _1128 = int(capsuleParts[_1099].x);
                    int _1131 = int(capsuleParts[_1099].y);
                    float _1133;
                    _1133 = _1096;
                    float _1134;
                    int _1136 = _1128;
                    for (;;)
                    {
                        bool _1145;
                        if (_1136 < (_1128 + _1131))
                        {
                            _1145 = _1136 < 96;
                        }
                        else
                        {
                            _1145 = false;
                        }
                        if (_1145)
                        {
                            float _1210;
                            do
                            {
                                vec3 _1153 = capsuleFrom[_1136].xyz - pass_TEXCOORD0;
                                vec3 _1157 = capsuleTo[_1136].xyz - capsuleFrom[_1136].xyz;
                                float _1159 = max(dot(_1157, _1157), 9.9999999392252902907785028219223e-09);
                                float _1160 = dot(_373, _1157);
                                float _1162 = dot(_1157, _1153);
                                float _1164 = _1159 - (_1160 * _1160);
                                vec3 _1169 = _1153 + (_1157 * clamp((-_1162) / _1159, 0.0, 1.0));
                                if (dot(_1169, _1169) < ((2.25 * capsuleFrom[_1136].w) * capsuleFrom[_1136].w))
                                {
                                    _1210 = 1.0;
                                    break;
                                }
                                float _1185;
                                if (_1164 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1185 = clamp(((dot(_373, _1153) * _1159) - (_1160 * _1162)) / _1164, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1185 = 0.0;
                                }
                                vec3 _1191 = _1153 + (_1157 * clamp(((_1160 * _1185) - _1162) / _1159, 0.0, 1.0));
                                float _1193 = clamp(dot(_373, _1191), 0.0, 10000.0);
                                float _1194 = max(_1193, capsuleFrom[_1136].w);
                                float _1198 = length(_1191 - (_373 * _1193)) / _1194;
                                float _1199 = capsuleFrom[_1136].w / _1194;
                                _1210 = 1.0 - clamp((min(_1198 + _1199, _1094) - max(_1198 - _1199, -_1094)) / (2.0 * _1094), 0.0, 1.0);
                                break;
                            } while(false);
                            _1134 = _1133 * _1210;
                            _1133 = _1134;
                            _1136++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1097 = _1133;
                    int _1100 = _1099 + 1;
                    _1096 = _1097;
                    _1099 = _1100;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1212 = _1050 * _1096;
        }
        else
        {
            _1212 = _1050;
        }
        vec3 _1216 = normalize(_373 + _264);
        vec3 _1217 = cross(_350, _1216);
        float _1219 = clamp(dot(_373, _1216), 0.0, 1.0);
        float _1222 = clamp(dot(_350, _1216), 0.0, 1.0) * _375;
        float _1226 = _375 / (dot(_1217, _1217) + (_1222 * _1222));
        float _1284;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1284 = 1.0;
                break;
            }
            vec2 _1261 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1263 = abs(_1261 - vec2(0.5));
            _1284 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1261, 0.0).x, clamp((0.5 - max(_1263.x, _1263.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1288 = _803 + (((sunColor * clamp(dot(_350, _373), 0.0, 1.0)) * (_366 + (_368 * min((_1226 * _1226) / (max(_1219 * _1219, 0.100000001490116119384765625) * ((_375 * 4.0) + 2.0)), 64.0)))) * (_1212 * _1284));
    }
    else
    {
        _1288 = _803;
    }
    vec3 _1290;
    _1290 = _1288;
    vec3 _1291;
    int _1293 = 0;
    for (;;)
    {
        bool _1303;
        if (_1293 < 32)
        {
            _1303 = _1293 < lightCount;
        }
        else
        {
            _1303 = false;
        }
        if (_1303)
        {
            vec3 _1308 = lightPlace[_1293].xyz - pass_TEXCOORD0;
            float _1309 = dot(_1308, _1308);
            float _1312 = lightPlace[_1293].w * lightPlace[_1293].w;
            if (_1309 < _1312)
            {
                int _1323 = int(lightColor[_1293].w);
                int _1324 = _1323 & 3;
                vec3 _1337;
                if (_1324 >= 2)
                {
                    _1337 = _1308 + (lightSide[_1293].xyz * clamp((-dot(_1308, lightSide[_1293].xyz)) / max(dot(lightSide[_1293].xyz, lightSide[_1293].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1337 = _1308;
                }
                float _1338 = dot(_1337, _1337);
                vec3 _1341 = _1337 * inversesqrt(max(_1338, 9.9999999747524270787835121154785e-07));
                float _1342 = _1309 / _1312;
                float _1345 = clamp(1.0 - (_1342 * _1342), 0.0, 1.0);
                float _1351 = (_1345 * _1345) / max(_1338, max(lightAim[_1293].w * lightAim[_1293].w, 0.00999999977648258209228515625));
                float _1375;
                if (_1324 == 1)
                {
                    float _1363 = clamp((dot(-_1341, lightAim[_1293].xyz) - lightSide[_1293].x) * lightSide[_1293].y, 0.0, 1.0);
                    _1375 = _1351 * (_1363 * _1363);
                }
                else
                {
                    float _1374;
                    if (_1324 == 2)
                    {
                        _1374 = _1351 * clamp(-dot(_1341, lightAim[_1293].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1374 = _1351;
                    }
                    _1375 = _1374;
                }
                bvec3 _1378 = bvec3((_1323 & 64) != 0);
                vec3 _1386 = normalize(_1341 + _264);
                vec3 _1387 = cross(_350, _1386);
                float _1389 = clamp(dot(_1341, _1386), 0.0, 1.0);
                float _1392 = clamp(dot(_350, _1386), 0.0, 1.0) * _375;
                float _1396 = _375 / (dot(_1387, _1387) + (_1392 * _1392));
                vec3 _1408 = (min(lightColor[_1293].xyz * _1375, vec3(1000.0)) * clamp(dot(_350, _1341), 0.0, 1.0)) * (vec3(_1378.x ? vec3(0.0).x : _366.x, _1378.y ? vec3(0.0).y : _366.y, _1378.z ? vec3(0.0).z : _366.z) + (_368 * min((_1396 * _1396) / (max(_1389 * _1389, 0.100000001490116119384765625) * ((_375 * 4.0) + 2.0)), 64.0)));
                bool _1416;
                if (lightColor[_1293].w >= 128.0)
                {
                    _1416 = any(greaterThan(_1408, vec3(0.0)));
                }
                else
                {
                    _1416 = false;
                }
                vec3 _1545;
                if (_1416)
                {
                    float _1420 = max(length(_1308), 0.001000000047497451305389404296875);
                    vec3 _1422 = _1308 / vec3(_1420);
                    float _1427 = max(max(lightAim[_1293].w, 0.0199999995529651641845703125) / _1420, 0.00200000009499490261077880859375);
                    float _1429;
                    _1429 = 1.0;
                    float _1430;
                    int _1432 = 0;
                    for (;;)
                    {
                        bool _1442;
                        if (_1432 < 16)
                        {
                            _1442 = _1432 < capsuleCount;
                        }
                        else
                        {
                            _1442 = false;
                        }
                        if (_1442)
                        {
                            vec3 _1447 = capsuleBodies[_1432].xyz - pass_TEXCOORD0;
                            vec3 _1451 = _1447 - (_1422 * clamp(dot(_1447, _1422), 0.0, _1420));
                            if (dot(_1451, _1451) > (capsuleParts[_1432].z * capsuleParts[_1432].z))
                            {
                                _1430 = _1429;
                                int _1433 = _1432 + 1;
                                _1429 = _1430;
                                _1432 = _1433;
                                continue;
                            }
                            int _1461 = int(capsuleParts[_1432].x);
                            int _1464 = int(capsuleParts[_1432].y);
                            float _1466;
                            _1466 = _1429;
                            float _1467;
                            int _1469 = _1461;
                            for (;;)
                            {
                                bool _1478;
                                if (_1469 < (_1461 + _1464))
                                {
                                    _1478 = _1469 < 96;
                                }
                                else
                                {
                                    _1478 = false;
                                }
                                if (_1478)
                                {
                                    float _1543;
                                    do
                                    {
                                        vec3 _1486 = capsuleFrom[_1469].xyz - pass_TEXCOORD0;
                                        vec3 _1490 = capsuleTo[_1469].xyz - capsuleFrom[_1469].xyz;
                                        float _1492 = max(dot(_1490, _1490), 9.9999999392252902907785028219223e-09);
                                        float _1493 = dot(_1422, _1490);
                                        float _1495 = dot(_1490, _1486);
                                        float _1497 = _1492 - (_1493 * _1493);
                                        vec3 _1502 = _1486 + (_1490 * clamp((-_1495) / _1492, 0.0, 1.0));
                                        if (dot(_1502, _1502) < ((2.25 * capsuleFrom[_1469].w) * capsuleFrom[_1469].w))
                                        {
                                            _1543 = 1.0;
                                            break;
                                        }
                                        float _1518;
                                        if (_1497 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1518 = clamp(((dot(_1422, _1486) * _1492) - (_1493 * _1495)) / _1497, 0.0, _1420);
                                        }
                                        else
                                        {
                                            _1518 = 0.0;
                                        }
                                        vec3 _1524 = _1486 + (_1490 * clamp(((_1493 * _1518) - _1495) / _1492, 0.0, 1.0));
                                        float _1526 = clamp(dot(_1422, _1524), 0.0, _1420);
                                        float _1527 = max(_1526, capsuleFrom[_1469].w);
                                        float _1531 = length(_1524 - (_1422 * _1526)) / _1527;
                                        float _1532 = capsuleFrom[_1469].w / _1527;
                                        _1543 = 1.0 - clamp((min(_1531 + _1532, _1427) - max(_1531 - _1532, -_1427)) / (2.0 * _1427), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1467 = _1466 * _1543;
                                    _1466 = _1467;
                                    _1469++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1430 = _1466;
                            int _1433 = _1432 + 1;
                            _1429 = _1430;
                            _1432 = _1433;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1545 = _1408 * _1429;
                }
                else
                {
                    _1545 = _1408;
                }
                _1291 = _1290 + _1545;
            }
            else
            {
                _1291 = _1290;
            }
            _1290 = _1291;
            _1293++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1565;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1558 = texture(texture5, pass_TEXCOORD1).xyz;
        _1565 = surfaceGlow.xyz * (_1558 * ((_1558 * ((_1558 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1565 = surfaceGlow.xyz;
    }
    vec3 _1569 = (_1290 + _1565) * exposure;
    vec3 _1642;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1642 = _1569;
            break;
        }
        vec3 _1577 = pass_TEXCOORD0 - viewPos;
        float _1579 = max(length(_1577), 0.001000000047497451305389404296875);
        float _1581 = dot(_1577, sunDirection) / _1579;
        float _1584 = airAhead * airAhead;
        float _1590 = inversesqrt(max((1.0 + _1584) - ((2.0 * airAhead) * _1581), 9.9999997473787516355514526367188e-05));
        float _1619 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1622 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1623 = _1622 - _1619;
        float _1637;
        if (abs(_1623) > 0.001000000047497451305389404296875)
        {
            _1637 = (exp(-_1619) - exp(-_1622)) / _1623;
        }
        else
        {
            _1637 = exp(-_1619);
        }
        _1642 = mix(((airEven * (1.0 + (_1581 * _1581))) + (airForward * ((((1.0 - _1584) * _1590) * _1590) * _1590))) + airAround, _1569, exp((-airHides) * (_1579 * _1637)));
        break;
    } while(false);
    vec3 _1680;
    if (isUnbounded != 0)
    {
        _1680 = _1642;
    }
    else
    {
        vec3 _1679;
        do
        {
            float _1655 = max(_1642.x, max(_1642.y, _1642.z));
            if (_1655 < 0.7599999904632568359375)
            {
                _1679 = _1642;
                break;
            }
            float _1661 = 1.0 - (0.0576000027358531951904296875 / (_1655 + (-0.519999980926513671875)));
            _1679 = mix(mix(vec3(_1661), (_1642 * _1661) / vec3(_1655), vec3(1.0 / ((0.1500000059604644775390625 * (_1655 - _1661)) + 1.0))), mix(_1642, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1642, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1642)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1680 = _1679;
    }
    bool _1685;
    vec3 _1703;
    do
    {
        _1685 = mistAhead.w <= 0.0;
        if (_1685)
        {
            _1703 = viewPos;
            break;
        }
        vec3 _1690 = pass_TEXCOORD0 - mistEye;
        _1703 = mistEye + (_1690 * min(1.0 / max(dot(_1690, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1775;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1775 = _1680;
            break;
        }
        vec3 _1711 = pass_TEXCOORD0 - _1703;
        float _1716 = sqrt(dot(_1711, _1711) * dot(sunDirection.xz, sunDirection.xz));
        float _1725;
        if (_1716 > 9.9999997473787516355514526367188e-05)
        {
            _1725 = clamp(dot(_1711.xz, sunDirection.xz) / _1716, 0.0, 1.0);
        }
        else
        {
            _1725 = 0.0;
        }
        float _1752 = max((_1703.y - fogFloor) * fogThinning, -4.0);
        float _1755 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1756 = _1755 - _1752;
        float _1770;
        if (abs(_1756) > 0.001000000047497451305389404296875)
        {
            _1770 = (exp(-_1752) - exp(-_1755)) / _1756;
        }
        else
        {
            _1770 = exp(-_1752);
        }
        _1775 = mix(mix(fogColor, fogSunColor, vec3(_1725)) + (fogGlow * pow(clamp(dot(normalize(_1711), sunDirection), 0.0, 1.0), 12.0)), _1680, vec3(exp(((-fogThickness) * length(_1711)) * _1770)));
        break;
    } while(false);
    vec3 _1909;
    do
    {
        if (_1685)
        {
            _1909 = _1775;
            break;
        }
        vec3 _1782 = pass_TEXCOORD0 - mistEye;
        float _1786 = dot(_1782, mistAhead.xyz);
        vec2 _1800 = vec2(0.5) + ((vec2(dot(_1782, mistAcross.xyz), dot(_1782, mistUpward.xyz)) * 0.5) / vec2(max(_1786, 9.9999997473787516355514526367188e-05)));
        float _1808 = sqrt(clamp(_1786 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1811 = floor(_1808 + (-0.5));
        float _1812 = (_1808 - 1.0) - _1811;
        float _1813 = _1811 - 1.0;
        vec4 _1838;
        do
        {
            if (_1813 < 0.0)
            {
                _1838 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1828 = mistTile.xy * 0.5;
            _1838 = textureLod(mistMap, (vec2(_1813 - mistTile.z * trunc(_1813 / mistTile.z), floor(_1813 / mistTile.z)) + clamp(_1800, _1828, vec2(1.0) - _1828)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1839 = 0.5 - _1812;
        float _1845 = min(_1811 + 1.0, mistUpward.w - 1.0);
        vec4 _1870;
        do
        {
            if (_1845 < 0.0)
            {
                _1870 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1860 = mistTile.xy * 0.5;
            _1870 = textureLod(mistMap, (vec2(_1845 - mistTile.z * trunc(_1845 / mistTile.z), floor(_1845 / mistTile.z)) + clamp(_1800, _1860, vec2(1.0) - _1860)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1871 = 0.5 + _1812;
        vec4 _1899;
        do
        {
            if (_1811 < 0.0)
            {
                _1899 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1889 = mistTile.xy * 0.5;
            _1899 = textureLod(mistMap, (vec2(_1811 - mistTile.z * trunc(_1811 / mistTile.z), floor(_1811 / mistTile.z)) + clamp(_1800, _1889, vec2(1.0) - _1889)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1904 = ((_1838 * ((0.5 * _1839) * _1839)) + (_1899 * (0.75 - (_1812 * _1812)))) + (_1870 * ((0.5 * _1871) * _1871));
        _1909 = (_1775 * _1904.w) + _1904.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1909, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _249.w);
}
