// Made from lit_plain_mist_capsules.frag.hlsl by tools/build_shaders.py; edit that file instead. 60876007b73f4d3e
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
    vec4 _230 = texture(texture0, pass_TEXCOORD1);
    vec4 _235 = (_230 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _236 = _235.xyz;
    vec3 _241 = _236 * ((_236 * ((_236 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _246 = normalize(pass_TEXCOORD3);
    vec3 _250 = normalize(viewPos - pass_TEXCOORD0);
    float _263;
    if ((surfaceMaps & 1) != 0)
    {
        _263 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _263 = surfaceNumbers.x;
    }
    float _274;
    if ((surfaceMaps & 4) != 0)
    {
        _274 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _274 = surfaceNumbers.y;
    }
    float _284;
    if ((surfaceMaps & 8) != 0)
    {
        _284 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _284 = 1.0;
    }
    vec3 _336;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _299 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _300 = dFdx(pass_TEXCOORD1);
        vec2 _301 = dFdy(pass_TEXCOORD1);
        vec3 _302 = dFdx(pass_TEXCOORD0);
        vec3 _304 = cross(dFdy(pass_TEXCOORD0), _246);
        vec3 _305 = cross(_246, _302);
        vec3 _310 = (_304 * _300.x) + (_305 * _301.x);
        vec3 _315 = (_304 * _300.y) + (_305 * _301.y);
        float _324 = inversesqrt(max(max(dot(_310, _310), dot(_315, _315)), 9.9999996826552253889678874634872e-21)) * ((dot(_302, _304) < 0.0) ? (-1.0) : 1.0);
        _336 = normalize((((_310 * _324) * _299.x) - ((_315 * _324) * _299.y)) + (_246 * _299.z));
    }
    else
    {
        _336 = _246;
    }
    float _337 = clamp(_274, 0.07999999821186065673828125, 1.0);
    vec3 _338 = dFdx(_336);
    vec3 _339 = dFdy(_336);
    float _344 = _337 * _337;
    float _350 = sqrt(sqrt(clamp((_344 * _344) + min(0.25 * (dot(_338, _338) + dot(_339, _339)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _352 = _241 * (1.0 - _263);
    vec3 _359 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _241, vec3(_263));
    vec3 _364 = normalize(sunDirection);
    float _365 = _350 * _350;
    float _366 = max(_365, 0.02999999932944774627685546875);
    vec3 _367 = _336 * _336;
    float _373 = _367.x;
    float _380 = _367.y;
    float _388 = _367.z;
    vec3 _391 = (((ambientCube[int(_336.x < 0.0)] * _373) + (ambientCube[(_336.y < 0.0) ? 3 : 2] * _380)) + (ambientCube[(_336.z < 0.0) ? 5 : 4] * _388)).xyz;
    float _439;
    vec3 _440;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _400 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _405 = _246 * _246;
        vec3 _433 = ((_400 * _400) * bakedRange) * clamp(_391 / max((((ambientCube[int(_246.x < 0.0)] * _405.x) + (ambientCube[(_246.y < 0.0) ? 3 : 2] * _405.y)) + (ambientCube[(_246.z < 0.0) ? 5 : 4] * _405.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _439 = clamp(dot(_433, vec3(0.333000004291534423828125)) / max(dot(_391, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _440 = _433;
    }
    else
    {
        _439 = 1.0;
        _440 = _391;
    }
    vec3 _446 = reflect(-_250, _336);
    vec4 _448 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _350) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _449 = _448.x;
    vec2 _459 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_449 * _449, exp2((-9.27999973297119140625) * max(dot(_336, _250), 0.001000000047497451305389404296875))) * _449) + _448.y)) + _448.zw;
    float _470;
    _470 = 0.0;
    float _471;
    int _473 = 0;
    for (;;)
    {
        bool _483;
        if (_473 < 16)
        {
            _483 = _473 < capsuleCount;
        }
        else
        {
            _483 = false;
        }
        if (_483)
        {
            vec3 _488 = capsuleBodies[_473].xyz - pass_TEXCOORD0;
            if (dot(_488, _488) > (capsuleBodies[_473].w * capsuleBodies[_473].w))
            {
                _471 = _470;
                int _474 = _473 + 1;
                _470 = _471;
                _473 = _474;
                continue;
            }
            int _498 = int(capsuleParts[_473].x);
            int _501 = int(capsuleParts[_473].y);
            float _503;
            _503 = _470;
            float _504;
            int _506 = _498;
            for (;;)
            {
                bool _515;
                if (_506 < (_498 + _501))
                {
                    _515 = _506 < 96;
                }
                else
                {
                    _515 = false;
                }
                if (_515)
                {
                    vec3 _525 = ((capsuleFrom[_506].xyz + capsuleTo[_506].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_525, _525) < (capsuleTo[_506].w * capsuleTo[_506].w))
                    {
                        vec3 _534 = capsuleFrom[_506].xyz - pass_TEXCOORD0;
                        vec3 _535 = capsuleTo[_506].xyz - pass_TEXCOORD0;
                        vec3 _536 = _535 - _534;
                        float _538 = max(dot(_536, _536), 9.9999999392252902907785028219223e-09);
                        float _541 = (-dot(_534, _536)) / _538;
                        vec3 _544 = _534 + (_536 * clamp(_541, 0.0, 1.0));
                        float _546 = max(length(_544), capsuleFrom[_506].w);
                        float _551 = inversesqrt(_538);
                        vec3 _552 = _536 * _551;
                        float _554 = max(length(_534), capsuleFrom[_506].w);
                        float _556 = max(length(_535), capsuleFrom[_506].w);
                        float _582 = capsuleTo[_506].w - ((0.5 * _538) * _551);
                        _504 = _503 + ((clamp((((dot(_336, _534) / _554) + (dot(_336, _535) / _556)) + ((2.0 * dot(_336, _544)) / _546)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _546) * _546) / max(_582 * _582, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_506].w * capsuleFrom[_506].w) / (_546 * _546)) + (((0.6366198062896728515625 * capsuleFrom[_506].w) / max(length(_534 + (_536 * _541)), capsuleFrom[_506].w)) * abs((dot(_535, _552) / _556) - (dot(_534, _552) / _554)))));
                    }
                    else
                    {
                        _504 = _503;
                    }
                    _503 = _504;
                    _506++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _471 = _503;
            int _474 = _473 + 1;
            _470 = _471;
            _473 = _474;
            continue;
        }
        else
        {
            break;
        }
    }
    float _596 = _284 * exp(-_470);
    vec3 _646;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _605 = _446 * _446;
            _646 = (((ambientCube[int(_446.x < 0.0)] * _605.x) + (ambientCube[(_446.y < 0.0) ? 3 : 2] * _605.y)) + (ambientCube[(_446.z < 0.0) ? 5 : 4] * _605.z)).xyz;
            break;
        }
        float _634 = _446.y;
        _646 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_634, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _365, 0.0199999995529651641845703125 + _365, _634)));
        break;
    } while(false);
    vec3 _650 = (((_440 * (1.0 + surfaceMoreSky)) * _352) + ((_646 * _439) * ((_359 * _459.x) + vec3(_459.y * clamp(50.0 * _359.y, 0.0, 1.0))))) * _596;
    vec3 _682;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _656 = -_336;
        _682 = _650 + ((((((ambientCube[int(_656.x < 0.0)] * _373) + (ambientCube[(_656.y < 0.0) ? 3 : 2] * _380)) + (ambientCube[(_656.z < 0.0) ? 5 : 4] * _388)).xyz * surfaceGlow.w) * _352) * _596);
    }
    else
    {
        _682 = _650;
    }
    vec3 _1173;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _697;
        int _701;
        float _928;
        do
        {
            _697 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _698 = dFdx(_697);
            vec3 _699 = dFdy(_697);
            _701 = shadowsEnabled;
            if (_701 == 0)
            {
                _928 = 0.0;
                break;
            }
            float _705 = dot(_246, _364);
            if (_705 <= 0.0)
            {
                _928 = 1.0;
                break;
            }
            if (_697.z > 1.0)
            {
                _928 = 0.0;
                break;
            }
            float _716 = 1.0 - (32.0 * shadowTexel);
            vec2 _720 = _697.xy - vec2(0.5);
            vec2 _725 = abs((_720 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _729 = max(_725.x, _725.y) * 2.0;
            bool _736;
            if (_729 >= _716)
            {
                _736 = shadowCount > 1;
            }
            else
            {
                _736 = false;
            }
            int _737 = int(_736);
            bool _738 = false;
            bool _739 = true;
            float _755;
            if (!_736)
            {
                _755 = _729;
            }
            else
            {
                vec2 _750 = abs((_720 * shadowAreas[1].x) + shadowAreas[1].yz);
                _755 = max(_750.x, _750.y) * 2.0;
            }
            if (_755 >= _716)
            {
                _928 = 0.0;
                break;
            }
            float _764 = _698.x;
            float _765 = _699.y;
            float _767 = _698.y;
            float _768 = _699.x;
            float _771 = _698.z;
            float _773 = _699.z;
            vec3 _803 = vec3(_698.xy * shadowAreas[_737].x, _771);
            vec3 _808 = vec3(_699.xy * shadowAreas[_737].x, _773);
            int _811 = 0;
            int _812 = 0;
            float _818 = shadowTexel * 0.75;
            float _819 = _697.z - ((shadowTexelDepth / shadowAreas[_737].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_705 * _705, 1.0)) / _705, ((length(vec2((_771 * _765) - (_767 * _773), (_764 * _773) - (_771 * _768))) / max(abs((_764 * _765) - (_767 * _768)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _825 = abs(_803.xy) + abs(_808.xy);
            float _829 = max(max(_825.x, _825.y), 1.0000000116860974230803549289703e-07);
            float _832 = min(1.0, (10.0 * shadowTexel) / _829);
            float _833 = 0.560000002384185791015625 * _832;
            vec3 _834 = _803 * _833;
            float _835 = 0.189999997615814208984375 * _832;
            vec3 _836 = _803 * _835;
            vec3 _837 = _808 * _833;
            vec3 _838 = _808 * _835;
            float _840 = shadowTexel * (-0.75);
            vec3 _842 = (_836 + _837) + vec3(_840, _840, 0.0);
            vec2 _846 = vec2(float(_737 - 2 * (_737 / 2)), 0.0) + vec3(((_720 * shadowAreas[_737].x) + vec2(0.5)) + shadowAreas[_737].yz, _819).xy;
            vec3 _859 = (_834 - _838) + vec3(_818, _840, 0.0);
            vec3 _873 = (_838 - _834) + vec3(_840, _818, 0.0);
            vec3 _887 = (vec3(_818, _818, 0.0) - _836) - _837;
            float _900 = 2.5 * shadowTexel;
            float _911 = clamp(((((((textureLod(shadowMap, vec3((_846 + _842.xy) * shadowSpace, _819 + min(_842.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_846 + _859.xy) * shadowSpace, _819 + min(_859.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_846 + _873.xy) * shadowSpace, _819 + min(_873.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_846 + _887.xy) * shadowSpace, _819 + min(_887.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _900 / clamp(1.5 * _829, shadowTexel * 0.3125, _900), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _912 = 2;
            int _913 = 1;
            float _927;
            if ((_736 ? 2 : 1) < shadowCount)
            {
                _927 = 1.0 - _911;
            }
            else
            {
                _927 = (1.0 - _911) * clamp((_716 - _755) * 8.3333339691162109375, 0.0, 1.0);
            }
            _928 = _927;
            break;
        } while(false);
        float _929 = 1.0 - _928;
        bool _936;
        if (_701 != 0)
        {
            _936 = shadowCount == 0;
        }
        else
        {
            _936 = true;
        }
        bool _942;
        if (!_936)
        {
            _942 = _697.z > 1.0;
        }
        else
        {
            _942 = true;
        }
        bool _967;
        if (!_942)
        {
            int _948 = shadowCount - 1;
            vec2 _957 = abs(((_697.xy - vec2(0.5)) * shadowAreas[_948].x) + shadowAreas[_948].yz);
            _967 = (max(_957.x, _957.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _967 = true;
        }
        float _1091;
        if (_967)
        {
            float _973 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _975;
            _975 = 1.0;
            float _976;
            int _978 = 0;
            for (;;)
            {
                bool _988;
                if (_978 < 16)
                {
                    _988 = _978 < capsuleCount;
                }
                else
                {
                    _988 = false;
                }
                if (_988)
                {
                    vec3 _993 = capsuleBodies[_978].xyz - pass_TEXCOORD0;
                    vec3 _997 = _993 - (_364 * clamp(dot(_993, _364), 0.0, 10000.0));
                    if (dot(_997, _997) > (capsuleParts[_978].z * capsuleParts[_978].z))
                    {
                        _976 = _975;
                        int _979 = _978 + 1;
                        _975 = _976;
                        _978 = _979;
                        continue;
                    }
                    int _1007 = int(capsuleParts[_978].x);
                    int _1010 = int(capsuleParts[_978].y);
                    float _1012;
                    _1012 = _975;
                    float _1013;
                    int _1015 = _1007;
                    for (;;)
                    {
                        bool _1024;
                        if (_1015 < (_1007 + _1010))
                        {
                            _1024 = _1015 < 96;
                        }
                        else
                        {
                            _1024 = false;
                        }
                        if (_1024)
                        {
                            float _1089;
                            do
                            {
                                vec3 _1032 = capsuleFrom[_1015].xyz - pass_TEXCOORD0;
                                vec3 _1036 = capsuleTo[_1015].xyz - capsuleFrom[_1015].xyz;
                                float _1038 = max(dot(_1036, _1036), 9.9999999392252902907785028219223e-09);
                                float _1039 = dot(_364, _1036);
                                float _1041 = dot(_1036, _1032);
                                float _1043 = _1038 - (_1039 * _1039);
                                vec3 _1048 = _1032 + (_1036 * clamp((-_1041) / _1038, 0.0, 1.0));
                                if (dot(_1048, _1048) < ((2.25 * capsuleFrom[_1015].w) * capsuleFrom[_1015].w))
                                {
                                    _1089 = 1.0;
                                    break;
                                }
                                float _1064;
                                if (_1043 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1064 = clamp(((dot(_364, _1032) * _1038) - (_1039 * _1041)) / _1043, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1064 = 0.0;
                                }
                                vec3 _1070 = _1032 + (_1036 * clamp(((_1039 * _1064) - _1041) / _1038, 0.0, 1.0));
                                float _1072 = clamp(dot(_364, _1070), 0.0, 10000.0);
                                float _1073 = max(_1072, capsuleFrom[_1015].w);
                                float _1077 = length(_1070 - (_364 * _1072)) / _1073;
                                float _1078 = capsuleFrom[_1015].w / _1073;
                                _1089 = 1.0 - clamp((min(_1077 + _1078, _973) - max(_1077 - _1078, -_973)) / (2.0 * _973), 0.0, 1.0);
                                break;
                            } while(false);
                            _1013 = _1012 * _1089;
                            _1012 = _1013;
                            _1015++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _976 = _1012;
                    int _979 = _978 + 1;
                    _975 = _976;
                    _978 = _979;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1091 = _929 * _975;
        }
        else
        {
            _1091 = _929;
        }
        float _1092 = dot(_336, _364);
        vec3 _1095 = normalize(_364 + _250);
        vec3 _1096 = cross(_336, _1095);
        float _1098 = clamp(dot(_364, _1095), 0.0, 1.0);
        float _1101 = clamp(dot(_336, _1095), 0.0, 1.0) * _366;
        float _1105 = _366 / (dot(_1096, _1096) + (_1101 * _1101));
        float _1169;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1169 = 1.0;
                break;
            }
            vec2 _1146 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1148 = abs(_1146 - vec2(0.5));
            _1169 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1146, 0.0).x, clamp((0.5 - max(_1148.x, _1148.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1173 = _682 + ((((sunColor * clamp(_1092, 0.0, 1.0)) * (_352 + (_359 * min((_1105 * _1105) / (max(_1098 * _1098, 0.100000001490116119384765625) * ((_366 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _352) * (surfaceGlow.w * clamp(-_1092, 0.0, 1.0)))) * (_1091 * _1169));
    }
    else
    {
        _1173 = _682;
    }
    vec3 _1175;
    _1175 = _1173;
    vec3 _1176;
    int _1178 = 0;
    for (;;)
    {
        bool _1188;
        if (_1178 < 32)
        {
            _1188 = _1178 < lightCount;
        }
        else
        {
            _1188 = false;
        }
        if (_1188)
        {
            vec3 _1193 = lightPlace[_1178].xyz - pass_TEXCOORD0;
            float _1194 = dot(_1193, _1193);
            float _1197 = lightPlace[_1178].w * lightPlace[_1178].w;
            if (_1194 < _1197)
            {
                int _1209 = int(lightColor[_1178].w) & 3;
                vec3 _1222;
                if (_1209 >= 2)
                {
                    _1222 = _1193 + (lightSide[_1178].xyz * clamp((-dot(_1193, lightSide[_1178].xyz)) / max(dot(lightSide[_1178].xyz, lightSide[_1178].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1222 = _1193;
                }
                float _1223 = dot(_1222, _1222);
                vec3 _1226 = _1222 * inversesqrt(max(_1223, 9.9999999747524270787835121154785e-07));
                float _1227 = _1194 / _1197;
                float _1230 = clamp(1.0 - (_1227 * _1227), 0.0, 1.0);
                float _1236 = (_1230 * _1230) / max(_1223, max(lightAim[_1178].w * lightAim[_1178].w, 0.00999999977648258209228515625));
                float _1260;
                if (_1209 == 1)
                {
                    float _1248 = clamp((dot(-_1226, lightAim[_1178].xyz) - lightSide[_1178].x) * lightSide[_1178].y, 0.0, 1.0);
                    _1260 = _1236 * (_1248 * _1248);
                }
                else
                {
                    float _1259;
                    if (_1209 == 2)
                    {
                        _1259 = _1236 * clamp(-dot(_1226, lightAim[_1178].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1259 = _1236;
                    }
                    _1260 = _1259;
                }
                bvec3 _1269 = bvec3((int(lightColor[_1178].w) & 64) != 0);
                vec3 _1274 = normalize(_1226 + _250);
                vec3 _1275 = cross(_336, _1274);
                float _1277 = clamp(dot(_1226, _1274), 0.0, 1.0);
                float _1280 = clamp(dot(_336, _1274), 0.0, 1.0) * _366;
                float _1284 = _366 / (dot(_1275, _1275) + (_1280 * _1280));
                vec3 _1296 = (min(lightColor[_1178].xyz * _1260, vec3(1000.0)) * clamp(dot(_336, _1226), 0.0, 1.0)) * (vec3(_1269.x ? vec3(0.0).x : _352.x, _1269.y ? vec3(0.0).y : _352.y, _1269.z ? vec3(0.0).z : _352.z) + (_359 * min((_1284 * _1284) / (max(_1277 * _1277, 0.100000001490116119384765625) * ((_366 * 4.0) + 2.0)), 64.0)));
                bool _1302;
                if (lightColor[_1178].w >= 128.0)
                {
                    _1302 = any(greaterThan(_1296, vec3(0.0)));
                }
                else
                {
                    _1302 = false;
                }
                vec3 _1431;
                if (_1302)
                {
                    float _1306 = max(length(_1193), 0.001000000047497451305389404296875);
                    vec3 _1308 = _1193 / vec3(_1306);
                    float _1313 = max(max(lightAim[_1178].w, 0.0199999995529651641845703125) / _1306, 0.00200000009499490261077880859375);
                    float _1315;
                    _1315 = 1.0;
                    float _1316;
                    int _1318 = 0;
                    for (;;)
                    {
                        bool _1328;
                        if (_1318 < 16)
                        {
                            _1328 = _1318 < capsuleCount;
                        }
                        else
                        {
                            _1328 = false;
                        }
                        if (_1328)
                        {
                            vec3 _1333 = capsuleBodies[_1318].xyz - pass_TEXCOORD0;
                            vec3 _1337 = _1333 - (_1308 * clamp(dot(_1333, _1308), 0.0, _1306));
                            if (dot(_1337, _1337) > (capsuleParts[_1318].z * capsuleParts[_1318].z))
                            {
                                _1316 = _1315;
                                int _1319 = _1318 + 1;
                                _1315 = _1316;
                                _1318 = _1319;
                                continue;
                            }
                            int _1347 = int(capsuleParts[_1318].x);
                            int _1350 = int(capsuleParts[_1318].y);
                            float _1352;
                            _1352 = _1315;
                            float _1353;
                            int _1355 = _1347;
                            for (;;)
                            {
                                bool _1364;
                                if (_1355 < (_1347 + _1350))
                                {
                                    _1364 = _1355 < 96;
                                }
                                else
                                {
                                    _1364 = false;
                                }
                                if (_1364)
                                {
                                    float _1429;
                                    do
                                    {
                                        vec3 _1372 = capsuleFrom[_1355].xyz - pass_TEXCOORD0;
                                        vec3 _1376 = capsuleTo[_1355].xyz - capsuleFrom[_1355].xyz;
                                        float _1378 = max(dot(_1376, _1376), 9.9999999392252902907785028219223e-09);
                                        float _1379 = dot(_1308, _1376);
                                        float _1381 = dot(_1376, _1372);
                                        float _1383 = _1378 - (_1379 * _1379);
                                        vec3 _1388 = _1372 + (_1376 * clamp((-_1381) / _1378, 0.0, 1.0));
                                        if (dot(_1388, _1388) < ((2.25 * capsuleFrom[_1355].w) * capsuleFrom[_1355].w))
                                        {
                                            _1429 = 1.0;
                                            break;
                                        }
                                        float _1404;
                                        if (_1383 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1404 = clamp(((dot(_1308, _1372) * _1378) - (_1379 * _1381)) / _1383, 0.0, _1306);
                                        }
                                        else
                                        {
                                            _1404 = 0.0;
                                        }
                                        vec3 _1410 = _1372 + (_1376 * clamp(((_1379 * _1404) - _1381) / _1378, 0.0, 1.0));
                                        float _1412 = clamp(dot(_1308, _1410), 0.0, _1306);
                                        float _1413 = max(_1412, capsuleFrom[_1355].w);
                                        float _1417 = length(_1410 - (_1308 * _1412)) / _1413;
                                        float _1418 = capsuleFrom[_1355].w / _1413;
                                        _1429 = 1.0 - clamp((min(_1417 + _1418, _1313) - max(_1417 - _1418, -_1313)) / (2.0 * _1313), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1353 = _1352 * _1429;
                                    _1352 = _1353;
                                    _1355++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1316 = _1352;
                            int _1319 = _1318 + 1;
                            _1315 = _1316;
                            _1318 = _1319;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1431 = _1296 * _1315;
                }
                else
                {
                    _1431 = _1296;
                }
                _1176 = _1175 + _1431;
            }
            else
            {
                _1176 = _1175;
            }
            _1175 = _1176;
            _1178++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1451;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1444 = texture(texture5, pass_TEXCOORD1).xyz;
        _1451 = surfaceGlow.xyz * (_1444 * ((_1444 * ((_1444 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1451 = surfaceGlow.xyz;
    }
    vec3 _1455 = (_1175 + _1451) * exposure;
    vec3 _1528;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1528 = _1455;
            break;
        }
        vec3 _1463 = pass_TEXCOORD0 - viewPos;
        float _1465 = max(length(_1463), 0.001000000047497451305389404296875);
        float _1467 = dot(_1463, sunDirection) / _1465;
        float _1470 = airAhead * airAhead;
        float _1476 = inversesqrt(max((1.0 + _1470) - ((2.0 * airAhead) * _1467), 9.9999997473787516355514526367188e-05));
        float _1505 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1508 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1509 = _1508 - _1505;
        float _1523;
        if (abs(_1509) > 0.001000000047497451305389404296875)
        {
            _1523 = (exp(-_1505) - exp(-_1508)) / _1509;
        }
        else
        {
            _1523 = exp(-_1505);
        }
        _1528 = mix(((airEven * (1.0 + (_1467 * _1467))) + (airForward * ((((1.0 - _1470) * _1476) * _1476) * _1476))) + airAround, _1455, exp((-airHides) * (_1465 * _1523)));
        break;
    } while(false);
    vec3 _1566;
    if (isUnbounded != 0)
    {
        _1566 = _1528;
    }
    else
    {
        vec3 _1565;
        do
        {
            float _1541 = max(_1528.x, max(_1528.y, _1528.z));
            if (_1541 < 0.7599999904632568359375)
            {
                _1565 = _1528;
                break;
            }
            float _1547 = 1.0 - (0.0576000027358531951904296875 / (_1541 + (-0.519999980926513671875)));
            _1565 = mix(mix(vec3(_1547), (_1528 * _1547) / vec3(_1541), vec3(1.0 / ((0.1500000059604644775390625 * (_1541 - _1547)) + 1.0))), mix(_1528, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1528, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1528)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1566 = _1565;
    }
    bool _1571;
    vec3 _1589;
    do
    {
        _1571 = mistAhead.w <= 0.0;
        if (_1571)
        {
            _1589 = viewPos;
            break;
        }
        vec3 _1576 = pass_TEXCOORD0 - mistEye;
        _1589 = mistEye + (_1576 * min(1.0 / max(dot(_1576, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1661;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1661 = _1566;
            break;
        }
        vec3 _1597 = pass_TEXCOORD0 - _1589;
        float _1602 = sqrt(dot(_1597, _1597) * dot(sunDirection.xz, sunDirection.xz));
        float _1611;
        if (_1602 > 9.9999997473787516355514526367188e-05)
        {
            _1611 = clamp(dot(_1597.xz, sunDirection.xz) / _1602, 0.0, 1.0);
        }
        else
        {
            _1611 = 0.0;
        }
        float _1638 = max((_1589.y - fogFloor) * fogThinning, -4.0);
        float _1641 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1642 = _1641 - _1638;
        float _1656;
        if (abs(_1642) > 0.001000000047497451305389404296875)
        {
            _1656 = (exp(-_1638) - exp(-_1641)) / _1642;
        }
        else
        {
            _1656 = exp(-_1638);
        }
        _1661 = mix(mix(fogColor, fogSunColor, vec3(_1611)) + (fogGlow * pow(clamp(dot(normalize(_1597), sunDirection), 0.0, 1.0), 12.0)), _1566, vec3(exp(((-fogThickness) * length(_1597)) * _1656)));
        break;
    } while(false);
    vec3 _1795;
    do
    {
        if (_1571)
        {
            _1795 = _1661;
            break;
        }
        vec3 _1668 = pass_TEXCOORD0 - mistEye;
        float _1672 = dot(_1668, mistAhead.xyz);
        vec2 _1686 = vec2(0.5) + ((vec2(dot(_1668, mistAcross.xyz), dot(_1668, mistUpward.xyz)) * 0.5) / vec2(max(_1672, 9.9999997473787516355514526367188e-05)));
        float _1694 = sqrt(clamp(_1672 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1697 = floor(_1694 + (-0.5));
        float _1698 = (_1694 - 1.0) - _1697;
        float _1699 = _1697 - 1.0;
        vec4 _1724;
        do
        {
            if (_1699 < 0.0)
            {
                _1724 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1714 = mistTile.xy * 0.5;
            _1724 = textureLod(mistMap, (vec2(_1699 - mistTile.z * trunc(_1699 / mistTile.z), floor(_1699 / mistTile.z)) + clamp(_1686, _1714, vec2(1.0) - _1714)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1725 = 0.5 - _1698;
        float _1731 = min(_1697 + 1.0, mistUpward.w - 1.0);
        vec4 _1756;
        do
        {
            if (_1731 < 0.0)
            {
                _1756 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1746 = mistTile.xy * 0.5;
            _1756 = textureLod(mistMap, (vec2(_1731 - mistTile.z * trunc(_1731 / mistTile.z), floor(_1731 / mistTile.z)) + clamp(_1686, _1746, vec2(1.0) - _1746)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1757 = 0.5 + _1698;
        vec4 _1785;
        do
        {
            if (_1697 < 0.0)
            {
                _1785 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1775 = mistTile.xy * 0.5;
            _1785 = textureLod(mistMap, (vec2(_1697 - mistTile.z * trunc(_1697 / mistTile.z), floor(_1697 / mistTile.z)) + clamp(_1686, _1775, vec2(1.0) - _1775)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1790 = ((_1724 * ((0.5 * _1725) * _1725)) + (_1785 * (0.75 - (_1698 * _1698)))) + (_1756 * ((0.5 * _1757) * _1757));
        _1795 = (_1661 * _1790.w) + _1790.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1795, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _235.w);
}
