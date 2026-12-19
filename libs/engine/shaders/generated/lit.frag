// Made from lit.frag.hlsl by tools/build_shaders.py; edit that file instead. 03f80e614541af46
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
    vec4 _241 = texture(texture0, pass_TEXCOORD1);
    vec4 _245 = (_241 * colDiffuse) * pass_TEXCOORD2;
    float _246 = _245.w;
    if (_246 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _252 = _245.xyz;
    vec3 _257 = _252 * ((_252 * ((_252 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _262 = normalize(pass_TEXCOORD3);
    vec3 _266 = normalize(viewPos - pass_TEXCOORD0);
    float _279;
    if ((surfaceMaps & 1) != 0)
    {
        _279 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _279 = surfaceNumbers.x;
    }
    float _290;
    if ((surfaceMaps & 4) != 0)
    {
        _290 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _290 = surfaceNumbers.y;
    }
    float _300;
    if ((surfaceMaps & 8) != 0)
    {
        _300 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _300 = 1.0;
    }
    vec3 _352;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _315 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _316 = dFdx(pass_TEXCOORD0);
        vec2 _318 = dFdx(pass_TEXCOORD1);
        vec2 _319 = dFdy(pass_TEXCOORD1);
        vec3 _320 = cross(dFdy(pass_TEXCOORD0), _262);
        vec3 _321 = cross(_262, _316);
        vec3 _326 = (_320 * _318.x) + (_321 * _319.x);
        vec3 _331 = (_320 * _318.y) + (_321 * _319.y);
        float _340 = inversesqrt(max(max(dot(_326, _326), dot(_331, _331)), 9.9999996826552253889678874634872e-21)) * ((dot(_316, _320) < 0.0) ? (-1.0) : 1.0);
        _352 = normalize((((_326 * _340) * _315.x) - ((_331 * _340) * _315.y)) + (_262 * _315.z));
    }
    else
    {
        _352 = _262;
    }
    float _353 = clamp(_290, 0.07999999821186065673828125, 1.0);
    vec3 _354 = dFdx(_352);
    vec3 _355 = dFdy(_352);
    float _360 = _353 * _353;
    float _366 = sqrt(sqrt(clamp((_360 * _360) + min(0.25 * (dot(_354, _354) + dot(_355, _355)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _368 = _257 * (1.0 - _279);
    vec3 _370 = mix(vec3(0.039999999105930328369140625), _257, vec3(_279));
    float _372 = max(dot(_352, _266), 0.001000000047497451305389404296875);
    vec3 _373 = pass_TEXCOORD0 - viewPos;
    float _376 = dot(_373, viewForward);
    float _434;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _434 = 1.0;
            break;
        }
        vec2 _391 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _392 = floor(_391);
        vec2 _393 = _391 - _392;
        float _395;
        float _398;
        _395 = 0.0;
        _398 = 0.0;
        for (int _400 = 0; _400 < 4; )
        {
            vec2 _408 = vec2(float(_400 - 2 * (_400 / 2)), float(_400 / 2));
            vec4 _417 = textureLod(nookMap, ((_392 + _408) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _419 = mix(vec2(1.0) - _393, _393, _408);
            float _430 = ((_419.x * _419.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_417.y - _376) / max(_376, 0.100000001490116119384765625)));
            _395 += _430;
            _398 += (_417.x * _430);
            _400++;
            continue;
        }
        _434 = _398 / _395;
        break;
    } while(false);
    bool _436 = (surfaceMaps & 32) != 0;
    float _441;
    if (_436)
    {
        _441 = mix(1.0, _434, 0.5);
    }
    else
    {
        _441 = _434;
    }
    float _442 = min(_300, _441);
    vec3 _443 = _352 * _352;
    bool _445 = _352.x < 0.0;
    bool _452 = _352.y < 0.0;
    bool _460 = _352.z < 0.0;
    vec3 _467 = (((ambientCube[int(_445)] * _443.x) + (ambientCube[_452 ? 3 : 2] * _443.y)) + (ambientCube[_460 ? 5 : 4] * _443.z)).xyz;
    vec3 _508;
    if (_436)
    {
        vec3 _474 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _475 = _262 * _262;
        _508 = ((_474 * _474) * bakedRange) * clamp(_467 / max((((ambientCube[int(_262.x < 0.0)] * _475.x) + (ambientCube[(_262.y < 0.0) ? 3 : 2] * _475.y)) + (ambientCube[(_262.z < 0.0) ? 5 : 4] * _475.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _508 = _467;
    }
    vec3 _510 = reflect(-_266, _352);
    float _514 = clamp((_366 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _516 = min(floor(_514), 4.0);
    vec4 _518;
    _518 = vec4(0.0);
    vec4 _519;
    int _521 = 0;
    for (;;)
    {
        bool _531;
        if (_521 < 4)
        {
            _531 = _521 < roomCount;
        }
        else
        {
            _531 = false;
        }
        if (_531)
        {
            vec3 _540 = roomHigh[_521].xyz - pass_TEXCOORD0;
            vec3 _541 = min(pass_TEXCOORD0 - roomLow[_521].xyz, _540);
            float _547 = min(_541.x, min(_541.y, _541.z)) + 0.0500000007450580596923828125;
            float _552 = clamp(_547 * 2.857142925262451171875, 0.0, 1.0) + ((_547 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_552 <= 0.0)
            {
                _519 = _518;
                int _522 = _521 + 1;
                _518 = _519;
                _521 = _522;
                continue;
            }
            float _556 = _510.x;
            float _563;
            if (_556 < 0.0)
            {
                _563 = min(_556, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _563 = max(_556, 9.9999997473787516355514526367188e-06);
            }
            float _564 = _510.y;
            float _571;
            if (_564 < 0.0)
            {
                _571 = min(_564, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _571 = max(_564, 9.9999997473787516355514526367188e-06);
            }
            float _572 = _510.z;
            float _579;
            if (_572 < 0.0)
            {
                _579 = min(_572, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _579 = max(_572, 9.9999997473787516355514526367188e-06);
            }
            vec3 _580 = vec3(_563, _571, _579);
            vec3 _584 = max((roomLow[_521].xyz - pass_TEXCOORD0) / _580, _540 / _580);
            vec3 _597 = normalize((pass_TEXCOORD0 + (_580 * max(min(_584.x, min(_584.y, _584.z)), 0.0))) - roomPlace[_521].xyz);
            float _599 = exp2(-_516);
            vec2 _602 = vec2(2.0, reflectionRows);
            float _605 = reflectionSize * _599;
            vec3 _615 = _597 / vec3((abs(_597.x) + abs(_597.y)) + abs(_597.z));
            vec2 _622 = vec2((_615.x < 0.0) ? (-1.0) : 1.0, (_615.z < 0.0) ? (-1.0) : 1.0);
            bool _624 = _615.y >= 0.0;
            vec2 _633;
            if (_624)
            {
                _633 = _615.xz;
            }
            else
            {
                _633 = (vec2(1.0) - abs(_615.zx)) * _622;
            }
            float _643 = float(_521);
            float _654 = exp2((-1.0) - _516);
            float _655 = reflectionSize * _654;
            vec2 _664;
            if (_624)
            {
                _664 = _615.xz;
            }
            else
            {
                _664 = (vec2(1.0) - abs(_615.zx)) * _622;
            }
            vec3 _685 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _599), _643) + ((((((_633 * 0.5) + vec2(0.5)) * (_605 - 2.0)) + vec2(1.0)) / vec2(_605)) * _599)) / _602, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _654), _643) + ((((((_664 * 0.5) + vec2(0.5)) * (_655 - 2.0)) + vec2(1.0)) / vec2(_655)) * _654)) / _602, 0.0).xyz, vec3(_514 - _516));
            _519 = _518 + (vec4(_685, 1.0) * _552);
            int _522 = _521 + 1;
            _518 = _519;
            _521 = _522;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _706;
    if (_518.w > 0.0)
    {
        _706 = vec4(_518.xyz / vec3(_518.w), clamp(_518.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _706 = vec4(0.0);
    }
    vec4 _708;
    _708 = vec4(0.0);
    vec4 _709;
    int _711 = 0;
    for (;;)
    {
        bool _721;
        if (_711 < 4)
        {
            _721 = _711 < roomCount;
        }
        else
        {
            _721 = false;
        }
        if (_721)
        {
            vec3 _730 = roomHigh[_711].xyz - pass_TEXCOORD0;
            vec3 _731 = min(pass_TEXCOORD0 - roomLow[_711].xyz, _730);
            float _737 = min(_731.x, min(_731.y, _731.z)) + 0.0500000007450580596923828125;
            float _742 = clamp(_737 * 2.857142925262451171875, 0.0, 1.0) + ((_737 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_742 <= 0.0)
            {
                _709 = _708;
                int _712 = _711 + 1;
                _708 = _709;
                _711 = _712;
                continue;
            }
            float _751;
            if (_445)
            {
                _751 = min(_352.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _751 = max(_352.x, 9.9999997473787516355514526367188e-06);
            }
            float _757;
            if (_452)
            {
                _757 = min(_352.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _757 = max(_352.y, 9.9999997473787516355514526367188e-06);
            }
            float _763;
            if (_460)
            {
                _763 = min(_352.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _763 = max(_352.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _764 = vec3(_751, _757, _763);
            vec3 _768 = max((roomLow[_711].xyz - pass_TEXCOORD0) / _764, _730 / _764);
            vec3 _781 = normalize((pass_TEXCOORD0 + (_764 * max(min(_768.x, min(_768.y, _768.z)), 0.0))) - roomPlace[_711].xyz);
            float _787 = reflectionSize * 0.03125;
            vec3 _797 = _781 / vec3((abs(_781.x) + abs(_781.y)) + abs(_781.z));
            vec2 _815;
            if (_797.y >= 0.0)
            {
                _815 = _797.xz;
            }
            else
            {
                _815 = (vec2(1.0) - abs(_797.zx)) * vec2((_797.x < 0.0) ? (-1.0) : 1.0, (_797.z < 0.0) ? (-1.0) : 1.0);
            }
            _709 = _708 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_711)) + ((((((_815 * 0.5) + vec2(0.5)) * (_787 - 2.0)) + vec2(1.0)) / vec2(_787)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _742);
            int _712 = _711 + 1;
            _708 = _709;
            _711 = _712;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _852;
    if (_708.w > 0.0)
    {
        _852 = vec4(_708.xyz / vec3(_708.w), clamp(_708.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _852 = vec4(0.0);
    }
    bool _855 = skyRow >= 0;
    bool _861;
    if (_855)
    {
        _861 = bakedRange <= 0.0;
    }
    else
    {
        _861 = false;
    }
    vec3 _934;
    if (_861)
    {
        float _891 = reflectionSize * 0.03125;
        vec3 _898 = _352 / vec3((abs(_352.x) + abs(_352.y)) + abs(_352.z));
        vec2 _916;
        if (_898.y >= 0.0)
        {
            _916 = _898.xz;
        }
        else
        {
            _916 = (vec2(1.0) - abs(_898.zx)) * vec2((_898.x < 0.0) ? (-1.0) : 1.0, (_898.z < 0.0) ? (-1.0) : 1.0);
        }
        _934 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_916 * 0.5) + vec2(0.5)) * (_891 - 2.0)) + vec2(1.0)) / vec2(_891)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _885;
        do
        {
            if (bakedRange > 0.0)
            {
                _885 = _467;
                break;
            }
            _885 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_352.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _352.y)));
            break;
        } while(false);
        _934 = _885;
    }
    float _943 = clamp(dot(_508, vec3(0.333000004291534423828125)) / max(dot(mix(_934, _852.xyz, vec3(_852.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _945 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _366) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _946 = _945.x;
    vec2 _956 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_946 * _946, exp2((-9.27999973297119140625) * _372)) * _946) + _945.y)) + _945.zw;
    float _962 = clamp(50.0 * _370.y, 0.0, 1.0);
    bool _971;
    if (_855)
    {
        _971 = bakedRange <= 0.0;
    }
    else
    {
        _971 = false;
    }
    vec3 _1113;
    if (_971)
    {
        float _1026 = exp2(-_516);
        vec2 _1029 = vec2(2.0, reflectionRows);
        float _1032 = reflectionSize * _1026;
        vec3 _1042 = _510 / vec3((abs(_510.x) + abs(_510.y)) + abs(_510.z));
        vec2 _1049 = vec2((_1042.x < 0.0) ? (-1.0) : 1.0, (_1042.z < 0.0) ? (-1.0) : 1.0);
        bool _1051 = _1042.y >= 0.0;
        vec2 _1060;
        if (_1051)
        {
            _1060 = _1042.xz;
        }
        else
        {
            _1060 = (vec2(1.0) - abs(_1042.zx)) * _1049;
        }
        float _1070 = float(skyRow);
        float _1081 = exp2((-1.0) - _516);
        float _1082 = reflectionSize * _1081;
        vec2 _1091;
        if (_1051)
        {
            _1091 = _1042.xz;
        }
        else
        {
            _1091 = (vec2(1.0) - abs(_1042.zx)) * _1049;
        }
        _1113 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1026), _1070) + ((((((_1060 * 0.5) + vec2(0.5)) * (_1032 - 2.0)) + vec2(1.0)) / vec2(_1032)) * _1026)) / _1029, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1081), _1070) + ((((((_1091 * 0.5) + vec2(0.5)) * (_1082 - 2.0)) + vec2(1.0)) / vec2(_1082)) * _1081)) / _1029, 0.0).xyz, vec3(_514 - _516));
    }
    else
    {
        vec3 _1024;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _982 = _510 * _510;
                _1024 = (((ambientCube[int(_510.x < 0.0)] * _982.x) + (ambientCube[(_510.y < 0.0) ? 3 : 2] * _982.y)) + (ambientCube[(_510.z < 0.0) ? 5 : 4] * _982.z)).xyz;
                break;
            }
            float _1011 = _510.y;
            float _1016 = _366 * _366;
            _1024 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1011, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1016, 0.0199999995529651641845703125 + _1016, _1011)));
            break;
        } while(false);
        _1113 = _1024;
    }
    vec3 _1135 = ((_508 * _368) * _442) + ((mix(_1113 * _943, _706.xyz * mix(1.0, _943, clamp(_366 * 2.0, 0.0, 1.0)), vec3(_706.w)) * ((_370 * _956.x) + vec3(_956.y * _962))) * clamp((pow(_372 + _442, exp2(((-16.0) * _366) - 1.0)) - 1.0) + _442, 0.0, 1.0));
    vec3 _1138 = normalize(sunDirection);
    vec3 _1607;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1557;
        do
        {
            vec3 _1153 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1154 = dFdx(_1153);
            vec3 _1155 = dFdy(_1153);
            if (shadowsEnabled == 0)
            {
                _1557 = 0.0;
                break;
            }
            float _1161 = dot(_262, _1138);
            if (_1161 <= 0.0)
            {
                _1557 = 1.0;
                break;
            }
            float _1165 = _1153.z;
            if (_1165 > 1.0)
            {
                _1557 = 0.0;
                break;
            }
            float _1172 = 1.0 - (20.0 * shadowTexel);
            vec2 _1176 = _1153.xy - vec2(0.5);
            vec2 _1181 = abs((_1176 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1185 = max(_1181.x, _1181.y) * 2.0;
            bool _1192;
            if (_1185 >= _1172)
            {
                _1192 = shadowCount > 1;
            }
            else
            {
                _1192 = false;
            }
            float _1206;
            if (_1192)
            {
                vec2 _1201 = abs((_1176 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1206 = max(_1201.x, _1201.y) * 2.0;
            }
            else
            {
                _1206 = _1185;
            }
            bool _1214;
            if (_1206 >= _1172)
            {
                _1214 = shadowCount > 2;
            }
            else
            {
                _1214 = false;
            }
            float _1228;
            if (_1214)
            {
                vec2 _1223 = abs((_1176 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1228 = max(_1223.x, _1223.y) * 2.0;
            }
            else
            {
                _1228 = _1206;
            }
            bool _1236;
            if (_1228 >= _1172)
            {
                _1236 = shadowCount > 3;
            }
            else
            {
                _1236 = false;
            }
            float _1250;
            if (_1236)
            {
                vec2 _1245 = abs((_1176 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1250 = max(_1245.x, _1245.y) * 2.0;
            }
            else
            {
                _1250 = _1228;
            }
            int _1251 = _1236 ? 3 : (_1214 ? 2 : int(_1192));
            if (_1250 >= _1172)
            {
                _1557 = 0.0;
                break;
            }
            float _1260 = _1154.x;
            float _1261 = _1155.y;
            float _1263 = _1154.y;
            float _1264 = _1155.x;
            float _1267 = _1154.z;
            float _1269 = _1155.z;
            float _1285 = min(max(sqrt(1.0 - min(_1161 * _1161, 1.0)) / _1161, ((length(vec2((_1267 * _1261) - (_1263 * _1269), (_1260 * _1269) - (_1267 * _1264))) / max(abs((_1260 * _1261) - (_1263 * _1264)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1289 = bvec3(abs(_1138.y) > 0.9900000095367431640625);
            vec3 _1292 = normalize(cross(vec3(_1289.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1289.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1289.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1138));
            vec2 _1311 = _1154.xy;
            vec3 _1315 = vec3(_1311 * shadowAreas[_1251].x, _1267);
            vec2 _1316 = _1155.xy;
            vec3 _1320 = vec3(_1316 * shadowAreas[_1251].x, _1269);
            float _1328 = 1.0 + (2.5 * _1285);
            float _1330 = shadowTexel * 0.75;
            vec2 _1332 = ((vec2(dot(_262, _1292), dot(_262, cross(_1138, _1292))) * 1.5) * clamp(_1285 * 0.25, 0.0, 1.0)) * shadowTexel;
            float _1334 = _1165 - ((shadowTexelDepth / shadowAreas[_1251].x) * _1328);
            vec2 _1342 = abs(_1315.xy) + abs(_1320.xy);
            float _1346 = max(max(_1342.x, _1342.y), 1.0000000116860974230803549289703e-07);
            float _1347 = 10.0 * shadowTexel;
            float _1349 = min(1.0, _1347 / _1346);
            float _1350 = 0.560000002384185791015625 * _1349;
            vec3 _1351 = _1315 * _1350;
            float _1352 = 0.189999997615814208984375 * _1349;
            vec3 _1353 = _1315 * _1352;
            vec3 _1354 = _1320 * _1350;
            vec3 _1355 = _1320 * _1352;
            float _1357 = shadowTexel * (-0.75);
            vec3 _1358 = vec3(_1357, _1357, 0.0);
            vec3 _1359 = (_1353 + _1354) + _1358;
            vec2 _1363 = vec2(float(_1251 - 2 * (_1251 / 2)), float(_1251 / 2)) + vec3(vec3(((_1176 * shadowAreas[_1251].x) + vec2(0.5)) + shadowAreas[_1251].yz, _1165).xy + _1332, _1334).xy;
            vec3 _1375 = vec3(_1330, _1357, 0.0);
            vec3 _1376 = (_1351 - _1355) + _1375;
            vec3 _1389 = vec3(_1357, _1330, 0.0);
            vec3 _1390 = (_1355 - _1351) + _1389;
            vec3 _1402 = vec3(_1330, _1330, 0.0);
            vec3 _1404 = (_1402 - _1353) - _1354;
            float _1417 = 2.5 * shadowTexel;
            float _1419 = shadowTexel * 0.3125;
            float _1428 = clamp(((((((textureLod(shadowMap, vec3((_1363 + _1359.xy) * shadowSpace, _1334 + min(_1359.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1363 + _1376.xy) * shadowSpace, _1334 + min(_1376.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1363 + _1390.xy) * shadowSpace, _1334 + min(_1390.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1363 + _1404.xy) * shadowSpace, _1334 + min(_1404.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1417 / clamp(1.5 * _1346, _1419, _1417), shadowSharpness)) + 0.5, 0.0, 1.0);
            float _1432 = clamp(((_1250 - _1172) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _1555;
            if (_1432 > 0.0)
            {
                int _1436 = _1251 + 1;
                float _1553;
                if (_1436 < shadowCount)
                {
                    vec3 _1456 = vec3(_1311 * shadowAreas[_1436].x, _1267);
                    vec3 _1460 = vec3(_1316 * shadowAreas[_1436].x, _1269);
                    float _1470 = _1165 - ((shadowTexelDepth / shadowAreas[_1436].x) * _1328);
                    vec2 _1478 = abs(_1456.xy) + abs(_1460.xy);
                    float _1482 = max(max(_1478.x, _1478.y), 1.0000000116860974230803549289703e-07);
                    float _1484 = min(1.0, _1347 / _1482);
                    float _1485 = 0.560000002384185791015625 * _1484;
                    vec3 _1486 = _1456 * _1485;
                    float _1487 = 0.189999997615814208984375 * _1484;
                    vec3 _1488 = _1456 * _1487;
                    vec3 _1489 = _1460 * _1485;
                    vec3 _1490 = _1460 * _1487;
                    vec3 _1492 = (_1488 + _1489) + _1358;
                    vec2 _1496 = vec2(float(_1436 - 2 * (_1436 / 2)), float(_1436 / 2)) + vec3(vec3(((_1176 * shadowAreas[_1436].x) + vec2(0.5)) + shadowAreas[_1436].yz, _1165).xy + _1332, _1470).xy;
                    vec3 _1506 = (_1486 - _1490) + _1375;
                    vec3 _1519 = (_1490 - _1486) + _1389;
                    vec3 _1532 = (_1402 - _1488) - _1489;
                    _1553 = clamp(((((((textureLod(shadowMap, vec3((_1496 + _1492.xy) * shadowSpace, _1470 + min(_1492.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1496 + _1506.xy) * shadowSpace, _1470 + min(_1506.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1496 + _1519.xy) * shadowSpace, _1470 + min(_1519.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1496 + _1532.xy) * shadowSpace, _1470 + min(_1532.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1417 / clamp(1.5 * _1482, _1419, _1417), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _1553 = 1.0;
                }
                _1555 = mix(_1428, _1553, _1432);
            }
            else
            {
                _1555 = _1428;
            }
            _1557 = 1.0 - _1555;
            break;
        } while(false);
        float _1560 = clamp(dot(_352, _1138), 0.0, 1.0);
        vec3 _1562 = normalize(_1138 + _266);
        float _1564 = clamp(dot(_352, _1562), 0.0, 1.0);
        float _1567 = _366 * _366;
        float _1568 = _1567 * _1567;
        float _1572 = (((_1564 * _1568) - _1564) * _1564) + 1.0;
        float _1574 = _1567 / clamp(_1567, 0.0, 1.0);
        float _1580 = 1.0 - _1568;
        _1607 = _1135 + (((sunColor * _1560) * (_368 + ((_370 + ((vec3(_962) - _370) * pow(1.0 - clamp(dot(_266, _1562), 0.0, 1.0), 5.0))) * min((((_1568 / (_1572 * _1572)) * _1574) * _1574) * (0.5 / max((_1560 * sqrt(((_372 * _372) * _1580) + _1568)) + (_372 * sqrt(((_1560 * _1560) * _1580) + _1568)), 9.9999997473787516355514526367188e-05)), 64.0)))) * (1.0 - _1557));
    }
    else
    {
        _1607 = _1135;
    }
    vec3 _1609;
    _1609 = _1607;
    vec3 _1610;
    int _1612 = 0;
    for (;;)
    {
        bool _1622;
        if (_1612 < 32)
        {
            _1622 = _1612 < lightCount;
        }
        else
        {
            _1622 = false;
        }
        if (_1622)
        {
            int _1634 = int(lightColor[_1612].w);
            int _1635 = _1634 & 3;
            int _1638 = ((_1634 >> 2) & 15) - 1;
            bvec3 _1648 = bvec3((_1634 & 64) != 0);
            vec3 _1649 = vec3(_1648.x ? vec3(0.0).x : _368.x, _1648.y ? vec3(0.0).y : _368.y, _1648.z ? vec3(0.0).z : _368.z);
            vec3 _2120;
            do
            {
                if (_1635 == 2)
                {
                    vec3 _1903;
                    do
                    {
                        vec3 _1657 = lightPlace[_1612].xyz - pass_TEXCOORD0;
                        float _1658 = dot(_1657, lightAim[_1612].xyz);
                        float _1660 = dot(_1657, _1657);
                        bool _1666;
                        if ((-_1658) > 0.0)
                        {
                            _1666 = _1660 > (lightPlace[_1612].w * lightPlace[_1612].w);
                        }
                        else
                        {
                            _1666 = true;
                        }
                        if (_1666)
                        {
                            _1903 = vec3(0.0);
                            break;
                        }
                        vec3 _1673 = normalize(cross(lightAim[_1612].xyz, lightSide[_1612].xyz)) * lightSide[_1612].w;
                        vec3 _1674 = lightPlace[_1612].xyz - lightSide[_1612].xyz;
                        vec3 _1677 = normalize((_1674 - _1673) - pass_TEXCOORD0);
                        vec3 _1678 = lightPlace[_1612].xyz + lightSide[_1612].xyz;
                        vec3 _1681 = normalize((_1678 - _1673) - pass_TEXCOORD0);
                        vec3 _1684 = normalize((_1678 + _1673) - pass_TEXCOORD0);
                        vec3 _1687 = normalize((_1674 + _1673) - pass_TEXCOORD0);
                        float _1689 = dot(_1677, _1681);
                        float _1690 = abs(_1689);
                        float _1698 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1690)) * _1690)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1690) * _1690));
                        float _1709;
                        if (_1689 > 0.0)
                        {
                            _1709 = _1698;
                        }
                        else
                        {
                            _1709 = (0.5 * inversesqrt(max(1.0 - (_1689 * _1689), 1.0000000116860974230803549289703e-07))) - _1698;
                        }
                        float _1712 = dot(_1681, _1684);
                        float _1713 = abs(_1712);
                        float _1721 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1713)) * _1713)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1713) * _1713));
                        float _1732;
                        if (_1712 > 0.0)
                        {
                            _1732 = _1721;
                        }
                        else
                        {
                            _1732 = (0.5 * inversesqrt(max(1.0 - (_1712 * _1712), 1.0000000116860974230803549289703e-07))) - _1721;
                        }
                        float _1736 = dot(_1684, _1687);
                        float _1737 = abs(_1736);
                        float _1745 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1737)) * _1737)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1737) * _1737));
                        float _1756;
                        if (_1736 > 0.0)
                        {
                            _1756 = _1745;
                        }
                        else
                        {
                            _1756 = (0.5 * inversesqrt(max(1.0 - (_1736 * _1736), 1.0000000116860974230803549289703e-07))) - _1745;
                        }
                        float _1760 = dot(_1687, _1677);
                        float _1761 = abs(_1760);
                        float _1769 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1761)) * _1761)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1761) * _1761));
                        float _1780;
                        if (_1760 > 0.0)
                        {
                            _1780 = _1769;
                        }
                        else
                        {
                            _1780 = (0.5 * inversesqrt(max(1.0 - (_1760 * _1760), 1.0000000116860974230803549289703e-07))) - _1769;
                        }
                        vec3 _1782 = (((cross(_1677, _1681) * _1709) + (cross(_1681, _1684) * _1732)) + (cross(_1684, _1687) * _1756)) + (cross(_1687, _1677) * _1780);
                        vec3 _1789;
                        if (dot(_1782, _1657) < 0.0)
                        {
                            _1789 = -_1782;
                        }
                        else
                        {
                            _1789 = _1782;
                        }
                        float _1790 = length(_1789);
                        float _1798 = _1660 / (lightPlace[_1612].w * lightPlace[_1612].w);
                        float _1801 = clamp(1.0 - (_1798 * _1798), 0.0, 1.0);
                        float _1804 = (4.0 * length(lightSide[_1612].xyz)) * lightSide[_1612].w;
                        float _1811 = dot(_510, lightAim[_1612].xyz);
                        float _1818;
                        if (_1811 < (-0.001000000047497451305389404296875))
                        {
                            _1818 = _1658 / _1811;
                        }
                        else
                        {
                            _1818 = sqrt(_1660);
                        }
                        vec3 _1821 = (pass_TEXCOORD0 + (_510 * _1818)) - lightPlace[_1612].xyz;
                        vec3 _1836 = ((lightPlace[_1612].xyz + (lightSide[_1612].xyz * clamp(dot(_1821, lightSide[_1612].xyz) / max(dot(lightSide[_1612].xyz, lightSide[_1612].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_1673 * clamp(dot(_1821, _1673) / max(dot(_1673, _1673), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _1838 = max(length(_1836), 0.001000000047497451305389404296875);
                        vec3 _1840 = vec3(_1838);
                        vec3 _1848 = _1836 / _1840;
                        float _1855 = clamp(dot(_352, _1848), 0.0, 1.0);
                        vec3 _1857 = normalize(_1848 + _266);
                        float _1859 = clamp(dot(_352, _1857), 0.0, 1.0);
                        float _1862 = _366 * _366;
                        float _1863 = _1862 * _1862;
                        float _1867 = (((_1859 * _1863) - _1859) * _1859) + 1.0;
                        float _1870 = _1862 / clamp(_1862 + clamp((sqrt(_1804) * 0.25) / _1838, 0.0, 1.0), 0.0, 1.0);
                        float _1876 = 1.0 - _1863;
                        vec3 _1901 = (((((_1649 * lightColor[_1612].xyz) * max(((_1790 * _1790) + dot(_352, _1789)) / (_1790 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_1804, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_1612].xyz * clamp(dot((-_1836) / _1840, lightAim[_1612].xyz), 0.0, 1.0)) / vec3(max(_1838 * _1838, 0.00999999977648258209228515625))) * _1855) * ((_370 + ((vec3(_962) - _370) * pow(1.0 - clamp(dot(_266, _1857), 0.0, 1.0), 5.0))) * min((((_1863 / (_1867 * _1867)) * _1870) * _1870) * (0.5 / max((_1855 * sqrt(((_372 * _372) * _1876) + _1863)) + (_372 * sqrt(((_1855 * _1855) * _1876) + _1863)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _1801;
                        _1903 = _1901 * _1801;
                        break;
                    } while(false);
                    _2120 = _1903;
                    break;
                }
                vec3 _1904 = lightPlace[_1612].xyz - pass_TEXCOORD0;
                float _1905 = dot(_1904, _1904);
                bool _1906 = _1635 == 3;
                float _1913;
                if (_1906)
                {
                    _1913 = max(length(lightSide[_1612].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _1913 = 0.0;
                }
                float _1914 = lightPlace[_1612].w + _1913;
                if (_1905 > (_1914 * _1914))
                {
                    _2120 = vec3(0.0);
                    break;
                }
                vec3 _1965;
                float _1966;
                vec3 _1967;
                if (_1906)
                {
                    vec3 _1923 = lightSide[_1612].xyz / vec3(_1913);
                    float _1924 = dot(_1904, _1923);
                    float _1931 = max(sqrt(max(_1905 - (_1924 * _1924), 0.0)), max(lightAim[_1612].w, 0.0500000007450580596923828125));
                    vec3 _1935 = lightPlace[_1612].xyz + (_1923 * clamp(-_1924, -_1913, _1913));
                    vec3 _1936 = _1935 - pass_TEXCOORD0;
                    float _1952 = dot(lightSide[_1612].xyz, _510);
                    _1965 = lightPlace[_1612].xyz + (lightSide[_1612].xyz * clamp(((dot(_510, _1904) * _1952) - dot(_1904, lightSide[_1612].xyz)) / max(dot(lightSide[_1612].xyz, lightSide[_1612].xyz) - (_1952 * _1952), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _1966 = ((atan((_1913 + _1924) / _1931) + atan((_1913 - _1924) / _1931)) / ((2.0 * _1913) * _1931)) * max(dot(_1936, _1936), max(lightAim[_1612].w * lightAim[_1612].w, 0.00999999977648258209228515625));
                    _1967 = _1935;
                }
                else
                {
                    _1965 = lightPlace[_1612].xyz;
                    _1966 = 1.0;
                    _1967 = lightPlace[_1612].xyz;
                }
                vec3 _1968 = _1967 - pass_TEXCOORD0;
                float _1969 = dot(_1968, _1968);
                float _1971 = _1969 / (lightPlace[_1612].w * lightPlace[_1612].w);
                float _1974 = clamp(1.0 - (_1971 * _1971), 0.0, 1.0);
                vec3 _1981 = (lightColor[_1612].xyz * ((_1974 * _1974) / max(_1969, max(lightAim[_1612].w * lightAim[_1612].w, 0.00999999977648258209228515625)))) * _1966;
                vec3 _1984 = _1968 * inversesqrt(max(_1969, 9.9999999747524270787835121154785e-07));
                vec3 _1997;
                if (_1635 == 1)
                {
                    float _1994 = clamp((dot(-_1984, lightAim[_1612].xyz) - lightSide[_1612].x) * lightSide[_1612].y, 0.0, 1.0);
                    _1997 = _1981 * (_1994 * _1994);
                }
                else
                {
                    _1997 = _1981;
                }
                bool _2002;
                if (lightAim[_1612].w <= 0.0)
                {
                    _2002 = _1635 != 3;
                }
                else
                {
                    _2002 = false;
                }
                if (_2002)
                {
                    float _2006 = clamp(dot(_352, _1984), 0.0, 1.0);
                    vec3 _2008 = normalize(_1984 + _266);
                    float _2010 = clamp(dot(_352, _2008), 0.0, 1.0);
                    float _2013 = _366 * _366;
                    float _2014 = _2013 * _2013;
                    float _2018 = (((_2010 * _2014) - _2010) * _2010) + 1.0;
                    float _2020 = _2013 / clamp(_2013, 0.0, 1.0);
                    float _2026 = 1.0 - _2014;
                    _2120 = (_1997 * _2006) * (_1649 + ((_370 + ((vec3(_962) - _370) * pow(1.0 - clamp(dot(_266, _2008), 0.0, 1.0), 5.0))) * min((((_2014 / (_2018 * _2018)) * _2020) * _2020) * (0.5 / max((_2006 * sqrt(((_372 * _372) * _2026) + _2014)) + (_372 * sqrt(((_2006 * _2006) * _2026) + _2014)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _2051 = _1965 - pass_TEXCOORD0;
                vec3 _2054 = (_510 * dot(_2051, _510)) - _2051;
                vec3 _2061 = _2051 + (_2054 * clamp(lightAim[_1612].w * inversesqrt(max(dot(_2054, _2054), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _2063 = max(length(_2061), 0.001000000047497451305389404296875);
                vec3 _2069 = _2061 / vec3(_2063);
                float _2074 = clamp(dot(_352, _2069), 0.0, 1.0);
                vec3 _2076 = normalize(_2069 + _266);
                float _2078 = clamp(dot(_352, _2076), 0.0, 1.0);
                float _2081 = _366 * _366;
                float _2082 = _2081 * _2081;
                float _2086 = (((_2078 * _2082) - _2078) * _2078) + 1.0;
                float _2089 = _2081 / clamp(_2081 + clamp((lightAim[_1612].w * 0.5) / _2063, 0.0, 1.0), 0.0, 1.0);
                float _2095 = 1.0 - _2082;
                _2120 = ((_1997 * clamp(dot(_352, _1984), 0.0, 1.0)) * _1649) + ((_1997 * _2074) * ((_370 + ((vec3(_962) - _370) * pow(1.0 - clamp(dot(_266, _2076), 0.0, 1.0), 5.0))) * min((((_2082 / (_2086 * _2086)) * _2089) * _2089) * (0.5 / max((_2074 * sqrt(((_372 * _372) * _2095) + _2082)) + (_372 * sqrt(((_2074 * _2074) * _2095) + _2082)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _2126;
            if (_1638 >= 0)
            {
                _2126 = any(greaterThan(_2120, vec3(0.0)));
            }
            else
            {
                _2126 = false;
            }
            vec3 _2308;
            if (_2126)
            {
                float _2306;
                do
                {
                    vec3 _2133 = pass_TEXCOORD0 - lightPlace[_1612].xyz;
                    float _2142 = ((2.0 * lightShadowPlace[_1638].w) * length(_2133)) / (lightShadowPlace[_1638].z / lightShadowTexel);
                    vec3 _2152 = _2133 + ((_352 * _2142) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_352, -normalize(_2133)), 0.0, 1.0)))));
                    bool _2158;
                    if (_1635 != 0)
                    {
                        _2158 = _1635 == 3;
                    }
                    else
                    {
                        _2158 = true;
                    }
                    vec3 _2236;
                    vec2 _2237;
                    if (_2158)
                    {
                        int _2227;
                        vec3 _2228;
                        do
                        {
                            vec3 _2176 = abs(_2152);
                            float _2177 = _2176.x;
                            float _2178 = _2176.y;
                            bool _2184;
                            if (_2177 >= _2178)
                            {
                                _2184 = _2177 >= _2176.z;
                            }
                            else
                            {
                                _2184 = false;
                            }
                            if (_2184)
                            {
                                bool _2188 = _2152.x > 0.0;
                                float _2196;
                                if (_2188)
                                {
                                    _2196 = _2152.z;
                                }
                                else
                                {
                                    _2196 = -_2152.z;
                                }
                                _2227 = _2188 ? 0 : 1;
                                _2228 = vec3(_2196, _2152.y, _2177);
                                break;
                            }
                            float _2199 = _2176.z;
                            if (_2178 >= _2199)
                            {
                                bool _2204 = _2152.y > 0.0;
                                float _2212;
                                if (_2204)
                                {
                                    _2212 = _2152.x;
                                }
                                else
                                {
                                    _2212 = -_2152.x;
                                }
                                _2227 = _2204 ? 2 : 3;
                                _2228 = vec3(_2212, _2152.z, _2178);
                                break;
                            }
                            bool _2216 = _2152.z > 0.0;
                            float _2224;
                            if (_2216)
                            {
                                _2224 = -_2152.x;
                            }
                            else
                            {
                                _2224 = _2152.x;
                            }
                            _2227 = _2216 ? 4 : 5;
                            _2228 = vec3(_2224, _2152.y, _2199);
                            break;
                        } while(false);
                        _2236 = _2228;
                        _2237 = lightShadowPlace[_1638].xy + (vec2(float(_2227 - 3 * (_2227 / 3)), float(_2227 / 3)) * lightShadowPlace[_1638].z);
                    }
                    else
                    {
                        bvec3 _2165 = bvec3(abs(lightAim[_1612].y) > 0.9900000095367431640625);
                        vec3 _2168 = normalize(cross(lightAim[_1612].xyz, vec3(_2165.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _2165.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _2165.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _2236 = vec3(dot(_2152, _2168), dot(_2152, cross(_2168, lightAim[_1612].xyz)), dot(_2152, lightAim[_1612].xyz));
                        _2237 = lightShadowPlace[_1638].xy;
                    }
                    if (_2236.z <= 0.0500000007450580596923828125)
                    {
                        _2306 = 1.0;
                        break;
                    }
                    vec2 _2247 = ((_2236.xy / vec2(_2236.z * lightShadowPlace[_1638].w)) * 0.5) + vec2(0.5);
                    bool _2255;
                    if (!any(lessThan(_2247, vec2(0.0))))
                    {
                        _2255 = any(greaterThan(_2247, vec2(1.0)));
                    }
                    else
                    {
                        _2255 = true;
                    }
                    if (_2255)
                    {
                        _2306 = 1.0;
                        break;
                    }
                    float _2265 = (lightPlace[_1612].w / (lightPlace[_1612].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_2236.z - (_2142 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _2266 = vec2(lightShadowTexel);
                    vec2 _2267 = _2237 + _2266;
                    vec2 _2270 = (_2237 + vec2(lightShadowPlace[_1638].z)) - _2266;
                    vec2 _2272 = _2237 + (_2247 * lightShadowPlace[_1638].z);
                    float _2273 = lightShadowTexel * 1.7000000476837158203125;
                    float _2281;
                    _2281 = textureLod(lightShadowMap, vec3(clamp(_2272, _2267, _2270), _2265), 0.0) * 1.5;
                    for (int _2284 = 0; _2284 < 8; )
                    {
                        float _2290 = (float(_2284) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _2281 += textureLod(lightShadowMap, vec3(clamp(_2272 + ((vec2(cos(_2290), sin(_2290)) * (((_2284 - 2 * (_2284 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _2273), _2267, _2270), _2265), 0.0);
                        _2284++;
                        continue;
                    }
                    _2306 = _2281 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _2308 = _2120 * _2306;
            }
            else
            {
                _2308 = _2120;
            }
            _1610 = _1609 + _2308;
            _1609 = _1610;
            _1612++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2327;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2320 = texture(texture5, pass_TEXCOORD1).xyz;
        _2327 = surfaceGlow.xyz * (_2320 * ((_2320 * ((_2320 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2327 = surfaceGlow.xyz;
    }
    vec3 _2331 = (_1609 + _2327) * exposure;
    vec3 _2369;
    if (isUnbounded != 0)
    {
        _2369 = _2331;
    }
    else
    {
        vec3 _2368;
        do
        {
            float _2344 = max(_2331.x, max(_2331.y, _2331.z));
            if (_2344 < 0.7599999904632568359375)
            {
                _2368 = _2331;
                break;
            }
            float _2350 = 1.0 - (0.0576000027358531951904296875 / (_2344 + (-0.519999980926513671875)));
            _2368 = mix(mix(vec3(_2350), (_2331 * _2350) / vec3(_2344), vec3(1.0 / ((0.1500000059604644775390625 * (_2344 - _2350)) + 1.0))), mix(_2331, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2331, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2331)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2369 = _2368;
    }
    vec3 _2440;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2440 = _2369;
            break;
        }
        vec2 _2377 = _373.xz;
        float _2382 = sqrt(dot(_2377, _2377) * dot(sunDirection.xz, sunDirection.xz));
        float _2390;
        if (_2382 > 9.9999997473787516355514526367188e-05)
        {
            _2390 = clamp(dot(_2377, sunDirection.xz) / _2382, 0.0, 1.0);
        }
        else
        {
            _2390 = 0.0;
        }
        float _2412 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2417 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2418 = _2417 - _2412;
        float _2432;
        if (abs(_2418) > 0.001000000047497451305389404296875)
        {
            _2432 = (exp(-_2412) - exp(-_2417)) / _2418;
        }
        else
        {
            _2432 = exp(-_2412);
        }
        _2440 = mix(mix(fogColor, fogSunColor, vec3(_2390)) + (fogGlow * pow(clamp(dot(normalize(_373), sunDirection), 0.0, 1.0), 12.0)), _2369, vec3(exp(((-fogThickness) * length(_373)) * _2432)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2440, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _246);
}
