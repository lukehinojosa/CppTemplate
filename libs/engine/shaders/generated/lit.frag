// Made from lit.frag.hlsl by tools/build_shaders.py; edit that file instead. ee8f5f26f3dbed53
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
INSIDE in vec4 pass_TEXCOORD2;
INSIDE in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _262 = texture(texture0, pass_TEXCOORD1);
    vec4 _267 = (_262 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _268 = _267.w;
    if (_268 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _274 = _267.xyz;
    vec3 _279 = _274 * ((_274 * ((_274 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _284 = normalize(pass_TEXCOORD3);
    vec3 _288 = normalize(viewPos - pass_TEXCOORD0);
    float _301;
    if ((surfaceMaps & 1) != 0)
    {
        _301 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _301 = surfaceNumbers.x;
    }
    float _312;
    if ((surfaceMaps & 4) != 0)
    {
        _312 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _312 = surfaceNumbers.y;
    }
    float _322;
    if ((surfaceMaps & 8) != 0)
    {
        _322 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _322 = 1.0;
    }
    vec3 _374;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _337 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _338 = dFdx(pass_TEXCOORD0);
        vec2 _340 = dFdx(pass_TEXCOORD1);
        vec2 _341 = dFdy(pass_TEXCOORD1);
        vec3 _342 = cross(dFdy(pass_TEXCOORD0), _284);
        vec3 _343 = cross(_284, _338);
        vec3 _348 = (_342 * _340.x) + (_343 * _341.x);
        vec3 _353 = (_342 * _340.y) + (_343 * _341.y);
        float _362 = inversesqrt(max(max(dot(_348, _348), dot(_353, _353)), 9.9999996826552253889678874634872e-21)) * ((dot(_338, _342) < 0.0) ? (-1.0) : 1.0);
        _374 = normalize((((_348 * _362) * _337.x) - ((_353 * _362) * _337.y)) + (_284 * _337.z));
    }
    else
    {
        _374 = _284;
    }
    float _375 = clamp(_312, 0.07999999821186065673828125, 1.0);
    vec3 _376 = dFdx(_374);
    vec3 _377 = dFdy(_374);
    float _382 = _375 * _375;
    float _388 = sqrt(sqrt(clamp((_382 * _382) + min(0.25 * (dot(_376, _376) + dot(_377, _377)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _390 = _279 * (1.0 - _301);
    vec3 _392 = mix(vec3(0.039999999105930328369140625), _279, vec3(_301));
    float _394 = max(dot(_374, _288), 0.001000000047497451305389404296875);
    vec3 _395 = pass_TEXCOORD0 - viewPos;
    float _398 = dot(_395, viewForward);
    float _456;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _456 = 1.0;
            break;
        }
        vec2 _413 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _414 = floor(_413);
        vec2 _415 = _413 - _414;
        float _417;
        float _420;
        _417 = 0.0;
        _420 = 0.0;
        for (int _422 = 0; _422 < 4; )
        {
            vec2 _430 = vec2(float(_422 - 2 * (_422 / 2)), float(_422 / 2));
            vec4 _439 = textureLod(nookMap, ((_414 + _430) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _441 = mix(vec2(1.0) - _415, _415, _430);
            float _452 = ((_441.x * _441.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_439.y - _398) / max(_398, 0.100000001490116119384765625)));
            _417 += _452;
            _420 += (_439.x * _452);
            _422++;
            continue;
        }
        _456 = _420 / _417;
        break;
    } while(false);
    bool _458 = (surfaceMaps & 32) != 0;
    float _463;
    if (_458)
    {
        _463 = mix(1.0, _456, 0.5);
    }
    else
    {
        _463 = _456;
    }
    float _464 = min(_322, _463);
    vec3 _465 = _374 * _374;
    bool _467 = _374.x < 0.0;
    bool _474 = _374.y < 0.0;
    bool _482 = _374.z < 0.0;
    vec3 _489 = (((ambientCube[int(_467)] * _465.x) + (ambientCube[_474 ? 3 : 2] * _465.y)) + (ambientCube[_482 ? 5 : 4] * _465.z)).xyz;
    vec3 _530;
    if (_458)
    {
        vec3 _496 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _497 = _284 * _284;
        _530 = ((_496 * _496) * bakedRange) * clamp(_489 / max((((ambientCube[int(_284.x < 0.0)] * _497.x) + (ambientCube[(_284.y < 0.0) ? 3 : 2] * _497.y)) + (ambientCube[(_284.z < 0.0) ? 5 : 4] * _497.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _530 = _489;
    }
    vec3 _532 = reflect(-_288, _374);
    float _536 = clamp((_388 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _538 = min(floor(_536), 4.0);
    vec4 _540;
    _540 = vec4(0.0);
    vec4 _541;
    int _543 = 0;
    for (;;)
    {
        bool _553;
        if (_543 < 4)
        {
            _553 = _543 < roomCount;
        }
        else
        {
            _553 = false;
        }
        if (_553)
        {
            vec3 _562 = roomHigh[_543].xyz - pass_TEXCOORD0;
            vec3 _563 = min(pass_TEXCOORD0 - roomLow[_543].xyz, _562);
            float _569 = min(_563.x, min(_563.y, _563.z)) + 0.0500000007450580596923828125;
            float _574 = clamp(_569 * 2.857142925262451171875, 0.0, 1.0) + ((_569 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_574 <= 0.0)
            {
                _541 = _540;
                int _544 = _543 + 1;
                _540 = _541;
                _543 = _544;
                continue;
            }
            float _578 = _532.x;
            float _585;
            if (_578 < 0.0)
            {
                _585 = min(_578, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _585 = max(_578, 9.9999997473787516355514526367188e-06);
            }
            float _586 = _532.y;
            float _593;
            if (_586 < 0.0)
            {
                _593 = min(_586, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _593 = max(_586, 9.9999997473787516355514526367188e-06);
            }
            float _594 = _532.z;
            float _601;
            if (_594 < 0.0)
            {
                _601 = min(_594, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _601 = max(_594, 9.9999997473787516355514526367188e-06);
            }
            vec3 _602 = vec3(_585, _593, _601);
            vec3 _606 = max((roomLow[_543].xyz - pass_TEXCOORD0) / _602, _562 / _602);
            vec3 _619 = normalize((pass_TEXCOORD0 + (_602 * max(min(_606.x, min(_606.y, _606.z)), 0.0))) - roomPlace[_543].xyz);
            float _621 = exp2(-_538);
            vec2 _624 = vec2(2.0, reflectionRows);
            float _627 = reflectionSize * _621;
            vec3 _637 = _619 / vec3((abs(_619.x) + abs(_619.y)) + abs(_619.z));
            vec2 _644 = vec2((_637.x < 0.0) ? (-1.0) : 1.0, (_637.z < 0.0) ? (-1.0) : 1.0);
            bool _646 = _637.y >= 0.0;
            vec2 _655;
            if (_646)
            {
                _655 = _637.xz;
            }
            else
            {
                _655 = (vec2(1.0) - abs(_637.zx)) * _644;
            }
            float _665 = float(_543);
            float _676 = exp2((-1.0) - _538);
            float _677 = reflectionSize * _676;
            vec2 _686;
            if (_646)
            {
                _686 = _637.xz;
            }
            else
            {
                _686 = (vec2(1.0) - abs(_637.zx)) * _644;
            }
            vec3 _707 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _621), _665) + ((((((_655 * 0.5) + vec2(0.5)) * (_627 - 2.0)) + vec2(1.0)) / vec2(_627)) * _621)) / _624, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _676), _665) + ((((((_686 * 0.5) + vec2(0.5)) * (_677 - 2.0)) + vec2(1.0)) / vec2(_677)) * _676)) / _624, 0.0).xyz, vec3(_536 - _538));
            _541 = _540 + (vec4(_707, 1.0) * _574);
            int _544 = _543 + 1;
            _540 = _541;
            _543 = _544;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _728;
    if (_540.w > 0.0)
    {
        _728 = vec4(_540.xyz / vec3(_540.w), clamp(_540.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _728 = vec4(0.0);
    }
    vec4 _730;
    _730 = vec4(0.0);
    vec4 _731;
    int _733 = 0;
    for (;;)
    {
        bool _743;
        if (_733 < 4)
        {
            _743 = _733 < roomCount;
        }
        else
        {
            _743 = false;
        }
        if (_743)
        {
            vec3 _752 = roomHigh[_733].xyz - pass_TEXCOORD0;
            vec3 _753 = min(pass_TEXCOORD0 - roomLow[_733].xyz, _752);
            float _759 = min(_753.x, min(_753.y, _753.z)) + 0.0500000007450580596923828125;
            float _764 = clamp(_759 * 2.857142925262451171875, 0.0, 1.0) + ((_759 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_764 <= 0.0)
            {
                _731 = _730;
                int _734 = _733 + 1;
                _730 = _731;
                _733 = _734;
                continue;
            }
            float _773;
            if (_467)
            {
                _773 = min(_374.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _773 = max(_374.x, 9.9999997473787516355514526367188e-06);
            }
            float _779;
            if (_474)
            {
                _779 = min(_374.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _779 = max(_374.y, 9.9999997473787516355514526367188e-06);
            }
            float _785;
            if (_482)
            {
                _785 = min(_374.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _785 = max(_374.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _786 = vec3(_773, _779, _785);
            vec3 _790 = max((roomLow[_733].xyz - pass_TEXCOORD0) / _786, _752 / _786);
            vec3 _803 = normalize((pass_TEXCOORD0 + (_786 * max(min(_790.x, min(_790.y, _790.z)), 0.0))) - roomPlace[_733].xyz);
            float _809 = reflectionSize * 0.03125;
            vec3 _819 = _803 / vec3((abs(_803.x) + abs(_803.y)) + abs(_803.z));
            vec2 _837;
            if (_819.y >= 0.0)
            {
                _837 = _819.xz;
            }
            else
            {
                _837 = (vec2(1.0) - abs(_819.zx)) * vec2((_819.x < 0.0) ? (-1.0) : 1.0, (_819.z < 0.0) ? (-1.0) : 1.0);
            }
            _731 = _730 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_733)) + ((((((_837 * 0.5) + vec2(0.5)) * (_809 - 2.0)) + vec2(1.0)) / vec2(_809)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _764);
            int _734 = _733 + 1;
            _730 = _731;
            _733 = _734;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _874;
    if (_730.w > 0.0)
    {
        _874 = vec4(_730.xyz / vec3(_730.w), clamp(_730.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _874 = vec4(0.0);
    }
    bool _877 = skyRow >= 0;
    bool _883;
    if (_877)
    {
        _883 = bakedRange <= 0.0;
    }
    else
    {
        _883 = false;
    }
    vec3 _956;
    if (_883)
    {
        float _913 = reflectionSize * 0.03125;
        vec3 _920 = _374 / vec3((abs(_374.x) + abs(_374.y)) + abs(_374.z));
        vec2 _938;
        if (_920.y >= 0.0)
        {
            _938 = _920.xz;
        }
        else
        {
            _938 = (vec2(1.0) - abs(_920.zx)) * vec2((_920.x < 0.0) ? (-1.0) : 1.0, (_920.z < 0.0) ? (-1.0) : 1.0);
        }
        _956 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_938 * 0.5) + vec2(0.5)) * (_913 - 2.0)) + vec2(1.0)) / vec2(_913)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _907;
        do
        {
            if (bakedRange > 0.0)
            {
                _907 = _489;
                break;
            }
            _907 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_374.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _374.y)));
            break;
        } while(false);
        _956 = _907;
    }
    float _965 = clamp(dot(_530, vec3(0.333000004291534423828125)) / max(dot(mix(_956, _874.xyz, vec3(_874.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _967 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _388) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _968 = _967.x;
    vec2 _978 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_968 * _968, exp2((-9.27999973297119140625) * _394)) * _968) + _967.y)) + _967.zw;
    float _984 = clamp(50.0 * _392.y, 0.0, 1.0);
    bool _993;
    if (_877)
    {
        _993 = bakedRange <= 0.0;
    }
    else
    {
        _993 = false;
    }
    vec3 _1135;
    if (_993)
    {
        float _1048 = exp2(-_538);
        vec2 _1051 = vec2(2.0, reflectionRows);
        float _1054 = reflectionSize * _1048;
        vec3 _1064 = _532 / vec3((abs(_532.x) + abs(_532.y)) + abs(_532.z));
        vec2 _1071 = vec2((_1064.x < 0.0) ? (-1.0) : 1.0, (_1064.z < 0.0) ? (-1.0) : 1.0);
        bool _1073 = _1064.y >= 0.0;
        vec2 _1082;
        if (_1073)
        {
            _1082 = _1064.xz;
        }
        else
        {
            _1082 = (vec2(1.0) - abs(_1064.zx)) * _1071;
        }
        float _1092 = float(skyRow);
        float _1103 = exp2((-1.0) - _538);
        float _1104 = reflectionSize * _1103;
        vec2 _1113;
        if (_1073)
        {
            _1113 = _1064.xz;
        }
        else
        {
            _1113 = (vec2(1.0) - abs(_1064.zx)) * _1071;
        }
        _1135 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1048), _1092) + ((((((_1082 * 0.5) + vec2(0.5)) * (_1054 - 2.0)) + vec2(1.0)) / vec2(_1054)) * _1048)) / _1051, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1103), _1092) + ((((((_1113 * 0.5) + vec2(0.5)) * (_1104 - 2.0)) + vec2(1.0)) / vec2(_1104)) * _1103)) / _1051, 0.0).xyz, vec3(_536 - _538));
    }
    else
    {
        vec3 _1046;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1004 = _532 * _532;
                _1046 = (((ambientCube[int(_532.x < 0.0)] * _1004.x) + (ambientCube[(_532.y < 0.0) ? 3 : 2] * _1004.y)) + (ambientCube[(_532.z < 0.0) ? 5 : 4] * _1004.z)).xyz;
                break;
            }
            float _1033 = _532.y;
            float _1038 = _388 * _388;
            _1046 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1033, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1038, 0.0199999995529651641845703125 + _1038, _1033)));
            break;
        } while(false);
        _1135 = _1046;
    }
    vec3 _1157 = ((_530 * _390) * _464) + ((mix(_1135 * _965, _728.xyz * mix(1.0, _965, clamp(_388 * 2.0, 0.0, 1.0)), vec3(_728.w)) * ((_392 * _978.x) + vec3(_978.y * _984))) * clamp((pow(_394 + _464, exp2(((-16.0) * _388) - 1.0)) - 1.0) + _464, 0.0, 1.0));
    vec3 _1160 = normalize(sunDirection);
    vec3 _1676;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        float _1579;
        do
        {
            vec3 _1175 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1176 = dFdx(_1175);
            vec3 _1177 = dFdy(_1175);
            if (shadowsEnabled == 0)
            {
                _1579 = 0.0;
                break;
            }
            float _1183 = dot(_284, _1160);
            if (_1183 <= 0.0)
            {
                _1579 = 1.0;
                break;
            }
            float _1187 = _1175.z;
            if (_1187 > 1.0)
            {
                _1579 = 0.0;
                break;
            }
            float _1194 = 1.0 - (20.0 * shadowTexel);
            vec2 _1198 = _1175.xy - vec2(0.5);
            vec2 _1203 = abs((_1198 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1207 = max(_1203.x, _1203.y) * 2.0;
            bool _1214;
            if (_1207 >= _1194)
            {
                _1214 = shadowCount > 1;
            }
            else
            {
                _1214 = false;
            }
            float _1228;
            if (_1214)
            {
                vec2 _1223 = abs((_1198 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1228 = max(_1223.x, _1223.y) * 2.0;
            }
            else
            {
                _1228 = _1207;
            }
            bool _1236;
            if (_1228 >= _1194)
            {
                _1236 = shadowCount > 2;
            }
            else
            {
                _1236 = false;
            }
            float _1250;
            if (_1236)
            {
                vec2 _1245 = abs((_1198 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1250 = max(_1245.x, _1245.y) * 2.0;
            }
            else
            {
                _1250 = _1228;
            }
            bool _1258;
            if (_1250 >= _1194)
            {
                _1258 = shadowCount > 3;
            }
            else
            {
                _1258 = false;
            }
            float _1272;
            if (_1258)
            {
                vec2 _1267 = abs((_1198 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1272 = max(_1267.x, _1267.y) * 2.0;
            }
            else
            {
                _1272 = _1250;
            }
            int _1273 = _1258 ? 3 : (_1236 ? 2 : int(_1214));
            if (_1272 >= _1194)
            {
                _1579 = 0.0;
                break;
            }
            float _1282 = _1176.x;
            float _1283 = _1177.y;
            float _1285 = _1176.y;
            float _1286 = _1177.x;
            float _1289 = _1176.z;
            float _1291 = _1177.z;
            float _1307 = min(max(sqrt(1.0 - min(_1183 * _1183, 1.0)) / _1183, ((length(vec2((_1289 * _1283) - (_1285 * _1291), (_1282 * _1291) - (_1289 * _1286))) / max(abs((_1282 * _1283) - (_1285 * _1286)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1311 = bvec3(abs(_1160.y) > 0.9900000095367431640625);
            vec3 _1314 = normalize(cross(vec3(_1311.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1311.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1311.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1160));
            vec2 _1333 = _1176.xy;
            vec3 _1337 = vec3(_1333 * shadowAreas[_1273].x, _1289);
            vec2 _1338 = _1177.xy;
            vec3 _1342 = vec3(_1338 * shadowAreas[_1273].x, _1291);
            float _1350 = 1.0 + (2.5 * _1307);
            float _1352 = shadowTexel * 0.75;
            vec2 _1354 = ((vec2(dot(_284, _1314), dot(_284, cross(_1160, _1314))) * 1.5) * clamp(_1307 * 0.25, 0.0, 1.0)) * shadowTexel;
            float _1356 = _1187 - ((shadowTexelDepth / shadowAreas[_1273].x) * _1350);
            vec2 _1364 = abs(_1337.xy) + abs(_1342.xy);
            float _1368 = max(max(_1364.x, _1364.y), 1.0000000116860974230803549289703e-07);
            float _1369 = 10.0 * shadowTexel;
            float _1371 = min(1.0, _1369 / _1368);
            float _1372 = 0.560000002384185791015625 * _1371;
            vec3 _1373 = _1337 * _1372;
            float _1374 = 0.189999997615814208984375 * _1371;
            vec3 _1375 = _1337 * _1374;
            vec3 _1376 = _1342 * _1372;
            vec3 _1377 = _1342 * _1374;
            float _1379 = shadowTexel * (-0.75);
            vec3 _1380 = vec3(_1379, _1379, 0.0);
            vec3 _1381 = (_1375 + _1376) + _1380;
            vec2 _1385 = vec2(float(_1273 - 2 * (_1273 / 2)), float(_1273 / 2)) + vec3(vec3(((_1198 * shadowAreas[_1273].x) + vec2(0.5)) + shadowAreas[_1273].yz, _1187).xy + _1354, _1356).xy;
            vec3 _1397 = vec3(_1352, _1379, 0.0);
            vec3 _1398 = (_1373 - _1377) + _1397;
            vec3 _1411 = vec3(_1379, _1352, 0.0);
            vec3 _1412 = (_1377 - _1373) + _1411;
            vec3 _1424 = vec3(_1352, _1352, 0.0);
            vec3 _1426 = (_1424 - _1375) - _1376;
            float _1439 = 2.5 * shadowTexel;
            float _1441 = shadowTexel * 0.3125;
            float _1450 = clamp(((((((textureLod(shadowMap, vec3((_1385 + _1381.xy) * shadowSpace, _1356 + min(_1381.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1385 + _1398.xy) * shadowSpace, _1356 + min(_1398.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1385 + _1412.xy) * shadowSpace, _1356 + min(_1412.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1385 + _1426.xy) * shadowSpace, _1356 + min(_1426.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1439 / clamp(1.5 * _1368, _1441, _1439), shadowSharpness)) + 0.5, 0.0, 1.0);
            float _1454 = clamp(((_1272 - _1194) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _1577;
            if (_1454 > 0.0)
            {
                int _1458 = _1273 + 1;
                float _1575;
                if (_1458 < shadowCount)
                {
                    vec3 _1478 = vec3(_1333 * shadowAreas[_1458].x, _1289);
                    vec3 _1482 = vec3(_1338 * shadowAreas[_1458].x, _1291);
                    float _1492 = _1187 - ((shadowTexelDepth / shadowAreas[_1458].x) * _1350);
                    vec2 _1500 = abs(_1478.xy) + abs(_1482.xy);
                    float _1504 = max(max(_1500.x, _1500.y), 1.0000000116860974230803549289703e-07);
                    float _1506 = min(1.0, _1369 / _1504);
                    float _1507 = 0.560000002384185791015625 * _1506;
                    vec3 _1508 = _1478 * _1507;
                    float _1509 = 0.189999997615814208984375 * _1506;
                    vec3 _1510 = _1478 * _1509;
                    vec3 _1511 = _1482 * _1507;
                    vec3 _1512 = _1482 * _1509;
                    vec3 _1514 = (_1510 + _1511) + _1380;
                    vec2 _1518 = vec2(float(_1458 - 2 * (_1458 / 2)), float(_1458 / 2)) + vec3(vec3(((_1198 * shadowAreas[_1458].x) + vec2(0.5)) + shadowAreas[_1458].yz, _1187).xy + _1354, _1492).xy;
                    vec3 _1528 = (_1508 - _1512) + _1397;
                    vec3 _1541 = (_1512 - _1508) + _1411;
                    vec3 _1554 = (_1424 - _1510) - _1511;
                    _1575 = clamp(((((((textureLod(shadowMap, vec3((_1518 + _1514.xy) * shadowSpace, _1492 + min(_1514.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1518 + _1528.xy) * shadowSpace, _1492 + min(_1528.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1518 + _1541.xy) * shadowSpace, _1492 + min(_1541.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1518 + _1554.xy) * shadowSpace, _1492 + min(_1554.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1439 / clamp(1.5 * _1504, _1441, _1439), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _1575 = 1.0;
                }
                _1577 = mix(_1450, _1575, _1454);
            }
            else
            {
                _1577 = _1450;
            }
            _1579 = 1.0 - _1577;
            break;
        } while(false);
        float _1626;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1626 = 1.0;
                break;
            }
            vec2 _1603 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1605 = abs(_1603 - vec2(0.5));
            _1626 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1603, 0.0).x, clamp((0.5 - max(_1605.x, _1605.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _1629 = clamp(dot(_374, _1160), 0.0, 1.0);
        vec3 _1631 = normalize(_1160 + _288);
        float _1633 = clamp(dot(_374, _1631), 0.0, 1.0);
        float _1636 = _388 * _388;
        float _1637 = _1636 * _1636;
        float _1641 = (((_1633 * _1637) - _1633) * _1633) + 1.0;
        float _1643 = _1636 / clamp(_1636, 0.0, 1.0);
        float _1649 = 1.0 - _1637;
        _1676 = _1157 + (((sunColor * _1629) * (_390 + ((_392 + ((vec3(_984) - _392) * pow(1.0 - clamp(dot(_288, _1631), 0.0, 1.0), 5.0))) * min((((_1637 / (_1641 * _1641)) * _1643) * _1643) * (0.5 / max((_1629 * sqrt(((_394 * _394) * _1649) + _1637)) + (_394 * sqrt(((_1629 * _1629) * _1649) + _1637)), 9.9999997473787516355514526367188e-05)), 64.0)))) * ((1.0 - _1579) * _1626));
    }
    else
    {
        _1676 = _1157;
    }
    vec3 _1678;
    _1678 = _1676;
    vec3 _1679;
    int _1681 = 0;
    for (;;)
    {
        bool _1691;
        if (_1681 < 32)
        {
            _1691 = _1681 < lightCount;
        }
        else
        {
            _1691 = false;
        }
        if (_1691)
        {
            int _1703 = int(lightColor[_1681].w);
            int _1704 = _1703 & 3;
            int _1707 = ((_1703 >> 2) & 15) - 1;
            bvec3 _1717 = bvec3((_1703 & 64) != 0);
            vec3 _1718 = vec3(_1717.x ? vec3(0.0).x : _390.x, _1717.y ? vec3(0.0).y : _390.y, _1717.z ? vec3(0.0).z : _390.z);
            vec3 _2189;
            do
            {
                if (_1704 == 2)
                {
                    vec3 _1972;
                    do
                    {
                        vec3 _1726 = lightPlace[_1681].xyz - pass_TEXCOORD0;
                        float _1727 = dot(_1726, lightAim[_1681].xyz);
                        float _1729 = dot(_1726, _1726);
                        bool _1735;
                        if ((-_1727) > 0.0)
                        {
                            _1735 = _1729 > (lightPlace[_1681].w * lightPlace[_1681].w);
                        }
                        else
                        {
                            _1735 = true;
                        }
                        if (_1735)
                        {
                            _1972 = vec3(0.0);
                            break;
                        }
                        vec3 _1742 = normalize(cross(lightAim[_1681].xyz, lightSide[_1681].xyz)) * lightSide[_1681].w;
                        vec3 _1743 = lightPlace[_1681].xyz - lightSide[_1681].xyz;
                        vec3 _1746 = normalize((_1743 - _1742) - pass_TEXCOORD0);
                        vec3 _1747 = lightPlace[_1681].xyz + lightSide[_1681].xyz;
                        vec3 _1750 = normalize((_1747 - _1742) - pass_TEXCOORD0);
                        vec3 _1753 = normalize((_1747 + _1742) - pass_TEXCOORD0);
                        vec3 _1756 = normalize((_1743 + _1742) - pass_TEXCOORD0);
                        float _1758 = dot(_1746, _1750);
                        float _1759 = abs(_1758);
                        float _1767 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1759)) * _1759)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1759) * _1759));
                        float _1778;
                        if (_1758 > 0.0)
                        {
                            _1778 = _1767;
                        }
                        else
                        {
                            _1778 = (0.5 * inversesqrt(max(1.0 - (_1758 * _1758), 1.0000000116860974230803549289703e-07))) - _1767;
                        }
                        float _1781 = dot(_1750, _1753);
                        float _1782 = abs(_1781);
                        float _1790 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1782)) * _1782)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1782) * _1782));
                        float _1801;
                        if (_1781 > 0.0)
                        {
                            _1801 = _1790;
                        }
                        else
                        {
                            _1801 = (0.5 * inversesqrt(max(1.0 - (_1781 * _1781), 1.0000000116860974230803549289703e-07))) - _1790;
                        }
                        float _1805 = dot(_1753, _1756);
                        float _1806 = abs(_1805);
                        float _1814 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1806)) * _1806)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1806) * _1806));
                        float _1825;
                        if (_1805 > 0.0)
                        {
                            _1825 = _1814;
                        }
                        else
                        {
                            _1825 = (0.5 * inversesqrt(max(1.0 - (_1805 * _1805), 1.0000000116860974230803549289703e-07))) - _1814;
                        }
                        float _1829 = dot(_1756, _1746);
                        float _1830 = abs(_1829);
                        float _1838 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _1830)) * _1830)) / (3.41759395599365234375 + ((4.1616725921630859375 + _1830) * _1830));
                        float _1849;
                        if (_1829 > 0.0)
                        {
                            _1849 = _1838;
                        }
                        else
                        {
                            _1849 = (0.5 * inversesqrt(max(1.0 - (_1829 * _1829), 1.0000000116860974230803549289703e-07))) - _1838;
                        }
                        vec3 _1851 = (((cross(_1746, _1750) * _1778) + (cross(_1750, _1753) * _1801)) + (cross(_1753, _1756) * _1825)) + (cross(_1756, _1746) * _1849);
                        vec3 _1858;
                        if (dot(_1851, _1726) < 0.0)
                        {
                            _1858 = -_1851;
                        }
                        else
                        {
                            _1858 = _1851;
                        }
                        float _1859 = length(_1858);
                        float _1867 = _1729 / (lightPlace[_1681].w * lightPlace[_1681].w);
                        float _1870 = clamp(1.0 - (_1867 * _1867), 0.0, 1.0);
                        float _1873 = (4.0 * length(lightSide[_1681].xyz)) * lightSide[_1681].w;
                        float _1880 = dot(_532, lightAim[_1681].xyz);
                        float _1887;
                        if (_1880 < (-0.001000000047497451305389404296875))
                        {
                            _1887 = _1727 / _1880;
                        }
                        else
                        {
                            _1887 = sqrt(_1729);
                        }
                        vec3 _1890 = (pass_TEXCOORD0 + (_532 * _1887)) - lightPlace[_1681].xyz;
                        vec3 _1905 = ((lightPlace[_1681].xyz + (lightSide[_1681].xyz * clamp(dot(_1890, lightSide[_1681].xyz) / max(dot(lightSide[_1681].xyz, lightSide[_1681].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_1742 * clamp(dot(_1890, _1742) / max(dot(_1742, _1742), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _1907 = max(length(_1905), 0.001000000047497451305389404296875);
                        vec3 _1909 = vec3(_1907);
                        vec3 _1917 = _1905 / _1909;
                        float _1924 = clamp(dot(_374, _1917), 0.0, 1.0);
                        vec3 _1926 = normalize(_1917 + _288);
                        float _1928 = clamp(dot(_374, _1926), 0.0, 1.0);
                        float _1931 = _388 * _388;
                        float _1932 = _1931 * _1931;
                        float _1936 = (((_1928 * _1932) - _1928) * _1928) + 1.0;
                        float _1939 = _1931 / clamp(_1931 + clamp((sqrt(_1873) * 0.25) / _1907, 0.0, 1.0), 0.0, 1.0);
                        float _1945 = 1.0 - _1932;
                        vec3 _1970 = (((((_1718 * lightColor[_1681].xyz) * max(((_1859 * _1859) + dot(_374, _1858)) / (_1859 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_1873, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_1681].xyz * clamp(dot((-_1905) / _1909, lightAim[_1681].xyz), 0.0, 1.0)) / vec3(max(_1907 * _1907, 0.00999999977648258209228515625))) * _1924) * ((_392 + ((vec3(_984) - _392) * pow(1.0 - clamp(dot(_288, _1926), 0.0, 1.0), 5.0))) * min((((_1932 / (_1936 * _1936)) * _1939) * _1939) * (0.5 / max((_1924 * sqrt(((_394 * _394) * _1945) + _1932)) + (_394 * sqrt(((_1924 * _1924) * _1945) + _1932)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _1870;
                        _1972 = _1970 * _1870;
                        break;
                    } while(false);
                    _2189 = _1972;
                    break;
                }
                vec3 _1973 = lightPlace[_1681].xyz - pass_TEXCOORD0;
                float _1974 = dot(_1973, _1973);
                bool _1975 = _1704 == 3;
                float _1982;
                if (_1975)
                {
                    _1982 = max(length(lightSide[_1681].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _1982 = 0.0;
                }
                float _1983 = lightPlace[_1681].w + _1982;
                if (_1974 > (_1983 * _1983))
                {
                    _2189 = vec3(0.0);
                    break;
                }
                vec3 _2034;
                float _2035;
                vec3 _2036;
                if (_1975)
                {
                    vec3 _1992 = lightSide[_1681].xyz / vec3(_1982);
                    float _1993 = dot(_1973, _1992);
                    float _2000 = max(sqrt(max(_1974 - (_1993 * _1993), 0.0)), max(lightAim[_1681].w, 0.0500000007450580596923828125));
                    vec3 _2004 = lightPlace[_1681].xyz + (_1992 * clamp(-_1993, -_1982, _1982));
                    vec3 _2005 = _2004 - pass_TEXCOORD0;
                    float _2021 = dot(lightSide[_1681].xyz, _532);
                    _2034 = lightPlace[_1681].xyz + (lightSide[_1681].xyz * clamp(((dot(_532, _1973) * _2021) - dot(_1973, lightSide[_1681].xyz)) / max(dot(lightSide[_1681].xyz, lightSide[_1681].xyz) - (_2021 * _2021), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _2035 = ((atan((_1982 + _1993) / _2000) + atan((_1982 - _1993) / _2000)) / ((2.0 * _1982) * _2000)) * max(dot(_2005, _2005), max(lightAim[_1681].w * lightAim[_1681].w, 0.00999999977648258209228515625));
                    _2036 = _2004;
                }
                else
                {
                    _2034 = lightPlace[_1681].xyz;
                    _2035 = 1.0;
                    _2036 = lightPlace[_1681].xyz;
                }
                vec3 _2037 = _2036 - pass_TEXCOORD0;
                float _2038 = dot(_2037, _2037);
                float _2040 = _2038 / (lightPlace[_1681].w * lightPlace[_1681].w);
                float _2043 = clamp(1.0 - (_2040 * _2040), 0.0, 1.0);
                vec3 _2050 = (lightColor[_1681].xyz * ((_2043 * _2043) / max(_2038, max(lightAim[_1681].w * lightAim[_1681].w, 0.00999999977648258209228515625)))) * _2035;
                vec3 _2053 = _2037 * inversesqrt(max(_2038, 9.9999999747524270787835121154785e-07));
                vec3 _2066;
                if (_1704 == 1)
                {
                    float _2063 = clamp((dot(-_2053, lightAim[_1681].xyz) - lightSide[_1681].x) * lightSide[_1681].y, 0.0, 1.0);
                    _2066 = _2050 * (_2063 * _2063);
                }
                else
                {
                    _2066 = _2050;
                }
                bool _2071;
                if (lightAim[_1681].w <= 0.0)
                {
                    _2071 = _1704 != 3;
                }
                else
                {
                    _2071 = false;
                }
                if (_2071)
                {
                    float _2075 = clamp(dot(_374, _2053), 0.0, 1.0);
                    vec3 _2077 = normalize(_2053 + _288);
                    float _2079 = clamp(dot(_374, _2077), 0.0, 1.0);
                    float _2082 = _388 * _388;
                    float _2083 = _2082 * _2082;
                    float _2087 = (((_2079 * _2083) - _2079) * _2079) + 1.0;
                    float _2089 = _2082 / clamp(_2082, 0.0, 1.0);
                    float _2095 = 1.0 - _2083;
                    _2189 = (_2066 * _2075) * (_1718 + ((_392 + ((vec3(_984) - _392) * pow(1.0 - clamp(dot(_288, _2077), 0.0, 1.0), 5.0))) * min((((_2083 / (_2087 * _2087)) * _2089) * _2089) * (0.5 / max((_2075 * sqrt(((_394 * _394) * _2095) + _2083)) + (_394 * sqrt(((_2075 * _2075) * _2095) + _2083)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _2120 = _2034 - pass_TEXCOORD0;
                vec3 _2123 = (_532 * dot(_2120, _532)) - _2120;
                vec3 _2130 = _2120 + (_2123 * clamp(lightAim[_1681].w * inversesqrt(max(dot(_2123, _2123), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _2132 = max(length(_2130), 0.001000000047497451305389404296875);
                vec3 _2138 = _2130 / vec3(_2132);
                float _2143 = clamp(dot(_374, _2138), 0.0, 1.0);
                vec3 _2145 = normalize(_2138 + _288);
                float _2147 = clamp(dot(_374, _2145), 0.0, 1.0);
                float _2150 = _388 * _388;
                float _2151 = _2150 * _2150;
                float _2155 = (((_2147 * _2151) - _2147) * _2147) + 1.0;
                float _2158 = _2150 / clamp(_2150 + clamp((lightAim[_1681].w * 0.5) / _2132, 0.0, 1.0), 0.0, 1.0);
                float _2164 = 1.0 - _2151;
                _2189 = ((_2066 * clamp(dot(_374, _2053), 0.0, 1.0)) * _1718) + ((_2066 * _2143) * ((_392 + ((vec3(_984) - _392) * pow(1.0 - clamp(dot(_288, _2145), 0.0, 1.0), 5.0))) * min((((_2151 / (_2155 * _2155)) * _2158) * _2158) * (0.5 / max((_2143 * sqrt(((_394 * _394) * _2164) + _2151)) + (_394 * sqrt(((_2143 * _2143) * _2164) + _2151)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _2195;
            if (_1707 >= 0)
            {
                _2195 = any(greaterThan(_2189, vec3(0.0)));
            }
            else
            {
                _2195 = false;
            }
            vec3 _2377;
            if (_2195)
            {
                float _2375;
                do
                {
                    vec3 _2202 = pass_TEXCOORD0 - lightPlace[_1681].xyz;
                    float _2211 = ((2.0 * lightShadowPlace[_1707].w) * length(_2202)) / (lightShadowPlace[_1707].z / lightShadowTexel);
                    vec3 _2221 = _2202 + ((_374 * _2211) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_374, -normalize(_2202)), 0.0, 1.0)))));
                    bool _2227;
                    if (_1704 != 0)
                    {
                        _2227 = _1704 == 3;
                    }
                    else
                    {
                        _2227 = true;
                    }
                    vec3 _2305;
                    vec2 _2306;
                    if (_2227)
                    {
                        int _2296;
                        vec3 _2297;
                        do
                        {
                            vec3 _2245 = abs(_2221);
                            float _2246 = _2245.x;
                            float _2247 = _2245.y;
                            bool _2253;
                            if (_2246 >= _2247)
                            {
                                _2253 = _2246 >= _2245.z;
                            }
                            else
                            {
                                _2253 = false;
                            }
                            if (_2253)
                            {
                                bool _2257 = _2221.x > 0.0;
                                float _2265;
                                if (_2257)
                                {
                                    _2265 = _2221.z;
                                }
                                else
                                {
                                    _2265 = -_2221.z;
                                }
                                _2296 = _2257 ? 0 : 1;
                                _2297 = vec3(_2265, _2221.y, _2246);
                                break;
                            }
                            float _2268 = _2245.z;
                            if (_2247 >= _2268)
                            {
                                bool _2273 = _2221.y > 0.0;
                                float _2281;
                                if (_2273)
                                {
                                    _2281 = _2221.x;
                                }
                                else
                                {
                                    _2281 = -_2221.x;
                                }
                                _2296 = _2273 ? 2 : 3;
                                _2297 = vec3(_2281, _2221.z, _2247);
                                break;
                            }
                            bool _2285 = _2221.z > 0.0;
                            float _2293;
                            if (_2285)
                            {
                                _2293 = -_2221.x;
                            }
                            else
                            {
                                _2293 = _2221.x;
                            }
                            _2296 = _2285 ? 4 : 5;
                            _2297 = vec3(_2293, _2221.y, _2268);
                            break;
                        } while(false);
                        _2305 = _2297;
                        _2306 = lightShadowPlace[_1707].xy + (vec2(float(_2296 - 3 * (_2296 / 3)), float(_2296 / 3)) * lightShadowPlace[_1707].z);
                    }
                    else
                    {
                        bvec3 _2234 = bvec3(abs(lightAim[_1681].y) > 0.9900000095367431640625);
                        vec3 _2237 = normalize(cross(lightAim[_1681].xyz, vec3(_2234.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _2234.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _2234.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _2305 = vec3(dot(_2221, _2237), dot(_2221, cross(_2237, lightAim[_1681].xyz)), dot(_2221, lightAim[_1681].xyz));
                        _2306 = lightShadowPlace[_1707].xy;
                    }
                    if (_2305.z <= 0.0500000007450580596923828125)
                    {
                        _2375 = 1.0;
                        break;
                    }
                    vec2 _2316 = ((_2305.xy / vec2(_2305.z * lightShadowPlace[_1707].w)) * 0.5) + vec2(0.5);
                    bool _2324;
                    if (!any(lessThan(_2316, vec2(0.0))))
                    {
                        _2324 = any(greaterThan(_2316, vec2(1.0)));
                    }
                    else
                    {
                        _2324 = true;
                    }
                    if (_2324)
                    {
                        _2375 = 1.0;
                        break;
                    }
                    float _2334 = (lightPlace[_1681].w / (lightPlace[_1681].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_2305.z - (_2211 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _2335 = vec2(lightShadowTexel);
                    vec2 _2336 = _2306 + _2335;
                    vec2 _2339 = (_2306 + vec2(lightShadowPlace[_1707].z)) - _2335;
                    vec2 _2341 = _2306 + (_2316 * lightShadowPlace[_1707].z);
                    float _2342 = lightShadowTexel * 1.7000000476837158203125;
                    float _2350;
                    _2350 = textureLod(lightShadowMap, vec3(clamp(_2341, _2336, _2339), _2334), 0.0) * 1.5;
                    for (int _2353 = 0; _2353 < 8; )
                    {
                        float _2359 = (float(_2353) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _2350 += textureLod(lightShadowMap, vec3(clamp(_2341 + ((vec2(cos(_2359), sin(_2359)) * (((_2353 - 2 * (_2353 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _2342), _2336, _2339), _2334), 0.0);
                        _2353++;
                        continue;
                    }
                    _2375 = _2350 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _2377 = _2189 * _2375;
            }
            else
            {
                _2377 = _2189;
            }
            _1679 = _1678 + _2377;
            _1678 = _1679;
            _1681++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _2396;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _2389 = texture(texture5, pass_TEXCOORD1).xyz;
        _2396 = surfaceGlow.xyz * (_2389 * ((_2389 * ((_2389 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _2396 = surfaceGlow.xyz;
    }
    vec3 _2400 = (_1678 + _2396) * exposure;
    vec3 _2472;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2472 = _2400;
            break;
        }
        float _2409 = max(length(_395), 0.001000000047497451305389404296875);
        float _2411 = dot(_395, sunDirection) / _2409;
        float _2414 = airAhead * airAhead;
        float _2420 = inversesqrt(max((1.0 + _2414) - ((2.0 * airAhead) * _2411), 9.9999997473787516355514526367188e-05));
        float _2449 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _2452 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _2453 = _2452 - _2449;
        float _2467;
        if (abs(_2453) > 0.001000000047497451305389404296875)
        {
            _2467 = (exp(-_2449) - exp(-_2452)) / _2453;
        }
        else
        {
            _2467 = exp(-_2449);
        }
        _2472 = mix(((airEven * (1.0 + (_2411 * _2411))) + (airForward * ((((1.0 - _2414) * _2420) * _2420) * _2420))) + airAround, _2400, exp((-airHides) * (_2409 * _2467)));
        break;
    } while(false);
    vec3 _2510;
    if (isUnbounded != 0)
    {
        _2510 = _2472;
    }
    else
    {
        vec3 _2509;
        do
        {
            float _2485 = max(_2472.x, max(_2472.y, _2472.z));
            if (_2485 < 0.7599999904632568359375)
            {
                _2509 = _2472;
                break;
            }
            float _2491 = 1.0 - (0.0576000027358531951904296875 / (_2485 + (-0.519999980926513671875)));
            _2509 = mix(mix(vec3(_2491), (_2472 * _2491) / vec3(_2485), vec3(1.0 / ((0.1500000059604644775390625 * (_2485 - _2491)) + 1.0))), mix(_2472, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2472, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2472)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2510 = _2509;
    }
    bool _2515;
    vec3 _2533;
    do
    {
        _2515 = mistAhead.w <= 0.0;
        if (_2515)
        {
            _2533 = viewPos;
            break;
        }
        vec3 _2520 = pass_TEXCOORD0 - mistEye;
        _2533 = mistEye + (_2520 * min(1.0 / max(dot(_2520, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2605;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2605 = _2510;
            break;
        }
        vec3 _2541 = pass_TEXCOORD0 - _2533;
        float _2546 = sqrt(dot(_2541, _2541) * dot(sunDirection.xz, sunDirection.xz));
        float _2555;
        if (_2546 > 9.9999997473787516355514526367188e-05)
        {
            _2555 = clamp(dot(_2541.xz, sunDirection.xz) / _2546, 0.0, 1.0);
        }
        else
        {
            _2555 = 0.0;
        }
        float _2582 = max((_2533.y - fogFloor) * fogThinning, -4.0);
        float _2585 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2586 = _2585 - _2582;
        float _2600;
        if (abs(_2586) > 0.001000000047497451305389404296875)
        {
            _2600 = (exp(-_2582) - exp(-_2585)) / _2586;
        }
        else
        {
            _2600 = exp(-_2582);
        }
        _2605 = mix(mix(fogColor, fogSunColor, vec3(_2555)) + (fogGlow * pow(clamp(dot(normalize(_2541), sunDirection), 0.0, 1.0), 12.0)), _2510, vec3(exp(((-fogThickness) * length(_2541)) * _2600)));
        break;
    } while(false);
    vec3 _2739;
    do
    {
        if (_2515)
        {
            _2739 = _2605;
            break;
        }
        vec3 _2612 = pass_TEXCOORD0 - mistEye;
        float _2616 = dot(_2612, mistAhead.xyz);
        vec2 _2630 = vec2(0.5) + ((vec2(dot(_2612, mistAcross.xyz), dot(_2612, mistUpward.xyz)) * 0.5) / vec2(max(_2616, 9.9999997473787516355514526367188e-05)));
        float _2638 = sqrt(clamp(_2616 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2641 = floor(_2638 + (-0.5));
        float _2642 = (_2638 - 1.0) - _2641;
        float _2643 = _2641 - 1.0;
        vec4 _2668;
        do
        {
            if (_2643 < 0.0)
            {
                _2668 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2658 = mistTile.xy * 0.5;
            _2668 = textureLod(mistMap, (vec2(_2643 - mistTile.z * trunc(_2643 / mistTile.z), floor(_2643 / mistTile.z)) + clamp(_2630, _2658, vec2(1.0) - _2658)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2669 = 0.5 - _2642;
        float _2675 = min(_2641 + 1.0, mistUpward.w - 1.0);
        vec4 _2700;
        do
        {
            if (_2675 < 0.0)
            {
                _2700 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2690 = mistTile.xy * 0.5;
            _2700 = textureLod(mistMap, (vec2(_2675 - mistTile.z * trunc(_2675 / mistTile.z), floor(_2675 / mistTile.z)) + clamp(_2630, _2690, vec2(1.0) - _2690)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2701 = 0.5 + _2642;
        vec4 _2729;
        do
        {
            if (_2641 < 0.0)
            {
                _2729 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2719 = mistTile.xy * 0.5;
            _2729 = textureLod(mistMap, (vec2(_2641 - mistTile.z * trunc(_2641 / mistTile.z), floor(_2641 / mistTile.z)) + clamp(_2630, _2719, vec2(1.0) - _2719)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2734 = ((_2668 * ((0.5 * _2669) * _2669)) + (_2729 * (0.75 - (_2642 * _2642)))) + (_2700 * ((0.5 * _2701) * _2701));
        _2739 = (_2605 * _2734.w) + _2734.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2739, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _268);
}
