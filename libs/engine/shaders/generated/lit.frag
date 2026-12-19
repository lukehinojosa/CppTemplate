// Made from lit.frag.hlsl by tools/build_shaders.py; edit that file instead. 4e5d9c70f7df3dab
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
in vec4 pass_TEXCOORD2;
in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _253 = texture(texture0, pass_TEXCOORD1);
    vec4 _257 = (_253 * colDiffuse) * pass_TEXCOORD2;
    float _258 = _257.w;
    if (_258 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _264 = _257.xyz;
    vec3 _269 = _264 * ((_264 * ((_264 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _274 = normalize(pass_TEXCOORD3);
    vec3 _278 = normalize(viewPos - pass_TEXCOORD0);
    float _291;
    if ((surfaceMaps & 1) != 0)
    {
        _291 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _291 = surfaceNumbers.x;
    }
    float _302;
    if ((surfaceMaps & 4) != 0)
    {
        _302 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _302 = surfaceNumbers.y;
    }
    float _312;
    if ((surfaceMaps & 8) != 0)
    {
        _312 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _312 = 1.0;
    }
    vec3 _364;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _327 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _328 = dFdx(pass_TEXCOORD0);
        vec2 _330 = dFdx(pass_TEXCOORD1);
        vec2 _331 = dFdy(pass_TEXCOORD1);
        vec3 _332 = cross(dFdy(pass_TEXCOORD0), _274);
        vec3 _333 = cross(_274, _328);
        vec3 _338 = (_332 * _330.x) + (_333 * _331.x);
        vec3 _343 = (_332 * _330.y) + (_333 * _331.y);
        float _352 = inversesqrt(max(max(dot(_338, _338), dot(_343, _343)), 9.9999996826552253889678874634872e-21)) * ((dot(_328, _332) < 0.0) ? (-1.0) : 1.0);
        _364 = normalize((((_338 * _352) * _327.x) - ((_343 * _352) * _327.y)) + (_274 * _327.z));
    }
    else
    {
        _364 = _274;
    }
    float _365 = clamp(_302, 0.07999999821186065673828125, 1.0);
    vec3 _366 = dFdx(_364);
    vec3 _367 = dFdy(_364);
    float _372 = _365 * _365;
    float _378 = sqrt(sqrt(clamp((_372 * _372) + min(0.25 * (dot(_366, _366) + dot(_367, _367)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _380 = _269 * (1.0 - _291);
    vec3 _382 = mix(vec3(0.039999999105930328369140625), _269, vec3(_291));
    float _384 = max(dot(_364, _278), 0.001000000047497451305389404296875);
    vec3 _385 = pass_TEXCOORD0 - viewPos;
    float _388 = dot(_385, viewForward);
    float _446;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _446 = 1.0;
            break;
        }
        vec2 _403 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _404 = floor(_403);
        vec2 _405 = _403 - _404;
        float _407;
        float _410;
        _407 = 0.0;
        _410 = 0.0;
        for (int _412 = 0; _412 < 4; )
        {
            vec2 _420 = vec2(float(_412 - 2 * (_412 / 2)), float(_412 / 2));
            vec4 _429 = textureLod(nookMap, ((_404 + _420) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _431 = mix(vec2(1.0) - _405, _405, _420);
            float _442 = ((_431.x * _431.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_429.y - _388) / max(_388, 0.100000001490116119384765625)));
            _407 += _442;
            _410 += (_429.x * _442);
            _412++;
            continue;
        }
        _446 = _410 / _407;
        break;
    } while(false);
    bool _448 = (surfaceMaps & 32) != 0;
    float _453;
    if (_448)
    {
        _453 = mix(1.0, _446, 0.5);
    }
    else
    {
        _453 = _446;
    }
    float _454 = min(_312, _453);
    vec3 _455 = _364 * _364;
    bool _457 = _364.x < 0.0;
    bool _464 = _364.y < 0.0;
    bool _472 = _364.z < 0.0;
    vec3 _479 = (((ambientCube[int(_457)] * _455.x) + (ambientCube[_464 ? 3 : 2] * _455.y)) + (ambientCube[_472 ? 5 : 4] * _455.z)).xyz;
    vec3 _520;
    if (_448)
    {
        vec3 _486 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _487 = _274 * _274;
        _520 = ((_486 * _486) * bakedRange) * clamp(_479 / max((((ambientCube[int(_274.x < 0.0)] * _487.x) + (ambientCube[(_274.y < 0.0) ? 3 : 2] * _487.y)) + (ambientCube[(_274.z < 0.0) ? 5 : 4] * _487.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _520 = _479;
    }
    vec3 _522 = reflect(-_278, _364);
    float _526 = clamp((_378 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _528 = min(floor(_526), 4.0);
    vec4 _530;
    _530 = vec4(0.0);
    vec4 _531;
    int _533 = 0;
    for (;;)
    {
        bool _543;
        if (_533 < 4)
        {
            _543 = _533 < roomCount;
        }
        else
        {
            _543 = false;
        }
        if (_543)
        {
            vec3 _552 = roomHigh[_533].xyz - pass_TEXCOORD0;
            vec3 _553 = min(pass_TEXCOORD0 - roomLow[_533].xyz, _552);
            float _559 = min(_553.x, min(_553.y, _553.z)) + 0.0500000007450580596923828125;
            float _564 = clamp(_559 * 2.857142925262451171875, 0.0, 1.0) + ((_559 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_564 <= 0.0)
            {
                _531 = _530;
                int _534 = _533 + 1;
                _530 = _531;
                _533 = _534;
                continue;
            }
            float _568 = _522.x;
            float _575;
            if (_568 < 0.0)
            {
                _575 = min(_568, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _575 = max(_568, 9.9999997473787516355514526367188e-06);
            }
            float _576 = _522.y;
            float _583;
            if (_576 < 0.0)
            {
                _583 = min(_576, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _583 = max(_576, 9.9999997473787516355514526367188e-06);
            }
            float _584 = _522.z;
            float _591;
            if (_584 < 0.0)
            {
                _591 = min(_584, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _591 = max(_584, 9.9999997473787516355514526367188e-06);
            }
            vec3 _592 = vec3(_575, _583, _591);
            vec3 _596 = max((roomLow[_533].xyz - pass_TEXCOORD0) / _592, _552 / _592);
            vec3 _609 = normalize((pass_TEXCOORD0 + (_592 * max(min(_596.x, min(_596.y, _596.z)), 0.0))) - roomPlace[_533].xyz);
            float _611 = exp2(-_528);
            vec2 _614 = vec2(2.0, reflectionRows);
            float _617 = reflectionSize * _611;
            vec3 _627 = _609 / vec3((abs(_609.x) + abs(_609.y)) + abs(_609.z));
            vec2 _634 = vec2((_627.x < 0.0) ? (-1.0) : 1.0, (_627.z < 0.0) ? (-1.0) : 1.0);
            bool _636 = _627.y >= 0.0;
            vec2 _645;
            if (_636)
            {
                _645 = _627.xz;
            }
            else
            {
                _645 = (vec2(1.0) - abs(_627.zx)) * _634;
            }
            float _655 = float(_533);
            float _666 = exp2((-1.0) - _528);
            float _667 = reflectionSize * _666;
            vec2 _676;
            if (_636)
            {
                _676 = _627.xz;
            }
            else
            {
                _676 = (vec2(1.0) - abs(_627.zx)) * _634;
            }
            vec3 _697 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _611), _655) + ((((((_645 * 0.5) + vec2(0.5)) * (_617 - 2.0)) + vec2(1.0)) / vec2(_617)) * _611)) / _614, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _666), _655) + ((((((_676 * 0.5) + vec2(0.5)) * (_667 - 2.0)) + vec2(1.0)) / vec2(_667)) * _666)) / _614, 0.0).xyz, vec3(_526 - _528));
            _531 = _530 + (vec4(_697, 1.0) * _564);
            int _534 = _533 + 1;
            _530 = _531;
            _533 = _534;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _718;
    if (_530.w > 0.0)
    {
        _718 = vec4(_530.xyz / vec3(_530.w), clamp(_530.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _718 = vec4(0.0);
    }
    vec4 _720;
    _720 = vec4(0.0);
    vec4 _721;
    int _723 = 0;
    for (;;)
    {
        bool _733;
        if (_723 < 4)
        {
            _733 = _723 < roomCount;
        }
        else
        {
            _733 = false;
        }
        if (_733)
        {
            vec3 _742 = roomHigh[_723].xyz - pass_TEXCOORD0;
            vec3 _743 = min(pass_TEXCOORD0 - roomLow[_723].xyz, _742);
            float _749 = min(_743.x, min(_743.y, _743.z)) + 0.0500000007450580596923828125;
            float _754 = clamp(_749 * 2.857142925262451171875, 0.0, 1.0) + ((_749 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_754 <= 0.0)
            {
                _721 = _720;
                int _724 = _723 + 1;
                _720 = _721;
                _723 = _724;
                continue;
            }
            float _763;
            if (_457)
            {
                _763 = min(_364.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _763 = max(_364.x, 9.9999997473787516355514526367188e-06);
            }
            float _769;
            if (_464)
            {
                _769 = min(_364.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _769 = max(_364.y, 9.9999997473787516355514526367188e-06);
            }
            float _775;
            if (_472)
            {
                _775 = min(_364.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _775 = max(_364.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _776 = vec3(_763, _769, _775);
            vec3 _780 = max((roomLow[_723].xyz - pass_TEXCOORD0) / _776, _742 / _776);
            vec3 _793 = normalize((pass_TEXCOORD0 + (_776 * max(min(_780.x, min(_780.y, _780.z)), 0.0))) - roomPlace[_723].xyz);
            float _799 = reflectionSize * 0.03125;
            vec3 _809 = _793 / vec3((abs(_793.x) + abs(_793.y)) + abs(_793.z));
            vec2 _827;
            if (_809.y >= 0.0)
            {
                _827 = _809.xz;
            }
            else
            {
                _827 = (vec2(1.0) - abs(_809.zx)) * vec2((_809.x < 0.0) ? (-1.0) : 1.0, (_809.z < 0.0) ? (-1.0) : 1.0);
            }
            _721 = _720 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_723)) + ((((((_827 * 0.5) + vec2(0.5)) * (_799 - 2.0)) + vec2(1.0)) / vec2(_799)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _754);
            int _724 = _723 + 1;
            _720 = _721;
            _723 = _724;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _864;
    if (_720.w > 0.0)
    {
        _864 = vec4(_720.xyz / vec3(_720.w), clamp(_720.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _864 = vec4(0.0);
    }
    bool _867 = skyRow >= 0;
    bool _873;
    if (_867)
    {
        _873 = bakedRange <= 0.0;
    }
    else
    {
        _873 = false;
    }
    vec3 _946;
    if (_873)
    {
        float _903 = reflectionSize * 0.03125;
        vec3 _910 = _364 / vec3((abs(_364.x) + abs(_364.y)) + abs(_364.z));
        vec2 _928;
        if (_910.y >= 0.0)
        {
            _928 = _910.xz;
        }
        else
        {
            _928 = (vec2(1.0) - abs(_910.zx)) * vec2((_910.x < 0.0) ? (-1.0) : 1.0, (_910.z < 0.0) ? (-1.0) : 1.0);
        }
        _946 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_928 * 0.5) + vec2(0.5)) * (_903 - 2.0)) + vec2(1.0)) / vec2(_903)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _897;
        do
        {
            if (bakedRange > 0.0)
            {
                _897 = _479;
                break;
            }
            _897 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_364.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _364.y)));
            break;
        } while(false);
        _946 = _897;
    }
    float _955 = clamp(dot(_520, vec3(0.333000004291534423828125)) / max(dot(mix(_946, _864.xyz, vec3(_864.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _957 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _378) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _958 = _957.x;
    vec2 _968 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_958 * _958, exp2((-9.27999973297119140625) * _384)) * _958) + _957.y)) + _957.zw;
    float _974 = clamp(50.0 * _382.y, 0.0, 1.0);
    bool _983;
    if (_867)
    {
        _983 = bakedRange <= 0.0;
    }
    else
    {
        _983 = false;
    }
    vec3 _1125;
    if (_983)
    {
        float _1038 = exp2(-_528);
        vec2 _1041 = vec2(2.0, reflectionRows);
        float _1044 = reflectionSize * _1038;
        vec3 _1054 = _522 / vec3((abs(_522.x) + abs(_522.y)) + abs(_522.z));
        vec2 _1061 = vec2((_1054.x < 0.0) ? (-1.0) : 1.0, (_1054.z < 0.0) ? (-1.0) : 1.0);
        bool _1063 = _1054.y >= 0.0;
        vec2 _1072;
        if (_1063)
        {
            _1072 = _1054.xz;
        }
        else
        {
            _1072 = (vec2(1.0) - abs(_1054.zx)) * _1061;
        }
        float _1082 = float(skyRow);
        float _1093 = exp2((-1.0) - _528);
        float _1094 = reflectionSize * _1093;
        vec2 _1103;
        if (_1063)
        {
            _1103 = _1054.xz;
        }
        else
        {
            _1103 = (vec2(1.0) - abs(_1054.zx)) * _1061;
        }
        _1125 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1038), _1082) + ((((((_1072 * 0.5) + vec2(0.5)) * (_1044 - 2.0)) + vec2(1.0)) / vec2(_1044)) * _1038)) / _1041, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1093), _1082) + ((((((_1103 * 0.5) + vec2(0.5)) * (_1094 - 2.0)) + vec2(1.0)) / vec2(_1094)) * _1093)) / _1041, 0.0).xyz, vec3(_526 - _528));
    }
    else
    {
        vec3 _1036;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _994 = _522 * _522;
                _1036 = (((ambientCube[int(_522.x < 0.0)] * _994.x) + (ambientCube[(_522.y < 0.0) ? 3 : 2] * _994.y)) + (ambientCube[(_522.z < 0.0) ? 5 : 4] * _994.z)).xyz;
                break;
            }
            float _1023 = _522.y;
            float _1028 = _378 * _378;
            _1036 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1023, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1028, 0.0199999995529651641845703125 + _1028, _1023)));
            break;
        } while(false);
        _1125 = _1036;
    }
    vec3 _1147 = ((_520 * _380) * _454) + ((mix(_1125 * _955, _718.xyz * mix(1.0, _955, clamp(_378 * 2.0, 0.0, 1.0)), vec3(_718.w)) * ((_382 * _968.x) + vec3(_968.y * _974))) * clamp((pow(_384 + _454, exp2(((-16.0) * _378) - 1.0)) - 1.0) + _454, 0.0, 1.0));
    vec3 _1150 = normalize(sunDirection);
    vec3 _1666;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1569;
        do
        {
            vec3 _1165 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1166 = dFdx(_1165);
            vec3 _1167 = dFdy(_1165);
            if (shadowsEnabled == 0)
            {
                _1569 = 0.0;
                break;
            }
            float _1173 = dot(_274, _1150);
            if (_1173 <= 0.0)
            {
                _1569 = 1.0;
                break;
            }
            float _1177 = _1165.z;
            if (_1177 > 1.0)
            {
                _1569 = 0.0;
                break;
            }
            float _1184 = 1.0 - (20.0 * shadowTexel);
            vec2 _1188 = _1165.xy - vec2(0.5);
            vec2 _1193 = abs((_1188 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1197 = max(_1193.x, _1193.y) * 2.0;
            bool _1204;
            if (_1197 >= _1184)
            {
                _1204 = shadowCount > 1;
            }
            else
            {
                _1204 = false;
            }
            float _1218;
            if (_1204)
            {
                vec2 _1213 = abs((_1188 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1218 = max(_1213.x, _1213.y) * 2.0;
            }
            else
            {
                _1218 = _1197;
            }
            bool _1226;
            if (_1218 >= _1184)
            {
                _1226 = shadowCount > 2;
            }
            else
            {
                _1226 = false;
            }
            float _1240;
            if (_1226)
            {
                vec2 _1235 = abs((_1188 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1240 = max(_1235.x, _1235.y) * 2.0;
            }
            else
            {
                _1240 = _1218;
            }
            bool _1248;
            if (_1240 >= _1184)
            {
                _1248 = shadowCount > 3;
            }
            else
            {
                _1248 = false;
            }
            float _1262;
            if (_1248)
            {
                vec2 _1257 = abs((_1188 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1262 = max(_1257.x, _1257.y) * 2.0;
            }
            else
            {
                _1262 = _1240;
            }
            int _1263 = _1248 ? 3 : (_1226 ? 2 : int(_1204));
            if (_1262 >= _1184)
            {
                _1569 = 0.0;
                break;
            }
            float _1272 = _1166.x;
            float _1273 = _1167.y;
            float _1275 = _1166.y;
            float _1276 = _1167.x;
            float _1279 = _1166.z;
            float _1281 = _1167.z;
            float _1297 = min(max(sqrt(1.0 - min(_1173 * _1173, 1.0)) / _1173, ((length(vec2((_1279 * _1273) - (_1275 * _1281), (_1272 * _1281) - (_1279 * _1276))) / max(abs((_1272 * _1273) - (_1275 * _1276)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1301 = bvec3(abs(_1150.y) > 0.9900000095367431640625);
            vec3 _1304 = normalize(cross(vec3(_1301.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1301.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1301.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1150));
            vec2 _1323 = _1166.xy;
            vec3 _1327 = vec3(_1323 * shadowAreas[_1263].x, _1279);
            vec2 _1328 = _1167.xy;
            vec3 _1332 = vec3(_1328 * shadowAreas[_1263].x, _1281);
            float _1340 = 1.0 + (2.5 * _1297);
            float _1342 = shadowTexel * 0.75;
            vec2 _1344 = ((vec2(dot(_274, _1304), dot(_274, cross(_1150, _1304))) * 1.5) * clamp(_1297 * 0.25, 0.0, 1.0)) * shadowTexel;
            float _1346 = _1177 - ((shadowTexelDepth / shadowAreas[_1263].x) * _1340);
            vec2 _1354 = abs(_1327.xy) + abs(_1332.xy);
            float _1358 = max(max(_1354.x, _1354.y), 1.0000000116860974230803549289703e-07);
            float _1359 = 10.0 * shadowTexel;
            float _1361 = min(1.0, _1359 / _1358);
            float _1362 = 0.560000002384185791015625 * _1361;
            vec3 _1363 = _1327 * _1362;
            float _1364 = 0.189999997615814208984375 * _1361;
            vec3 _1365 = _1327 * _1364;
            vec3 _1366 = _1332 * _1362;
            vec3 _1367 = _1332 * _1364;
            float _1369 = shadowTexel * (-0.75);
            vec3 _1370 = vec3(_1369, _1369, 0.0);
            vec3 _1371 = (_1365 + _1366) + _1370;
            vec2 _1375 = vec2(float(_1263 - 2 * (_1263 / 2)), float(_1263 / 2)) + vec3(vec3(((_1188 * shadowAreas[_1263].x) + vec2(0.5)) + shadowAreas[_1263].yz, _1177).xy + _1344, _1346).xy;
            vec3 _1387 = vec3(_1342, _1369, 0.0);
            vec3 _1388 = (_1363 - _1367) + _1387;
            vec3 _1401 = vec3(_1369, _1342, 0.0);
            vec3 _1402 = (_1367 - _1363) + _1401;
            vec3 _1414 = vec3(_1342, _1342, 0.0);
            vec3 _1416 = (_1414 - _1365) - _1366;
            float _1429 = 2.5 * shadowTexel;
            float _1431 = shadowTexel * 0.3125;
            float _1440 = clamp(((((((textureLod(shadowMap, vec3((_1375 + _1371.xy) * shadowSpace, _1346 + min(_1371.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1375 + _1388.xy) * shadowSpace, _1346 + min(_1388.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1375 + _1402.xy) * shadowSpace, _1346 + min(_1402.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1375 + _1416.xy) * shadowSpace, _1346 + min(_1416.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1429 / clamp(1.5 * _1358, _1431, _1429), shadowSharpness)) + 0.5, 0.0, 1.0);
            float _1444 = clamp(((_1262 - _1184) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _1567;
            if (_1444 > 0.0)
            {
                int _1448 = _1263 + 1;
                float _1565;
                if (_1448 < shadowCount)
                {
                    vec3 _1468 = vec3(_1323 * shadowAreas[_1448].x, _1279);
                    vec3 _1472 = vec3(_1328 * shadowAreas[_1448].x, _1281);
                    float _1482 = _1177 - ((shadowTexelDepth / shadowAreas[_1448].x) * _1340);
                    vec2 _1490 = abs(_1468.xy) + abs(_1472.xy);
                    float _1494 = max(max(_1490.x, _1490.y), 1.0000000116860974230803549289703e-07);
                    float _1496 = min(1.0, _1359 / _1494);
                    float _1497 = 0.560000002384185791015625 * _1496;
                    vec3 _1498 = _1468 * _1497;
                    float _1499 = 0.189999997615814208984375 * _1496;
                    vec3 _1500 = _1468 * _1499;
                    vec3 _1501 = _1472 * _1497;
                    vec3 _1502 = _1472 * _1499;
                    vec3 _1504 = (_1500 + _1501) + _1370;
                    vec2 _1508 = vec2(float(_1448 - 2 * (_1448 / 2)), float(_1448 / 2)) + vec3(vec3(((_1188 * shadowAreas[_1448].x) + vec2(0.5)) + shadowAreas[_1448].yz, _1177).xy + _1344, _1482).xy;
                    vec3 _1518 = (_1498 - _1502) + _1387;
                    vec3 _1531 = (_1502 - _1498) + _1401;
                    vec3 _1544 = (_1414 - _1500) - _1501;
                    _1565 = clamp(((((((textureLod(shadowMap, vec3((_1508 + _1504.xy) * shadowSpace, _1482 + min(_1504.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1508 + _1518.xy) * shadowSpace, _1482 + min(_1518.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1508 + _1531.xy) * shadowSpace, _1482 + min(_1531.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1508 + _1544.xy) * shadowSpace, _1482 + min(_1544.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1429 / clamp(1.5 * _1494, _1431, _1429), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _1565 = 1.0;
                }
                _1567 = mix(_1440, _1565, _1444);
            }
            else
            {
                _1567 = _1440;
            }
            _1569 = 1.0 - _1567;
            break;
        } while(false);
        float _1616;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1616 = 1.0;
                break;
            }
            vec2 _1593 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1595 = abs(_1593 - vec2(0.5));
            _1616 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1593, 0.0).x, clamp((0.5 - max(_1595.x, _1595.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _1619 = clamp(dot(_364, _1150), 0.0, 1.0);
        vec3 _1621 = normalize(_1150 + _278);
        float _1623 = clamp(dot(_364, _1621), 0.0, 1.0);
        float _1626 = _378 * _378;
        float _1627 = _1626 * _1626;
        float _1631 = (((_1623 * _1627) - _1623) * _1623) + 1.0;
        float _1633 = _1626 / clamp(_1626, 0.0, 1.0);
        float _1639 = 1.0 - _1627;
        _1666 = _1147 + (((sunColor * _1619) * (_380 + ((_382 + ((vec3(_974) - _382) * pow(1.0 - clamp(dot(_278, _1621), 0.0, 1.0), 5.0))) * min((((_1627 / (_1631 * _1631)) * _1633) * _1633) * (0.5 / max((_1619 * sqrt(((_384 * _384) * _1639) + _1627)) + (_384 * sqrt(((_1619 * _1619) * _1639) + _1627)), 9.9999997473787516355514526367188e-05)), 64.0)))) * ((1.0 - _1569) * _1616));
    }
    else
    {
        _1666 = _1147;
    }
    vec3 _1668;
    _1668 = _1666;
    vec3 _1669;
    int _1671 = 0;
    for (;;)
    {
        bool _1681;
        if (_1671 < 32)
        {
            _1681 = _1671 < lightCount;
        }
        else
        {
            _1681 = false;
        }
        if (_1681)
        {
            int _1693 = int(lightColor[_1671].w);
            int _1694 = _1693 & 3;
            int _1697 = ((_1693 >> 2) & 15) - 1;
            bvec3 _1707 = bvec3((_1693 & 64) != 0);
            vec3 _1708 = vec3(_1707.x ? vec3(0.0).x : _380.x, _1707.y ? vec3(0.0).y : _380.y, _1707.z ? vec3(0.0).z : _380.z);
            vec3 _2179;
            do
            {
                if (_1694 == 2)
                {
                    vec3 _1962;
                    do
                    {
                        vec3 _1716 = lightPlace[_1671].xyz - pass_TEXCOORD0;
                        float _1717 = dot(_1716, lightAim[_1671].xyz);
                        float _1719 = dot(_1716, _1716);
                        bool _1725;
                        if ((-_1717) > 0.0)
                        {
                            _1725 = _1719 > (lightPlace[_1671].w * lightPlace[_1671].w);
                        }
                        else
                        {
                            _1725 = true;
                        }
                        if (_1725)
                        {
                            _1962 = vec3(0.0);
                            break;
                        }
                        vec3 _1732 = normalize(cross(lightAim[_1671].xyz, lightSide[_1671].xyz)) * lightSide[_1671].w;
                        vec3 _1733 = lightPlace[_1671].xyz - lightSide[_1671].xyz;
                        vec3 _1736 = normalize((_1733 - _1732) - pass_TEXCOORD0);
                        vec3 _1737 = lightPlace[_1671].xyz + lightSide[_1671].xyz;
                        vec3 _1740 = normalize((_1737 - _1732) - pass_TEXCOORD0);
                        vec3 _1743 = normalize((_1737 + _1732) - pass_TEXCOORD0);
                        vec3 _1746 = normalize((_1733 + _1732) - pass_TEXCOORD0);
                        float _1748 = dot(_1736, _1740);
                        float _1749 = abs(_1748);
                        float _1757 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1749)) * _1749)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1749) * _1749));
                        float _1768;
                        if (_1748 > 0.0)
                        {
                            _1768 = _1757;
                        }
                        else
                        {
                            _1768 = (0.5 * inversesqrt(max(1.0 - (_1748 * _1748), 1.0000000116860974230803549289703e-07))) - _1757;
                        }
                        float _1771 = dot(_1740, _1743);
                        float _1772 = abs(_1771);
                        float _1780 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1772)) * _1772)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1772) * _1772));
                        float _1791;
                        if (_1771 > 0.0)
                        {
                            _1791 = _1780;
                        }
                        else
                        {
                            _1791 = (0.5 * inversesqrt(max(1.0 - (_1771 * _1771), 1.0000000116860974230803549289703e-07))) - _1780;
                        }
                        float _1795 = dot(_1743, _1746);
                        float _1796 = abs(_1795);
                        float _1804 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1796)) * _1796)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1796) * _1796));
                        float _1815;
                        if (_1795 > 0.0)
                        {
                            _1815 = _1804;
                        }
                        else
                        {
                            _1815 = (0.5 * inversesqrt(max(1.0 - (_1795 * _1795), 1.0000000116860974230803549289703e-07))) - _1804;
                        }
                        float _1819 = dot(_1746, _1736);
                        float _1820 = abs(_1819);
                        float _1828 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1820)) * _1820)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1820) * _1820));
                        float _1839;
                        if (_1819 > 0.0)
                        {
                            _1839 = _1828;
                        }
                        else
                        {
                            _1839 = (0.5 * inversesqrt(max(1.0 - (_1819 * _1819), 1.0000000116860974230803549289703e-07))) - _1828;
                        }
                        vec3 _1841 = (((cross(_1736, _1740) * _1768) + (cross(_1740, _1743) * _1791)) + (cross(_1743, _1746) * _1815)) + (cross(_1746, _1736) * _1839);
                        vec3 _1848;
                        if (dot(_1841, _1716) < 0.0)
                        {
                            _1848 = -_1841;
                        }
                        else
                        {
                            _1848 = _1841;
                        }
                        float _1849 = length(_1848);
                        float _1857 = _1719 / (lightPlace[_1671].w * lightPlace[_1671].w);
                        float _1860 = clamp(1.0 - (_1857 * _1857), 0.0, 1.0);
                        float _1863 = (4.0 * length(lightSide[_1671].xyz)) * lightSide[_1671].w;
                        float _1870 = dot(_522, lightAim[_1671].xyz);
                        float _1877;
                        if (_1870 < (-0.001000000047497451305389404296875))
                        {
                            _1877 = _1717 / _1870;
                        }
                        else
                        {
                            _1877 = sqrt(_1719);
                        }
                        vec3 _1880 = (pass_TEXCOORD0 + (_522 * _1877)) - lightPlace[_1671].xyz;
                        vec3 _1895 = ((lightPlace[_1671].xyz + (lightSide[_1671].xyz * clamp(dot(_1880, lightSide[_1671].xyz) / max(dot(lightSide[_1671].xyz, lightSide[_1671].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_1732 * clamp(dot(_1880, _1732) / max(dot(_1732, _1732), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _1897 = max(length(_1895), 0.001000000047497451305389404296875);
                        vec3 _1899 = vec3(_1897);
                        vec3 _1907 = _1895 / _1899;
                        float _1914 = clamp(dot(_364, _1907), 0.0, 1.0);
                        vec3 _1916 = normalize(_1907 + _278);
                        float _1918 = clamp(dot(_364, _1916), 0.0, 1.0);
                        float _1921 = _378 * _378;
                        float _1922 = _1921 * _1921;
                        float _1926 = (((_1918 * _1922) - _1918) * _1918) + 1.0;
                        float _1929 = _1921 / clamp(_1921 + clamp((sqrt(_1863) * 0.25) / _1897, 0.0, 1.0), 0.0, 1.0);
                        float _1935 = 1.0 - _1922;
                        vec3 _1960 = (((((_1708 * lightColor[_1671].xyz) * max(((_1849 * _1849) + dot(_364, _1848)) / (_1849 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_1863, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_1671].xyz * clamp(dot((-_1895) / _1899, lightAim[_1671].xyz), 0.0, 1.0)) / vec3(max(_1897 * _1897, 0.00999999977648258209228515625))) * _1914) * ((_382 + ((vec3(_974) - _382) * pow(1.0 - clamp(dot(_278, _1916), 0.0, 1.0), 5.0))) * min((((_1922 / (_1926 * _1926)) * _1929) * _1929) * (0.5 / max((_1914 * sqrt(((_384 * _384) * _1935) + _1922)) + (_384 * sqrt(((_1914 * _1914) * _1935) + _1922)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _1860;
                        _1962 = _1960 * _1860;
                        break;
                    } while(false);
                    _2179 = _1962;
                    break;
                }
                vec3 _1963 = lightPlace[_1671].xyz - pass_TEXCOORD0;
                float _1964 = dot(_1963, _1963);
                bool _1965 = _1694 == 3;
                float _1972;
                if (_1965)
                {
                    _1972 = max(length(lightSide[_1671].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _1972 = 0.0;
                }
                float _1973 = lightPlace[_1671].w + _1972;
                if (_1964 > (_1973 * _1973))
                {
                    _2179 = vec3(0.0);
                    break;
                }
                vec3 _2024;
                float _2025;
                vec3 _2026;
                if (_1965)
                {
                    vec3 _1982 = lightSide[_1671].xyz / vec3(_1972);
                    float _1983 = dot(_1963, _1982);
                    float _1990 = max(sqrt(max(_1964 - (_1983 * _1983), 0.0)), max(lightAim[_1671].w, 0.0500000007450580596923828125));
                    vec3 _1994 = lightPlace[_1671].xyz + (_1982 * clamp(-_1983, -_1972, _1972));
                    vec3 _1995 = _1994 - pass_TEXCOORD0;
                    float _2011 = dot(lightSide[_1671].xyz, _522);
                    _2024 = lightPlace[_1671].xyz + (lightSide[_1671].xyz * clamp(((dot(_522, _1963) * _2011) - dot(_1963, lightSide[_1671].xyz)) / max(dot(lightSide[_1671].xyz, lightSide[_1671].xyz) - (_2011 * _2011), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _2025 = ((atan((_1972 + _1983) / _1990) + atan((_1972 - _1983) / _1990)) / ((2.0 * _1972) * _1990)) * max(dot(_1995, _1995), max(lightAim[_1671].w * lightAim[_1671].w, 0.00999999977648258209228515625));
                    _2026 = _1994;
                }
                else
                {
                    _2024 = lightPlace[_1671].xyz;
                    _2025 = 1.0;
                    _2026 = lightPlace[_1671].xyz;
                }
                vec3 _2027 = _2026 - pass_TEXCOORD0;
                float _2028 = dot(_2027, _2027);
                float _2030 = _2028 / (lightPlace[_1671].w * lightPlace[_1671].w);
                float _2033 = clamp(1.0 - (_2030 * _2030), 0.0, 1.0);
                vec3 _2040 = (lightColor[_1671].xyz * ((_2033 * _2033) / max(_2028, max(lightAim[_1671].w * lightAim[_1671].w, 0.00999999977648258209228515625)))) * _2025;
                vec3 _2043 = _2027 * inversesqrt(max(_2028, 9.9999999747524270787835121154785e-07));
                vec3 _2056;
                if (_1694 == 1)
                {
                    float _2053 = clamp((dot(-_2043, lightAim[_1671].xyz) - lightSide[_1671].x) * lightSide[_1671].y, 0.0, 1.0);
                    _2056 = _2040 * (_2053 * _2053);
                }
                else
                {
                    _2056 = _2040;
                }
                bool _2061;
                if (lightAim[_1671].w <= 0.0)
                {
                    _2061 = _1694 != 3;
                }
                else
                {
                    _2061 = false;
                }
                if (_2061)
                {
                    float _2065 = clamp(dot(_364, _2043), 0.0, 1.0);
                    vec3 _2067 = normalize(_2043 + _278);
                    float _2069 = clamp(dot(_364, _2067), 0.0, 1.0);
                    float _2072 = _378 * _378;
                    float _2073 = _2072 * _2072;
                    float _2077 = (((_2069 * _2073) - _2069) * _2069) + 1.0;
                    float _2079 = _2072 / clamp(_2072, 0.0, 1.0);
                    float _2085 = 1.0 - _2073;
                    _2179 = (_2056 * _2065) * (_1708 + ((_382 + ((vec3(_974) - _382) * pow(1.0 - clamp(dot(_278, _2067), 0.0, 1.0), 5.0))) * min((((_2073 / (_2077 * _2077)) * _2079) * _2079) * (0.5 / max((_2065 * sqrt(((_384 * _384) * _2085) + _2073)) + (_384 * sqrt(((_2065 * _2065) * _2085) + _2073)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _2110 = _2024 - pass_TEXCOORD0;
                vec3 _2113 = (_522 * dot(_2110, _522)) - _2110;
                vec3 _2120 = _2110 + (_2113 * clamp(lightAim[_1671].w * inversesqrt(max(dot(_2113, _2113), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _2122 = max(length(_2120), 0.001000000047497451305389404296875);
                vec3 _2128 = _2120 / vec3(_2122);
                float _2133 = clamp(dot(_364, _2128), 0.0, 1.0);
                vec3 _2135 = normalize(_2128 + _278);
                float _2137 = clamp(dot(_364, _2135), 0.0, 1.0);
                float _2140 = _378 * _378;
                float _2141 = _2140 * _2140;
                float _2145 = (((_2137 * _2141) - _2137) * _2137) + 1.0;
                float _2148 = _2140 / clamp(_2140 + clamp((lightAim[_1671].w * 0.5) / _2122, 0.0, 1.0), 0.0, 1.0);
                float _2154 = 1.0 - _2141;
                _2179 = ((_2056 * clamp(dot(_364, _2043), 0.0, 1.0)) * _1708) + ((_2056 * _2133) * ((_382 + ((vec3(_974) - _382) * pow(1.0 - clamp(dot(_278, _2135), 0.0, 1.0), 5.0))) * min((((_2141 / (_2145 * _2145)) * _2148) * _2148) * (0.5 / max((_2133 * sqrt(((_384 * _384) * _2154) + _2141)) + (_384 * sqrt(((_2133 * _2133) * _2154) + _2141)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _2185;
            if (_1697 >= 0)
            {
                _2185 = any(greaterThan(_2179, vec3(0.0)));
            }
            else
            {
                _2185 = false;
            }
            vec3 _2367;
            if (_2185)
            {
                float _2365;
                do
                {
                    vec3 _2192 = pass_TEXCOORD0 - lightPlace[_1671].xyz;
                    float _2201 = ((2.0 * lightShadowPlace[_1697].w) * length(_2192)) / (lightShadowPlace[_1697].z / lightShadowTexel);
                    vec3 _2211 = _2192 + ((_364 * _2201) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_364, -normalize(_2192)), 0.0, 1.0)))));
                    bool _2217;
                    if (_1694 != 0)
                    {
                        _2217 = _1694 == 3;
                    }
                    else
                    {
                        _2217 = true;
                    }
                    vec3 _2295;
                    vec2 _2296;
                    if (_2217)
                    {
                        int _2286;
                        vec3 _2287;
                        do
                        {
                            vec3 _2235 = abs(_2211);
                            float _2236 = _2235.x;
                            float _2237 = _2235.y;
                            bool _2243;
                            if (_2236 >= _2237)
                            {
                                _2243 = _2236 >= _2235.z;
                            }
                            else
                            {
                                _2243 = false;
                            }
                            if (_2243)
                            {
                                bool _2247 = _2211.x > 0.0;
                                float _2255;
                                if (_2247)
                                {
                                    _2255 = _2211.z;
                                }
                                else
                                {
                                    _2255 = -_2211.z;
                                }
                                _2286 = _2247 ? 0 : 1;
                                _2287 = vec3(_2255, _2211.y, _2236);
                                break;
                            }
                            float _2258 = _2235.z;
                            if (_2237 >= _2258)
                            {
                                bool _2263 = _2211.y > 0.0;
                                float _2271;
                                if (_2263)
                                {
                                    _2271 = _2211.x;
                                }
                                else
                                {
                                    _2271 = -_2211.x;
                                }
                                _2286 = _2263 ? 2 : 3;
                                _2287 = vec3(_2271, _2211.z, _2237);
                                break;
                            }
                            bool _2275 = _2211.z > 0.0;
                            float _2283;
                            if (_2275)
                            {
                                _2283 = -_2211.x;
                            }
                            else
                            {
                                _2283 = _2211.x;
                            }
                            _2286 = _2275 ? 4 : 5;
                            _2287 = vec3(_2283, _2211.y, _2258);
                            break;
                        } while(false);
                        _2295 = _2287;
                        _2296 = lightShadowPlace[_1697].xy + (vec2(float(_2286 - 3 * (_2286 / 3)), float(_2286 / 3)) * lightShadowPlace[_1697].z);
                    }
                    else
                    {
                        bvec3 _2224 = bvec3(abs(lightAim[_1671].y) > 0.9900000095367431640625);
                        vec3 _2227 = normalize(cross(lightAim[_1671].xyz, vec3(_2224.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _2224.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _2224.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _2295 = vec3(dot(_2211, _2227), dot(_2211, cross(_2227, lightAim[_1671].xyz)), dot(_2211, lightAim[_1671].xyz));
                        _2296 = lightShadowPlace[_1697].xy;
                    }
                    if (_2295.z <= 0.0500000007450580596923828125)
                    {
                        _2365 = 1.0;
                        break;
                    }
                    vec2 _2306 = ((_2295.xy / vec2(_2295.z * lightShadowPlace[_1697].w)) * 0.5) + vec2(0.5);
                    bool _2314;
                    if (!any(lessThan(_2306, vec2(0.0))))
                    {
                        _2314 = any(greaterThan(_2306, vec2(1.0)));
                    }
                    else
                    {
                        _2314 = true;
                    }
                    if (_2314)
                    {
                        _2365 = 1.0;
                        break;
                    }
                    float _2324 = (lightPlace[_1671].w / (lightPlace[_1671].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_2295.z - (_2201 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _2325 = vec2(lightShadowTexel);
                    vec2 _2326 = _2296 + _2325;
                    vec2 _2329 = (_2296 + vec2(lightShadowPlace[_1697].z)) - _2325;
                    vec2 _2331 = _2296 + (_2306 * lightShadowPlace[_1697].z);
                    float _2332 = lightShadowTexel * 1.7000000476837158203125;
                    float _2340;
                    _2340 = textureLod(lightShadowMap, vec3(clamp(_2331, _2326, _2329), _2324), 0.0) * 1.5;
                    for (int _2343 = 0; _2343 < 8; )
                    {
                        float _2349 = (float(_2343) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _2340 += textureLod(lightShadowMap, vec3(clamp(_2331 + ((vec2(cos(_2349), sin(_2349)) * (((_2343 - 2 * (_2343 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _2332), _2326, _2329), _2324), 0.0);
                        _2343++;
                        continue;
                    }
                    _2365 = _2340 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _2367 = _2179 * _2365;
            }
            else
            {
                _2367 = _2179;
            }
            _1669 = _1668 + _2367;
            _1668 = _1669;
            _1671++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2386;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2379 = texture(texture5, pass_TEXCOORD1).xyz;
        _2386 = surfaceGlow.xyz * (_2379 * ((_2379 * ((_2379 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2386 = surfaceGlow.xyz;
    }
    vec3 _2390 = (_1668 + _2386) * exposure;
    vec3 _2462;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2462 = _2390;
            break;
        }
        float _2399 = max(length(_385), 0.001000000047497451305389404296875);
        float _2401 = dot(_385, sunDirection) / _2399;
        float _2404 = airAhead * airAhead;
        float _2410 = inversesqrt(max((1.0 + _2404) - ((2.0 * airAhead) * _2401), 9.9999997473787516355514526367188e-05));
        float _2439 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2442 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2443 = _2442 - _2439;
        float _2457;
        if (abs(_2443) > 0.001000000047497451305389404296875)
        {
            _2457 = (exp(-_2439) - exp(-_2442)) / _2443;
        }
        else
        {
            _2457 = exp(-_2439);
        }
        _2462 = mix(((airEven * (1.0 + (_2401 * _2401))) + (airForward * ((((1.0 - _2404) * _2410) * _2410) * _2410))) + airAround, _2390, exp((-airHides) * (_2399 * _2457)));
        break;
    } while(false);
    vec3 _2500;
    if (isUnbounded != 0)
    {
        _2500 = _2462;
    }
    else
    {
        vec3 _2499;
        do
        {
            float _2475 = max(_2462.x, max(_2462.y, _2462.z));
            if (_2475 < 0.7599999904632568359375)
            {
                _2499 = _2462;
                break;
            }
            float _2481 = 1.0 - (0.0576000027358531951904296875 / (_2475 + (-0.519999980926513671875)));
            _2499 = mix(mix(vec3(_2481), (_2462 * _2481) / vec3(_2475), vec3(1.0 / ((0.1500000059604644775390625 * (_2475 - _2481)) + 1.0))), mix(_2462, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2462, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2462)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2500 = _2499;
    }
    vec3 _2571;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2571 = _2500;
            break;
        }
        vec2 _2508 = _385.xz;
        float _2513 = sqrt(dot(_2508, _2508) * dot(sunDirection.xz, sunDirection.xz));
        float _2521;
        if (_2513 > 9.9999997473787516355514526367188e-05)
        {
            _2521 = clamp(dot(_2508, sunDirection.xz) / _2513, 0.0, 1.0);
        }
        else
        {
            _2521 = 0.0;
        }
        float _2548 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2551 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2552 = _2551 - _2548;
        float _2566;
        if (abs(_2552) > 0.001000000047497451305389404296875)
        {
            _2566 = (exp(-_2548) - exp(-_2551)) / _2552;
        }
        else
        {
            _2566 = exp(-_2548);
        }
        _2571 = mix(mix(fogColor, fogSunColor, vec3(_2521)) + (fogGlow * pow(clamp(dot(normalize(_385), sunDirection), 0.0, 1.0), 12.0)), _2500, vec3(exp(((-fogThickness) * length(_385)) * _2566)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2571, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _258);
}
