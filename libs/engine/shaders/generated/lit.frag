// Made from lit.frag.hlsl by tools/build_shaders.py; edit that file instead. 0efd38cfe3dced8f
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
    vec4 _248 = texture(texture0, pass_TEXCOORD1);
    vec4 _252 = (_248 * colDiffuse) * pass_TEXCOORD2;
    float _253 = _252.w;
    if (_253 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _259 = _252.xyz;
    vec3 _264 = _259 * ((_259 * ((_259 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _269 = normalize(pass_TEXCOORD3);
    vec3 _273 = normalize(viewPos - pass_TEXCOORD0);
    float _286;
    if ((surfaceMaps & 1) != 0)
    {
        _286 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _286 = surfaceNumbers.x;
    }
    float _297;
    if ((surfaceMaps & 4) != 0)
    {
        _297 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _297 = surfaceNumbers.y;
    }
    float _307;
    if ((surfaceMaps & 8) != 0)
    {
        _307 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _307 = 1.0;
    }
    vec3 _359;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _322 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _323 = dFdx(pass_TEXCOORD0);
        vec2 _325 = dFdx(pass_TEXCOORD1);
        vec2 _326 = dFdy(pass_TEXCOORD1);
        vec3 _327 = cross(dFdy(pass_TEXCOORD0), _269);
        vec3 _328 = cross(_269, _323);
        vec3 _333 = (_327 * _325.x) + (_328 * _326.x);
        vec3 _338 = (_327 * _325.y) + (_328 * _326.y);
        float _347 = inversesqrt(max(max(dot(_333, _333), dot(_338, _338)), 9.9999996826552253889678874634872e-21)) * ((dot(_323, _327) < 0.0) ? (-1.0) : 1.0);
        _359 = normalize((((_333 * _347) * _322.x) - ((_338 * _347) * _322.y)) + (_269 * _322.z));
    }
    else
    {
        _359 = _269;
    }
    float _360 = clamp(_297, 0.07999999821186065673828125, 1.0);
    vec3 _361 = dFdx(_359);
    vec3 _362 = dFdy(_359);
    float _367 = _360 * _360;
    float _373 = sqrt(sqrt(clamp((_367 * _367) + min(0.25 * (dot(_361, _361) + dot(_362, _362)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _375 = _264 * (1.0 - _286);
    vec3 _377 = mix(vec3(0.039999999105930328369140625), _264, vec3(_286));
    float _379 = max(dot(_359, _273), 0.001000000047497451305389404296875);
    vec3 _380 = pass_TEXCOORD0 - viewPos;
    float _383 = dot(_380, viewForward);
    float _441;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _441 = 1.0;
            break;
        }
        vec2 _398 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _399 = floor(_398);
        vec2 _400 = _398 - _399;
        float _402;
        float _405;
        _402 = 0.0;
        _405 = 0.0;
        for (int _407 = 0; _407 < 4; )
        {
            vec2 _415 = vec2(float(_407 - 2 * (_407 / 2)), float(_407 / 2));
            vec4 _424 = textureLod(nookMap, ((_399 + _415) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _426 = mix(vec2(1.0) - _400, _400, _415);
            float _437 = ((_426.x * _426.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_424.y - _383) / max(_383, 0.100000001490116119384765625)));
            _402 += _437;
            _405 += (_424.x * _437);
            _407++;
            continue;
        }
        _441 = _405 / _402;
        break;
    } while(false);
    bool _443 = (surfaceMaps & 32) != 0;
    float _448;
    if (_443)
    {
        _448 = mix(1.0, _441, 0.5);
    }
    else
    {
        _448 = _441;
    }
    float _449 = min(_307, _448);
    vec3 _450 = _359 * _359;
    bool _452 = _359.x < 0.0;
    bool _459 = _359.y < 0.0;
    bool _467 = _359.z < 0.0;
    vec3 _474 = (((ambientCube[int(_452)] * _450.x) + (ambientCube[_459 ? 3 : 2] * _450.y)) + (ambientCube[_467 ? 5 : 4] * _450.z)).xyz;
    vec3 _515;
    if (_443)
    {
        vec3 _481 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _482 = _269 * _269;
        _515 = ((_481 * _481) * bakedRange) * clamp(_474 / max((((ambientCube[int(_269.x < 0.0)] * _482.x) + (ambientCube[(_269.y < 0.0) ? 3 : 2] * _482.y)) + (ambientCube[(_269.z < 0.0) ? 5 : 4] * _482.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _515 = _474;
    }
    vec3 _517 = reflect(-_273, _359);
    float _521 = clamp((_373 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _523 = min(floor(_521), 4.0);
    vec4 _525;
    _525 = vec4(0.0);
    vec4 _526;
    int _528 = 0;
    for (;;)
    {
        bool _538;
        if (_528 < 4)
        {
            _538 = _528 < roomCount;
        }
        else
        {
            _538 = false;
        }
        if (_538)
        {
            vec3 _547 = roomHigh[_528].xyz - pass_TEXCOORD0;
            vec3 _548 = min(pass_TEXCOORD0 - roomLow[_528].xyz, _547);
            float _554 = min(_548.x, min(_548.y, _548.z)) + 0.0500000007450580596923828125;
            float _559 = clamp(_554 * 2.857142925262451171875, 0.0, 1.0) + ((_554 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_559 <= 0.0)
            {
                _526 = _525;
                int _529 = _528 + 1;
                _525 = _526;
                _528 = _529;
                continue;
            }
            float _563 = _517.x;
            float _570;
            if (_563 < 0.0)
            {
                _570 = min(_563, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _570 = max(_563, 9.9999997473787516355514526367188e-06);
            }
            float _571 = _517.y;
            float _578;
            if (_571 < 0.0)
            {
                _578 = min(_571, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _578 = max(_571, 9.9999997473787516355514526367188e-06);
            }
            float _579 = _517.z;
            float _586;
            if (_579 < 0.0)
            {
                _586 = min(_579, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _586 = max(_579, 9.9999997473787516355514526367188e-06);
            }
            vec3 _587 = vec3(_570, _578, _586);
            vec3 _591 = max((roomLow[_528].xyz - pass_TEXCOORD0) / _587, _547 / _587);
            vec3 _604 = normalize((pass_TEXCOORD0 + (_587 * max(min(_591.x, min(_591.y, _591.z)), 0.0))) - roomPlace[_528].xyz);
            float _606 = exp2(-_523);
            vec2 _609 = vec2(2.0, reflectionRows);
            float _612 = reflectionSize * _606;
            vec3 _622 = _604 / vec3((abs(_604.x) + abs(_604.y)) + abs(_604.z));
            vec2 _629 = vec2((_622.x < 0.0) ? (-1.0) : 1.0, (_622.z < 0.0) ? (-1.0) : 1.0);
            bool _631 = _622.y >= 0.0;
            vec2 _640;
            if (_631)
            {
                _640 = _622.xz;
            }
            else
            {
                _640 = (vec2(1.0) - abs(_622.zx)) * _629;
            }
            float _650 = float(_528);
            float _661 = exp2((-1.0) - _523);
            float _662 = reflectionSize * _661;
            vec2 _671;
            if (_631)
            {
                _671 = _622.xz;
            }
            else
            {
                _671 = (vec2(1.0) - abs(_622.zx)) * _629;
            }
            vec3 _692 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _606), _650) + ((((((_640 * 0.5) + vec2(0.5)) * (_612 - 2.0)) + vec2(1.0)) / vec2(_612)) * _606)) / _609, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _661), _650) + ((((((_671 * 0.5) + vec2(0.5)) * (_662 - 2.0)) + vec2(1.0)) / vec2(_662)) * _661)) / _609, 0.0).xyz, vec3(_521 - _523));
            _526 = _525 + (vec4(_692, 1.0) * _559);
            int _529 = _528 + 1;
            _525 = _526;
            _528 = _529;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _713;
    if (_525.w > 0.0)
    {
        _713 = vec4(_525.xyz / vec3(_525.w), clamp(_525.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _713 = vec4(0.0);
    }
    vec4 _715;
    _715 = vec4(0.0);
    vec4 _716;
    int _718 = 0;
    for (;;)
    {
        bool _728;
        if (_718 < 4)
        {
            _728 = _718 < roomCount;
        }
        else
        {
            _728 = false;
        }
        if (_728)
        {
            vec3 _737 = roomHigh[_718].xyz - pass_TEXCOORD0;
            vec3 _738 = min(pass_TEXCOORD0 - roomLow[_718].xyz, _737);
            float _744 = min(_738.x, min(_738.y, _738.z)) + 0.0500000007450580596923828125;
            float _749 = clamp(_744 * 2.857142925262451171875, 0.0, 1.0) + ((_744 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_749 <= 0.0)
            {
                _716 = _715;
                int _719 = _718 + 1;
                _715 = _716;
                _718 = _719;
                continue;
            }
            float _758;
            if (_452)
            {
                _758 = min(_359.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _758 = max(_359.x, 9.9999997473787516355514526367188e-06);
            }
            float _764;
            if (_459)
            {
                _764 = min(_359.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _764 = max(_359.y, 9.9999997473787516355514526367188e-06);
            }
            float _770;
            if (_467)
            {
                _770 = min(_359.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _770 = max(_359.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _771 = vec3(_758, _764, _770);
            vec3 _775 = max((roomLow[_718].xyz - pass_TEXCOORD0) / _771, _737 / _771);
            vec3 _788 = normalize((pass_TEXCOORD0 + (_771 * max(min(_775.x, min(_775.y, _775.z)), 0.0))) - roomPlace[_718].xyz);
            float _794 = reflectionSize * 0.03125;
            vec3 _804 = _788 / vec3((abs(_788.x) + abs(_788.y)) + abs(_788.z));
            vec2 _822;
            if (_804.y >= 0.0)
            {
                _822 = _804.xz;
            }
            else
            {
                _822 = (vec2(1.0) - abs(_804.zx)) * vec2((_804.x < 0.0) ? (-1.0) : 1.0, (_804.z < 0.0) ? (-1.0) : 1.0);
            }
            _716 = _715 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_718)) + ((((((_822 * 0.5) + vec2(0.5)) * (_794 - 2.0)) + vec2(1.0)) / vec2(_794)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _749);
            int _719 = _718 + 1;
            _715 = _716;
            _718 = _719;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _859;
    if (_715.w > 0.0)
    {
        _859 = vec4(_715.xyz / vec3(_715.w), clamp(_715.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _859 = vec4(0.0);
    }
    bool _862 = skyRow >= 0;
    bool _868;
    if (_862)
    {
        _868 = bakedRange <= 0.0;
    }
    else
    {
        _868 = false;
    }
    vec3 _941;
    if (_868)
    {
        float _898 = reflectionSize * 0.03125;
        vec3 _905 = _359 / vec3((abs(_359.x) + abs(_359.y)) + abs(_359.z));
        vec2 _923;
        if (_905.y >= 0.0)
        {
            _923 = _905.xz;
        }
        else
        {
            _923 = (vec2(1.0) - abs(_905.zx)) * vec2((_905.x < 0.0) ? (-1.0) : 1.0, (_905.z < 0.0) ? (-1.0) : 1.0);
        }
        _941 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_923 * 0.5) + vec2(0.5)) * (_898 - 2.0)) + vec2(1.0)) / vec2(_898)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _892;
        do
        {
            if (bakedRange > 0.0)
            {
                _892 = _474;
                break;
            }
            _892 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_359.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _359.y)));
            break;
        } while(false);
        _941 = _892;
    }
    float _950 = clamp(dot(_515, vec3(0.333000004291534423828125)) / max(dot(mix(_941, _859.xyz, vec3(_859.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _952 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _373) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _953 = _952.x;
    vec2 _963 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_953 * _953, exp2((-9.27999973297119140625) * _379)) * _953) + _952.y)) + _952.zw;
    float _969 = clamp(50.0 * _377.y, 0.0, 1.0);
    bool _978;
    if (_862)
    {
        _978 = bakedRange <= 0.0;
    }
    else
    {
        _978 = false;
    }
    vec3 _1120;
    if (_978)
    {
        float _1033 = exp2(-_523);
        vec2 _1036 = vec2(2.0, reflectionRows);
        float _1039 = reflectionSize * _1033;
        vec3 _1049 = _517 / vec3((abs(_517.x) + abs(_517.y)) + abs(_517.z));
        vec2 _1056 = vec2((_1049.x < 0.0) ? (-1.0) : 1.0, (_1049.z < 0.0) ? (-1.0) : 1.0);
        bool _1058 = _1049.y >= 0.0;
        vec2 _1067;
        if (_1058)
        {
            _1067 = _1049.xz;
        }
        else
        {
            _1067 = (vec2(1.0) - abs(_1049.zx)) * _1056;
        }
        float _1077 = float(skyRow);
        float _1088 = exp2((-1.0) - _523);
        float _1089 = reflectionSize * _1088;
        vec2 _1098;
        if (_1058)
        {
            _1098 = _1049.xz;
        }
        else
        {
            _1098 = (vec2(1.0) - abs(_1049.zx)) * _1056;
        }
        _1120 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1033), _1077) + ((((((_1067 * 0.5) + vec2(0.5)) * (_1039 - 2.0)) + vec2(1.0)) / vec2(_1039)) * _1033)) / _1036, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1088), _1077) + ((((((_1098 * 0.5) + vec2(0.5)) * (_1089 - 2.0)) + vec2(1.0)) / vec2(_1089)) * _1088)) / _1036, 0.0).xyz, vec3(_521 - _523));
    }
    else
    {
        vec3 _1031;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _989 = _517 * _517;
                _1031 = (((ambientCube[int(_517.x < 0.0)] * _989.x) + (ambientCube[(_517.y < 0.0) ? 3 : 2] * _989.y)) + (ambientCube[(_517.z < 0.0) ? 5 : 4] * _989.z)).xyz;
                break;
            }
            float _1018 = _517.y;
            float _1023 = _373 * _373;
            _1031 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1018, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1023, 0.0199999995529651641845703125 + _1023, _1018)));
            break;
        } while(false);
        _1120 = _1031;
    }
    vec3 _1142 = ((_515 * _375) * _449) + ((mix(_1120 * _950, _713.xyz * mix(1.0, _950, clamp(_373 * 2.0, 0.0, 1.0)), vec3(_713.w)) * ((_377 * _963.x) + vec3(_963.y * _969))) * clamp((pow(_379 + _449, exp2(((-16.0) * _373) - 1.0)) - 1.0) + _449, 0.0, 1.0));
    vec3 _1145 = normalize(sunDirection);
    vec3 _1614;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1564;
        do
        {
            vec3 _1160 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1161 = dFdx(_1160);
            vec3 _1162 = dFdy(_1160);
            if (shadowsEnabled == 0)
            {
                _1564 = 0.0;
                break;
            }
            float _1168 = dot(_269, _1145);
            if (_1168 <= 0.0)
            {
                _1564 = 1.0;
                break;
            }
            float _1172 = _1160.z;
            if (_1172 > 1.0)
            {
                _1564 = 0.0;
                break;
            }
            float _1179 = 1.0 - (20.0 * shadowTexel);
            vec2 _1183 = _1160.xy - vec2(0.5);
            vec2 _1188 = abs((_1183 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1192 = max(_1188.x, _1188.y) * 2.0;
            bool _1199;
            if (_1192 >= _1179)
            {
                _1199 = shadowCount > 1;
            }
            else
            {
                _1199 = false;
            }
            float _1213;
            if (_1199)
            {
                vec2 _1208 = abs((_1183 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1213 = max(_1208.x, _1208.y) * 2.0;
            }
            else
            {
                _1213 = _1192;
            }
            bool _1221;
            if (_1213 >= _1179)
            {
                _1221 = shadowCount > 2;
            }
            else
            {
                _1221 = false;
            }
            float _1235;
            if (_1221)
            {
                vec2 _1230 = abs((_1183 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1235 = max(_1230.x, _1230.y) * 2.0;
            }
            else
            {
                _1235 = _1213;
            }
            bool _1243;
            if (_1235 >= _1179)
            {
                _1243 = shadowCount > 3;
            }
            else
            {
                _1243 = false;
            }
            float _1257;
            if (_1243)
            {
                vec2 _1252 = abs((_1183 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1257 = max(_1252.x, _1252.y) * 2.0;
            }
            else
            {
                _1257 = _1235;
            }
            int _1258 = _1243 ? 3 : (_1221 ? 2 : int(_1199));
            if (_1257 >= _1179)
            {
                _1564 = 0.0;
                break;
            }
            float _1267 = _1161.x;
            float _1268 = _1162.y;
            float _1270 = _1161.y;
            float _1271 = _1162.x;
            float _1274 = _1161.z;
            float _1276 = _1162.z;
            float _1292 = min(max(sqrt(1.0 - min(_1168 * _1168, 1.0)) / _1168, ((length(vec2((_1274 * _1268) - (_1270 * _1276), (_1267 * _1276) - (_1274 * _1271))) / max(abs((_1267 * _1268) - (_1270 * _1271)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1296 = bvec3(abs(_1145.y) > 0.9900000095367431640625);
            vec3 _1299 = normalize(cross(vec3(_1296.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1296.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1296.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1145));
            vec2 _1318 = _1161.xy;
            vec3 _1322 = vec3(_1318 * shadowAreas[_1258].x, _1274);
            vec2 _1323 = _1162.xy;
            vec3 _1327 = vec3(_1323 * shadowAreas[_1258].x, _1276);
            float _1335 = 1.0 + (2.5 * _1292);
            float _1337 = shadowTexel * 0.75;
            vec2 _1339 = ((vec2(dot(_269, _1299), dot(_269, cross(_1145, _1299))) * 1.5) * clamp(_1292 * 0.25, 0.0, 1.0)) * shadowTexel;
            float _1341 = _1172 - ((shadowTexelDepth / shadowAreas[_1258].x) * _1335);
            vec2 _1349 = abs(_1322.xy) + abs(_1327.xy);
            float _1353 = max(max(_1349.x, _1349.y), 1.0000000116860974230803549289703e-07);
            float _1354 = 10.0 * shadowTexel;
            float _1356 = min(1.0, _1354 / _1353);
            float _1357 = 0.560000002384185791015625 * _1356;
            vec3 _1358 = _1322 * _1357;
            float _1359 = 0.189999997615814208984375 * _1356;
            vec3 _1360 = _1322 * _1359;
            vec3 _1361 = _1327 * _1357;
            vec3 _1362 = _1327 * _1359;
            float _1364 = shadowTexel * (-0.75);
            vec3 _1365 = vec3(_1364, _1364, 0.0);
            vec3 _1366 = (_1360 + _1361) + _1365;
            vec2 _1370 = vec2(float(_1258 - 2 * (_1258 / 2)), float(_1258 / 2)) + vec3(vec3(((_1183 * shadowAreas[_1258].x) + vec2(0.5)) + shadowAreas[_1258].yz, _1172).xy + _1339, _1341).xy;
            vec3 _1382 = vec3(_1337, _1364, 0.0);
            vec3 _1383 = (_1358 - _1362) + _1382;
            vec3 _1396 = vec3(_1364, _1337, 0.0);
            vec3 _1397 = (_1362 - _1358) + _1396;
            vec3 _1409 = vec3(_1337, _1337, 0.0);
            vec3 _1411 = (_1409 - _1360) - _1361;
            float _1424 = 2.5 * shadowTexel;
            float _1426 = shadowTexel * 0.3125;
            float _1435 = clamp(((((((textureLod(shadowMap, vec3((_1370 + _1366.xy) * shadowSpace, _1341 + min(_1366.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1370 + _1383.xy) * shadowSpace, _1341 + min(_1383.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1370 + _1397.xy) * shadowSpace, _1341 + min(_1397.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1370 + _1411.xy) * shadowSpace, _1341 + min(_1411.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1424 / clamp(1.5 * _1353, _1426, _1424), shadowSharpness)) + 0.5, 0.0, 1.0);
            float _1439 = clamp(((_1257 - _1179) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _1562;
            if (_1439 > 0.0)
            {
                int _1443 = _1258 + 1;
                float _1560;
                if (_1443 < shadowCount)
                {
                    vec3 _1463 = vec3(_1318 * shadowAreas[_1443].x, _1274);
                    vec3 _1467 = vec3(_1323 * shadowAreas[_1443].x, _1276);
                    float _1477 = _1172 - ((shadowTexelDepth / shadowAreas[_1443].x) * _1335);
                    vec2 _1485 = abs(_1463.xy) + abs(_1467.xy);
                    float _1489 = max(max(_1485.x, _1485.y), 1.0000000116860974230803549289703e-07);
                    float _1491 = min(1.0, _1354 / _1489);
                    float _1492 = 0.560000002384185791015625 * _1491;
                    vec3 _1493 = _1463 * _1492;
                    float _1494 = 0.189999997615814208984375 * _1491;
                    vec3 _1495 = _1463 * _1494;
                    vec3 _1496 = _1467 * _1492;
                    vec3 _1497 = _1467 * _1494;
                    vec3 _1499 = (_1495 + _1496) + _1365;
                    vec2 _1503 = vec2(float(_1443 - 2 * (_1443 / 2)), float(_1443 / 2)) + vec3(vec3(((_1183 * shadowAreas[_1443].x) + vec2(0.5)) + shadowAreas[_1443].yz, _1172).xy + _1339, _1477).xy;
                    vec3 _1513 = (_1493 - _1497) + _1382;
                    vec3 _1526 = (_1497 - _1493) + _1396;
                    vec3 _1539 = (_1409 - _1495) - _1496;
                    _1560 = clamp(((((((textureLod(shadowMap, vec3((_1503 + _1499.xy) * shadowSpace, _1477 + min(_1499.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1503 + _1513.xy) * shadowSpace, _1477 + min(_1513.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1503 + _1526.xy) * shadowSpace, _1477 + min(_1526.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1503 + _1539.xy) * shadowSpace, _1477 + min(_1539.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1424 / clamp(1.5 * _1489, _1426, _1424), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _1560 = 1.0;
                }
                _1562 = mix(_1435, _1560, _1439);
            }
            else
            {
                _1562 = _1435;
            }
            _1564 = 1.0 - _1562;
            break;
        } while(false);
        float _1567 = clamp(dot(_359, _1145), 0.0, 1.0);
        vec3 _1569 = normalize(_1145 + _273);
        float _1571 = clamp(dot(_359, _1569), 0.0, 1.0);
        float _1574 = _373 * _373;
        float _1575 = _1574 * _1574;
        float _1579 = (((_1571 * _1575) - _1571) * _1571) + 1.0;
        float _1581 = _1574 / clamp(_1574, 0.0, 1.0);
        float _1587 = 1.0 - _1575;
        _1614 = _1142 + (((sunColor * _1567) * (_375 + ((_377 + ((vec3(_969) - _377) * pow(1.0 - clamp(dot(_273, _1569), 0.0, 1.0), 5.0))) * min((((_1575 / (_1579 * _1579)) * _1581) * _1581) * (0.5 / max((_1567 * sqrt(((_379 * _379) * _1587) + _1575)) + (_379 * sqrt(((_1567 * _1567) * _1587) + _1575)), 9.9999997473787516355514526367188e-05)), 64.0)))) * (1.0 - _1564));
    }
    else
    {
        _1614 = _1142;
    }
    vec3 _1616;
    _1616 = _1614;
    vec3 _1617;
    int _1619 = 0;
    for (;;)
    {
        bool _1629;
        if (_1619 < 32)
        {
            _1629 = _1619 < lightCount;
        }
        else
        {
            _1629 = false;
        }
        if (_1629)
        {
            int _1641 = int(lightColor[_1619].w);
            int _1642 = _1641 & 3;
            int _1645 = ((_1641 >> 2) & 15) - 1;
            bvec3 _1655 = bvec3((_1641 & 64) != 0);
            vec3 _1656 = vec3(_1655.x ? vec3(0.0).x : _375.x, _1655.y ? vec3(0.0).y : _375.y, _1655.z ? vec3(0.0).z : _375.z);
            vec3 _2127;
            do
            {
                if (_1642 == 2)
                {
                    vec3 _1910;
                    do
                    {
                        vec3 _1664 = lightPlace[_1619].xyz - pass_TEXCOORD0;
                        float _1665 = dot(_1664, lightAim[_1619].xyz);
                        float _1667 = dot(_1664, _1664);
                        bool _1673;
                        if ((-_1665) > 0.0)
                        {
                            _1673 = _1667 > (lightPlace[_1619].w * lightPlace[_1619].w);
                        }
                        else
                        {
                            _1673 = true;
                        }
                        if (_1673)
                        {
                            _1910 = vec3(0.0);
                            break;
                        }
                        vec3 _1680 = normalize(cross(lightAim[_1619].xyz, lightSide[_1619].xyz)) * lightSide[_1619].w;
                        vec3 _1681 = lightPlace[_1619].xyz - lightSide[_1619].xyz;
                        vec3 _1684 = normalize((_1681 - _1680) - pass_TEXCOORD0);
                        vec3 _1685 = lightPlace[_1619].xyz + lightSide[_1619].xyz;
                        vec3 _1688 = normalize((_1685 - _1680) - pass_TEXCOORD0);
                        vec3 _1691 = normalize((_1685 + _1680) - pass_TEXCOORD0);
                        vec3 _1694 = normalize((_1681 + _1680) - pass_TEXCOORD0);
                        float _1696 = dot(_1684, _1688);
                        float _1697 = abs(_1696);
                        float _1705 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1697)) * _1697)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1697) * _1697));
                        float _1716;
                        if (_1696 > 0.0)
                        {
                            _1716 = _1705;
                        }
                        else
                        {
                            _1716 = (0.5 * inversesqrt(max(1.0 - (_1696 * _1696), 1.0000000116860974230803549289703e-07))) - _1705;
                        }
                        float _1719 = dot(_1688, _1691);
                        float _1720 = abs(_1719);
                        float _1728 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1720)) * _1720)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1720) * _1720));
                        float _1739;
                        if (_1719 > 0.0)
                        {
                            _1739 = _1728;
                        }
                        else
                        {
                            _1739 = (0.5 * inversesqrt(max(1.0 - (_1719 * _1719), 1.0000000116860974230803549289703e-07))) - _1728;
                        }
                        float _1743 = dot(_1691, _1694);
                        float _1744 = abs(_1743);
                        float _1752 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1744)) * _1744)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1744) * _1744));
                        float _1763;
                        if (_1743 > 0.0)
                        {
                            _1763 = _1752;
                        }
                        else
                        {
                            _1763 = (0.5 * inversesqrt(max(1.0 - (_1743 * _1743), 1.0000000116860974230803549289703e-07))) - _1752;
                        }
                        float _1767 = dot(_1694, _1684);
                        float _1768 = abs(_1767);
                        float _1776 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1768)) * _1768)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1768) * _1768));
                        float _1787;
                        if (_1767 > 0.0)
                        {
                            _1787 = _1776;
                        }
                        else
                        {
                            _1787 = (0.5 * inversesqrt(max(1.0 - (_1767 * _1767), 1.0000000116860974230803549289703e-07))) - _1776;
                        }
                        vec3 _1789 = (((cross(_1684, _1688) * _1716) + (cross(_1688, _1691) * _1739)) + (cross(_1691, _1694) * _1763)) + (cross(_1694, _1684) * _1787);
                        vec3 _1796;
                        if (dot(_1789, _1664) < 0.0)
                        {
                            _1796 = -_1789;
                        }
                        else
                        {
                            _1796 = _1789;
                        }
                        float _1797 = length(_1796);
                        float _1805 = _1667 / (lightPlace[_1619].w * lightPlace[_1619].w);
                        float _1808 = clamp(1.0 - (_1805 * _1805), 0.0, 1.0);
                        float _1811 = (4.0 * length(lightSide[_1619].xyz)) * lightSide[_1619].w;
                        float _1818 = dot(_517, lightAim[_1619].xyz);
                        float _1825;
                        if (_1818 < (-0.001000000047497451305389404296875))
                        {
                            _1825 = _1665 / _1818;
                        }
                        else
                        {
                            _1825 = sqrt(_1667);
                        }
                        vec3 _1828 = (pass_TEXCOORD0 + (_517 * _1825)) - lightPlace[_1619].xyz;
                        vec3 _1843 = ((lightPlace[_1619].xyz + (lightSide[_1619].xyz * clamp(dot(_1828, lightSide[_1619].xyz) / max(dot(lightSide[_1619].xyz, lightSide[_1619].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_1680 * clamp(dot(_1828, _1680) / max(dot(_1680, _1680), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _1845 = max(length(_1843), 0.001000000047497451305389404296875);
                        vec3 _1847 = vec3(_1845);
                        vec3 _1855 = _1843 / _1847;
                        float _1862 = clamp(dot(_359, _1855), 0.0, 1.0);
                        vec3 _1864 = normalize(_1855 + _273);
                        float _1866 = clamp(dot(_359, _1864), 0.0, 1.0);
                        float _1869 = _373 * _373;
                        float _1870 = _1869 * _1869;
                        float _1874 = (((_1866 * _1870) - _1866) * _1866) + 1.0;
                        float _1877 = _1869 / clamp(_1869 + clamp((sqrt(_1811) * 0.25) / _1845, 0.0, 1.0), 0.0, 1.0);
                        float _1883 = 1.0 - _1870;
                        vec3 _1908 = (((((_1656 * lightColor[_1619].xyz) * max(((_1797 * _1797) + dot(_359, _1796)) / (_1797 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_1811, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_1619].xyz * clamp(dot((-_1843) / _1847, lightAim[_1619].xyz), 0.0, 1.0)) / vec3(max(_1845 * _1845, 0.00999999977648258209228515625))) * _1862) * ((_377 + ((vec3(_969) - _377) * pow(1.0 - clamp(dot(_273, _1864), 0.0, 1.0), 5.0))) * min((((_1870 / (_1874 * _1874)) * _1877) * _1877) * (0.5 / max((_1862 * sqrt(((_379 * _379) * _1883) + _1870)) + (_379 * sqrt(((_1862 * _1862) * _1883) + _1870)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _1808;
                        _1910 = _1908 * _1808;
                        break;
                    } while(false);
                    _2127 = _1910;
                    break;
                }
                vec3 _1911 = lightPlace[_1619].xyz - pass_TEXCOORD0;
                float _1912 = dot(_1911, _1911);
                bool _1913 = _1642 == 3;
                float _1920;
                if (_1913)
                {
                    _1920 = max(length(lightSide[_1619].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _1920 = 0.0;
                }
                float _1921 = lightPlace[_1619].w + _1920;
                if (_1912 > (_1921 * _1921))
                {
                    _2127 = vec3(0.0);
                    break;
                }
                vec3 _1972;
                float _1973;
                vec3 _1974;
                if (_1913)
                {
                    vec3 _1930 = lightSide[_1619].xyz / vec3(_1920);
                    float _1931 = dot(_1911, _1930);
                    float _1938 = max(sqrt(max(_1912 - (_1931 * _1931), 0.0)), max(lightAim[_1619].w, 0.0500000007450580596923828125));
                    vec3 _1942 = lightPlace[_1619].xyz + (_1930 * clamp(-_1931, -_1920, _1920));
                    vec3 _1943 = _1942 - pass_TEXCOORD0;
                    float _1959 = dot(lightSide[_1619].xyz, _517);
                    _1972 = lightPlace[_1619].xyz + (lightSide[_1619].xyz * clamp(((dot(_517, _1911) * _1959) - dot(_1911, lightSide[_1619].xyz)) / max(dot(lightSide[_1619].xyz, lightSide[_1619].xyz) - (_1959 * _1959), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _1973 = ((atan((_1920 + _1931) / _1938) + atan((_1920 - _1931) / _1938)) / ((2.0 * _1920) * _1938)) * max(dot(_1943, _1943), max(lightAim[_1619].w * lightAim[_1619].w, 0.00999999977648258209228515625));
                    _1974 = _1942;
                }
                else
                {
                    _1972 = lightPlace[_1619].xyz;
                    _1973 = 1.0;
                    _1974 = lightPlace[_1619].xyz;
                }
                vec3 _1975 = _1974 - pass_TEXCOORD0;
                float _1976 = dot(_1975, _1975);
                float _1978 = _1976 / (lightPlace[_1619].w * lightPlace[_1619].w);
                float _1981 = clamp(1.0 - (_1978 * _1978), 0.0, 1.0);
                vec3 _1988 = (lightColor[_1619].xyz * ((_1981 * _1981) / max(_1976, max(lightAim[_1619].w * lightAim[_1619].w, 0.00999999977648258209228515625)))) * _1973;
                vec3 _1991 = _1975 * inversesqrt(max(_1976, 9.9999999747524270787835121154785e-07));
                vec3 _2004;
                if (_1642 == 1)
                {
                    float _2001 = clamp((dot(-_1991, lightAim[_1619].xyz) - lightSide[_1619].x) * lightSide[_1619].y, 0.0, 1.0);
                    _2004 = _1988 * (_2001 * _2001);
                }
                else
                {
                    _2004 = _1988;
                }
                bool _2009;
                if (lightAim[_1619].w <= 0.0)
                {
                    _2009 = _1642 != 3;
                }
                else
                {
                    _2009 = false;
                }
                if (_2009)
                {
                    float _2013 = clamp(dot(_359, _1991), 0.0, 1.0);
                    vec3 _2015 = normalize(_1991 + _273);
                    float _2017 = clamp(dot(_359, _2015), 0.0, 1.0);
                    float _2020 = _373 * _373;
                    float _2021 = _2020 * _2020;
                    float _2025 = (((_2017 * _2021) - _2017) * _2017) + 1.0;
                    float _2027 = _2020 / clamp(_2020, 0.0, 1.0);
                    float _2033 = 1.0 - _2021;
                    _2127 = (_2004 * _2013) * (_1656 + ((_377 + ((vec3(_969) - _377) * pow(1.0 - clamp(dot(_273, _2015), 0.0, 1.0), 5.0))) * min((((_2021 / (_2025 * _2025)) * _2027) * _2027) * (0.5 / max((_2013 * sqrt(((_379 * _379) * _2033) + _2021)) + (_379 * sqrt(((_2013 * _2013) * _2033) + _2021)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _2058 = _1972 - pass_TEXCOORD0;
                vec3 _2061 = (_517 * dot(_2058, _517)) - _2058;
                vec3 _2068 = _2058 + (_2061 * clamp(lightAim[_1619].w * inversesqrt(max(dot(_2061, _2061), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _2070 = max(length(_2068), 0.001000000047497451305389404296875);
                vec3 _2076 = _2068 / vec3(_2070);
                float _2081 = clamp(dot(_359, _2076), 0.0, 1.0);
                vec3 _2083 = normalize(_2076 + _273);
                float _2085 = clamp(dot(_359, _2083), 0.0, 1.0);
                float _2088 = _373 * _373;
                float _2089 = _2088 * _2088;
                float _2093 = (((_2085 * _2089) - _2085) * _2085) + 1.0;
                float _2096 = _2088 / clamp(_2088 + clamp((lightAim[_1619].w * 0.5) / _2070, 0.0, 1.0), 0.0, 1.0);
                float _2102 = 1.0 - _2089;
                _2127 = ((_2004 * clamp(dot(_359, _1991), 0.0, 1.0)) * _1656) + ((_2004 * _2081) * ((_377 + ((vec3(_969) - _377) * pow(1.0 - clamp(dot(_273, _2083), 0.0, 1.0), 5.0))) * min((((_2089 / (_2093 * _2093)) * _2096) * _2096) * (0.5 / max((_2081 * sqrt(((_379 * _379) * _2102) + _2089)) + (_379 * sqrt(((_2081 * _2081) * _2102) + _2089)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _2133;
            if (_1645 >= 0)
            {
                _2133 = any(greaterThan(_2127, vec3(0.0)));
            }
            else
            {
                _2133 = false;
            }
            vec3 _2315;
            if (_2133)
            {
                float _2313;
                do
                {
                    vec3 _2140 = pass_TEXCOORD0 - lightPlace[_1619].xyz;
                    float _2149 = ((2.0 * lightShadowPlace[_1645].w) * length(_2140)) / (lightShadowPlace[_1645].z / lightShadowTexel);
                    vec3 _2159 = _2140 + ((_359 * _2149) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_359, -normalize(_2140)), 0.0, 1.0)))));
                    bool _2165;
                    if (_1642 != 0)
                    {
                        _2165 = _1642 == 3;
                    }
                    else
                    {
                        _2165 = true;
                    }
                    vec3 _2243;
                    vec2 _2244;
                    if (_2165)
                    {
                        int _2234;
                        vec3 _2235;
                        do
                        {
                            vec3 _2183 = abs(_2159);
                            float _2184 = _2183.x;
                            float _2185 = _2183.y;
                            bool _2191;
                            if (_2184 >= _2185)
                            {
                                _2191 = _2184 >= _2183.z;
                            }
                            else
                            {
                                _2191 = false;
                            }
                            if (_2191)
                            {
                                bool _2195 = _2159.x > 0.0;
                                float _2203;
                                if (_2195)
                                {
                                    _2203 = _2159.z;
                                }
                                else
                                {
                                    _2203 = -_2159.z;
                                }
                                _2234 = _2195 ? 0 : 1;
                                _2235 = vec3(_2203, _2159.y, _2184);
                                break;
                            }
                            float _2206 = _2183.z;
                            if (_2185 >= _2206)
                            {
                                bool _2211 = _2159.y > 0.0;
                                float _2219;
                                if (_2211)
                                {
                                    _2219 = _2159.x;
                                }
                                else
                                {
                                    _2219 = -_2159.x;
                                }
                                _2234 = _2211 ? 2 : 3;
                                _2235 = vec3(_2219, _2159.z, _2185);
                                break;
                            }
                            bool _2223 = _2159.z > 0.0;
                            float _2231;
                            if (_2223)
                            {
                                _2231 = -_2159.x;
                            }
                            else
                            {
                                _2231 = _2159.x;
                            }
                            _2234 = _2223 ? 4 : 5;
                            _2235 = vec3(_2231, _2159.y, _2206);
                            break;
                        } while(false);
                        _2243 = _2235;
                        _2244 = lightShadowPlace[_1645].xy + (vec2(float(_2234 - 3 * (_2234 / 3)), float(_2234 / 3)) * lightShadowPlace[_1645].z);
                    }
                    else
                    {
                        bvec3 _2172 = bvec3(abs(lightAim[_1619].y) > 0.9900000095367431640625);
                        vec3 _2175 = normalize(cross(lightAim[_1619].xyz, vec3(_2172.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _2172.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _2172.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _2243 = vec3(dot(_2159, _2175), dot(_2159, cross(_2175, lightAim[_1619].xyz)), dot(_2159, lightAim[_1619].xyz));
                        _2244 = lightShadowPlace[_1645].xy;
                    }
                    if (_2243.z <= 0.0500000007450580596923828125)
                    {
                        _2313 = 1.0;
                        break;
                    }
                    vec2 _2254 = ((_2243.xy / vec2(_2243.z * lightShadowPlace[_1645].w)) * 0.5) + vec2(0.5);
                    bool _2262;
                    if (!any(lessThan(_2254, vec2(0.0))))
                    {
                        _2262 = any(greaterThan(_2254, vec2(1.0)));
                    }
                    else
                    {
                        _2262 = true;
                    }
                    if (_2262)
                    {
                        _2313 = 1.0;
                        break;
                    }
                    float _2272 = (lightPlace[_1619].w / (lightPlace[_1619].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_2243.z - (_2149 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _2273 = vec2(lightShadowTexel);
                    vec2 _2274 = _2244 + _2273;
                    vec2 _2277 = (_2244 + vec2(lightShadowPlace[_1645].z)) - _2273;
                    vec2 _2279 = _2244 + (_2254 * lightShadowPlace[_1645].z);
                    float _2280 = lightShadowTexel * 1.7000000476837158203125;
                    float _2288;
                    _2288 = textureLod(lightShadowMap, vec3(clamp(_2279, _2274, _2277), _2272), 0.0) * 1.5;
                    for (int _2291 = 0; _2291 < 8; )
                    {
                        float _2297 = (float(_2291) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _2288 += textureLod(lightShadowMap, vec3(clamp(_2279 + ((vec2(cos(_2297), sin(_2297)) * (((_2291 - 2 * (_2291 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _2280), _2274, _2277), _2272), 0.0);
                        _2291++;
                        continue;
                    }
                    _2313 = _2288 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _2315 = _2127 * _2313;
            }
            else
            {
                _2315 = _2127;
            }
            _1617 = _1616 + _2315;
            _1616 = _1617;
            _1619++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2334;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2327 = texture(texture5, pass_TEXCOORD1).xyz;
        _2334 = surfaceGlow.xyz * (_2327 * ((_2327 * ((_2327 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2334 = surfaceGlow.xyz;
    }
    vec3 _2338 = (_1616 + _2334) * exposure;
    vec3 _2410;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2410 = _2338;
            break;
        }
        float _2347 = max(length(_380), 0.001000000047497451305389404296875);
        float _2349 = dot(_380, sunDirection) / _2347;
        float _2352 = airAhead * airAhead;
        float _2358 = inversesqrt(max((1.0 + _2352) - ((2.0 * airAhead) * _2349), 9.9999997473787516355514526367188e-05));
        float _2387 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2390 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2391 = _2390 - _2387;
        float _2405;
        if (abs(_2391) > 0.001000000047497451305389404296875)
        {
            _2405 = (exp(-_2387) - exp(-_2390)) / _2391;
        }
        else
        {
            _2405 = exp(-_2387);
        }
        _2410 = mix(((airEven * (1.0 + (_2349 * _2349))) + (airForward * ((((1.0 - _2352) * _2358) * _2358) * _2358))) + airAround, _2338, exp((-airHides) * (_2347 * _2405)));
        break;
    } while(false);
    vec3 _2448;
    if (isUnbounded != 0)
    {
        _2448 = _2410;
    }
    else
    {
        vec3 _2447;
        do
        {
            float _2423 = max(_2410.x, max(_2410.y, _2410.z));
            if (_2423 < 0.7599999904632568359375)
            {
                _2447 = _2410;
                break;
            }
            float _2429 = 1.0 - (0.0576000027358531951904296875 / (_2423 + (-0.519999980926513671875)));
            _2447 = mix(mix(vec3(_2429), (_2410 * _2429) / vec3(_2423), vec3(1.0 / ((0.1500000059604644775390625 * (_2423 - _2429)) + 1.0))), mix(_2410, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2410, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2410)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2448 = _2447;
    }
    vec3 _2519;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2519 = _2448;
            break;
        }
        vec2 _2456 = _380.xz;
        float _2461 = sqrt(dot(_2456, _2456) * dot(sunDirection.xz, sunDirection.xz));
        float _2469;
        if (_2461 > 9.9999997473787516355514526367188e-05)
        {
            _2469 = clamp(dot(_2456, sunDirection.xz) / _2461, 0.0, 1.0);
        }
        else
        {
            _2469 = 0.0;
        }
        float _2496 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2499 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2500 = _2499 - _2496;
        float _2514;
        if (abs(_2500) > 0.001000000047497451305389404296875)
        {
            _2514 = (exp(-_2496) - exp(-_2499)) / _2500;
        }
        else
        {
            _2514 = exp(-_2496);
        }
        _2519 = mix(mix(fogColor, fogSunColor, vec3(_2469)) + (fogGlow * pow(clamp(dot(normalize(_380), sunDirection), 0.0, 1.0), 12.0)), _2448, vec3(exp(((-fogThickness) * length(_380)) * _2514)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2519, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _253);
}
