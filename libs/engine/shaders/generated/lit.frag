// Made from lit.frag.hlsl by tools/build_shaders.py; edit that file instead. f3ba900edfd6d93c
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

in vec3 pass_TEXCOORD0;
in vec2 pass_TEXCOORD1;
INSIDE in vec4 pass_TEXCOORD2;
INSIDE in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _254 = texture(texture0, pass_TEXCOORD1);
    vec4 _259 = (_254 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _260 = _259.w;
    if (_260 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _266 = _259.xyz;
    vec3 _271 = _266 * ((_266 * ((_266 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _276 = normalize(pass_TEXCOORD3);
    vec3 _280 = normalize(viewPos - pass_TEXCOORD0);
    float _293;
    if ((surfaceMaps & 1) != 0)
    {
        _293 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _293 = surfaceNumbers.x;
    }
    float _304;
    if ((surfaceMaps & 4) != 0)
    {
        _304 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _304 = surfaceNumbers.y;
    }
    float _314;
    if ((surfaceMaps & 8) != 0)
    {
        _314 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _314 = 1.0;
    }
    vec3 _366;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _329 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _330 = dFdx(pass_TEXCOORD0);
        vec2 _332 = dFdx(pass_TEXCOORD1);
        vec2 _333 = dFdy(pass_TEXCOORD1);
        vec3 _334 = cross(dFdy(pass_TEXCOORD0), _276);
        vec3 _335 = cross(_276, _330);
        vec3 _340 = (_334 * _332.x) + (_335 * _333.x);
        vec3 _345 = (_334 * _332.y) + (_335 * _333.y);
        float _354 = inversesqrt(max(max(dot(_340, _340), dot(_345, _345)), 9.9999996826552253889678874634872e-21)) * ((dot(_330, _334) < 0.0) ? (-1.0) : 1.0);
        _366 = normalize((((_340 * _354) * _329.x) - ((_345 * _354) * _329.y)) + (_276 * _329.z));
    }
    else
    {
        _366 = _276;
    }
    float _367 = clamp(_304, 0.07999999821186065673828125, 1.0);
    vec3 _368 = dFdx(_366);
    vec3 _369 = dFdy(_366);
    float _374 = _367 * _367;
    float _380 = sqrt(sqrt(clamp((_374 * _374) + min(0.25 * (dot(_368, _368) + dot(_369, _369)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _382 = _271 * (1.0 - _293);
    vec3 _384 = mix(vec3(0.039999999105930328369140625), _271, vec3(_293));
    float _386 = max(dot(_366, _280), 0.001000000047497451305389404296875);
    vec3 _387 = pass_TEXCOORD0 - viewPos;
    float _390 = dot(_387, viewForward);
    float _448;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _448 = 1.0;
            break;
        }
        vec2 _405 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _406 = floor(_405);
        vec2 _407 = _405 - _406;
        float _409;
        float _412;
        _409 = 0.0;
        _412 = 0.0;
        for (int _414 = 0; _414 < 4; )
        {
            vec2 _422 = vec2(float(_414 - 2 * (_414 / 2)), float(_414 / 2));
            vec4 _431 = textureLod(nookMap, ((_406 + _422) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _433 = mix(vec2(1.0) - _407, _407, _422);
            float _444 = ((_433.x * _433.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_431.y - _390) / max(_390, 0.100000001490116119384765625)));
            _409 += _444;
            _412 += (_431.x * _444);
            _414++;
            continue;
        }
        _448 = _412 / _409;
        break;
    } while(false);
    bool _450 = (surfaceMaps & 32) != 0;
    float _455;
    if (_450)
    {
        _455 = mix(1.0, _448, 0.5);
    }
    else
    {
        _455 = _448;
    }
    float _456 = min(_314, _455);
    vec3 _457 = _366 * _366;
    bool _459 = _366.x < 0.0;
    bool _466 = _366.y < 0.0;
    bool _474 = _366.z < 0.0;
    vec3 _481 = (((ambientCube[int(_459)] * _457.x) + (ambientCube[_466 ? 3 : 2] * _457.y)) + (ambientCube[_474 ? 5 : 4] * _457.z)).xyz;
    vec3 _522;
    if (_450)
    {
        vec3 _488 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _489 = _276 * _276;
        _522 = ((_488 * _488) * bakedRange) * clamp(_481 / max((((ambientCube[int(_276.x < 0.0)] * _489.x) + (ambientCube[(_276.y < 0.0) ? 3 : 2] * _489.y)) + (ambientCube[(_276.z < 0.0) ? 5 : 4] * _489.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _522 = _481;
    }
    vec3 _524 = reflect(-_280, _366);
    float _528 = clamp((_380 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _530 = min(floor(_528), 4.0);
    vec4 _532;
    _532 = vec4(0.0);
    vec4 _533;
    int _535 = 0;
    for (;;)
    {
        bool _545;
        if (_535 < 4)
        {
            _545 = _535 < roomCount;
        }
        else
        {
            _545 = false;
        }
        if (_545)
        {
            vec3 _554 = roomHigh[_535].xyz - pass_TEXCOORD0;
            vec3 _555 = min(pass_TEXCOORD0 - roomLow[_535].xyz, _554);
            float _561 = min(_555.x, min(_555.y, _555.z)) + 0.0500000007450580596923828125;
            float _566 = clamp(_561 * 2.857142925262451171875, 0.0, 1.0) + ((_561 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_566 <= 0.0)
            {
                _533 = _532;
                int _536 = _535 + 1;
                _532 = _533;
                _535 = _536;
                continue;
            }
            float _570 = _524.x;
            float _577;
            if (_570 < 0.0)
            {
                _577 = min(_570, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _577 = max(_570, 9.9999997473787516355514526367188e-06);
            }
            float _578 = _524.y;
            float _585;
            if (_578 < 0.0)
            {
                _585 = min(_578, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _585 = max(_578, 9.9999997473787516355514526367188e-06);
            }
            float _586 = _524.z;
            float _593;
            if (_586 < 0.0)
            {
                _593 = min(_586, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _593 = max(_586, 9.9999997473787516355514526367188e-06);
            }
            vec3 _594 = vec3(_577, _585, _593);
            vec3 _598 = max((roomLow[_535].xyz - pass_TEXCOORD0) / _594, _554 / _594);
            vec3 _611 = normalize((pass_TEXCOORD0 + (_594 * max(min(_598.x, min(_598.y, _598.z)), 0.0))) - roomPlace[_535].xyz);
            float _613 = exp2(-_530);
            vec2 _616 = vec2(2.0, reflectionRows);
            float _619 = reflectionSize * _613;
            vec3 _629 = _611 / vec3((abs(_611.x) + abs(_611.y)) + abs(_611.z));
            vec2 _636 = vec2((_629.x < 0.0) ? (-1.0) : 1.0, (_629.z < 0.0) ? (-1.0) : 1.0);
            bool _638 = _629.y >= 0.0;
            vec2 _647;
            if (_638)
            {
                _647 = _629.xz;
            }
            else
            {
                _647 = (vec2(1.0) - abs(_629.zx)) * _636;
            }
            float _657 = float(_535);
            float _668 = exp2((-1.0) - _530);
            float _669 = reflectionSize * _668;
            vec2 _678;
            if (_638)
            {
                _678 = _629.xz;
            }
            else
            {
                _678 = (vec2(1.0) - abs(_629.zx)) * _636;
            }
            vec3 _699 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _613), _657) + ((((((_647 * 0.5) + vec2(0.5)) * (_619 - 2.0)) + vec2(1.0)) / vec2(_619)) * _613)) / _616, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _668), _657) + ((((((_678 * 0.5) + vec2(0.5)) * (_669 - 2.0)) + vec2(1.0)) / vec2(_669)) * _668)) / _616, 0.0).xyz, vec3(_528 - _530));
            _533 = _532 + (vec4(_699, 1.0) * _566);
            int _536 = _535 + 1;
            _532 = _533;
            _535 = _536;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _720;
    if (_532.w > 0.0)
    {
        _720 = vec4(_532.xyz / vec3(_532.w), clamp(_532.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _720 = vec4(0.0);
    }
    vec4 _722;
    _722 = vec4(0.0);
    vec4 _723;
    int _725 = 0;
    for (;;)
    {
        bool _735;
        if (_725 < 4)
        {
            _735 = _725 < roomCount;
        }
        else
        {
            _735 = false;
        }
        if (_735)
        {
            vec3 _744 = roomHigh[_725].xyz - pass_TEXCOORD0;
            vec3 _745 = min(pass_TEXCOORD0 - roomLow[_725].xyz, _744);
            float _751 = min(_745.x, min(_745.y, _745.z)) + 0.0500000007450580596923828125;
            float _756 = clamp(_751 * 2.857142925262451171875, 0.0, 1.0) + ((_751 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_756 <= 0.0)
            {
                _723 = _722;
                int _726 = _725 + 1;
                _722 = _723;
                _725 = _726;
                continue;
            }
            float _765;
            if (_459)
            {
                _765 = min(_366.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _765 = max(_366.x, 9.9999997473787516355514526367188e-06);
            }
            float _771;
            if (_466)
            {
                _771 = min(_366.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _771 = max(_366.y, 9.9999997473787516355514526367188e-06);
            }
            float _777;
            if (_474)
            {
                _777 = min(_366.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _777 = max(_366.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _778 = vec3(_765, _771, _777);
            vec3 _782 = max((roomLow[_725].xyz - pass_TEXCOORD0) / _778, _744 / _778);
            vec3 _795 = normalize((pass_TEXCOORD0 + (_778 * max(min(_782.x, min(_782.y, _782.z)), 0.0))) - roomPlace[_725].xyz);
            float _801 = reflectionSize * 0.03125;
            vec3 _811 = _795 / vec3((abs(_795.x) + abs(_795.y)) + abs(_795.z));
            vec2 _829;
            if (_811.y >= 0.0)
            {
                _829 = _811.xz;
            }
            else
            {
                _829 = (vec2(1.0) - abs(_811.zx)) * vec2((_811.x < 0.0) ? (-1.0) : 1.0, (_811.z < 0.0) ? (-1.0) : 1.0);
            }
            _723 = _722 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_725)) + ((((((_829 * 0.5) + vec2(0.5)) * (_801 - 2.0)) + vec2(1.0)) / vec2(_801)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _756);
            int _726 = _725 + 1;
            _722 = _723;
            _725 = _726;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _866;
    if (_722.w > 0.0)
    {
        _866 = vec4(_722.xyz / vec3(_722.w), clamp(_722.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _866 = vec4(0.0);
    }
    bool _869 = skyRow >= 0;
    bool _875;
    if (_869)
    {
        _875 = bakedRange <= 0.0;
    }
    else
    {
        _875 = false;
    }
    vec3 _948;
    if (_875)
    {
        float _905 = reflectionSize * 0.03125;
        vec3 _912 = _366 / vec3((abs(_366.x) + abs(_366.y)) + abs(_366.z));
        vec2 _930;
        if (_912.y >= 0.0)
        {
            _930 = _912.xz;
        }
        else
        {
            _930 = (vec2(1.0) - abs(_912.zx)) * vec2((_912.x < 0.0) ? (-1.0) : 1.0, (_912.z < 0.0) ? (-1.0) : 1.0);
        }
        _948 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_930 * 0.5) + vec2(0.5)) * (_905 - 2.0)) + vec2(1.0)) / vec2(_905)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _899;
        do
        {
            if (bakedRange > 0.0)
            {
                _899 = _481;
                break;
            }
            _899 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_366.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _366.y)));
            break;
        } while(false);
        _948 = _899;
    }
    float _957 = clamp(dot(_522, vec3(0.333000004291534423828125)) / max(dot(mix(_948, _866.xyz, vec3(_866.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _959 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _380) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _960 = _959.x;
    vec2 _970 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_960 * _960, exp2((-9.27999973297119140625) * _386)) * _960) + _959.y)) + _959.zw;
    float _976 = clamp(50.0 * _384.y, 0.0, 1.0);
    bool _985;
    if (_869)
    {
        _985 = bakedRange <= 0.0;
    }
    else
    {
        _985 = false;
    }
    vec3 _1127;
    if (_985)
    {
        float _1040 = exp2(-_530);
        vec2 _1043 = vec2(2.0, reflectionRows);
        float _1046 = reflectionSize * _1040;
        vec3 _1056 = _524 / vec3((abs(_524.x) + abs(_524.y)) + abs(_524.z));
        vec2 _1063 = vec2((_1056.x < 0.0) ? (-1.0) : 1.0, (_1056.z < 0.0) ? (-1.0) : 1.0);
        bool _1065 = _1056.y >= 0.0;
        vec2 _1074;
        if (_1065)
        {
            _1074 = _1056.xz;
        }
        else
        {
            _1074 = (vec2(1.0) - abs(_1056.zx)) * _1063;
        }
        float _1084 = float(skyRow);
        float _1095 = exp2((-1.0) - _530);
        float _1096 = reflectionSize * _1095;
        vec2 _1105;
        if (_1065)
        {
            _1105 = _1056.xz;
        }
        else
        {
            _1105 = (vec2(1.0) - abs(_1056.zx)) * _1063;
        }
        _1127 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1040), _1084) + ((((((_1074 * 0.5) + vec2(0.5)) * (_1046 - 2.0)) + vec2(1.0)) / vec2(_1046)) * _1040)) / _1043, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1095), _1084) + ((((((_1105 * 0.5) + vec2(0.5)) * (_1096 - 2.0)) + vec2(1.0)) / vec2(_1096)) * _1095)) / _1043, 0.0).xyz, vec3(_528 - _530));
    }
    else
    {
        vec3 _1038;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _996 = _524 * _524;
                _1038 = (((ambientCube[int(_524.x < 0.0)] * _996.x) + (ambientCube[(_524.y < 0.0) ? 3 : 2] * _996.y)) + (ambientCube[(_524.z < 0.0) ? 5 : 4] * _996.z)).xyz;
                break;
            }
            float _1025 = _524.y;
            float _1030 = _380 * _380;
            _1038 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1025, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1030, 0.0199999995529651641845703125 + _1030, _1025)));
            break;
        } while(false);
        _1127 = _1038;
    }
    vec3 _1149 = ((_522 * _382) * _456) + ((mix(_1127 * _957, _720.xyz * mix(1.0, _957, clamp(_380 * 2.0, 0.0, 1.0)), vec3(_720.w)) * ((_384 * _970.x) + vec3(_970.y * _976))) * clamp((pow(_386 + _456, exp2(((-16.0) * _380) - 1.0)) - 1.0) + _456, 0.0, 1.0));
    vec3 _1152 = normalize(sunDirection);
    vec3 _1668;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1571;
        do
        {
            vec3 _1167 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1168 = dFdx(_1167);
            vec3 _1169 = dFdy(_1167);
            if (shadowsEnabled == 0)
            {
                _1571 = 0.0;
                break;
            }
            float _1175 = dot(_276, _1152);
            if (_1175 <= 0.0)
            {
                _1571 = 1.0;
                break;
            }
            float _1179 = _1167.z;
            if (_1179 > 1.0)
            {
                _1571 = 0.0;
                break;
            }
            float _1186 = 1.0 - (20.0 * shadowTexel);
            vec2 _1190 = _1167.xy - vec2(0.5);
            vec2 _1195 = abs((_1190 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1199 = max(_1195.x, _1195.y) * 2.0;
            bool _1206;
            if (_1199 >= _1186)
            {
                _1206 = shadowCount > 1;
            }
            else
            {
                _1206 = false;
            }
            float _1220;
            if (_1206)
            {
                vec2 _1215 = abs((_1190 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1220 = max(_1215.x, _1215.y) * 2.0;
            }
            else
            {
                _1220 = _1199;
            }
            bool _1228;
            if (_1220 >= _1186)
            {
                _1228 = shadowCount > 2;
            }
            else
            {
                _1228 = false;
            }
            float _1242;
            if (_1228)
            {
                vec2 _1237 = abs((_1190 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1242 = max(_1237.x, _1237.y) * 2.0;
            }
            else
            {
                _1242 = _1220;
            }
            bool _1250;
            if (_1242 >= _1186)
            {
                _1250 = shadowCount > 3;
            }
            else
            {
                _1250 = false;
            }
            float _1264;
            if (_1250)
            {
                vec2 _1259 = abs((_1190 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1264 = max(_1259.x, _1259.y) * 2.0;
            }
            else
            {
                _1264 = _1242;
            }
            int _1265 = _1250 ? 3 : (_1228 ? 2 : int(_1206));
            if (_1264 >= _1186)
            {
                _1571 = 0.0;
                break;
            }
            float _1274 = _1168.x;
            float _1275 = _1169.y;
            float _1277 = _1168.y;
            float _1278 = _1169.x;
            float _1281 = _1168.z;
            float _1283 = _1169.z;
            float _1299 = min(max(sqrt(1.0 - min(_1175 * _1175, 1.0)) / _1175, ((length(vec2((_1281 * _1275) - (_1277 * _1283), (_1274 * _1283) - (_1281 * _1278))) / max(abs((_1274 * _1275) - (_1277 * _1278)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1303 = bvec3(abs(_1152.y) > 0.9900000095367431640625);
            vec3 _1306 = normalize(cross(vec3(_1303.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1303.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1303.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1152));
            vec2 _1325 = _1168.xy;
            vec3 _1329 = vec3(_1325 * shadowAreas[_1265].x, _1281);
            vec2 _1330 = _1169.xy;
            vec3 _1334 = vec3(_1330 * shadowAreas[_1265].x, _1283);
            float _1342 = 1.0 + (2.5 * _1299);
            float _1344 = shadowTexel * 0.75;
            vec2 _1346 = ((vec2(dot(_276, _1306), dot(_276, cross(_1152, _1306))) * 1.5) * clamp(_1299 * 0.25, 0.0, 1.0)) * shadowTexel;
            float _1348 = _1179 - ((shadowTexelDepth / shadowAreas[_1265].x) * _1342);
            vec2 _1356 = abs(_1329.xy) + abs(_1334.xy);
            float _1360 = max(max(_1356.x, _1356.y), 1.0000000116860974230803549289703e-07);
            float _1361 = 10.0 * shadowTexel;
            float _1363 = min(1.0, _1361 / _1360);
            float _1364 = 0.560000002384185791015625 * _1363;
            vec3 _1365 = _1329 * _1364;
            float _1366 = 0.189999997615814208984375 * _1363;
            vec3 _1367 = _1329 * _1366;
            vec3 _1368 = _1334 * _1364;
            vec3 _1369 = _1334 * _1366;
            float _1371 = shadowTexel * (-0.75);
            vec3 _1372 = vec3(_1371, _1371, 0.0);
            vec3 _1373 = (_1367 + _1368) + _1372;
            vec2 _1377 = vec2(float(_1265 - 2 * (_1265 / 2)), float(_1265 / 2)) + vec3(vec3(((_1190 * shadowAreas[_1265].x) + vec2(0.5)) + shadowAreas[_1265].yz, _1179).xy + _1346, _1348).xy;
            vec3 _1389 = vec3(_1344, _1371, 0.0);
            vec3 _1390 = (_1365 - _1369) + _1389;
            vec3 _1403 = vec3(_1371, _1344, 0.0);
            vec3 _1404 = (_1369 - _1365) + _1403;
            vec3 _1416 = vec3(_1344, _1344, 0.0);
            vec3 _1418 = (_1416 - _1367) - _1368;
            float _1431 = 2.5 * shadowTexel;
            float _1433 = shadowTexel * 0.3125;
            float _1442 = clamp(((((((textureLod(shadowMap, vec3((_1377 + _1373.xy) * shadowSpace, _1348 + min(_1373.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1377 + _1390.xy) * shadowSpace, _1348 + min(_1390.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1377 + _1404.xy) * shadowSpace, _1348 + min(_1404.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1377 + _1418.xy) * shadowSpace, _1348 + min(_1418.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1431 / clamp(1.5 * _1360, _1433, _1431), shadowSharpness)) + 0.5, 0.0, 1.0);
            float _1446 = clamp(((_1264 - _1186) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _1569;
            if (_1446 > 0.0)
            {
                int _1450 = _1265 + 1;
                float _1567;
                if (_1450 < shadowCount)
                {
                    vec3 _1470 = vec3(_1325 * shadowAreas[_1450].x, _1281);
                    vec3 _1474 = vec3(_1330 * shadowAreas[_1450].x, _1283);
                    float _1484 = _1179 - ((shadowTexelDepth / shadowAreas[_1450].x) * _1342);
                    vec2 _1492 = abs(_1470.xy) + abs(_1474.xy);
                    float _1496 = max(max(_1492.x, _1492.y), 1.0000000116860974230803549289703e-07);
                    float _1498 = min(1.0, _1361 / _1496);
                    float _1499 = 0.560000002384185791015625 * _1498;
                    vec3 _1500 = _1470 * _1499;
                    float _1501 = 0.189999997615814208984375 * _1498;
                    vec3 _1502 = _1470 * _1501;
                    vec3 _1503 = _1474 * _1499;
                    vec3 _1504 = _1474 * _1501;
                    vec3 _1506 = (_1502 + _1503) + _1372;
                    vec2 _1510 = vec2(float(_1450 - 2 * (_1450 / 2)), float(_1450 / 2)) + vec3(vec3(((_1190 * shadowAreas[_1450].x) + vec2(0.5)) + shadowAreas[_1450].yz, _1179).xy + _1346, _1484).xy;
                    vec3 _1520 = (_1500 - _1504) + _1389;
                    vec3 _1533 = (_1504 - _1500) + _1403;
                    vec3 _1546 = (_1416 - _1502) - _1503;
                    _1567 = clamp(((((((textureLod(shadowMap, vec3((_1510 + _1506.xy) * shadowSpace, _1484 + min(_1506.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1510 + _1520.xy) * shadowSpace, _1484 + min(_1520.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1510 + _1533.xy) * shadowSpace, _1484 + min(_1533.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1510 + _1546.xy) * shadowSpace, _1484 + min(_1546.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1431 / clamp(1.5 * _1496, _1433, _1431), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _1567 = 1.0;
                }
                _1569 = mix(_1442, _1567, _1446);
            }
            else
            {
                _1569 = _1442;
            }
            _1571 = 1.0 - _1569;
            break;
        } while(false);
        float _1618;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1618 = 1.0;
                break;
            }
            vec2 _1595 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1597 = abs(_1595 - vec2(0.5));
            _1618 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1595, 0.0).x, clamp((0.5 - max(_1597.x, _1597.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _1621 = clamp(dot(_366, _1152), 0.0, 1.0);
        vec3 _1623 = normalize(_1152 + _280);
        float _1625 = clamp(dot(_366, _1623), 0.0, 1.0);
        float _1628 = _380 * _380;
        float _1629 = _1628 * _1628;
        float _1633 = (((_1625 * _1629) - _1625) * _1625) + 1.0;
        float _1635 = _1628 / clamp(_1628, 0.0, 1.0);
        float _1641 = 1.0 - _1629;
        _1668 = _1149 + (((sunColor * _1621) * (_382 + ((_384 + ((vec3(_976) - _384) * pow(1.0 - clamp(dot(_280, _1623), 0.0, 1.0), 5.0))) * min((((_1629 / (_1633 * _1633)) * _1635) * _1635) * (0.5 / max((_1621 * sqrt(((_386 * _386) * _1641) + _1629)) + (_386 * sqrt(((_1621 * _1621) * _1641) + _1629)), 9.9999997473787516355514526367188e-05)), 64.0)))) * ((1.0 - _1571) * _1618));
    }
    else
    {
        _1668 = _1149;
    }
    vec3 _1670;
    _1670 = _1668;
    vec3 _1671;
    int _1673 = 0;
    for (;;)
    {
        bool _1683;
        if (_1673 < 32)
        {
            _1683 = _1673 < lightCount;
        }
        else
        {
            _1683 = false;
        }
        if (_1683)
        {
            int _1695 = int(lightColor[_1673].w);
            int _1696 = _1695 & 3;
            int _1699 = ((_1695 >> 2) & 15) - 1;
            bvec3 _1709 = bvec3((_1695 & 64) != 0);
            vec3 _1710 = vec3(_1709.x ? vec3(0.0).x : _382.x, _1709.y ? vec3(0.0).y : _382.y, _1709.z ? vec3(0.0).z : _382.z);
            vec3 _2181;
            do
            {
                if (_1696 == 2)
                {
                    vec3 _1964;
                    do
                    {
                        vec3 _1718 = lightPlace[_1673].xyz - pass_TEXCOORD0;
                        float _1719 = dot(_1718, lightAim[_1673].xyz);
                        float _1721 = dot(_1718, _1718);
                        bool _1727;
                        if ((-_1719) > 0.0)
                        {
                            _1727 = _1721 > (lightPlace[_1673].w * lightPlace[_1673].w);
                        }
                        else
                        {
                            _1727 = true;
                        }
                        if (_1727)
                        {
                            _1964 = vec3(0.0);
                            break;
                        }
                        vec3 _1734 = normalize(cross(lightAim[_1673].xyz, lightSide[_1673].xyz)) * lightSide[_1673].w;
                        vec3 _1735 = lightPlace[_1673].xyz - lightSide[_1673].xyz;
                        vec3 _1738 = normalize((_1735 - _1734) - pass_TEXCOORD0);
                        vec3 _1739 = lightPlace[_1673].xyz + lightSide[_1673].xyz;
                        vec3 _1742 = normalize((_1739 - _1734) - pass_TEXCOORD0);
                        vec3 _1745 = normalize((_1739 + _1734) - pass_TEXCOORD0);
                        vec3 _1748 = normalize((_1735 + _1734) - pass_TEXCOORD0);
                        float _1750 = dot(_1738, _1742);
                        float _1751 = abs(_1750);
                        float _1759 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1751)) * _1751)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1751) * _1751));
                        float _1770;
                        if (_1750 > 0.0)
                        {
                            _1770 = _1759;
                        }
                        else
                        {
                            _1770 = (0.5 * inversesqrt(max(1.0 - (_1750 * _1750), 1.0000000116860974230803549289703e-07))) - _1759;
                        }
                        float _1773 = dot(_1742, _1745);
                        float _1774 = abs(_1773);
                        float _1782 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1774)) * _1774)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1774) * _1774));
                        float _1793;
                        if (_1773 > 0.0)
                        {
                            _1793 = _1782;
                        }
                        else
                        {
                            _1793 = (0.5 * inversesqrt(max(1.0 - (_1773 * _1773), 1.0000000116860974230803549289703e-07))) - _1782;
                        }
                        float _1797 = dot(_1745, _1748);
                        float _1798 = abs(_1797);
                        float _1806 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1798)) * _1798)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1798) * _1798));
                        float _1817;
                        if (_1797 > 0.0)
                        {
                            _1817 = _1806;
                        }
                        else
                        {
                            _1817 = (0.5 * inversesqrt(max(1.0 - (_1797 * _1797), 1.0000000116860974230803549289703e-07))) - _1806;
                        }
                        float _1821 = dot(_1748, _1738);
                        float _1822 = abs(_1821);
                        float _1830 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1822)) * _1822)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1822) * _1822));
                        float _1841;
                        if (_1821 > 0.0)
                        {
                            _1841 = _1830;
                        }
                        else
                        {
                            _1841 = (0.5 * inversesqrt(max(1.0 - (_1821 * _1821), 1.0000000116860974230803549289703e-07))) - _1830;
                        }
                        vec3 _1843 = (((cross(_1738, _1742) * _1770) + (cross(_1742, _1745) * _1793)) + (cross(_1745, _1748) * _1817)) + (cross(_1748, _1738) * _1841);
                        vec3 _1850;
                        if (dot(_1843, _1718) < 0.0)
                        {
                            _1850 = -_1843;
                        }
                        else
                        {
                            _1850 = _1843;
                        }
                        float _1851 = length(_1850);
                        float _1859 = _1721 / (lightPlace[_1673].w * lightPlace[_1673].w);
                        float _1862 = clamp(1.0 - (_1859 * _1859), 0.0, 1.0);
                        float _1865 = (4.0 * length(lightSide[_1673].xyz)) * lightSide[_1673].w;
                        float _1872 = dot(_524, lightAim[_1673].xyz);
                        float _1879;
                        if (_1872 < (-0.001000000047497451305389404296875))
                        {
                            _1879 = _1719 / _1872;
                        }
                        else
                        {
                            _1879 = sqrt(_1721);
                        }
                        vec3 _1882 = (pass_TEXCOORD0 + (_524 * _1879)) - lightPlace[_1673].xyz;
                        vec3 _1897 = ((lightPlace[_1673].xyz + (lightSide[_1673].xyz * clamp(dot(_1882, lightSide[_1673].xyz) / max(dot(lightSide[_1673].xyz, lightSide[_1673].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_1734 * clamp(dot(_1882, _1734) / max(dot(_1734, _1734), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _1899 = max(length(_1897), 0.001000000047497451305389404296875);
                        vec3 _1901 = vec3(_1899);
                        vec3 _1909 = _1897 / _1901;
                        float _1916 = clamp(dot(_366, _1909), 0.0, 1.0);
                        vec3 _1918 = normalize(_1909 + _280);
                        float _1920 = clamp(dot(_366, _1918), 0.0, 1.0);
                        float _1923 = _380 * _380;
                        float _1924 = _1923 * _1923;
                        float _1928 = (((_1920 * _1924) - _1920) * _1920) + 1.0;
                        float _1931 = _1923 / clamp(_1923 + clamp((sqrt(_1865) * 0.25) / _1899, 0.0, 1.0), 0.0, 1.0);
                        float _1937 = 1.0 - _1924;
                        vec3 _1962 = (((((_1710 * lightColor[_1673].xyz) * max(((_1851 * _1851) + dot(_366, _1850)) / (_1851 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_1865, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_1673].xyz * clamp(dot((-_1897) / _1901, lightAim[_1673].xyz), 0.0, 1.0)) / vec3(max(_1899 * _1899, 0.00999999977648258209228515625))) * _1916) * ((_384 + ((vec3(_976) - _384) * pow(1.0 - clamp(dot(_280, _1918), 0.0, 1.0), 5.0))) * min((((_1924 / (_1928 * _1928)) * _1931) * _1931) * (0.5 / max((_1916 * sqrt(((_386 * _386) * _1937) + _1924)) + (_386 * sqrt(((_1916 * _1916) * _1937) + _1924)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _1862;
                        _1964 = _1962 * _1862;
                        break;
                    } while(false);
                    _2181 = _1964;
                    break;
                }
                vec3 _1965 = lightPlace[_1673].xyz - pass_TEXCOORD0;
                float _1966 = dot(_1965, _1965);
                bool _1967 = _1696 == 3;
                float _1974;
                if (_1967)
                {
                    _1974 = max(length(lightSide[_1673].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _1974 = 0.0;
                }
                float _1975 = lightPlace[_1673].w + _1974;
                if (_1966 > (_1975 * _1975))
                {
                    _2181 = vec3(0.0);
                    break;
                }
                vec3 _2026;
                float _2027;
                vec3 _2028;
                if (_1967)
                {
                    vec3 _1984 = lightSide[_1673].xyz / vec3(_1974);
                    float _1985 = dot(_1965, _1984);
                    float _1992 = max(sqrt(max(_1966 - (_1985 * _1985), 0.0)), max(lightAim[_1673].w, 0.0500000007450580596923828125));
                    vec3 _1996 = lightPlace[_1673].xyz + (_1984 * clamp(-_1985, -_1974, _1974));
                    vec3 _1997 = _1996 - pass_TEXCOORD0;
                    float _2013 = dot(lightSide[_1673].xyz, _524);
                    _2026 = lightPlace[_1673].xyz + (lightSide[_1673].xyz * clamp(((dot(_524, _1965) * _2013) - dot(_1965, lightSide[_1673].xyz)) / max(dot(lightSide[_1673].xyz, lightSide[_1673].xyz) - (_2013 * _2013), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _2027 = ((atan((_1974 + _1985) / _1992) + atan((_1974 - _1985) / _1992)) / ((2.0 * _1974) * _1992)) * max(dot(_1997, _1997), max(lightAim[_1673].w * lightAim[_1673].w, 0.00999999977648258209228515625));
                    _2028 = _1996;
                }
                else
                {
                    _2026 = lightPlace[_1673].xyz;
                    _2027 = 1.0;
                    _2028 = lightPlace[_1673].xyz;
                }
                vec3 _2029 = _2028 - pass_TEXCOORD0;
                float _2030 = dot(_2029, _2029);
                float _2032 = _2030 / (lightPlace[_1673].w * lightPlace[_1673].w);
                float _2035 = clamp(1.0 - (_2032 * _2032), 0.0, 1.0);
                vec3 _2042 = (lightColor[_1673].xyz * ((_2035 * _2035) / max(_2030, max(lightAim[_1673].w * lightAim[_1673].w, 0.00999999977648258209228515625)))) * _2027;
                vec3 _2045 = _2029 * inversesqrt(max(_2030, 9.9999999747524270787835121154785e-07));
                vec3 _2058;
                if (_1696 == 1)
                {
                    float _2055 = clamp((dot(-_2045, lightAim[_1673].xyz) - lightSide[_1673].x) * lightSide[_1673].y, 0.0, 1.0);
                    _2058 = _2042 * (_2055 * _2055);
                }
                else
                {
                    _2058 = _2042;
                }
                bool _2063;
                if (lightAim[_1673].w <= 0.0)
                {
                    _2063 = _1696 != 3;
                }
                else
                {
                    _2063 = false;
                }
                if (_2063)
                {
                    float _2067 = clamp(dot(_366, _2045), 0.0, 1.0);
                    vec3 _2069 = normalize(_2045 + _280);
                    float _2071 = clamp(dot(_366, _2069), 0.0, 1.0);
                    float _2074 = _380 * _380;
                    float _2075 = _2074 * _2074;
                    float _2079 = (((_2071 * _2075) - _2071) * _2071) + 1.0;
                    float _2081 = _2074 / clamp(_2074, 0.0, 1.0);
                    float _2087 = 1.0 - _2075;
                    _2181 = (_2058 * _2067) * (_1710 + ((_384 + ((vec3(_976) - _384) * pow(1.0 - clamp(dot(_280, _2069), 0.0, 1.0), 5.0))) * min((((_2075 / (_2079 * _2079)) * _2081) * _2081) * (0.5 / max((_2067 * sqrt(((_386 * _386) * _2087) + _2075)) + (_386 * sqrt(((_2067 * _2067) * _2087) + _2075)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _2112 = _2026 - pass_TEXCOORD0;
                vec3 _2115 = (_524 * dot(_2112, _524)) - _2112;
                vec3 _2122 = _2112 + (_2115 * clamp(lightAim[_1673].w * inversesqrt(max(dot(_2115, _2115), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _2124 = max(length(_2122), 0.001000000047497451305389404296875);
                vec3 _2130 = _2122 / vec3(_2124);
                float _2135 = clamp(dot(_366, _2130), 0.0, 1.0);
                vec3 _2137 = normalize(_2130 + _280);
                float _2139 = clamp(dot(_366, _2137), 0.0, 1.0);
                float _2142 = _380 * _380;
                float _2143 = _2142 * _2142;
                float _2147 = (((_2139 * _2143) - _2139) * _2139) + 1.0;
                float _2150 = _2142 / clamp(_2142 + clamp((lightAim[_1673].w * 0.5) / _2124, 0.0, 1.0), 0.0, 1.0);
                float _2156 = 1.0 - _2143;
                _2181 = ((_2058 * clamp(dot(_366, _2045), 0.0, 1.0)) * _1710) + ((_2058 * _2135) * ((_384 + ((vec3(_976) - _384) * pow(1.0 - clamp(dot(_280, _2137), 0.0, 1.0), 5.0))) * min((((_2143 / (_2147 * _2147)) * _2150) * _2150) * (0.5 / max((_2135 * sqrt(((_386 * _386) * _2156) + _2143)) + (_386 * sqrt(((_2135 * _2135) * _2156) + _2143)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _2187;
            if (_1699 >= 0)
            {
                _2187 = any(greaterThan(_2181, vec3(0.0)));
            }
            else
            {
                _2187 = false;
            }
            vec3 _2369;
            if (_2187)
            {
                float _2367;
                do
                {
                    vec3 _2194 = pass_TEXCOORD0 - lightPlace[_1673].xyz;
                    float _2203 = ((2.0 * lightShadowPlace[_1699].w) * length(_2194)) / (lightShadowPlace[_1699].z / lightShadowTexel);
                    vec3 _2213 = _2194 + ((_366 * _2203) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_366, -normalize(_2194)), 0.0, 1.0)))));
                    bool _2219;
                    if (_1696 != 0)
                    {
                        _2219 = _1696 == 3;
                    }
                    else
                    {
                        _2219 = true;
                    }
                    vec3 _2297;
                    vec2 _2298;
                    if (_2219)
                    {
                        int _2288;
                        vec3 _2289;
                        do
                        {
                            vec3 _2237 = abs(_2213);
                            float _2238 = _2237.x;
                            float _2239 = _2237.y;
                            bool _2245;
                            if (_2238 >= _2239)
                            {
                                _2245 = _2238 >= _2237.z;
                            }
                            else
                            {
                                _2245 = false;
                            }
                            if (_2245)
                            {
                                bool _2249 = _2213.x > 0.0;
                                float _2257;
                                if (_2249)
                                {
                                    _2257 = _2213.z;
                                }
                                else
                                {
                                    _2257 = -_2213.z;
                                }
                                _2288 = _2249 ? 0 : 1;
                                _2289 = vec3(_2257, _2213.y, _2238);
                                break;
                            }
                            float _2260 = _2237.z;
                            if (_2239 >= _2260)
                            {
                                bool _2265 = _2213.y > 0.0;
                                float _2273;
                                if (_2265)
                                {
                                    _2273 = _2213.x;
                                }
                                else
                                {
                                    _2273 = -_2213.x;
                                }
                                _2288 = _2265 ? 2 : 3;
                                _2289 = vec3(_2273, _2213.z, _2239);
                                break;
                            }
                            bool _2277 = _2213.z > 0.0;
                            float _2285;
                            if (_2277)
                            {
                                _2285 = -_2213.x;
                            }
                            else
                            {
                                _2285 = _2213.x;
                            }
                            _2288 = _2277 ? 4 : 5;
                            _2289 = vec3(_2285, _2213.y, _2260);
                            break;
                        } while(false);
                        _2297 = _2289;
                        _2298 = lightShadowPlace[_1699].xy + (vec2(float(_2288 - 3 * (_2288 / 3)), float(_2288 / 3)) * lightShadowPlace[_1699].z);
                    }
                    else
                    {
                        bvec3 _2226 = bvec3(abs(lightAim[_1673].y) > 0.9900000095367431640625);
                        vec3 _2229 = normalize(cross(lightAim[_1673].xyz, vec3(_2226.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _2226.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _2226.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _2297 = vec3(dot(_2213, _2229), dot(_2213, cross(_2229, lightAim[_1673].xyz)), dot(_2213, lightAim[_1673].xyz));
                        _2298 = lightShadowPlace[_1699].xy;
                    }
                    if (_2297.z <= 0.0500000007450580596923828125)
                    {
                        _2367 = 1.0;
                        break;
                    }
                    vec2 _2308 = ((_2297.xy / vec2(_2297.z * lightShadowPlace[_1699].w)) * 0.5) + vec2(0.5);
                    bool _2316;
                    if (!any(lessThan(_2308, vec2(0.0))))
                    {
                        _2316 = any(greaterThan(_2308, vec2(1.0)));
                    }
                    else
                    {
                        _2316 = true;
                    }
                    if (_2316)
                    {
                        _2367 = 1.0;
                        break;
                    }
                    float _2326 = (lightPlace[_1673].w / (lightPlace[_1673].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_2297.z - (_2203 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _2327 = vec2(lightShadowTexel);
                    vec2 _2328 = _2298 + _2327;
                    vec2 _2331 = (_2298 + vec2(lightShadowPlace[_1699].z)) - _2327;
                    vec2 _2333 = _2298 + (_2308 * lightShadowPlace[_1699].z);
                    float _2334 = lightShadowTexel * 1.7000000476837158203125;
                    float _2342;
                    _2342 = textureLod(lightShadowMap, vec3(clamp(_2333, _2328, _2331), _2326), 0.0) * 1.5;
                    for (int _2345 = 0; _2345 < 8; )
                    {
                        float _2351 = (float(_2345) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _2342 += textureLod(lightShadowMap, vec3(clamp(_2333 + ((vec2(cos(_2351), sin(_2351)) * (((_2345 - 2 * (_2345 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _2334), _2328, _2331), _2326), 0.0);
                        _2345++;
                        continue;
                    }
                    _2367 = _2342 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _2369 = _2181 * _2367;
            }
            else
            {
                _2369 = _2181;
            }
            _1671 = _1670 + _2369;
            _1670 = _1671;
            _1673++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2388;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2381 = texture(texture5, pass_TEXCOORD1).xyz;
        _2388 = surfaceGlow.xyz * (_2381 * ((_2381 * ((_2381 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2388 = surfaceGlow.xyz;
    }
    vec3 _2392 = (_1670 + _2388) * exposure;
    vec3 _2464;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2464 = _2392;
            break;
        }
        float _2401 = max(length(_387), 0.001000000047497451305389404296875);
        float _2403 = dot(_387, sunDirection) / _2401;
        float _2406 = airAhead * airAhead;
        float _2412 = inversesqrt(max((1.0 + _2406) - ((2.0 * airAhead) * _2403), 9.9999997473787516355514526367188e-05));
        float _2441 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2444 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2445 = _2444 - _2441;
        float _2459;
        if (abs(_2445) > 0.001000000047497451305389404296875)
        {
            _2459 = (exp(-_2441) - exp(-_2444)) / _2445;
        }
        else
        {
            _2459 = exp(-_2441);
        }
        _2464 = mix(((airEven * (1.0 + (_2403 * _2403))) + (airForward * ((((1.0 - _2406) * _2412) * _2412) * _2412))) + airAround, _2392, exp((-airHides) * (_2401 * _2459)));
        break;
    } while(false);
    vec3 _2502;
    if (isUnbounded != 0)
    {
        _2502 = _2464;
    }
    else
    {
        vec3 _2501;
        do
        {
            float _2477 = max(_2464.x, max(_2464.y, _2464.z));
            if (_2477 < 0.7599999904632568359375)
            {
                _2501 = _2464;
                break;
            }
            float _2483 = 1.0 - (0.0576000027358531951904296875 / (_2477 + (-0.519999980926513671875)));
            _2501 = mix(mix(vec3(_2483), (_2464 * _2483) / vec3(_2477), vec3(1.0 / ((0.1500000059604644775390625 * (_2477 - _2483)) + 1.0))), mix(_2464, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2464, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2464)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2502 = _2501;
    }
    vec3 _2573;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2573 = _2502;
            break;
        }
        vec2 _2510 = _387.xz;
        float _2515 = sqrt(dot(_2510, _2510) * dot(sunDirection.xz, sunDirection.xz));
        float _2523;
        if (_2515 > 9.9999997473787516355514526367188e-05)
        {
            _2523 = clamp(dot(_2510, sunDirection.xz) / _2515, 0.0, 1.0);
        }
        else
        {
            _2523 = 0.0;
        }
        float _2550 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2553 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2554 = _2553 - _2550;
        float _2568;
        if (abs(_2554) > 0.001000000047497451305389404296875)
        {
            _2568 = (exp(-_2550) - exp(-_2553)) / _2554;
        }
        else
        {
            _2568 = exp(-_2550);
        }
        _2573 = mix(mix(fogColor, fogSunColor, vec3(_2523)) + (fogGlow * pow(clamp(dot(normalize(_387), sunDirection), 0.0, 1.0), 12.0)), _2502, vec3(exp(((-fogThickness) * length(_387)) * _2568)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2573, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _260);
}
