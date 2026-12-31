// Made from lit_solid.frag.hlsl by tools/build_shaders.py; edit that file instead. 53b6df07a354290a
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
uniform vec4 waterLightPlaces[4];
uniform vec4 waterTiles[4];
uniform vec4 waterTakes[4];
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
uniform sampler2D nookMap;
uniform sampler2D waterLightMap;
uniform sampler2D waterPatternMap;
uniform sampler2D bakedMap;
uniform sampler2D reflectionMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
uniform sampler2DShadow lightShadowMap;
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
    vec4 _324 = texture(texture0, pass_TEXCOORD1);
    vec3 _341 = vec4(mix(vec3(1.0), (_324 * colDiffuse).xyz, vec3(clamp(pass_TEXCOORD2.w, 0.0, 1.0))) * clamp(pass_TEXCOORD2.xyz, vec3(0.0), vec3(1.0)), 1.0).xyz;
    vec3 _346 = _341 * ((_341 * ((_341 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _351 = normalize(pass_TEXCOORD3);
    vec3 _355 = normalize(viewPos - pass_TEXCOORD0);
    float _368;
    if ((surfaceMaps & 1) != 0)
    {
        _368 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _368 = surfaceNumbers.x;
    }
    float _379;
    if ((surfaceMaps & 4) != 0)
    {
        _379 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _379 = surfaceNumbers.y;
    }
    float _389;
    if ((surfaceMaps & 8) != 0)
    {
        _389 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _389 = 1.0;
    }
    vec3 _441;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _404 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _405 = dFdx(pass_TEXCOORD1);
        vec2 _406 = dFdy(pass_TEXCOORD1);
        vec3 _407 = dFdx(pass_TEXCOORD0);
        vec3 _409 = cross(dFdy(pass_TEXCOORD0), _351);
        vec3 _410 = cross(_351, _407);
        vec3 _415 = (_409 * _405.x) + (_410 * _406.x);
        vec3 _420 = (_409 * _405.y) + (_410 * _406.y);
        float _429 = inversesqrt(max(max(dot(_415, _415), dot(_420, _420)), 9.9999996826552253889678874634872e-21)) * ((dot(_407, _409) < 0.0) ? (-1.0) : 1.0);
        _441 = normalize((((_415 * _429) * _404.x) - ((_420 * _429) * _404.y)) + (_351 * _404.z));
    }
    else
    {
        _441 = _351;
    }
    vec3 _489;
    float _490;
    if (surfaceWetness > 0.0)
    {
        vec3 _447 = pass_TEXCOORD0 * 9.0;
        float _448 = _447.x;
        float _449 = _447.z;
        float _457 = _447.y;
        float _482 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_448 + (2.099999904632568359375 * sin(_449 * 0.699999988079071044921875))) + sin((_449 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_448 * 0.800000011920928955078125) + _457)))) + (0.5 * sin(((_448 + _449) * 2.900000095367431640625) + (_457 * 2.0)))) * 0.01200000010430812835693359375)));
        _489 = _346 * mix(1.0, 0.5, _482 * (1.0 - _368));
        _490 = mix(_379, min(_379, 0.180000007152557373046875), _482);
    }
    else
    {
        _489 = _346;
        _490 = _379;
    }
    float _491 = clamp(_490, 0.07999999821186065673828125, 1.0);
    vec3 _492 = dFdx(_441);
    vec3 _493 = dFdy(_441);
    float _498 = _491 * _491;
    float _504 = sqrt(sqrt(clamp((_498 * _498) + min(0.25 * (dot(_492, _492) + dot(_493, _493)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _506 = _489 * (1.0 - _368);
    float _515 = max(dot(_441, _355), 0.001000000047497451305389404296875);
    vec3 _516 = pass_TEXCOORD0 - viewPos;
    float _519 = dot(_516, viewForward);
    float _577;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _577 = 1.0;
            break;
        }
        vec2 _534 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _535 = floor(_534);
        vec2 _536 = _534 - _535;
        float _538;
        float _541;
        _538 = 0.0;
        _541 = 0.0;
        for (int _543 = 0; _543 < 4; )
        {
            vec2 _551 = vec2(float(_543 - 2 * (_543 / 2)), float(_543 / 2));
            vec4 _560 = textureLod(nookMap, ((_535 + _551) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _562 = mix(vec2(1.0) - _536, _536, _551);
            float _573 = ((_562.x * _562.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_560.y - _519) / max(_519, 0.100000001490116119384765625)));
            _538 += _573;
            _541 += (_560.x * _573);
            _543++;
            continue;
        }
        _577 = _541 / _538;
        break;
    } while(false);
    vec3 _580 = normalize(sunDirection);
    vec2 _582 = dFdx(pass_TEXCOORD0.xz);
    vec2 _583 = dFdy(pass_TEXCOORD0.xz);
    vec3 _816;
    vec3 _817;
    float _818;
    do
    {
        vec4 _587;
        vec4 _590;
        int _592;
        float _594;
        float _596;
        float _598;
        _587 = vec4(0.0);
        _590 = vec4(0.0);
        _592 = 0;
        _594 = 0.0;
        _596 = 0.0;
        _598 = 1.0;
        vec4 _588;
        vec4 _591;
        int _593;
        float _595;
        float _597;
        float _599;
        for (int _600 = 0; _600 < 4; _587 = _588, _590 = _591, _592 = _593, _594 = _595, _596 = _597, _598 = _599, _600++)
        {
            bool _612;
            if (waterLightPlaces[_600].z > 0.0)
            {
                _612 = _598 < 0.00999999977648258209228515625;
            }
            else
            {
                _612 = true;
            }
            if (_612)
            {
                break;
            }
            vec2 _617 = (pass_TEXCOORD0.xz - waterLightPlaces[_600].xy) * waterLightPlaces[_600].z;
            if (all(lessThanEqual(abs(_617 - vec2(0.5)), vec2(0.500500023365020751953125))))
            {
                vec4 _638 = textureLod(waterLightMap, waterTiles[_600].xy + clamp(_617 * waterTiles[_600].z, vec2(waterTiles[_600].w), vec2(waterTiles[_600].z - waterTiles[_600].w)), 0.0);
                float _639 = _638.w;
                float _651;
                if (_639 >= 0.5)
                {
                    _651 = ((_638.y / _639) + waterLightPlaces[_600].w) - pass_TEXCOORD0.y;
                }
                else
                {
                    _651 = 0.0;
                }
                float _663;
                if (_651 > 0.0)
                {
                    _663 = (_598 * clamp(_638.z / _639, 0.0, 1.0)) * clamp(_651 * 12.0, 0.0, 1.0);
                }
                else
                {
                    _663 = 0.0;
                }
                bool _671 = _663 > _594;
                bvec4 _672 = bvec4(_671);
                _588 = vec4(_672.x ? waterLightPlaces[_600].x : _587.x, _672.y ? waterLightPlaces[_600].y : _587.y, _672.z ? waterLightPlaces[_600].z : _587.z, _672.w ? waterLightPlaces[_600].w : _587.w);
                _591 = _590 + (waterTakes[_600] * _663);
                _593 = _671 ? _600 : _592;
                _595 = max(_594, _663);
                _597 = _596 + (_651 * _663);
                _599 = _598 - _663;
            }
            else
            {
                _588 = _587;
                _591 = _590;
                _593 = _592;
                _595 = _594;
                _597 = _596;
                _599 = _598;
            }
        }
        bool _680;
        if (_596 > 0.0)
        {
            _680 = _594 <= 0.0;
        }
        else
        {
            _680 = true;
        }
        if (_680)
        {
            _816 = vec3(1.0);
            _817 = vec3(1.0);
            _818 = 1.0;
            break;
        }
        vec4 _685 = _590 / vec4(1.0 - _598);
        vec3 _693 = refract(-normalize(vec3(_580.x, max(_580.y, 0.0500000007450580596923828125), _580.z)), vec3(0.0, 1.0, 0.0), 0.750187575817108154296875);
        float _695 = _693.y;
        vec2 _699 = pass_TEXCOORD0.xz + ((_693.xz / vec2(_695)) * _596);
        vec4 _730 = textureGrad(waterPatternMap, _699 * vec2(0.4000000059604644775390625), _582 * vec2(0.4000000059604644775390625), _583 * vec2(0.4000000059604644775390625));
        float _734 = log2(max(_596 * 0.87999999523162841796875, 0.001000000047497451305389404296875) * 8.3333339691162109375);
        float _735 = _734 * 0.666666686534881591796875;
        float _746 = _730.w;
        float _749 = _730.x;
        float _757 = log2(max(_596, 0.001000000047497451305389404296875) * 8.3333339691162109375);
        float _758 = _757 * 0.666666686534881591796875;
        float _779 = log2(max(_596 * 1.13999998569488525390625, 0.001000000047497451305389404296875) * 8.3333339691162109375);
        float _780 = _779 * 0.666666686534881591796875;
        vec3 _802 = max(mix(vec3(1.0), vec3((dot(_730, clamp(vec4(1.0) - abs(vec4(_735) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_735 - 3.0, 0.0, 1.0) * _746)) + (clamp(_734 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _749, clamp(_596 * 7.3333339691162109375, 0.0, 1.0))), (dot(_730, clamp(vec4(1.0) - abs(vec4(_758) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_758 - 3.0, 0.0, 1.0) * _746)) + (clamp(_757 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _749, clamp(_596 * 8.3333339691162109375, 0.0, 1.0))), (dot(_730, clamp(vec4(1.0) - abs(vec4(_780) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_780 - 3.0, 0.0, 1.0) * _746)) + (clamp(_779 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _749, clamp(_596 * 9.50000095367431640625, 0.0, 1.0)))), vec3(_685.w)), vec3(0.0));
        vec3 _804 = _685.xyz;
        _816 = (_802 * mix(1.0, textureLod(waterLightMap, waterTiles[_592].xy + clamp(clamp((_699 - _587.xy) * _587.z, vec2(0.0), vec2(1.0)) * waterTiles[_592].z, vec2(waterTiles[_592].w), vec2(waterTiles[_592].z - waterTiles[_592].w)), 0.0).x, clamp(_596 * 10.0, 0.0, 1.0))) * exp(_804 * (_596 / _695));
        _817 = exp((_804 * (-1.2000000476837158203125)) * _596);
        _818 = 1.0 - (0.89999997615814208984375 * clamp(_596 * 100.0, 0.0, 1.0));
        break;
    } while(false);
    vec3 _819 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _489, vec3(_368)) * _818;
    bool _821 = (surfaceMaps & 32) != 0;
    float _826;
    if (_821)
    {
        _826 = mix(1.0, _577, 0.5);
    }
    else
    {
        _826 = _577;
    }
    float _827 = min(_389, _826);
    vec3 _828 = _441 * _441;
    bool _830 = _441.x < 0.0;
    float _834 = _828.x;
    bool _837 = _441.y < 0.0;
    float _841 = _828.y;
    bool _845 = _441.z < 0.0;
    float _849 = _828.z;
    vec3 _852 = (((ambientCube[int(_830)] * _834) + (ambientCube[_837 ? 3 : 2] * _841)) + (ambientCube[_845 ? 5 : 4] * _849)).xyz;
    vec3 _893;
    if (_821)
    {
        vec3 _859 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _860 = _351 * _351;
        _893 = ((_859 * _859) * bakedRange) * clamp(_852 / max((((ambientCube[int(_351.x < 0.0)] * _860.x) + (ambientCube[(_351.y < 0.0) ? 3 : 2] * _860.y)) + (ambientCube[(_351.z < 0.0) ? 5 : 4] * _860.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _893 = _852;
    }
    bool _900 = capsuleCount > 0;
    float _1029;
    if (_900)
    {
        float _904;
        _904 = 0.0;
        float _905;
        int _907 = 0;
        for (;;)
        {
            bool _915;
            if (_907 < 16)
            {
                _915 = _907 < capsuleCount;
            }
            else
            {
                _915 = false;
            }
            if (_915)
            {
                vec3 _920 = capsuleBodies[_907].xyz - pass_TEXCOORD0;
                if (dot(_920, _920) > (capsuleBodies[_907].w * capsuleBodies[_907].w))
                {
                    _905 = _904;
                    int _908 = _907 + 1;
                    _904 = _905;
                    _907 = _908;
                    continue;
                }
                int _930 = int(capsuleParts[_907].x);
                int _933 = int(capsuleParts[_907].y);
                float _935;
                _935 = _904;
                float _936;
                int _938 = _930;
                for (;;)
                {
                    bool _947;
                    if (_938 < (_930 + _933))
                    {
                        _947 = _938 < 96;
                    }
                    else
                    {
                        _947 = false;
                    }
                    if (_947)
                    {
                        vec3 _957 = ((capsuleFrom[_938].xyz + capsuleTo[_938].xyz) * 0.5) - pass_TEXCOORD0;
                        if (dot(_957, _957) < (capsuleTo[_938].w * capsuleTo[_938].w))
                        {
                            vec3 _966 = capsuleFrom[_938].xyz - pass_TEXCOORD0;
                            vec3 _967 = capsuleTo[_938].xyz - pass_TEXCOORD0;
                            vec3 _968 = _967 - _966;
                            float _970 = max(dot(_968, _968), 9.9999999392252902907785028219223e-09);
                            float _973 = (-dot(_966, _968)) / _970;
                            vec3 _976 = _966 + (_968 * clamp(_973, 0.0, 1.0));
                            float _978 = max(length(_976), capsuleFrom[_938].w);
                            float _983 = inversesqrt(_970);
                            vec3 _984 = _968 * _983;
                            float _986 = max(length(_966), capsuleFrom[_938].w);
                            float _988 = max(length(_967), capsuleFrom[_938].w);
                            float _1014 = capsuleTo[_938].w - ((0.5 * _970) * _983);
                            _936 = _935 + ((clamp((((dot(_441, _966) / _986) + (dot(_441, _967) / _988)) + ((2.0 * dot(_441, _976)) / _978)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _978) * _978) / max(_1014 * _1014, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_938].w * capsuleFrom[_938].w) / (_978 * _978)) + (((0.6366198062896728515625 * capsuleFrom[_938].w) / max(length(_966 + (_968 * _973)), capsuleFrom[_938].w)) * abs((dot(_967, _984) / _988) - (dot(_966, _984) / _986)))));
                        }
                        else
                        {
                            _936 = _935;
                        }
                        _935 = _936;
                        _938++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _905 = _935;
                int _908 = _907 + 1;
                _904 = _905;
                _907 = _908;
                continue;
            }
            else
            {
                break;
            }
        }
        _1029 = _827 * exp(-_904);
    }
    else
    {
        _1029 = _827;
    }
    vec3 _1030 = (_893 * (1.0 + surfaceMoreSky)) * _817;
    vec3 _1032 = reflect(-_355, _441);
    float _1036 = clamp((_504 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _1038 = min(floor(_1036), 4.0);
    vec4 _1040;
    _1040 = vec4(0.0);
    vec4 _1041;
    int _1043 = 0;
    for (;;)
    {
        bool _1053;
        if (_1043 < 4)
        {
            _1053 = _1043 < roomCount;
        }
        else
        {
            _1053 = false;
        }
        if (_1053)
        {
            vec3 _1062 = roomHigh[_1043].xyz - pass_TEXCOORD0;
            vec3 _1063 = min(pass_TEXCOORD0 - roomLow[_1043].xyz, _1062);
            float _1069 = min(_1063.x, min(_1063.y, _1063.z)) + 0.0500000007450580596923828125;
            float _1074 = clamp(_1069 * 2.857142925262451171875, 0.0, 1.0) + ((_1069 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1074 <= 0.0)
            {
                _1041 = _1040;
                int _1044 = _1043 + 1;
                _1040 = _1041;
                _1043 = _1044;
                continue;
            }
            float _1078 = _1032.x;
            float _1085;
            if (_1078 < 0.0)
            {
                _1085 = min(_1078, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1085 = max(_1078, 9.9999997473787516355514526367188e-06);
            }
            float _1086 = _1032.y;
            float _1093;
            if (_1086 < 0.0)
            {
                _1093 = min(_1086, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1093 = max(_1086, 9.9999997473787516355514526367188e-06);
            }
            float _1094 = _1032.z;
            float _1101;
            if (_1094 < 0.0)
            {
                _1101 = min(_1094, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1101 = max(_1094, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1102 = vec3(_1085, _1093, _1101);
            vec3 _1106 = max((roomLow[_1043].xyz - pass_TEXCOORD0) / _1102, _1062 / _1102);
            vec3 _1119 = normalize((pass_TEXCOORD0 + (_1102 * max(min(_1106.x, min(_1106.y, _1106.z)), 0.0))) - roomPlace[_1043].xyz);
            float _1121 = exp2(-_1038);
            vec2 _1124 = vec2(2.0, reflectionRows);
            float _1127 = reflectionSize * _1121;
            vec3 _1137 = _1119 / vec3((abs(_1119.x) + abs(_1119.y)) + abs(_1119.z));
            vec2 _1144 = vec2((_1137.x < 0.0) ? (-1.0) : 1.0, (_1137.z < 0.0) ? (-1.0) : 1.0);
            bool _1146 = _1137.y >= 0.0;
            vec2 _1155;
            if (_1146)
            {
                _1155 = _1137.xz;
            }
            else
            {
                _1155 = (vec2(1.0) - abs(_1137.zx)) * _1144;
            }
            float _1165 = float(_1043);
            float _1176 = exp2((-1.0) - _1038);
            float _1177 = reflectionSize * _1176;
            vec2 _1186;
            if (_1146)
            {
                _1186 = _1137.xz;
            }
            else
            {
                _1186 = (vec2(1.0) - abs(_1137.zx)) * _1144;
            }
            vec3 _1207 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1121), _1165) + ((((((_1155 * 0.5) + vec2(0.5)) * (_1127 - 2.0)) + vec2(1.0)) / vec2(_1127)) * _1121)) / _1124, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1176), _1165) + ((((((_1186 * 0.5) + vec2(0.5)) * (_1177 - 2.0)) + vec2(1.0)) / vec2(_1177)) * _1176)) / _1124, 0.0).xyz, vec3(_1036 - _1038));
            _1041 = _1040 + (vec4(_1207, 1.0) * _1074);
            int _1044 = _1043 + 1;
            _1040 = _1041;
            _1043 = _1044;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1228;
    if (_1040.w > 0.0)
    {
        _1228 = vec4(_1040.xyz / vec3(_1040.w), clamp(_1040.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1228 = vec4(0.0);
    }
    vec4 _1230;
    _1230 = vec4(0.0);
    vec4 _1231;
    int _1233 = 0;
    for (;;)
    {
        bool _1243;
        if (_1233 < 4)
        {
            _1243 = _1233 < roomCount;
        }
        else
        {
            _1243 = false;
        }
        if (_1243)
        {
            vec3 _1252 = roomHigh[_1233].xyz - pass_TEXCOORD0;
            vec3 _1253 = min(pass_TEXCOORD0 - roomLow[_1233].xyz, _1252);
            float _1259 = min(_1253.x, min(_1253.y, _1253.z)) + 0.0500000007450580596923828125;
            float _1264 = clamp(_1259 * 2.857142925262451171875, 0.0, 1.0) + ((_1259 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1264 <= 0.0)
            {
                _1231 = _1230;
                int _1234 = _1233 + 1;
                _1230 = _1231;
                _1233 = _1234;
                continue;
            }
            float _1273;
            if (_830)
            {
                _1273 = min(_441.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1273 = max(_441.x, 9.9999997473787516355514526367188e-06);
            }
            float _1279;
            if (_837)
            {
                _1279 = min(_441.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1279 = max(_441.y, 9.9999997473787516355514526367188e-06);
            }
            float _1285;
            if (_845)
            {
                _1285 = min(_441.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1285 = max(_441.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1286 = vec3(_1273, _1279, _1285);
            vec3 _1290 = max((roomLow[_1233].xyz - pass_TEXCOORD0) / _1286, _1252 / _1286);
            vec3 _1303 = normalize((pass_TEXCOORD0 + (_1286 * max(min(_1290.x, min(_1290.y, _1290.z)), 0.0))) - roomPlace[_1233].xyz);
            float _1309 = reflectionSize * 0.03125;
            vec3 _1319 = _1303 / vec3((abs(_1303.x) + abs(_1303.y)) + abs(_1303.z));
            vec2 _1337;
            if (_1319.y >= 0.0)
            {
                _1337 = _1319.xz;
            }
            else
            {
                _1337 = (vec2(1.0) - abs(_1319.zx)) * vec2((_1319.x < 0.0) ? (-1.0) : 1.0, (_1319.z < 0.0) ? (-1.0) : 1.0);
            }
            _1231 = _1230 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_1233)) + ((((((_1337 * 0.5) + vec2(0.5)) * (_1309 - 2.0)) + vec2(1.0)) / vec2(_1309)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _1264);
            int _1234 = _1233 + 1;
            _1230 = _1231;
            _1233 = _1234;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1374;
    if (_1230.w > 0.0)
    {
        _1374 = vec4(_1230.xyz / vec3(_1230.w), clamp(_1230.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1374 = vec4(0.0);
    }
    bool _1377 = skyRow >= 0;
    bool _1383;
    if (_1377)
    {
        _1383 = bakedRange <= 0.0;
    }
    else
    {
        _1383 = false;
    }
    vec3 _1456;
    if (_1383)
    {
        float _1413 = reflectionSize * 0.03125;
        vec3 _1420 = _441 / vec3((abs(_441.x) + abs(_441.y)) + abs(_441.z));
        vec2 _1438;
        if (_1420.y >= 0.0)
        {
            _1438 = _1420.xz;
        }
        else
        {
            _1438 = (vec2(1.0) - abs(_1420.zx)) * vec2((_1420.x < 0.0) ? (-1.0) : 1.0, (_1420.z < 0.0) ? (-1.0) : 1.0);
        }
        _1456 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_1438 * 0.5) + vec2(0.5)) * (_1413 - 2.0)) + vec2(1.0)) / vec2(_1413)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _1407;
        do
        {
            if (bakedRange > 0.0)
            {
                _1407 = _852;
                break;
            }
            _1407 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_441.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _441.y)));
            break;
        } while(false);
        _1456 = _1407;
    }
    float _1465 = clamp(dot(_1030, vec3(0.333000004291534423828125)) / max(dot(mix(_1456, _1374.xyz, vec3(_1374.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _1467 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _504) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1468 = _1467.x;
    vec2 _1478 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1468 * _1468, exp2((-9.27999973297119140625) * _515)) * _1468) + _1467.y)) + _1467.zw;
    float _1484 = clamp(50.0 * _819.y, 0.0, 1.0);
    bool _1493;
    if (_1377)
    {
        _1493 = bakedRange <= 0.0;
    }
    else
    {
        _1493 = false;
    }
    vec3 _1635;
    if (_1493)
    {
        float _1548 = exp2(-_1038);
        vec2 _1551 = vec2(2.0, reflectionRows);
        float _1554 = reflectionSize * _1548;
        vec3 _1564 = _1032 / vec3((abs(_1032.x) + abs(_1032.y)) + abs(_1032.z));
        vec2 _1571 = vec2((_1564.x < 0.0) ? (-1.0) : 1.0, (_1564.z < 0.0) ? (-1.0) : 1.0);
        bool _1573 = _1564.y >= 0.0;
        vec2 _1582;
        if (_1573)
        {
            _1582 = _1564.xz;
        }
        else
        {
            _1582 = (vec2(1.0) - abs(_1564.zx)) * _1571;
        }
        float _1592 = float(skyRow);
        float _1603 = exp2((-1.0) - _1038);
        float _1604 = reflectionSize * _1603;
        vec2 _1613;
        if (_1573)
        {
            _1613 = _1564.xz;
        }
        else
        {
            _1613 = (vec2(1.0) - abs(_1564.zx)) * _1571;
        }
        _1635 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1548), _1592) + ((((((_1582 * 0.5) + vec2(0.5)) * (_1554 - 2.0)) + vec2(1.0)) / vec2(_1554)) * _1548)) / _1551, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1603), _1592) + ((((((_1613 * 0.5) + vec2(0.5)) * (_1604 - 2.0)) + vec2(1.0)) / vec2(_1604)) * _1603)) / _1551, 0.0).xyz, vec3(_1036 - _1038));
    }
    else
    {
        vec3 _1546;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1504 = _1032 * _1032;
                _1546 = (((ambientCube[int(_1032.x < 0.0)] * _1504.x) + (ambientCube[(_1032.y < 0.0) ? 3 : 2] * _1504.y)) + (ambientCube[(_1032.z < 0.0) ? 5 : 4] * _1504.z)).xyz;
                break;
            }
            float _1533 = _1032.y;
            float _1538 = _504 * _504;
            _1546 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1533, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1538, 0.0199999995529651641845703125 + _1538, _1533)));
            break;
        } while(false);
        _1635 = _1546;
    }
    vec3 _1657 = ((_1030 * _506) * _1029) + ((mix(_1635 * _1465, _1228.xyz * mix(1.0, _1465, clamp(_504 * 2.0, 0.0, 1.0)), vec3(_1228.w)) * ((_819 * _1478.x) + vec3(_1478.y * _1484))) * clamp((pow(_515 + _1029, exp2(((-16.0) * _504) - 1.0)) - 1.0) + _1029, 0.0, 1.0));
    vec3 _1689;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1663 = -_441;
        _1689 = _1657 + ((((((ambientCube[int(_1663.x < 0.0)] * _834) + (ambientCube[(_1663.y < 0.0) ? 3 : 2] * _841)) + (ambientCube[(_1663.z < 0.0) ? 5 : 4] * _849)).xyz * surfaceGlow.w) * _506) * _1029);
    }
    else
    {
        _1689 = _1657;
    }
    vec3 _2662;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1704;
        int _1708;
        float _2355;
        do
        {
            _1704 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1705 = dFdx(_1704);
            vec3 _1706 = dFdy(_1704);
            _1708 = shadowsEnabled;
            if (_1708 == 0)
            {
                _2355 = 0.0;
                break;
            }
            float _1712 = dot(_351, _580);
            if (_1712 <= 0.0)
            {
                _2355 = 1.0;
                break;
            }
            if (_1704.z > 1.0)
            {
                _2355 = 0.0;
                break;
            }
            float _1723 = 1.0 - (32.0 * shadowTexel);
            vec2 _1727 = _1704.xy - vec2(0.5);
            vec2 _1732 = abs((_1727 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1736 = max(_1732.x, _1732.y) * 2.0;
            bool _1743;
            if (_1736 >= _1723)
            {
                _1743 = shadowCount > 1;
            }
            else
            {
                _1743 = false;
            }
            float _1757;
            if (_1743)
            {
                vec2 _1752 = abs((_1727 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1757 = max(_1752.x, _1752.y) * 2.0;
            }
            else
            {
                _1757 = _1736;
            }
            bool _1765;
            if (_1757 >= _1723)
            {
                _1765 = shadowCount > 2;
            }
            else
            {
                _1765 = false;
            }
            float _1779;
            if (_1765)
            {
                vec2 _1774 = abs((_1727 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1779 = max(_1774.x, _1774.y) * 2.0;
            }
            else
            {
                _1779 = _1757;
            }
            bool _1787;
            if (_1779 >= _1723)
            {
                _1787 = shadowCount > 3;
            }
            else
            {
                _1787 = false;
            }
            float _1801;
            if (_1787)
            {
                vec2 _1796 = abs((_1727 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1801 = max(_1796.x, _1796.y) * 2.0;
            }
            else
            {
                _1801 = _1779;
            }
            int _1802 = _1787 ? 3 : (_1765 ? 2 : int(_1743));
            if (_1801 >= _1723)
            {
                _2355 = 0.0;
                break;
            }
            float _1811 = _1705.x;
            float _1812 = _1706.y;
            float _1814 = _1705.y;
            float _1815 = _1706.x;
            float _1818 = _1705.z;
            float _1820 = _1706.z;
            float _1836 = min(max(sqrt(1.0 - min(_1712 * _1712, 1.0)) / _1712, ((length(vec2((_1818 * _1812) - (_1814 * _1820), (_1811 * _1820) - (_1818 * _1815))) / max(abs((_1811 * _1812) - (_1814 * _1815)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1840 = bvec3(abs(_580.y) > 0.9900000095367431640625);
            vec3 _1843 = normalize(cross(vec3(_1840.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1840.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1840.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _580));
            vec2 _1851 = (vec2(dot(_351, _1843), dot(_351, cross(_580, _1843))) * 1.5) * clamp(_1836 * 0.25, 0.0, 1.0);
            float _2208;
            if (softShadows != 0)
            {
                float _2207;
                do
                {
                    vec2 _2002 = vec2(float(_1802 - 2 * (_1802 / 2)), float(_1802 / 2));
                    vec2 _2009 = vec3(((_1727 * shadowAreas[_1802].x) + vec2(0.5)) + shadowAreas[_1802].yz, _1704.z).xy + (_1851 * shadowTexel);
                    float _2010 = _1704.z - ((shadowTexelDepth / shadowAreas[_1802].x) * (1.0 + (2.5 * _1836)));
                    vec3 _2013 = vec3(_2009, _2010);
                    float _2016 = tan(sunSize);
                    float _2023 = max(min(9.5 / max(_2016 * shadowAreas[_1802].x, 9.9999999747524270787835121154785e-07), _2010 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _2026 = ((_2023 * _2016) * shadowAreas[_1802].x) * shadowTexel;
                    float _2030 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _2034 = (((_1836 * _2026) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1802].x;
                    vec2 _2038 = _2002 + _2013.xy;
                    float _2046;
                    _2046 = 1.0 - textureLod(shadowMap, vec3(_2038 * shadowSpace, _2010), 0.0);
                    for (int _2049 = 0; _2049 < 8; )
                    {
                        float _2053 = float(_2049);
                        float _2056 = (_2053 * 2.3999631404876708984375) + (_2030 * 6.283185482025146484375);
                        vec2 _2063 = vec2(cos(_2056), sin(_2056)) * sqrt((_2053 + 0.5) * 0.125);
                        float _2067 = (-_2034) * length(_2063);
                        _2046 += (1.0 - textureLod(shadowMap, vec3((_2038 + vec3(_2063 * _2026, _2067).xy) * shadowSpace, _2010 + min(_2067, 0.0)), 0.0));
                        _2049++;
                        continue;
                    }
                    bool _2085;
                    if (_2046 >= 0.00999999977648258209228515625)
                    {
                        _2085 = _2046 > 8.9899997711181640625;
                    }
                    else
                    {
                        _2085 = true;
                    }
                    if (_2085)
                    {
                        _2207 = float(_2046 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _2090 = _1705.xy;
                    vec2 _2093 = _1706.xy;
                    vec2 _2096 = abs(_2090 * shadowAreas[_1802].x) + abs(_2093 * shadowAreas[_1802].x);
                    float _2103 = min(1.0, (10.0 * shadowTexel) / max(max(_2096.x, _2096.y), 1.0000000116860974230803549289703e-07));
                    float _2105;
                    _2105 = 0.0;
                    float _2106;
                    for (int _2108 = 0; _2108 < 8; _2105 = _2106, _2108++)
                    {
                        float _2114 = float(_2108);
                        float _2115 = _2114 * 2.3999631404876708984375;
                        float _2117 = _2115 + ((1.0 - _2030) * 6.283185482025146484375);
                        float _2123 = sqrt((_2114 + 0.5) * 0.125);
                        vec2 _2126 = ((vec2(cos(_2117), sin(_2117)) * _2123) * 0.5) * _2103;
                        float _2127 = _2126.x;
                        float _2130 = _2126.y;
                        vec3 _2141 = _2013 + vec3(((_2090 * _2127) * shadowAreas[_1802].x) + ((_2093 * _2130) * shadowAreas[_1802].x), min((_2127 * _1818) + (_2130 * _1820), 0.0));
                        float _2143 = _2115 + (_2030 * 6.283185482025146484375);
                        vec2 _2150 = (((vec2(cos(_2143), sin(_2143)) * _2123) * _2016) * shadowAreas[_1802].x) * shadowTexel;
                        float _2155;
                        float _2157;
                        _2155 = 1.0;
                        _2157 = 1.0;
                        float _2152 = 0.0;
                        int _2159 = 0;
                        for (; _2159 < (4 + min(softShadows, 0)); )
                        {
                            float _2169 = ((float(_2159) + 0.5) + (0.5 * _2030)) * 0.25;
                            float _2172 = ((_2023 - 1.0) * _2169) * _2169;
                            float _2153 = 1.0 + _2172;
                            vec2 _2173 = _2150 * _2153;
                            float _2175 = ((-1.0) - _2172) * shadowTexelDepth;
                            float _2176 = _2173.x;
                            vec2 _2182 = _2002 + _2141.xy;
                            float _2156 = textureLod(shadowMap, vec3((_2182 + vec3(_2176, _2173.y, _2175).xy) * shadowSpace, _2141.z + min(_2175, 0.0)), 0.0);
                            float _2191 = (-_2152) * shadowTexelDepth;
                            _2152 = _2153;
                            _2155 = _2156;
                            _2157 *= (1.0 - clamp(_2156 - textureLod(shadowMap, vec3((_2182 + vec3(_2176, _2173.y, _2191).xy) * shadowSpace, _2141.z + min(_2191, 0.0)), 0.0), 0.0, 1.0));
                            _2159++;
                            continue;
                        }
                        _2106 = _2105 + (_2157 * _2155);
                    }
                    _2207 = _2105 * 0.125;
                    break;
                } while(false);
                _2208 = _2207;
            }
            else
            {
                vec3 _1872 = vec3(_1705.xy * shadowAreas[_1802].x, _1818);
                vec3 _1877 = vec3(_1706.xy * shadowAreas[_1802].x, _1820);
                float _1887 = shadowTexel * 0.75;
                vec2 _1890 = vec3(((_1727 * shadowAreas[_1802].x) + vec2(0.5)) + shadowAreas[_1802].yz, _1704.z).xy + (_1851 * shadowTexel);
                float _1891 = _1704.z - ((shadowTexelDepth / shadowAreas[_1802].x) * (1.0 + (2.5 * _1836)));
                vec2 _1899 = abs(_1872.xy) + abs(_1877.xy);
                float _1903 = max(max(_1899.x, _1899.y), 1.0000000116860974230803549289703e-07);
                float _1906 = min(1.0, (10.0 * shadowTexel) / _1903);
                float _1907 = 0.560000002384185791015625 * _1906;
                vec3 _1908 = _1872 * _1907;
                float _1909 = 0.189999997615814208984375 * _1906;
                vec3 _1910 = _1872 * _1909;
                vec3 _1911 = _1877 * _1907;
                vec3 _1912 = _1877 * _1909;
                float _1914 = shadowTexel * (-0.75);
                vec3 _1916 = (_1910 + _1911) + vec3(_1914, _1914, 0.0);
                vec2 _1920 = vec2(float(_1802 - 2 * (_1802 / 2)), float(_1802 / 2)) + vec3(_1890, _1891).xy;
                vec3 _1933 = (_1908 - _1912) + vec3(_1887, _1914, 0.0);
                vec3 _1947 = (_1912 - _1908) + vec3(_1914, _1887, 0.0);
                vec3 _1961 = (vec3(_1887, _1887, 0.0) - _1910) - _1911;
                float _1974 = 2.5 * shadowTexel;
                _2208 = clamp(((((((textureLod(shadowMap, vec3((_1920 + _1916.xy) * shadowSpace, _1891 + min(_1916.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1920 + _1933.xy) * shadowSpace, _1891 + min(_1933.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1920 + _1947.xy) * shadowSpace, _1891 + min(_1947.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1920 + _1961.xy) * shadowSpace, _1891 + min(_1961.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1974 / clamp(1.5 * _1903, shadowTexel * 0.3125, _1974), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _2212 = clamp(((_1801 - _1723) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _2353;
            if (_2212 > 0.0)
            {
                int _2216 = _1802 + 1;
                float _2351;
                if (_2216 < shadowCount)
                {
                    vec3 _2237 = vec3(_1705.xy * shadowAreas[_2216].x, _1818);
                    vec3 _2242 = vec3(_1706.xy * shadowAreas[_2216].x, _1820);
                    float _2252 = shadowTexel * 0.75;
                    vec2 _2255 = vec3(((_1727 * shadowAreas[_2216].x) + vec2(0.5)) + shadowAreas[_2216].yz, _1704.z).xy + (_1851 * shadowTexel);
                    float _2256 = _1704.z - ((shadowTexelDepth / shadowAreas[_2216].x) * (1.0 + (2.5 * _1836)));
                    vec2 _2264 = abs(_2237.xy) + abs(_2242.xy);
                    float _2268 = max(max(_2264.x, _2264.y), 1.0000000116860974230803549289703e-07);
                    float _2271 = min(1.0, (10.0 * shadowTexel) / _2268);
                    float _2272 = 0.560000002384185791015625 * _2271;
                    vec3 _2273 = _2237 * _2272;
                    float _2274 = 0.189999997615814208984375 * _2271;
                    vec3 _2275 = _2237 * _2274;
                    vec3 _2276 = _2242 * _2272;
                    vec3 _2277 = _2242 * _2274;
                    float _2279 = shadowTexel * (-0.75);
                    vec3 _2281 = (_2275 + _2276) + vec3(_2279, _2279, 0.0);
                    vec2 _2285 = vec2(float(_2216 - 2 * (_2216 / 2)), float(_2216 / 2)) + vec3(_2255, _2256).xy;
                    vec3 _2298 = (_2273 - _2277) + vec3(_2252, _2279, 0.0);
                    vec3 _2312 = (_2277 - _2273) + vec3(_2279, _2252, 0.0);
                    vec3 _2326 = (vec3(_2252, _2252, 0.0) - _2275) - _2276;
                    float _2339 = 2.5 * shadowTexel;
                    _2351 = clamp(((((((textureLod(shadowMap, vec3((_2285 + _2281.xy) * shadowSpace, _2256 + min(_2281.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2285 + _2298.xy) * shadowSpace, _2256 + min(_2298.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2285 + _2312.xy) * shadowSpace, _2256 + min(_2312.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2285 + _2326.xy) * shadowSpace, _2256 + min(_2326.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2339 / clamp(1.5 * _2268, shadowTexel * 0.3125, _2339), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _2351 = 1.0;
                }
                _2353 = mix(_2208, _2351, _2212);
            }
            else
            {
                _2353 = _2208;
            }
            _2355 = 1.0 - _2353;
            break;
        } while(false);
        float _2356 = 1.0 - _2355;
        float _2397;
        if (softShadows != 0)
        {
            float _2373 = (0.02999999932944774627685546875 * _519) + 0.0199999995529651641845703125;
            bool _2376 = abs(dFdx(_519)) < _2373;
            float _2381 = float(abs(dFdy(_519)) < _2373);
            float _2392 = 2.0;
            float _2393 = 1.0;
            _2397 = ((_2356 + (float(_2376) * (_2356 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_2356))))) + (_2381 * (_2356 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_2356))))) / ((_2376 ? 2.0 : 1.0) + _2381);
        }
        else
        {
            _2397 = _2356;
        }
        bool _2438;
        if (_900)
        {
            bool _2406;
            if (_1708 != 0)
            {
                _2406 = shadowCount == 0;
            }
            else
            {
                _2406 = true;
            }
            bool _2412;
            if (!_2406)
            {
                _2412 = _1704.z > 1.0;
            }
            else
            {
                _2412 = true;
            }
            bool _2437;
            if (!_2412)
            {
                int _2418 = shadowCount - 1;
                vec2 _2427 = abs(((_1704.xy - vec2(0.5)) * shadowAreas[_2418].x) + shadowAreas[_2418].yz);
                _2437 = (max(_2427.x, _2427.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
            }
            else
            {
                _2437 = true;
            }
            _2438 = _2437;
        }
        else
        {
            _2438 = false;
        }
        float _2560;
        if (_2438)
        {
            float _2444 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2446;
            _2446 = 1.0;
            float _2447;
            int _2449 = 0;
            for (;;)
            {
                bool _2457;
                if (_2449 < 16)
                {
                    _2457 = _2449 < capsuleCount;
                }
                else
                {
                    _2457 = false;
                }
                if (_2457)
                {
                    vec3 _2462 = capsuleBodies[_2449].xyz - pass_TEXCOORD0;
                    vec3 _2466 = _2462 - (_580 * clamp(dot(_2462, _580), 0.0, 10000.0));
                    if (dot(_2466, _2466) > (capsuleParts[_2449].z * capsuleParts[_2449].z))
                    {
                        _2447 = _2446;
                        int _2450 = _2449 + 1;
                        _2446 = _2447;
                        _2449 = _2450;
                        continue;
                    }
                    int _2476 = int(capsuleParts[_2449].x);
                    int _2479 = int(capsuleParts[_2449].y);
                    float _2481;
                    _2481 = _2446;
                    float _2482;
                    int _2484 = _2476;
                    for (;;)
                    {
                        bool _2493;
                        if (_2484 < (_2476 + _2479))
                        {
                            _2493 = _2484 < 96;
                        }
                        else
                        {
                            _2493 = false;
                        }
                        if (_2493)
                        {
                            float _2558;
                            do
                            {
                                vec3 _2501 = capsuleFrom[_2484].xyz - pass_TEXCOORD0;
                                vec3 _2505 = capsuleTo[_2484].xyz - capsuleFrom[_2484].xyz;
                                float _2507 = max(dot(_2505, _2505), 9.9999999392252902907785028219223e-09);
                                float _2508 = dot(_580, _2505);
                                float _2510 = dot(_2505, _2501);
                                float _2512 = _2507 - (_2508 * _2508);
                                vec3 _2517 = _2501 + (_2505 * clamp((-_2510) / _2507, 0.0, 1.0));
                                if (dot(_2517, _2517) < ((2.25 * capsuleFrom[_2484].w) * capsuleFrom[_2484].w))
                                {
                                    _2558 = 1.0;
                                    break;
                                }
                                float _2533;
                                if (_2512 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2533 = clamp(((dot(_580, _2501) * _2507) - (_2508 * _2510)) / _2512, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2533 = 0.0;
                                }
                                vec3 _2539 = _2501 + (_2505 * clamp(((_2508 * _2533) - _2510) / _2507, 0.0, 1.0));
                                float _2541 = clamp(dot(_580, _2539), 0.0, 10000.0);
                                float _2542 = max(_2541, capsuleFrom[_2484].w);
                                float _2546 = length(_2539 - (_580 * _2541)) / _2542;
                                float _2547 = capsuleFrom[_2484].w / _2542;
                                _2558 = 1.0 - clamp((min(_2546 + _2547, _2444) - max(_2546 - _2547, -_2444)) / (2.0 * _2444), 0.0, 1.0);
                                break;
                            } while(false);
                            _2482 = _2481 * _2558;
                            _2481 = _2482;
                            _2484++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2447 = _2481;
                    int _2450 = _2449 + 1;
                    _2446 = _2447;
                    _2449 = _2450;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2560 = _2397 * _2446;
        }
        else
        {
            _2560 = _2397;
        }
        float _2605;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2605 = 1.0;
                break;
            }
            vec2 _2582 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2584 = abs(_2582 - vec2(0.5));
            _2605 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2582, 0.0).x, clamp((0.5 - max(_2584.x, _2584.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _2608 = dot(_441, _580);
        float _2609 = clamp(_2608, 0.0, 1.0);
        vec3 _2611 = normalize(_580 + _355);
        float _2613 = clamp(dot(_441, _2611), 0.0, 1.0);
        float _2616 = _504 * _504;
        float _2617 = _2616 * _2616;
        float _2621 = (((_2613 * _2617) - _2613) * _2613) + 1.0;
        float _2623 = _2616 / clamp(_2616, 0.0, 1.0);
        float _2629 = 1.0 - _2617;
        _2662 = _1689 + ((_816 * (_2560 * _2605)) * (((sunColor * _2609) * (_506 + ((_819 + ((vec3(_1484) - _819) * pow(1.0 - clamp(dot(_355, _2611), 0.0, 1.0), 5.0))) * min((((_2617 / (_2621 * _2621)) * _2623) * _2623) * (0.5 / max((_2609 * sqrt(((_515 * _515) * _2629) + _2617)) + (_515 * sqrt(((_2609 * _2609) * _2629) + _2617)), 9.9999997473787516355514526367188e-05)), 64.0)))) + ((sunColor * _506) * (surfaceGlow.w * clamp(-_2608, 0.0, 1.0)))));
    }
    else
    {
        _2662 = _1689;
    }
    vec3 _2664;
    _2664 = _2662;
    vec3 _2665;
    int _2667 = 0;
    for (;;)
    {
        bool _2677;
        if (_2667 < 32)
        {
            _2677 = _2667 < lightCount;
        }
        else
        {
            _2677 = false;
        }
        if (_2677)
        {
            int _2689 = int(lightColor[_2667].w);
            int _2690 = _2689 & 3;
            int _2693 = ((_2689 >> 2) & 15) - 1;
            bvec3 _2704 = bvec3((_2689 & 64) != 0);
            vec3 _2705 = vec3(_2704.x ? vec3(0.0).x : _506.x, _2704.y ? vec3(0.0).y : _506.y, _2704.z ? vec3(0.0).z : _506.z);
            vec3 _3176;
            do
            {
                if (_2690 == 2)
                {
                    vec3 _2959;
                    do
                    {
                        vec3 _2713 = lightPlace[_2667].xyz - pass_TEXCOORD0;
                        float _2714 = dot(_2713, lightAim[_2667].xyz);
                        float _2716 = dot(_2713, _2713);
                        bool _2722;
                        if ((-_2714) > 0.0)
                        {
                            _2722 = _2716 > (lightPlace[_2667].w * lightPlace[_2667].w);
                        }
                        else
                        {
                            _2722 = true;
                        }
                        if (_2722)
                        {
                            _2959 = vec3(0.0);
                            break;
                        }
                        vec3 _2729 = normalize(cross(lightAim[_2667].xyz, lightSide[_2667].xyz)) * lightSide[_2667].w;
                        vec3 _2730 = lightPlace[_2667].xyz - lightSide[_2667].xyz;
                        vec3 _2733 = normalize((_2730 - _2729) - pass_TEXCOORD0);
                        vec3 _2734 = lightPlace[_2667].xyz + lightSide[_2667].xyz;
                        vec3 _2737 = normalize((_2734 - _2729) - pass_TEXCOORD0);
                        vec3 _2740 = normalize((_2734 + _2729) - pass_TEXCOORD0);
                        vec3 _2743 = normalize((_2730 + _2729) - pass_TEXCOORD0);
                        float _2745 = dot(_2733, _2737);
                        float _2746 = abs(_2745);
                        float _2754 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2746)) * _2746)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2746) * _2746));
                        float _2765;
                        if (_2745 > 0.0)
                        {
                            _2765 = _2754;
                        }
                        else
                        {
                            _2765 = (0.5 * inversesqrt(max(1.0 - (_2745 * _2745), 1.0000000116860974230803549289703e-07))) - _2754;
                        }
                        float _2768 = dot(_2737, _2740);
                        float _2769 = abs(_2768);
                        float _2777 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2769)) * _2769)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2769) * _2769));
                        float _2788;
                        if (_2768 > 0.0)
                        {
                            _2788 = _2777;
                        }
                        else
                        {
                            _2788 = (0.5 * inversesqrt(max(1.0 - (_2768 * _2768), 1.0000000116860974230803549289703e-07))) - _2777;
                        }
                        float _2792 = dot(_2740, _2743);
                        float _2793 = abs(_2792);
                        float _2801 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2793)) * _2793)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2793) * _2793));
                        float _2812;
                        if (_2792 > 0.0)
                        {
                            _2812 = _2801;
                        }
                        else
                        {
                            _2812 = (0.5 * inversesqrt(max(1.0 - (_2792 * _2792), 1.0000000116860974230803549289703e-07))) - _2801;
                        }
                        float _2816 = dot(_2743, _2733);
                        float _2817 = abs(_2816);
                        float _2825 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2817)) * _2817)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2817) * _2817));
                        float _2836;
                        if (_2816 > 0.0)
                        {
                            _2836 = _2825;
                        }
                        else
                        {
                            _2836 = (0.5 * inversesqrt(max(1.0 - (_2816 * _2816), 1.0000000116860974230803549289703e-07))) - _2825;
                        }
                        vec3 _2838 = (((cross(_2733, _2737) * _2765) + (cross(_2737, _2740) * _2788)) + (cross(_2740, _2743) * _2812)) + (cross(_2743, _2733) * _2836);
                        vec3 _2845;
                        if (dot(_2838, _2713) < 0.0)
                        {
                            _2845 = -_2838;
                        }
                        else
                        {
                            _2845 = _2838;
                        }
                        float _2846 = length(_2845);
                        float _2854 = _2716 / (lightPlace[_2667].w * lightPlace[_2667].w);
                        float _2857 = clamp(1.0 - (_2854 * _2854), 0.0, 1.0);
                        float _2860 = (4.0 * length(lightSide[_2667].xyz)) * lightSide[_2667].w;
                        float _2867 = dot(_1032, lightAim[_2667].xyz);
                        float _2874;
                        if (_2867 < (-0.001000000047497451305389404296875))
                        {
                            _2874 = _2714 / _2867;
                        }
                        else
                        {
                            _2874 = sqrt(_2716);
                        }
                        vec3 _2877 = (pass_TEXCOORD0 + (_1032 * _2874)) - lightPlace[_2667].xyz;
                        vec3 _2892 = ((lightPlace[_2667].xyz + (lightSide[_2667].xyz * clamp(dot(_2877, lightSide[_2667].xyz) / max(dot(lightSide[_2667].xyz, lightSide[_2667].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_2729 * clamp(dot(_2877, _2729) / max(dot(_2729, _2729), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _2894 = max(length(_2892), 0.001000000047497451305389404296875);
                        vec3 _2896 = vec3(_2894);
                        vec3 _2904 = _2892 / _2896;
                        float _2911 = clamp(dot(_441, _2904), 0.0, 1.0);
                        vec3 _2913 = normalize(_2904 + _355);
                        float _2915 = clamp(dot(_441, _2913), 0.0, 1.0);
                        float _2918 = _504 * _504;
                        float _2919 = _2918 * _2918;
                        float _2923 = (((_2915 * _2919) - _2915) * _2915) + 1.0;
                        float _2926 = _2918 / clamp(_2918 + clamp((sqrt(_2860) * 0.25) / _2894, 0.0, 1.0), 0.0, 1.0);
                        float _2932 = 1.0 - _2919;
                        vec3 _2957 = (((((_2705 * lightColor[_2667].xyz) * max(((_2846 * _2846) + dot(_441, _2845)) / (_2846 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_2860, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_2667].xyz * clamp(dot((-_2892) / _2896, lightAim[_2667].xyz), 0.0, 1.0)) / vec3(max(_2894 * _2894, 0.00999999977648258209228515625))) * _2911) * ((_819 + ((vec3(_1484) - _819) * pow(1.0 - clamp(dot(_355, _2913), 0.0, 1.0), 5.0))) * min((((_2919 / (_2923 * _2923)) * _2926) * _2926) * (0.5 / max((_2911 * sqrt(((_515 * _515) * _2932) + _2919)) + (_515 * sqrt(((_2911 * _2911) * _2932) + _2919)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _2857;
                        _2959 = _2957 * _2857;
                        break;
                    } while(false);
                    _3176 = _2959;
                    break;
                }
                vec3 _2960 = lightPlace[_2667].xyz - pass_TEXCOORD0;
                float _2961 = dot(_2960, _2960);
                bool _2962 = _2690 == 3;
                float _2969;
                if (_2962)
                {
                    _2969 = max(length(lightSide[_2667].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _2969 = 0.0;
                }
                float _2970 = lightPlace[_2667].w + _2969;
                if (_2961 > (_2970 * _2970))
                {
                    _3176 = vec3(0.0);
                    break;
                }
                vec3 _3021;
                float _3022;
                vec3 _3023;
                if (_2962)
                {
                    vec3 _2979 = lightSide[_2667].xyz / vec3(_2969);
                    float _2980 = dot(_2960, _2979);
                    float _2987 = max(sqrt(max(_2961 - (_2980 * _2980), 0.0)), max(lightAim[_2667].w, 0.0500000007450580596923828125));
                    vec3 _2991 = lightPlace[_2667].xyz + (_2979 * clamp(-_2980, -_2969, _2969));
                    vec3 _2992 = _2991 - pass_TEXCOORD0;
                    float _3008 = dot(lightSide[_2667].xyz, _1032);
                    _3021 = lightPlace[_2667].xyz + (lightSide[_2667].xyz * clamp(((dot(_1032, _2960) * _3008) - dot(_2960, lightSide[_2667].xyz)) / max(dot(lightSide[_2667].xyz, lightSide[_2667].xyz) - (_3008 * _3008), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _3022 = ((atan((_2969 + _2980) / _2987) + atan((_2969 - _2980) / _2987)) / ((2.0 * _2969) * _2987)) * max(dot(_2992, _2992), max(lightAim[_2667].w * lightAim[_2667].w, 0.00999999977648258209228515625));
                    _3023 = _2991;
                }
                else
                {
                    _3021 = lightPlace[_2667].xyz;
                    _3022 = 1.0;
                    _3023 = lightPlace[_2667].xyz;
                }
                vec3 _3024 = _3023 - pass_TEXCOORD0;
                float _3025 = dot(_3024, _3024);
                float _3027 = _3025 / (lightPlace[_2667].w * lightPlace[_2667].w);
                float _3030 = clamp(1.0 - (_3027 * _3027), 0.0, 1.0);
                vec3 _3037 = (lightColor[_2667].xyz * ((_3030 * _3030) / max(_3025, max(lightAim[_2667].w * lightAim[_2667].w, 0.00999999977648258209228515625)))) * _3022;
                vec3 _3040 = _3024 * inversesqrt(max(_3025, 9.9999999747524270787835121154785e-07));
                vec3 _3053;
                if (_2690 == 1)
                {
                    float _3050 = clamp((dot(-_3040, lightAim[_2667].xyz) - lightSide[_2667].x) * lightSide[_2667].y, 0.0, 1.0);
                    _3053 = _3037 * (_3050 * _3050);
                }
                else
                {
                    _3053 = _3037;
                }
                bool _3058;
                if (lightAim[_2667].w <= 0.0)
                {
                    _3058 = _2690 != 3;
                }
                else
                {
                    _3058 = false;
                }
                if (_3058)
                {
                    float _3062 = clamp(dot(_441, _3040), 0.0, 1.0);
                    vec3 _3064 = normalize(_3040 + _355);
                    float _3066 = clamp(dot(_441, _3064), 0.0, 1.0);
                    float _3069 = _504 * _504;
                    float _3070 = _3069 * _3069;
                    float _3074 = (((_3066 * _3070) - _3066) * _3066) + 1.0;
                    float _3076 = _3069 / clamp(_3069, 0.0, 1.0);
                    float _3082 = 1.0 - _3070;
                    _3176 = (_3053 * _3062) * (_2705 + ((_819 + ((vec3(_1484) - _819) * pow(1.0 - clamp(dot(_355, _3064), 0.0, 1.0), 5.0))) * min((((_3070 / (_3074 * _3074)) * _3076) * _3076) * (0.5 / max((_3062 * sqrt(((_515 * _515) * _3082) + _3070)) + (_515 * sqrt(((_3062 * _3062) * _3082) + _3070)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _3107 = _3021 - pass_TEXCOORD0;
                vec3 _3110 = (_1032 * dot(_3107, _1032)) - _3107;
                vec3 _3117 = _3107 + (_3110 * clamp(lightAim[_2667].w * inversesqrt(max(dot(_3110, _3110), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _3119 = max(length(_3117), 0.001000000047497451305389404296875);
                vec3 _3125 = _3117 / vec3(_3119);
                float _3130 = clamp(dot(_441, _3125), 0.0, 1.0);
                vec3 _3132 = normalize(_3125 + _355);
                float _3134 = clamp(dot(_441, _3132), 0.0, 1.0);
                float _3137 = _504 * _504;
                float _3138 = _3137 * _3137;
                float _3142 = (((_3134 * _3138) - _3134) * _3134) + 1.0;
                float _3145 = _3137 / clamp(_3137 + clamp((lightAim[_2667].w * 0.5) / _3119, 0.0, 1.0), 0.0, 1.0);
                float _3151 = 1.0 - _3138;
                _3176 = ((_3053 * clamp(dot(_441, _3040), 0.0, 1.0)) * _2705) + ((_3053 * _3130) * ((_819 + ((vec3(_1484) - _819) * pow(1.0 - clamp(dot(_355, _3132), 0.0, 1.0), 5.0))) * min((((_3138 / (_3142 * _3142)) * _3145) * _3145) * (0.5 / max((_3130 * sqrt(((_515 * _515) * _3151) + _3138)) + (_515 * sqrt(((_3130 * _3130) * _3151) + _3138)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _3183;
            if (_2693 >= 0)
            {
                _3183 = any(greaterThan(_3176, _2664 * 0.00999999977648258209228515625));
            }
            else
            {
                _3183 = false;
            }
            vec3 _3498;
            if (_3183)
            {
                float _3496;
                do
                {
                    vec3 _3323 = pass_TEXCOORD0 - lightPlace[_2667].xyz;
                    float _3332 = ((2.0 * lightShadowPlace[_2693].w) * length(_3323)) / (lightShadowPlace[_2693].z / lightShadowTexel);
                    vec3 _3342 = _3323 + ((_441 * _3332) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_441, -normalize(_3323)), 0.0, 1.0)))));
                    bool _3348;
                    if (_2690 != 0)
                    {
                        _3348 = _2690 == 3;
                    }
                    else
                    {
                        _3348 = true;
                    }
                    vec3 _3426;
                    vec2 _3427;
                    if (_3348)
                    {
                        int _3417;
                        vec3 _3418;
                        do
                        {
                            vec3 _3366 = abs(_3342);
                            float _3367 = _3366.x;
                            float _3368 = _3366.y;
                            bool _3374;
                            if (_3367 >= _3368)
                            {
                                _3374 = _3367 >= _3366.z;
                            }
                            else
                            {
                                _3374 = false;
                            }
                            if (_3374)
                            {
                                bool _3378 = _3342.x > 0.0;
                                float _3386;
                                if (_3378)
                                {
                                    _3386 = _3342.z;
                                }
                                else
                                {
                                    _3386 = -_3342.z;
                                }
                                _3417 = _3378 ? 0 : 1;
                                _3418 = vec3(_3386, _3342.y, _3367);
                                break;
                            }
                            float _3389 = _3366.z;
                            if (_3368 >= _3389)
                            {
                                bool _3394 = _3342.y > 0.0;
                                float _3402;
                                if (_3394)
                                {
                                    _3402 = _3342.x;
                                }
                                else
                                {
                                    _3402 = -_3342.x;
                                }
                                _3417 = _3394 ? 2 : 3;
                                _3418 = vec3(_3402, _3342.z, _3368);
                                break;
                            }
                            bool _3406 = _3342.z > 0.0;
                            float _3414;
                            if (_3406)
                            {
                                _3414 = -_3342.x;
                            }
                            else
                            {
                                _3414 = _3342.x;
                            }
                            _3417 = _3406 ? 4 : 5;
                            _3418 = vec3(_3414, _3342.y, _3389);
                            break;
                        } while(false);
                        _3426 = _3418;
                        _3427 = lightShadowPlace[_2693].xy + (vec2(float(_3417 - 3 * (_3417 / 3)), float(_3417 / 3)) * lightShadowPlace[_2693].z);
                    }
                    else
                    {
                        bvec3 _3355 = bvec3(abs(lightAim[_2667].y) > 0.9900000095367431640625);
                        vec3 _3358 = normalize(cross(lightAim[_2667].xyz, vec3(_3355.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3355.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3355.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3426 = vec3(dot(_3342, _3358), dot(_3342, cross(_3358, lightAim[_2667].xyz)), dot(_3342, lightAim[_2667].xyz));
                        _3427 = lightShadowPlace[_2693].xy;
                    }
                    if (_3426.z <= 0.0500000007450580596923828125)
                    {
                        _3496 = 1.0;
                        break;
                    }
                    vec2 _3437 = ((_3426.xy / vec2(_3426.z * lightShadowPlace[_2693].w)) * 0.5) + vec2(0.5);
                    bool _3445;
                    if (!any(lessThan(_3437, vec2(0.0))))
                    {
                        _3445 = any(greaterThan(_3437, vec2(1.0)));
                    }
                    else
                    {
                        _3445 = true;
                    }
                    if (_3445)
                    {
                        _3496 = 1.0;
                        break;
                    }
                    float _3455 = (lightPlace[_2667].w / (lightPlace[_2667].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3426.z - (_3332 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3456 = vec2(lightShadowTexel);
                    vec2 _3457 = _3427 + _3456;
                    vec2 _3460 = (_3427 + vec2(lightShadowPlace[_2693].z)) - _3456;
                    vec2 _3462 = _3427 + (_3437 * lightShadowPlace[_2693].z);
                    float _3463 = lightShadowTexel * 1.7000000476837158203125;
                    float _3471;
                    _3471 = textureLod(lightShadowMap, vec3(clamp(_3462, _3457, _3460), _3455), 0.0) * 1.5;
                    for (int _3474 = 0; _3474 < 8; )
                    {
                        float _3480 = (float(_3474) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3471 += textureLod(lightShadowMap, vec3(clamp(_3462 + ((vec2(cos(_3480), sin(_3480)) * (((_3474 - 2 * (_3474 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3463), _3457, _3460), _3455), 0.0);
                        _3474++;
                        continue;
                    }
                    _3496 = _3471 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _3498 = _3176 * _3496;
            }
            else
            {
                bool _3192;
                if ((_2689 >= 128) ? _900 : false)
                {
                    _3192 = any(greaterThan(_3176, vec3(0.0)));
                }
                else
                {
                    _3192 = false;
                }
                vec3 _3318;
                if (_3192)
                {
                    vec3 _3195 = lightPlace[_2667].xyz - pass_TEXCOORD0;
                    float _3197 = max(length(_3195), 0.001000000047497451305389404296875);
                    vec3 _3199 = _3195 / vec3(_3197);
                    float _3202 = max(max(lightAim[_2667].w, 0.0199999995529651641845703125) / _3197, 0.00200000009499490261077880859375);
                    float _3204;
                    _3204 = 1.0;
                    float _3205;
                    int _3207 = 0;
                    for (;;)
                    {
                        bool _3215;
                        if (_3207 < 16)
                        {
                            _3215 = _3207 < capsuleCount;
                        }
                        else
                        {
                            _3215 = false;
                        }
                        if (_3215)
                        {
                            vec3 _3220 = capsuleBodies[_3207].xyz - pass_TEXCOORD0;
                            vec3 _3224 = _3220 - (_3199 * clamp(dot(_3220, _3199), 0.0, _3197));
                            if (dot(_3224, _3224) > (capsuleParts[_3207].z * capsuleParts[_3207].z))
                            {
                                _3205 = _3204;
                                int _3208 = _3207 + 1;
                                _3204 = _3205;
                                _3207 = _3208;
                                continue;
                            }
                            int _3234 = int(capsuleParts[_3207].x);
                            int _3237 = int(capsuleParts[_3207].y);
                            float _3239;
                            _3239 = _3204;
                            float _3240;
                            int _3242 = _3234;
                            for (;;)
                            {
                                bool _3251;
                                if (_3242 < (_3234 + _3237))
                                {
                                    _3251 = _3242 < 96;
                                }
                                else
                                {
                                    _3251 = false;
                                }
                                if (_3251)
                                {
                                    float _3316;
                                    do
                                    {
                                        vec3 _3259 = capsuleFrom[_3242].xyz - pass_TEXCOORD0;
                                        vec3 _3263 = capsuleTo[_3242].xyz - capsuleFrom[_3242].xyz;
                                        float _3265 = max(dot(_3263, _3263), 9.9999999392252902907785028219223e-09);
                                        float _3266 = dot(_3199, _3263);
                                        float _3268 = dot(_3263, _3259);
                                        float _3270 = _3265 - (_3266 * _3266);
                                        vec3 _3275 = _3259 + (_3263 * clamp((-_3268) / _3265, 0.0, 1.0));
                                        if (dot(_3275, _3275) < ((2.25 * capsuleFrom[_3242].w) * capsuleFrom[_3242].w))
                                        {
                                            _3316 = 1.0;
                                            break;
                                        }
                                        float _3291;
                                        if (_3270 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _3291 = clamp(((dot(_3199, _3259) * _3265) - (_3266 * _3268)) / _3270, 0.0, _3197);
                                        }
                                        else
                                        {
                                            _3291 = 0.0;
                                        }
                                        vec3 _3297 = _3259 + (_3263 * clamp(((_3266 * _3291) - _3268) / _3265, 0.0, 1.0));
                                        float _3299 = clamp(dot(_3199, _3297), 0.0, _3197);
                                        float _3300 = max(_3299, capsuleFrom[_3242].w);
                                        float _3304 = length(_3297 - (_3199 * _3299)) / _3300;
                                        float _3305 = capsuleFrom[_3242].w / _3300;
                                        _3316 = 1.0 - clamp((min(_3304 + _3305, _3202) - max(_3304 - _3305, -_3202)) / (2.0 * _3202), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _3240 = _3239 * _3316;
                                    _3239 = _3240;
                                    _3242++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _3205 = _3239;
                            int _3208 = _3207 + 1;
                            _3204 = _3205;
                            _3207 = _3208;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _3318 = _3176 * _3204;
                }
                else
                {
                    _3318 = _3176;
                }
                _3498 = _3318;
            }
            _2665 = _2664 + _3498;
            _2664 = _2665;
            _2667++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _3517;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _3510 = texture(texture5, pass_TEXCOORD1).xyz;
        _3517 = surfaceGlow.xyz * (_3510 * ((_3510 * ((_3510 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _3517 = surfaceGlow.xyz;
    }
    vec3 _3521 = (_2664 + _3517) * exposure;
    vec3 _3593;
    do
    {
        if (airHides.y <= 0.0)
        {
            _3593 = _3521;
            break;
        }
        float _3530 = max(length(_516), 0.001000000047497451305389404296875);
        float _3532 = dot(_516, sunDirection) / _3530;
        float _3535 = airAhead * airAhead;
        float _3541 = inversesqrt(max((1.0 + _3535) - ((2.0 * airAhead) * _3532), 9.9999997473787516355514526367188e-05));
        float _3570 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _3573 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _3574 = _3573 - _3570;
        float _3588;
        if (abs(_3574) > 0.001000000047497451305389404296875)
        {
            _3588 = (exp(-_3570) - exp(-_3573)) / _3574;
        }
        else
        {
            _3588 = exp(-_3570);
        }
        _3593 = mix(((airEven * (1.0 + (_3532 * _3532))) + (airForward * ((((1.0 - _3535) * _3541) * _3541) * _3541))) + airAround, _3521, exp((-airHides) * (_3530 * _3588)));
        break;
    } while(false);
    vec3 _3631;
    if (isUnbounded != 0)
    {
        _3631 = _3593;
    }
    else
    {
        vec3 _3630;
        do
        {
            float _3606 = max(_3593.x, max(_3593.y, _3593.z));
            if (_3606 < 0.7599999904632568359375)
            {
                _3630 = _3593;
                break;
            }
            float _3612 = 1.0 - (0.0576000027358531951904296875 / (_3606 + (-0.519999980926513671875)));
            _3630 = mix(mix(vec3(_3612), (_3593 * _3612) / vec3(_3606), vec3(1.0 / ((0.1500000059604644775390625 * (_3606 - _3612)) + 1.0))), mix(_3593, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3593, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3593)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3631 = _3630;
    }
    bool _3636;
    vec3 _3654;
    do
    {
        _3636 = mistAhead.w <= 0.0;
        if (_3636)
        {
            _3654 = viewPos;
            break;
        }
        vec3 _3641 = pass_TEXCOORD0 - mistEye;
        _3654 = mistEye + (_3641 * min(1.0 / max(dot(_3641, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _3726;
    do
    {
        if (fogThickness <= 0.0)
        {
            _3726 = _3631;
            break;
        }
        vec3 _3662 = pass_TEXCOORD0 - _3654;
        float _3667 = sqrt(dot(_3662, _3662) * dot(sunDirection.xz, sunDirection.xz));
        float _3676;
        if (_3667 > 9.9999997473787516355514526367188e-05)
        {
            _3676 = clamp(dot(_3662.xz, sunDirection.xz) / _3667, 0.0, 1.0);
        }
        else
        {
            _3676 = 0.0;
        }
        float _3703 = max((_3654.y - fogFloor) * fogThinning, -4.0);
        float _3706 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _3707 = _3706 - _3703;
        float _3721;
        if (abs(_3707) > 0.001000000047497451305389404296875)
        {
            _3721 = (exp(-_3703) - exp(-_3706)) / _3707;
        }
        else
        {
            _3721 = exp(-_3703);
        }
        _3726 = mix(mix(fogColor, fogSunColor, vec3(_3676)) + (fogGlow * pow(clamp(dot(normalize(_3662), sunDirection), 0.0, 1.0), 12.0)), _3631, vec3(exp(((-fogThickness) * length(_3662)) * _3721)));
        break;
    } while(false);
    vec3 _3860;
    do
    {
        if (_3636)
        {
            _3860 = _3726;
            break;
        }
        vec3 _3733 = pass_TEXCOORD0 - mistEye;
        float _3737 = dot(_3733, mistAhead.xyz);
        vec2 _3751 = vec2(0.5) + ((vec2(dot(_3733, mistAcross.xyz), dot(_3733, mistUpward.xyz)) * 0.5) / vec2(max(_3737, 9.9999997473787516355514526367188e-05)));
        float _3759 = sqrt(clamp(_3737 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _3762 = floor(_3759 + (-0.5));
        float _3763 = (_3759 - 1.0) - _3762;
        float _3764 = _3762 - 1.0;
        vec4 _3789;
        do
        {
            if (_3764 < 0.0)
            {
                _3789 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3779 = mistTile.xy * 0.5;
            _3789 = textureLod(mistMap, (vec2(_3764 - mistTile.z * trunc(_3764 / mistTile.z), floor(_3764 / mistTile.z)) + clamp(_3751, _3779, vec2(1.0) - _3779)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3790 = 0.5 - _3763;
        float _3796 = min(_3762 + 1.0, mistUpward.w - 1.0);
        vec4 _3821;
        do
        {
            if (_3796 < 0.0)
            {
                _3821 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3811 = mistTile.xy * 0.5;
            _3821 = textureLod(mistMap, (vec2(_3796 - mistTile.z * trunc(_3796 / mistTile.z), floor(_3796 / mistTile.z)) + clamp(_3751, _3811, vec2(1.0) - _3811)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3822 = 0.5 + _3763;
        vec4 _3850;
        do
        {
            if (_3762 < 0.0)
            {
                _3850 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3840 = mistTile.xy * 0.5;
            _3850 = textureLod(mistMap, (vec2(_3762 - mistTile.z * trunc(_3762 / mistTile.z), floor(_3762 / mistTile.z)) + clamp(_3751, _3840, vec2(1.0) - _3840)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _3855 = ((_3789 * ((0.5 * _3790) * _3790)) + (_3850 * (0.75 - (_3763 * _3763)))) + (_3821 * ((0.5 * _3822) * _3822));
        _3860 = (_3726 * _3855.w) + _3855.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_3860, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
