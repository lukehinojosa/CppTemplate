// Made from lit.frag.hlsl by tools/build_shaders.py; edit that file instead. 43654cf553b2f513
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
uniform vec2 rayPad;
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
    vec4 _234 = texture(texture0, pass_TEXCOORD1);
    vec4 _238 = (_234 * colDiffuse) * pass_TEXCOORD2;
    float _239 = _238.w;
    if (_239 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _245 = _238.xyz;
    vec3 _250 = _245 * ((_245 * ((_245 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _255 = normalize(pass_TEXCOORD3);
    vec3 _259 = normalize(viewPos - pass_TEXCOORD0);
    float _272;
    if ((surfaceMaps & 1) != 0)
    {
        _272 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _272 = surfaceNumbers.x;
    }
    float _283;
    if ((surfaceMaps & 4) != 0)
    {
        _283 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _283 = surfaceNumbers.y;
    }
    float _293;
    if ((surfaceMaps & 8) != 0)
    {
        _293 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _293 = 1.0;
    }
    vec3 _345;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _308 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _309 = dFdx(pass_TEXCOORD0);
        vec2 _311 = dFdx(pass_TEXCOORD1);
        vec2 _312 = dFdy(pass_TEXCOORD1);
        vec3 _313 = cross(dFdy(pass_TEXCOORD0), _255);
        vec3 _314 = cross(_255, _309);
        vec3 _319 = (_313 * _311.x) + (_314 * _312.x);
        vec3 _324 = (_313 * _311.y) + (_314 * _312.y);
        float _333 = inversesqrt(max(max(dot(_319, _319), dot(_324, _324)), 9.9999996826552253889678874634872e-21)) * ((dot(_309, _313) < 0.0) ? (-1.0) : 1.0);
        _345 = normalize((((_319 * _333) * _308.x) - ((_324 * _333) * _308.y)) + (_255 * _308.z));
    }
    else
    {
        _345 = _255;
    }
    float _346 = clamp(_283, 0.07999999821186065673828125, 1.0);
    vec3 _347 = dFdx(_345);
    vec3 _348 = dFdy(_345);
    float _353 = _346 * _346;
    float _359 = sqrt(sqrt(clamp((_353 * _353) + min(0.25 * (dot(_347, _347) + dot(_348, _348)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _361 = _250 * (1.0 - _272);
    vec3 _363 = mix(vec3(0.039999999105930328369140625), _250, vec3(_272));
    float _365 = max(dot(_345, _259), 0.001000000047497451305389404296875);
    vec3 _366 = pass_TEXCOORD0 - viewPos;
    float _369 = dot(_366, viewForward);
    float _427;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _427 = 1.0;
            break;
        }
        vec2 _384 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _385 = floor(_384);
        vec2 _386 = _384 - _385;
        float _388;
        float _391;
        _388 = 0.0;
        _391 = 0.0;
        for (int _393 = 0; _393 < 4; )
        {
            vec2 _401 = vec2(float(_393 - 2 * (_393 / 2)), float(_393 / 2));
            vec4 _410 = textureLod(nookMap, ((_385 + _401) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _412 = mix(vec2(1.0) - _386, _386, _401);
            float _423 = ((_412.x * _412.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_410.y - _369) / max(_369, 0.100000001490116119384765625)));
            _388 += _423;
            _391 += (_410.x * _423);
            _393++;
            continue;
        }
        _427 = _391 / _388;
        break;
    } while(false);
    bool _429 = (surfaceMaps & 32) != 0;
    float _434;
    if (_429)
    {
        _434 = mix(1.0, _427, 0.5);
    }
    else
    {
        _434 = _427;
    }
    float _435 = min(_293, _434);
    vec3 _436 = _345 * _345;
    bool _438 = _345.x < 0.0;
    bool _445 = _345.y < 0.0;
    bool _453 = _345.z < 0.0;
    vec3 _460 = (((ambientCube[int(_438)] * _436.x) + (ambientCube[_445 ? 3 : 2] * _436.y)) + (ambientCube[_453 ? 5 : 4] * _436.z)).xyz;
    vec3 _501;
    if (_429)
    {
        vec3 _467 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _468 = _255 * _255;
        _501 = ((_467 * _467) * bakedRange) * clamp(_460 / max((((ambientCube[int(_255.x < 0.0)] * _468.x) + (ambientCube[(_255.y < 0.0) ? 3 : 2] * _468.y)) + (ambientCube[(_255.z < 0.0) ? 5 : 4] * _468.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _501 = _460;
    }
    vec3 _503 = reflect(-_259, _345);
    float _507 = clamp((_359 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _509 = min(floor(_507), 4.0);
    vec4 _511;
    _511 = vec4(0.0);
    vec4 _512;
    int _514 = 0;
    for (;;)
    {
        bool _524;
        if (_514 < 4)
        {
            _524 = _514 < roomCount;
        }
        else
        {
            _524 = false;
        }
        if (_524)
        {
            vec3 _533 = roomHigh[_514].xyz - pass_TEXCOORD0;
            vec3 _534 = min(pass_TEXCOORD0 - roomLow[_514].xyz, _533);
            float _540 = min(_534.x, min(_534.y, _534.z)) + 0.0500000007450580596923828125;
            float _545 = clamp(_540 * 2.857142925262451171875, 0.0, 1.0) + ((_540 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_545 <= 0.0)
            {
                _512 = _511;
                int _515 = _514 + 1;
                _511 = _512;
                _514 = _515;
                continue;
            }
            float _549 = _503.x;
            float _556;
            if (_549 < 0.0)
            {
                _556 = min(_549, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _556 = max(_549, 9.9999997473787516355514526367188e-06);
            }
            float _557 = _503.y;
            float _564;
            if (_557 < 0.0)
            {
                _564 = min(_557, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _564 = max(_557, 9.9999997473787516355514526367188e-06);
            }
            float _565 = _503.z;
            float _572;
            if (_565 < 0.0)
            {
                _572 = min(_565, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _572 = max(_565, 9.9999997473787516355514526367188e-06);
            }
            vec3 _573 = vec3(_556, _564, _572);
            vec3 _577 = max((roomLow[_514].xyz - pass_TEXCOORD0) / _573, _533 / _573);
            vec3 _590 = normalize((pass_TEXCOORD0 + (_573 * max(min(_577.x, min(_577.y, _577.z)), 0.0))) - roomPlace[_514].xyz);
            float _592 = exp2(-_509);
            vec2 _595 = vec2(2.0, reflectionRows);
            float _598 = reflectionSize * _592;
            vec3 _608 = _590 / vec3((abs(_590.x) + abs(_590.y)) + abs(_590.z));
            vec2 _615 = vec2((_608.x < 0.0) ? (-1.0) : 1.0, (_608.z < 0.0) ? (-1.0) : 1.0);
            bool _617 = _608.y >= 0.0;
            vec2 _626;
            if (_617)
            {
                _626 = _608.xz;
            }
            else
            {
                _626 = (vec2(1.0) - abs(_608.zx)) * _615;
            }
            float _636 = float(_514);
            float _647 = exp2((-1.0) - _509);
            float _648 = reflectionSize * _647;
            vec2 _657;
            if (_617)
            {
                _657 = _608.xz;
            }
            else
            {
                _657 = (vec2(1.0) - abs(_608.zx)) * _615;
            }
            vec3 _678 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _592), _636) + ((((((_626 * 0.5) + vec2(0.5)) * (_598 - 2.0)) + vec2(1.0)) / vec2(_598)) * _592)) / _595, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _647), _636) + ((((((_657 * 0.5) + vec2(0.5)) * (_648 - 2.0)) + vec2(1.0)) / vec2(_648)) * _647)) / _595, 0.0).xyz, vec3(_507 - _509));
            _512 = _511 + (vec4(_678, 1.0) * _545);
            int _515 = _514 + 1;
            _511 = _512;
            _514 = _515;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _699;
    if (_511.w > 0.0)
    {
        _699 = vec4(_511.xyz / vec3(_511.w), clamp(_511.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _699 = vec4(0.0);
    }
    vec4 _701;
    _701 = vec4(0.0);
    vec4 _702;
    int _704 = 0;
    for (;;)
    {
        bool _714;
        if (_704 < 4)
        {
            _714 = _704 < roomCount;
        }
        else
        {
            _714 = false;
        }
        if (_714)
        {
            vec3 _723 = roomHigh[_704].xyz - pass_TEXCOORD0;
            vec3 _724 = min(pass_TEXCOORD0 - roomLow[_704].xyz, _723);
            float _730 = min(_724.x, min(_724.y, _724.z)) + 0.0500000007450580596923828125;
            float _735 = clamp(_730 * 2.857142925262451171875, 0.0, 1.0) + ((_730 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_735 <= 0.0)
            {
                _702 = _701;
                int _705 = _704 + 1;
                _701 = _702;
                _704 = _705;
                continue;
            }
            float _744;
            if (_438)
            {
                _744 = min(_345.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _744 = max(_345.x, 9.9999997473787516355514526367188e-06);
            }
            float _750;
            if (_445)
            {
                _750 = min(_345.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _750 = max(_345.y, 9.9999997473787516355514526367188e-06);
            }
            float _756;
            if (_453)
            {
                _756 = min(_345.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _756 = max(_345.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _757 = vec3(_744, _750, _756);
            vec3 _761 = max((roomLow[_704].xyz - pass_TEXCOORD0) / _757, _723 / _757);
            vec3 _774 = normalize((pass_TEXCOORD0 + (_757 * max(min(_761.x, min(_761.y, _761.z)), 0.0))) - roomPlace[_704].xyz);
            float _780 = reflectionSize * 0.03125;
            vec3 _790 = _774 / vec3((abs(_774.x) + abs(_774.y)) + abs(_774.z));
            vec2 _808;
            if (_790.y >= 0.0)
            {
                _808 = _790.xz;
            }
            else
            {
                _808 = (vec2(1.0) - abs(_790.zx)) * vec2((_790.x < 0.0) ? (-1.0) : 1.0, (_790.z < 0.0) ? (-1.0) : 1.0);
            }
            _702 = _701 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_704)) + ((((((_808 * 0.5) + vec2(0.5)) * (_780 - 2.0)) + vec2(1.0)) / vec2(_780)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _735);
            int _705 = _704 + 1;
            _701 = _702;
            _704 = _705;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _845;
    if (_701.w > 0.0)
    {
        _845 = vec4(_701.xyz / vec3(_701.w), clamp(_701.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _845 = vec4(0.0);
    }
    bool _848 = skyRow >= 0;
    bool _854;
    if (_848)
    {
        _854 = bakedRange <= 0.0;
    }
    else
    {
        _854 = false;
    }
    vec3 _927;
    if (_854)
    {
        float _884 = reflectionSize * 0.03125;
        vec3 _891 = _345 / vec3((abs(_345.x) + abs(_345.y)) + abs(_345.z));
        vec2 _909;
        if (_891.y >= 0.0)
        {
            _909 = _891.xz;
        }
        else
        {
            _909 = (vec2(1.0) - abs(_891.zx)) * vec2((_891.x < 0.0) ? (-1.0) : 1.0, (_891.z < 0.0) ? (-1.0) : 1.0);
        }
        _927 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_909 * 0.5) + vec2(0.5)) * (_884 - 2.0)) + vec2(1.0)) / vec2(_884)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _878;
        do
        {
            if (bakedRange > 0.0)
            {
                _878 = _460;
                break;
            }
            _878 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_345.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _345.y)));
            break;
        } while(false);
        _927 = _878;
    }
    float _936 = clamp(dot(_501, vec3(0.333000004291534423828125)) / max(dot(mix(_927, _845.xyz, vec3(_845.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _938 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _359) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _939 = _938.x;
    vec2 _949 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_939 * _939, exp2((-9.27999973297119140625) * _365)) * _939) + _938.y)) + _938.zw;
    float _955 = clamp(50.0 * _363.y, 0.0, 1.0);
    bool _964;
    if (_848)
    {
        _964 = bakedRange <= 0.0;
    }
    else
    {
        _964 = false;
    }
    vec3 _1106;
    if (_964)
    {
        float _1019 = exp2(-_509);
        vec2 _1022 = vec2(2.0, reflectionRows);
        float _1025 = reflectionSize * _1019;
        vec3 _1035 = _503 / vec3((abs(_503.x) + abs(_503.y)) + abs(_503.z));
        vec2 _1042 = vec2((_1035.x < 0.0) ? (-1.0) : 1.0, (_1035.z < 0.0) ? (-1.0) : 1.0);
        bool _1044 = _1035.y >= 0.0;
        vec2 _1053;
        if (_1044)
        {
            _1053 = _1035.xz;
        }
        else
        {
            _1053 = (vec2(1.0) - abs(_1035.zx)) * _1042;
        }
        float _1063 = float(skyRow);
        float _1074 = exp2((-1.0) - _509);
        float _1075 = reflectionSize * _1074;
        vec2 _1084;
        if (_1044)
        {
            _1084 = _1035.xz;
        }
        else
        {
            _1084 = (vec2(1.0) - abs(_1035.zx)) * _1042;
        }
        _1106 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1019), _1063) + ((((((_1053 * 0.5) + vec2(0.5)) * (_1025 - 2.0)) + vec2(1.0)) / vec2(_1025)) * _1019)) / _1022, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1074), _1063) + ((((((_1084 * 0.5) + vec2(0.5)) * (_1075 - 2.0)) + vec2(1.0)) / vec2(_1075)) * _1074)) / _1022, 0.0).xyz, vec3(_507 - _509));
    }
    else
    {
        vec3 _1017;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _975 = _503 * _503;
                _1017 = (((ambientCube[int(_503.x < 0.0)] * _975.x) + (ambientCube[(_503.y < 0.0) ? 3 : 2] * _975.y)) + (ambientCube[(_503.z < 0.0) ? 5 : 4] * _975.z)).xyz;
                break;
            }
            float _1004 = _503.y;
            float _1009 = _359 * _359;
            _1017 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1004, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1009, 0.0199999995529651641845703125 + _1009, _1004)));
            break;
        } while(false);
        _1106 = _1017;
    }
    vec3 _1128 = ((_501 * _361) * _435) + ((mix(_1106 * _936, _699.xyz * mix(1.0, _936, clamp(_359 * 2.0, 0.0, 1.0)), vec3(_699.w)) * ((_363 * _949.x) + vec3(_949.y * _955))) * clamp((pow(_365 + _435, exp2(((-16.0) * _359) - 1.0)) - 1.0) + _435, 0.0, 1.0));
    vec3 _1131 = normalize(sunDirection);
    vec3 _1328;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1278;
        do
        {
            vec3 _1146 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1147 = dFdx(_1146);
            vec3 _1148 = dFdy(_1146);
            if (shadowsEnabled == 0)
            {
                _1278 = 0.0;
                break;
            }
            float _1154 = dot(_255, _1131);
            if (_1154 <= 0.0)
            {
                _1278 = 1.0;
                break;
            }
            float _1158 = _1146.z;
            bool _1165;
            if (_1158 <= 1.0)
            {
                _1165 = any(lessThan(_1146.xy, vec2(0.0)));
            }
            else
            {
                _1165 = true;
            }
            bool _1172;
            if (!_1165)
            {
                _1172 = any(greaterThan(_1146.xy, vec2(1.0)));
            }
            else
            {
                _1172 = true;
            }
            if (_1172)
            {
                _1278 = 0.0;
                break;
            }
            float _1186 = _1158 - (shadowTexelDepth * (1.0 + (2.5 * min(sqrt(1.0 - min(_1154 * _1154, 1.0)) / _1154, 8.0))));
            float _1189 = shadowTexel * 0.75;
            vec2 _1197 = abs(_1147.xy) + abs(_1148.xy);
            float _1201 = max(max(_1197.x, _1197.y), 1.0000000116860974230803549289703e-07);
            float _1204 = min(1.0, (10.0 * shadowTexel) / _1201);
            float _1205 = 0.560000002384185791015625 * _1204;
            vec3 _1206 = _1147 * _1205;
            float _1207 = 0.189999997615814208984375 * _1204;
            vec3 _1208 = _1147 * _1207;
            vec3 _1209 = _1148 * _1205;
            vec3 _1210 = _1148 * _1207;
            float _1212 = shadowTexel * (-0.75);
            vec3 _1214 = (_1208 + _1209) + vec3(_1212, _1212, 0.0);
            vec2 _1217 = vec3(_1146.xy, _1186).xy;
            vec3 _1227 = (_1206 - _1210) + vec3(_1189, _1212, 0.0);
            vec3 _1240 = (_1210 - _1206) + vec3(_1212, _1189, 0.0);
            vec3 _1253 = (vec3(_1189, _1189, 0.0) - _1208) - _1209;
            float _1265 = 2.5 * shadowTexel;
            _1278 = 1.0 - clamp(((((((texture(shadowMap, vec3(_1217 + _1214.xy, _1186 + min(_1214.z, 0.0))) + texture(shadowMap, vec3(_1217 + _1227.xy, _1186 + min(_1227.z, 0.0)))) + texture(shadowMap, vec3(_1217 + _1240.xy, _1186 + min(_1240.z, 0.0)))) + texture(shadowMap, vec3(_1217 + _1253.xy, _1186 + min(_1253.z, 0.0)))) * 0.25) - 0.5) * mix(1.0, _1265 / clamp(1.5 * _1201, shadowTexel * 0.3125, _1265), shadowSharpness)) + 0.5, 0.0, 1.0);
            break;
        } while(false);
        float _1281 = clamp(dot(_345, _1131), 0.0, 1.0);
        vec3 _1283 = normalize(_1131 + _259);
        float _1285 = clamp(dot(_345, _1283), 0.0, 1.0);
        float _1288 = _359 * _359;
        float _1289 = _1288 * _1288;
        float _1293 = (((_1285 * _1289) - _1285) * _1285) + 1.0;
        float _1295 = _1288 / clamp(_1288, 0.0, 1.0);
        float _1301 = 1.0 - _1289;
        _1328 = _1128 + (((sunColor * _1281) * (_361 + ((_363 + ((vec3(_955) - _363) * pow(1.0 - clamp(dot(_259, _1283), 0.0, 1.0), 5.0))) * min((((_1289 / (_1293 * _1293)) * _1295) * _1295) * (0.5 / max((_1281 * sqrt(((_365 * _365) * _1301) + _1289)) + (_365 * sqrt(((_1281 * _1281) * _1301) + _1289)), 9.9999997473787516355514526367188e-05)), 64.0)))) * (1.0 - _1278));
    }
    else
    {
        _1328 = _1128;
    }
    vec3 _1330;
    _1330 = _1328;
    vec3 _1331;
    int _1333 = 0;
    for (;;)
    {
        bool _1343;
        if (_1333 < 32)
        {
            _1343 = _1333 < lightCount;
        }
        else
        {
            _1343 = false;
        }
        if (_1343)
        {
            int _1355 = int(lightColor[_1333].w);
            int _1356 = _1355 & 3;
            int _1359 = ((_1355 >> 2) & 15) - 1;
            bvec3 _1369 = bvec3((_1355 & 64) != 0);
            vec3 _1370 = vec3(_1369.x ? vec3(0.0).x : _361.x, _1369.y ? vec3(0.0).y : _361.y, _1369.z ? vec3(0.0).z : _361.z);
            vec3 _1841;
            do
            {
                if (_1356 == 2)
                {
                    vec3 _1624;
                    do
                    {
                        vec3 _1378 = lightPlace[_1333].xyz - pass_TEXCOORD0;
                        float _1379 = dot(_1378, lightAim[_1333].xyz);
                        float _1381 = dot(_1378, _1378);
                        bool _1387;
                        if ((-_1379) > 0.0)
                        {
                            _1387 = _1381 > (lightPlace[_1333].w * lightPlace[_1333].w);
                        }
                        else
                        {
                            _1387 = true;
                        }
                        if (_1387)
                        {
                            _1624 = vec3(0.0);
                            break;
                        }
                        vec3 _1394 = normalize(cross(lightAim[_1333].xyz, lightSide[_1333].xyz)) * lightSide[_1333].w;
                        vec3 _1395 = lightPlace[_1333].xyz - lightSide[_1333].xyz;
                        vec3 _1398 = normalize((_1395 - _1394) - pass_TEXCOORD0);
                        vec3 _1399 = lightPlace[_1333].xyz + lightSide[_1333].xyz;
                        vec3 _1402 = normalize((_1399 - _1394) - pass_TEXCOORD0);
                        vec3 _1405 = normalize((_1399 + _1394) - pass_TEXCOORD0);
                        vec3 _1408 = normalize((_1395 + _1394) - pass_TEXCOORD0);
                        float _1410 = dot(_1398, _1402);
                        float _1411 = abs(_1410);
                        float _1419 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1411)) * _1411)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1411) * _1411));
                        float _1430;
                        if (_1410 > 0.0)
                        {
                            _1430 = _1419;
                        }
                        else
                        {
                            _1430 = (0.5 * inversesqrt(max(1.0 - (_1410 * _1410), 1.0000000116860974230803549289703e-07))) - _1419;
                        }
                        float _1433 = dot(_1402, _1405);
                        float _1434 = abs(_1433);
                        float _1442 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1434)) * _1434)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1434) * _1434));
                        float _1453;
                        if (_1433 > 0.0)
                        {
                            _1453 = _1442;
                        }
                        else
                        {
                            _1453 = (0.5 * inversesqrt(max(1.0 - (_1433 * _1433), 1.0000000116860974230803549289703e-07))) - _1442;
                        }
                        float _1457 = dot(_1405, _1408);
                        float _1458 = abs(_1457);
                        float _1466 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1458)) * _1458)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1458) * _1458));
                        float _1477;
                        if (_1457 > 0.0)
                        {
                            _1477 = _1466;
                        }
                        else
                        {
                            _1477 = (0.5 * inversesqrt(max(1.0 - (_1457 * _1457), 1.0000000116860974230803549289703e-07))) - _1466;
                        }
                        float _1481 = dot(_1408, _1398);
                        float _1482 = abs(_1481);
                        float _1490 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1482)) * _1482)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1482) * _1482));
                        float _1501;
                        if (_1481 > 0.0)
                        {
                            _1501 = _1490;
                        }
                        else
                        {
                            _1501 = (0.5 * inversesqrt(max(1.0 - (_1481 * _1481), 1.0000000116860974230803549289703e-07))) - _1490;
                        }
                        vec3 _1503 = (((cross(_1398, _1402) * _1430) + (cross(_1402, _1405) * _1453)) + (cross(_1405, _1408) * _1477)) + (cross(_1408, _1398) * _1501);
                        vec3 _1510;
                        if (dot(_1503, _1378) < 0.0)
                        {
                            _1510 = -_1503;
                        }
                        else
                        {
                            _1510 = _1503;
                        }
                        float _1511 = length(_1510);
                        float _1519 = _1381 / (lightPlace[_1333].w * lightPlace[_1333].w);
                        float _1522 = clamp(1.0 - (_1519 * _1519), 0.0, 1.0);
                        float _1525 = (4.0 * length(lightSide[_1333].xyz)) * lightSide[_1333].w;
                        float _1532 = dot(_503, lightAim[_1333].xyz);
                        float _1539;
                        if (_1532 < (-0.001000000047497451305389404296875))
                        {
                            _1539 = _1379 / _1532;
                        }
                        else
                        {
                            _1539 = sqrt(_1381);
                        }
                        vec3 _1542 = (pass_TEXCOORD0 + (_503 * _1539)) - lightPlace[_1333].xyz;
                        vec3 _1557 = ((lightPlace[_1333].xyz + (lightSide[_1333].xyz * clamp(dot(_1542, lightSide[_1333].xyz) / max(dot(lightSide[_1333].xyz, lightSide[_1333].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_1394 * clamp(dot(_1542, _1394) / max(dot(_1394, _1394), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _1559 = max(length(_1557), 0.001000000047497451305389404296875);
                        vec3 _1561 = vec3(_1559);
                        vec3 _1569 = _1557 / _1561;
                        float _1576 = clamp(dot(_345, _1569), 0.0, 1.0);
                        vec3 _1578 = normalize(_1569 + _259);
                        float _1580 = clamp(dot(_345, _1578), 0.0, 1.0);
                        float _1583 = _359 * _359;
                        float _1584 = _1583 * _1583;
                        float _1588 = (((_1580 * _1584) - _1580) * _1580) + 1.0;
                        float _1591 = _1583 / clamp(_1583 + clamp((sqrt(_1525) * 0.25) / _1559, 0.0, 1.0), 0.0, 1.0);
                        float _1597 = 1.0 - _1584;
                        vec3 _1622 = (((((_1370 * lightColor[_1333].xyz) * max(((_1511 * _1511) + dot(_345, _1510)) / (_1511 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_1525, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_1333].xyz * clamp(dot((-_1557) / _1561, lightAim[_1333].xyz), 0.0, 1.0)) / vec3(max(_1559 * _1559, 0.00999999977648258209228515625))) * _1576) * ((_363 + ((vec3(_955) - _363) * pow(1.0 - clamp(dot(_259, _1578), 0.0, 1.0), 5.0))) * min((((_1584 / (_1588 * _1588)) * _1591) * _1591) * (0.5 / max((_1576 * sqrt(((_365 * _365) * _1597) + _1584)) + (_365 * sqrt(((_1576 * _1576) * _1597) + _1584)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _1522;
                        _1624 = _1622 * _1522;
                        break;
                    } while(false);
                    _1841 = _1624;
                    break;
                }
                vec3 _1625 = lightPlace[_1333].xyz - pass_TEXCOORD0;
                float _1626 = dot(_1625, _1625);
                bool _1627 = _1356 == 3;
                float _1634;
                if (_1627)
                {
                    _1634 = max(length(lightSide[_1333].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _1634 = 0.0;
                }
                float _1635 = lightPlace[_1333].w + _1634;
                if (_1626 > (_1635 * _1635))
                {
                    _1841 = vec3(0.0);
                    break;
                }
                vec3 _1686;
                float _1687;
                vec3 _1688;
                if (_1627)
                {
                    vec3 _1644 = lightSide[_1333].xyz / vec3(_1634);
                    float _1645 = dot(_1625, _1644);
                    float _1652 = max(sqrt(max(_1626 - (_1645 * _1645), 0.0)), max(lightAim[_1333].w, 0.0500000007450580596923828125));
                    vec3 _1656 = lightPlace[_1333].xyz + (_1644 * clamp(-_1645, -_1634, _1634));
                    vec3 _1657 = _1656 - pass_TEXCOORD0;
                    float _1673 = dot(lightSide[_1333].xyz, _503);
                    _1686 = lightPlace[_1333].xyz + (lightSide[_1333].xyz * clamp(((dot(_503, _1625) * _1673) - dot(_1625, lightSide[_1333].xyz)) / max(dot(lightSide[_1333].xyz, lightSide[_1333].xyz) - (_1673 * _1673), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _1687 = ((atan((_1634 + _1645) / _1652) + atan((_1634 - _1645) / _1652)) / ((2.0 * _1634) * _1652)) * max(dot(_1657, _1657), max(lightAim[_1333].w * lightAim[_1333].w, 0.00999999977648258209228515625));
                    _1688 = _1656;
                }
                else
                {
                    _1686 = lightPlace[_1333].xyz;
                    _1687 = 1.0;
                    _1688 = lightPlace[_1333].xyz;
                }
                vec3 _1689 = _1688 - pass_TEXCOORD0;
                float _1690 = dot(_1689, _1689);
                float _1692 = _1690 / (lightPlace[_1333].w * lightPlace[_1333].w);
                float _1695 = clamp(1.0 - (_1692 * _1692), 0.0, 1.0);
                vec3 _1702 = (lightColor[_1333].xyz * ((_1695 * _1695) / max(_1690, max(lightAim[_1333].w * lightAim[_1333].w, 0.00999999977648258209228515625)))) * _1687;
                vec3 _1705 = _1689 * inversesqrt(max(_1690, 9.9999999747524270787835121154785e-07));
                vec3 _1718;
                if (_1356 == 1)
                {
                    float _1715 = clamp((dot(-_1705, lightAim[_1333].xyz) - lightSide[_1333].x) * lightSide[_1333].y, 0.0, 1.0);
                    _1718 = _1702 * (_1715 * _1715);
                }
                else
                {
                    _1718 = _1702;
                }
                bool _1723;
                if (lightAim[_1333].w <= 0.0)
                {
                    _1723 = _1356 != 3;
                }
                else
                {
                    _1723 = false;
                }
                if (_1723)
                {
                    float _1727 = clamp(dot(_345, _1705), 0.0, 1.0);
                    vec3 _1729 = normalize(_1705 + _259);
                    float _1731 = clamp(dot(_345, _1729), 0.0, 1.0);
                    float _1734 = _359 * _359;
                    float _1735 = _1734 * _1734;
                    float _1739 = (((_1731 * _1735) - _1731) * _1731) + 1.0;
                    float _1741 = _1734 / clamp(_1734, 0.0, 1.0);
                    float _1747 = 1.0 - _1735;
                    _1841 = (_1718 * _1727) * (_1370 + ((_363 + ((vec3(_955) - _363) * pow(1.0 - clamp(dot(_259, _1729), 0.0, 1.0), 5.0))) * min((((_1735 / (_1739 * _1739)) * _1741) * _1741) * (0.5 / max((_1727 * sqrt(((_365 * _365) * _1747) + _1735)) + (_365 * sqrt(((_1727 * _1727) * _1747) + _1735)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _1772 = _1686 - pass_TEXCOORD0;
                vec3 _1775 = (_503 * dot(_1772, _503)) - _1772;
                vec3 _1782 = _1772 + (_1775 * clamp(lightAim[_1333].w * inversesqrt(max(dot(_1775, _1775), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _1784 = max(length(_1782), 0.001000000047497451305389404296875);
                vec3 _1790 = _1782 / vec3(_1784);
                float _1795 = clamp(dot(_345, _1790), 0.0, 1.0);
                vec3 _1797 = normalize(_1790 + _259);
                float _1799 = clamp(dot(_345, _1797), 0.0, 1.0);
                float _1802 = _359 * _359;
                float _1803 = _1802 * _1802;
                float _1807 = (((_1799 * _1803) - _1799) * _1799) + 1.0;
                float _1810 = _1802 / clamp(_1802 + clamp((lightAim[_1333].w * 0.5) / _1784, 0.0, 1.0), 0.0, 1.0);
                float _1816 = 1.0 - _1803;
                _1841 = ((_1718 * clamp(dot(_345, _1705), 0.0, 1.0)) * _1370) + ((_1718 * _1795) * ((_363 + ((vec3(_955) - _363) * pow(1.0 - clamp(dot(_259, _1797), 0.0, 1.0), 5.0))) * min((((_1803 / (_1807 * _1807)) * _1810) * _1810) * (0.5 / max((_1795 * sqrt(((_365 * _365) * _1816) + _1803)) + (_365 * sqrt(((_1795 * _1795) * _1816) + _1803)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _1847;
            if (_1359 >= 0)
            {
                _1847 = any(greaterThan(_1841, vec3(0.0)));
            }
            else
            {
                _1847 = false;
            }
            vec3 _2029;
            if (_1847)
            {
                float _2027;
                do
                {
                    vec3 _1854 = pass_TEXCOORD0 - lightPlace[_1333].xyz;
                    float _1863 = ((2.0 * lightShadowPlace[_1359].w) * length(_1854)) / (lightShadowPlace[_1359].z / lightShadowTexel);
                    vec3 _1873 = _1854 + ((_345 * _1863) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_345, -normalize(_1854)), 0.0, 1.0)))));
                    bool _1879;
                    if (_1356 != 0)
                    {
                        _1879 = _1356 == 3;
                    }
                    else
                    {
                        _1879 = true;
                    }
                    vec3 _1957;
                    vec2 _1958;
                    if (_1879)
                    {
                        int _1948;
                        vec3 _1949;
                        do
                        {
                            vec3 _1897 = abs(_1873);
                            float _1898 = _1897.x;
                            float _1899 = _1897.y;
                            bool _1905;
                            if (_1898 >= _1899)
                            {
                                _1905 = _1898 >= _1897.z;
                            }
                            else
                            {
                                _1905 = false;
                            }
                            if (_1905)
                            {
                                bool _1909 = _1873.x > 0.0;
                                float _1917;
                                if (_1909)
                                {
                                    _1917 = _1873.z;
                                }
                                else
                                {
                                    _1917 = -_1873.z;
                                }
                                _1948 = _1909 ? 0 : 1;
                                _1949 = vec3(_1917, _1873.y, _1898);
                                break;
                            }
                            float _1920 = _1897.z;
                            if (_1899 >= _1920)
                            {
                                bool _1925 = _1873.y > 0.0;
                                float _1933;
                                if (_1925)
                                {
                                    _1933 = _1873.x;
                                }
                                else
                                {
                                    _1933 = -_1873.x;
                                }
                                _1948 = _1925 ? 2 : 3;
                                _1949 = vec3(_1933, _1873.z, _1899);
                                break;
                            }
                            bool _1937 = _1873.z > 0.0;
                            float _1945;
                            if (_1937)
                            {
                                _1945 = -_1873.x;
                            }
                            else
                            {
                                _1945 = _1873.x;
                            }
                            _1948 = _1937 ? 4 : 5;
                            _1949 = vec3(_1945, _1873.y, _1920);
                            break;
                        } while(false);
                        _1957 = _1949;
                        _1958 = lightShadowPlace[_1359].xy + (vec2(float(_1948 - 3 * (_1948 / 3)), float(_1948 / 3)) * lightShadowPlace[_1359].z);
                    }
                    else
                    {
                        bvec3 _1886 = bvec3(abs(lightAim[_1333].y) > 0.9900000095367431640625);
                        vec3 _1889 = normalize(cross(lightAim[_1333].xyz, vec3(_1886.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1886.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1886.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _1957 = vec3(dot(_1873, _1889), dot(_1873, cross(_1889, lightAim[_1333].xyz)), dot(_1873, lightAim[_1333].xyz));
                        _1958 = lightShadowPlace[_1359].xy;
                    }
                    if (_1957.z <= 0.0500000007450580596923828125)
                    {
                        _2027 = 1.0;
                        break;
                    }
                    vec2 _1968 = ((_1957.xy / vec2(_1957.z * lightShadowPlace[_1359].w)) * 0.5) + vec2(0.5);
                    bool _1976;
                    if (!any(lessThan(_1968, vec2(0.0))))
                    {
                        _1976 = any(greaterThan(_1968, vec2(1.0)));
                    }
                    else
                    {
                        _1976 = true;
                    }
                    if (_1976)
                    {
                        _2027 = 1.0;
                        break;
                    }
                    float _1986 = (lightPlace[_1333].w / (lightPlace[_1333].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_1957.z - (_1863 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _1987 = vec2(lightShadowTexel);
                    vec2 _1988 = _1958 + _1987;
                    vec2 _1991 = (_1958 + vec2(lightShadowPlace[_1359].z)) - _1987;
                    vec2 _1993 = _1958 + (_1968 * lightShadowPlace[_1359].z);
                    float _1994 = lightShadowTexel * 1.7000000476837158203125;
                    float _2002;
                    _2002 = textureLod(lightShadowMap, vec3(clamp(_1993, _1988, _1991), _1986), 0.0) * 1.5;
                    for (int _2005 = 0; _2005 < 8; )
                    {
                        float _2011 = (float(_2005) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _2002 += textureLod(lightShadowMap, vec3(clamp(_1993 + ((vec2(cos(_2011), sin(_2011)) * (((_2005 - 2 * (_2005 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _1994), _1988, _1991), _1986), 0.0);
                        _2005++;
                        continue;
                    }
                    _2027 = _2002 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _2029 = _1841 * _2027;
            }
            else
            {
                _2029 = _1841;
            }
            _1331 = _1330 + _2029;
            _1330 = _1331;
            _1333++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2048;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2041 = texture(texture5, pass_TEXCOORD1).xyz;
        _2048 = surfaceGlow.xyz * (_2041 * ((_2041 * ((_2041 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2048 = surfaceGlow.xyz;
    }
    vec3 _2052 = (_1330 + _2048) * exposure;
    vec3 _2090;
    if (isUnbounded != 0)
    {
        _2090 = _2052;
    }
    else
    {
        vec3 _2089;
        do
        {
            float _2065 = max(_2052.x, max(_2052.y, _2052.z));
            if (_2065 < 0.7599999904632568359375)
            {
                _2089 = _2052;
                break;
            }
            float _2071 = 1.0 - (0.0576000027358531951904296875 / (_2065 + (-0.519999980926513671875)));
            _2089 = mix(mix(vec3(_2071), (_2052 * _2071) / vec3(_2065), vec3(1.0 / ((0.1500000059604644775390625 * (_2065 - _2071)) + 1.0))), mix(_2052, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2052, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2052)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2090 = _2089;
    }
    vec3 _2161;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2161 = _2090;
            break;
        }
        vec2 _2098 = _366.xz;
        float _2103 = sqrt(dot(_2098, _2098) * dot(sunDirection.xz, sunDirection.xz));
        float _2111;
        if (_2103 > 9.9999997473787516355514526367188e-05)
        {
            _2111 = clamp(dot(_2098, sunDirection.xz) / _2103, 0.0, 1.0);
        }
        else
        {
            _2111 = 0.0;
        }
        float _2133 = max((viewPos.y - fogFloor) * fogThinning, -4.0);
        float _2138 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2139 = _2138 - _2133;
        float _2153;
        if (abs(_2139) > 0.001000000047497451305389404296875)
        {
            _2153 = (exp(-_2133) - exp(-_2138)) / _2139;
        }
        else
        {
            _2153 = exp(-_2133);
        }
        _2161 = mix(mix(fogColor, fogSunColor, vec3(_2111)) + (fogGlow * pow(clamp(dot(normalize(_366), sunDirection), 0.0, 1.0), 12.0)), _2090, vec3(exp(((-fogThickness) * length(_366)) * _2153)));
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2161, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _239);
}
