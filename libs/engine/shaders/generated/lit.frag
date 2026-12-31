// Made from lit.frag.hlsl by tools/build_shaders.py; edit that file instead. 6b457a1f880a8f29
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
    vec4 _329 = (_324 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _330 = _329.w;
    if (_330 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _336 = _329.xyz;
    vec3 _341 = _336 * ((_336 * ((_336 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _346 = normalize(pass_TEXCOORD3);
    vec3 _350 = normalize(viewPos - pass_TEXCOORD0);
    float _363;
    if ((surfaceMaps & 1) != 0)
    {
        _363 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _363 = surfaceNumbers.x;
    }
    float _374;
    if ((surfaceMaps & 4) != 0)
    {
        _374 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _374 = surfaceNumbers.y;
    }
    float _384;
    if ((surfaceMaps & 8) != 0)
    {
        _384 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _384 = 1.0;
    }
    vec3 _436;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _399 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _400 = dFdx(pass_TEXCOORD1);
        vec2 _401 = dFdy(pass_TEXCOORD1);
        vec3 _402 = dFdx(pass_TEXCOORD0);
        vec3 _404 = cross(dFdy(pass_TEXCOORD0), _346);
        vec3 _405 = cross(_346, _402);
        vec3 _410 = (_404 * _400.x) + (_405 * _401.x);
        vec3 _415 = (_404 * _400.y) + (_405 * _401.y);
        float _424 = inversesqrt(max(max(dot(_410, _410), dot(_415, _415)), 9.9999996826552253889678874634872e-21)) * ((dot(_402, _404) < 0.0) ? (-1.0) : 1.0);
        _436 = normalize((((_410 * _424) * _399.x) - ((_415 * _424) * _399.y)) + (_346 * _399.z));
    }
    else
    {
        _436 = _346;
    }
    vec3 _484;
    float _485;
    if (surfaceWetness > 0.0)
    {
        vec3 _442 = pass_TEXCOORD0 * 9.0;
        float _443 = _442.x;
        float _444 = _442.z;
        float _452 = _442.y;
        float _477 = surfaceWetness * (1.0 - smoothstep(-0.0199999995529651641845703125, 0.0350000001490116119384765625, (dot(pass_TEXCOORD0, surfaceWet.xyz) + surfaceWet.w) + (((sin(_443 + (2.099999904632568359375 * sin(_444 * 0.699999988079071044921875))) + sin((_444 * 1.2999999523162841796875) + (1.7000000476837158203125 * sin((_443 * 0.800000011920928955078125) + _452)))) + (0.5 * sin(((_443 + _444) * 2.900000095367431640625) + (_452 * 2.0)))) * 0.01200000010430812835693359375)));
        _484 = _341 * mix(1.0, 0.5, _477 * (1.0 - _363));
        _485 = mix(_374, min(_374, 0.180000007152557373046875), _477);
    }
    else
    {
        _484 = _341;
        _485 = _374;
    }
    float _486 = clamp(_485, 0.07999999821186065673828125, 1.0);
    vec3 _487 = dFdx(_436);
    vec3 _488 = dFdy(_436);
    float _493 = _486 * _486;
    float _499 = sqrt(sqrt(clamp((_493 * _493) + min(0.25 * (dot(_487, _487) + dot(_488, _488)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _501 = _484 * (1.0 - _363);
    float _510 = max(dot(_436, _350), 0.001000000047497451305389404296875);
    vec3 _511 = pass_TEXCOORD0 - viewPos;
    float _514 = dot(_511, viewForward);
    float _572;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _572 = 1.0;
            break;
        }
        vec2 _529 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _530 = floor(_529);
        vec2 _531 = _529 - _530;
        float _533;
        float _536;
        _533 = 0.0;
        _536 = 0.0;
        for (int _538 = 0; _538 < 4; )
        {
            vec2 _546 = vec2(float(_538 - 2 * (_538 / 2)), float(_538 / 2));
            vec4 _555 = textureLod(nookMap, ((_530 + _546) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _557 = mix(vec2(1.0) - _531, _531, _546);
            float _568 = ((_557.x * _557.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_555.y - _514) / max(_514, 0.100000001490116119384765625)));
            _533 += _568;
            _536 += (_555.x * _568);
            _538++;
            continue;
        }
        _572 = _536 / _533;
        break;
    } while(false);
    vec3 _575 = normalize(sunDirection);
    vec2 _577 = dFdx(pass_TEXCOORD0.xz);
    vec2 _578 = dFdy(pass_TEXCOORD0.xz);
    vec3 _811;
    vec3 _812;
    float _813;
    do
    {
        vec4 _582;
        vec4 _585;
        int _587;
        float _589;
        float _591;
        float _593;
        _582 = vec4(0.0);
        _585 = vec4(0.0);
        _587 = 0;
        _589 = 0.0;
        _591 = 0.0;
        _593 = 1.0;
        vec4 _583;
        vec4 _586;
        int _588;
        float _590;
        float _592;
        float _594;
        for (int _595 = 0; _595 < 4; _582 = _583, _585 = _586, _587 = _588, _589 = _590, _591 = _592, _593 = _594, _595++)
        {
            bool _607;
            if (waterLightPlaces[_595].z > 0.0)
            {
                _607 = _593 < 0.00999999977648258209228515625;
            }
            else
            {
                _607 = true;
            }
            if (_607)
            {
                break;
            }
            vec2 _612 = (pass_TEXCOORD0.xz - waterLightPlaces[_595].xy) * waterLightPlaces[_595].z;
            if (all(lessThanEqual(abs(_612 - vec2(0.5)), vec2(0.500500023365020751953125))))
            {
                vec4 _633 = textureLod(waterLightMap, waterTiles[_595].xy + clamp(_612 * waterTiles[_595].z, vec2(waterTiles[_595].w), vec2(waterTiles[_595].z - waterTiles[_595].w)), 0.0);
                float _634 = _633.w;
                float _646;
                if (_634 >= 0.5)
                {
                    _646 = ((_633.y / _634) + waterLightPlaces[_595].w) - pass_TEXCOORD0.y;
                }
                else
                {
                    _646 = 0.0;
                }
                float _658;
                if (_646 > 0.0)
                {
                    _658 = (_593 * clamp(_633.z / _634, 0.0, 1.0)) * clamp(_646 * 12.0, 0.0, 1.0);
                }
                else
                {
                    _658 = 0.0;
                }
                bool _666 = _658 > _589;
                bvec4 _667 = bvec4(_666);
                _583 = vec4(_667.x ? waterLightPlaces[_595].x : _582.x, _667.y ? waterLightPlaces[_595].y : _582.y, _667.z ? waterLightPlaces[_595].z : _582.z, _667.w ? waterLightPlaces[_595].w : _582.w);
                _586 = _585 + (waterTakes[_595] * _658);
                _588 = _666 ? _595 : _587;
                _590 = max(_589, _658);
                _592 = _591 + (_646 * _658);
                _594 = _593 - _658;
            }
            else
            {
                _583 = _582;
                _586 = _585;
                _588 = _587;
                _590 = _589;
                _592 = _591;
                _594 = _593;
            }
        }
        bool _675;
        if (_591 > 0.0)
        {
            _675 = _589 <= 0.0;
        }
        else
        {
            _675 = true;
        }
        if (_675)
        {
            _811 = vec3(1.0);
            _812 = vec3(1.0);
            _813 = 1.0;
            break;
        }
        vec4 _680 = _585 / vec4(1.0 - _593);
        vec3 _688 = refract(-normalize(vec3(_575.x, max(_575.y, 0.0500000007450580596923828125), _575.z)), vec3(0.0, 1.0, 0.0), 0.750187575817108154296875);
        float _690 = _688.y;
        vec2 _694 = pass_TEXCOORD0.xz + ((_688.xz / vec2(_690)) * _591);
        vec4 _725 = textureGrad(waterPatternMap, _694 * vec2(0.4000000059604644775390625), _577 * vec2(0.4000000059604644775390625), _578 * vec2(0.4000000059604644775390625));
        float _729 = log2(max(_591 * 0.87999999523162841796875, 0.001000000047497451305389404296875) * 8.3333339691162109375);
        float _730 = _729 * 0.666666686534881591796875;
        float _741 = _725.w;
        float _744 = _725.x;
        float _752 = log2(max(_591, 0.001000000047497451305389404296875) * 8.3333339691162109375);
        float _753 = _752 * 0.666666686534881591796875;
        float _774 = log2(max(_591 * 1.13999998569488525390625, 0.001000000047497451305389404296875) * 8.3333339691162109375);
        float _775 = _774 * 0.666666686534881591796875;
        vec3 _797 = max(mix(vec3(1.0), vec3((dot(_725, clamp(vec4(1.0) - abs(vec4(_730) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_730 - 3.0, 0.0, 1.0) * _741)) + (clamp(_729 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _744, clamp(_591 * 7.3333339691162109375, 0.0, 1.0))), (dot(_725, clamp(vec4(1.0) - abs(vec4(_753) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_753 - 3.0, 0.0, 1.0) * _741)) + (clamp(_752 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _744, clamp(_591 * 8.3333339691162109375, 0.0, 1.0))), (dot(_725, clamp(vec4(1.0) - abs(vec4(_775) - vec4(0.0, 1.0, 2.0, 3.0)), vec4(0.0), vec4(1.0))) + (clamp(_775 - 3.0, 0.0, 1.0) * _741)) + (clamp(_774 * (-0.666666686534881591796875), 0.0, 1.0) * mix(1.0, _744, clamp(_591 * 9.50000095367431640625, 0.0, 1.0)))), vec3(_680.w)), vec3(0.0));
        vec3 _799 = _680.xyz;
        _811 = (_797 * mix(1.0, textureLod(waterLightMap, waterTiles[_587].xy + clamp(clamp((_694 - _582.xy) * _582.z, vec2(0.0), vec2(1.0)) * waterTiles[_587].z, vec2(waterTiles[_587].w), vec2(waterTiles[_587].z - waterTiles[_587].w)), 0.0).x, clamp(_591 * 10.0, 0.0, 1.0))) * exp(_799 * (_591 / _690));
        _812 = exp((_799 * (-1.2000000476837158203125)) * _591);
        _813 = 1.0 - (0.89999997615814208984375 * clamp(_591 * 100.0, 0.0, 1.0));
        break;
    } while(false);
    vec3 _814 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _484, vec3(_363)) * _813;
    bool _816 = (surfaceMaps & 32) != 0;
    float _821;
    if (_816)
    {
        _821 = mix(1.0, _572, 0.5);
    }
    else
    {
        _821 = _572;
    }
    float _822 = min(_384, _821);
    vec3 _823 = _436 * _436;
    bool _825 = _436.x < 0.0;
    float _829 = _823.x;
    bool _832 = _436.y < 0.0;
    float _836 = _823.y;
    bool _840 = _436.z < 0.0;
    float _844 = _823.z;
    vec3 _847 = (((ambientCube[int(_825)] * _829) + (ambientCube[_832 ? 3 : 2] * _836)) + (ambientCube[_840 ? 5 : 4] * _844)).xyz;
    vec3 _888;
    if (_816)
    {
        vec3 _854 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _855 = _346 * _346;
        _888 = ((_854 * _854) * bakedRange) * clamp(_847 / max((((ambientCube[int(_346.x < 0.0)] * _855.x) + (ambientCube[(_346.y < 0.0) ? 3 : 2] * _855.y)) + (ambientCube[(_346.z < 0.0) ? 5 : 4] * _855.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _888 = _847;
    }
    bool _895 = capsuleCount > 0;
    float _1024;
    if (_895)
    {
        float _899;
        _899 = 0.0;
        float _900;
        int _902 = 0;
        for (;;)
        {
            bool _910;
            if (_902 < 16)
            {
                _910 = _902 < capsuleCount;
            }
            else
            {
                _910 = false;
            }
            if (_910)
            {
                vec3 _915 = capsuleBodies[_902].xyz - pass_TEXCOORD0;
                if (dot(_915, _915) > (capsuleBodies[_902].w * capsuleBodies[_902].w))
                {
                    _900 = _899;
                    int _903 = _902 + 1;
                    _899 = _900;
                    _902 = _903;
                    continue;
                }
                int _925 = int(capsuleParts[_902].x);
                int _928 = int(capsuleParts[_902].y);
                float _930;
                _930 = _899;
                float _931;
                int _933 = _925;
                for (;;)
                {
                    bool _942;
                    if (_933 < (_925 + _928))
                    {
                        _942 = _933 < 96;
                    }
                    else
                    {
                        _942 = false;
                    }
                    if (_942)
                    {
                        vec3 _952 = ((capsuleFrom[_933].xyz + capsuleTo[_933].xyz) * 0.5) - pass_TEXCOORD0;
                        if (dot(_952, _952) < (capsuleTo[_933].w * capsuleTo[_933].w))
                        {
                            vec3 _961 = capsuleFrom[_933].xyz - pass_TEXCOORD0;
                            vec3 _962 = capsuleTo[_933].xyz - pass_TEXCOORD0;
                            vec3 _963 = _962 - _961;
                            float _965 = max(dot(_963, _963), 9.9999999392252902907785028219223e-09);
                            float _968 = (-dot(_961, _963)) / _965;
                            vec3 _971 = _961 + (_963 * clamp(_968, 0.0, 1.0));
                            float _973 = max(length(_971), capsuleFrom[_933].w);
                            float _978 = inversesqrt(_965);
                            vec3 _979 = _963 * _978;
                            float _981 = max(length(_961), capsuleFrom[_933].w);
                            float _983 = max(length(_962), capsuleFrom[_933].w);
                            float _1009 = capsuleTo[_933].w - ((0.5 * _965) * _978);
                            _931 = _930 + ((clamp((((dot(_436, _961) / _981) + (dot(_436, _962) / _983)) + ((2.0 * dot(_436, _971)) / _973)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _973) * _973) / max(_1009 * _1009, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_933].w * capsuleFrom[_933].w) / (_973 * _973)) + (((0.6366198062896728515625 * capsuleFrom[_933].w) / max(length(_961 + (_963 * _968)), capsuleFrom[_933].w)) * abs((dot(_962, _979) / _983) - (dot(_961, _979) / _981)))));
                        }
                        else
                        {
                            _931 = _930;
                        }
                        _930 = _931;
                        _933++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _900 = _930;
                int _903 = _902 + 1;
                _899 = _900;
                _902 = _903;
                continue;
            }
            else
            {
                break;
            }
        }
        _1024 = _822 * exp(-_899);
    }
    else
    {
        _1024 = _822;
    }
    vec3 _1025 = (_888 * (1.0 + surfaceMoreSky)) * _812;
    vec3 _1027 = reflect(-_350, _436);
    float _1031 = clamp((_499 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _1033 = min(floor(_1031), 4.0);
    vec4 _1035;
    _1035 = vec4(0.0);
    vec4 _1036;
    int _1038 = 0;
    for (;;)
    {
        bool _1048;
        if (_1038 < 4)
        {
            _1048 = _1038 < roomCount;
        }
        else
        {
            _1048 = false;
        }
        if (_1048)
        {
            vec3 _1057 = roomHigh[_1038].xyz - pass_TEXCOORD0;
            vec3 _1058 = min(pass_TEXCOORD0 - roomLow[_1038].xyz, _1057);
            float _1064 = min(_1058.x, min(_1058.y, _1058.z)) + 0.0500000007450580596923828125;
            float _1069 = clamp(_1064 * 2.857142925262451171875, 0.0, 1.0) + ((_1064 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1069 <= 0.0)
            {
                _1036 = _1035;
                int _1039 = _1038 + 1;
                _1035 = _1036;
                _1038 = _1039;
                continue;
            }
            float _1073 = _1027.x;
            float _1080;
            if (_1073 < 0.0)
            {
                _1080 = min(_1073, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1080 = max(_1073, 9.9999997473787516355514526367188e-06);
            }
            float _1081 = _1027.y;
            float _1088;
            if (_1081 < 0.0)
            {
                _1088 = min(_1081, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1088 = max(_1081, 9.9999997473787516355514526367188e-06);
            }
            float _1089 = _1027.z;
            float _1096;
            if (_1089 < 0.0)
            {
                _1096 = min(_1089, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1096 = max(_1089, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1097 = vec3(_1080, _1088, _1096);
            vec3 _1101 = max((roomLow[_1038].xyz - pass_TEXCOORD0) / _1097, _1057 / _1097);
            vec3 _1114 = normalize((pass_TEXCOORD0 + (_1097 * max(min(_1101.x, min(_1101.y, _1101.z)), 0.0))) - roomPlace[_1038].xyz);
            float _1116 = exp2(-_1033);
            vec2 _1119 = vec2(2.0, reflectionRows);
            float _1122 = reflectionSize * _1116;
            vec3 _1132 = _1114 / vec3((abs(_1114.x) + abs(_1114.y)) + abs(_1114.z));
            vec2 _1139 = vec2((_1132.x < 0.0) ? (-1.0) : 1.0, (_1132.z < 0.0) ? (-1.0) : 1.0);
            bool _1141 = _1132.y >= 0.0;
            vec2 _1150;
            if (_1141)
            {
                _1150 = _1132.xz;
            }
            else
            {
                _1150 = (vec2(1.0) - abs(_1132.zx)) * _1139;
            }
            float _1160 = float(_1038);
            float _1171 = exp2((-1.0) - _1033);
            float _1172 = reflectionSize * _1171;
            vec2 _1181;
            if (_1141)
            {
                _1181 = _1132.xz;
            }
            else
            {
                _1181 = (vec2(1.0) - abs(_1132.zx)) * _1139;
            }
            vec3 _1202 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1116), _1160) + ((((((_1150 * 0.5) + vec2(0.5)) * (_1122 - 2.0)) + vec2(1.0)) / vec2(_1122)) * _1116)) / _1119, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1171), _1160) + ((((((_1181 * 0.5) + vec2(0.5)) * (_1172 - 2.0)) + vec2(1.0)) / vec2(_1172)) * _1171)) / _1119, 0.0).xyz, vec3(_1031 - _1033));
            _1036 = _1035 + (vec4(_1202, 1.0) * _1069);
            int _1039 = _1038 + 1;
            _1035 = _1036;
            _1038 = _1039;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1223;
    if (_1035.w > 0.0)
    {
        _1223 = vec4(_1035.xyz / vec3(_1035.w), clamp(_1035.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1223 = vec4(0.0);
    }
    vec4 _1225;
    _1225 = vec4(0.0);
    vec4 _1226;
    int _1228 = 0;
    for (;;)
    {
        bool _1238;
        if (_1228 < 4)
        {
            _1238 = _1228 < roomCount;
        }
        else
        {
            _1238 = false;
        }
        if (_1238)
        {
            vec3 _1247 = roomHigh[_1228].xyz - pass_TEXCOORD0;
            vec3 _1248 = min(pass_TEXCOORD0 - roomLow[_1228].xyz, _1247);
            float _1254 = min(_1248.x, min(_1248.y, _1248.z)) + 0.0500000007450580596923828125;
            float _1259 = clamp(_1254 * 2.857142925262451171875, 0.0, 1.0) + ((_1254 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_1259 <= 0.0)
            {
                _1226 = _1225;
                int _1229 = _1228 + 1;
                _1225 = _1226;
                _1228 = _1229;
                continue;
            }
            float _1268;
            if (_825)
            {
                _1268 = min(_436.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1268 = max(_436.x, 9.9999997473787516355514526367188e-06);
            }
            float _1274;
            if (_832)
            {
                _1274 = min(_436.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1274 = max(_436.y, 9.9999997473787516355514526367188e-06);
            }
            float _1280;
            if (_840)
            {
                _1280 = min(_436.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _1280 = max(_436.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _1281 = vec3(_1268, _1274, _1280);
            vec3 _1285 = max((roomLow[_1228].xyz - pass_TEXCOORD0) / _1281, _1247 / _1281);
            vec3 _1298 = normalize((pass_TEXCOORD0 + (_1281 * max(min(_1285.x, min(_1285.y, _1285.z)), 0.0))) - roomPlace[_1228].xyz);
            float _1304 = reflectionSize * 0.03125;
            vec3 _1314 = _1298 / vec3((abs(_1298.x) + abs(_1298.y)) + abs(_1298.z));
            vec2 _1332;
            if (_1314.y >= 0.0)
            {
                _1332 = _1314.xz;
            }
            else
            {
                _1332 = (vec2(1.0) - abs(_1314.zx)) * vec2((_1314.x < 0.0) ? (-1.0) : 1.0, (_1314.z < 0.0) ? (-1.0) : 1.0);
            }
            _1226 = _1225 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_1228)) + ((((((_1332 * 0.5) + vec2(0.5)) * (_1304 - 2.0)) + vec2(1.0)) / vec2(_1304)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _1259);
            int _1229 = _1228 + 1;
            _1225 = _1226;
            _1228 = _1229;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1369;
    if (_1225.w > 0.0)
    {
        _1369 = vec4(_1225.xyz / vec3(_1225.w), clamp(_1225.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1369 = vec4(0.0);
    }
    bool _1372 = skyRow >= 0;
    bool _1378;
    if (_1372)
    {
        _1378 = bakedRange <= 0.0;
    }
    else
    {
        _1378 = false;
    }
    vec3 _1451;
    if (_1378)
    {
        float _1408 = reflectionSize * 0.03125;
        vec3 _1415 = _436 / vec3((abs(_436.x) + abs(_436.y)) + abs(_436.z));
        vec2 _1433;
        if (_1415.y >= 0.0)
        {
            _1433 = _1415.xz;
        }
        else
        {
            _1433 = (vec2(1.0) - abs(_1415.zx)) * vec2((_1415.x < 0.0) ? (-1.0) : 1.0, (_1415.z < 0.0) ? (-1.0) : 1.0);
        }
        _1451 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_1433 * 0.5) + vec2(0.5)) * (_1408 - 2.0)) + vec2(1.0)) / vec2(_1408)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _1402;
        do
        {
            if (bakedRange > 0.0)
            {
                _1402 = _847;
                break;
            }
            _1402 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_436.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _436.y)));
            break;
        } while(false);
        _1451 = _1402;
    }
    float _1460 = clamp(dot(_1025, vec3(0.333000004291534423828125)) / max(dot(mix(_1451, _1369.xyz, vec3(_1369.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _1462 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _499) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1463 = _1462.x;
    vec2 _1473 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1463 * _1463, exp2((-9.27999973297119140625) * _510)) * _1463) + _1462.y)) + _1462.zw;
    float _1479 = clamp(50.0 * _814.y, 0.0, 1.0);
    bool _1488;
    if (_1372)
    {
        _1488 = bakedRange <= 0.0;
    }
    else
    {
        _1488 = false;
    }
    vec3 _1630;
    if (_1488)
    {
        float _1543 = exp2(-_1033);
        vec2 _1546 = vec2(2.0, reflectionRows);
        float _1549 = reflectionSize * _1543;
        vec3 _1559 = _1027 / vec3((abs(_1027.x) + abs(_1027.y)) + abs(_1027.z));
        vec2 _1566 = vec2((_1559.x < 0.0) ? (-1.0) : 1.0, (_1559.z < 0.0) ? (-1.0) : 1.0);
        bool _1568 = _1559.y >= 0.0;
        vec2 _1577;
        if (_1568)
        {
            _1577 = _1559.xz;
        }
        else
        {
            _1577 = (vec2(1.0) - abs(_1559.zx)) * _1566;
        }
        float _1587 = float(skyRow);
        float _1598 = exp2((-1.0) - _1033);
        float _1599 = reflectionSize * _1598;
        vec2 _1608;
        if (_1568)
        {
            _1608 = _1559.xz;
        }
        else
        {
            _1608 = (vec2(1.0) - abs(_1559.zx)) * _1566;
        }
        _1630 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1543), _1587) + ((((((_1577 * 0.5) + vec2(0.5)) * (_1549 - 2.0)) + vec2(1.0)) / vec2(_1549)) * _1543)) / _1546, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1598), _1587) + ((((((_1608 * 0.5) + vec2(0.5)) * (_1599 - 2.0)) + vec2(1.0)) / vec2(_1599)) * _1598)) / _1546, 0.0).xyz, vec3(_1031 - _1033));
    }
    else
    {
        vec3 _1541;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1499 = _1027 * _1027;
                _1541 = (((ambientCube[int(_1027.x < 0.0)] * _1499.x) + (ambientCube[(_1027.y < 0.0) ? 3 : 2] * _1499.y)) + (ambientCube[(_1027.z < 0.0) ? 5 : 4] * _1499.z)).xyz;
                break;
            }
            float _1528 = _1027.y;
            float _1533 = _499 * _499;
            _1541 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1528, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1533, 0.0199999995529651641845703125 + _1533, _1528)));
            break;
        } while(false);
        _1630 = _1541;
    }
    vec3 _1652 = ((_1025 * _501) * _1024) + ((mix(_1630 * _1460, _1223.xyz * mix(1.0, _1460, clamp(_499 * 2.0, 0.0, 1.0)), vec3(_1223.w)) * ((_814 * _1473.x) + vec3(_1473.y * _1479))) * clamp((pow(_510 + _1024, exp2(((-16.0) * _499) - 1.0)) - 1.0) + _1024, 0.0, 1.0));
    vec3 _1684;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1658 = -_436;
        _1684 = _1652 + ((((((ambientCube[int(_1658.x < 0.0)] * _829) + (ambientCube[(_1658.y < 0.0) ? 3 : 2] * _836)) + (ambientCube[(_1658.z < 0.0) ? 5 : 4] * _844)).xyz * surfaceGlow.w) * _501) * _1024);
    }
    else
    {
        _1684 = _1652;
    }
    vec3 _2657;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1699;
        int _1703;
        float _2350;
        do
        {
            _1699 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1700 = dFdx(_1699);
            vec3 _1701 = dFdy(_1699);
            _1703 = shadowsEnabled;
            if (_1703 == 0)
            {
                _2350 = 0.0;
                break;
            }
            float _1707 = dot(_346, _575);
            if (_1707 <= 0.0)
            {
                _2350 = 1.0;
                break;
            }
            if (_1699.z > 1.0)
            {
                _2350 = 0.0;
                break;
            }
            float _1718 = 1.0 - (32.0 * shadowTexel);
            vec2 _1722 = _1699.xy - vec2(0.5);
            vec2 _1727 = abs((_1722 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1731 = max(_1727.x, _1727.y) * 2.0;
            bool _1738;
            if (_1731 >= _1718)
            {
                _1738 = shadowCount > 1;
            }
            else
            {
                _1738 = false;
            }
            float _1752;
            if (_1738)
            {
                vec2 _1747 = abs((_1722 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1752 = max(_1747.x, _1747.y) * 2.0;
            }
            else
            {
                _1752 = _1731;
            }
            bool _1760;
            if (_1752 >= _1718)
            {
                _1760 = shadowCount > 2;
            }
            else
            {
                _1760 = false;
            }
            float _1774;
            if (_1760)
            {
                vec2 _1769 = abs((_1722 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1774 = max(_1769.x, _1769.y) * 2.0;
            }
            else
            {
                _1774 = _1752;
            }
            bool _1782;
            if (_1774 >= _1718)
            {
                _1782 = shadowCount > 3;
            }
            else
            {
                _1782 = false;
            }
            float _1796;
            if (_1782)
            {
                vec2 _1791 = abs((_1722 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1796 = max(_1791.x, _1791.y) * 2.0;
            }
            else
            {
                _1796 = _1774;
            }
            int _1797 = _1782 ? 3 : (_1760 ? 2 : int(_1738));
            if (_1796 >= _1718)
            {
                _2350 = 0.0;
                break;
            }
            float _1806 = _1700.x;
            float _1807 = _1701.y;
            float _1809 = _1700.y;
            float _1810 = _1701.x;
            float _1813 = _1700.z;
            float _1815 = _1701.z;
            float _1831 = min(max(sqrt(1.0 - min(_1707 * _1707, 1.0)) / _1707, ((length(vec2((_1813 * _1807) - (_1809 * _1815), (_1806 * _1815) - (_1813 * _1810))) / max(abs((_1806 * _1807) - (_1809 * _1810)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1835 = bvec3(abs(_575.y) > 0.9900000095367431640625);
            vec3 _1838 = normalize(cross(vec3(_1835.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1835.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1835.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _575));
            vec2 _1846 = (vec2(dot(_346, _1838), dot(_346, cross(_575, _1838))) * 1.5) * clamp(_1831 * 0.25, 0.0, 1.0);
            float _2203;
            if (softShadows != 0)
            {
                float _2202;
                do
                {
                    vec2 _1997 = vec2(float(_1797 - 2 * (_1797 / 2)), float(_1797 / 2));
                    vec2 _2004 = vec3(((_1722 * shadowAreas[_1797].x) + vec2(0.5)) + shadowAreas[_1797].yz, _1699.z).xy + (_1846 * shadowTexel);
                    float _2005 = _1699.z - ((shadowTexelDepth / shadowAreas[_1797].x) * (1.0 + (2.5 * _1831)));
                    vec3 _2008 = vec3(_2004, _2005);
                    float _2011 = tan(sunSize);
                    float _2018 = max(min(9.5 / max(_2011 * shadowAreas[_1797].x, 9.9999999747524270787835121154785e-07), _2005 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _2021 = ((_2018 * _2011) * shadowAreas[_1797].x) * shadowTexel;
                    float _2025 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _2029 = (((_1831 * _2021) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1797].x;
                    vec2 _2033 = _1997 + _2008.xy;
                    float _2041;
                    _2041 = 1.0 - textureLod(shadowMap, vec3(_2033 * shadowSpace, _2005), 0.0);
                    for (int _2044 = 0; _2044 < 8; )
                    {
                        float _2048 = float(_2044);
                        float _2051 = (_2048 * 2.3999631404876708984375) + (_2025 * 6.283185482025146484375);
                        vec2 _2058 = vec2(cos(_2051), sin(_2051)) * sqrt((_2048 + 0.5) * 0.125);
                        float _2062 = (-_2029) * length(_2058);
                        _2041 += (1.0 - textureLod(shadowMap, vec3((_2033 + vec3(_2058 * _2021, _2062).xy) * shadowSpace, _2005 + min(_2062, 0.0)), 0.0));
                        _2044++;
                        continue;
                    }
                    bool _2080;
                    if (_2041 >= 0.00999999977648258209228515625)
                    {
                        _2080 = _2041 > 8.9899997711181640625;
                    }
                    else
                    {
                        _2080 = true;
                    }
                    if (_2080)
                    {
                        _2202 = float(_2041 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _2085 = _1700.xy;
                    vec2 _2088 = _1701.xy;
                    vec2 _2091 = abs(_2085 * shadowAreas[_1797].x) + abs(_2088 * shadowAreas[_1797].x);
                    float _2098 = min(1.0, (10.0 * shadowTexel) / max(max(_2091.x, _2091.y), 1.0000000116860974230803549289703e-07));
                    float _2100;
                    _2100 = 0.0;
                    float _2101;
                    for (int _2103 = 0; _2103 < 8; _2100 = _2101, _2103++)
                    {
                        float _2109 = float(_2103);
                        float _2110 = _2109 * 2.3999631404876708984375;
                        float _2112 = _2110 + ((1.0 - _2025) * 6.283185482025146484375);
                        float _2118 = sqrt((_2109 + 0.5) * 0.125);
                        vec2 _2121 = ((vec2(cos(_2112), sin(_2112)) * _2118) * 0.5) * _2098;
                        float _2122 = _2121.x;
                        float _2125 = _2121.y;
                        vec3 _2136 = _2008 + vec3(((_2085 * _2122) * shadowAreas[_1797].x) + ((_2088 * _2125) * shadowAreas[_1797].x), min((_2122 * _1813) + (_2125 * _1815), 0.0));
                        float _2138 = _2110 + (_2025 * 6.283185482025146484375);
                        vec2 _2145 = (((vec2(cos(_2138), sin(_2138)) * _2118) * _2011) * shadowAreas[_1797].x) * shadowTexel;
                        float _2150;
                        float _2152;
                        _2150 = 1.0;
                        _2152 = 1.0;
                        float _2147 = 0.0;
                        int _2154 = 0;
                        for (; _2154 < (4 + min(softShadows, 0)); )
                        {
                            float _2164 = ((float(_2154) + 0.5) + (0.5 * _2025)) * 0.25;
                            float _2167 = ((_2018 - 1.0) * _2164) * _2164;
                            float _2148 = 1.0 + _2167;
                            vec2 _2168 = _2145 * _2148;
                            float _2170 = ((-1.0) - _2167) * shadowTexelDepth;
                            float _2171 = _2168.x;
                            vec2 _2177 = _1997 + _2136.xy;
                            float _2151 = textureLod(shadowMap, vec3((_2177 + vec3(_2171, _2168.y, _2170).xy) * shadowSpace, _2136.z + min(_2170, 0.0)), 0.0);
                            float _2186 = (-_2147) * shadowTexelDepth;
                            _2147 = _2148;
                            _2150 = _2151;
                            _2152 *= (1.0 - clamp(_2151 - textureLod(shadowMap, vec3((_2177 + vec3(_2171, _2168.y, _2186).xy) * shadowSpace, _2136.z + min(_2186, 0.0)), 0.0), 0.0, 1.0));
                            _2154++;
                            continue;
                        }
                        _2101 = _2100 + (_2152 * _2150);
                    }
                    _2202 = _2100 * 0.125;
                    break;
                } while(false);
                _2203 = _2202;
            }
            else
            {
                vec3 _1867 = vec3(_1700.xy * shadowAreas[_1797].x, _1813);
                vec3 _1872 = vec3(_1701.xy * shadowAreas[_1797].x, _1815);
                float _1882 = shadowTexel * 0.75;
                vec2 _1885 = vec3(((_1722 * shadowAreas[_1797].x) + vec2(0.5)) + shadowAreas[_1797].yz, _1699.z).xy + (_1846 * shadowTexel);
                float _1886 = _1699.z - ((shadowTexelDepth / shadowAreas[_1797].x) * (1.0 + (2.5 * _1831)));
                vec2 _1894 = abs(_1867.xy) + abs(_1872.xy);
                float _1898 = max(max(_1894.x, _1894.y), 1.0000000116860974230803549289703e-07);
                float _1901 = min(1.0, (10.0 * shadowTexel) / _1898);
                float _1902 = 0.560000002384185791015625 * _1901;
                vec3 _1903 = _1867 * _1902;
                float _1904 = 0.189999997615814208984375 * _1901;
                vec3 _1905 = _1867 * _1904;
                vec3 _1906 = _1872 * _1902;
                vec3 _1907 = _1872 * _1904;
                float _1909 = shadowTexel * (-0.75);
                vec3 _1911 = (_1905 + _1906) + vec3(_1909, _1909, 0.0);
                vec2 _1915 = vec2(float(_1797 - 2 * (_1797 / 2)), float(_1797 / 2)) + vec3(_1885, _1886).xy;
                vec3 _1928 = (_1903 - _1907) + vec3(_1882, _1909, 0.0);
                vec3 _1942 = (_1907 - _1903) + vec3(_1909, _1882, 0.0);
                vec3 _1956 = (vec3(_1882, _1882, 0.0) - _1905) - _1906;
                float _1969 = 2.5 * shadowTexel;
                _2203 = clamp(((((((textureLod(shadowMap, vec3((_1915 + _1911.xy) * shadowSpace, _1886 + min(_1911.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1915 + _1928.xy) * shadowSpace, _1886 + min(_1928.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1915 + _1942.xy) * shadowSpace, _1886 + min(_1942.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1915 + _1956.xy) * shadowSpace, _1886 + min(_1956.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1969 / clamp(1.5 * _1898, shadowTexel * 0.3125, _1969), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _2207 = clamp(((_1796 - _1718) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _2348;
            if (_2207 > 0.0)
            {
                int _2211 = _1797 + 1;
                float _2346;
                if (_2211 < shadowCount)
                {
                    vec3 _2232 = vec3(_1700.xy * shadowAreas[_2211].x, _1813);
                    vec3 _2237 = vec3(_1701.xy * shadowAreas[_2211].x, _1815);
                    float _2247 = shadowTexel * 0.75;
                    vec2 _2250 = vec3(((_1722 * shadowAreas[_2211].x) + vec2(0.5)) + shadowAreas[_2211].yz, _1699.z).xy + (_1846 * shadowTexel);
                    float _2251 = _1699.z - ((shadowTexelDepth / shadowAreas[_2211].x) * (1.0 + (2.5 * _1831)));
                    vec2 _2259 = abs(_2232.xy) + abs(_2237.xy);
                    float _2263 = max(max(_2259.x, _2259.y), 1.0000000116860974230803549289703e-07);
                    float _2266 = min(1.0, (10.0 * shadowTexel) / _2263);
                    float _2267 = 0.560000002384185791015625 * _2266;
                    vec3 _2268 = _2232 * _2267;
                    float _2269 = 0.189999997615814208984375 * _2266;
                    vec3 _2270 = _2232 * _2269;
                    vec3 _2271 = _2237 * _2267;
                    vec3 _2272 = _2237 * _2269;
                    float _2274 = shadowTexel * (-0.75);
                    vec3 _2276 = (_2270 + _2271) + vec3(_2274, _2274, 0.0);
                    vec2 _2280 = vec2(float(_2211 - 2 * (_2211 / 2)), float(_2211 / 2)) + vec3(_2250, _2251).xy;
                    vec3 _2293 = (_2268 - _2272) + vec3(_2247, _2274, 0.0);
                    vec3 _2307 = (_2272 - _2268) + vec3(_2274, _2247, 0.0);
                    vec3 _2321 = (vec3(_2247, _2247, 0.0) - _2270) - _2271;
                    float _2334 = 2.5 * shadowTexel;
                    _2346 = clamp(((((((textureLod(shadowMap, vec3((_2280 + _2276.xy) * shadowSpace, _2251 + min(_2276.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_2280 + _2293.xy) * shadowSpace, _2251 + min(_2293.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2280 + _2307.xy) * shadowSpace, _2251 + min(_2307.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_2280 + _2321.xy) * shadowSpace, _2251 + min(_2321.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2334 / clamp(1.5 * _2263, shadowTexel * 0.3125, _2334), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _2346 = 1.0;
                }
                _2348 = mix(_2203, _2346, _2207);
            }
            else
            {
                _2348 = _2203;
            }
            _2350 = 1.0 - _2348;
            break;
        } while(false);
        float _2351 = 1.0 - _2350;
        float _2392;
        if (softShadows != 0)
        {
            float _2368 = (0.02999999932944774627685546875 * _514) + 0.0199999995529651641845703125;
            bool _2371 = abs(dFdx(_514)) < _2368;
            float _2376 = float(abs(dFdy(_514)) < _2368);
            float _2387 = 2.0;
            float _2388 = 1.0;
            _2392 = ((_2351 + (float(_2371) * (_2351 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_2351))))) + (_2376 * (_2351 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_2351))))) / ((_2371 ? 2.0 : 1.0) + _2376);
        }
        else
        {
            _2392 = _2351;
        }
        bool _2433;
        if (_895)
        {
            bool _2401;
            if (_1703 != 0)
            {
                _2401 = shadowCount == 0;
            }
            else
            {
                _2401 = true;
            }
            bool _2407;
            if (!_2401)
            {
                _2407 = _1699.z > 1.0;
            }
            else
            {
                _2407 = true;
            }
            bool _2432;
            if (!_2407)
            {
                int _2413 = shadowCount - 1;
                vec2 _2422 = abs(((_1699.xy - vec2(0.5)) * shadowAreas[_2413].x) + shadowAreas[_2413].yz);
                _2432 = (max(_2422.x, _2422.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
            }
            else
            {
                _2432 = true;
            }
            _2433 = _2432;
        }
        else
        {
            _2433 = false;
        }
        float _2555;
        if (_2433)
        {
            float _2439 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2441;
            _2441 = 1.0;
            float _2442;
            int _2444 = 0;
            for (;;)
            {
                bool _2452;
                if (_2444 < 16)
                {
                    _2452 = _2444 < capsuleCount;
                }
                else
                {
                    _2452 = false;
                }
                if (_2452)
                {
                    vec3 _2457 = capsuleBodies[_2444].xyz - pass_TEXCOORD0;
                    vec3 _2461 = _2457 - (_575 * clamp(dot(_2457, _575), 0.0, 10000.0));
                    if (dot(_2461, _2461) > (capsuleParts[_2444].z * capsuleParts[_2444].z))
                    {
                        _2442 = _2441;
                        int _2445 = _2444 + 1;
                        _2441 = _2442;
                        _2444 = _2445;
                        continue;
                    }
                    int _2471 = int(capsuleParts[_2444].x);
                    int _2474 = int(capsuleParts[_2444].y);
                    float _2476;
                    _2476 = _2441;
                    float _2477;
                    int _2479 = _2471;
                    for (;;)
                    {
                        bool _2488;
                        if (_2479 < (_2471 + _2474))
                        {
                            _2488 = _2479 < 96;
                        }
                        else
                        {
                            _2488 = false;
                        }
                        if (_2488)
                        {
                            float _2553;
                            do
                            {
                                vec3 _2496 = capsuleFrom[_2479].xyz - pass_TEXCOORD0;
                                vec3 _2500 = capsuleTo[_2479].xyz - capsuleFrom[_2479].xyz;
                                float _2502 = max(dot(_2500, _2500), 9.9999999392252902907785028219223e-09);
                                float _2503 = dot(_575, _2500);
                                float _2505 = dot(_2500, _2496);
                                float _2507 = _2502 - (_2503 * _2503);
                                vec3 _2512 = _2496 + (_2500 * clamp((-_2505) / _2502, 0.0, 1.0));
                                if (dot(_2512, _2512) < ((2.25 * capsuleFrom[_2479].w) * capsuleFrom[_2479].w))
                                {
                                    _2553 = 1.0;
                                    break;
                                }
                                float _2528;
                                if (_2507 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2528 = clamp(((dot(_575, _2496) * _2502) - (_2503 * _2505)) / _2507, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2528 = 0.0;
                                }
                                vec3 _2534 = _2496 + (_2500 * clamp(((_2503 * _2528) - _2505) / _2502, 0.0, 1.0));
                                float _2536 = clamp(dot(_575, _2534), 0.0, 10000.0);
                                float _2537 = max(_2536, capsuleFrom[_2479].w);
                                float _2541 = length(_2534 - (_575 * _2536)) / _2537;
                                float _2542 = capsuleFrom[_2479].w / _2537;
                                _2553 = 1.0 - clamp((min(_2541 + _2542, _2439) - max(_2541 - _2542, -_2439)) / (2.0 * _2439), 0.0, 1.0);
                                break;
                            } while(false);
                            _2477 = _2476 * _2553;
                            _2476 = _2477;
                            _2479++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2442 = _2476;
                    int _2445 = _2444 + 1;
                    _2441 = _2442;
                    _2444 = _2445;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2555 = _2392 * _2441;
        }
        else
        {
            _2555 = _2392;
        }
        float _2600;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2600 = 1.0;
                break;
            }
            vec2 _2577 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2579 = abs(_2577 - vec2(0.5));
            _2600 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2577, 0.0).x, clamp((0.5 - max(_2579.x, _2579.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _2603 = dot(_436, _575);
        float _2604 = clamp(_2603, 0.0, 1.0);
        vec3 _2606 = normalize(_575 + _350);
        float _2608 = clamp(dot(_436, _2606), 0.0, 1.0);
        float _2611 = _499 * _499;
        float _2612 = _2611 * _2611;
        float _2616 = (((_2608 * _2612) - _2608) * _2608) + 1.0;
        float _2618 = _2611 / clamp(_2611, 0.0, 1.0);
        float _2624 = 1.0 - _2612;
        _2657 = _1684 + ((_811 * (_2555 * _2600)) * (((sunColor * _2604) * (_501 + ((_814 + ((vec3(_1479) - _814) * pow(1.0 - clamp(dot(_350, _2606), 0.0, 1.0), 5.0))) * min((((_2612 / (_2616 * _2616)) * _2618) * _2618) * (0.5 / max((_2604 * sqrt(((_510 * _510) * _2624) + _2612)) + (_510 * sqrt(((_2604 * _2604) * _2624) + _2612)), 9.9999997473787516355514526367188e-05)), 64.0)))) + ((sunColor * _501) * (surfaceGlow.w * clamp(-_2603, 0.0, 1.0)))));
    }
    else
    {
        _2657 = _1684;
    }
    vec3 _2659;
    _2659 = _2657;
    vec3 _2660;
    int _2662 = 0;
    for (;;)
    {
        bool _2672;
        if (_2662 < 32)
        {
            _2672 = _2662 < lightCount;
        }
        else
        {
            _2672 = false;
        }
        if (_2672)
        {
            int _2684 = int(lightColor[_2662].w);
            int _2685 = _2684 & 3;
            int _2688 = ((_2684 >> 2) & 15) - 1;
            bvec3 _2699 = bvec3((_2684 & 64) != 0);
            vec3 _2700 = vec3(_2699.x ? vec3(0.0).x : _501.x, _2699.y ? vec3(0.0).y : _501.y, _2699.z ? vec3(0.0).z : _501.z);
            vec3 _3171;
            do
            {
                if (_2685 == 2)
                {
                    vec3 _2954;
                    do
                    {
                        vec3 _2708 = lightPlace[_2662].xyz - pass_TEXCOORD0;
                        float _2709 = dot(_2708, lightAim[_2662].xyz);
                        float _2711 = dot(_2708, _2708);
                        bool _2717;
                        if ((-_2709) > 0.0)
                        {
                            _2717 = _2711 > (lightPlace[_2662].w * lightPlace[_2662].w);
                        }
                        else
                        {
                            _2717 = true;
                        }
                        if (_2717)
                        {
                            _2954 = vec3(0.0);
                            break;
                        }
                        vec3 _2724 = normalize(cross(lightAim[_2662].xyz, lightSide[_2662].xyz)) * lightSide[_2662].w;
                        vec3 _2725 = lightPlace[_2662].xyz - lightSide[_2662].xyz;
                        vec3 _2728 = normalize((_2725 - _2724) - pass_TEXCOORD0);
                        vec3 _2729 = lightPlace[_2662].xyz + lightSide[_2662].xyz;
                        vec3 _2732 = normalize((_2729 - _2724) - pass_TEXCOORD0);
                        vec3 _2735 = normalize((_2729 + _2724) - pass_TEXCOORD0);
                        vec3 _2738 = normalize((_2725 + _2724) - pass_TEXCOORD0);
                        float _2740 = dot(_2728, _2732);
                        float _2741 = abs(_2740);
                        float _2749 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2741)) * _2741)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2741) * _2741));
                        float _2760;
                        if (_2740 > 0.0)
                        {
                            _2760 = _2749;
                        }
                        else
                        {
                            _2760 = (0.5 * inversesqrt(max(1.0 - (_2740 * _2740), 1.0000000116860974230803549289703e-07))) - _2749;
                        }
                        float _2763 = dot(_2732, _2735);
                        float _2764 = abs(_2763);
                        float _2772 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2764)) * _2764)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2764) * _2764));
                        float _2783;
                        if (_2763 > 0.0)
                        {
                            _2783 = _2772;
                        }
                        else
                        {
                            _2783 = (0.5 * inversesqrt(max(1.0 - (_2763 * _2763), 1.0000000116860974230803549289703e-07))) - _2772;
                        }
                        float _2787 = dot(_2735, _2738);
                        float _2788 = abs(_2787);
                        float _2796 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2788)) * _2788)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2788) * _2788));
                        float _2807;
                        if (_2787 > 0.0)
                        {
                            _2807 = _2796;
                        }
                        else
                        {
                            _2807 = (0.5 * inversesqrt(max(1.0 - (_2787 * _2787), 1.0000000116860974230803549289703e-07))) - _2796;
                        }
                        float _2811 = dot(_2738, _2728);
                        float _2812 = abs(_2811);
                        float _2820 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2812)) * _2812)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2812) * _2812));
                        float _2831;
                        if (_2811 > 0.0)
                        {
                            _2831 = _2820;
                        }
                        else
                        {
                            _2831 = (0.5 * inversesqrt(max(1.0 - (_2811 * _2811), 1.0000000116860974230803549289703e-07))) - _2820;
                        }
                        vec3 _2833 = (((cross(_2728, _2732) * _2760) + (cross(_2732, _2735) * _2783)) + (cross(_2735, _2738) * _2807)) + (cross(_2738, _2728) * _2831);
                        vec3 _2840;
                        if (dot(_2833, _2708) < 0.0)
                        {
                            _2840 = -_2833;
                        }
                        else
                        {
                            _2840 = _2833;
                        }
                        float _2841 = length(_2840);
                        float _2849 = _2711 / (lightPlace[_2662].w * lightPlace[_2662].w);
                        float _2852 = clamp(1.0 - (_2849 * _2849), 0.0, 1.0);
                        float _2855 = (4.0 * length(lightSide[_2662].xyz)) * lightSide[_2662].w;
                        float _2862 = dot(_1027, lightAim[_2662].xyz);
                        float _2869;
                        if (_2862 < (-0.001000000047497451305389404296875))
                        {
                            _2869 = _2709 / _2862;
                        }
                        else
                        {
                            _2869 = sqrt(_2711);
                        }
                        vec3 _2872 = (pass_TEXCOORD0 + (_1027 * _2869)) - lightPlace[_2662].xyz;
                        vec3 _2887 = ((lightPlace[_2662].xyz + (lightSide[_2662].xyz * clamp(dot(_2872, lightSide[_2662].xyz) / max(dot(lightSide[_2662].xyz, lightSide[_2662].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_2724 * clamp(dot(_2872, _2724) / max(dot(_2724, _2724), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _2889 = max(length(_2887), 0.001000000047497451305389404296875);
                        vec3 _2891 = vec3(_2889);
                        vec3 _2899 = _2887 / _2891;
                        float _2906 = clamp(dot(_436, _2899), 0.0, 1.0);
                        vec3 _2908 = normalize(_2899 + _350);
                        float _2910 = clamp(dot(_436, _2908), 0.0, 1.0);
                        float _2913 = _499 * _499;
                        float _2914 = _2913 * _2913;
                        float _2918 = (((_2910 * _2914) - _2910) * _2910) + 1.0;
                        float _2921 = _2913 / clamp(_2913 + clamp((sqrt(_2855) * 0.25) / _2889, 0.0, 1.0), 0.0, 1.0);
                        float _2927 = 1.0 - _2914;
                        vec3 _2952 = (((((_2700 * lightColor[_2662].xyz) * max(((_2841 * _2841) + dot(_436, _2840)) / (_2841 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_2855, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_2662].xyz * clamp(dot((-_2887) / _2891, lightAim[_2662].xyz), 0.0, 1.0)) / vec3(max(_2889 * _2889, 0.00999999977648258209228515625))) * _2906) * ((_814 + ((vec3(_1479) - _814) * pow(1.0 - clamp(dot(_350, _2908), 0.0, 1.0), 5.0))) * min((((_2914 / (_2918 * _2918)) * _2921) * _2921) * (0.5 / max((_2906 * sqrt(((_510 * _510) * _2927) + _2914)) + (_510 * sqrt(((_2906 * _2906) * _2927) + _2914)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _2852;
                        _2954 = _2952 * _2852;
                        break;
                    } while(false);
                    _3171 = _2954;
                    break;
                }
                vec3 _2955 = lightPlace[_2662].xyz - pass_TEXCOORD0;
                float _2956 = dot(_2955, _2955);
                bool _2957 = _2685 == 3;
                float _2964;
                if (_2957)
                {
                    _2964 = max(length(lightSide[_2662].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _2964 = 0.0;
                }
                float _2965 = lightPlace[_2662].w + _2964;
                if (_2956 > (_2965 * _2965))
                {
                    _3171 = vec3(0.0);
                    break;
                }
                vec3 _3016;
                float _3017;
                vec3 _3018;
                if (_2957)
                {
                    vec3 _2974 = lightSide[_2662].xyz / vec3(_2964);
                    float _2975 = dot(_2955, _2974);
                    float _2982 = max(sqrt(max(_2956 - (_2975 * _2975), 0.0)), max(lightAim[_2662].w, 0.0500000007450580596923828125));
                    vec3 _2986 = lightPlace[_2662].xyz + (_2974 * clamp(-_2975, -_2964, _2964));
                    vec3 _2987 = _2986 - pass_TEXCOORD0;
                    float _3003 = dot(lightSide[_2662].xyz, _1027);
                    _3016 = lightPlace[_2662].xyz + (lightSide[_2662].xyz * clamp(((dot(_1027, _2955) * _3003) - dot(_2955, lightSide[_2662].xyz)) / max(dot(lightSide[_2662].xyz, lightSide[_2662].xyz) - (_3003 * _3003), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _3017 = ((atan((_2964 + _2975) / _2982) + atan((_2964 - _2975) / _2982)) / ((2.0 * _2964) * _2982)) * max(dot(_2987, _2987), max(lightAim[_2662].w * lightAim[_2662].w, 0.00999999977648258209228515625));
                    _3018 = _2986;
                }
                else
                {
                    _3016 = lightPlace[_2662].xyz;
                    _3017 = 1.0;
                    _3018 = lightPlace[_2662].xyz;
                }
                vec3 _3019 = _3018 - pass_TEXCOORD0;
                float _3020 = dot(_3019, _3019);
                float _3022 = _3020 / (lightPlace[_2662].w * lightPlace[_2662].w);
                float _3025 = clamp(1.0 - (_3022 * _3022), 0.0, 1.0);
                vec3 _3032 = (lightColor[_2662].xyz * ((_3025 * _3025) / max(_3020, max(lightAim[_2662].w * lightAim[_2662].w, 0.00999999977648258209228515625)))) * _3017;
                vec3 _3035 = _3019 * inversesqrt(max(_3020, 9.9999999747524270787835121154785e-07));
                vec3 _3048;
                if (_2685 == 1)
                {
                    float _3045 = clamp((dot(-_3035, lightAim[_2662].xyz) - lightSide[_2662].x) * lightSide[_2662].y, 0.0, 1.0);
                    _3048 = _3032 * (_3045 * _3045);
                }
                else
                {
                    _3048 = _3032;
                }
                bool _3053;
                if (lightAim[_2662].w <= 0.0)
                {
                    _3053 = _2685 != 3;
                }
                else
                {
                    _3053 = false;
                }
                if (_3053)
                {
                    float _3057 = clamp(dot(_436, _3035), 0.0, 1.0);
                    vec3 _3059 = normalize(_3035 + _350);
                    float _3061 = clamp(dot(_436, _3059), 0.0, 1.0);
                    float _3064 = _499 * _499;
                    float _3065 = _3064 * _3064;
                    float _3069 = (((_3061 * _3065) - _3061) * _3061) + 1.0;
                    float _3071 = _3064 / clamp(_3064, 0.0, 1.0);
                    float _3077 = 1.0 - _3065;
                    _3171 = (_3048 * _3057) * (_2700 + ((_814 + ((vec3(_1479) - _814) * pow(1.0 - clamp(dot(_350, _3059), 0.0, 1.0), 5.0))) * min((((_3065 / (_3069 * _3069)) * _3071) * _3071) * (0.5 / max((_3057 * sqrt(((_510 * _510) * _3077) + _3065)) + (_510 * sqrt(((_3057 * _3057) * _3077) + _3065)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _3102 = _3016 - pass_TEXCOORD0;
                vec3 _3105 = (_1027 * dot(_3102, _1027)) - _3102;
                vec3 _3112 = _3102 + (_3105 * clamp(lightAim[_2662].w * inversesqrt(max(dot(_3105, _3105), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _3114 = max(length(_3112), 0.001000000047497451305389404296875);
                vec3 _3120 = _3112 / vec3(_3114);
                float _3125 = clamp(dot(_436, _3120), 0.0, 1.0);
                vec3 _3127 = normalize(_3120 + _350);
                float _3129 = clamp(dot(_436, _3127), 0.0, 1.0);
                float _3132 = _499 * _499;
                float _3133 = _3132 * _3132;
                float _3137 = (((_3129 * _3133) - _3129) * _3129) + 1.0;
                float _3140 = _3132 / clamp(_3132 + clamp((lightAim[_2662].w * 0.5) / _3114, 0.0, 1.0), 0.0, 1.0);
                float _3146 = 1.0 - _3133;
                _3171 = ((_3048 * clamp(dot(_436, _3035), 0.0, 1.0)) * _2700) + ((_3048 * _3125) * ((_814 + ((vec3(_1479) - _814) * pow(1.0 - clamp(dot(_350, _3127), 0.0, 1.0), 5.0))) * min((((_3133 / (_3137 * _3137)) * _3140) * _3140) * (0.5 / max((_3125 * sqrt(((_510 * _510) * _3146) + _3133)) + (_510 * sqrt(((_3125 * _3125) * _3146) + _3133)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _3178;
            if (_2688 >= 0)
            {
                _3178 = any(greaterThan(_3171, _2659 * 0.00999999977648258209228515625));
            }
            else
            {
                _3178 = false;
            }
            vec3 _3493;
            if (_3178)
            {
                float _3491;
                do
                {
                    vec3 _3318 = pass_TEXCOORD0 - lightPlace[_2662].xyz;
                    float _3327 = ((2.0 * lightShadowPlace[_2688].w) * length(_3318)) / (lightShadowPlace[_2688].z / lightShadowTexel);
                    vec3 _3337 = _3318 + ((_436 * _3327) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_436, -normalize(_3318)), 0.0, 1.0)))));
                    bool _3343;
                    if (_2685 != 0)
                    {
                        _3343 = _2685 == 3;
                    }
                    else
                    {
                        _3343 = true;
                    }
                    vec3 _3421;
                    vec2 _3422;
                    if (_3343)
                    {
                        int _3412;
                        vec3 _3413;
                        do
                        {
                            vec3 _3361 = abs(_3337);
                            float _3362 = _3361.x;
                            float _3363 = _3361.y;
                            bool _3369;
                            if (_3362 >= _3363)
                            {
                                _3369 = _3362 >= _3361.z;
                            }
                            else
                            {
                                _3369 = false;
                            }
                            if (_3369)
                            {
                                bool _3373 = _3337.x > 0.0;
                                float _3381;
                                if (_3373)
                                {
                                    _3381 = _3337.z;
                                }
                                else
                                {
                                    _3381 = -_3337.z;
                                }
                                _3412 = _3373 ? 0 : 1;
                                _3413 = vec3(_3381, _3337.y, _3362);
                                break;
                            }
                            float _3384 = _3361.z;
                            if (_3363 >= _3384)
                            {
                                bool _3389 = _3337.y > 0.0;
                                float _3397;
                                if (_3389)
                                {
                                    _3397 = _3337.x;
                                }
                                else
                                {
                                    _3397 = -_3337.x;
                                }
                                _3412 = _3389 ? 2 : 3;
                                _3413 = vec3(_3397, _3337.z, _3363);
                                break;
                            }
                            bool _3401 = _3337.z > 0.0;
                            float _3409;
                            if (_3401)
                            {
                                _3409 = -_3337.x;
                            }
                            else
                            {
                                _3409 = _3337.x;
                            }
                            _3412 = _3401 ? 4 : 5;
                            _3413 = vec3(_3409, _3337.y, _3384);
                            break;
                        } while(false);
                        _3421 = _3413;
                        _3422 = lightShadowPlace[_2688].xy + (vec2(float(_3412 - 3 * (_3412 / 3)), float(_3412 / 3)) * lightShadowPlace[_2688].z);
                    }
                    else
                    {
                        bvec3 _3350 = bvec3(abs(lightAim[_2662].y) > 0.9900000095367431640625);
                        vec3 _3353 = normalize(cross(lightAim[_2662].xyz, vec3(_3350.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3350.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3350.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3421 = vec3(dot(_3337, _3353), dot(_3337, cross(_3353, lightAim[_2662].xyz)), dot(_3337, lightAim[_2662].xyz));
                        _3422 = lightShadowPlace[_2688].xy;
                    }
                    if (_3421.z <= 0.0500000007450580596923828125)
                    {
                        _3491 = 1.0;
                        break;
                    }
                    vec2 _3432 = ((_3421.xy / vec2(_3421.z * lightShadowPlace[_2688].w)) * 0.5) + vec2(0.5);
                    bool _3440;
                    if (!any(lessThan(_3432, vec2(0.0))))
                    {
                        _3440 = any(greaterThan(_3432, vec2(1.0)));
                    }
                    else
                    {
                        _3440 = true;
                    }
                    if (_3440)
                    {
                        _3491 = 1.0;
                        break;
                    }
                    float _3450 = (lightPlace[_2662].w / (lightPlace[_2662].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3421.z - (_3327 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3451 = vec2(lightShadowTexel);
                    vec2 _3452 = _3422 + _3451;
                    vec2 _3455 = (_3422 + vec2(lightShadowPlace[_2688].z)) - _3451;
                    vec2 _3457 = _3422 + (_3432 * lightShadowPlace[_2688].z);
                    float _3458 = lightShadowTexel * 1.7000000476837158203125;
                    float _3466;
                    _3466 = textureLod(lightShadowMap, vec3(clamp(_3457, _3452, _3455), _3450), 0.0) * 1.5;
                    for (int _3469 = 0; _3469 < 8; )
                    {
                        float _3475 = (float(_3469) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3466 += textureLod(lightShadowMap, vec3(clamp(_3457 + ((vec2(cos(_3475), sin(_3475)) * (((_3469 - 2 * (_3469 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3458), _3452, _3455), _3450), 0.0);
                        _3469++;
                        continue;
                    }
                    _3491 = _3466 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _3493 = _3171 * _3491;
            }
            else
            {
                bool _3187;
                if ((_2684 >= 128) ? _895 : false)
                {
                    _3187 = any(greaterThan(_3171, vec3(0.0)));
                }
                else
                {
                    _3187 = false;
                }
                vec3 _3313;
                if (_3187)
                {
                    vec3 _3190 = lightPlace[_2662].xyz - pass_TEXCOORD0;
                    float _3192 = max(length(_3190), 0.001000000047497451305389404296875);
                    vec3 _3194 = _3190 / vec3(_3192);
                    float _3197 = max(max(lightAim[_2662].w, 0.0199999995529651641845703125) / _3192, 0.00200000009499490261077880859375);
                    float _3199;
                    _3199 = 1.0;
                    float _3200;
                    int _3202 = 0;
                    for (;;)
                    {
                        bool _3210;
                        if (_3202 < 16)
                        {
                            _3210 = _3202 < capsuleCount;
                        }
                        else
                        {
                            _3210 = false;
                        }
                        if (_3210)
                        {
                            vec3 _3215 = capsuleBodies[_3202].xyz - pass_TEXCOORD0;
                            vec3 _3219 = _3215 - (_3194 * clamp(dot(_3215, _3194), 0.0, _3192));
                            if (dot(_3219, _3219) > (capsuleParts[_3202].z * capsuleParts[_3202].z))
                            {
                                _3200 = _3199;
                                int _3203 = _3202 + 1;
                                _3199 = _3200;
                                _3202 = _3203;
                                continue;
                            }
                            int _3229 = int(capsuleParts[_3202].x);
                            int _3232 = int(capsuleParts[_3202].y);
                            float _3234;
                            _3234 = _3199;
                            float _3235;
                            int _3237 = _3229;
                            for (;;)
                            {
                                bool _3246;
                                if (_3237 < (_3229 + _3232))
                                {
                                    _3246 = _3237 < 96;
                                }
                                else
                                {
                                    _3246 = false;
                                }
                                if (_3246)
                                {
                                    float _3311;
                                    do
                                    {
                                        vec3 _3254 = capsuleFrom[_3237].xyz - pass_TEXCOORD0;
                                        vec3 _3258 = capsuleTo[_3237].xyz - capsuleFrom[_3237].xyz;
                                        float _3260 = max(dot(_3258, _3258), 9.9999999392252902907785028219223e-09);
                                        float _3261 = dot(_3194, _3258);
                                        float _3263 = dot(_3258, _3254);
                                        float _3265 = _3260 - (_3261 * _3261);
                                        vec3 _3270 = _3254 + (_3258 * clamp((-_3263) / _3260, 0.0, 1.0));
                                        if (dot(_3270, _3270) < ((2.25 * capsuleFrom[_3237].w) * capsuleFrom[_3237].w))
                                        {
                                            _3311 = 1.0;
                                            break;
                                        }
                                        float _3286;
                                        if (_3265 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _3286 = clamp(((dot(_3194, _3254) * _3260) - (_3261 * _3263)) / _3265, 0.0, _3192);
                                        }
                                        else
                                        {
                                            _3286 = 0.0;
                                        }
                                        vec3 _3292 = _3254 + (_3258 * clamp(((_3261 * _3286) - _3263) / _3260, 0.0, 1.0));
                                        float _3294 = clamp(dot(_3194, _3292), 0.0, _3192);
                                        float _3295 = max(_3294, capsuleFrom[_3237].w);
                                        float _3299 = length(_3292 - (_3194 * _3294)) / _3295;
                                        float _3300 = capsuleFrom[_3237].w / _3295;
                                        _3311 = 1.0 - clamp((min(_3299 + _3300, _3197) - max(_3299 - _3300, -_3197)) / (2.0 * _3197), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _3235 = _3234 * _3311;
                                    _3234 = _3235;
                                    _3237++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _3200 = _3234;
                            int _3203 = _3202 + 1;
                            _3199 = _3200;
                            _3202 = _3203;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _3313 = _3171 * _3199;
                }
                else
                {
                    _3313 = _3171;
                }
                _3493 = _3313;
            }
            _2660 = _2659 + _3493;
            _2659 = _2660;
            _2662++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _3512;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _3505 = texture(texture5, pass_TEXCOORD1).xyz;
        _3512 = surfaceGlow.xyz * (_3505 * ((_3505 * ((_3505 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _3512 = surfaceGlow.xyz;
    }
    vec3 _3516 = (_2659 + _3512) * exposure;
    vec3 _3588;
    do
    {
        if (airHides.y <= 0.0)
        {
            _3588 = _3516;
            break;
        }
        float _3525 = max(length(_511), 0.001000000047497451305389404296875);
        float _3527 = dot(_511, sunDirection) / _3525;
        float _3530 = airAhead * airAhead;
        float _3536 = inversesqrt(max((1.0 + _3530) - ((2.0 * airAhead) * _3527), 9.9999997473787516355514526367188e-05));
        float _3565 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _3568 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _3569 = _3568 - _3565;
        float _3583;
        if (abs(_3569) > 0.001000000047497451305389404296875)
        {
            _3583 = (exp(-_3565) - exp(-_3568)) / _3569;
        }
        else
        {
            _3583 = exp(-_3565);
        }
        _3588 = mix(((airEven * (1.0 + (_3527 * _3527))) + (airForward * ((((1.0 - _3530) * _3536) * _3536) * _3536))) + airAround, _3516, exp((-airHides) * (_3525 * _3583)));
        break;
    } while(false);
    vec3 _3626;
    if (isUnbounded != 0)
    {
        _3626 = _3588;
    }
    else
    {
        vec3 _3625;
        do
        {
            float _3601 = max(_3588.x, max(_3588.y, _3588.z));
            if (_3601 < 0.7599999904632568359375)
            {
                _3625 = _3588;
                break;
            }
            float _3607 = 1.0 - (0.0576000027358531951904296875 / (_3601 + (-0.519999980926513671875)));
            _3625 = mix(mix(vec3(_3607), (_3588 * _3607) / vec3(_3601), vec3(1.0 / ((0.1500000059604644775390625 * (_3601 - _3607)) + 1.0))), mix(_3588, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3588, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3588)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3626 = _3625;
    }
    bool _3631;
    vec3 _3649;
    do
    {
        _3631 = mistAhead.w <= 0.0;
        if (_3631)
        {
            _3649 = viewPos;
            break;
        }
        vec3 _3636 = pass_TEXCOORD0 - mistEye;
        _3649 = mistEye + (_3636 * min(1.0 / max(dot(_3636, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _3721;
    do
    {
        if (fogThickness <= 0.0)
        {
            _3721 = _3626;
            break;
        }
        vec3 _3657 = pass_TEXCOORD0 - _3649;
        float _3662 = sqrt(dot(_3657, _3657) * dot(sunDirection.xz, sunDirection.xz));
        float _3671;
        if (_3662 > 9.9999997473787516355514526367188e-05)
        {
            _3671 = clamp(dot(_3657.xz, sunDirection.xz) / _3662, 0.0, 1.0);
        }
        else
        {
            _3671 = 0.0;
        }
        float _3698 = max((_3649.y - fogFloor) * fogThinning, -4.0);
        float _3701 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _3702 = _3701 - _3698;
        float _3716;
        if (abs(_3702) > 0.001000000047497451305389404296875)
        {
            _3716 = (exp(-_3698) - exp(-_3701)) / _3702;
        }
        else
        {
            _3716 = exp(-_3698);
        }
        _3721 = mix(mix(fogColor, fogSunColor, vec3(_3671)) + (fogGlow * pow(clamp(dot(normalize(_3657), sunDirection), 0.0, 1.0), 12.0)), _3626, vec3(exp(((-fogThickness) * length(_3657)) * _3716)));
        break;
    } while(false);
    vec3 _3855;
    do
    {
        if (_3631)
        {
            _3855 = _3721;
            break;
        }
        vec3 _3728 = pass_TEXCOORD0 - mistEye;
        float _3732 = dot(_3728, mistAhead.xyz);
        vec2 _3746 = vec2(0.5) + ((vec2(dot(_3728, mistAcross.xyz), dot(_3728, mistUpward.xyz)) * 0.5) / vec2(max(_3732, 9.9999997473787516355514526367188e-05)));
        float _3754 = sqrt(clamp(_3732 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _3757 = floor(_3754 + (-0.5));
        float _3758 = (_3754 - 1.0) - _3757;
        float _3759 = _3757 - 1.0;
        vec4 _3784;
        do
        {
            if (_3759 < 0.0)
            {
                _3784 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3774 = mistTile.xy * 0.5;
            _3784 = textureLod(mistMap, (vec2(_3759 - mistTile.z * trunc(_3759 / mistTile.z), floor(_3759 / mistTile.z)) + clamp(_3746, _3774, vec2(1.0) - _3774)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3785 = 0.5 - _3758;
        float _3791 = min(_3757 + 1.0, mistUpward.w - 1.0);
        vec4 _3816;
        do
        {
            if (_3791 < 0.0)
            {
                _3816 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3806 = mistTile.xy * 0.5;
            _3816 = textureLod(mistMap, (vec2(_3791 - mistTile.z * trunc(_3791 / mistTile.z), floor(_3791 / mistTile.z)) + clamp(_3746, _3806, vec2(1.0) - _3806)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3817 = 0.5 + _3758;
        vec4 _3845;
        do
        {
            if (_3757 < 0.0)
            {
                _3845 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3835 = mistTile.xy * 0.5;
            _3845 = textureLod(mistMap, (vec2(_3757 - mistTile.z * trunc(_3757 / mistTile.z), floor(_3757 / mistTile.z)) + clamp(_3746, _3835, vec2(1.0) - _3835)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _3850 = ((_3784 * ((0.5 * _3785) * _3785)) + (_3845 * (0.75 - (_3758 * _3758)))) + (_3816 * ((0.5 * _3817) * _3817));
        _3855 = (_3721 * _3850.w) + _3850.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_3855, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _330);
}
