// Made from lit_plain_capsules_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. 880d3ba59d4f7afa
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
    vec4 _220 = texture(texture0, pass_TEXCOORD1);
    vec4 _225 = (_220 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _226 = _225.w;
    if (_226 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _232 = _225.xyz;
    vec3 _237 = _232 * ((_232 * ((_232 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _242 = normalize(pass_TEXCOORD3);
    vec3 _246 = normalize(viewPos - pass_TEXCOORD0);
    float _259;
    if ((surfaceMaps & 1) != 0)
    {
        _259 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _259 = surfaceNumbers.x;
    }
    float _270;
    if ((surfaceMaps & 4) != 0)
    {
        _270 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _270 = surfaceNumbers.y;
    }
    float _280;
    if ((surfaceMaps & 8) != 0)
    {
        _280 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _280 = 1.0;
    }
    vec3 _332;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _295 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _296 = dFdx(pass_TEXCOORD1);
        vec2 _297 = dFdy(pass_TEXCOORD1);
        vec3 _298 = dFdx(pass_TEXCOORD0);
        vec3 _300 = cross(dFdy(pass_TEXCOORD0), _242);
        vec3 _301 = cross(_242, _298);
        vec3 _306 = (_300 * _296.x) + (_301 * _297.x);
        vec3 _311 = (_300 * _296.y) + (_301 * _297.y);
        float _320 = inversesqrt(max(max(dot(_306, _306), dot(_311, _311)), 9.9999996826552253889678874634872e-21)) * ((dot(_298, _300) < 0.0) ? (-1.0) : 1.0);
        _332 = normalize((((_306 * _320) * _295.x) - ((_311 * _320) * _295.y)) + (_242 * _295.z));
    }
    else
    {
        _332 = _242;
    }
    float _333 = clamp(_270, 0.07999999821186065673828125, 1.0);
    vec3 _334 = dFdx(_332);
    vec3 _335 = dFdy(_332);
    float _340 = _333 * _333;
    float _346 = sqrt(sqrt(clamp((_340 * _340) + min(0.25 * (dot(_334, _334) + dot(_335, _335)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _348 = _237 * (1.0 - _259);
    vec3 _355 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _237, vec3(_259));
    vec3 _360 = normalize(sunDirection);
    float _361 = _346 * _346;
    float _362 = max(_361, 0.02999999932944774627685546875);
    vec3 _363 = _332 * _332;
    float _369 = _363.x;
    float _376 = _363.y;
    float _384 = _363.z;
    vec3 _387 = (((ambientCube[int(_332.x < 0.0)] * _369) + (ambientCube[(_332.y < 0.0) ? 3 : 2] * _376)) + (ambientCube[(_332.z < 0.0) ? 5 : 4] * _384)).xyz;
    float _435;
    vec3 _436;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _396 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _401 = _242 * _242;
        vec3 _429 = ((_396 * _396) * bakedRange) * clamp(_387 / max((((ambientCube[int(_242.x < 0.0)] * _401.x) + (ambientCube[(_242.y < 0.0) ? 3 : 2] * _401.y)) + (ambientCube[(_242.z < 0.0) ? 5 : 4] * _401.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _435 = clamp(dot(_429, vec3(0.333000004291534423828125)) / max(dot(_387, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _436 = _429;
    }
    else
    {
        _435 = 1.0;
        _436 = _387;
    }
    vec3 _442 = reflect(-_246, _332);
    vec4 _444 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _346) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _445 = _444.x;
    vec2 _455 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_445 * _445, exp2((-9.27999973297119140625) * max(dot(_332, _246), 0.001000000047497451305389404296875))) * _445) + _444.y)) + _444.zw;
    float _466;
    _466 = 0.0;
    float _467;
    int _469 = 0;
    for (;;)
    {
        bool _479;
        if (_469 < 16)
        {
            _479 = _469 < capsuleCount;
        }
        else
        {
            _479 = false;
        }
        if (_479)
        {
            vec3 _484 = capsuleBodies[_469].xyz - pass_TEXCOORD0;
            if (dot(_484, _484) > (capsuleBodies[_469].w * capsuleBodies[_469].w))
            {
                _467 = _466;
                int _470 = _469 + 1;
                _466 = _467;
                _469 = _470;
                continue;
            }
            int _494 = int(capsuleParts[_469].x);
            int _497 = int(capsuleParts[_469].y);
            float _499;
            _499 = _466;
            float _500;
            int _502 = _494;
            for (;;)
            {
                bool _511;
                if (_502 < (_494 + _497))
                {
                    _511 = _502 < 96;
                }
                else
                {
                    _511 = false;
                }
                if (_511)
                {
                    vec3 _521 = ((capsuleFrom[_502].xyz + capsuleTo[_502].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_521, _521) < (capsuleTo[_502].w * capsuleTo[_502].w))
                    {
                        vec3 _530 = capsuleFrom[_502].xyz - pass_TEXCOORD0;
                        vec3 _531 = capsuleTo[_502].xyz - pass_TEXCOORD0;
                        vec3 _532 = _531 - _530;
                        float _534 = max(dot(_532, _532), 9.9999999392252902907785028219223e-09);
                        float _537 = (-dot(_530, _532)) / _534;
                        vec3 _540 = _530 + (_532 * clamp(_537, 0.0, 1.0));
                        float _542 = max(length(_540), capsuleFrom[_502].w);
                        float _547 = inversesqrt(_534);
                        vec3 _548 = _532 * _547;
                        float _550 = max(length(_530), capsuleFrom[_502].w);
                        float _552 = max(length(_531), capsuleFrom[_502].w);
                        float _578 = capsuleTo[_502].w - ((0.5 * _534) * _547);
                        _500 = _499 + ((clamp((((dot(_332, _530) / _550) + (dot(_332, _531) / _552)) + ((2.0 * dot(_332, _540)) / _542)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _542) * _542) / max(_578 * _578, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_502].w * capsuleFrom[_502].w) / (_542 * _542)) + (((0.6366198062896728515625 * capsuleFrom[_502].w) / max(length(_530 + (_532 * _537)), capsuleFrom[_502].w)) * abs((dot(_531, _548) / _552) - (dot(_530, _548) / _550)))));
                    }
                    else
                    {
                        _500 = _499;
                    }
                    _499 = _500;
                    _502++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _467 = _499;
            int _470 = _469 + 1;
            _466 = _467;
            _469 = _470;
            continue;
        }
        else
        {
            break;
        }
    }
    float _592 = _280 * exp(-_466);
    vec3 _642;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _601 = _442 * _442;
            _642 = (((ambientCube[int(_442.x < 0.0)] * _601.x) + (ambientCube[(_442.y < 0.0) ? 3 : 2] * _601.y)) + (ambientCube[(_442.z < 0.0) ? 5 : 4] * _601.z)).xyz;
            break;
        }
        float _630 = _442.y;
        _642 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_630, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _361, 0.0199999995529651641845703125 + _361, _630)));
        break;
    } while(false);
    vec3 _646 = (((_436 * (1.0 + surfaceMoreSky)) * _348) + ((_642 * _435) * ((_355 * _455.x) + vec3(_455.y * clamp(50.0 * _355.y, 0.0, 1.0))))) * _592;
    vec3 _678;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _652 = -_332;
        _678 = _646 + ((((((ambientCube[int(_652.x < 0.0)] * _369) + (ambientCube[(_652.y < 0.0) ? 3 : 2] * _376)) + (ambientCube[(_652.z < 0.0) ? 5 : 4] * _384)).xyz * surfaceGlow.w) * _348) * _592);
    }
    else
    {
        _678 = _646;
    }
    vec3 _1169;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _693;
        int _697;
        float _924;
        do
        {
            _693 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _694 = dFdx(_693);
            vec3 _695 = dFdy(_693);
            _697 = shadowsEnabled;
            if (_697 == 0)
            {
                _924 = 0.0;
                break;
            }
            float _701 = dot(_242, _360);
            if (_701 <= 0.0)
            {
                _924 = 1.0;
                break;
            }
            if (_693.z > 1.0)
            {
                _924 = 0.0;
                break;
            }
            float _712 = 1.0 - (32.0 * shadowTexel);
            vec2 _716 = _693.xy - vec2(0.5);
            vec2 _721 = abs((_716 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _725 = max(_721.x, _721.y) * 2.0;
            bool _732;
            if (_725 >= _712)
            {
                _732 = shadowCount > 1;
            }
            else
            {
                _732 = false;
            }
            int _733 = int(_732);
            bool _734 = false;
            bool _735 = true;
            float _751;
            if (!_732)
            {
                _751 = _725;
            }
            else
            {
                vec2 _746 = abs((_716 * shadowAreas[1].x) + shadowAreas[1].yz);
                _751 = max(_746.x, _746.y) * 2.0;
            }
            if (_751 >= _712)
            {
                _924 = 0.0;
                break;
            }
            float _760 = _694.x;
            float _761 = _695.y;
            float _763 = _694.y;
            float _764 = _695.x;
            float _767 = _694.z;
            float _769 = _695.z;
            vec3 _799 = vec3(_694.xy * shadowAreas[_733].x, _767);
            vec3 _804 = vec3(_695.xy * shadowAreas[_733].x, _769);
            int _807 = 0;
            int _808 = 0;
            float _814 = shadowTexel * 0.75;
            float _815 = _693.z - ((shadowTexelDepth / shadowAreas[_733].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_701 * _701, 1.0)) / _701, ((length(vec2((_767 * _761) - (_763 * _769), (_760 * _769) - (_767 * _764))) / max(abs((_760 * _761) - (_763 * _764)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _821 = abs(_799.xy) + abs(_804.xy);
            float _825 = max(max(_821.x, _821.y), 1.0000000116860974230803549289703e-07);
            float _828 = min(1.0, (10.0 * shadowTexel) / _825);
            float _829 = 0.560000002384185791015625 * _828;
            vec3 _830 = _799 * _829;
            float _831 = 0.189999997615814208984375 * _828;
            vec3 _832 = _799 * _831;
            vec3 _833 = _804 * _829;
            vec3 _834 = _804 * _831;
            float _836 = shadowTexel * (-0.75);
            vec3 _838 = (_832 + _833) + vec3(_836, _836, 0.0);
            vec2 _842 = vec2(float(_733 - 2 * (_733 / 2)), 0.0) + vec3(((_716 * shadowAreas[_733].x) + vec2(0.5)) + shadowAreas[_733].yz, _815).xy;
            vec3 _855 = (_830 - _834) + vec3(_814, _836, 0.0);
            vec3 _869 = (_834 - _830) + vec3(_836, _814, 0.0);
            vec3 _883 = (vec3(_814, _814, 0.0) - _832) - _833;
            float _896 = 2.5 * shadowTexel;
            float _907 = clamp(((((((textureLod(shadowMap, vec3((_842 + _838.xy) * shadowSpace, _815 + min(_838.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_842 + _855.xy) * shadowSpace, _815 + min(_855.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_842 + _869.xy) * shadowSpace, _815 + min(_869.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_842 + _883.xy) * shadowSpace, _815 + min(_883.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _896 / clamp(1.5 * _825, shadowTexel * 0.3125, _896), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _908 = 2;
            int _909 = 1;
            float _923;
            if ((_732 ? 2 : 1) < shadowCount)
            {
                _923 = 1.0 - _907;
            }
            else
            {
                _923 = (1.0 - _907) * clamp((_712 - _751) * 8.3333339691162109375, 0.0, 1.0);
            }
            _924 = _923;
            break;
        } while(false);
        float _925 = 1.0 - _924;
        bool _932;
        if (_697 != 0)
        {
            _932 = shadowCount == 0;
        }
        else
        {
            _932 = true;
        }
        bool _938;
        if (!_932)
        {
            _938 = _693.z > 1.0;
        }
        else
        {
            _938 = true;
        }
        bool _963;
        if (!_938)
        {
            int _944 = shadowCount - 1;
            vec2 _953 = abs(((_693.xy - vec2(0.5)) * shadowAreas[_944].x) + shadowAreas[_944].yz);
            _963 = (max(_953.x, _953.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _963 = true;
        }
        float _1087;
        if (_963)
        {
            float _969 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _971;
            _971 = 1.0;
            float _972;
            int _974 = 0;
            for (;;)
            {
                bool _984;
                if (_974 < 16)
                {
                    _984 = _974 < capsuleCount;
                }
                else
                {
                    _984 = false;
                }
                if (_984)
                {
                    vec3 _989 = capsuleBodies[_974].xyz - pass_TEXCOORD0;
                    vec3 _993 = _989 - (_360 * clamp(dot(_989, _360), 0.0, 10000.0));
                    if (dot(_993, _993) > (capsuleParts[_974].z * capsuleParts[_974].z))
                    {
                        _972 = _971;
                        int _975 = _974 + 1;
                        _971 = _972;
                        _974 = _975;
                        continue;
                    }
                    int _1003 = int(capsuleParts[_974].x);
                    int _1006 = int(capsuleParts[_974].y);
                    float _1008;
                    _1008 = _971;
                    float _1009;
                    int _1011 = _1003;
                    for (;;)
                    {
                        bool _1020;
                        if (_1011 < (_1003 + _1006))
                        {
                            _1020 = _1011 < 96;
                        }
                        else
                        {
                            _1020 = false;
                        }
                        if (_1020)
                        {
                            float _1085;
                            do
                            {
                                vec3 _1028 = capsuleFrom[_1011].xyz - pass_TEXCOORD0;
                                vec3 _1032 = capsuleTo[_1011].xyz - capsuleFrom[_1011].xyz;
                                float _1034 = max(dot(_1032, _1032), 9.9999999392252902907785028219223e-09);
                                float _1035 = dot(_360, _1032);
                                float _1037 = dot(_1032, _1028);
                                float _1039 = _1034 - (_1035 * _1035);
                                vec3 _1044 = _1028 + (_1032 * clamp((-_1037) / _1034, 0.0, 1.0));
                                if (dot(_1044, _1044) < ((2.25 * capsuleFrom[_1011].w) * capsuleFrom[_1011].w))
                                {
                                    _1085 = 1.0;
                                    break;
                                }
                                float _1060;
                                if (_1039 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1060 = clamp(((dot(_360, _1028) * _1034) - (_1035 * _1037)) / _1039, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1060 = 0.0;
                                }
                                vec3 _1066 = _1028 + (_1032 * clamp(((_1035 * _1060) - _1037) / _1034, 0.0, 1.0));
                                float _1068 = clamp(dot(_360, _1066), 0.0, 10000.0);
                                float _1069 = max(_1068, capsuleFrom[_1011].w);
                                float _1073 = length(_1066 - (_360 * _1068)) / _1069;
                                float _1074 = capsuleFrom[_1011].w / _1069;
                                _1085 = 1.0 - clamp((min(_1073 + _1074, _969) - max(_1073 - _1074, -_969)) / (2.0 * _969), 0.0, 1.0);
                                break;
                            } while(false);
                            _1009 = _1008 * _1085;
                            _1008 = _1009;
                            _1011++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _972 = _1008;
                    int _975 = _974 + 1;
                    _971 = _972;
                    _974 = _975;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1087 = _925 * _971;
        }
        else
        {
            _1087 = _925;
        }
        float _1088 = dot(_332, _360);
        vec3 _1091 = normalize(_360 + _246);
        vec3 _1092 = cross(_332, _1091);
        float _1094 = clamp(dot(_360, _1091), 0.0, 1.0);
        float _1097 = clamp(dot(_332, _1091), 0.0, 1.0) * _362;
        float _1101 = _362 / (dot(_1092, _1092) + (_1097 * _1097));
        float _1165;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1165 = 1.0;
                break;
            }
            vec2 _1142 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1144 = abs(_1142 - vec2(0.5));
            _1165 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1142, 0.0).x, clamp((0.5 - max(_1144.x, _1144.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1169 = _678 + ((((sunColor * clamp(_1088, 0.0, 1.0)) * (_348 + (_355 * min((_1101 * _1101) / (max(_1094 * _1094, 0.100000001490116119384765625) * ((_362 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _348) * (surfaceGlow.w * clamp(-_1088, 0.0, 1.0)))) * (_1087 * _1165));
    }
    else
    {
        _1169 = _678;
    }
    vec3 _1171;
    _1171 = _1169;
    vec3 _1172;
    int _1174 = 0;
    for (;;)
    {
        bool _1184;
        if (_1174 < 32)
        {
            _1184 = _1174 < lightCount;
        }
        else
        {
            _1184 = false;
        }
        if (_1184)
        {
            vec3 _1189 = lightPlace[_1174].xyz - pass_TEXCOORD0;
            float _1190 = dot(_1189, _1189);
            float _1193 = lightPlace[_1174].w * lightPlace[_1174].w;
            if (_1190 < _1193)
            {
                int _1205 = int(lightColor[_1174].w) & 3;
                vec3 _1218;
                if (_1205 >= 2)
                {
                    _1218 = _1189 + (lightSide[_1174].xyz * clamp((-dot(_1189, lightSide[_1174].xyz)) / max(dot(lightSide[_1174].xyz, lightSide[_1174].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1218 = _1189;
                }
                float _1219 = dot(_1218, _1218);
                vec3 _1222 = _1218 * inversesqrt(max(_1219, 9.9999999747524270787835121154785e-07));
                float _1223 = _1190 / _1193;
                float _1226 = clamp(1.0 - (_1223 * _1223), 0.0, 1.0);
                float _1232 = (_1226 * _1226) / max(_1219, max(lightAim[_1174].w * lightAim[_1174].w, 0.00999999977648258209228515625));
                float _1256;
                if (_1205 == 1)
                {
                    float _1244 = clamp((dot(-_1222, lightAim[_1174].xyz) - lightSide[_1174].x) * lightSide[_1174].y, 0.0, 1.0);
                    _1256 = _1232 * (_1244 * _1244);
                }
                else
                {
                    float _1255;
                    if (_1205 == 2)
                    {
                        _1255 = _1232 * clamp(-dot(_1222, lightAim[_1174].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1255 = _1232;
                    }
                    _1256 = _1255;
                }
                bvec3 _1265 = bvec3((int(lightColor[_1174].w) & 64) != 0);
                vec3 _1270 = normalize(_1222 + _246);
                vec3 _1271 = cross(_332, _1270);
                float _1273 = clamp(dot(_1222, _1270), 0.0, 1.0);
                float _1276 = clamp(dot(_332, _1270), 0.0, 1.0) * _362;
                float _1280 = _362 / (dot(_1271, _1271) + (_1276 * _1276));
                vec3 _1292 = (min(lightColor[_1174].xyz * _1256, vec3(1000.0)) * clamp(dot(_332, _1222), 0.0, 1.0)) * (vec3(_1265.x ? vec3(0.0).x : _348.x, _1265.y ? vec3(0.0).y : _348.y, _1265.z ? vec3(0.0).z : _348.z) + (_355 * min((_1280 * _1280) / (max(_1273 * _1273, 0.100000001490116119384765625) * ((_362 * 4.0) + 2.0)), 64.0)));
                bool _1298;
                if (lightColor[_1174].w >= 128.0)
                {
                    _1298 = any(greaterThan(_1292, vec3(0.0)));
                }
                else
                {
                    _1298 = false;
                }
                vec3 _1427;
                if (_1298)
                {
                    float _1302 = max(length(_1189), 0.001000000047497451305389404296875);
                    vec3 _1304 = _1189 / vec3(_1302);
                    float _1309 = max(max(lightAim[_1174].w, 0.0199999995529651641845703125) / _1302, 0.00200000009499490261077880859375);
                    float _1311;
                    _1311 = 1.0;
                    float _1312;
                    int _1314 = 0;
                    for (;;)
                    {
                        bool _1324;
                        if (_1314 < 16)
                        {
                            _1324 = _1314 < capsuleCount;
                        }
                        else
                        {
                            _1324 = false;
                        }
                        if (_1324)
                        {
                            vec3 _1329 = capsuleBodies[_1314].xyz - pass_TEXCOORD0;
                            vec3 _1333 = _1329 - (_1304 * clamp(dot(_1329, _1304), 0.0, _1302));
                            if (dot(_1333, _1333) > (capsuleParts[_1314].z * capsuleParts[_1314].z))
                            {
                                _1312 = _1311;
                                int _1315 = _1314 + 1;
                                _1311 = _1312;
                                _1314 = _1315;
                                continue;
                            }
                            int _1343 = int(capsuleParts[_1314].x);
                            int _1346 = int(capsuleParts[_1314].y);
                            float _1348;
                            _1348 = _1311;
                            float _1349;
                            int _1351 = _1343;
                            for (;;)
                            {
                                bool _1360;
                                if (_1351 < (_1343 + _1346))
                                {
                                    _1360 = _1351 < 96;
                                }
                                else
                                {
                                    _1360 = false;
                                }
                                if (_1360)
                                {
                                    float _1425;
                                    do
                                    {
                                        vec3 _1368 = capsuleFrom[_1351].xyz - pass_TEXCOORD0;
                                        vec3 _1372 = capsuleTo[_1351].xyz - capsuleFrom[_1351].xyz;
                                        float _1374 = max(dot(_1372, _1372), 9.9999999392252902907785028219223e-09);
                                        float _1375 = dot(_1304, _1372);
                                        float _1377 = dot(_1372, _1368);
                                        float _1379 = _1374 - (_1375 * _1375);
                                        vec3 _1384 = _1368 + (_1372 * clamp((-_1377) / _1374, 0.0, 1.0));
                                        if (dot(_1384, _1384) < ((2.25 * capsuleFrom[_1351].w) * capsuleFrom[_1351].w))
                                        {
                                            _1425 = 1.0;
                                            break;
                                        }
                                        float _1400;
                                        if (_1379 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1400 = clamp(((dot(_1304, _1368) * _1374) - (_1375 * _1377)) / _1379, 0.0, _1302);
                                        }
                                        else
                                        {
                                            _1400 = 0.0;
                                        }
                                        vec3 _1406 = _1368 + (_1372 * clamp(((_1375 * _1400) - _1377) / _1374, 0.0, 1.0));
                                        float _1408 = clamp(dot(_1304, _1406), 0.0, _1302);
                                        float _1409 = max(_1408, capsuleFrom[_1351].w);
                                        float _1413 = length(_1406 - (_1304 * _1408)) / _1409;
                                        float _1414 = capsuleFrom[_1351].w / _1409;
                                        _1425 = 1.0 - clamp((min(_1413 + _1414, _1309) - max(_1413 - _1414, -_1309)) / (2.0 * _1309), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1349 = _1348 * _1425;
                                    _1348 = _1349;
                                    _1351++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1312 = _1348;
                            int _1315 = _1314 + 1;
                            _1311 = _1312;
                            _1314 = _1315;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1427 = _1292 * _1311;
                }
                else
                {
                    _1427 = _1292;
                }
                _1172 = _1171 + _1427;
            }
            else
            {
                _1172 = _1171;
            }
            _1171 = _1172;
            _1174++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1447;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1440 = texture(texture5, pass_TEXCOORD1).xyz;
        _1447 = surfaceGlow.xyz * (_1440 * ((_1440 * ((_1440 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1447 = surfaceGlow.xyz;
    }
    vec3 _1451 = (_1171 + _1447) * exposure;
    vec3 _1524;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1524 = _1451;
            break;
        }
        vec3 _1459 = pass_TEXCOORD0 - viewPos;
        float _1461 = max(length(_1459), 0.001000000047497451305389404296875);
        float _1463 = dot(_1459, sunDirection) / _1461;
        float _1466 = airAhead * airAhead;
        float _1472 = inversesqrt(max((1.0 + _1466) - ((2.0 * airAhead) * _1463), 9.9999997473787516355514526367188e-05));
        float _1501 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1504 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1505 = _1504 - _1501;
        float _1519;
        if (abs(_1505) > 0.001000000047497451305389404296875)
        {
            _1519 = (exp(-_1501) - exp(-_1504)) / _1505;
        }
        else
        {
            _1519 = exp(-_1501);
        }
        _1524 = mix(((airEven * (1.0 + (_1463 * _1463))) + (airForward * ((((1.0 - _1466) * _1472) * _1472) * _1472))) + airAround, _1451, exp((-airHides) * (_1461 * _1519)));
        break;
    } while(false);
    vec3 _1562;
    if (isUnbounded != 0)
    {
        _1562 = _1524;
    }
    else
    {
        vec3 _1561;
        do
        {
            float _1537 = max(_1524.x, max(_1524.y, _1524.z));
            if (_1537 < 0.7599999904632568359375)
            {
                _1561 = _1524;
                break;
            }
            float _1543 = 1.0 - (0.0576000027358531951904296875 / (_1537 + (-0.519999980926513671875)));
            _1561 = mix(mix(vec3(_1543), (_1524 * _1543) / vec3(_1537), vec3(1.0 / ((0.1500000059604644775390625 * (_1537 - _1543)) + 1.0))), mix(_1524, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1524, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1524)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1562 = _1561;
    }
    vec3 _1634;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1634 = _1562;
            break;
        }
        vec3 _1570 = pass_TEXCOORD0 - viewPos;
        float _1575 = sqrt(dot(_1570, _1570) * dot(sunDirection.xz, sunDirection.xz));
        float _1584;
        if (_1575 > 9.9999997473787516355514526367188e-05)
        {
            _1584 = clamp(dot(_1570.xz, sunDirection.xz) / _1575, 0.0, 1.0);
        }
        else
        {
            _1584 = 0.0;
        }
        float _1611 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1614 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1615 = _1614 - _1611;
        float _1629;
        if (abs(_1615) > 0.001000000047497451305389404296875)
        {
            _1629 = (exp(-_1611) - exp(-_1614)) / _1615;
        }
        else
        {
            _1629 = exp(-_1611);
        }
        _1634 = mix(mix(fogColor, fogSunColor, vec3(_1584)) + (fogGlow * pow(clamp(dot(normalize(_1570), sunDirection), 0.0, 1.0), 12.0)), _1562, vec3(exp(((-fogThickness) * length(_1570)) * _1629)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1634, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _226);
}
