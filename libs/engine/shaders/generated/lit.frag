// Made from lit.frag.hlsl by tools/build_shaders.py; edit that file instead. 403ddde254c97c58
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
    vec4 _290 = texture(texture0, pass_TEXCOORD1);
    vec4 _295 = (_290 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _296 = _295.w;
    if (_296 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _302 = _295.xyz;
    vec3 _307 = _302 * ((_302 * ((_302 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _312 = normalize(pass_TEXCOORD3);
    vec3 _316 = normalize(viewPos - pass_TEXCOORD0);
    float _329;
    if ((surfaceMaps & 1) != 0)
    {
        _329 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _329 = surfaceNumbers.x;
    }
    float _340;
    if ((surfaceMaps & 4) != 0)
    {
        _340 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _340 = surfaceNumbers.y;
    }
    float _350;
    if ((surfaceMaps & 8) != 0)
    {
        _350 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _350 = 1.0;
    }
    vec3 _402;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _365 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec2 _366 = dFdx(pass_TEXCOORD1);
        vec2 _367 = dFdy(pass_TEXCOORD1);
        vec3 _368 = dFdx(pass_TEXCOORD0);
        vec3 _370 = cross(dFdy(pass_TEXCOORD0), _312);
        vec3 _371 = cross(_312, _368);
        vec3 _376 = (_370 * _366.x) + (_371 * _367.x);
        vec3 _381 = (_370 * _366.y) + (_371 * _367.y);
        float _390 = inversesqrt(max(max(dot(_376, _376), dot(_381, _381)), 9.9999996826552253889678874634872e-21)) * ((dot(_368, _370) < 0.0) ? (-1.0) : 1.0);
        _402 = normalize((((_376 * _390) * _365.x) - ((_381 * _390) * _365.y)) + (_312 * _365.z));
    }
    else
    {
        _402 = _312;
    }
    float _403 = clamp(_340, 0.07999999821186065673828125, 1.0);
    vec3 _404 = dFdx(_402);
    vec3 _405 = dFdy(_402);
    float _410 = _403 * _403;
    float _416 = sqrt(sqrt(clamp((_410 * _410) + min(0.25 * (dot(_404, _404) + dot(_405, _405)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _418 = _307 * (1.0 - _329);
    vec3 _425 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _307, vec3(_329));
    float _427 = max(dot(_402, _316), 0.001000000047497451305389404296875);
    vec3 _428 = pass_TEXCOORD0 - viewPos;
    float _431 = dot(_428, viewForward);
    float _489;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _489 = 1.0;
            break;
        }
        vec2 _446 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _447 = floor(_446);
        vec2 _448 = _446 - _447;
        float _450;
        float _453;
        _450 = 0.0;
        _453 = 0.0;
        for (int _455 = 0; _455 < 4; )
        {
            vec2 _463 = vec2(float(_455 - 2 * (_455 / 2)), float(_455 / 2));
            vec4 _472 = textureLod(nookMap, ((_447 + _463) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _474 = mix(vec2(1.0) - _448, _448, _463);
            float _485 = ((_474.x * _474.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_472.y - _431) / max(_431, 0.100000001490116119384765625)));
            _450 += _485;
            _453 += (_472.x * _485);
            _455++;
            continue;
        }
        _489 = _453 / _450;
        break;
    } while(false);
    bool _491 = (surfaceMaps & 32) != 0;
    float _496;
    if (_491)
    {
        _496 = mix(1.0, _489, 0.5);
    }
    else
    {
        _496 = _489;
    }
    float _497 = min(_350, _496);
    vec3 _498 = _402 * _402;
    bool _500 = _402.x < 0.0;
    float _504 = _498.x;
    bool _507 = _402.y < 0.0;
    float _511 = _498.y;
    bool _515 = _402.z < 0.0;
    float _519 = _498.z;
    vec3 _522 = (((ambientCube[int(_500)] * _504) + (ambientCube[_507 ? 3 : 2] * _511)) + (ambientCube[_515 ? 5 : 4] * _519)).xyz;
    vec3 _563;
    if (_491)
    {
        vec3 _529 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _530 = _312 * _312;
        _563 = ((_529 * _529) * bakedRange) * clamp(_522 / max((((ambientCube[int(_312.x < 0.0)] * _530.x) + (ambientCube[(_312.y < 0.0) ? 3 : 2] * _530.y)) + (ambientCube[(_312.z < 0.0) ? 5 : 4] * _530.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _563 = _522;
    }
    vec3 _567 = _563 * (1.0 + surfaceMoreSky);
    bool _570 = capsuleCount > 0;
    float _699;
    if (_570)
    {
        float _574;
        _574 = 0.0;
        float _575;
        int _577 = 0;
        for (;;)
        {
            bool _585;
            if (_577 < 16)
            {
                _585 = _577 < capsuleCount;
            }
            else
            {
                _585 = false;
            }
            if (_585)
            {
                vec3 _590 = capsuleBodies[_577].xyz - pass_TEXCOORD0;
                if (dot(_590, _590) > (capsuleBodies[_577].w * capsuleBodies[_577].w))
                {
                    _575 = _574;
                    int _578 = _577 + 1;
                    _574 = _575;
                    _577 = _578;
                    continue;
                }
                int _600 = int(capsuleParts[_577].x);
                int _603 = int(capsuleParts[_577].y);
                float _605;
                _605 = _574;
                float _606;
                int _608 = _600;
                for (;;)
                {
                    bool _617;
                    if (_608 < (_600 + _603))
                    {
                        _617 = _608 < 96;
                    }
                    else
                    {
                        _617 = false;
                    }
                    if (_617)
                    {
                        vec3 _627 = ((capsuleFrom[_608].xyz + capsuleTo[_608].xyz) * 0.5) - pass_TEXCOORD0;
                        if (dot(_627, _627) < (capsuleTo[_608].w * capsuleTo[_608].w))
                        {
                            vec3 _636 = capsuleFrom[_608].xyz - pass_TEXCOORD0;
                            vec3 _637 = capsuleTo[_608].xyz - pass_TEXCOORD0;
                            vec3 _638 = _637 - _636;
                            float _640 = max(dot(_638, _638), 9.9999999392252902907785028219223e-09);
                            float _643 = (-dot(_636, _638)) / _640;
                            vec3 _646 = _636 + (_638 * clamp(_643, 0.0, 1.0));
                            float _648 = max(length(_646), capsuleFrom[_608].w);
                            float _653 = inversesqrt(_640);
                            vec3 _654 = _638 * _653;
                            float _656 = max(length(_636), capsuleFrom[_608].w);
                            float _658 = max(length(_637), capsuleFrom[_608].w);
                            float _684 = capsuleTo[_608].w - ((0.5 * _640) * _653);
                            _606 = _605 + ((clamp((((dot(_402, _636) / _656) + (dot(_402, _637) / _658)) + ((2.0 * dot(_402, _646)) / _648)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _648) * _648) / max(_684 * _684, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_608].w * capsuleFrom[_608].w) / (_648 * _648)) + (((0.6366198062896728515625 * capsuleFrom[_608].w) / max(length(_636 + (_638 * _643)), capsuleFrom[_608].w)) * abs((dot(_637, _654) / _658) - (dot(_636, _654) / _656)))));
                        }
                        else
                        {
                            _606 = _605;
                        }
                        _605 = _606;
                        _608++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _575 = _605;
                int _578 = _577 + 1;
                _574 = _575;
                _577 = _578;
                continue;
            }
            else
            {
                break;
            }
        }
        _699 = _497 * exp(-_574);
    }
    else
    {
        _699 = _497;
    }
    vec3 _701 = reflect(-_316, _402);
    float _705 = clamp((_416 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _707 = min(floor(_705), 4.0);
    vec4 _709;
    _709 = vec4(0.0);
    vec4 _710;
    int _712 = 0;
    for (;;)
    {
        bool _722;
        if (_712 < 4)
        {
            _722 = _712 < roomCount;
        }
        else
        {
            _722 = false;
        }
        if (_722)
        {
            vec3 _731 = roomHigh[_712].xyz - pass_TEXCOORD0;
            vec3 _732 = min(pass_TEXCOORD0 - roomLow[_712].xyz, _731);
            float _738 = min(_732.x, min(_732.y, _732.z)) + 0.0500000007450580596923828125;
            float _743 = clamp(_738 * 2.857142925262451171875, 0.0, 1.0) + ((_738 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_743 <= 0.0)
            {
                _710 = _709;
                int _713 = _712 + 1;
                _709 = _710;
                _712 = _713;
                continue;
            }
            float _747 = _701.x;
            float _754;
            if (_747 < 0.0)
            {
                _754 = min(_747, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _754 = max(_747, 9.9999997473787516355514526367188e-06);
            }
            float _755 = _701.y;
            float _762;
            if (_755 < 0.0)
            {
                _762 = min(_755, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _762 = max(_755, 9.9999997473787516355514526367188e-06);
            }
            float _763 = _701.z;
            float _770;
            if (_763 < 0.0)
            {
                _770 = min(_763, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _770 = max(_763, 9.9999997473787516355514526367188e-06);
            }
            vec3 _771 = vec3(_754, _762, _770);
            vec3 _775 = max((roomLow[_712].xyz - pass_TEXCOORD0) / _771, _731 / _771);
            vec3 _788 = normalize((pass_TEXCOORD0 + (_771 * max(min(_775.x, min(_775.y, _775.z)), 0.0))) - roomPlace[_712].xyz);
            float _790 = exp2(-_707);
            vec2 _793 = vec2(2.0, reflectionRows);
            float _796 = reflectionSize * _790;
            vec3 _806 = _788 / vec3((abs(_788.x) + abs(_788.y)) + abs(_788.z));
            vec2 _813 = vec2((_806.x < 0.0) ? (-1.0) : 1.0, (_806.z < 0.0) ? (-1.0) : 1.0);
            bool _815 = _806.y >= 0.0;
            vec2 _824;
            if (_815)
            {
                _824 = _806.xz;
            }
            else
            {
                _824 = (vec2(1.0) - abs(_806.zx)) * _813;
            }
            float _834 = float(_712);
            float _845 = exp2((-1.0) - _707);
            float _846 = reflectionSize * _845;
            vec2 _855;
            if (_815)
            {
                _855 = _806.xz;
            }
            else
            {
                _855 = (vec2(1.0) - abs(_806.zx)) * _813;
            }
            vec3 _876 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _790), _834) + ((((((_824 * 0.5) + vec2(0.5)) * (_796 - 2.0)) + vec2(1.0)) / vec2(_796)) * _790)) / _793, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _845), _834) + ((((((_855 * 0.5) + vec2(0.5)) * (_846 - 2.0)) + vec2(1.0)) / vec2(_846)) * _845)) / _793, 0.0).xyz, vec3(_705 - _707));
            _710 = _709 + (vec4(_876, 1.0) * _743);
            int _713 = _712 + 1;
            _709 = _710;
            _712 = _713;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _897;
    if (_709.w > 0.0)
    {
        _897 = vec4(_709.xyz / vec3(_709.w), clamp(_709.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _897 = vec4(0.0);
    }
    vec4 _899;
    _899 = vec4(0.0);
    vec4 _900;
    int _902 = 0;
    for (;;)
    {
        bool _912;
        if (_902 < 4)
        {
            _912 = _902 < roomCount;
        }
        else
        {
            _912 = false;
        }
        if (_912)
        {
            vec3 _921 = roomHigh[_902].xyz - pass_TEXCOORD0;
            vec3 _922 = min(pass_TEXCOORD0 - roomLow[_902].xyz, _921);
            float _928 = min(_922.x, min(_922.y, _922.z)) + 0.0500000007450580596923828125;
            float _933 = clamp(_928 * 2.857142925262451171875, 0.0, 1.0) + ((_928 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_933 <= 0.0)
            {
                _900 = _899;
                int _903 = _902 + 1;
                _899 = _900;
                _902 = _903;
                continue;
            }
            float _942;
            if (_500)
            {
                _942 = min(_402.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _942 = max(_402.x, 9.9999997473787516355514526367188e-06);
            }
            float _948;
            if (_507)
            {
                _948 = min(_402.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _948 = max(_402.y, 9.9999997473787516355514526367188e-06);
            }
            float _954;
            if (_515)
            {
                _954 = min(_402.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _954 = max(_402.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _955 = vec3(_942, _948, _954);
            vec3 _959 = max((roomLow[_902].xyz - pass_TEXCOORD0) / _955, _921 / _955);
            vec3 _972 = normalize((pass_TEXCOORD0 + (_955 * max(min(_959.x, min(_959.y, _959.z)), 0.0))) - roomPlace[_902].xyz);
            float _978 = reflectionSize * 0.03125;
            vec3 _988 = _972 / vec3((abs(_972.x) + abs(_972.y)) + abs(_972.z));
            vec2 _1006;
            if (_988.y >= 0.0)
            {
                _1006 = _988.xz;
            }
            else
            {
                _1006 = (vec2(1.0) - abs(_988.zx)) * vec2((_988.x < 0.0) ? (-1.0) : 1.0, (_988.z < 0.0) ? (-1.0) : 1.0);
            }
            _900 = _899 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_902)) + ((((((_1006 * 0.5) + vec2(0.5)) * (_978 - 2.0)) + vec2(1.0)) / vec2(_978)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _933);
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
    vec4 _1043;
    if (_899.w > 0.0)
    {
        _1043 = vec4(_899.xyz / vec3(_899.w), clamp(_899.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1043 = vec4(0.0);
    }
    bool _1046 = skyRow >= 0;
    bool _1052;
    if (_1046)
    {
        _1052 = bakedRange <= 0.0;
    }
    else
    {
        _1052 = false;
    }
    vec3 _1125;
    if (_1052)
    {
        float _1082 = reflectionSize * 0.03125;
        vec3 _1089 = _402 / vec3((abs(_402.x) + abs(_402.y)) + abs(_402.z));
        vec2 _1107;
        if (_1089.y >= 0.0)
        {
            _1107 = _1089.xz;
        }
        else
        {
            _1107 = (vec2(1.0) - abs(_1089.zx)) * vec2((_1089.x < 0.0) ? (-1.0) : 1.0, (_1089.z < 0.0) ? (-1.0) : 1.0);
        }
        _1125 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_1107 * 0.5) + vec2(0.5)) * (_1082 - 2.0)) + vec2(1.0)) / vec2(_1082)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _1076;
        do
        {
            if (bakedRange > 0.0)
            {
                _1076 = _522;
                break;
            }
            _1076 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_402.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _402.y)));
            break;
        } while(false);
        _1125 = _1076;
    }
    float _1134 = clamp(dot(_567, vec3(0.333000004291534423828125)) / max(dot(mix(_1125, _1043.xyz, vec3(_1043.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _1136 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _416) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1137 = _1136.x;
    vec2 _1147 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1137 * _1137, exp2((-9.27999973297119140625) * _427)) * _1137) + _1136.y)) + _1136.zw;
    float _1153 = clamp(50.0 * _425.y, 0.0, 1.0);
    bool _1162;
    if (_1046)
    {
        _1162 = bakedRange <= 0.0;
    }
    else
    {
        _1162 = false;
    }
    vec3 _1304;
    if (_1162)
    {
        float _1217 = exp2(-_707);
        vec2 _1220 = vec2(2.0, reflectionRows);
        float _1223 = reflectionSize * _1217;
        vec3 _1233 = _701 / vec3((abs(_701.x) + abs(_701.y)) + abs(_701.z));
        vec2 _1240 = vec2((_1233.x < 0.0) ? (-1.0) : 1.0, (_1233.z < 0.0) ? (-1.0) : 1.0);
        bool _1242 = _1233.y >= 0.0;
        vec2 _1251;
        if (_1242)
        {
            _1251 = _1233.xz;
        }
        else
        {
            _1251 = (vec2(1.0) - abs(_1233.zx)) * _1240;
        }
        float _1261 = float(skyRow);
        float _1272 = exp2((-1.0) - _707);
        float _1273 = reflectionSize * _1272;
        vec2 _1282;
        if (_1242)
        {
            _1282 = _1233.xz;
        }
        else
        {
            _1282 = (vec2(1.0) - abs(_1233.zx)) * _1240;
        }
        _1304 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1217), _1261) + ((((((_1251 * 0.5) + vec2(0.5)) * (_1223 - 2.0)) + vec2(1.0)) / vec2(_1223)) * _1217)) / _1220, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1272), _1261) + ((((((_1282 * 0.5) + vec2(0.5)) * (_1273 - 2.0)) + vec2(1.0)) / vec2(_1273)) * _1272)) / _1220, 0.0).xyz, vec3(_705 - _707));
    }
    else
    {
        vec3 _1215;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1173 = _701 * _701;
                _1215 = (((ambientCube[int(_701.x < 0.0)] * _1173.x) + (ambientCube[(_701.y < 0.0) ? 3 : 2] * _1173.y)) + (ambientCube[(_701.z < 0.0) ? 5 : 4] * _1173.z)).xyz;
                break;
            }
            float _1202 = _701.y;
            float _1207 = _416 * _416;
            _1215 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1202, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1207, 0.0199999995529651641845703125 + _1207, _1202)));
            break;
        } while(false);
        _1304 = _1215;
    }
    vec3 _1326 = ((_567 * _418) * _699) + ((mix(_1304 * _1134, _897.xyz * mix(1.0, _1134, clamp(_416 * 2.0, 0.0, 1.0)), vec3(_897.w)) * ((_425 * _1147.x) + vec3(_1147.y * _1153))) * clamp((pow(_427 + _699, exp2(((-16.0) * _416) - 1.0)) - 1.0) + _699, 0.0, 1.0));
    vec3 _1358;
    if (surfaceGlow.w > 0.0)
    {
        vec3 _1332 = -_402;
        _1358 = _1326 + ((((((ambientCube[int(_1332.x < 0.0)] * _504) + (ambientCube[(_1332.y < 0.0) ? 3 : 2] * _511)) + (ambientCube[(_1332.z < 0.0) ? 5 : 4] * _519)).xyz * surfaceGlow.w) * _418) * _699);
    }
    else
    {
        _1358 = _1326;
    }
    vec3 _1361 = normalize(sunDirection);
    vec3 _2332;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1376;
        int _1380;
        float _2025;
        do
        {
            _1376 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1377 = dFdx(_1376);
            vec3 _1378 = dFdy(_1376);
            _1380 = shadowsEnabled;
            if (_1380 == 0)
            {
                _2025 = 0.0;
                break;
            }
            float _1384 = dot(_312, _1361);
            if (_1384 <= 0.0)
            {
                _2025 = 1.0;
                break;
            }
            if (_1376.z > 1.0)
            {
                _2025 = 0.0;
                break;
            }
            float _1395 = 1.0 - (32.0 * shadowTexel);
            vec2 _1399 = _1376.xy - vec2(0.5);
            vec2 _1404 = abs((_1399 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1408 = max(_1404.x, _1404.y) * 2.0;
            bool _1415;
            if (_1408 >= _1395)
            {
                _1415 = shadowCount > 1;
            }
            else
            {
                _1415 = false;
            }
            float _1429;
            if (_1415)
            {
                vec2 _1424 = abs((_1399 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1429 = max(_1424.x, _1424.y) * 2.0;
            }
            else
            {
                _1429 = _1408;
            }
            bool _1437;
            if (_1429 >= _1395)
            {
                _1437 = shadowCount > 2;
            }
            else
            {
                _1437 = false;
            }
            float _1451;
            if (_1437)
            {
                vec2 _1446 = abs((_1399 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1451 = max(_1446.x, _1446.y) * 2.0;
            }
            else
            {
                _1451 = _1429;
            }
            bool _1459;
            if (_1451 >= _1395)
            {
                _1459 = shadowCount > 3;
            }
            else
            {
                _1459 = false;
            }
            float _1473;
            if (_1459)
            {
                vec2 _1468 = abs((_1399 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1473 = max(_1468.x, _1468.y) * 2.0;
            }
            else
            {
                _1473 = _1451;
            }
            int _1474 = _1459 ? 3 : (_1437 ? 2 : int(_1415));
            if (_1473 >= _1395)
            {
                _2025 = 0.0;
                break;
            }
            float _1483 = _1377.x;
            float _1484 = _1378.y;
            float _1486 = _1377.y;
            float _1487 = _1378.x;
            float _1490 = _1377.z;
            float _1492 = _1378.z;
            float _1508 = min(max(sqrt(1.0 - min(_1384 * _1384, 1.0)) / _1384, ((length(vec2((_1490 * _1484) - (_1486 * _1492), (_1483 * _1492) - (_1490 * _1487))) / max(abs((_1483 * _1484) - (_1486 * _1487)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1512 = bvec3(abs(_1361.y) > 0.9900000095367431640625);
            vec3 _1515 = normalize(cross(vec3(_1512.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1512.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1512.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1361));
            vec2 _1523 = (vec2(dot(_312, _1515), dot(_312, cross(_1361, _1515))) * 1.5) * clamp(_1508 * 0.25, 0.0, 1.0);
            float _1878;
            if (softShadows != 0)
            {
                float _1877;
                do
                {
                    vec2 _1674 = vec2(float(_1474 - 2 * (_1474 / 2)), float(_1474 / 2));
                    vec2 _1681 = vec3(((_1399 * shadowAreas[_1474].x) + vec2(0.5)) + shadowAreas[_1474].yz, _1376.z).xy + (_1523 * shadowTexel);
                    float _1682 = _1376.z - ((shadowTexelDepth / shadowAreas[_1474].x) * (1.0 + (2.5 * _1508)));
                    vec3 _1685 = vec3(_1681, _1682);
                    float _1688 = tan(sunSize);
                    float _1695 = max(min(9.5 / max(_1688 * shadowAreas[_1474].x, 9.9999999747524270787835121154785e-07), _1682 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _1698 = ((_1695 * _1688) * shadowAreas[_1474].x) * shadowTexel;
                    float _1702 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _1706 = (((_1508 * _1698) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1474].x;
                    vec2 _1710 = _1674 + _1685.xy;
                    float _1718;
                    _1718 = 1.0 - textureLod(shadowMap, vec3(_1710 * shadowSpace, _1682), 0.0);
                    for (int _1721 = 0; _1721 < 8; )
                    {
                        float _1725 = float(_1721);
                        float _1727 = (_1725 + _1702) * 2.3999631404876708984375;
                        vec2 _1734 = vec2(cos(_1727), sin(_1727)) * sqrt((_1725 + 0.5) * 0.125);
                        float _1738 = (-_1706) * length(_1734);
                        _1718 += (1.0 - textureLod(shadowMap, vec3((_1710 + vec3(_1734 * _1698, _1738).xy) * shadowSpace, _1682 + min(_1738, 0.0)), 0.0));
                        _1721++;
                        continue;
                    }
                    bool _1756;
                    if (_1718 >= 0.00999999977648258209228515625)
                    {
                        _1756 = _1718 > 8.9899997711181640625;
                    }
                    else
                    {
                        _1756 = true;
                    }
                    if (_1756)
                    {
                        _1877 = float(_1718 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _1761 = _1377.xy;
                    vec2 _1764 = _1378.xy;
                    vec2 _1767 = abs(_1761 * shadowAreas[_1474].x) + abs(_1764 * shadowAreas[_1474].x);
                    float _1774 = min(1.0, (10.0 * shadowTexel) / max(max(_1767.x, _1767.y), 1.0000000116860974230803549289703e-07));
                    float _1776;
                    _1776 = 0.0;
                    float _1777;
                    for (int _1779 = 0; _1779 < 8; _1776 = _1777, _1779++)
                    {
                        float _1785 = float(_1779);
                        float _1787 = (_1785 + (1.0 - _1702)) * 2.3999631404876708984375;
                        float _1793 = sqrt((_1785 + 0.5) * 0.125);
                        vec2 _1796 = ((vec2(cos(_1787), sin(_1787)) * _1793) * 0.5) * _1774;
                        float _1797 = _1796.x;
                        float _1800 = _1796.y;
                        vec3 _1811 = _1685 + vec3(((_1761 * _1797) * shadowAreas[_1474].x) + ((_1764 * _1800) * shadowAreas[_1474].x), min((_1797 * _1490) + (_1800 * _1492), 0.0));
                        float _1813 = (_1785 + _1702) * 2.3999631404876708984375;
                        vec2 _1820 = (((vec2(cos(_1813), sin(_1813)) * _1793) * _1688) * shadowAreas[_1474].x) * shadowTexel;
                        float _1825;
                        float _1827;
                        _1825 = 1.0;
                        _1827 = 1.0;
                        float _1822 = 0.0;
                        int _1829 = 0;
                        for (; _1829 < (4 + min(softShadows, 0)); )
                        {
                            float _1839 = ((float(_1829) + 0.5) + (0.5 * _1702)) * 0.25;
                            float _1842 = ((_1695 - 1.0) * _1839) * _1839;
                            float _1823 = 1.0 + _1842;
                            vec2 _1843 = _1820 * _1823;
                            float _1845 = ((-1.0) - _1842) * shadowTexelDepth;
                            float _1846 = _1843.x;
                            vec2 _1852 = _1674 + _1811.xy;
                            float _1826 = textureLod(shadowMap, vec3((_1852 + vec3(_1846, _1843.y, _1845).xy) * shadowSpace, _1811.z + min(_1845, 0.0)), 0.0);
                            float _1861 = (-_1822) * shadowTexelDepth;
                            _1822 = _1823;
                            _1825 = _1826;
                            _1827 *= (1.0 - clamp(_1826 - textureLod(shadowMap, vec3((_1852 + vec3(_1846, _1843.y, _1861).xy) * shadowSpace, _1811.z + min(_1861, 0.0)), 0.0), 0.0, 1.0));
                            _1829++;
                            continue;
                        }
                        _1777 = _1776 + (_1827 * _1825);
                    }
                    _1877 = _1776 * 0.125;
                    break;
                } while(false);
                _1878 = _1877;
            }
            else
            {
                vec3 _1544 = vec3(_1377.xy * shadowAreas[_1474].x, _1490);
                vec3 _1549 = vec3(_1378.xy * shadowAreas[_1474].x, _1492);
                float _1559 = shadowTexel * 0.75;
                vec2 _1562 = vec3(((_1399 * shadowAreas[_1474].x) + vec2(0.5)) + shadowAreas[_1474].yz, _1376.z).xy + (_1523 * shadowTexel);
                float _1563 = _1376.z - ((shadowTexelDepth / shadowAreas[_1474].x) * (1.0 + (2.5 * _1508)));
                vec2 _1571 = abs(_1544.xy) + abs(_1549.xy);
                float _1575 = max(max(_1571.x, _1571.y), 1.0000000116860974230803549289703e-07);
                float _1578 = min(1.0, (10.0 * shadowTexel) / _1575);
                float _1579 = 0.560000002384185791015625 * _1578;
                vec3 _1580 = _1544 * _1579;
                float _1581 = 0.189999997615814208984375 * _1578;
                vec3 _1582 = _1544 * _1581;
                vec3 _1583 = _1549 * _1579;
                vec3 _1584 = _1549 * _1581;
                float _1586 = shadowTexel * (-0.75);
                vec3 _1588 = (_1582 + _1583) + vec3(_1586, _1586, 0.0);
                vec2 _1592 = vec2(float(_1474 - 2 * (_1474 / 2)), float(_1474 / 2)) + vec3(_1562, _1563).xy;
                vec3 _1605 = (_1580 - _1584) + vec3(_1559, _1586, 0.0);
                vec3 _1619 = (_1584 - _1580) + vec3(_1586, _1559, 0.0);
                vec3 _1633 = (vec3(_1559, _1559, 0.0) - _1582) - _1583;
                float _1646 = 2.5 * shadowTexel;
                _1878 = clamp(((((((textureLod(shadowMap, vec3((_1592 + _1588.xy) * shadowSpace, _1563 + min(_1588.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1592 + _1605.xy) * shadowSpace, _1563 + min(_1605.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1592 + _1619.xy) * shadowSpace, _1563 + min(_1619.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1592 + _1633.xy) * shadowSpace, _1563 + min(_1633.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1646 / clamp(1.5 * _1575, shadowTexel * 0.3125, _1646), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _1882 = clamp(((_1473 - _1395) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _2023;
            if (_1882 > 0.0)
            {
                int _1886 = _1474 + 1;
                float _2021;
                if (_1886 < shadowCount)
                {
                    vec3 _1907 = vec3(_1377.xy * shadowAreas[_1886].x, _1490);
                    vec3 _1912 = vec3(_1378.xy * shadowAreas[_1886].x, _1492);
                    float _1922 = shadowTexel * 0.75;
                    vec2 _1925 = vec3(((_1399 * shadowAreas[_1886].x) + vec2(0.5)) + shadowAreas[_1886].yz, _1376.z).xy + (_1523 * shadowTexel);
                    float _1926 = _1376.z - ((shadowTexelDepth / shadowAreas[_1886].x) * (1.0 + (2.5 * _1508)));
                    vec2 _1934 = abs(_1907.xy) + abs(_1912.xy);
                    float _1938 = max(max(_1934.x, _1934.y), 1.0000000116860974230803549289703e-07);
                    float _1941 = min(1.0, (10.0 * shadowTexel) / _1938);
                    float _1942 = 0.560000002384185791015625 * _1941;
                    vec3 _1943 = _1907 * _1942;
                    float _1944 = 0.189999997615814208984375 * _1941;
                    vec3 _1945 = _1907 * _1944;
                    vec3 _1946 = _1912 * _1942;
                    vec3 _1947 = _1912 * _1944;
                    float _1949 = shadowTexel * (-0.75);
                    vec3 _1951 = (_1945 + _1946) + vec3(_1949, _1949, 0.0);
                    vec2 _1955 = vec2(float(_1886 - 2 * (_1886 / 2)), float(_1886 / 2)) + vec3(_1925, _1926).xy;
                    vec3 _1968 = (_1943 - _1947) + vec3(_1922, _1949, 0.0);
                    vec3 _1982 = (_1947 - _1943) + vec3(_1949, _1922, 0.0);
                    vec3 _1996 = (vec3(_1922, _1922, 0.0) - _1945) - _1946;
                    float _2009 = 2.5 * shadowTexel;
                    _2021 = clamp(((((((textureLod(shadowMap, vec3((_1955 + _1951.xy) * shadowSpace, _1926 + min(_1951.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1955 + _1968.xy) * shadowSpace, _1926 + min(_1968.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1955 + _1982.xy) * shadowSpace, _1926 + min(_1982.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1955 + _1996.xy) * shadowSpace, _1926 + min(_1996.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _2009 / clamp(1.5 * _1938, shadowTexel * 0.3125, _2009), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _2021 = 1.0;
                }
                _2023 = mix(_1878, _2021, _1882);
            }
            else
            {
                _2023 = _1878;
            }
            _2025 = 1.0 - _2023;
            break;
        } while(false);
        float _2026 = 1.0 - _2025;
        float _2067;
        if (softShadows != 0)
        {
            float _2043 = (0.02999999932944774627685546875 * _431) + 0.0199999995529651641845703125;
            bool _2046 = abs(dFdx(_431)) < _2043;
            float _2051 = float(abs(dFdy(_431)) < _2043);
            float _2062 = 2.0;
            float _2063 = 1.0;
            _2067 = ((_2026 + (float(_2046) * (_2026 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_2026))))) + (_2051 * (_2026 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_2026))))) / ((_2046 ? 2.0 : 1.0) + _2051);
        }
        else
        {
            _2067 = _2026;
        }
        bool _2108;
        if (_570)
        {
            bool _2076;
            if (_1380 != 0)
            {
                _2076 = shadowCount == 0;
            }
            else
            {
                _2076 = true;
            }
            bool _2082;
            if (!_2076)
            {
                _2082 = _1376.z > 1.0;
            }
            else
            {
                _2082 = true;
            }
            bool _2107;
            if (!_2082)
            {
                int _2088 = shadowCount - 1;
                vec2 _2097 = abs(((_1376.xy - vec2(0.5)) * shadowAreas[_2088].x) + shadowAreas[_2088].yz);
                _2107 = (max(_2097.x, _2097.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
            }
            else
            {
                _2107 = true;
            }
            _2108 = _2107;
        }
        else
        {
            _2108 = false;
        }
        float _2230;
        if (_2108)
        {
            float _2114 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2116;
            _2116 = 1.0;
            float _2117;
            int _2119 = 0;
            for (;;)
            {
                bool _2127;
                if (_2119 < 16)
                {
                    _2127 = _2119 < capsuleCount;
                }
                else
                {
                    _2127 = false;
                }
                if (_2127)
                {
                    vec3 _2132 = capsuleBodies[_2119].xyz - pass_TEXCOORD0;
                    vec3 _2136 = _2132 - (_1361 * clamp(dot(_2132, _1361), 0.0, 10000.0));
                    if (dot(_2136, _2136) > (capsuleParts[_2119].z * capsuleParts[_2119].z))
                    {
                        _2117 = _2116;
                        int _2120 = _2119 + 1;
                        _2116 = _2117;
                        _2119 = _2120;
                        continue;
                    }
                    int _2146 = int(capsuleParts[_2119].x);
                    int _2149 = int(capsuleParts[_2119].y);
                    float _2151;
                    _2151 = _2116;
                    float _2152;
                    int _2154 = _2146;
                    for (;;)
                    {
                        bool _2163;
                        if (_2154 < (_2146 + _2149))
                        {
                            _2163 = _2154 < 96;
                        }
                        else
                        {
                            _2163 = false;
                        }
                        if (_2163)
                        {
                            float _2228;
                            do
                            {
                                vec3 _2171 = capsuleFrom[_2154].xyz - pass_TEXCOORD0;
                                vec3 _2175 = capsuleTo[_2154].xyz - capsuleFrom[_2154].xyz;
                                float _2177 = max(dot(_2175, _2175), 9.9999999392252902907785028219223e-09);
                                float _2178 = dot(_1361, _2175);
                                float _2180 = dot(_2175, _2171);
                                float _2182 = _2177 - (_2178 * _2178);
                                vec3 _2187 = _2171 + (_2175 * clamp((-_2180) / _2177, 0.0, 1.0));
                                if (dot(_2187, _2187) < ((2.25 * capsuleFrom[_2154].w) * capsuleFrom[_2154].w))
                                {
                                    _2228 = 1.0;
                                    break;
                                }
                                float _2203;
                                if (_2182 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2203 = clamp(((dot(_1361, _2171) * _2177) - (_2178 * _2180)) / _2182, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2203 = 0.0;
                                }
                                vec3 _2209 = _2171 + (_2175 * clamp(((_2178 * _2203) - _2180) / _2177, 0.0, 1.0));
                                float _2211 = clamp(dot(_1361, _2209), 0.0, 10000.0);
                                float _2212 = max(_2211, capsuleFrom[_2154].w);
                                float _2216 = length(_2209 - (_1361 * _2211)) / _2212;
                                float _2217 = capsuleFrom[_2154].w / _2212;
                                _2228 = 1.0 - clamp((min(_2216 + _2217, _2114) - max(_2216 - _2217, -_2114)) / (2.0 * _2114), 0.0, 1.0);
                                break;
                            } while(false);
                            _2152 = _2151 * _2228;
                            _2151 = _2152;
                            _2154++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2117 = _2151;
                    int _2120 = _2119 + 1;
                    _2116 = _2117;
                    _2119 = _2120;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2230 = _2067 * _2116;
        }
        else
        {
            _2230 = _2067;
        }
        float _2276;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2276 = 1.0;
                break;
            }
            vec2 _2253 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2255 = abs(_2253 - vec2(0.5));
            _2276 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2253, 0.0).x, clamp((0.5 - max(_2255.x, _2255.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _2278 = dot(_402, _1361);
        float _2279 = clamp(_2278, 0.0, 1.0);
        vec3 _2281 = normalize(_1361 + _316);
        float _2283 = clamp(dot(_402, _2281), 0.0, 1.0);
        float _2286 = _416 * _416;
        float _2287 = _2286 * _2286;
        float _2291 = (((_2283 * _2287) - _2283) * _2283) + 1.0;
        float _2293 = _2286 / clamp(_2286, 0.0, 1.0);
        float _2299 = 1.0 - _2287;
        _2332 = _1358 + ((((sunColor * _2279) * (_418 + ((_425 + ((vec3(_1153) - _425) * pow(1.0 - clamp(dot(_316, _2281), 0.0, 1.0), 5.0))) * min((((_2287 / (_2291 * _2291)) * _2293) * _2293) * (0.5 / max((_2279 * sqrt(((_427 * _427) * _2299) + _2287)) + (_427 * sqrt(((_2279 * _2279) * _2299) + _2287)), 9.9999997473787516355514526367188e-05)), 64.0)))) + ((sunColor * _418) * (surfaceGlow.w * clamp(-_2278, 0.0, 1.0)))) * (_2230 * _2276));
    }
    else
    {
        _2332 = _1358;
    }
    vec3 _2334;
    _2334 = _2332;
    vec3 _2335;
    int _2337 = 0;
    for (;;)
    {
        bool _2347;
        if (_2337 < 32)
        {
            _2347 = _2337 < lightCount;
        }
        else
        {
            _2347 = false;
        }
        if (_2347)
        {
            int _2359 = int(lightColor[_2337].w);
            int _2360 = _2359 & 3;
            int _2363 = ((_2359 >> 2) & 15) - 1;
            bvec3 _2374 = bvec3((_2359 & 64) != 0);
            vec3 _2375 = vec3(_2374.x ? vec3(0.0).x : _418.x, _2374.y ? vec3(0.0).y : _418.y, _2374.z ? vec3(0.0).z : _418.z);
            vec3 _2846;
            do
            {
                if (_2360 == 2)
                {
                    vec3 _2629;
                    do
                    {
                        vec3 _2383 = lightPlace[_2337].xyz - pass_TEXCOORD0;
                        float _2384 = dot(_2383, lightAim[_2337].xyz);
                        float _2386 = dot(_2383, _2383);
                        bool _2392;
                        if ((-_2384) > 0.0)
                        {
                            _2392 = _2386 > (lightPlace[_2337].w * lightPlace[_2337].w);
                        }
                        else
                        {
                            _2392 = true;
                        }
                        if (_2392)
                        {
                            _2629 = vec3(0.0);
                            break;
                        }
                        vec3 _2399 = normalize(cross(lightAim[_2337].xyz, lightSide[_2337].xyz)) * lightSide[_2337].w;
                        vec3 _2400 = lightPlace[_2337].xyz - lightSide[_2337].xyz;
                        vec3 _2403 = normalize((_2400 - _2399) - pass_TEXCOORD0);
                        vec3 _2404 = lightPlace[_2337].xyz + lightSide[_2337].xyz;
                        vec3 _2407 = normalize((_2404 - _2399) - pass_TEXCOORD0);
                        vec3 _2410 = normalize((_2404 + _2399) - pass_TEXCOORD0);
                        vec3 _2413 = normalize((_2400 + _2399) - pass_TEXCOORD0);
                        float _2415 = dot(_2403, _2407);
                        float _2416 = abs(_2415);
                        float _2424 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2416)) * _2416)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2416) * _2416));
                        float _2435;
                        if (_2415 > 0.0)
                        {
                            _2435 = _2424;
                        }
                        else
                        {
                            _2435 = (0.5 * inversesqrt(max(1.0 - (_2415 * _2415), 1.0000000116860974230803549289703e-07))) - _2424;
                        }
                        float _2438 = dot(_2407, _2410);
                        float _2439 = abs(_2438);
                        float _2447 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2439)) * _2439)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2439) * _2439));
                        float _2458;
                        if (_2438 > 0.0)
                        {
                            _2458 = _2447;
                        }
                        else
                        {
                            _2458 = (0.5 * inversesqrt(max(1.0 - (_2438 * _2438), 1.0000000116860974230803549289703e-07))) - _2447;
                        }
                        float _2462 = dot(_2410, _2413);
                        float _2463 = abs(_2462);
                        float _2471 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2463)) * _2463)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2463) * _2463));
                        float _2482;
                        if (_2462 > 0.0)
                        {
                            _2482 = _2471;
                        }
                        else
                        {
                            _2482 = (0.5 * inversesqrt(max(1.0 - (_2462 * _2462), 1.0000000116860974230803549289703e-07))) - _2471;
                        }
                        float _2486 = dot(_2413, _2403);
                        float _2487 = abs(_2486);
                        float _2495 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2487)) * _2487)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2487) * _2487));
                        float _2506;
                        if (_2486 > 0.0)
                        {
                            _2506 = _2495;
                        }
                        else
                        {
                            _2506 = (0.5 * inversesqrt(max(1.0 - (_2486 * _2486), 1.0000000116860974230803549289703e-07))) - _2495;
                        }
                        vec3 _2508 = (((cross(_2403, _2407) * _2435) + (cross(_2407, _2410) * _2458)) + (cross(_2410, _2413) * _2482)) + (cross(_2413, _2403) * _2506);
                        vec3 _2515;
                        if (dot(_2508, _2383) < 0.0)
                        {
                            _2515 = -_2508;
                        }
                        else
                        {
                            _2515 = _2508;
                        }
                        float _2516 = length(_2515);
                        float _2524 = _2386 / (lightPlace[_2337].w * lightPlace[_2337].w);
                        float _2527 = clamp(1.0 - (_2524 * _2524), 0.0, 1.0);
                        float _2530 = (4.0 * length(lightSide[_2337].xyz)) * lightSide[_2337].w;
                        float _2537 = dot(_701, lightAim[_2337].xyz);
                        float _2544;
                        if (_2537 < (-0.001000000047497451305389404296875))
                        {
                            _2544 = _2384 / _2537;
                        }
                        else
                        {
                            _2544 = sqrt(_2386);
                        }
                        vec3 _2547 = (pass_TEXCOORD0 + (_701 * _2544)) - lightPlace[_2337].xyz;
                        vec3 _2562 = ((lightPlace[_2337].xyz + (lightSide[_2337].xyz * clamp(dot(_2547, lightSide[_2337].xyz) / max(dot(lightSide[_2337].xyz, lightSide[_2337].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_2399 * clamp(dot(_2547, _2399) / max(dot(_2399, _2399), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _2564 = max(length(_2562), 0.001000000047497451305389404296875);
                        vec3 _2566 = vec3(_2564);
                        vec3 _2574 = _2562 / _2566;
                        float _2581 = clamp(dot(_402, _2574), 0.0, 1.0);
                        vec3 _2583 = normalize(_2574 + _316);
                        float _2585 = clamp(dot(_402, _2583), 0.0, 1.0);
                        float _2588 = _416 * _416;
                        float _2589 = _2588 * _2588;
                        float _2593 = (((_2585 * _2589) - _2585) * _2585) + 1.0;
                        float _2596 = _2588 / clamp(_2588 + clamp((sqrt(_2530) * 0.25) / _2564, 0.0, 1.0), 0.0, 1.0);
                        float _2602 = 1.0 - _2589;
                        vec3 _2627 = (((((_2375 * lightColor[_2337].xyz) * max(((_2516 * _2516) + dot(_402, _2515)) / (_2516 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_2530, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_2337].xyz * clamp(dot((-_2562) / _2566, lightAim[_2337].xyz), 0.0, 1.0)) / vec3(max(_2564 * _2564, 0.00999999977648258209228515625))) * _2581) * ((_425 + ((vec3(_1153) - _425) * pow(1.0 - clamp(dot(_316, _2583), 0.0, 1.0), 5.0))) * min((((_2589 / (_2593 * _2593)) * _2596) * _2596) * (0.5 / max((_2581 * sqrt(((_427 * _427) * _2602) + _2589)) + (_427 * sqrt(((_2581 * _2581) * _2602) + _2589)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _2527;
                        _2629 = _2627 * _2527;
                        break;
                    } while(false);
                    _2846 = _2629;
                    break;
                }
                vec3 _2630 = lightPlace[_2337].xyz - pass_TEXCOORD0;
                float _2631 = dot(_2630, _2630);
                bool _2632 = _2360 == 3;
                float _2639;
                if (_2632)
                {
                    _2639 = max(length(lightSide[_2337].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _2639 = 0.0;
                }
                float _2640 = lightPlace[_2337].w + _2639;
                if (_2631 > (_2640 * _2640))
                {
                    _2846 = vec3(0.0);
                    break;
                }
                vec3 _2691;
                float _2692;
                vec3 _2693;
                if (_2632)
                {
                    vec3 _2649 = lightSide[_2337].xyz / vec3(_2639);
                    float _2650 = dot(_2630, _2649);
                    float _2657 = max(sqrt(max(_2631 - (_2650 * _2650), 0.0)), max(lightAim[_2337].w, 0.0500000007450580596923828125));
                    vec3 _2661 = lightPlace[_2337].xyz + (_2649 * clamp(-_2650, -_2639, _2639));
                    vec3 _2662 = _2661 - pass_TEXCOORD0;
                    float _2678 = dot(lightSide[_2337].xyz, _701);
                    _2691 = lightPlace[_2337].xyz + (lightSide[_2337].xyz * clamp(((dot(_701, _2630) * _2678) - dot(_2630, lightSide[_2337].xyz)) / max(dot(lightSide[_2337].xyz, lightSide[_2337].xyz) - (_2678 * _2678), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _2692 = ((atan((_2639 + _2650) / _2657) + atan((_2639 - _2650) / _2657)) / ((2.0 * _2639) * _2657)) * max(dot(_2662, _2662), max(lightAim[_2337].w * lightAim[_2337].w, 0.00999999977648258209228515625));
                    _2693 = _2661;
                }
                else
                {
                    _2691 = lightPlace[_2337].xyz;
                    _2692 = 1.0;
                    _2693 = lightPlace[_2337].xyz;
                }
                vec3 _2694 = _2693 - pass_TEXCOORD0;
                float _2695 = dot(_2694, _2694);
                float _2697 = _2695 / (lightPlace[_2337].w * lightPlace[_2337].w);
                float _2700 = clamp(1.0 - (_2697 * _2697), 0.0, 1.0);
                vec3 _2707 = (lightColor[_2337].xyz * ((_2700 * _2700) / max(_2695, max(lightAim[_2337].w * lightAim[_2337].w, 0.00999999977648258209228515625)))) * _2692;
                vec3 _2710 = _2694 * inversesqrt(max(_2695, 9.9999999747524270787835121154785e-07));
                vec3 _2723;
                if (_2360 == 1)
                {
                    float _2720 = clamp((dot(-_2710, lightAim[_2337].xyz) - lightSide[_2337].x) * lightSide[_2337].y, 0.0, 1.0);
                    _2723 = _2707 * (_2720 * _2720);
                }
                else
                {
                    _2723 = _2707;
                }
                bool _2728;
                if (lightAim[_2337].w <= 0.0)
                {
                    _2728 = _2360 != 3;
                }
                else
                {
                    _2728 = false;
                }
                if (_2728)
                {
                    float _2732 = clamp(dot(_402, _2710), 0.0, 1.0);
                    vec3 _2734 = normalize(_2710 + _316);
                    float _2736 = clamp(dot(_402, _2734), 0.0, 1.0);
                    float _2739 = _416 * _416;
                    float _2740 = _2739 * _2739;
                    float _2744 = (((_2736 * _2740) - _2736) * _2736) + 1.0;
                    float _2746 = _2739 / clamp(_2739, 0.0, 1.0);
                    float _2752 = 1.0 - _2740;
                    _2846 = (_2723 * _2732) * (_2375 + ((_425 + ((vec3(_1153) - _425) * pow(1.0 - clamp(dot(_316, _2734), 0.0, 1.0), 5.0))) * min((((_2740 / (_2744 * _2744)) * _2746) * _2746) * (0.5 / max((_2732 * sqrt(((_427 * _427) * _2752) + _2740)) + (_427 * sqrt(((_2732 * _2732) * _2752) + _2740)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _2777 = _2691 - pass_TEXCOORD0;
                vec3 _2780 = (_701 * dot(_2777, _701)) - _2777;
                vec3 _2787 = _2777 + (_2780 * clamp(lightAim[_2337].w * inversesqrt(max(dot(_2780, _2780), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _2789 = max(length(_2787), 0.001000000047497451305389404296875);
                vec3 _2795 = _2787 / vec3(_2789);
                float _2800 = clamp(dot(_402, _2795), 0.0, 1.0);
                vec3 _2802 = normalize(_2795 + _316);
                float _2804 = clamp(dot(_402, _2802), 0.0, 1.0);
                float _2807 = _416 * _416;
                float _2808 = _2807 * _2807;
                float _2812 = (((_2804 * _2808) - _2804) * _2804) + 1.0;
                float _2815 = _2807 / clamp(_2807 + clamp((lightAim[_2337].w * 0.5) / _2789, 0.0, 1.0), 0.0, 1.0);
                float _2821 = 1.0 - _2808;
                _2846 = ((_2723 * clamp(dot(_402, _2710), 0.0, 1.0)) * _2375) + ((_2723 * _2800) * ((_425 + ((vec3(_1153) - _425) * pow(1.0 - clamp(dot(_316, _2802), 0.0, 1.0), 5.0))) * min((((_2808 / (_2812 * _2812)) * _2815) * _2815) * (0.5 / max((_2800 * sqrt(((_427 * _427) * _2821) + _2808)) + (_427 * sqrt(((_2800 * _2800) * _2821) + _2808)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _2852;
            if (_2363 >= 0)
            {
                _2852 = any(greaterThan(_2846, vec3(0.0)));
            }
            else
            {
                _2852 = false;
            }
            vec3 _3167;
            if (_2852)
            {
                float _3165;
                do
                {
                    vec3 _2992 = pass_TEXCOORD0 - lightPlace[_2337].xyz;
                    float _3001 = ((2.0 * lightShadowPlace[_2363].w) * length(_2992)) / (lightShadowPlace[_2363].z / lightShadowTexel);
                    vec3 _3011 = _2992 + ((_402 * _3001) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_402, -normalize(_2992)), 0.0, 1.0)))));
                    bool _3017;
                    if (_2360 != 0)
                    {
                        _3017 = _2360 == 3;
                    }
                    else
                    {
                        _3017 = true;
                    }
                    vec3 _3095;
                    vec2 _3096;
                    if (_3017)
                    {
                        int _3086;
                        vec3 _3087;
                        do
                        {
                            vec3 _3035 = abs(_3011);
                            float _3036 = _3035.x;
                            float _3037 = _3035.y;
                            bool _3043;
                            if (_3036 >= _3037)
                            {
                                _3043 = _3036 >= _3035.z;
                            }
                            else
                            {
                                _3043 = false;
                            }
                            if (_3043)
                            {
                                bool _3047 = _3011.x > 0.0;
                                float _3055;
                                if (_3047)
                                {
                                    _3055 = _3011.z;
                                }
                                else
                                {
                                    _3055 = -_3011.z;
                                }
                                _3086 = _3047 ? 0 : 1;
                                _3087 = vec3(_3055, _3011.y, _3036);
                                break;
                            }
                            float _3058 = _3035.z;
                            if (_3037 >= _3058)
                            {
                                bool _3063 = _3011.y > 0.0;
                                float _3071;
                                if (_3063)
                                {
                                    _3071 = _3011.x;
                                }
                                else
                                {
                                    _3071 = -_3011.x;
                                }
                                _3086 = _3063 ? 2 : 3;
                                _3087 = vec3(_3071, _3011.z, _3037);
                                break;
                            }
                            bool _3075 = _3011.z > 0.0;
                            float _3083;
                            if (_3075)
                            {
                                _3083 = -_3011.x;
                            }
                            else
                            {
                                _3083 = _3011.x;
                            }
                            _3086 = _3075 ? 4 : 5;
                            _3087 = vec3(_3083, _3011.y, _3058);
                            break;
                        } while(false);
                        _3095 = _3087;
                        _3096 = lightShadowPlace[_2363].xy + (vec2(float(_3086 - 3 * (_3086 / 3)), float(_3086 / 3)) * lightShadowPlace[_2363].z);
                    }
                    else
                    {
                        bvec3 _3024 = bvec3(abs(lightAim[_2337].y) > 0.9900000095367431640625);
                        vec3 _3027 = normalize(cross(lightAim[_2337].xyz, vec3(_3024.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _3024.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _3024.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3095 = vec3(dot(_3011, _3027), dot(_3011, cross(_3027, lightAim[_2337].xyz)), dot(_3011, lightAim[_2337].xyz));
                        _3096 = lightShadowPlace[_2363].xy;
                    }
                    if (_3095.z <= 0.0500000007450580596923828125)
                    {
                        _3165 = 1.0;
                        break;
                    }
                    vec2 _3106 = ((_3095.xy / vec2(_3095.z * lightShadowPlace[_2363].w)) * 0.5) + vec2(0.5);
                    bool _3114;
                    if (!any(lessThan(_3106, vec2(0.0))))
                    {
                        _3114 = any(greaterThan(_3106, vec2(1.0)));
                    }
                    else
                    {
                        _3114 = true;
                    }
                    if (_3114)
                    {
                        _3165 = 1.0;
                        break;
                    }
                    float _3124 = (lightPlace[_2337].w / (lightPlace[_2337].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3095.z - (_3001 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3125 = vec2(lightShadowTexel);
                    vec2 _3126 = _3096 + _3125;
                    vec2 _3129 = (_3096 + vec2(lightShadowPlace[_2363].z)) - _3125;
                    vec2 _3131 = _3096 + (_3106 * lightShadowPlace[_2363].z);
                    float _3132 = lightShadowTexel * 1.7000000476837158203125;
                    float _3140;
                    _3140 = textureLod(lightShadowMap, vec3(clamp(_3131, _3126, _3129), _3124), 0.0) * 1.5;
                    for (int _3143 = 0; _3143 < 8; )
                    {
                        float _3149 = (float(_3143) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3140 += textureLod(lightShadowMap, vec3(clamp(_3131 + ((vec2(cos(_3149), sin(_3149)) * (((_3143 - 2 * (_3143 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3132), _3126, _3129), _3124), 0.0);
                        _3143++;
                        continue;
                    }
                    _3165 = _3140 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _3167 = _2846 * _3165;
            }
            else
            {
                bool _2861;
                if ((_2359 >= 128) ? _570 : false)
                {
                    _2861 = any(greaterThan(_2846, vec3(0.0)));
                }
                else
                {
                    _2861 = false;
                }
                vec3 _2987;
                if (_2861)
                {
                    vec3 _2864 = lightPlace[_2337].xyz - pass_TEXCOORD0;
                    float _2866 = max(length(_2864), 0.001000000047497451305389404296875);
                    vec3 _2868 = _2864 / vec3(_2866);
                    float _2871 = max(max(lightAim[_2337].w, 0.0199999995529651641845703125) / _2866, 0.00200000009499490261077880859375);
                    float _2873;
                    _2873 = 1.0;
                    float _2874;
                    int _2876 = 0;
                    for (;;)
                    {
                        bool _2884;
                        if (_2876 < 16)
                        {
                            _2884 = _2876 < capsuleCount;
                        }
                        else
                        {
                            _2884 = false;
                        }
                        if (_2884)
                        {
                            vec3 _2889 = capsuleBodies[_2876].xyz - pass_TEXCOORD0;
                            vec3 _2893 = _2889 - (_2868 * clamp(dot(_2889, _2868), 0.0, _2866));
                            if (dot(_2893, _2893) > (capsuleParts[_2876].z * capsuleParts[_2876].z))
                            {
                                _2874 = _2873;
                                int _2877 = _2876 + 1;
                                _2873 = _2874;
                                _2876 = _2877;
                                continue;
                            }
                            int _2903 = int(capsuleParts[_2876].x);
                            int _2906 = int(capsuleParts[_2876].y);
                            float _2908;
                            _2908 = _2873;
                            float _2909;
                            int _2911 = _2903;
                            for (;;)
                            {
                                bool _2920;
                                if (_2911 < (_2903 + _2906))
                                {
                                    _2920 = _2911 < 96;
                                }
                                else
                                {
                                    _2920 = false;
                                }
                                if (_2920)
                                {
                                    float _2985;
                                    do
                                    {
                                        vec3 _2928 = capsuleFrom[_2911].xyz - pass_TEXCOORD0;
                                        vec3 _2932 = capsuleTo[_2911].xyz - capsuleFrom[_2911].xyz;
                                        float _2934 = max(dot(_2932, _2932), 9.9999999392252902907785028219223e-09);
                                        float _2935 = dot(_2868, _2932);
                                        float _2937 = dot(_2932, _2928);
                                        float _2939 = _2934 - (_2935 * _2935);
                                        vec3 _2944 = _2928 + (_2932 * clamp((-_2937) / _2934, 0.0, 1.0));
                                        if (dot(_2944, _2944) < ((2.25 * capsuleFrom[_2911].w) * capsuleFrom[_2911].w))
                                        {
                                            _2985 = 1.0;
                                            break;
                                        }
                                        float _2960;
                                        if (_2939 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2960 = clamp(((dot(_2868, _2928) * _2934) - (_2935 * _2937)) / _2939, 0.0, _2866);
                                        }
                                        else
                                        {
                                            _2960 = 0.0;
                                        }
                                        vec3 _2966 = _2928 + (_2932 * clamp(((_2935 * _2960) - _2937) / _2934, 0.0, 1.0));
                                        float _2968 = clamp(dot(_2868, _2966), 0.0, _2866);
                                        float _2969 = max(_2968, capsuleFrom[_2911].w);
                                        float _2973 = length(_2966 - (_2868 * _2968)) / _2969;
                                        float _2974 = capsuleFrom[_2911].w / _2969;
                                        _2985 = 1.0 - clamp((min(_2973 + _2974, _2871) - max(_2973 - _2974, -_2871)) / (2.0 * _2871), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2909 = _2908 * _2985;
                                    _2908 = _2909;
                                    _2911++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2874 = _2908;
                            int _2877 = _2876 + 1;
                            _2873 = _2874;
                            _2876 = _2877;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2987 = _2846 * _2873;
                }
                else
                {
                    _2987 = _2846;
                }
                _3167 = _2987;
            }
            _2335 = _2334 + _3167;
            _2334 = _2335;
            _2337++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _3186;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _3179 = texture(texture5, pass_TEXCOORD1).xyz;
        _3186 = surfaceGlow.xyz * (_3179 * ((_3179 * ((_3179 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _3186 = surfaceGlow.xyz;
    }
    vec3 _3190 = (_2334 + _3186) * exposure;
    vec3 _3262;
    do
    {
        if (airHides.y <= 0.0)
        {
            _3262 = _3190;
            break;
        }
        float _3199 = max(length(_428), 0.001000000047497451305389404296875);
        float _3201 = dot(_428, sunDirection) / _3199;
        float _3204 = airAhead * airAhead;
        float _3210 = inversesqrt(max((1.0 + _3204) - ((2.0 * airAhead) * _3201), 9.9999997473787516355514526367188e-05));
        float _3239 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _3242 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _3243 = _3242 - _3239;
        float _3257;
        if (abs(_3243) > 0.001000000047497451305389404296875)
        {
            _3257 = (exp(-_3239) - exp(-_3242)) / _3243;
        }
        else
        {
            _3257 = exp(-_3239);
        }
        _3262 = mix(((airEven * (1.0 + (_3201 * _3201))) + (airForward * ((((1.0 - _3204) * _3210) * _3210) * _3210))) + airAround, _3190, exp((-airHides) * (_3199 * _3257)));
        break;
    } while(false);
    vec3 _3300;
    if (isUnbounded != 0)
    {
        _3300 = _3262;
    }
    else
    {
        vec3 _3299;
        do
        {
            float _3275 = max(_3262.x, max(_3262.y, _3262.z));
            if (_3275 < 0.7599999904632568359375)
            {
                _3299 = _3262;
                break;
            }
            float _3281 = 1.0 - (0.0576000027358531951904296875 / (_3275 + (-0.519999980926513671875)));
            _3299 = mix(mix(vec3(_3281), (_3262 * _3281) / vec3(_3275), vec3(1.0 / ((0.1500000059604644775390625 * (_3275 - _3281)) + 1.0))), mix(_3262, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3262, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3262)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3300 = _3299;
    }
    bool _3305;
    vec3 _3323;
    do
    {
        _3305 = mistAhead.w <= 0.0;
        if (_3305)
        {
            _3323 = viewPos;
            break;
        }
        vec3 _3310 = pass_TEXCOORD0 - mistEye;
        _3323 = mistEye + (_3310 * min(1.0 / max(dot(_3310, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _3395;
    do
    {
        if (fogThickness <= 0.0)
        {
            _3395 = _3300;
            break;
        }
        vec3 _3331 = pass_TEXCOORD0 - _3323;
        float _3336 = sqrt(dot(_3331, _3331) * dot(sunDirection.xz, sunDirection.xz));
        float _3345;
        if (_3336 > 9.9999997473787516355514526367188e-05)
        {
            _3345 = clamp(dot(_3331.xz, sunDirection.xz) / _3336, 0.0, 1.0);
        }
        else
        {
            _3345 = 0.0;
        }
        float _3372 = max((_3323.y - fogFloor) * fogThinning, -4.0);
        float _3375 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _3376 = _3375 - _3372;
        float _3390;
        if (abs(_3376) > 0.001000000047497451305389404296875)
        {
            _3390 = (exp(-_3372) - exp(-_3375)) / _3376;
        }
        else
        {
            _3390 = exp(-_3372);
        }
        _3395 = mix(mix(fogColor, fogSunColor, vec3(_3345)) + (fogGlow * pow(clamp(dot(normalize(_3331), sunDirection), 0.0, 1.0), 12.0)), _3300, vec3(exp(((-fogThickness) * length(_3331)) * _3390)));
        break;
    } while(false);
    vec3 _3529;
    do
    {
        if (_3305)
        {
            _3529 = _3395;
            break;
        }
        vec3 _3402 = pass_TEXCOORD0 - mistEye;
        float _3406 = dot(_3402, mistAhead.xyz);
        vec2 _3420 = vec2(0.5) + ((vec2(dot(_3402, mistAcross.xyz), dot(_3402, mistUpward.xyz)) * 0.5) / vec2(max(_3406, 9.9999997473787516355514526367188e-05)));
        float _3428 = sqrt(clamp(_3406 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _3431 = floor(_3428 + (-0.5));
        float _3432 = (_3428 - 1.0) - _3431;
        float _3433 = _3431 - 1.0;
        vec4 _3458;
        do
        {
            if (_3433 < 0.0)
            {
                _3458 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3448 = mistTile.xy * 0.5;
            _3458 = textureLod(mistMap, (vec2(_3433 - mistTile.z * trunc(_3433 / mistTile.z), floor(_3433 / mistTile.z)) + clamp(_3420, _3448, vec2(1.0) - _3448)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3459 = 0.5 - _3432;
        float _3465 = min(_3431 + 1.0, mistUpward.w - 1.0);
        vec4 _3490;
        do
        {
            if (_3465 < 0.0)
            {
                _3490 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3480 = mistTile.xy * 0.5;
            _3490 = textureLod(mistMap, (vec2(_3465 - mistTile.z * trunc(_3465 / mistTile.z), floor(_3465 / mistTile.z)) + clamp(_3420, _3480, vec2(1.0) - _3480)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3491 = 0.5 + _3432;
        vec4 _3519;
        do
        {
            if (_3431 < 0.0)
            {
                _3519 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3509 = mistTile.xy * 0.5;
            _3519 = textureLod(mistMap, (vec2(_3431 - mistTile.z * trunc(_3431 / mistTile.z), floor(_3431 / mistTile.z)) + clamp(_3420, _3509, vec2(1.0) - _3509)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _3524 = ((_3458 * ((0.5 * _3459) * _3459)) + (_3519 * (0.75 - (_3432 * _3432)))) + (_3490 * ((0.5 * _3491) * _3491));
        _3529 = (_3395 * _3524.w) + _3524.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_3529, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _296);
}
