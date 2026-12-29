// Made from lit_solid.frag.hlsl by tools/build_shaders.py; edit that file instead. ca54290366e99ff6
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
uniform vec4 waterLightPlace;
uniform vec3 waterTakes;
uniform float waterPattern;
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
    vec4 _323 = texture(texture0, pass_TEXCOORD1);
    vec3 _340 = vec4(mix(vec3(1.0), (_323 * colDiffuse).xyz, vec3(clamp(pass_TEXCOORD2.w, 0.0, 1.0))) * clamp(pass_TEXCOORD2.xyz, vec3(0.0), vec3(1.0)), 1.0).xyz;
    vec3 _345 = _340 * ((_340 * ((_340 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _350 = normalize(pass_TEXCOORD3);
    vec3 _354 = normalize(viewPos - pass_TEXCOORD0);
    float _367;
    if ((surfaceMaps & 1) != 0)
    {
        _367 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _367 = surfaceNumbers.x;
    }
    float _378;
    if ((surfaceMaps & 4) != 0)
    {
        _378 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _378 = surfaceNumbers.y;
    }
    float _388;
    if ((surfaceMaps & 8) != 0)
    {
        _388 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _388 = 1.0;
    }
    vec3 _440;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _403 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _404 = dFdx(pass_TEXCOORD1);
        vec2 _405 = dFdy(pass_TEXCOORD1);
        vec3 _406 = dFdx(pass_TEXCOORD0);
        vec3 _408 = cross(dFdy(pass_TEXCOORD0), _350);
        vec3 _409 = cross(_350, _406);
        vec3 _414 = (_408 * _404.x) + (_409 * _405.x);
        vec3 _419 = (_408 * _404.y) + (_409 * _405.y);
        float _428 = inversesqrt(max(max(dot(_414, _414), dot(_419, _419)), 9.9999996826552253889678874634872e-21)) * ((dot(_406, _408) < 0.0) ? (-1.0) : 1.0);
        _440 = normalize((((_414 * _428) * _403.x) - ((_419 * _428) * _403.y)) + (_350 * _403.z));
    }
    else
    {
        _440 = _350;
    }
    vec3 _488;
    float _489;
    if (surfaceWetness > 0.0)
    {
        vec3 _446 = pass_TEXCOORD0 * 9.0;
        float _447 = _446.x;
        float _448 = _446.z;
        float _456 = _446.y;
        float _481 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_447 + (2.099999904632568359375 * sin(_448 * 0.699999988079071044921875))) + sin((_448 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_447 * 0.800000011920928955078125) + _456)))) + (0.5 * sin(((_447 + _448) * 2.900000095367431640625) + (_456 * 2.0)))) * 0.01200000010430812835693359375)));
        _488 = _345 * mix(1.0, 0.5, _481 * (1.0 - _367));
        _489 = mix(_378, min(_378, 0.180000007152557373046875), _481);
    }
    else
    {
        _488 = _345;
        _489 = _378;
    }
    float _490 = clamp(_489, 0.07999999821186065673828125, 1.0);
    vec3 _491 = dFdx(_440);
    vec3 _492 = dFdy(_440);
    float _497 = _490 * _490;
    float _503 = sqrt(sqrt(clamp((_497 * _497) + min(0.25 * (dot(_491, _491) + dot(_492, _492)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _505 = _488 * (1.0 - _367);
    float _514 = max(dot(_440, _354), 0.001000000047497451305389404296875);
    vec3 _515 = pass_TEXCOORD0 - viewPos;
    float _518 = dot(_515, viewForward);
    float _576;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _576 = 1.0;
            break;
        }
        vec2 _533 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _534 = floor(_533);
        vec2 _535 = _533 - _534;
        float _537;
        float _540;
        _537 = 0.0;
        _540 = 0.0;
        for (int _542 = 0; _542 < 4; )
        {
            vec2 _550 = vec2(float(_542 - 2 * (_542 / 2)), float(_542 / 2));
            vec4 _559 = textureLod(nookMap, ((_534 + _550) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _561 = mix(vec2(1.0) - _535, _535, _550);
            float _572 = ((_561.x * _561.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_559.y - _518) / max(_518, 0.100000001490116119384765625)));
            _537 += _572;
            _540 += (_559.x * _572);
            _542++;
            continue;
        }
        _576 = _540 / _537;
        break;
    } while(false);
    vec3 _579 = normalize(sunDirection);
    vec2 _581 = dFdx(pass_TEXCOORD0.xz);
    vec2 _582 = dFdy(pass_TEXCOORD0.xz);
    vec3 _742;
    vec3 _743;
    float _744;
    do
    {
        vec2 _591 = (pass_TEXCOORD0.xz - waterLightPlace.xy) * waterLightPlace.z;
        bool _599;
        if (waterLightPlace.z > 0.0)
        {
            _599 = any(greaterThan(abs(_591 - vec2(0.5)), vec2(0.500500023365020751953125)));
        }
        else
        {
            _599 = true;
        }
        if (_599)
        {
            _742 = vec3(1.0);
            _743 = vec3(1.0);
            _744 = 1.0;
            break;
        }
        vec4 _605 = textureLod(waterLightMap, _591, 0.0);
        float _607 = _605.w;
        float _615 = ((_605.y / max(_607, 0.00999999977648258209228515625)) + waterLightPlace.w) - pass_TEXCOORD0.y;
        bool _620;
        if (_615 > 0.0)
        {
            _620 = _607 < 0.5;
        }
        else
        {
            _620 = true;
        }
        if (_620)
        {
            _742 = vec3(1.0);
            _743 = vec3(1.0);
            _744 = 1.0;
            break;
        }
        vec3 _630 = refract(-normalize(vec3(_579.x, max(_579.y, 0.0500000007450580596923828125), _579.z)), vec3(0.0, 1.0, 0.0), 0.750187575817108154296875);
        float _632 = _630.y;
        vec2 _636 = pass_TEXCOORD0.xz + ((_630.xz / vec2(_632)) * _615);
        vec4 _654 = textureGrad(waterPatternMap, _636 * vec2(0.4000000059604644775390625), _581 * vec2(0.4000000059604644775390625), _582 * vec2(0.4000000059604644775390625));
        float _658 = log2(max(_615 * 0.87999999523162841796875, 0.001000000047497451305389404296875) * 8.3333339691162109375);
        float _659 = _658 * 0.666666686534881591796875;
        float _670 = _654.w;
        float _673 = _654.x;
        float _681 = log2(max(_615, 0.001000000047497451305389404296875) * 8.3333339691162109375);
        float _682 = _681 * 0.666666686534881591796875;
        float _703 = log2(max(_615 * 1.13999998569488525390625, 0.001000000047497451305389404296875) * 8.3333339691162109375);
        float _704 = _703 * 0.666666686534881591796875;
        vec3 _727 = max(mix(vec3(1.0), vec3((dot(_654, clamp(vec4(1.0) - abs(vec4(_659) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_659 - 3.0, 0.0, 1.0) * _670)) + (clamp(_658 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _673, clamp(_615 * 7.3333339691162109375, 0.0, 1.0))), (dot(_654, clamp(vec4(1.0) - abs(vec4(_682) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_682 - 3.0, 0.0, 1.0) * _670)) + (clamp(_681 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _673, clamp(_615 * 8.3333339691162109375, 0.0, 1.0))), (dot(_654, clamp(vec4(1.0) - abs(vec4(_704) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_704 - 3.0, 0.0, 1.0) * _670)) + (clamp(_703 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _673, clamp(_615 * 9.50000095367431640625, 0.0, 1.0)))), vec3(waterPattern)), vec3(0.0));
        _742 = (_727 * mix(1.0, textureLod(waterLightMap, clamp((_636 - waterLightPlace.xy) * waterLightPlace.z, vec2(0.0), vec2(1.0)), 0.0).x, clamp(_615 * 10.0, 0.0, 1.0))) * exp(waterTakes * (_615 / _632));
        _743 = exp((waterTakes * (-1.2000000476837158203125)) * _615);
        _744 = 1.0 - (0.89999997615814208984375 * clamp(_615 * 100.0, 0.0, 1.0));
        break;
    } while(false);
    vec3 _745 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _488, vec3(_367)) * _744;
    bool _747 = (surfaceMaps & 32) != 0;
    float _752;
    if (_747)
    {
        _752 = mix(1.0, _576, 0.5);
    }
    else
    {
        _752 = _576;
    }
    float _753 = min(_388, _752);
    vec3 _754 = _440 * _440;
    bool _756 = _440.x < 0.0;
    float _760 = _754.x;
    bool _763 = _440.y < 0.0;
    float _767 = _754.y;
    bool _771 = _440.z < 0.0;
    float _775 = _754.z;
    vec3 _778 = (((ambientCube[int(_756)] * _760) + (ambientCube[_763 ? 3 : 2] * _767)) + (ambientCube[_771 ? 5 : 4] * _775)).xyz;
    vec3 _819;
    if (_747)
    {
        vec3 _785 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _786 = _350 * _350;
        _819 = ((_785 * _785) * bakedRange) * clamp(_778 / max((((ambientCube[int(_350.x < 0.0)] * _786.x) + (ambientCube[(_350.y < 0.0) ? 3 : 2] * _786.y)) + (ambientCube[(_350.z < 0.0) ? 5 : 4] * _786.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _819 = _778;
    }
    bool _826 = capsuleCount > 0;
    float _955;
    if (_826)
    {
        float _830;
        _830 = 0.0;
        float _831;
        int _833 = 0;
        for (;;)
        {
            bool _841;
            if (_833 < 16)
            {
                _841 = _833 < capsuleCount;
            }
            else
            {
                _841 = false;
            }
            if (_841)
            {
                vec3 _846 = capsuleBodies[_833].xyz - pass_TEXCOORD0;
                if (dot(_846, _846) > (capsuleBodies[_833].w * capsuleBodies[_833].w))
                {
                    _831 = _830;
                    int _834 = _833 + 1;
                    _830 = _831;
                    _833 = _834;
                    continue;
                }
                int _856 = int(capsuleParts[_833].x);
                int _859 = int(capsuleParts[_833].y);
                float _861;
                _861 = _830;
                float _862;
                int _864 = _856;
                for (;;)
                {
                    bool _873;
                    if (_864 < (_856 + _859))
                    {
                        _873 = _864 < 96;
                    }
                    else
                    {
                        _873 = false;
                    }
                    if (_873)
                    {
                        vec3 _883 = ((capsuleFrom[_864].xyz + capsuleTo[_864].xyz) * 0.5) - pass_TEXCOORD0;
                        if (dot(_883, _883) < (capsuleTo[_864].w * capsuleTo[_864].w))
                        {
                            vec3 _892 = capsuleFrom[_864].xyz - pass_TEXCOORD0;
                            vec3 _893 = capsuleTo[_864].xyz - pass_TEXCOORD0;
                            vec3 _894 = _893 - _892;
                            float _896 = max(dot(_894, _894), 9.9999999392252902907785028219223e-09);
                            float _899 = (-dot(_892, _894)) / _896;
                            vec3 _902 = _892 + (_894 * clamp(_899, 0.0, 1.0));
                            float _904 = max(length(_902), capsuleFrom[_864].w);
                            float _909 = inversesqrt(_896);
                            vec3 _910 = _894 * _909;
                            float _912 = max(length(_892), capsuleFrom[_864].w);
                            float _914 = max(length(_893), capsuleFrom[_864].w);
                            float _940 = capsuleTo[_864].w - ((0.5 * _896) * _909);
                            _862 = _861 + ((clamp((((dot(_440, _892) / _912) + (dot(_440, _893) / _914)) + ((2.0 * dot(_440, _902)) / _904)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _904) * _904) / max(_940 * _940, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_864].w * capsuleFrom[_864].w) / (_904 * _904)) + (((0.6366198062896728515625 * capsuleFrom[_864].w) / max(length(_892 + (_894 * _899)), capsuleFrom[_864].w)) * abs((dot(_893, _910) / _914) - (dot(_892, _910) / _912)))));
                        }
                        else
                        {
                            _862 = _861;
                        }
                        _861 = _862;
                        _864++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _831 = _861;
                int _834 = _833 + 1;
                _830 = _831;
                _833 = _834;
                continue;
            }
            else
            {
                break;
            }
        }
        _955 = _753 * exp(-_830);
    }
    else
    {
        _955 = _753;
    }
    vec3 _956 = (_819 * (1.0 + surfaceMoreSky)) * _743;
    vec3 _958 = reflect(-_354, _440);
    float _962 = clamp((_503 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _964 = min(floor(_962), 4.0);
    vec4 _966;
    _966 = vec4(0.0);
    vec4 _967;
    int _969 = 0;
    for (;;)
    {
        bool _979;
        if (_969 < 4)
        {
            _979 = _969 < roomCount;
        }
        else
        {
            _979 = false;
        }
        if (_979)
        {
            vec3 _988 = roomHigh[_969].xyz - pass_TEXCOORD0;
            vec3 _989 = min(pass_TEXCOORD0 - roomLow[_969].xyz, _988);
            float _995 = min(_989.x, min(_989.y, _989.z)) + 0.0500000007450580596923828125;
            float _1000 = clamp(_995 * 2.857142925262451171875, 0.0, 1.0) + ((_995 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1000 <= 0.0)
            {
                _967 = _966;
                int _970 = _969 + 1;
                _966 = _967;
                _969 = _970;
                continue;
            }
            float _1004 = _958.x;
            float _1011;
            if (_1004 < 0.0)
            {
                _1011 = min(_1004, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1011 = max(_1004, 9.9999997473787516355514526367188e-06);
            }
            float _1012 = _958.y;
            float _1019;
            if (_1012 < 0.0)
            {
                _1019 = min(_1012, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1019 = max(_1012, 9.9999997473787516355514526367188e-06);
            }
            float _1020 = _958.z;
            float _1027;
            if (_1020 < 0.0)
            {
                _1027 = min(_1020, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1027 = max(_1020, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1028 = vec3(_1011, _1019, _1027);
            vec3 _1032 = max((roomLow[_969].xyz - pass_TEXCOORD0) / _1028, _988 / _1028);
            vec3 _1045 = normalize((pass_TEXCOORD0 + (_1028 * max(min(_1032.x, min(_1032.y, _1032.z)), 0.0))) - roomPlace[_969].xyz);
            float _1047 = exp2(-_964);
            vec2 _1050 = vec2(2.0, reflectionRows);
            float _1053 = reflectionSize * _1047;
            vec3 _1063 = _1045 / vec3((abs(_1045.x) + abs(_1045.y)) + abs(_1045.z));
            vec2 _1070 = vec2((_1063.x < 0.0) ? (-1.0) : 1.0, (_1063.z < 0.0) ? (-1.0) : 1.0);
            bool _1072 = _1063.y >= 0.0;
            vec2 _1081;
            if (_1072)
            {
                _1081 = _1063.xz;
            }
            else
            {
                _1081 = (vec2(1.0) - abs(_1063.zx)) * _1070;
            }
            float _1091 = float(_969);
            float _1102 = exp2((-1.0) - _964);
            float _1103 = reflectionSize * _1102;
            vec2 _1112;
            if (_1072)
            {
                _1112 = _1063.xz;
            }
            else
            {
                _1112 = (vec2(1.0) - abs(_1063.zx)) * _1070;
            }
            vec3 _1133 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1047), _1091) + ((((((_1081 * 0.5) + vec2(0.5)) * (_1053 - 2.0)) + vec2(1.0)) / vec2(_1053)) * _1047)) / _1050, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1102), _1091) + ((((((_1112 * 0.5) + vec2(0.5)) * (_1103 - 2.0)) + vec2(1.0)) / vec2(_1103)) * _1102)) / _1050, 0.0).xyz, vec3(_962 - _964));
            _967 = _966 + (vec4(_1133, 1.0) * _1000);
            int _970 = _969 + 1;
            _966 = _967;
            _969 = _970;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1154;
    if (_966.w > 0.0)
    {
        _1154 = vec4(_966.xyz / vec3(_966.w), clamp(_966.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1154 = vec4(0.0);
    }
    vec4 _1156;
    _1156 = vec4(0.0);
    vec4 _1157;
    int _1159 = 0;
    for (;;)
    {
        bool _1169;
        if (_1159 < 4)
        {
            _1169 = _1159 < roomCount;
        }
        else
        {
            _1169 = false;
        }
        if (_1169)
        {
            vec3 _1178 = roomHigh[_1159].xyz - pass_TEXCOORD0;
            vec3 _1179 = min(pass_TEXCOORD0 - roomLow[_1159].xyz, _1178);
            float _1185 = min(_1179.x, min(_1179.y, _1179.z)) + 0.0500000007450580596923828125;
            float _1190 = clamp(_1185 * 2.857142925262451171875, 0.0, 1.0) + ((_1185 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1190 <= 0.0)
            {
                _1157 = _1156;
                int _1160 = _1159 + 1;
                _1156 = _1157;
                _1159 = _1160;
                continue;
            }
            float _1199;
            if (_756)
            {
                _1199 = min(_440.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1199 = max(_440.x, 9.9999997473787516355514526367188e-06);
            }
            float _1205;
            if (_763)
            {
                _1205 = min(_440.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1205 = max(_440.y, 9.9999997473787516355514526367188e-06);
            }
            float _1211;
            if (_771)
            {
                _1211 = min(_440.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1211 = max(_440.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1212 = vec3(_1199, _1205, _1211);
            vec3 _1216 = max((roomLow[_1159].xyz - pass_TEXCOORD0) / _1212, _1178 / _1212);
            vec3 _1229 = normalize((pass_TEXCOORD0 + (_1212 * max(min(_1216.x, min(_1216.y, _1216.z)), 0.0))) - roomPlace[_1159].xyz);
            float _1235 = reflectionSize * 0.03125;
            vec3 _1245 = _1229 / vec3((abs(_1229.x) + abs(_1229.y)) + abs(_1229.z));
            vec2 _1263;
            if (_1245.y >= 0.0)
            {
                _1263 = _1245.xz;
            }
            else
            {
                _1263 = (vec2(1.0) - abs(_1245.zx)) * vec2((_1245.x < 0.0) ? (-1.0) : 1.0, (_1245.z < 0.0) ? (-1.0) : 1.0);
            }
            _1157 = _1156 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_1159)) + ((((((_1263 * 0.5) + vec2(0.5)) * (_1235 - 2.0)) + vec2(1.0)) / vec2(_1235)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _1190);
            int _1160 = _1159 + 1;
            _1156 = _1157;
            _1159 = _1160;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1300;
    if (_1156.w > 0.0)
    {
        _1300 = vec4(_1156.xyz / vec3(_1156.w), clamp(_1156.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1300 = vec4(0.0);
    }
    bool _1303 = skyRow >= 0;
    bool _1309;
    if (_1303)
    {
        _1309 = bakedRange <= 0.0;
    }
    else
    {
        _1309 = false;
    }
    vec3 _1382;
    if (_1309)
    {
        float _1339 = reflectionSize * 0.03125;
        vec3 _1346 = _440 / vec3((abs(_440.x) + abs(_440.y)) + abs(_440.z));
        vec2 _1364;
        if (_1346.y >= 0.0)
        {
            _1364 = _1346.xz;
        }
        else
        {
            _1364 = (vec2(1.0) - abs(_1346.zx)) * vec2((_1346.x < 0.0) ? (-1.0) : 1.0, (_1346.z < 0.0) ? (-1.0) : 1.0);
        }
        _1382 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_1364 * 0.5) + vec2(0.5)) * (_1339 - 2.0)) + vec2(1.0)) / vec2(_1339)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _1333;
        do
        {
            if (bakedRange > 0.0)
            {
                _1333 = _778;
                break;
            }
            _1333 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_440.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _440.y)));
            break;
        } while(false);
        _1382 = _1333;
    }
    float _1391 = clamp(dot(_956, vec3(0.333000004291534423828125)) / max(dot(mix(_1382, _1300.xyz, vec3(_1300.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _1393 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _503) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1394 = _1393.x;
    vec2 _1404 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1394 * _1394, exp2((-9.27999973297119140625) * _514)) * _1394) + _1393.y)) + _1393.zw;
    float _1410 = clamp(50.0 * _745.y, 0.0, 1.0);
    bool _1419;
    if (_1303)
    {
        _1419 = bakedRange <= 0.0;
    }
    else
    {
        _1419 = false;
    }
    vec3 _1561;
    if (_1419)
    {
        float _1474 = exp2(-_964);
        vec2 _1477 = vec2(2.0, reflectionRows);
        float _1480 = reflectionSize * _1474;
        vec3 _1490 = _958 / vec3((abs(_958.x) + abs(_958.y)) + abs(_958.z));
        vec2 _1497 = vec2((_1490.x < 0.0) ? (-1.0) : 1.0, (_1490.z < 0.0) ? (-1.0) : 1.0);
        bool _1499 = _1490.y >= 0.0;
        vec2 _1508;
        if (_1499)
        {
            _1508 = _1490.xz;
        }
        else
        {
            _1508 = (vec2(1.0) - abs(_1490.zx)) * _1497;
        }
        float _1518 = float(skyRow);
        float _1529 = exp2((-1.0) - _964);
        float _1530 = reflectionSize * _1529;
        vec2 _1539;
        if (_1499)
        {
            _1539 = _1490.xz;
        }
        else
        {
            _1539 = (vec2(1.0) - abs(_1490.zx)) * _1497;
        }
        _1561 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1474), _1518) + ((((((_1508 * 0.5) + vec2(0.5)) * (_1480 - 2.0)) + vec2(1.0)) / vec2(_1480)) * _1474)) / _1477, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1529), _1518) + ((((((_1539 * 0.5) + vec2(0.5)) * (_1530 - 2.0)) + vec2(1.0)) / vec2(_1530)) * _1529)) / _1477, 0.0).xyz, vec3(_962 - _964));
    }
    else
    {
        vec3 _1472;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1430 = _958 * _958;
                _1472 = (((ambientCube[int(_958.x < 0.0)] * _1430.x) + (ambientCube[(_958.y < 0.0) ? 3 : 2] * _1430.y)) + (ambientCube[(_958.z < 0.0) ? 5 : 4] * _1430.z)).xyz;
                break;
            }
            float _1459 = _958.y;
            float _1464 = _503 * _503;
            _1472 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1459, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1464, 0.0199999995529651641845703125 + _1464, _1459)));
            break;
        } while(false);
        _1561 = _1472;
    }
    vec3 _1583 = ((_956 * _505) * _955) + ((mix(_1561 * _1391, _1154.xyz * mix(1.0, _1391, clamp(_503 * 2.0, 0.0, 1.0)), vec3(_1154.w)) * ((_745 * _1404.x) + vec3(_1404.y * _1410))) * clamp((pow(_514 + _955, exp2(((-16.0) * _503) - 1.0)) - 1.0) + _955, 0.0, 1.0));
    vec3 _1615;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1589 = -_440;
        _1615 = _1583 + ((((((ambientCube[int(_1589.x < 0.0)] * _760) + (ambientCube[(_1589.y < 0.0) ? 3 : 2] * _767)) + (ambientCube[(_1589.z < 0.0) ? 5 : 4] * _775)).xyz * surfaceGlow.w) * _505) * _955);
    }
    else
    {
        _1615 = _1583;
    }
    vec3 _2588;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1630;
        int _1634;
        float _2281;
        do
        {
            _1630 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1631 = dFdx(_1630);
            vec3 _1632 = dFdy(_1630);
            _1634 = shadowsEnabled;
            if (_1634 == 0)
            {
                _2281 = 0.0;
                break;
            }
            float _1638 = dot(_350, _579);
            if (_1638 <= 0.0)
            {
                _2281 = 1.0;
                break;
            }
            if (_1630.z > 1.0)
            {
                _2281 = 0.0;
                break;
            }
            float _1649 = 1.0 - (32.0 * shadowTexel);
            vec2 _1653 = _1630.xy - vec2(0.5);
            vec2 _1658 = abs((_1653 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1662 = max(_1658.x, _1658.y) * 2.0;
            bool _1669;
            if (_1662 >= _1649)
            {
                _1669 = shadowCount > 1;
            }
            else
            {
                _1669 = false;
            }
            float _1683;
            if (_1669)
            {
                vec2 _1678 = abs((_1653 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1683 = max(_1678.x, _1678.y) * 2.0;
            }
            else
            {
                _1683 = _1662;
            }
            bool _1691;
            if (_1683 >= _1649)
            {
                _1691 = shadowCount > 2;
            }
            else
            {
                _1691 = false;
            }
            float _1705;
            if (_1691)
            {
                vec2 _1700 = abs((_1653 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1705 = max(_1700.x, _1700.y) * 2.0;
            }
            else
            {
                _1705 = _1683;
            }
            bool _1713;
            if (_1705 >= _1649)
            {
                _1713 = shadowCount > 3;
            }
            else
            {
                _1713 = false;
            }
            float _1727;
            if (_1713)
            {
                vec2 _1722 = abs((_1653 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1727 = max(_1722.x, _1722.y) * 2.0;
            }
            else
            {
                _1727 = _1705;
            }
            int _1728 = _1713 ? 3 : (_1691 ? 2 : int(_1669));
            if (_1727 >= _1649)
            {
                _2281 = 0.0;
                break;
            }
            float _1737 = _1631.x;
            float _1738 = _1632.y;
            float _1740 = _1631.y;
            float _1741 = _1632.x;
            float _1744 = _1631.z;
            float _1746 = _1632.z;
            float _1762 = min(max(sqrt(1.0 - min(_1638 * _1638, 1.0)) / _1638, ((length(vec2((_1744 * _1738) - (_1740 * _1746), (_1737 * _1746) - (_1744 * _1741))) / max(abs((_1737 * _1738) - (_1740 * _1741)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1766 = bvec3(abs(_579.y) > 0.9900000095367431640625);
            vec3 _1769 = normalize(cross(vec3(_1766.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1766.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1766.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _579));
            vec2 _1777 = (vec2(dot(_350, _1769), dot(_350, cross(_579, _1769))) * 1.5) * clamp(_1762 * 0.25, 0.0, 1.0);
            float _2134;
            if (softShadows != 0)
            {
                float _2133;
                do
                {
                    vec2 _1928 = vec2(float(_1728 - 2 * (_1728 / 2)), float(_1728 / 2));
                    vec2 _1935 = vec3(((_1653 * shadowAreas[_1728].x) + vec2(0.5)) + shadowAreas[_1728].yz, _1630.z).xy + (_1777 * shadowTexel);
                    float _1936 = _1630.z - ((shadowTexelDepth / shadowAreas[_1728].x) * (1.0 + (2.5 * _1762)));
                    vec3 _1939 = vec3(_1935, _1936);
                    float _1942 = tan(sunSize);
                    float _1949 = max(min(9.5 / max(_1942 * shadowAreas[_1728].x, 9.9999999747524270787835121154785e-07), _1936 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _1952 = ((_1949 * _1942) * shadowAreas[_1728].x) * shadowTexel;
                    float _1956 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _1960 = (((_1762 * _1952) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1728].x;
                    vec2 _1964 = _1928 + _1939.xy;
                    float _1972;
                    _1972 = 1.0 - textureLod(shadowMap, vec3(_1964 * shadowSpace, _1936), 0.0);
                    for (int _1975 = 0; _1975 < 8; )
                    {
                        float _1979 = float(_1975);
                        float _1982 = (_1979 * 2.3999631404876708984375) + (_1956 * 6.283185482025146484375);
                        vec2 _1989 = vec2(cos(_1982), sin(_1982)) * sqrt((_1979 + 0.5) * 0.125);
                        float _1993 = (-_1960) * length(_1989);
                        _1972 += (1.0 - textureLod(shadowMap, vec3((_1964 + vec3(_1989 * _1952, _1993).xy) * shadowSpace, _1936 + min(_1993, 0.0)), 0.0));
                        _1975++;
                        continue;
                    }
                    bool _2011;
                    if (_1972 >= 0.00999999977648258209228515625)
                    {
                        _2011 = _1972 > 8.9899997711181640625;
                    }
                    else
                    {
                        _2011 = true;
                    }
                    if (_2011)
                    {
                        _2133 = float(_1972 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _2016 = _1631.xy;
                    vec2 _2019 = _1632.xy;
                    vec2 _2022 = abs(_2016 * shadowAreas[_1728].x) + abs(_2019 * shadowAreas[_1728].x);
                    float _2029 = min(1.0, (10.0 * shadowTexel) / max(max(_2022.x, _2022.y), 1.0000000116860974230803549289703e-07));
                    float _2031;
                    _2031 = 0.0;
                    float _2032;
                    for (int _2034 = 0; _2034 < 8; _2031 = _2032, _2034++)
                    {
                        float _2040 = float(_2034);
                        float _2041 = _2040 * 2.3999631404876708984375;
                        float _2043 = _2041 + ((1.0 - _1956) * 6.283185482025146484375);
                        float _2049 = sqrt((_2040 + 0.5) * 0.125);
                        vec2 _2052 = ((vec2(cos(_2043), sin(_2043)) * _2049) * 0.5) * _2029;
                        float _2053 = _2052.x;
                        float _2056 = _2052.y;
                        vec3 _2067 = _1939 + vec3(((_2016 * _2053) * shadowAreas[_1728].x) + ((_2019 * _2056) * shadowAreas[_1728].x), min((_2053 * _1744) + (_2056 * _1746), 0.0));
                        float _2069 = _2041 + (_1956 * 6.283185482025146484375);
                        vec2 _2076 = (((vec2(cos(_2069), sin(_2069)) * _2049) * _1942) * shadowAreas[_1728].x) * shadowTexel;
                        float _2081;
                        float _2083;
                        _2081 = 1.0;
                        _2083 = 1.0;
                        float _2078 = 0.0;
                        int _2085 = 0;
                        for (; _2085 < (4 + min(softShadows, 0)); )
                        {
                            float _2095 = ((float(_2085) + 0.5) + (0.5 * _1956)) * 0.25;
                            float _2098 = ((_1949 - 1.0) * _2095) * _2095;
                            float _2079 = 1.0 + _2098;
                            vec2 _2099 = _2076 * _2079;
                            float _2101 = ((-1.0) - _2098) * shadowTexelDepth;
                            float _2102 = _2099.x;
                            vec2 _2108 = _1928 + _2067.xy;
                            float _2082 = textureLod(shadowMap, vec3((_2108 + vec3(_2102, _2099.y, _2101).xy) * shadowSpace, _2067.z + min(_2101, 0.0)), 0.0);
                            float _2117 = (-_2078) * shadowTexelDepth;
                            _2078 = _2079;
                            _2081 = _2082;
                            _2083 *= (1.0 - clamp(_2082 - textureLod(shadowMap, vec3((_2108 + vec3(_2102, _2099.y, _2117).xy) * shadowSpace, _2067.z + min(_2117, 0.0)), 0.0), 0.0, 1.0));
                            _2085++;
                            continue;
                        }
                        _2032 = _2031 + (_2083 * _2081);
                    }
                    _2133 = _2031 * 0.125;
                    break;
                } while(false);
                _2134 = _2133;
            }
            else
            {
                vec3 _1798 = vec3(_1631.xy * shadowAreas[_1728].x, _1744);
                vec3 _1803 = vec3(_1632.xy * shadowAreas[_1728].x, _1746);
                float _1813 = shadowTexel * 0.75;
                vec2 _1816 = vec3(((_1653 * shadowAreas[_1728].x) + vec2(0.5)) + shadowAreas[_1728].yz, _1630.z).xy + (_1777 * shadowTexel);
                float _1817 = _1630.z - ((shadowTexelDepth / shadowAreas[_1728].x) * (1.0 + (2.5 * _1762)));
                vec2 _1825 = abs(_1798.xy) + abs(_1803.xy);
                float _1829 = max(max(_1825.x, _1825.y), 1.0000000116860974230803549289703e-07);
                float _1832 = min(1.0, (10.0 * shadowTexel) / _1829);
                float _1833 = 0.560000002384185791015625 * _1832;
                vec3 _1834 = _1798 * _1833;
                float _1835 = 0.189999997615814208984375 * _1832;
                vec3 _1836 = _1798 * _1835;
                vec3 _1837 = _1803 * _1833;
                vec3 _1838 = _1803 * _1835;
                float _1840 = shadowTexel * (-0.75);
                vec3 _1842 = (_1836 + _1837) + vec3(_1840, _1840, 0.0);
                vec2 _1846 = vec2(float(_1728 - 2 * (_1728 / 2)), float(_1728 / 2)) + vec3(_1816, _1817).xy;
                vec3 _1859 = (_1834 - _1838) + vec3(_1813, _1840, 0.0);
                vec3 _1873 = (_1838 - _1834) + vec3(_1840, _1813, 0.0);
                vec3 _1887 = (vec3(_1813, _1813, 0.0) - _1836) - _1837;
                float _1900 = 2.5 * shadowTexel;
                _2134 = clamp(((((((textureLod(shadowMap, vec3((_1846 + _1842.xy) * shadowSpace, _1817 + min(_1842.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1846 + _1859.xy) * shadowSpace, _1817 + min(_1859.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1846 + _1873.xy) * shadowSpace, _1817 + min(_1873.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1846 + _1887.xy) * shadowSpace, _1817 + min(_1887.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1900 / clamp(1.5 * _1829, shadowTexel * 0.3125, _1900), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _2138 = clamp(((_1727 - _1649) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _2279;
            if (_2138 > 0.0)
            {
                int _2142 = _1728 + 1;
                float _2277;
                if (_2142 < shadowCount)
                {
                    vec3 _2163 = vec3(_1631.xy * shadowAreas[_2142].x, _1744);
                    vec3 _2168 = vec3(_1632.xy * shadowAreas[_2142].x, _1746);
                    float _2178 = shadowTexel * 0.75;
                    vec2 _2181 = vec3(((_1653 * shadowAreas[_2142].x) + vec2(0.5)) + shadowAreas[_2142].yz, _1630.z).xy + (_1777 * shadowTexel);
                    float _2182 = _1630.z - ((shadowTexelDepth / shadowAreas[_2142].x) * (1.0 + (2.5 * _1762)));
                    vec2 _2190 = abs(_2163.xy) + abs(_2168.xy);
                    float _2194 = max(max(_2190.x, _2190.y), 1.0000000116860974230803549289703e-07);
                    float _2197 = min(1.0, (10.0 * shadowTexel) / _2194);
                    float _2198 = 0.560000002384185791015625 * _2197;
                    vec3 _2199 = _2163 * _2198;
                    float _2200 = 0.189999997615814208984375 * _2197;
                    vec3 _2201 = _2163 * _2200;
                    vec3 _2202 = _2168 * _2198;
                    vec3 _2203 = _2168 * _2200;
                    float _2205 = shadowTexel * (-0.75);
                    vec3 _2207 = (_2201 + _2202) + vec3(_2205, _2205, 0.0);
                    vec2 _2211 = vec2(float(_2142 - 2 * (_2142 / 2)), float(_2142 / 2)) + vec3(_2181, _2182).xy;
                    vec3 _2224 = (_2199 - _2203) + vec3(_2178, _2205, 0.0);
                    vec3 _2238 = (_2203 - _2199) + vec3(_2205, _2178, 0.0);
                    vec3 _2252 = (vec3(_2178, _2178, 0.0) - _2201) - _2202;
                    float _2265 = 2.5 * shadowTexel;
                    _2277 = clamp(((((((textureLod(shadowMap, vec3((_2211 + _2207.xy) * shadowSpace, _2182 + min(_2207.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2211 + _2224.xy) * shadowSpace, _2182 + min(_2224.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2211 + _2238.xy) * shadowSpace, _2182 + min(_2238.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2211 + _2252.xy) * shadowSpace, _2182 + min(_2252.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2265 / clamp(1.5 * _2194, shadowTexel * 0.3125, _2265), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _2277 = 1.0;
                }
                _2279 = mix(_2134, _2277, _2138);
            }
            else
            {
                _2279 = _2134;
            }
            _2281 = 1.0 - _2279;
            break;
        } while(false);
        float _2282 = 1.0 - _2281;
        float _2323;
        if (softShadows != 0)
        {
            float _2299 = (0.02999999932944774627685546875 * _518) + 0.0199999995529651641845703125;
            bool _2302 = abs(dFdx(_518)) < _2299;
            float _2307 = float(abs(dFdy(_518)) < _2299);
            float _2318 = 2.0;
            float _2319 = 1.0;
            _2323 = ((_2282 + (float(_2302) * (_2282 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_2282))))) + (_2307 * (_2282 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_2282))))) / ((_2302 ? 2.0 : 1.0) + _2307);
        }
        else
        {
            _2323 = _2282;
        }
        bool _2364;
        if (_826)
        {
            bool _2332;
            if (_1634 != 0)
            {
                _2332 = shadowCount == 0;
            }
            else
            {
                _2332 = true;
            }
            bool _2338;
            if (!_2332)
            {
                _2338 = _1630.z > 1.0;
            }
            else
            {
                _2338 = true;
            }
            bool _2363;
            if (!_2338)
            {
                int _2344 = shadowCount - 1;
                vec2 _2353 = abs(((_1630.xy - vec2(0.5)) * shadowAreas[_2344].x) + shadowAreas[_2344].yz);
                _2363 = (max(_2353.x, _2353.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
            }
            else
            {
                _2363 = true;
            }
            _2364 = _2363;
        }
        else
        {
            _2364 = false;
        }
        float _2486;
        if (_2364)
        {
            float _2370 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2372;
            _2372 = 1.0;
            float _2373;
            int _2375 = 0;
            for (;;)
            {
                bool _2383;
                if (_2375 < 16)
                {
                    _2383 = _2375 < capsuleCount;
                }
                else
                {
                    _2383 = false;
                }
                if (_2383)
                {
                    vec3 _2388 = capsuleBodies[_2375].xyz - pass_TEXCOORD0;
                    vec3 _2392 = _2388 - (_579 * clamp(dot(_2388, _579), 0.0, 10000.0));
                    if (dot(_2392, _2392) > (capsuleParts[_2375].z * capsuleParts[_2375].z))
                    {
                        _2373 = _2372;
                        int _2376 = _2375 + 1;
                        _2372 = _2373;
                        _2375 = _2376;
                        continue;
                    }
                    int _2402 = int(capsuleParts[_2375].x);
                    int _2405 = int(capsuleParts[_2375].y);
                    float _2407;
                    _2407 = _2372;
                    float _2408;
                    int _2410 = _2402;
                    for (;;)
                    {
                        bool _2419;
                        if (_2410 < (_2402 + _2405))
                        {
                            _2419 = _2410 < 96;
                        }
                        else
                        {
                            _2419 = false;
                        }
                        if (_2419)
                        {
                            float _2484;
                            do
                            {
                                vec3 _2427 = capsuleFrom[_2410].xyz - pass_TEXCOORD0;
                                vec3 _2431 = capsuleTo[_2410].xyz - capsuleFrom[_2410].xyz;
                                float _2433 = max(dot(_2431, _2431), 9.9999999392252902907785028219223e-09);
                                float _2434 = dot(_579, _2431);
                                float _2436 = dot(_2431, _2427);
                                float _2438 = _2433 - (_2434 * _2434);
                                vec3 _2443 = _2427 + (_2431 * clamp((-_2436) / _2433, 0.0, 1.0));
                                if (dot(_2443, _2443) < ((2.25 * capsuleFrom[_2410].w) * capsuleFrom[_2410].w))
                                {
                                    _2484 = 1.0;
                                    break;
                                }
                                float _2459;
                                if (_2438 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2459 = clamp(((dot(_579, _2427) * _2433) - (_2434 * _2436)) / _2438, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2459 = 0.0;
                                }
                                vec3 _2465 = _2427 + (_2431 * clamp(((_2434 * _2459) - _2436) / _2433, 0.0, 1.0));
                                float _2467 = clamp(dot(_579, _2465), 0.0, 10000.0);
                                float _2468 = max(_2467, capsuleFrom[_2410].w);
                                float _2472 = length(_2465 - (_579 * _2467)) / _2468;
                                float _2473 = capsuleFrom[_2410].w / _2468;
                                _2484 = 1.0 - clamp((min(_2472 + _2473, _2370) - max(_2472 - _2473, -_2370)) / (2.0 * _2370), 0.0, 1.0);
                                break;
                            } while(false);
                            _2408 = _2407 * _2484;
                            _2407 = _2408;
                            _2410++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2373 = _2407;
                    int _2376 = _2375 + 1;
                    _2372 = _2373;
                    _2375 = _2376;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2486 = _2323 * _2372;
        }
        else
        {
            _2486 = _2323;
        }
        float _2531;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2531 = 1.0;
                break;
            }
            vec2 _2508 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2510 = abs(_2508 - vec2(0.5));
            _2531 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2508, 0.0).x, clamp((0.5 - max(_2510.x, _2510.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _2534 = dot(_440, _579);
        float _2535 = clamp(_2534, 0.0, 1.0);
        vec3 _2537 = normalize(_579 + _354);
        float _2539 = clamp(dot(_440, _2537), 0.0, 1.0);
        float _2542 = _503 * _503;
        float _2543 = _2542 * _2542;
        float _2547 = (((_2539 * _2543) - _2539) * _2539) + 1.0;
        float _2549 = _2542 / clamp(_2542, 0.0, 1.0);
        float _2555 = 1.0 - _2543;
        _2588 = _1615 + ((_742 * (_2486 * _2531)) * (((sunColor * _2535) * (_505 + ((_745 + ((vec3(_1410) - _745) * pow(1.0 - clamp(dot(_354, _2537), 0.0, 1.0), 5.0))) * min((((_2543 / (_2547 * _2547)) * _2549) * _2549) * (0.5 / max((_2535 * sqrt(((_514 * _514) * _2555) + _2543)) + (_514 * sqrt(((_2535 * _2535) * _2555) + _2543)), 9.9999997473787516355514526367188e-05)), 64.0)))) + ((sunColor * _505) * (surfaceGlow.w * clamp(-_2534, 0.0, 1.0)))));
    }
    else
    {
        _2588 = _1615;
    }
    vec3 _2590;
    _2590 = _2588;
    vec3 _2591;
    int _2593 = 0;
    for (;;)
    {
        bool _2603;
        if (_2593 < 32)
        {
            _2603 = _2593 < lightCount;
        }
        else
        {
            _2603 = false;
        }
        if (_2603)
        {
            int _2615 = int(lightColor[_2593].w);
            int _2616 = _2615 & 3;
            int _2619 = ((_2615 >> 2) & 15) - 1;
            bvec3 _2630 = bvec3((_2615 & 64) != 0);
            vec3 _2631 = vec3(_2630.x ? vec3(0.0).x : _505.x, _2630.y ? vec3(0.0).y : _505.y, _2630.z ? vec3(0.0).z : _505.z);
            vec3 _3102;
            do
            {
                if (_2616 == 2)
                {
                    vec3 _2885;
                    do
                    {
                        vec3 _2639 = lightPlace[_2593].xyz - pass_TEXCOORD0;
                        float _2640 = dot(_2639, lightAim[_2593].xyz);
                        float _2642 = dot(_2639, _2639);
                        bool _2648;
                        if ((-_2640) > 0.0)
                        {
                            _2648 = _2642 > (lightPlace[_2593].w * lightPlace[_2593].w);
                        }
                        else
                        {
                            _2648 = true;
                        }
                        if (_2648)
                        {
                            _2885 = vec3(0.0);
                            break;
                        }
                        vec3 _2655 = normalize(cross(lightAim[_2593].xyz, lightSide[_2593].xyz)) * lightSide[_2593].w;
                        vec3 _2656 = lightPlace[_2593].xyz - lightSide[_2593].xyz;
                        vec3 _2659 = normalize((_2656 - _2655) - pass_TEXCOORD0);
                        vec3 _2660 = lightPlace[_2593].xyz + lightSide[_2593].xyz;
                        vec3 _2663 = normalize((_2660 - _2655) - pass_TEXCOORD0);
                        vec3 _2666 = normalize((_2660 + _2655) - pass_TEXCOORD0);
                        vec3 _2669 = normalize((_2656 + _2655) - pass_TEXCOORD0);
                        float _2671 = dot(_2659, _2663);
                        float _2672 = abs(_2671);
                        float _2680 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2672)) * _2672)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2672) * _2672));
                        float _2691;
                        if (_2671 > 0.0)
                        {
                            _2691 = _2680;
                        }
                        else
                        {
                            _2691 = (0.5 * inversesqrt(max(1.0 - (_2671 * _2671), 1.0000000116860974230803549289703e-07))) - _2680;
                        }
                        float _2694 = dot(_2663, _2666);
                        float _2695 = abs(_2694);
                        float _2703 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2695)) * _2695)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2695) * _2695));
                        float _2714;
                        if (_2694 > 0.0)
                        {
                            _2714 = _2703;
                        }
                        else
                        {
                            _2714 = (0.5 * inversesqrt(max(1.0 - (_2694 * _2694), 1.0000000116860974230803549289703e-07))) - _2703;
                        }
                        float _2718 = dot(_2666, _2669);
                        float _2719 = abs(_2718);
                        float _2727 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2719)) * _2719)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2719) * _2719));
                        float _2738;
                        if (_2718 > 0.0)
                        {
                            _2738 = _2727;
                        }
                        else
                        {
                            _2738 = (0.5 * inversesqrt(max(1.0 - (_2718 * _2718), 1.0000000116860974230803549289703e-07))) - _2727;
                        }
                        float _2742 = dot(_2669, _2659);
                        float _2743 = abs(_2742);
                        float _2751 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2743)) * _2743)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2743) * _2743));
                        float _2762;
                        if (_2742 > 0.0)
                        {
                            _2762 = _2751;
                        }
                        else
                        {
                            _2762 = (0.5 * inversesqrt(max(1.0 - (_2742 * _2742), 1.0000000116860974230803549289703e-07))) - _2751;
                        }
                        vec3 _2764 = (((cross(_2659, _2663) * _2691) + (cross(_2663, _2666) * _2714)) + (cross(_2666, _2669) * _2738)) + (cross(_2669, _2659) * _2762);
                        vec3 _2771;
                        if (dot(_2764, _2639) < 0.0)
                        {
                            _2771 = -_2764;
                        }
                        else
                        {
                            _2771 = _2764;
                        }
                        float _2772 = length(_2771);
                        float _2780 = _2642 / (lightPlace[_2593].w * lightPlace[_2593].w);
                        float _2783 = clamp(1.0 - (_2780 * _2780), 0.0, 1.0);
                        float _2786 = (4.0 * length(lightSide[_2593].xyz)) * lightSide[_2593].w;
                        float _2793 = dot(_958, lightAim[_2593].xyz);
                        float _2800;
                        if (_2793 < (-0.001000000047497451305389404296875))
                        {
                            _2800 = _2640 / _2793;
                        }
                        else
                        {
                            _2800 = sqrt(_2642);
                        }
                        vec3 _2803 = (pass_TEXCOORD0 + (_958 * _2800)) - lightPlace[_2593].xyz;
                        vec3 _2818 = ((lightPlace[_2593].xyz + (lightSide[_2593].xyz * clamp(dot(_2803, lightSide[_2593].xyz) / max(dot(lightSide[_2593].xyz, lightSide[_2593].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_2655 * clamp(dot(_2803, _2655) / max(dot(_2655, _2655), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _2820 = max(length(_2818), 0.001000000047497451305389404296875);
                        vec3 _2822 = vec3(_2820);
                        vec3 _2830 = _2818 / _2822;
                        float _2837 = clamp(dot(_440, _2830), 0.0, 1.0);
                        vec3 _2839 = normalize(_2830 + _354);
                        float _2841 = clamp(dot(_440, _2839), 0.0, 1.0);
                        float _2844 = _503 * _503;
                        float _2845 = _2844 * _2844;
                        float _2849 = (((_2841 * _2845) - _2841) * _2841) + 1.0;
                        float _2852 = _2844 / clamp(_2844 + clamp((sqrt(_2786) * 0.25) / _2820, 0.0, 1.0), 0.0, 1.0);
                        float _2858 = 1.0 - _2845;
                        vec3 _2883 = (((((_2631 * lightColor[_2593].xyz) * max(((_2772 * _2772) + dot(_440, _2771)) / (_2772 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_2786, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_2593].xyz * clamp(dot((-_2818) / _2822, lightAim[_2593].xyz), 0.0, 1.0)) / vec3(max(_2820 * _2820, 0.00999999977648258209228515625))) * _2837) * ((_745 + ((vec3(_1410) - _745) * pow(1.0 - clamp(dot(_354, _2839), 0.0, 1.0), 5.0))) * min((((_2845 / (_2849 * _2849)) * _2852) * _2852) * (0.5 / max((_2837 * sqrt(((_514 * _514) * _2858) + _2845)) + (_514 * sqrt(((_2837 * _2837) * _2858) + _2845)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _2783;
                        _2885 = _2883 * _2783;
                        break;
                    } while(false);
                    _3102 = _2885;
                    break;
                }
                vec3 _2886 = lightPlace[_2593].xyz - pass_TEXCOORD0;
                float _2887 = dot(_2886, _2886);
                bool _2888 = _2616 == 3;
                float _2895;
                if (_2888)
                {
                    _2895 = max(length(lightSide[_2593].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _2895 = 0.0;
                }
                float _2896 = lightPlace[_2593].w + _2895;
                if (_2887 > (_2896 * _2896))
                {
                    _3102 = vec3(0.0);
                    break;
                }
                vec3 _2947;
                float _2948;
                vec3 _2949;
                if (_2888)
                {
                    vec3 _2905 = lightSide[_2593].xyz / vec3(_2895);
                    float _2906 = dot(_2886, _2905);
                    float _2913 = max(sqrt(max(_2887 - (_2906 * _2906), 0.0)), max(lightAim[_2593].w, 0.0500000007450580596923828125));
                    vec3 _2917 = lightPlace[_2593].xyz + (_2905 * clamp(-_2906, -_2895, _2895));
                    vec3 _2918 = _2917 - pass_TEXCOORD0;
                    float _2934 = dot(lightSide[_2593].xyz, _958);
                    _2947 = lightPlace[_2593].xyz + (lightSide[_2593].xyz * clamp(((dot(_958, _2886) * _2934) - dot(_2886, lightSide[_2593].xyz)) / max(dot(lightSide[_2593].xyz, lightSide[_2593].xyz) - (_2934 * _2934), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _2948 = ((atan((_2895 + _2906) / _2913) + atan((_2895 - _2906) / _2913)) / ((2.0 * _2895) * _2913)) * max(dot(_2918, _2918), max(lightAim[_2593].w * lightAim[_2593].w, 0.00999999977648258209228515625));
                    _2949 = _2917;
                }
                else
                {
                    _2947 = lightPlace[_2593].xyz;
                    _2948 = 1.0;
                    _2949 = lightPlace[_2593].xyz;
                }
                vec3 _2950 = _2949 - pass_TEXCOORD0;
                float _2951 = dot(_2950, _2950);
                float _2953 = _2951 / (lightPlace[_2593].w * lightPlace[_2593].w);
                float _2956 = clamp(1.0 - (_2953 * _2953), 0.0, 1.0);
                vec3 _2963 = (lightColor[_2593].xyz * ((_2956 * _2956) / max(_2951, max(lightAim[_2593].w * lightAim[_2593].w, 0.00999999977648258209228515625)))) * _2948;
                vec3 _2966 = _2950 * inversesqrt(max(_2951, 9.9999999747524270787835121154785e-07));
                vec3 _2979;
                if (_2616 == 1)
                {
                    float _2976 = clamp((dot(-_2966, lightAim[_2593].xyz) - lightSide[_2593].x) * lightSide[_2593].y, 0.0, 1.0);
                    _2979 = _2963 * (_2976 * _2976);
                }
                else
                {
                    _2979 = _2963;
                }
                bool _2984;
                if (lightAim[_2593].w <= 0.0)
                {
                    _2984 = _2616 != 3;
                }
                else
                {
                    _2984 = false;
                }
                if (_2984)
                {
                    float _2988 = clamp(dot(_440, _2966), 0.0, 1.0);
                    vec3 _2990 = normalize(_2966 + _354);
                    float _2992 = clamp(dot(_440, _2990), 0.0, 1.0);
                    float _2995 = _503 * _503;
                    float _2996 = _2995 * _2995;
                    float _3000 = (((_2992 * _2996) - _2992) * _2992) + 1.0;
                    float _3002 = _2995 / clamp(_2995, 0.0, 1.0);
                    float _3008 = 1.0 - _2996;
                    _3102 = (_2979 * _2988) * (_2631 + ((_745 + ((vec3(_1410) - _745) * pow(1.0 - clamp(dot(_354, _2990), 0.0, 1.0), 5.0))) * min((((_2996 / (_3000 * _3000)) * _3002) * _3002) * (0.5 / max((_2988 * sqrt(((_514 * _514) * _3008) + _2996)) + (_514 * sqrt(((_2988 * _2988) * _3008) + _2996)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _3033 = _2947 - pass_TEXCOORD0;
                vec3 _3036 = (_958 * dot(_3033, _958)) - _3033;
                vec3 _3043 = _3033 + (_3036 * clamp(lightAim[_2593].w * inversesqrt(max(dot(_3036, _3036), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _3045 = max(length(_3043), 0.001000000047497451305389404296875);
                vec3 _3051 = _3043 / vec3(_3045);
                float _3056 = clamp(dot(_440, _3051), 0.0, 1.0);
                vec3 _3058 = normalize(_3051 + _354);
                float _3060 = clamp(dot(_440, _3058), 0.0, 1.0);
                float _3063 = _503 * _503;
                float _3064 = _3063 * _3063;
                float _3068 = (((_3060 * _3064) - _3060) * _3060) + 1.0;
                float _3071 = _3063 / clamp(_3063 + clamp((lightAim[_2593].w * 0.5) / _3045, 0.0, 1.0), 0.0, 1.0);
                float _3077 = 1.0 - _3064;
                _3102 = ((_2979 * clamp(dot(_440, _2966), 0.0, 1.0)) * _2631) + ((_2979 * _3056) * ((_745 + ((vec3(_1410) - _745) * pow(1.0 - clamp(dot(_354, _3058), 0.0, 1.0), 5.0))) * min((((_3064 / (_3068 * _3068)) * _3071) * _3071) * (0.5 / max((_3056 * sqrt(((_514 * _514) * _3077) + _3064)) + (_514 * sqrt(((_3056 * _3056) * _3077) + _3064)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _3109;
            if (_2619 >= 0)
            {
                _3109 = any(greaterThan(_3102, _2590 * 0.00999999977648258209228515625));
            }
            else
            {
                _3109 = false;
            }
            vec3 _3424;
            if (_3109)
            {
                float _3422;
                do
                {
                    vec3 _3249 = pass_TEXCOORD0 - lightPlace[_2593].xyz;
                    float _3258 = ((2.0 * lightShadowPlace[_2619].w) * length(_3249)) / (lightShadowPlace[_2619].z / lightShadowTexel);
                    vec3 _3268 = _3249 + ((_440 * _3258) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_440, -normalize(_3249)), 0.0, 1.0)))));
                    bool _3274;
                    if (_2616 != 0)
                    {
                        _3274 = _2616 == 3;
                    }
                    else
                    {
                        _3274 = true;
                    }
                    vec3 _3352;
                    vec2 _3353;
                    if (_3274)
                    {
                        int _3343;
                        vec3 _3344;
                        do
                        {
                            vec3 _3292 = abs(_3268);
                            float _3293 = _3292.x;
                            float _3294 = _3292.y;
                            bool _3300;
                            if (_3293 >= _3294)
                            {
                                _3300 = _3293 >= _3292.z;
                            }
                            else
                            {
                                _3300 = false;
                            }
                            if (_3300)
                            {
                                bool _3304 = _3268.x > 0.0;
                                float _3312;
                                if (_3304)
                                {
                                    _3312 = _3268.z;
                                }
                                else
                                {
                                    _3312 = -_3268.z;
                                }
                                _3343 = _3304 ? 0 : 1;
                                _3344 = vec3(_3312, _3268.y, _3293);
                                break;
                            }
                            float _3315 = _3292.z;
                            if (_3294 >= _3315)
                            {
                                bool _3320 = _3268.y > 0.0;
                                float _3328;
                                if (_3320)
                                {
                                    _3328 = _3268.x;
                                }
                                else
                                {
                                    _3328 = -_3268.x;
                                }
                                _3343 = _3320 ? 2 : 3;
                                _3344 = vec3(_3328, _3268.z, _3294);
                                break;
                            }
                            bool _3332 = _3268.z > 0.0;
                            float _3340;
                            if (_3332)
                            {
                                _3340 = -_3268.x;
                            }
                            else
                            {
                                _3340 = _3268.x;
                            }
                            _3343 = _3332 ? 4 : 5;
                            _3344 = vec3(_3340, _3268.y, _3315);
                            break;
                        } while(false);
                        _3352 = _3344;
                        _3353 = lightShadowPlace[_2619].xy + (vec2(float(_3343 - 3 * (_3343 / 3)), float(_3343 / 3)) * lightShadowPlace[_2619].z);
                    }
                    else
                    {
                        bvec3 _3281 = bvec3(abs(lightAim[_2593].y) > 0.9900000095367431640625);
                        vec3 _3284 = normalize(cross(lightAim[_2593].xyz, vec3(_3281.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3281.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3281.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3352 = vec3(dot(_3268, _3284), dot(_3268, cross(_3284, lightAim[_2593].xyz)), dot(_3268, lightAim[_2593].xyz));
                        _3353 = lightShadowPlace[_2619].xy;
                    }
                    if (_3352.z <= 0.0500000007450580596923828125)
                    {
                        _3422 = 1.0;
                        break;
                    }
                    vec2 _3363 = ((_3352.xy / vec2(_3352.z * lightShadowPlace[_2619].w)) * 0.5) + vec2(0.5);
                    bool _3371;
                    if (!any(lessThan(_3363, vec2(0.0))))
                    {
                        _3371 = any(greaterThan(_3363, vec2(1.0)));
                    }
                    else
                    {
                        _3371 = true;
                    }
                    if (_3371)
                    {
                        _3422 = 1.0;
                        break;
                    }
                    float _3381 = (lightPlace[_2593].w / (lightPlace[_2593].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3352.z - (_3258 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3382 = vec2(lightShadowTexel);
                    vec2 _3383 = _3353 + _3382;
                    vec2 _3386 = (_3353 + vec2(lightShadowPlace[_2619].z)) - _3382;
                    vec2 _3388 = _3353 + (_3363 * lightShadowPlace[_2619].z);
                    float _3389 = lightShadowTexel * 1.7000000476837158203125;
                    float _3397;
                    _3397 = textureLod(lightShadowMap, vec3(clamp(_3388, _3383, _3386), _3381), 0.0) * 1.5;
                    for (int _3400 = 0; _3400 < 8; )
                    {
                        float _3406 = (float(_3400) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3397 += textureLod(lightShadowMap, vec3(clamp(_3388 + ((vec2(cos(_3406), sin(_3406)) * (((_3400 - 2 * (_3400 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3389), _3383, _3386), _3381), 0.0);
                        _3400++;
                        continue;
                    }
                    _3422 = _3397 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _3424 = _3102 * _3422;
            }
            else
            {
                bool _3118;
                if ((_2615 >= 128) ? _826 : false)
                {
                    _3118 = any(greaterThan(_3102, vec3(0.0)));
                }
                else
                {
                    _3118 = false;
                }
                vec3 _3244;
                if (_3118)
                {
                    vec3 _3121 = lightPlace[_2593].xyz - pass_TEXCOORD0;
                    float _3123 = max(length(_3121), 0.001000000047497451305389404296875);
                    vec3 _3125 = _3121 / vec3(_3123);
                    float _3128 = max(max(lightAim[_2593].w, 0.0199999995529651641845703125) / _3123, 0.00200000009499490261077880859375);
                    float _3130;
                    _3130 = 1.0;
                    float _3131;
                    int _3133 = 0;
                    for (;;)
                    {
                        bool _3141;
                        if (_3133 < 16)
                        {
                            _3141 = _3133 < capsuleCount;
                        }
                        else
                        {
                            _3141 = false;
                        }
                        if (_3141)
                        {
                            vec3 _3146 = capsuleBodies[_3133].xyz - pass_TEXCOORD0;
                            vec3 _3150 = _3146 - (_3125 * clamp(dot(_3146, _3125), 0.0, _3123));
                            if (dot(_3150, _3150) > (capsuleParts[_3133].z * capsuleParts[_3133].z))
                            {
                                _3131 = _3130;
                                int _3134 = _3133 + 1;
                                _3130 = _3131;
                                _3133 = _3134;
                                continue;
                            }
                            int _3160 = int(capsuleParts[_3133].x);
                            int _3163 = int(capsuleParts[_3133].y);
                            float _3165;
                            _3165 = _3130;
                            float _3166;
                            int _3168 = _3160;
                            for (;;)
                            {
                                bool _3177;
                                if (_3168 < (_3160 + _3163))
                                {
                                    _3177 = _3168 < 96;
                                }
                                else
                                {
                                    _3177 = false;
                                }
                                if (_3177)
                                {
                                    float _3242;
                                    do
                                    {
                                        vec3 _3185 = capsuleFrom[_3168].xyz - pass_TEXCOORD0;
                                        vec3 _3189 = capsuleTo[_3168].xyz - capsuleFrom[_3168].xyz;
                                        float _3191 = max(dot(_3189, _3189), 9.9999999392252902907785028219223e-09);
                                        float _3192 = dot(_3125, _3189);
                                        float _3194 = dot(_3189, _3185);
                                        float _3196 = _3191 - (_3192 * _3192);
                                        vec3 _3201 = _3185 + (_3189 * clamp((-_3194) / _3191, 0.0, 1.0));
                                        if (dot(_3201, _3201) < ((2.25 * capsuleFrom[_3168].w) * capsuleFrom[_3168].w))
                                        {
                                            _3242 = 1.0;
                                            break;
                                        }
                                        float _3217;
                                        if (_3196 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _3217 = clamp(((dot(_3125, _3185) * _3191) - (_3192 * _3194)) / _3196, 0.0, _3123);
                                        }
                                        else
                                        {
                                            _3217 = 0.0;
                                        }
                                        vec3 _3223 = _3185 + (_3189 * clamp(((_3192 * _3217) - _3194) / _3191, 0.0, 1.0));
                                        float _3225 = clamp(dot(_3125, _3223), 0.0, _3123);
                                        float _3226 = max(_3225, capsuleFrom[_3168].w);
                                        float _3230 = length(_3223 - (_3125 * _3225)) / _3226;
                                        float _3231 = capsuleFrom[_3168].w / _3226;
                                        _3242 = 1.0 - clamp((min(_3230 + _3231, _3128) - max(_3230 - _3231, -_3128)) / (2.0 * _3128), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _3166 = _3165 * _3242;
                                    _3165 = _3166;
                                    _3168++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _3131 = _3165;
                            int _3134 = _3133 + 1;
                            _3130 = _3131;
                            _3133 = _3134;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _3244 = _3102 * _3130;
                }
                else
                {
                    _3244 = _3102;
                }
                _3424 = _3244;
            }
            _2591 = _2590 + _3424;
            _2590 = _2591;
            _2593++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _3443;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _3436 = texture(texture5, pass_TEXCOORD1).xyz;
        _3443 = surfaceGlow.xyz * (_3436 * ((_3436 * ((_3436 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _3443 = surfaceGlow.xyz;
    }
    vec3 _3447 = (_2590 + _3443) * exposure;
    vec3 _3519;
    do
    {
        if (airHides.y <= 0.0)
        {
            _3519 = _3447;
            break;
        }
        float _3456 = max(length(_515), 0.001000000047497451305389404296875);
        float _3458 = dot(_515, sunDirection) / _3456;
        float _3461 = airAhead * airAhead;
        float _3467 = inversesqrt(max((1.0 + _3461) - ((2.0 * airAhead) * _3458), 9.9999997473787516355514526367188e-05));
        float _3496 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _3499 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _3500 = _3499 - _3496;
        float _3514;
        if (abs(_3500) > 0.001000000047497451305389404296875)
        {
            _3514 = (exp(-_3496) - exp(-_3499)) / _3500;
        }
        else
        {
            _3514 = exp(-_3496);
        }
        _3519 = mix(((airEven * (1.0 + (_3458 * _3458))) + (airForward * ((((1.0 - _3461) * _3467) * _3467) * _3467))) + airAround, _3447, exp((-airHides) * (_3456 * _3514)));
        break;
    } while(false);
    vec3 _3557;
    if (isUnbounded != 0)
    {
        _3557 = _3519;
    }
    else
    {
        vec3 _3556;
        do
        {
            float _3532 = max(_3519.x, max(_3519.y, _3519.z));
            if (_3532 < 0.7599999904632568359375)
            {
                _3556 = _3519;
                break;
            }
            float _3538 = 1.0 - (0.0576000027358531951904296875 / (_3532 + (-0.519999980926513671875)));
            _3556 = mix(mix(vec3(_3538), (_3519 * _3538) / vec3(_3532), vec3(1.0 / ((0.1500000059604644775390625 * (_3532 - _3538)) + 1.0))), mix(_3519, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3519, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3519)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3557 = _3556;
    }
    bool _3562;
    vec3 _3580;
    do
    {
        _3562 = mistAhead.w <= 0.0;
        if (_3562)
        {
            _3580 = viewPos;
            break;
        }
        vec3 _3567 = pass_TEXCOORD0 - mistEye;
        _3580 = mistEye + (_3567 * min(1.0 / max(dot(_3567, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _3652;
    do
    {
        if (fogThickness <= 0.0)
        {
            _3652 = _3557;
            break;
        }
        vec3 _3588 = pass_TEXCOORD0 - _3580;
        float _3593 = sqrt(dot(_3588, _3588) * dot(sunDirection.xz, sunDirection.xz));
        float _3602;
        if (_3593 > 9.9999997473787516355514526367188e-05)
        {
            _3602 = clamp(dot(_3588.xz, sunDirection.xz) / _3593, 0.0, 1.0);
        }
        else
        {
            _3602 = 0.0;
        }
        float _3629 = max((_3580.y - fogFloor) * fogThinning, -4.0);
        float _3632 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _3633 = _3632 - _3629;
        float _3647;
        if (abs(_3633) > 0.001000000047497451305389404296875)
        {
            _3647 = (exp(-_3629) - exp(-_3632)) / _3633;
        }
        else
        {
            _3647 = exp(-_3629);
        }
        _3652 = mix(mix(fogColor, fogSunColor, vec3(_3602)) + (fogGlow * pow(clamp(dot(normalize(_3588), sunDirection), 0.0, 1.0), 12.0)), _3557, vec3(exp(((-fogThickness) * length(_3588)) * _3647)));
        break;
    } while(false);
    vec3 _3786;
    do
    {
        if (_3562)
        {
            _3786 = _3652;
            break;
        }
        vec3 _3659 = pass_TEXCOORD0 - mistEye;
        float _3663 = dot(_3659, mistAhead.xyz);
        vec2 _3677 = vec2(0.5) + ((vec2(dot(_3659, mistAcross.xyz), dot(_3659, mistUpward.xyz)) * 0.5) / vec2(max(_3663, 9.9999997473787516355514526367188e-05)));
        float _3685 = sqrt(clamp(_3663 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _3688 = floor(_3685 + (-0.5));
        float _3689 = (_3685 - 1.0) - _3688;
        float _3690 = _3688 - 1.0;
        vec4 _3715;
        do
        {
            if (_3690 < 0.0)
            {
                _3715 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3705 = mistTile.xy * 0.5;
            _3715 = textureLod(mistMap, (vec2(_3690 - mistTile.z * trunc(_3690 / mistTile.z), floor(_3690 / mistTile.z)) + clamp(_3677, _3705, vec2(1.0) - _3705)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3716 = 0.5 - _3689;
        float _3722 = min(_3688 + 1.0, mistUpward.w - 1.0);
        vec4 _3747;
        do
        {
            if (_3722 < 0.0)
            {
                _3747 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3737 = mistTile.xy * 0.5;
            _3747 = textureLod(mistMap, (vec2(_3722 - mistTile.z * trunc(_3722 / mistTile.z), floor(_3722 / mistTile.z)) + clamp(_3677, _3737, vec2(1.0) - _3737)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3748 = 0.5 + _3689;
        vec4 _3776;
        do
        {
            if (_3688 < 0.0)
            {
                _3776 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3766 = mistTile.xy * 0.5;
            _3776 = textureLod(mistMap, (vec2(_3688 - mistTile.z * trunc(_3688 / mistTile.z), floor(_3688 / mistTile.z)) + clamp(_3677, _3766, vec2(1.0) - _3766)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _3781 = ((_3715 * ((0.5 * _3716) * _3716)) + (_3776 * (0.75 - (_3689 * _3689)))) + (_3747 * ((0.5 * _3748) * _3748));
        _3786 = (_3652 * _3781.w) + _3781.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_3786, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
