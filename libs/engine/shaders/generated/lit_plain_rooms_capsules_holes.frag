// Made from lit_plain_rooms_capsules_holes.frag.hlsl by tools/build_shaders.py; edit that file instead. d8ca9c0cd1251457
vec3 _230;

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
    vec4 _248 = texture(texture0, pass_TEXCOORD1);
    vec4 _253 = (_248 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _254 = _253.w;
    if (_254 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _260 = _253.xyz;
    vec3 _265 = _260 * ((_260 * ((_260 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _270 = normalize(pass_TEXCOORD3);
    vec3 _274 = normalize(viewPos - pass_TEXCOORD0);
    float _287;
    if ((surfaceMaps & 1) != 0)
    {
        _287 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _287 = surfaceNumbers.x;
    }
    float _298;
    if ((surfaceMaps & 4) != 0)
    {
        _298 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _298 = surfaceNumbers.y;
    }
    float _308;
    if ((surfaceMaps & 8) != 0)
    {
        _308 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _308 = 1.0;
    }
    vec3 _360;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _323 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _324 = dFdx(pass_TEXCOORD1);
        vec2 _325 = dFdy(pass_TEXCOORD1);
        vec3 _326 = dFdx(pass_TEXCOORD0);
        vec3 _328 = cross(dFdy(pass_TEXCOORD0), _270);
        vec3 _329 = cross(_270, _326);
        vec3 _334 = (_328 * _324.x) + (_329 * _325.x);
        vec3 _339 = (_328 * _324.y) + (_329 * _325.y);
        float _348 = inversesqrt(max(max(dot(_334, _334), dot(_339, _339)), 9.9999996826552253889678874634872e-21)) * ((dot(_326, _328) < 0.0) ? (-1.0) : 1.0);
        _360 = normalize((((_334 * _348) * _323.x) - ((_339 * _348) * _323.y)) + (_270 * _323.z));
    }
    else
    {
        _360 = _270;
    }
    vec3 _408;
    float _409;
    if (surfaceWetness > 0.0)
    {
        vec3 _366 = pass_TEXCOORD0 * 9.0;
        float _367 = _366.x;
        float _368 = _366.z;
        float _376 = _366.y;
        float _401 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_367 + (2.099999904632568359375 * sin(_368 * 0.699999988079071044921875))) + sin((_368 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_367 * 0.800000011920928955078125) + _376)))) + (0.5 * sin(((_367 + _368) * 2.900000095367431640625) + (_376 * 2.0)))) * 0.01200000010430812835693359375)));
        _408 = _265 * mix(1.0, 0.5, _401 * (1.0 - _287));
        _409 = mix(_298, min(_298, 0.180000007152557373046875), _401);
    }
    else
    {
        _408 = _265;
        _409 = _298;
    }
    float _410 = clamp(_409, 0.07999999821186065673828125, 1.0);
    vec3 _411 = dFdx(_360);
    vec3 _412 = dFdy(_360);
    float _417 = _410 * _410;
    float _423 = sqrt(sqrt(clamp((_417 * _417) + min(0.25 * (dot(_411, _411) + dot(_412, _412)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _425 = _408 * (1.0 - _287);
    vec3 _432 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _408, vec3(_287));
    vec3 _437 = normalize(sunDirection);
    float _438 = _423 * _423;
    float _439 = max(_438, 0.02999999932944774627685546875);
    vec3 _440 = _360 * _360;
    float _446 = _440.x;
    float _453 = _440.y;
    float _461 = _440.z;
    vec3 _464 = (((ambientCube[int(_360.x < 0.0)] * _446) + (ambientCube[(_360.y < 0.0) ? 3 : 2] * _453)) + (ambientCube[(_360.z < 0.0) ? 5 : 4] * _461)).xyz;
    float _512;
    vec3 _513;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _473 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _478 = _270 * _270;
        vec3 _506 = ((_473 * _473) * bakedRange) * clamp(_464 / max((((ambientCube[int(_270.x < 0.0)] * _478.x) + (ambientCube[(_270.y < 0.0) ? 3 : 2] * _478.y)) + (ambientCube[(_270.z < 0.0) ? 5 : 4] * _478.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _512 = clamp(dot(_506, vec3(0.333000004291534423828125)) / max(dot(_464, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _513 = _506;
    }
    else
    {
        _512 = 1.0;
        _513 = _464;
    }
    vec3 _519 = reflect(-_274, _360);
    vec4 _521 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _423) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _522 = _521.x;
    vec2 _532 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_522 * _522, exp2((-9.27999973297119140625) * max(dot(_360, _274), 0.001000000047497451305389404296875))) * _522) + _521.y)) + _521.zw;
    float _543;
    _543 = 0.0;
    float _544;
    int _546 = 0;
    for (;;)
    {
        bool _556;
        if (_546 < 16)
        {
            _556 = _546 < capsuleCount;
        }
        else
        {
            _556 = false;
        }
        if (_556)
        {
            vec3 _561 = capsuleBodies[_546].xyz - pass_TEXCOORD0;
            if (dot(_561, _561) > (capsuleBodies[_546].w * capsuleBodies[_546].w))
            {
                _544 = _543;
                int _547 = _546 + 1;
                _543 = _544;
                _546 = _547;
                continue;
            }
            int _571 = int(capsuleParts[_546].x);
            int _574 = int(capsuleParts[_546].y);
            float _576;
            _576 = _543;
            float _577;
            int _579 = _571;
            for (;;)
            {
                bool _588;
                if (_579 < (_571 + _574))
                {
                    _588 = _579 < 96;
                }
                else
                {
                    _588 = false;
                }
                if (_588)
                {
                    vec3 _598 = ((capsuleFrom[_579].xyz + capsuleTo[_579].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_598, _598) < (capsuleTo[_579].w * capsuleTo[_579].w))
                    {
                        vec3 _607 = capsuleFrom[_579].xyz - pass_TEXCOORD0;
                        vec3 _608 = capsuleTo[_579].xyz - pass_TEXCOORD0;
                        vec3 _609 = _608 - _607;
                        float _611 = max(dot(_609, _609), 9.9999999392252902907785028219223e-09);
                        float _614 = (-dot(_607, _609)) / _611;
                        vec3 _617 = _607 + (_609 * clamp(_614, 0.0, 1.0));
                        float _619 = max(length(_617), capsuleFrom[_579].w);
                        float _624 = inversesqrt(_611);
                        vec3 _625 = _609 * _624;
                        float _627 = max(length(_607), capsuleFrom[_579].w);
                        float _629 = max(length(_608), capsuleFrom[_579].w);
                        float _655 = capsuleTo[_579].w - ((0.5 * _611) * _624);
                        _577 = _576 + ((clamp((((dot(_360, _607) / _627) + (dot(_360, _608) / _629)) + ((2.0 * dot(_360, _617)) / _619)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _619) * _619) / max(_655 * _655, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_579].w * capsuleFrom[_579].w) / (_619 * _619)) + (((0.6366198062896728515625 * capsuleFrom[_579].w) / max(length(_607 + (_609 * _614)), capsuleFrom[_579].w)) * abs((dot(_608, _625) / _629) - (dot(_607, _625) / _627)))));
                    }
                    else
                    {
                        _577 = _576;
                    }
                    _576 = _577;
                    _579++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _544 = _576;
            int _547 = _546 + 1;
            _543 = _544;
            _546 = _547;
            continue;
        }
        else
        {
            break;
        }
    }
    float _669 = _308 * exp(-_543);
    vec3 _868;
    do
    {
        vec3 _815;
        bool _816;
        int _674 = 0;
        for (;;)
        {
            bool _685;
            if (_674 < 4)
            {
                _685 = _674 < roomCount;
            }
            else
            {
                _685 = false;
            }
            if (_685)
            {
                bool _701;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_674].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _701 = all(lessThan(pass_TEXCOORD0, roomHigh[_674].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _701 = false;
                }
                if (_701)
                {
                    float _708 = _519.x;
                    float _715;
                    if (_708 < 0.0)
                    {
                        _715 = min(_708, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _715 = max(_708, 9.9999997473787516355514526367188e-06);
                    }
                    float _716 = _519.y;
                    float _723;
                    if (_716 < 0.0)
                    {
                        _723 = min(_716, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _723 = max(_716, 9.9999997473787516355514526367188e-06);
                    }
                    float _724 = _519.z;
                    float _731;
                    if (_724 < 0.0)
                    {
                        _731 = min(_724, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _731 = max(_724, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _732 = vec3(_715, _723, _731);
                    vec3 _740 = max((roomLow[_674].xyz - pass_TEXCOORD0) / _732, (roomHigh[_674].xyz - pass_TEXCOORD0) / _732);
                    vec3 _753 = normalize((pass_TEXCOORD0 + (_732 * max(min(_740.x, min(_740.y, _740.z)), 0.0))) - roomPlace[_674].xyz);
                    float _757 = exp2(-floor((clamp((_423 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _763 = reflectionSize * _757;
                    vec3 _773 = _753 / vec3((abs(_753.x) + abs(_753.y)) + abs(_753.z));
                    vec2 _791;
                    if (_773.y >= 0.0)
                    {
                        _791 = _773.xz;
                    }
                    else
                    {
                        _791 = (vec2(1.0) - abs(_773.zx)) * vec2((_773.x < 0.0) ? (-1.0) : 1.0, (_773.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _815 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _757), float(_674)) + ((((((_791 * 0.5) + vec2(0.5)) * (_763 - 2.0)) + vec2(1.0)) / vec2(_763)) * _757)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _512, clamp(_423 * 2.0, 0.0, 1.0));
                    _816 = true;
                    break;
                }
                _674++;
                continue;
            }
            else
            {
                _815 = _230;
                _816 = false;
                break;
            }
        }
        if (_816)
        {
            _868 = _815;
            break;
        }
        vec3 _866;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _825 = _519 * _519;
                _866 = (((ambientCube[int(_519.x < 0.0)] * _825.x) + (ambientCube[(_519.y < 0.0) ? 3 : 2] * _825.y)) + (ambientCube[(_519.z < 0.0) ? 5 : 4] * _825.z)).xyz;
                break;
            }
            float _854 = _519.y;
            _866 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_854, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _438, 0.0199999995529651641845703125 + _438, _854)));
            break;
        } while(false);
        _868 = _866 * _512;
        break;
    } while(false);
    vec3 _871 = (((_513 * (1.0 + surfaceMoreSky)) * _425) + (_868 * ((_432 * _532.x) + vec3(_532.y * clamp(50.0 * _432.y, 0.0, 1.0))))) * _669;
    vec3 _903;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _877 = -_360;
        _903 = _871 + ((((((ambientCube[int(_877.x < 0.0)] * _446) + (ambientCube[(_877.y < 0.0) ? 3 : 2] * _453)) + (ambientCube[(_877.z < 0.0) ? 5 : 4] * _461)).xyz * surfaceGlow.w) * _425) * _669);
    }
    else
    {
        _903 = _871;
    }
    vec3 _1394;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _918;
        int _922;
        float _1149;
        do
        {
            _918 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _919 = dFdx(_918);
            vec3 _920 = dFdy(_918);
            _922 = shadowsEnabled;
            if (_922 == 0)
            {
                _1149 = 0.0;
                break;
            }
            float _926 = dot(_270, _437);
            if (_926 <= 0.0)
            {
                _1149 = 1.0;
                break;
            }
            if (_918.z > 1.0)
            {
                _1149 = 0.0;
                break;
            }
            float _937 = 1.0 - (32.0 * shadowTexel);
            vec2 _941 = _918.xy - vec2(0.5);
            vec2 _946 = abs((_941 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _950 = max(_946.x, _946.y) * 2.0;
            bool _957;
            if (_950 >= _937)
            {
                _957 = shadowCount > 1;
            }
            else
            {
                _957 = false;
            }
            int _958 = int(_957);
            bool _959 = false;
            bool _960 = true;
            float _976;
            if (!_957)
            {
                _976 = _950;
            }
            else
            {
                vec2 _971 = abs((_941 * shadowAreas[1].x) + shadowAreas[1].yz);
                _976 = max(_971.x, _971.y) * 2.0;
            }
            if (_976 >= _937)
            {
                _1149 = 0.0;
                break;
            }
            float _985 = _919.x;
            float _986 = _920.y;
            float _988 = _919.y;
            float _989 = _920.x;
            float _992 = _919.z;
            float _994 = _920.z;
            vec3 _1024 = vec3(_919.xy * shadowAreas[_958].x, _992);
            vec3 _1029 = vec3(_920.xy * shadowAreas[_958].x, _994);
            int _1032 = 0;
            int _1033 = 0;
            float _1039 = shadowTexel * 0.75;
            float _1040 = _918.z - ((shadowTexelDepth / shadowAreas[_958].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_926 * _926, 1.0)) / _926, ((length(vec2((_992 * _986) - (_988 * _994), (_985 * _994) - (_992 * _989))) / max(abs((_985 * _986) - (_988 * _989)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1046 = abs(_1024.xy) + abs(_1029.xy);
            float _1050 = max(max(_1046.x, _1046.y), 1.0000000116860974230803549289703e-07);
            float _1053 = min(1.0, (10.0 * shadowTexel) / _1050);
            float _1054 = 0.560000002384185791015625 * _1053;
            vec3 _1055 = _1024 * _1054;
            float _1056 = 0.189999997615814208984375 * _1053;
            vec3 _1057 = _1024 * _1056;
            vec3 _1058 = _1029 * _1054;
            vec3 _1059 = _1029 * _1056;
            float _1061 = shadowTexel * (-0.75);
            vec3 _1063 = (_1057 + _1058) + vec3(_1061, _1061, 0.0);
            vec2 _1067 = vec2(float(_958 - 2 * (_958 / 2)), 0.0) + vec3(((_941 * shadowAreas[_958].x) + vec2(0.5)) + shadowAreas[_958].yz, _1040).xy;
            vec3 _1080 = (_1055 - _1059) + vec3(_1039, _1061, 0.0);
            vec3 _1094 = (_1059 - _1055) + vec3(_1061, _1039, 0.0);
            vec3 _1108 = (vec3(_1039, _1039, 0.0) - _1057) - _1058;
            float _1121 = 2.5 * shadowTexel;
            float _1132 = clamp(((((((textureLod(shadowMap, vec3((_1067 + _1063.xy) * shadowSpace, _1040 + min(_1063.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1067 + _1080.xy) * shadowSpace, _1040 + min(_1080.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1067 + _1094.xy) * shadowSpace, _1040 + min(_1094.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1067 + _1108.xy) * shadowSpace, _1040 + min(_1108.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1121 / clamp(1.5 * _1050, shadowTexel * 0.3125, _1121), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1133 = 2;
            int _1134 = 1;
            float _1148;
            if ((_957 ? 2 : 1) < shadowCount)
            {
                _1148 = 1.0 - _1132;
            }
            else
            {
                _1148 = (1.0 - _1132) * clamp((_937 - _976) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1149 = _1148;
            break;
        } while(false);
        float _1150 = 1.0 - _1149;
        bool _1157;
        if (_922 != 0)
        {
            _1157 = shadowCount == 0;
        }
        else
        {
            _1157 = true;
        }
        bool _1163;
        if (!_1157)
        {
            _1163 = _918.z > 1.0;
        }
        else
        {
            _1163 = true;
        }
        bool _1188;
        if (!_1163)
        {
            int _1169 = shadowCount - 1;
            vec2 _1178 = abs(((_918.xy - vec2(0.5)) * shadowAreas[_1169].x) + shadowAreas[_1169].yz);
            _1188 = (max(_1178.x, _1178.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1188 = true;
        }
        float _1312;
        if (_1188)
        {
            float _1194 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1196;
            _1196 = 1.0;
            float _1197;
            int _1199 = 0;
            for (;;)
            {
                bool _1209;
                if (_1199 < 16)
                {
                    _1209 = _1199 < capsuleCount;
                }
                else
                {
                    _1209 = false;
                }
                if (_1209)
                {
                    vec3 _1214 = capsuleBodies[_1199].xyz - pass_TEXCOORD0;
                    vec3 _1218 = _1214 - (_437 * clamp(dot(_1214, _437), 0.0, 10000.0));
                    if (dot(_1218, _1218) > (capsuleParts[_1199].z * capsuleParts[_1199].z))
                    {
                        _1197 = _1196;
                        int _1200 = _1199 + 1;
                        _1196 = _1197;
                        _1199 = _1200;
                        continue;
                    }
                    int _1228 = int(capsuleParts[_1199].x);
                    int _1231 = int(capsuleParts[_1199].y);
                    float _1233;
                    _1233 = _1196;
                    float _1234;
                    int _1236 = _1228;
                    for (;;)
                    {
                        bool _1245;
                        if (_1236 < (_1228 + _1231))
                        {
                            _1245 = _1236 < 96;
                        }
                        else
                        {
                            _1245 = false;
                        }
                        if (_1245)
                        {
                            float _1310;
                            do
                            {
                                vec3 _1253 = capsuleFrom[_1236].xyz - pass_TEXCOORD0;
                                vec3 _1257 = capsuleTo[_1236].xyz - capsuleFrom[_1236].xyz;
                                float _1259 = max(dot(_1257, _1257), 9.9999999392252902907785028219223e-09);
                                float _1260 = dot(_437, _1257);
                                float _1262 = dot(_1257, _1253);
                                float _1264 = _1259 - (_1260 * _1260);
                                vec3 _1269 = _1253 + (_1257 * clamp((-_1262) / _1259, 0.0, 1.0));
                                if (dot(_1269, _1269) < ((2.25 * capsuleFrom[_1236].w) * capsuleFrom[_1236].w))
                                {
                                    _1310 = 1.0;
                                    break;
                                }
                                float _1285;
                                if (_1264 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1285 = clamp(((dot(_437, _1253) * _1259) - (_1260 * _1262)) / _1264, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1285 = 0.0;
                                }
                                vec3 _1291 = _1253 + (_1257 * clamp(((_1260 * _1285) - _1262) / _1259, 0.0, 1.0));
                                float _1293 = clamp(dot(_437, _1291), 0.0, 10000.0);
                                float _1294 = max(_1293, capsuleFrom[_1236].w);
                                float _1298 = length(_1291 - (_437 * _1293)) / _1294;
                                float _1299 = capsuleFrom[_1236].w / _1294;
                                _1310 = 1.0 - clamp((min(_1298 + _1299, _1194) - max(_1298 - _1299, -_1194)) / (2.0 * _1194), 0.0, 1.0);
                                break;
                            } while(false);
                            _1234 = _1233 * _1310;
                            _1233 = _1234;
                            _1236++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1197 = _1233;
                    int _1200 = _1199 + 1;
                    _1196 = _1197;
                    _1199 = _1200;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1312 = _1150 * _1196;
        }
        else
        {
            _1312 = _1150;
        }
        float _1313 = dot(_360, _437);
        vec3 _1316 = normalize(_437 + _274);
        vec3 _1317 = cross(_360, _1316);
        float _1319 = clamp(dot(_437, _1316), 0.0, 1.0);
        float _1322 = clamp(dot(_360, _1316), 0.0, 1.0) * _439;
        float _1326 = _439 / (dot(_1317, _1317) + (_1322 * _1322));
        float _1390;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1390 = 1.0;
                break;
            }
            vec2 _1367 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1369 = abs(_1367 - vec2(0.5));
            _1390 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1367, 0.0).x, clamp((0.5 - max(_1369.x, _1369.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1394 = _903 + ((((sunColor * clamp(_1313, 0.0, 1.0)) * (_425 + (_432 * min((_1326 * _1326) / (max(_1319 * _1319, 0.100000001490116119384765625) * ((_439 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _425) * (surfaceGlow.w * clamp(-_1313, 0.0, 1.0)))) * (_1312 * _1390));
    }
    else
    {
        _1394 = _903;
    }
    vec3 _1396;
    _1396 = _1394;
    vec3 _1397;
    int _1399 = 0;
    for (;;)
    {
        bool _1409;
        if (_1399 < 32)
        {
            _1409 = _1399 < lightCount;
        }
        else
        {
            _1409 = false;
        }
        if (_1409)
        {
            vec3 _1414 = lightPlace[_1399].xyz - pass_TEXCOORD0;
            float _1415 = dot(_1414, _1414);
            float _1418 = lightPlace[_1399].w * lightPlace[_1399].w;
            if (_1415 < _1418)
            {
                int _1430 = int(lightColor[_1399].w) & 3;
                vec3 _1443;
                if (_1430 >= 2)
                {
                    _1443 = _1414 + (lightSide[_1399].xyz * clamp((-dot(_1414, lightSide[_1399].xyz)) / max(dot(lightSide[_1399].xyz, lightSide[_1399].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1443 = _1414;
                }
                float _1444 = dot(_1443, _1443);
                vec3 _1447 = _1443 * inversesqrt(max(_1444, 9.9999999747524270787835121154785e-07));
                float _1448 = _1415 / _1418;
                float _1451 = clamp(1.0 - (_1448 * _1448), 0.0, 1.0);
                float _1457 = (_1451 * _1451) / max(_1444, max(lightAim[_1399].w * lightAim[_1399].w, 0.00999999977648258209228515625));
                float _1481;
                if (_1430 == 1)
                {
                    float _1469 = clamp((dot(-_1447, lightAim[_1399].xyz) - lightSide[_1399].x) * lightSide[_1399].y, 0.0, 1.0);
                    _1481 = _1457 * (_1469 * _1469);
                }
                else
                {
                    float _1480;
                    if (_1430 == 2)
                    {
                        _1480 = _1457 * clamp(-dot(_1447, lightAim[_1399].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1480 = _1457;
                    }
                    _1481 = _1480;
                }
                bvec3 _1490 = bvec3((int(lightColor[_1399].w) & 64) != 0);
                vec3 _1495 = normalize(_1447 + _274);
                vec3 _1496 = cross(_360, _1495);
                float _1498 = clamp(dot(_1447, _1495), 0.0, 1.0);
                float _1501 = clamp(dot(_360, _1495), 0.0, 1.0) * _439;
                float _1505 = _439 / (dot(_1496, _1496) + (_1501 * _1501));
                vec3 _1517 = (min(lightColor[_1399].xyz * _1481, vec3(1000.0)) * clamp(dot(_360, _1447), 0.0, 1.0)) * (vec3(_1490.x ? vec3(0.0).x : _425.x, _1490.y ? vec3(0.0).y : _425.y, _1490.z ? vec3(0.0).z : _425.z) + (_432 * min((_1505 * _1505) / (max(_1498 * _1498, 0.100000001490116119384765625) * ((_439 * 4.0) + 2.0)), 64.0)));
                bool _1523;
                if (lightColor[_1399].w >= 128.0)
                {
                    _1523 = any(greaterThan(_1517, vec3(0.0)));
                }
                else
                {
                    _1523 = false;
                }
                vec3 _1652;
                if (_1523)
                {
                    float _1527 = max(length(_1414), 0.001000000047497451305389404296875);
                    vec3 _1529 = _1414 / vec3(_1527);
                    float _1534 = max(max(lightAim[_1399].w, 0.0199999995529651641845703125) / _1527, 0.00200000009499490261077880859375);
                    float _1536;
                    _1536 = 1.0;
                    float _1537;
                    int _1539 = 0;
                    for (;;)
                    {
                        bool _1549;
                        if (_1539 < 16)
                        {
                            _1549 = _1539 < capsuleCount;
                        }
                        else
                        {
                            _1549 = false;
                        }
                        if (_1549)
                        {
                            vec3 _1554 = capsuleBodies[_1539].xyz - pass_TEXCOORD0;
                            vec3 _1558 = _1554 - (_1529 * clamp(dot(_1554, _1529), 0.0, _1527));
                            if (dot(_1558, _1558) > (capsuleParts[_1539].z * capsuleParts[_1539].z))
                            {
                                _1537 = _1536;
                                int _1540 = _1539 + 1;
                                _1536 = _1537;
                                _1539 = _1540;
                                continue;
                            }
                            int _1568 = int(capsuleParts[_1539].x);
                            int _1571 = int(capsuleParts[_1539].y);
                            float _1573;
                            _1573 = _1536;
                            float _1574;
                            int _1576 = _1568;
                            for (;;)
                            {
                                bool _1585;
                                if (_1576 < (_1568 + _1571))
                                {
                                    _1585 = _1576 < 96;
                                }
                                else
                                {
                                    _1585 = false;
                                }
                                if (_1585)
                                {
                                    float _1650;
                                    do
                                    {
                                        vec3 _1593 = capsuleFrom[_1576].xyz - pass_TEXCOORD0;
                                        vec3 _1597 = capsuleTo[_1576].xyz - capsuleFrom[_1576].xyz;
                                        float _1599 = max(dot(_1597, _1597), 9.9999999392252902907785028219223e-09);
                                        float _1600 = dot(_1529, _1597);
                                        float _1602 = dot(_1597, _1593);
                                        float _1604 = _1599 - (_1600 * _1600);
                                        vec3 _1609 = _1593 + (_1597 * clamp((-_1602) / _1599, 0.0, 1.0));
                                        if (dot(_1609, _1609) < ((2.25 * capsuleFrom[_1576].w) * capsuleFrom[_1576].w))
                                        {
                                            _1650 = 1.0;
                                            break;
                                        }
                                        float _1625;
                                        if (_1604 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1625 = clamp(((dot(_1529, _1593) * _1599) - (_1600 * _1602)) / _1604, 0.0, _1527);
                                        }
                                        else
                                        {
                                            _1625 = 0.0;
                                        }
                                        vec3 _1631 = _1593 + (_1597 * clamp(((_1600 * _1625) - _1602) / _1599, 0.0, 1.0));
                                        float _1633 = clamp(dot(_1529, _1631), 0.0, _1527);
                                        float _1634 = max(_1633, capsuleFrom[_1576].w);
                                        float _1638 = length(_1631 - (_1529 * _1633)) / _1634;
                                        float _1639 = capsuleFrom[_1576].w / _1634;
                                        _1650 = 1.0 - clamp((min(_1638 + _1639, _1534) - max(_1638 - _1639, -_1534)) / (2.0 * _1534), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1574 = _1573 * _1650;
                                    _1573 = _1574;
                                    _1576++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1537 = _1573;
                            int _1540 = _1539 + 1;
                            _1536 = _1537;
                            _1539 = _1540;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1652 = _1517 * _1536;
                }
                else
                {
                    _1652 = _1517;
                }
                _1397 = _1396 + _1652;
            }
            else
            {
                _1397 = _1396;
            }
            _1396 = _1397;
            _1399++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1672;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1665 = texture(texture5, pass_TEXCOORD1).xyz;
        _1672 = surfaceGlow.xyz * (_1665 * ((_1665 * ((_1665 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1672 = surfaceGlow.xyz;
    }
    vec3 _1676 = (_1396 + _1672) * exposure;
    vec3 _1749;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1749 = _1676;
            break;
        }
        vec3 _1684 = pass_TEXCOORD0 - viewPos;
        float _1686 = max(length(_1684), 0.001000000047497451305389404296875);
        float _1688 = dot(_1684, sunDirection) / _1686;
        float _1691 = airAhead * airAhead;
        float _1697 = inversesqrt(max((1.0 + _1691) - ((2.0 * airAhead) * _1688), 9.9999997473787516355514526367188e-05));
        float _1726 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1729 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1730 = _1729 - _1726;
        float _1744;
        if (abs(_1730) > 0.001000000047497451305389404296875)
        {
            _1744 = (exp(-_1726) - exp(-_1729)) / _1730;
        }
        else
        {
            _1744 = exp(-_1726);
        }
        _1749 = mix(((airEven * (1.0 + (_1688 * _1688))) + (airForward * ((((1.0 - _1691) * _1697) * _1697) * _1697))) + airAround, _1676, exp((-airHides) * (_1686 * _1744)));
        break;
    } while(false);
    vec3 _1787;
    if (isUnbounded != 0)
    {
        _1787 = _1749;
    }
    else
    {
        vec3 _1786;
        do
        {
            float _1762 = max(_1749.x, max(_1749.y, _1749.z));
            if (_1762 < 0.7599999904632568359375)
            {
                _1786 = _1749;
                break;
            }
            float _1768 = 1.0 - (0.0576000027358531951904296875 / (_1762 + (-0.519999980926513671875)));
            _1786 = mix(mix(vec3(_1768), (_1749 * _1768) / vec3(_1762), vec3(1.0 / ((0.1500000059604644775390625 * (_1762 - _1768)) + 1.0))), mix(_1749, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1749, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1749)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1787 = _1786;
    }
    vec3 _1859;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1859 = _1787;
            break;
        }
        vec3 _1795 = pass_TEXCOORD0 - viewPos;
        float _1800 = sqrt(dot(_1795, _1795) * dot(sunDirection.xz, sunDirection.xz));
        float _1809;
        if (_1800 > 9.9999997473787516355514526367188e-05)
        {
            _1809 = clamp(dot(_1795.xz, sunDirection.xz) / _1800, 0.0, 1.0);
        }
        else
        {
            _1809 = 0.0;
        }
        float _1836 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _1839 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1840 = _1839 - _1836;
        float _1854;
        if (abs(_1840) > 0.001000000047497451305389404296875)
        {
            _1854 = (exp(-_1836) - exp(-_1839)) / _1840;
        }
        else
        {
            _1854 = exp(-_1836);
        }
        _1859 = mix(mix(fogColor, fogSunColor, vec3(_1809)) + (fogGlow * pow(clamp(dot(normalize(_1795), sunDirection), 0.0, 1.0), 12.0)), _1787, vec3(exp(((-fogThickness) * length(_1795)) * _1854)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1859, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _254);
}
