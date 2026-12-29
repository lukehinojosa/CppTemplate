// Made from lit_plain_capsules.frag.hlsl by tools/build_shaders.py; edit that file instead. 68a7b18a039a9bfd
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
uniform vec4 surfaceWet;
uniform float surfaceWetness;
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
    vec4 _232 = texture(texture0, pass_TEXCOORD1);
    vec4 _237 = (_232 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _238 = _237.xyz;
    vec3 _243 = _238 * ((_238 * ((_238 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _248 = normalize(pass_TEXCOORD3);
    vec3 _252 = normalize(viewPos - pass_TEXCOORD0);
    float _265;
    if ((surfaceMaps & 1) != 0)
    {
        _265 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _265 = surfaceNumbers.x;
    }
    float _276;
    if ((surfaceMaps & 4) != 0)
    {
        _276 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _276 = surfaceNumbers.y;
    }
    float _286;
    if ((surfaceMaps & 8) != 0)
    {
        _286 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _286 = 1.0;
    }
    vec3 _338;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _301 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _302 = dFdx(pass_TEXCOORD1);
        vec2 _303 = dFdy(pass_TEXCOORD1);
        vec3 _304 = dFdx(pass_TEXCOORD0);
        vec3 _306 = cross(dFdy(pass_TEXCOORD0), _248);
        vec3 _307 = cross(_248, _304);
        vec3 _312 = (_306 * _302.x) + (_307 * _303.x);
        vec3 _317 = (_306 * _302.y) + (_307 * _303.y);
        float _326 = inversesqrt(max(max(dot(_312, _312), dot(_317, _317)), 9.9999996826552253889678874634872e-21)) * ((dot(_304, _306) < 0.0) ? (-1.0) : 1.0);
        _338 = normalize((((_312 * _326) * _301.x) - ((_317 * _326) * _301.y)) + (_248 * _301.z));
    }
    else
    {
        _338 = _248;
    }
    vec3 _386;
    float _387;
    if (surfaceWetness > 0.0)
    {
        vec3 _344 = pass_TEXCOORD0 * 9.0;
        float _345 = _344.x;
        float _346 = _344.z;
        float _354 = _344.y;
        float _379 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_345 + (2.099999904632568359375 * sin(_346 * 0.699999988079071044921875))) + sin((_346 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_345 * 0.800000011920928955078125) + _354)))) + (0.5 * sin(((_345 + _346) * 2.900000095367431640625) + (_354 * 2.0)))) * 0.01200000010430812835693359375)));
        _386 = _243 * mix(1.0, 0.5, _379 * (1.0 - _265));
        _387 = mix(_276, min(_276, 0.180000007152557373046875), _379);
    }
    else
    {
        _386 = _243;
        _387 = _276;
    }
    float _388 = clamp(_387, 0.07999999821186065673828125, 1.0);
    vec3 _389 = dFdx(_338);
    vec3 _390 = dFdy(_338);
    float _395 = _388 * _388;
    float _401 = sqrt(sqrt(clamp((_395 * _395) + min(0.25 * (dot(_389, _389) + dot(_390, _390)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _403 = _386 * (1.0 - _265);
    vec3 _410 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _386, vec3(_265));
    vec3 _415 = normalize(sunDirection);
    float _416 = _401 * _401;
    float _417 = max(_416, 0.02999999932944774627685546875);
    vec3 _418 = _338 * _338;
    float _424 = _418.x;
    float _431 = _418.y;
    float _439 = _418.z;
    vec3 _442 = (((ambientCube[int(_338.x < 0.0)] * _424) + (ambientCube[(_338.y < 0.0) ? 3 : 2] * _431)) + (ambientCube[(_338.z < 0.0) ? 5 : 4] * _439)).xyz;
    float _490;
    vec3 _491;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _451 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _456 = _248 * _248;
        vec3 _484 = ((_451 * _451) * bakedRange) * clamp(_442 / max((((ambientCube[int(_248.x < 0.0)] * _456.x) + (ambientCube[(_248.y < 0.0) ? 3 : 2] * _456.y)) + (ambientCube[(_248.z < 0.0) ? 5 : 4] * _456.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _490 = clamp(dot(_484, vec3(0.333000004291534423828125)) / max(dot(_442, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _491 = _484;
    }
    else
    {
        _490 = 1.0;
        _491 = _442;
    }
    vec3 _497 = reflect(-_252, _338);
    vec4 _499 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _401) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _500 = _499.x;
    vec2 _510 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_500 * _500, exp2((-9.27999973297119140625) * max(dot(_338, _252), 0.001000000047497451305389404296875))) * _500) + _499.y)) + _499.zw;
    float _521;
    _521 = 0.0;
    float _522;
    int _524 = 0;
    for (;;)
    {
        bool _534;
        if (_524 < 16)
        {
            _534 = _524 < capsuleCount;
        }
        else
        {
            _534 = false;
        }
        if (_534)
        {
            vec3 _539 = capsuleBodies[_524].xyz - pass_TEXCOORD0;
            if (dot(_539, _539) > (capsuleBodies[_524].w * capsuleBodies[_524].w))
            {
                _522 = _521;
                int _525 = _524 + 1;
                _521 = _522;
                _524 = _525;
                continue;
            }
            int _549 = int(capsuleParts[_524].x);
            int _552 = int(capsuleParts[_524].y);
            float _554;
            _554 = _521;
            float _555;
            int _557 = _549;
            for (;;)
            {
                bool _566;
                if (_557 < (_549 + _552))
                {
                    _566 = _557 < 96;
                }
                else
                {
                    _566 = false;
                }
                if (_566)
                {
                    vec3 _576 = ((capsuleFrom[_557].xyz + capsuleTo[_557].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_576, _576) < (capsuleTo[_557].w * capsuleTo[_557].w))
                    {
                        vec3 _585 = capsuleFrom[_557].xyz - pass_TEXCOORD0;
                        vec3 _586 = capsuleTo[_557].xyz - pass_TEXCOORD0;
                        vec3 _587 = _586 - _585;
                        float _589 = max(dot(_587, _587), 9.9999999392252902907785028219223e-09);
                        float _592 = (-dot(_585, _587)) / _589;
                        vec3 _595 = _585 + (_587 * clamp(_592, 0.0, 1.0));
                        float _597 = max(length(_595), capsuleFrom[_557].w);
                        float _602 = inversesqrt(_589);
                        vec3 _603 = _587 * _602;
                        float _605 = max(length(_585), capsuleFrom[_557].w);
                        float _607 = max(length(_586), capsuleFrom[_557].w);
                        float _633 = capsuleTo[_557].w - ((0.5 * _589) * _602);
                        _555 = _554 + ((clamp((((dot(_338, _585) / _605) + (dot(_338, _586) / _607)) + ((2.0 * dot(_338, _595)) / _597)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _597) * _597) / max(_633 * _633, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_557].w * capsuleFrom[_557].w) / (_597 * _597)) + (((0.6366198062896728515625 * capsuleFrom[_557].w) / max(length(_585 + (_587 * _592)), capsuleFrom[_557].w)) * abs((dot(_586, _603) / _607) - (dot(_585, _603) / _605)))));
                    }
                    else
                    {
                        _555 = _554;
                    }
                    _554 = _555;
                    _557++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _522 = _554;
            int _525 = _524 + 1;
            _521 = _522;
            _524 = _525;
            continue;
        }
        else
        {
            break;
        }
    }
    float _647 = _286 * exp(-_521);
    vec3 _697;
    do
    {
        if (bakedRange > 0.0)
        {
            vec3 _656 = _497 * _497;
            _697 = (((ambientCube[int(_497.x < 0.0)] * _656.x) + (ambientCube[(_497.y < 0.0) ? 3 : 2] * _656.y)) + (ambientCube[(_497.z < 0.0) ? 5 : 4] * _656.z)).xyz;
            break;
        }
        float _685 = _497.y;
        _697 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_685, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _416, 0.0199999995529651641845703125 + _416, _685)));
        break;
    } while(false);
    vec3 _701 = (((_491 * (1.0 + surfaceMoreSky)) * _403) + ((_697 * _490) * ((_410 * _510.x) + vec3(_510.y * clamp(50.0 * _410.y, 0.0, 1.0))))) * _647;
    vec3 _733;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _707 = -_338;
        _733 = _701 + ((((((ambientCube[int(_707.x < 0.0)] * _424) + (ambientCube[(_707.y < 0.0) ? 3 : 2] * _431)) + (ambientCube[(_707.z < 0.0) ? 5 : 4] * _439)).xyz * surfaceGlow.w) * _403) * _647);
    }
    else
    {
        _733 = _701;
    }
    vec3 _1224;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _748;
        int _752;
        float _979;
        do
        {
            _748 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _749 = dFdx(_748);
            vec3 _750 = dFdy(_748);
            _752 = shadowsEnabled;
            if (_752 == 0)
            {
                _979 = 0.0;
                break;
            }
            float _756 = dot(_248, _415);
            if (_756 <= 0.0)
            {
                _979 = 1.0;
                break;
            }
            if (_748.z > 1.0)
            {
                _979 = 0.0;
                break;
            }
            float _767 = 1.0 - (32.0 * shadowTexel);
            vec2 _771 = _748.xy - vec2(0.5);
            vec2 _776 = abs((_771 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _780 = max(_776.x, _776.y) * 2.0;
            bool _787;
            if (_780 >= _767)
            {
                _787 = shadowCount > 1;
            }
            else
            {
                _787 = false;
            }
            int _788 = int(_787);
            bool _789 = false;
            bool _790 = true;
            float _806;
            if (!_787)
            {
                _806 = _780;
            }
            else
            {
                vec2 _801 = abs((_771 * shadowAreas[1].x) + shadowAreas[1].yz);
                _806 = max(_801.x, _801.y) * 2.0;
            }
            if (_806 >= _767)
            {
                _979 = 0.0;
                break;
            }
            float _815 = _749.x;
            float _816 = _750.y;
            float _818 = _749.y;
            float _819 = _750.x;
            float _822 = _749.z;
            float _824 = _750.z;
            vec3 _854 = vec3(_749.xy * shadowAreas[_788].x, _822);
            vec3 _859 = vec3(_750.xy * shadowAreas[_788].x, _824);
            int _862 = 0;
            int _863 = 0;
            float _869 = shadowTexel * 0.75;
            float _870 = _748.z - ((shadowTexelDepth / shadowAreas[_788].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_756 * _756, 1.0)) / _756, ((length(vec2((_822 * _816) - (_818 * _824), (_815 * _824) - (_822 * _819))) / max(abs((_815 * _816) - (_818 * _819)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _876 = abs(_854.xy) + abs(_859.xy);
            float _880 = max(max(_876.x, _876.y), 1.0000000116860974230803549289703e-07);
            float _883 = min(1.0, (10.0 * shadowTexel) / _880);
            float _884 = 0.560000002384185791015625 * _883;
            vec3 _885 = _854 * _884;
            float _886 = 0.189999997615814208984375 * _883;
            vec3 _887 = _854 * _886;
            vec3 _888 = _859 * _884;
            vec3 _889 = _859 * _886;
            float _891 = shadowTexel * (-0.75);
            vec3 _893 = (_887 + _888) + vec3(_891, _891, 0.0);
            vec2 _897 = vec2(float(_788 - 2 * (_788 / 2)), 0.0) + vec3(((_771 * shadowAreas[_788].x) + vec2(0.5)) + shadowAreas[_788].yz, _870).xy;
            vec3 _910 = (_885 - _889) + vec3(_869, _891, 0.0);
            vec3 _924 = (_889 - _885) + vec3(_891, _869, 0.0);
            vec3 _938 = (vec3(_869, _869, 0.0) - _887) - _888;
            float _951 = 2.5 * shadowTexel;
            float _962 = clamp(((((((textureLod(shadowMap, vec3((_897 + _893.xy) * shadowSpace, _870 + min(_893.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_897 + _910.xy) * shadowSpace, _870 + min(_910.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_897 + _924.xy) * shadowSpace, _870 + min(_924.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_897 + _938.xy) * shadowSpace, _870 + min(_938.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _951 / clamp(1.5 * _880, shadowTexel * 0.3125, _951), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _963 = 2;
            int _964 = 1;
            float _978;
            if ((_787 ? 2 : 1) < shadowCount)
            {
                _978 = 1.0 - _962;
            }
            else
            {
                _978 = (1.0 - _962) * clamp((_767 - _806) * 8.3333339691162109375, 0.0, 1.0);
            }
            _979 = _978;
            break;
        } while(false);
        float _980 = 1.0 - _979;
        bool _987;
        if (_752 != 0)
        {
            _987 = shadowCount == 0;
        }
        else
        {
            _987 = true;
        }
        bool _993;
        if (!_987)
        {
            _993 = _748.z > 1.0;
        }
        else
        {
            _993 = true;
        }
        bool _1018;
        if (!_993)
        {
            int _999 = shadowCount - 1;
            vec2 _1008 = abs(((_748.xy - vec2(0.5)) * shadowAreas[_999].x) + shadowAreas[_999].yz);
            _1018 = (max(_1008.x, _1008.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1018 = true;
        }
        float _1142;
        if (_1018)
        {
            float _1024 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1026;
            _1026 = 1.0;
            float _1027;
            int _1029 = 0;
            for (;;)
            {
                bool _1039;
                if (_1029 < 16)
                {
                    _1039 = _1029 < capsuleCount;
                }
                else
                {
                    _1039 = false;
                }
                if (_1039)
                {
                    vec3 _1044 = capsuleBodies[_1029].xyz - pass_TEXCOORD0;
                    vec3 _1048 = _1044 - (_415 * clamp(dot(_1044, _415), 0.0, 10000.0));
                    if (dot(_1048, _1048) > (capsuleParts[_1029].z * capsuleParts[_1029].z))
                    {
                        _1027 = _1026;
                        int _1030 = _1029 + 1;
                        _1026 = _1027;
                        _1029 = _1030;
                        continue;
                    }
                    int _1058 = int(capsuleParts[_1029].x);
                    int _1061 = int(capsuleParts[_1029].y);
                    float _1063;
                    _1063 = _1026;
                    float _1064;
                    int _1066 = _1058;
                    for (;;)
                    {
                        bool _1075;
                        if (_1066 < (_1058 + _1061))
                        {
                            _1075 = _1066 < 96;
                        }
                        else
                        {
                            _1075 = false;
                        }
                        if (_1075)
                        {
                            float _1140;
                            do
                            {
                                vec3 _1083 = capsuleFrom[_1066].xyz - pass_TEXCOORD0;
                                vec3 _1087 = capsuleTo[_1066].xyz - capsuleFrom[_1066].xyz;
                                float _1089 = max(dot(_1087, _1087), 9.9999999392252902907785028219223e-09);
                                float _1090 = dot(_415, _1087);
                                float _1092 = dot(_1087, _1083);
                                float _1094 = _1089 - (_1090 * _1090);
                                vec3 _1099 = _1083 + (_1087 * clamp((-_1092) / _1089, 0.0, 1.0));
                                if (dot(_1099, _1099) < ((2.25 * capsuleFrom[_1066].w) * capsuleFrom[_1066].w))
                                {
                                    _1140 = 1.0;
                                    break;
                                }
                                float _1115;
                                if (_1094 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1115 = clamp(((dot(_415, _1083) * _1089) - (_1090 * _1092)) / _1094, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1115 = 0.0;
                                }
                                vec3 _1121 = _1083 + (_1087 * clamp(((_1090 * _1115) - _1092) / _1089, 0.0, 1.0));
                                float _1123 = clamp(dot(_415, _1121), 0.0, 10000.0);
                                float _1124 = max(_1123, capsuleFrom[_1066].w);
                                float _1128 = length(_1121 - (_415 * _1123)) / _1124;
                                float _1129 = capsuleFrom[_1066].w / _1124;
                                _1140 = 1.0 - clamp((min(_1128 + _1129, _1024) - max(_1128 - _1129, -_1024)) / (2.0 * _1024), 0.0, 1.0);
                                break;
                            } while(false);
                            _1064 = _1063 * _1140;
                            _1063 = _1064;
                            _1066++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1027 = _1063;
                    int _1030 = _1029 + 1;
                    _1026 = _1027;
                    _1029 = _1030;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1142 = _980 * _1026;
        }
        else
        {
            _1142 = _980;
        }
        float _1143 = dot(_338, _415);
        vec3 _1146 = normalize(_415 + _252);
        vec3 _1147 = cross(_338, _1146);
        float _1149 = clamp(dot(_415, _1146), 0.0, 1.0);
        float _1152 = clamp(dot(_338, _1146), 0.0, 1.0) * _417;
        float _1156 = _417 / (dot(_1147, _1147) + (_1152 * _1152));
        float _1220;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1220 = 1.0;
                break;
            }
            vec2 _1197 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1199 = abs(_1197 - vec2(0.5));
            _1220 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1197, 0.0).x, clamp((0.5 - max(_1199.x, _1199.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1224 = _733 + ((((sunColor * clamp(_1143, 0.0, 1.0)) * (_403 + (_410 * min((_1156 * _1156) / (max(_1149 * _1149, 0.100000001490116119384765625) * ((_417 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _403) * (surfaceGlow.w * clamp(-_1143, 0.0, 1.0)))) * (_1142 * _1220));
    }
    else
    {
        _1224 = _733;
    }
    vec3 _1226;
    _1226 = _1224;
    vec3 _1227;
    int _1229 = 0;
    for (;;)
    {
        bool _1239;
        if (_1229 < 32)
        {
            _1239 = _1229 < lightCount;
        }
        else
        {
            _1239 = false;
        }
        if (_1239)
        {
            vec3 _1244 = lightPlace[_1229].xyz - pass_TEXCOORD0;
            float _1245 = dot(_1244, _1244);
            float _1248 = lightPlace[_1229].w * lightPlace[_1229].w;
            if (_1245 < _1248)
            {
                int _1260 = int(lightColor[_1229].w) & 3;
                vec3 _1273;
                if (_1260 >= 2)
                {
                    _1273 = _1244 + (lightSide[_1229].xyz * clamp((-dot(_1244, lightSide[_1229].xyz)) / max(dot(lightSide[_1229].xyz, lightSide[_1229].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1273 = _1244;
                }
                float _1274 = dot(_1273, _1273);
                vec3 _1277 = _1273 * inversesqrt(max(_1274, 9.9999999747524270787835121154785e-07));
                float _1278 = _1245 / _1248;
                float _1281 = clamp(1.0 - (_1278 * _1278), 0.0, 1.0);
                float _1287 = (_1281 * _1281) / max(_1274, max(lightAim[_1229].w * lightAim[_1229].w, 0.00999999977648258209228515625));
                float _1311;
                if (_1260 == 1)
                {
                    float _1299 = clamp((dot(-_1277, lightAim[_1229].xyz) - lightSide[_1229].x) * lightSide[_1229].y, 0.0, 1.0);
                    _1311 = _1287 * (_1299 * _1299);
                }
                else
                {
                    float _1310;
                    if (_1260 == 2)
                    {
                        _1310 = _1287 * clamp(-dot(_1277, lightAim[_1229].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1310 = _1287;
                    }
                    _1311 = _1310;
                }
                bvec3 _1320 = bvec3((int(lightColor[_1229].w) & 64) != 0);
                vec3 _1325 = normalize(_1277 + _252);
                vec3 _1326 = cross(_338, _1325);
                float _1328 = clamp(dot(_1277, _1325), 0.0, 1.0);
                float _1331 = clamp(dot(_338, _1325), 0.0, 1.0) * _417;
                float _1335 = _417 / (dot(_1326, _1326) + (_1331 * _1331));
                vec3 _1347 = (min(lightColor[_1229].xyz * _1311, vec3(1000.0)) * clamp(dot(_338, _1277), 0.0, 1.0)) * (vec3(_1320.x ? vec3(0.0).x : _403.x, _1320.y ? vec3(0.0).y : _403.y, _1320.z ? vec3(0.0).z : _403.z) + (_410 * min((_1335 * _1335) / (max(_1328 * _1328, 0.100000001490116119384765625) * ((_417 * 4.0) + 2.0)), 64.0)));
                bool _1353;
                if (lightColor[_1229].w >= 128.0)
                {
                    _1353 = any(greaterThan(_1347, vec3(0.0)));
                }
                else
                {
                    _1353 = false;
                }
                vec3 _1482;
                if (_1353)
                {
                    float _1357 = max(length(_1244), 0.001000000047497451305389404296875);
                    vec3 _1359 = _1244 / vec3(_1357);
                    float _1364 = max(max(lightAim[_1229].w, 0.0199999995529651641845703125) / _1357, 0.00200000009499490261077880859375);
                    float _1366;
                    _1366 = 1.0;
                    float _1367;
                    int _1369 = 0;
                    for (;;)
                    {
                        bool _1379;
                        if (_1369 < 16)
                        {
                            _1379 = _1369 < capsuleCount;
                        }
                        else
                        {
                            _1379 = false;
                        }
                        if (_1379)
                        {
                            vec3 _1384 = capsuleBodies[_1369].xyz - pass_TEXCOORD0;
                            vec3 _1388 = _1384 - (_1359 * clamp(dot(_1384, _1359), 0.0, _1357));
                            if (dot(_1388, _1388) > (capsuleParts[_1369].z * capsuleParts[_1369].z))
                            {
                                _1367 = _1366;
                                int _1370 = _1369 + 1;
                                _1366 = _1367;
                                _1369 = _1370;
                                continue;
                            }
                            int _1398 = int(capsuleParts[_1369].x);
                            int _1401 = int(capsuleParts[_1369].y);
                            float _1403;
                            _1403 = _1366;
                            float _1404;
                            int _1406 = _1398;
                            for (;;)
                            {
                                bool _1415;
                                if (_1406 < (_1398 + _1401))
                                {
                                    _1415 = _1406 < 96;
                                }
                                else
                                {
                                    _1415 = false;
                                }
                                if (_1415)
                                {
                                    float _1480;
                                    do
                                    {
                                        vec3 _1423 = capsuleFrom[_1406].xyz - pass_TEXCOORD0;
                                        vec3 _1427 = capsuleTo[_1406].xyz - capsuleFrom[_1406].xyz;
                                        float _1429 = max(dot(_1427, _1427), 9.9999999392252902907785028219223e-09);
                                        float _1430 = dot(_1359, _1427);
                                        float _1432 = dot(_1427, _1423);
                                        float _1434 = _1429 - (_1430 * _1430);
                                        vec3 _1439 = _1423 + (_1427 * clamp((-_1432) / _1429, 0.0, 1.0));
                                        if (dot(_1439, _1439) < ((2.25 * capsuleFrom[_1406].w) * capsuleFrom[_1406].w))
                                        {
                                            _1480 = 1.0;
                                            break;
                                        }
                                        float _1455;
                                        if (_1434 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1455 = clamp(((dot(_1359, _1423) * _1429) - (_1430 * _1432)) / _1434, 0.0, _1357);
                                        }
                                        else
                                        {
                                            _1455 = 0.0;
                                        }
                                        vec3 _1461 = _1423 + (_1427 * clamp(((_1430 * _1455) - _1432) / _1429, 0.0, 1.0));
                                        float _1463 = clamp(dot(_1359, _1461), 0.0, _1357);
                                        float _1464 = max(_1463, capsuleFrom[_1406].w);
                                        float _1468 = length(_1461 - (_1359 * _1463)) / _1464;
                                        float _1469 = capsuleFrom[_1406].w / _1464;
                                        _1480 = 1.0 - clamp((min(_1468 + _1469, _1364) - max(_1468 - _1469, -_1364)) / (2.0 * _1364), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1404 = _1403 * _1480;
                                    _1403 = _1404;
                                    _1406++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1367 = _1403;
                            int _1370 = _1369 + 1;
                            _1366 = _1367;
                            _1369 = _1370;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1482 = _1347 * _1366;
                }
                else
                {
                    _1482 = _1347;
                }
                _1227 = _1226 + _1482;
            }
            else
            {
                _1227 = _1226;
            }
            _1226 = _1227;
            _1229++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1502;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1495 = texture(texture5, pass_TEXCOORD1).xyz;
        _1502 = surfaceGlow.xyz * (_1495 * ((_1495 * ((_1495 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1502 = surfaceGlow.xyz;
    }
    vec3 _1506 = (_1226 + _1502) * exposure;
    vec3 _1579;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1579 = _1506;
            break;
        }
        vec3 _1514 = pass_TEXCOORD0 - viewPos;
        float _1516 = max(length(_1514), 0.001000000047497451305389404296875);
        float _1518 = dot(_1514, sunDirection) / _1516;
        float _1521 = airAhead * airAhead;
        float _1527 = inversesqrt(max((1.0 + _1521) - ((2.0 * airAhead) * _1518), 9.9999997473787516355514526367188e-05));
        float _1556 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1559 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1560 = _1559 - _1556;
        float _1574;
        if (abs(_1560) > 0.001000000047497451305389404296875)
        {
            _1574 = (exp(-_1556) - exp(-_1559)) / _1560;
        }
        else
        {
            _1574 = exp(-_1556);
        }
        _1579 = mix(((airEven * (1.0 + (_1518 * _1518))) + (airForward * ((((1.0 - _1521) * _1527) * _1527) * _1527))) + airAround, _1506, exp((-airHides) * (_1516 * _1574)));
        break;
    } while(false);
    vec3 _1617;
    if (isUnbounded != 0)
    {
        _1617 = _1579;
    }
    else
    {
        vec3 _1616;
        do
        {
            float _1592 = max(_1579.x, max(_1579.y, _1579.z));
            if (_1592 < 0.7599999904632568359375)
            {
                _1616 = _1579;
                break;
            }
            float _1598 = 1.0 - (0.0576000027358531951904296875 / (_1592 + (-0.519999980926513671875)));
            _1616 = mix(mix(vec3(_1598), (_1579 * _1598) / vec3(_1592), vec3(1.0 / ((0.1500000059604644775390625 * (_1592 - _1598)) + 1.0))), mix(_1579, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1579, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1579)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1617 = _1616;
    }
    vec3 _1689;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1689 = _1617;
            break;
        }
        vec3 _1625 = pass_TEXCOORD0 - viewPos;
        float _1630 = sqrt(dot(_1625, _1625) * dot(sunDirection.xz, sunDirection.xz));
        float _1639;
        if (_1630 > 9.9999997473787516355514526367188e-05)
        {
            _1639 = clamp(dot(_1625.xz, sunDirection.xz) / _1630, 0.0, 1.0);
        }
        else
        {
            _1639 = 0.0;
        }
        float _1666 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1669 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1670 = _1669 - _1666;
        float _1684;
        if (abs(_1670) > 0.001000000047497451305389404296875)
        {
            _1684 = (exp(-_1666) - exp(-_1669)) / _1670;
        }
        else
        {
            _1684 = exp(-_1666);
        }
        _1689 = mix(mix(fogColor, fogSunColor, vec3(_1639)) + (fogGlow * pow(clamp(dot(normalize(_1625), sunDirection), 0.0, 1.0), 12.0)), _1617, vec3(exp(((-fogThickness) * length(_1625)) * _1684)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1689, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _237.w);
}
