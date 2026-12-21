// Made from lit.frag.hlsl by tools/build_shaders.py; edit that file instead. 120438b1b63ced37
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
INSIDE in vec4 pass_TEXCOORD2;
INSIDE in vec3 pass_TEXCOORD3;
in vec4 pass_TEXCOORD4;
in vec2 pass_TEXCOORD5;
layout(location = 0) out vec4 finalColor;

void main()
{
    vec4 _289 = texture(texture0, pass_TEXCOORD1);
    vec4 _294 = (_289 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    float _295 = _294.w;
    if (_295 < surfaceNumbers.w)
    {
        discard;
    }
    vec3 _301 = _294.xyz;
    vec3 _306 = _301 * ((_301 * ((_301 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _311 = normalize(pass_TEXCOORD3);
    vec3 _315 = normalize(viewPos - pass_TEXCOORD0);
    float _328;
    if ((surfaceMaps & 1) != 0)
    {
        _328 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _328 = surfaceNumbers.x;
    }
    float _339;
    if ((surfaceMaps & 4) != 0)
    {
        _339 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _339 = surfaceNumbers.y;
    }
    float _349;
    if ((surfaceMaps & 8) != 0)
    {
        _349 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _349 = 1.0;
    }
    vec3 _401;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _364 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _365 = dFdx(pass_TEXCOORD0);
        vec2 _367 = dFdx(pass_TEXCOORD1);
        vec2 _368 = dFdy(pass_TEXCOORD1);
        vec3 _369 = cross(dFdy(pass_TEXCOORD0), _311);
        vec3 _370 = cross(_311, _365);
        vec3 _375 = (_369 * _367.x) + (_370 * _368.x);
        vec3 _380 = (_369 * _367.y) + (_370 * _368.y);
        float _389 = inversesqrt(max(max(dot(_375, _375), dot(_380, _380)), 9.9999996826552253889678874634872e-21)) * ((dot(_365, _369) < 0.0) ? (-1.0) : 1.0);
        _401 = normalize((((_375 * _389) * _364.x) - ((_380 * _389) * _364.y)) + (_311 * _364.z));
    }
    else
    {
        _401 = _311;
    }
    float _402 = clamp(_339, 0.07999999821186065673828125, 1.0);
    vec3 _403 = dFdx(_401);
    vec3 _404 = dFdy(_401);
    float _409 = _402 * _402;
    float _415 = sqrt(sqrt(clamp((_409 * _409) + min(0.25 * (dot(_403, _403) + dot(_404, _404)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _417 = _306 * (1.0 - _328);
    vec3 _419 = mix(vec3(0.039999999105930328369140625), _306, vec3(_328));
    float _421 = max(dot(_401, _315), 0.001000000047497451305389404296875);
    vec3 _422 = pass_TEXCOORD0 - viewPos;
    float _425 = dot(_422, viewForward);
    float _483;
    do
    {
        if (nookPlace.z <= 0.0)
        {
            _483 = 1.0;
            break;
        }
        vec2 _440 = ((gl_FragCoord.xy - nookPlace.xy) * nookPlace.zw) - vec2(0.5);
        vec2 _441 = floor(_440);
        vec2 _442 = _440 - _441;
        float _444;
        float _447;
        _444 = 0.0;
        _447 = 0.0;
        for (int _449 = 0; _449 < 4; )
        {
            vec2 _457 = vec2(float(_449 - 2 * (_449 / 2)), float(_449 / 2));
            vec4 _466 = textureLod(nookMap, ((_441 + _457) + vec2(0.5)) * nookTexel, 0.0);
            vec2 _468 = mix(vec2(1.0) - _442, _442, _457);
            float _479 = ((_468.x * _468.y) + 0.00999999977648258209228515625) / (0.0199999995529651641845703125 + (abs(_466.y - _425) / max(_425, 0.100000001490116119384765625)));
            _444 += _479;
            _447 += (_466.x * _479);
            _449++;
            continue;
        }
        _483 = _447 / _444;
        break;
    } while(false);
    bool _485 = (surfaceMaps & 32) != 0;
    float _490;
    if (_485)
    {
        _490 = mix(1.0, _483, 0.5);
    }
    else
    {
        _490 = _483;
    }
    float _491 = min(_349, _490);
    vec3 _492 = _401 * _401;
    bool _494 = _401.x < 0.0;
    bool _501 = _401.y < 0.0;
    bool _509 = _401.z < 0.0;
    vec3 _516 = (((ambientCube[int(_494)] * _492.x) + (ambientCube[_501 ? 3 : 2] * _492.y)) + (ambientCube[_509 ? 5 : 4] * _492.z)).xyz;
    vec3 _557;
    if (_485)
    {
        vec3 _523 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _524 = _311 * _311;
        _557 = ((_523 * _523) * bakedRange) * clamp(_516 / max((((ambientCube[int(_311.x < 0.0)] * _524.x) + (ambientCube[(_311.y < 0.0) ? 3 : 2] * _524.y)) + (ambientCube[(_311.z < 0.0) ? 5 : 4] * _524.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
    }
    else
    {
        _557 = _516;
    }
    bool _560 = capsuleCount > 0;
    float _689;
    if (_560)
    {
        float _564;
        _564 = 0.0;
        float _565;
        int _567 = 0;
        for (;;)
        {
            bool _575;
            if (_567 < 16)
            {
                _575 = _567 < capsuleCount;
            }
            else
            {
                _575 = false;
            }
            if (_575)
            {
                vec3 _580 = capsuleBodies[_567].xyz - pass_TEXCOORD0;
                if (dot(_580, _580) > (capsuleBodies[_567].w * capsuleBodies[_567].w))
                {
                    _565 = _564;
                    int _568 = _567 + 1;
                    _564 = _565;
                    _567 = _568;
                    continue;
                }
                int _590 = int(capsuleParts[_567].x);
                int _593 = int(capsuleParts[_567].y);
                float _595;
                _595 = _564;
                float _596;
                int _598 = _590;
                for (;;)
                {
                    bool _607;
                    if (_598 < (_590 + _593))
                    {
                        _607 = _598 < 96;
                    }
                    else
                    {
                        _607 = false;
                    }
                    if (_607)
                    {
                        vec3 _617 = ((capsuleFrom[_598].xyz + capsuleTo[_598].xyz) * 0.5) - pass_TEXCOORD0;
                        if (dot(_617, _617) < (capsuleTo[_598].w * capsuleTo[_598].w))
                        {
                            vec3 _626 = capsuleFrom[_598].xyz - pass_TEXCOORD0;
                            vec3 _627 = capsuleTo[_598].xyz - pass_TEXCOORD0;
                            vec3 _628 = _627 - _626;
                            float _630 = max(dot(_628, _628), 9.9999999392252902907785028219223e-09);
                            float _633 = (-dot(_626, _628)) / _630;
                            vec3 _636 = _626 + (_628 * clamp(_633, 0.0, 1.0));
                            float _638 = max(length(_636), capsuleFrom[_598].w);
                            float _643 = inversesqrt(_630);
                            vec3 _644 = _628 * _643;
                            float _646 = max(length(_626), capsuleFrom[_598].w);
                            float _648 = max(length(_627), capsuleFrom[_598].w);
                            float _674 = capsuleTo[_598].w - ((0.5 * _630) * _643);
                            _596 = _595 + ((clamp((((dot(_401, _626) / _646) + (dot(_401, _627) / _648)) + ((2.0 * dot(_401, _636)) / _638)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _638) * _638) / max(_674 * _674, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_598].w * capsuleFrom[_598].w) / (_638 * _638)) + (((0.6366198062896728515625 * capsuleFrom[_598].w) / max(length(_626 + (_628 * _633)), capsuleFrom[_598].w)) * abs((dot(_627, _644) / _648) - (dot(_626, _644) / _646)))));
                        }
                        else
                        {
                            _596 = _595;
                        }
                        _595 = _596;
                        _598++;
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                _565 = _595;
                int _568 = _567 + 1;
                _564 = _565;
                _567 = _568;
                continue;
            }
            else
            {
                break;
            }
        }
        _689 = _491 * exp(-_564);
    }
    else
    {
        _689 = _491;
    }
    vec3 _691 = reflect(-_315, _401);
    float _695 = clamp((_415 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0;
    float _697 = min(floor(_695), 4.0);
    vec4 _699;
    _699 = vec4(0.0);
    vec4 _700;
    int _702 = 0;
    for (;;)
    {
        bool _712;
        if (_702 < 4)
        {
            _712 = _702 < roomCount;
        }
        else
        {
            _712 = false;
        }
        if (_712)
        {
            vec3 _721 = roomHigh[_702].xyz - pass_TEXCOORD0;
            vec3 _722 = min(pass_TEXCOORD0 - roomLow[_702].xyz, _721);
            float _728 = min(_722.x, min(_722.y, _722.z)) + 0.0500000007450580596923828125;
            float _733 = clamp(_728 * 2.857142925262451171875, 0.0, 1.0) + ((_728 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_733 <= 0.0)
            {
                _700 = _699;
                int _703 = _702 + 1;
                _699 = _700;
                _702 = _703;
                continue;
            }
            float _737 = _691.x;
            float _744;
            if (_737 < 0.0)
            {
                _744 = min(_737, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _744 = max(_737, 9.9999997473787516355514526367188e-06);
            }
            float _745 = _691.y;
            float _752;
            if (_745 < 0.0)
            {
                _752 = min(_745, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _752 = max(_745, 9.9999997473787516355514526367188e-06);
            }
            float _753 = _691.z;
            float _760;
            if (_753 < 0.0)
            {
                _760 = min(_753, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _760 = max(_753, 9.9999997473787516355514526367188e-06);
            }
            vec3 _761 = vec3(_744, _752, _760);
            vec3 _765 = max((roomLow[_702].xyz - pass_TEXCOORD0) / _761, _721 / _761);
            vec3 _778 = normalize((pass_TEXCOORD0 + (_761 * max(min(_765.x, min(_765.y, _765.z)), 0.0))) - roomPlace[_702].xyz);
            float _780 = exp2(-_697);
            vec2 _783 = vec2(2.0, reflectionRows);
            float _786 = reflectionSize * _780;
            vec3 _796 = _778 / vec3((abs(_778.x) + abs(_778.y)) + abs(_778.z));
            vec2 _803 = vec2((_796.x < 0.0) ? (-1.0) : 1.0, (_796.z < 0.0) ? (-1.0) : 1.0);
            bool _805 = _796.y >= 0.0;
            vec2 _814;
            if (_805)
            {
                _814 = _796.xz;
            }
            else
            {
                _814 = (vec2(1.0) - abs(_796.zx)) * _803;
            }
            float _824 = float(_702);
            float _835 = exp2((-1.0) - _697);
            float _836 = reflectionSize * _835;
            vec2 _845;
            if (_805)
            {
                _845 = _796.xz;
            }
            else
            {
                _845 = (vec2(1.0) - abs(_796.zx)) * _803;
            }
            vec3 _866 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _780), _824) + ((((((_814 * 0.5) + vec2(0.5)) * (_786 - 2.0)) + vec2(1.0)) / vec2(_786)) * _780)) / _783, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _835), _824) + ((((((_845 * 0.5) + vec2(0.5)) * (_836 - 2.0)) + vec2(1.0)) / vec2(_836)) * _835)) / _783, 0.0).xyz, vec3(_695 - _697));
            _700 = _699 + (vec4(_866, 1.0) * _733);
            int _703 = _702 + 1;
            _699 = _700;
            _702 = _703;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _887;
    if (_699.w > 0.0)
    {
        _887 = vec4(_699.xyz / vec3(_699.w), clamp(_699.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _887 = vec4(0.0);
    }
    vec4 _889;
    _889 = vec4(0.0);
    vec4 _890;
    int _892 = 0;
    for (;;)
    {
        bool _902;
        if (_892 < 4)
        {
            _902 = _892 < roomCount;
        }
        else
        {
            _902 = false;
        }
        if (_902)
        {
            vec3 _911 = roomHigh[_892].xyz - pass_TEXCOORD0;
            vec3 _912 = min(pass_TEXCOORD0 - roomLow[_892].xyz, _911);
            float _918 = min(_912.x, min(_912.y, _912.z)) + 0.0500000007450580596923828125;
            float _923 = clamp(_918 * 2.857142925262451171875, 0.0, 1.0) + ((_918 > 0.0) ? 0.00099999993108212947845458984375 : 0.0);
            if (_923 <= 0.0)
            {
                _890 = _889;
                int _893 = _892 + 1;
                _889 = _890;
                _892 = _893;
                continue;
            }
            float _932;
            if (_494)
            {
                _932 = min(_401.x, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _932 = max(_401.x, 9.9999997473787516355514526367188e-06);
            }
            float _938;
            if (_501)
            {
                _938 = min(_401.y, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _938 = max(_401.y, 9.9999997473787516355514526367188e-06);
            }
            float _944;
            if (_509)
            {
                _944 = min(_401.z, -9.9999997473787516355514526367188e-06);
            }
            else
            {
                _944 = max(_401.z, 9.9999997473787516355514526367188e-06);
            }
            vec3 _945 = vec3(_932, _938, _944);
            vec3 _949 = max((roomLow[_892].xyz - pass_TEXCOORD0) / _945, _911 / _945);
            vec3 _962 = normalize((pass_TEXCOORD0 + (_945 * max(min(_949.x, min(_949.y, _949.z)), 0.0))) - roomPlace[_892].xyz);
            float _968 = reflectionSize * 0.03125;
            vec3 _978 = _962 / vec3((abs(_962.x) + abs(_962.y)) + abs(_962.z));
            vec2 _996;
            if (_978.y >= 0.0)
            {
                _996 = _978.xz;
            }
            else
            {
                _996 = (vec2(1.0) - abs(_978.zx)) * vec2((_978.x < 0.0) ? (-1.0) : 1.0, (_978.z < 0.0) ? (-1.0) : 1.0);
            }
            _890 = _889 + (vec4(textureLod(reflectionMap, (vec2(1.9375, float(_892)) + ((((((_996 * 0.5) + vec2(0.5)) * (_968 - 2.0)) + vec2(1.0)) / vec2(_968)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz, 1.0) * _923);
            int _893 = _892 + 1;
            _889 = _890;
            _892 = _893;
            continue;
        }
        else
        {
            break;
        }
    }
    vec4 _1033;
    if (_889.w > 0.0)
    {
        _1033 = vec4(_889.xyz / vec3(_889.w), clamp(_889.w * 4.0, 0.0, 1.0));
    }
    else
    {
        _1033 = vec4(0.0);
    }
    bool _1036 = skyRow >= 0;
    bool _1042;
    if (_1036)
    {
        _1042 = bakedRange <= 0.0;
    }
    else
    {
        _1042 = false;
    }
    vec3 _1115;
    if (_1042)
    {
        float _1072 = reflectionSize * 0.03125;
        vec3 _1079 = _401 / vec3((abs(_401.x) + abs(_401.y)) + abs(_401.z));
        vec2 _1097;
        if (_1079.y >= 0.0)
        {
            _1097 = _1079.xz;
        }
        else
        {
            _1097 = (vec2(1.0) - abs(_1079.zx)) * vec2((_1079.x < 0.0) ? (-1.0) : 1.0, (_1079.z < 0.0) ? (-1.0) : 1.0);
        }
        _1115 = textureLod(reflectionMap, (vec2(1.9375, float(skyRow)) + ((((((_1097 * 0.5) + vec2(0.5)) * (_1072 - 2.0)) + vec2(1.0)) / vec2(_1072)) * 0.03125)) / vec2(2.0, reflectionRows), 0.0).xyz;
    }
    else
    {
        vec3 _1066;
        do
        {
            if (bakedRange > 0.0)
            {
                _1066 = _516;
                break;
            }
            _1066 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_401.y, 0.0, 1.0)))), vec3(smoothstep(-1.019999980926513671875, 1.019999980926513671875, _401.y)));
            break;
        } while(false);
        _1115 = _1066;
    }
    float _1124 = clamp(dot(_557, vec3(0.333000004291534423828125)) / max(dot(mix(_1115, _1033.xyz, vec3(_1033.w)), vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
    vec4 _1126 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _415) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _1127 = _1126.x;
    vec2 _1137 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_1127 * _1127, exp2((-9.27999973297119140625) * _421)) * _1127) + _1126.y)) + _1126.zw;
    float _1143 = clamp(50.0 * _419.y, 0.0, 1.0);
    bool _1152;
    if (_1036)
    {
        _1152 = bakedRange <= 0.0;
    }
    else
    {
        _1152 = false;
    }
    vec3 _1294;
    if (_1152)
    {
        float _1207 = exp2(-_697);
        vec2 _1210 = vec2(2.0, reflectionRows);
        float _1213 = reflectionSize * _1207;
        vec3 _1223 = _691 / vec3((abs(_691.x) + abs(_691.y)) + abs(_691.z));
        vec2 _1230 = vec2((_1223.x < 0.0) ? (-1.0) : 1.0, (_1223.z < 0.0) ? (-1.0) : 1.0);
        bool _1232 = _1223.y >= 0.0;
        vec2 _1241;
        if (_1232)
        {
            _1241 = _1223.xz;
        }
        else
        {
            _1241 = (vec2(1.0) - abs(_1223.zx)) * _1230;
        }
        float _1251 = float(skyRow);
        float _1262 = exp2((-1.0) - _697);
        float _1263 = reflectionSize * _1262;
        vec2 _1272;
        if (_1232)
        {
            _1272 = _1223.xz;
        }
        else
        {
            _1272 = (vec2(1.0) - abs(_1223.zx)) * _1230;
        }
        _1294 = mix(textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1207), _1251) + ((((((_1241 * 0.5) + vec2(0.5)) * (_1213 - 2.0)) + vec2(1.0)) / vec2(_1213)) * _1207)) / _1210, 0.0).xyz, textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1262), _1251) + ((((((_1272 * 0.5) + vec2(0.5)) * (_1263 - 2.0)) + vec2(1.0)) / vec2(_1263)) * _1262)) / _1210, 0.0).xyz, vec3(_695 - _697));
    }
    else
    {
        vec3 _1205;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1163 = _691 * _691;
                _1205 = (((ambientCube[int(_691.x < 0.0)] * _1163.x) + (ambientCube[(_691.y < 0.0) ? 3 : 2] * _1163.y)) + (ambientCube[(_691.z < 0.0) ? 5 : 4] * _1163.z)).xyz;
                break;
            }
            float _1192 = _691.y;
            float _1197 = _415 * _415;
            _1205 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1192, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _1197, 0.0199999995529651641845703125 + _1197, _1192)));
            break;
        } while(false);
        _1294 = _1205;
    }
    vec3 _1316 = ((_557 * _417) * _689) + ((mix(_1294 * _1124, _887.xyz * mix(1.0, _1124, clamp(_415 * 2.0, 0.0, 1.0)), vec3(_887.w)) * ((_419 * _1137.x) + vec3(_1137.y * _1143))) * clamp((pow(_421 + _689, exp2(((-16.0) * _415) - 1.0)) - 1.0) + _689, 0.0, 1.0));
    vec3 _1319 = normalize(sunDirection);
    vec3 _2284;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1334;
        int _1338;
        float _1983;
        do
        {
            _1334 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1335 = dFdx(_1334);
            vec3 _1336 = dFdy(_1334);
            _1338 = shadowsEnabled;
            if (_1338 == 0)
            {
                _1983 = 0.0;
                break;
            }
            float _1342 = dot(_311, _1319);
            if (_1342 <= 0.0)
            {
                _1983 = 1.0;
                break;
            }
            if (_1334.z > 1.0)
            {
                _1983 = 0.0;
                break;
            }
            float _1353 = 1.0 - (32.0 * shadowTexel);
            vec2 _1357 = _1334.xy - vec2(0.5);
            vec2 _1362 = abs((_1357 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1366 = max(_1362.x, _1362.y) * 2.0;
            bool _1373;
            if (_1366 >= _1353)
            {
                _1373 = shadowCount > 1;
            }
            else
            {
                _1373 = false;
            }
            float _1387;
            if (_1373)
            {
                vec2 _1382 = abs((_1357 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1387 = max(_1382.x, _1382.y) * 2.0;
            }
            else
            {
                _1387 = _1366;
            }
            bool _1395;
            if (_1387 >= _1353)
            {
                _1395 = shadowCount > 2;
            }
            else
            {
                _1395 = false;
            }
            float _1409;
            if (_1395)
            {
                vec2 _1404 = abs((_1357 * shadowAreas[2].x) + shadowAreas[2].yz);
                _1409 = max(_1404.x, _1404.y) * 2.0;
            }
            else
            {
                _1409 = _1387;
            }
            bool _1417;
            if (_1409 >= _1353)
            {
                _1417 = shadowCount > 3;
            }
            else
            {
                _1417 = false;
            }
            float _1431;
            if (_1417)
            {
                vec2 _1426 = abs((_1357 * shadowAreas[3].x) + shadowAreas[3].yz);
                _1431 = max(_1426.x, _1426.y) * 2.0;
            }
            else
            {
                _1431 = _1409;
            }
            int _1432 = _1417 ? 3 : (_1395 ? 2 : int(_1373));
            if (_1431 >= _1353)
            {
                _1983 = 0.0;
                break;
            }
            float _1441 = _1335.x;
            float _1442 = _1336.y;
            float _1444 = _1335.y;
            float _1445 = _1336.x;
            float _1448 = _1335.z;
            float _1450 = _1336.z;
            float _1466 = min(max(sqrt(1.0 - min(_1342 * _1342, 1.0)) / _1342, ((length(vec2((_1448 * _1442) - (_1444 * _1450), (_1441 * _1450) - (_1448 * _1445))) / max(abs((_1441 * _1442) - (_1444 * _1445)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0);
            bvec3 _1470 = bvec3(abs(_1319.y) > 0.9900000095367431640625);
            vec3 _1473 = normalize(cross(vec3(_1470.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _1470.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _1470.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z), _1319));
            vec2 _1481 = (vec2(dot(_311, _1473), dot(_311, cross(_1319, _1473))) * 1.5) * clamp(_1466 * 0.25, 0.0, 1.0);
            float _1836;
            if (softShadows != 0)
            {
                float _1835;
                do
                {
                    vec2 _1632 = vec2(float(_1432 - 2 * (_1432 / 2)), float(_1432 / 2));
                    vec2 _1639 = vec3(((_1357 * shadowAreas[_1432].x) + vec2(0.5)) + shadowAreas[_1432].yz, _1334.z).xy + (_1481 * shadowTexel);
                    float _1640 = _1334.z - ((shadowTexelDepth / shadowAreas[_1432].x) * (1.0 + (2.5 * _1466)));
                    vec3 _1643 = vec3(_1639, _1640);
                    float _1646 = tan(sunSize);
                    float _1653 = max(min(9.5 / max(_1646 * shadowAreas[_1432].x, 9.9999999747524270787835121154785e-07), _1640 / max(shadowTexelDepth, 9.999999717180685365747194737196e-10)), 1.0);
                    float _1656 = ((_1653 * _1646) * shadowAreas[_1432].x) * shadowTexel;
                    float _1660 = fract(52.98291778564453125 * fract(dot(gl_FragCoord.xy, vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    float _1664 = (((_1466 * _1656) / shadowTexel) * shadowTexelDepth) / shadowAreas[_1432].x;
                    vec2 _1668 = _1632 + _1643.xy;
                    float _1676;
                    _1676 = 1.0 - textureLod(shadowMap, vec3(_1668 * shadowSpace, _1640), 0.0);
                    for (int _1679 = 0; _1679 < 8; )
                    {
                        float _1683 = float(_1679);
                        float _1685 = (_1683 + _1660) * 2.3999631404876708984375;
                        vec2 _1692 = vec2(cos(_1685), sin(_1685)) * sqrt((_1683 + 0.5) * 0.125);
                        float _1696 = (-_1664) * length(_1692);
                        _1676 += (1.0 - textureLod(shadowMap, vec3((_1668 + vec3(_1692 * _1656, _1696).xy) * shadowSpace, _1640 + min(_1696, 0.0)), 0.0));
                        _1679++;
                        continue;
                    }
                    bool _1714;
                    if (_1676 >= 0.00999999977648258209228515625)
                    {
                        _1714 = _1676 > 8.9899997711181640625;
                    }
                    else
                    {
                        _1714 = true;
                    }
                    if (_1714)
                    {
                        _1835 = float(_1676 < 0.00999999977648258209228515625);
                        break;
                    }
                    vec2 _1719 = _1335.xy;
                    vec2 _1722 = _1336.xy;
                    vec2 _1725 = abs(_1719 * shadowAreas[_1432].x) + abs(_1722 * shadowAreas[_1432].x);
                    float _1732 = min(1.0, (10.0 * shadowTexel) / max(max(_1725.x, _1725.y), 1.0000000116860974230803549289703e-07));
                    float _1734;
                    _1734 = 0.0;
                    float _1735;
                    for (int _1737 = 0; _1737 < 8; _1734 = _1735, _1737++)
                    {
                        float _1743 = float(_1737);
                        float _1745 = (_1743 + (1.0 - _1660)) * 2.3999631404876708984375;
                        float _1751 = sqrt((_1743 + 0.5) * 0.125);
                        vec2 _1754 = ((vec2(cos(_1745), sin(_1745)) * _1751) * 0.5) * _1732;
                        float _1755 = _1754.x;
                        float _1758 = _1754.y;
                        vec3 _1769 = _1643 + vec3(((_1719 * _1755) * shadowAreas[_1432].x) + ((_1722 * _1758) * shadowAreas[_1432].x), min((_1755 * _1448) + (_1758 * _1450), 0.0));
                        float _1771 = (_1743 + _1660) * 2.3999631404876708984375;
                        vec2 _1778 = (((vec2(cos(_1771), sin(_1771)) * _1751) * _1646) * shadowAreas[_1432].x) * shadowTexel;
                        float _1783;
                        float _1785;
                        _1783 = 1.0;
                        _1785 = 1.0;
                        float _1780 = 0.0;
                        int _1787 = 0;
                        for (; _1787 < (4 + min(softShadows, 0)); )
                        {
                            float _1797 = ((float(_1787) + 0.5) + (0.5 * _1660)) * 0.25;
                            float _1800 = ((_1653 - 1.0) * _1797) * _1797;
                            float _1781 = 1.0 + _1800;
                            vec2 _1801 = _1778 * _1781;
                            float _1803 = ((-1.0) - _1800) * shadowTexelDepth;
                            float _1804 = _1801.x;
                            vec2 _1810 = _1632 + _1769.xy;
                            float _1784 = textureLod(shadowMap, vec3((_1810 + vec3(_1804, _1801.y, _1803).xy) * shadowSpace, _1769.z + min(_1803, 0.0)), 0.0);
                            float _1819 = (-_1780) * shadowTexelDepth;
                            _1780 = _1781;
                            _1783 = _1784;
                            _1785 *= (1.0 - clamp(_1784 - textureLod(shadowMap, vec3((_1810 + vec3(_1804, _1801.y, _1819).xy) * shadowSpace, _1769.z + min(_1819, 0.0)), 0.0), 0.0, 1.0));
                            _1787++;
                            continue;
                        }
                        _1735 = _1734 + (_1785 * _1783);
                    }
                    _1835 = _1734 * 0.125;
                    break;
                } while(false);
                _1836 = _1835;
            }
            else
            {
                vec3 _1502 = vec3(_1335.xy * shadowAreas[_1432].x, _1448);
                vec3 _1507 = vec3(_1336.xy * shadowAreas[_1432].x, _1450);
                float _1517 = shadowTexel * 0.75;
                vec2 _1520 = vec3(((_1357 * shadowAreas[_1432].x) + vec2(0.5)) + shadowAreas[_1432].yz, _1334.z).xy + (_1481 * shadowTexel);
                float _1521 = _1334.z - ((shadowTexelDepth / shadowAreas[_1432].x) * (1.0 + (2.5 * _1466)));
                vec2 _1529 = abs(_1502.xy) + abs(_1507.xy);
                float _1533 = max(max(_1529.x, _1529.y), 1.0000000116860974230803549289703e-07);
                float _1536 = min(1.0, (10.0 * shadowTexel) / _1533);
                float _1537 = 0.560000002384185791015625 * _1536;
                vec3 _1538 = _1502 * _1537;
                float _1539 = 0.189999997615814208984375 * _1536;
                vec3 _1540 = _1502 * _1539;
                vec3 _1541 = _1507 * _1537;
                vec3 _1542 = _1507 * _1539;
                float _1544 = shadowTexel * (-0.75);
                vec3 _1546 = (_1540 + _1541) + vec3(_1544, _1544, 0.0);
                vec2 _1550 = vec2(float(_1432 - 2 * (_1432 / 2)), float(_1432 / 2)) + vec3(_1520, _1521).xy;
                vec3 _1563 = (_1538 - _1542) + vec3(_1517, _1544, 0.0);
                vec3 _1577 = (_1542 - _1538) + vec3(_1544, _1517, 0.0);
                vec3 _1591 = (vec3(_1517, _1517, 0.0) - _1540) - _1541;
                float _1604 = 2.5 * shadowTexel;
                _1836 = clamp(((((((textureLod(shadowMap, vec3((_1550 + _1546.xy) * shadowSpace, _1521 + min(_1546.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1550 + _1563.xy) * shadowSpace, _1521 + min(_1563.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1550 + _1577.xy) * shadowSpace, _1521 + min(_1577.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1550 + _1591.xy) * shadowSpace, _1521 + min(_1591.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1604 / clamp(1.5 * _1533, shadowTexel * 0.3125, _1604), shadowSharpness)) + 0.5, 0.0, 1.0);
            }
            float _1840 = clamp(((_1431 - _1353) + 0.119999997317790985107421875) * 8.3333339691162109375, 0.0, 1.0);
            float _1981;
            if (_1840 > 0.0)
            {
                int _1844 = _1432 + 1;
                float _1979;
                if (_1844 < shadowCount)
                {
                    vec3 _1865 = vec3(_1335.xy * shadowAreas[_1844].x, _1448);
                    vec3 _1870 = vec3(_1336.xy * shadowAreas[_1844].x, _1450);
                    float _1880 = shadowTexel * 0.75;
                    vec2 _1883 = vec3(((_1357 * shadowAreas[_1844].x) + vec2(0.5)) + shadowAreas[_1844].yz, _1334.z).xy + (_1481 * shadowTexel);
                    float _1884 = _1334.z - ((shadowTexelDepth / shadowAreas[_1844].x) * (1.0 + (2.5 * _1466)));
                    vec2 _1892 = abs(_1865.xy) + abs(_1870.xy);
                    float _1896 = max(max(_1892.x, _1892.y), 1.0000000116860974230803549289703e-07);
                    float _1899 = min(1.0, (10.0 * shadowTexel) / _1896);
                    float _1900 = 0.560000002384185791015625 * _1899;
                    vec3 _1901 = _1865 * _1900;
                    float _1902 = 0.189999997615814208984375 * _1899;
                    vec3 _1903 = _1865 * _1902;
                    vec3 _1904 = _1870 * _1900;
                    vec3 _1905 = _1870 * _1902;
                    float _1907 = shadowTexel * (-0.75);
                    vec3 _1909 = (_1903 + _1904) + vec3(_1907, _1907, 0.0);
                    vec2 _1913 = vec2(float(_1844 - 2 * (_1844 / 2)), float(_1844 / 2)) + vec3(_1883, _1884).xy;
                    vec3 _1926 = (_1901 - _1905) + vec3(_1880, _1907, 0.0);
                    vec3 _1940 = (_1905 - _1901) + vec3(_1907, _1880, 0.0);
                    vec3 _1954 = (vec3(_1880, _1880, 0.0) - _1903) - _1904;
                    float _1967 = 2.5 * shadowTexel;
                    _1979 = clamp(((((((textureLod(shadowMap, vec3((_1913 + _1909.xy) * shadowSpace, _1884 + min(_1909.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1913 + _1926.xy) * shadowSpace, _1884 + min(_1926.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1913 + _1940.xy) * shadowSpace, _1884 + min(_1940.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1913 + _1954.xy) * shadowSpace, _1884 + min(_1954.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1967 / clamp(1.5 * _1896, shadowTexel * 0.3125, _1967), shadowSharpness)) + 0.5, 0.0, 1.0);
                }
                else
                {
                    _1979 = 1.0;
                }
                _1981 = mix(_1836, _1979, _1840);
            }
            else
            {
                _1981 = _1836;
            }
            _1983 = 1.0 - _1981;
            break;
        } while(false);
        float _1984 = 1.0 - _1983;
        float _2025;
        if (softShadows != 0)
        {
            float _2001 = (0.02999999932944774627685546875 * _425) + 0.0199999995529651641845703125;
            bool _2004 = abs(dFdx(_425)) < _2001;
            float _2009 = float(abs(dFdy(_425)) < _2001);
            float _2020 = 2.0;
            float _2021 = 1.0;
            _2025 = ((_1984 + (float(_2004) * (_1984 + ((((uint(gl_FragCoord.x) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdx(_1984))))) + (_2009 * (_1984 + ((((uint(gl_FragCoord.y) & 1u) == 0u) ? 1.0 : (-1.0)) * dFdy(_1984))))) / ((_2004 ? 2.0 : 1.0) + _2009);
        }
        else
        {
            _2025 = _1984;
        }
        bool _2066;
        if (_560)
        {
            bool _2034;
            if (_1338 != 0)
            {
                _2034 = shadowCount == 0;
            }
            else
            {
                _2034 = true;
            }
            bool _2040;
            if (!_2034)
            {
                _2040 = _1334.z > 1.0;
            }
            else
            {
                _2040 = true;
            }
            bool _2065;
            if (!_2040)
            {
                int _2046 = shadowCount - 1;
                vec2 _2055 = abs(((_1334.xy - vec2(0.5)) * shadowAreas[_2046].x) + shadowAreas[_2046].yz);
                _2065 = (max(_2055.x, _2055.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
            }
            else
            {
                _2065 = true;
            }
            _2066 = _2065;
        }
        else
        {
            _2066 = false;
        }
        float _2188;
        if (_2066)
        {
            float _2072 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _2074;
            _2074 = 1.0;
            float _2075;
            int _2077 = 0;
            for (;;)
            {
                bool _2085;
                if (_2077 < 16)
                {
                    _2085 = _2077 < capsuleCount;
                }
                else
                {
                    _2085 = false;
                }
                if (_2085)
                {
                    vec3 _2090 = capsuleBodies[_2077].xyz - pass_TEXCOORD0;
                    vec3 _2094 = _2090 - (_1319 * clamp(dot(_2090, _1319), 0.0, 10000.0));
                    if (dot(_2094, _2094) > (capsuleParts[_2077].z * capsuleParts[_2077].z))
                    {
                        _2075 = _2074;
                        int _2078 = _2077 + 1;
                        _2074 = _2075;
                        _2077 = _2078;
                        continue;
                    }
                    int _2104 = int(capsuleParts[_2077].x);
                    int _2107 = int(capsuleParts[_2077].y);
                    float _2109;
                    _2109 = _2074;
                    float _2110;
                    int _2112 = _2104;
                    for (;;)
                    {
                        bool _2121;
                        if (_2112 < (_2104 + _2107))
                        {
                            _2121 = _2112 < 96;
                        }
                        else
                        {
                            _2121 = false;
                        }
                        if (_2121)
                        {
                            float _2186;
                            do
                            {
                                vec3 _2129 = capsuleFrom[_2112].xyz - pass_TEXCOORD0;
                                vec3 _2133 = capsuleTo[_2112].xyz - capsuleFrom[_2112].xyz;
                                float _2135 = max(dot(_2133, _2133), 9.9999999392252902907785028219223e-09);
                                float _2136 = dot(_1319, _2133);
                                float _2138 = dot(_2133, _2129);
                                float _2140 = _2135 - (_2136 * _2136);
                                vec3 _2145 = _2129 + (_2133 * clamp((-_2138) / _2135, 0.0, 1.0));
                                if (dot(_2145, _2145) < ((2.25 * capsuleFrom[_2112].w) * capsuleFrom[_2112].w))
                                {
                                    _2186 = 1.0;
                                    break;
                                }
                                float _2161;
                                if (_2140 > 9.9999999392252902907785028219223e-09)
                                {
                                    _2161 = clamp(((dot(_1319, _2129) * _2135) - (_2136 * _2138)) / _2140, 0.0, 10000.0);
                                }
                                else
                                {
                                    _2161 = 0.0;
                                }
                                vec3 _2167 = _2129 + (_2133 * clamp(((_2136 * _2161) - _2138) / _2135, 0.0, 1.0));
                                float _2169 = clamp(dot(_1319, _2167), 0.0, 10000.0);
                                float _2170 = max(_2169, capsuleFrom[_2112].w);
                                float _2174 = length(_2167 - (_1319 * _2169)) / _2170;
                                float _2175 = capsuleFrom[_2112].w / _2170;
                                _2186 = 1.0 - clamp((min(_2174 + _2175, _2072) - max(_2174 - _2175, -_2072)) / (2.0 * _2072), 0.0, 1.0);
                                break;
                            } while(false);
                            _2110 = _2109 * _2186;
                            _2109 = _2110;
                            _2112++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2075 = _2109;
                    int _2078 = _2077 + 1;
                    _2074 = _2075;
                    _2077 = _2078;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _2188 = _2025 * _2074;
        }
        else
        {
            _2188 = _2025;
        }
        float _2234;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _2234 = 1.0;
                break;
            }
            vec2 _2211 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _2213 = abs(_2211 - vec2(0.5));
            _2234 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _2211, 0.0).x, clamp((0.5 - max(_2213.x, _2213.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        float _2237 = clamp(dot(_401, _1319), 0.0, 1.0);
        vec3 _2239 = normalize(_1319 + _315);
        float _2241 = clamp(dot(_401, _2239), 0.0, 1.0);
        float _2244 = _415 * _415;
        float _2245 = _2244 * _2244;
        float _2249 = (((_2241 * _2245) - _2241) * _2241) + 1.0;
        float _2251 = _2244 / clamp(_2244, 0.0, 1.0);
        float _2257 = 1.0 - _2245;
        _2284 = _1316 + (((sunColor * _2237) * (_417 + ((_419 + ((vec3(_1143) - _419) * pow(1.0 - clamp(dot(_315, _2239), 0.0, 1.0), 5.0))) * min((((_2245 / (_2249 * _2249)) * _2251) * _2251) * (0.5 / max((_2237 * sqrt(((_421 * _421) * _2257) + _2245)) + (_421 * sqrt(((_2237 * _2237) * _2257) + _2245)), 9.9999997473787516355514526367188e-05)), 64.0)))) * (_2188 * _2234));
    }
    else
    {
        _2284 = _1316;
    }
    vec3 _2286;
    _2286 = _2284;
    vec3 _2287;
    int _2289 = 0;
    for (;;)
    {
        bool _2299;
        if (_2289 < 32)
        {
            _2299 = _2289 < lightCount;
        }
        else
        {
            _2299 = false;
        }
        if (_2299)
        {
            int _2311 = int(lightColor[_2289].w);
            int _2312 = _2311 & 3;
            int _2315 = ((_2311 >> 2) & 15) - 1;
            bvec3 _2326 = bvec3((_2311 & 64) != 0);
            vec3 _2327 = vec3(_2326.x ? vec3(0.0).x : _417.x, _2326.y ? vec3(0.0).y : _417.y, _2326.z ? vec3(0.0).z : _417.z);
            vec3 _2798;
            do
            {
                if (_2312 == 2)
                {
                    vec3 _2581;
                    do
                    {
                        vec3 _2335 = lightPlace[_2289].xyz - pass_TEXCOORD0;
                        float _2336 = dot(_2335, lightAim[_2289].xyz);
                        float _2338 = dot(_2335, _2335);
                        bool _2344;
                        if ((-_2336) > 0.0)
                        {
                            _2344 = _2338 > (lightPlace[_2289].w * lightPlace[_2289].w);
                        }
                        else
                        {
                            _2344 = true;
                        }
                        if (_2344)
                        {
                            _2581 = vec3(0.0);
                            break;
                        }
                        vec3 _2351 = normalize(cross(lightAim[_2289].xyz, lightSide[_2289].xyz)) * lightSide[_2289].w;
                        vec3 _2352 = lightPlace[_2289].xyz - lightSide[_2289].xyz;
                        vec3 _2355 = normalize((_2352 - _2351) - pass_TEXCOORD0);
                        vec3 _2356 = lightPlace[_2289].xyz + lightSide[_2289].xyz;
                        vec3 _2359 = normalize((_2356 - _2351) - pass_TEXCOORD0);
                        vec3 _2362 = normalize((_2356 + _2351) - pass_TEXCOORD0);
                        vec3 _2365 = normalize((_2352 + _2351) - pass_TEXCOORD0);
                        float _2367 = dot(_2355, _2359);
                        float _2368 = abs(_2367);
                        float _2376 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2368)) * _2368)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2368) * _2368));
                        float _2387;
                        if (_2367 > 0.0)
                        {
                            _2387 = _2376;
                        }
                        else
                        {
                            _2387 = (0.5 * inversesqrt(max(1.0 - (_2367 * _2367), 1.0000000116860974230803549289703e-07))) - _2376;
                        }
                        float _2390 = dot(_2359, _2362);
                        float _2391 = abs(_2390);
                        float _2399 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2391)) * _2391)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2391) * _2391));
                        float _2410;
                        if (_2390 > 0.0)
                        {
                            _2410 = _2399;
                        }
                        else
                        {
                            _2410 = (0.5 * inversesqrt(max(1.0 - (_2390 * _2390), 1.0000000116860974230803549289703e-07))) - _2399;
                        }
                        float _2414 = dot(_2362, _2365);
                        float _2415 = abs(_2414);
                        float _2423 = (0.8543984889984130859375 + ((0.4965155124664306640625 + (0.01452060043811798095703125 * _2415)) * _2415)) / (3.41759395599365234375 + ((4.1616725921630859375 + _2415) * _2415));
                        float _2434;
                        if (_2414 > 0.0)
                        {
                            _2434 = _2423;
                        }
                        else
                        {
                            _2434 = (0.5 * inversesqrt(max(1.0 - (_2414 * _2414), 1.0000000116860974230803549289703e-07))) - _2423;
                        }
                        float _2438 = dot(_2365, _2355);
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
                        vec3 _2460 = (((cross(_2355, _2359) * _2387) + (cross(_2359, _2362) * _2410)) + (cross(_2362, _2365) * _2434)) + (cross(_2365, _2355) * _2458);
                        vec3 _2467;
                        if (dot(_2460, _2335) < 0.0)
                        {
                            _2467 = -_2460;
                        }
                        else
                        {
                            _2467 = _2460;
                        }
                        float _2468 = length(_2467);
                        float _2476 = _2338 / (lightPlace[_2289].w * lightPlace[_2289].w);
                        float _2479 = clamp(1.0 - (_2476 * _2476), 0.0, 1.0);
                        float _2482 = (4.0 * length(lightSide[_2289].xyz)) * lightSide[_2289].w;
                        float _2489 = dot(_691, lightAim[_2289].xyz);
                        float _2496;
                        if (_2489 < (-0.001000000047497451305389404296875))
                        {
                            _2496 = _2336 / _2489;
                        }
                        else
                        {
                            _2496 = sqrt(_2338);
                        }
                        vec3 _2499 = (pass_TEXCOORD0 + (_691 * _2496)) - lightPlace[_2289].xyz;
                        vec3 _2514 = ((lightPlace[_2289].xyz + (lightSide[_2289].xyz * clamp(dot(_2499, lightSide[_2289].xyz) / max(dot(lightSide[_2289].xyz, lightSide[_2289].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) + (_2351 * clamp(dot(_2499, _2351) / max(dot(_2351, _2351), 9.9999999747524270787835121154785e-07), -1.0, 1.0))) - pass_TEXCOORD0;
                        float _2516 = max(length(_2514), 0.001000000047497451305389404296875);
                        vec3 _2518 = vec3(_2516);
                        vec3 _2526 = _2514 / _2518;
                        float _2533 = clamp(dot(_401, _2526), 0.0, 1.0);
                        vec3 _2535 = normalize(_2526 + _315);
                        float _2537 = clamp(dot(_401, _2535), 0.0, 1.0);
                        float _2540 = _415 * _415;
                        float _2541 = _2540 * _2540;
                        float _2545 = (((_2537 * _2541) - _2537) * _2537) + 1.0;
                        float _2548 = _2540 / clamp(_2540 + clamp((sqrt(_2482) * 0.25) / _2516, 0.0, 1.0), 0.0, 1.0);
                        float _2554 = 1.0 - _2541;
                        vec3 _2579 = (((((_2327 * lightColor[_2289].xyz) * max(((_2468 * _2468) + dot(_401, _2467)) / (_2468 + 1.0), 0.0)) * 3.1415927410125732421875) / vec3(max(_2482, 9.9999997473787516355514526367188e-05))) + ((((lightColor[_2289].xyz * clamp(dot((-_2514) / _2518, lightAim[_2289].xyz), 0.0, 1.0)) / vec3(max(_2516 * _2516, 0.00999999977648258209228515625))) * _2533) * ((_419 + ((vec3(_1143) - _419) * pow(1.0 - clamp(dot(_315, _2535), 0.0, 1.0), 5.0))) * min((((_2541 / (_2545 * _2545)) * _2548) * _2548) * (0.5 / max((_2533 * sqrt(((_421 * _421) * _2554) + _2541)) + (_421 * sqrt(((_2533 * _2533) * _2554) + _2541)), 9.9999997473787516355514526367188e-05)), 64.0)))) * _2479;
                        _2581 = _2579 * _2479;
                        break;
                    } while(false);
                    _2798 = _2581;
                    break;
                }
                vec3 _2582 = lightPlace[_2289].xyz - pass_TEXCOORD0;
                float _2583 = dot(_2582, _2582);
                bool _2584 = _2312 == 3;
                float _2591;
                if (_2584)
                {
                    _2591 = max(length(lightSide[_2289].xyz), 0.001000000047497451305389404296875);
                }
                else
                {
                    _2591 = 0.0;
                }
                float _2592 = lightPlace[_2289].w + _2591;
                if (_2583 > (_2592 * _2592))
                {
                    _2798 = vec3(0.0);
                    break;
                }
                vec3 _2643;
                float _2644;
                vec3 _2645;
                if (_2584)
                {
                    vec3 _2601 = lightSide[_2289].xyz / vec3(_2591);
                    float _2602 = dot(_2582, _2601);
                    float _2609 = max(sqrt(max(_2583 - (_2602 * _2602), 0.0)), max(lightAim[_2289].w, 0.0500000007450580596923828125));
                    vec3 _2613 = lightPlace[_2289].xyz + (_2601 * clamp(-_2602, -_2591, _2591));
                    vec3 _2614 = _2613 - pass_TEXCOORD0;
                    float _2630 = dot(lightSide[_2289].xyz, _691);
                    _2643 = lightPlace[_2289].xyz + (lightSide[_2289].xyz * clamp(((dot(_691, _2582) * _2630) - dot(_2582, lightSide[_2289].xyz)) / max(dot(lightSide[_2289].xyz, lightSide[_2289].xyz) - (_2630 * _2630), 9.9999997473787516355514526367188e-06), -1.0, 1.0));
                    _2644 = ((atan((_2591 + _2602) / _2609) + atan((_2591 - _2602) / _2609)) / ((2.0 * _2591) * _2609)) * max(dot(_2614, _2614), max(lightAim[_2289].w * lightAim[_2289].w, 0.00999999977648258209228515625));
                    _2645 = _2613;
                }
                else
                {
                    _2643 = lightPlace[_2289].xyz;
                    _2644 = 1.0;
                    _2645 = lightPlace[_2289].xyz;
                }
                vec3 _2646 = _2645 - pass_TEXCOORD0;
                float _2647 = dot(_2646, _2646);
                float _2649 = _2647 / (lightPlace[_2289].w * lightPlace[_2289].w);
                float _2652 = clamp(1.0 - (_2649 * _2649), 0.0, 1.0);
                vec3 _2659 = (lightColor[_2289].xyz * ((_2652 * _2652) / max(_2647, max(lightAim[_2289].w * lightAim[_2289].w, 0.00999999977648258209228515625)))) * _2644;
                vec3 _2662 = _2646 * inversesqrt(max(_2647, 9.9999999747524270787835121154785e-07));
                vec3 _2675;
                if (_2312 == 1)
                {
                    float _2672 = clamp((dot(-_2662, lightAim[_2289].xyz) - lightSide[_2289].x) * lightSide[_2289].y, 0.0, 1.0);
                    _2675 = _2659 * (_2672 * _2672);
                }
                else
                {
                    _2675 = _2659;
                }
                bool _2680;
                if (lightAim[_2289].w <= 0.0)
                {
                    _2680 = _2312 != 3;
                }
                else
                {
                    _2680 = false;
                }
                if (_2680)
                {
                    float _2684 = clamp(dot(_401, _2662), 0.0, 1.0);
                    vec3 _2686 = normalize(_2662 + _315);
                    float _2688 = clamp(dot(_401, _2686), 0.0, 1.0);
                    float _2691 = _415 * _415;
                    float _2692 = _2691 * _2691;
                    float _2696 = (((_2688 * _2692) - _2688) * _2688) + 1.0;
                    float _2698 = _2691 / clamp(_2691, 0.0, 1.0);
                    float _2704 = 1.0 - _2692;
                    _2798 = (_2675 * _2684) * (_2327 + ((_419 + ((vec3(_1143) - _419) * pow(1.0 - clamp(dot(_315, _2686), 0.0, 1.0), 5.0))) * min((((_2692 / (_2696 * _2696)) * _2698) * _2698) * (0.5 / max((_2684 * sqrt(((_421 * _421) * _2704) + _2692)) + (_421 * sqrt(((_2684 * _2684) * _2704) + _2692)), 9.9999997473787516355514526367188e-05)), 64.0)));
                    break;
                }
                vec3 _2729 = _2643 - pass_TEXCOORD0;
                vec3 _2732 = (_691 * dot(_2729, _691)) - _2729;
                vec3 _2739 = _2729 + (_2732 * clamp(lightAim[_2289].w * inversesqrt(max(dot(_2732, _2732), 9.9999999392252902907785028219223e-09)), 0.0, 1.0));
                float _2741 = max(length(_2739), 0.001000000047497451305389404296875);
                vec3 _2747 = _2739 / vec3(_2741);
                float _2752 = clamp(dot(_401, _2747), 0.0, 1.0);
                vec3 _2754 = normalize(_2747 + _315);
                float _2756 = clamp(dot(_401, _2754), 0.0, 1.0);
                float _2759 = _415 * _415;
                float _2760 = _2759 * _2759;
                float _2764 = (((_2756 * _2760) - _2756) * _2756) + 1.0;
                float _2767 = _2759 / clamp(_2759 + clamp((lightAim[_2289].w * 0.5) / _2741, 0.0, 1.0), 0.0, 1.0);
                float _2773 = 1.0 - _2760;
                _2798 = ((_2675 * clamp(dot(_401, _2662), 0.0, 1.0)) * _2327) + ((_2675 * _2752) * ((_419 + ((vec3(_1143) - _419) * pow(1.0 - clamp(dot(_315, _2754), 0.0, 1.0), 5.0))) * min((((_2760 / (_2764 * _2764)) * _2767) * _2767) * (0.5 / max((_2752 * sqrt(((_421 * _421) * _2773) + _2760)) + (_421 * sqrt(((_2752 * _2752) * _2773) + _2760)), 9.9999997473787516355514526367188e-05)), 64.0)));
                break;
            } while(false);
            bool _2804;
            if (_2315 >= 0)
            {
                _2804 = any(greaterThan(_2798, vec3(0.0)));
            }
            else
            {
                _2804 = false;
            }
            vec3 _3119;
            if (_2804)
            {
                float _3117;
                do
                {
                    vec3 _2944 = pass_TEXCOORD0 - lightPlace[_2289].xyz;
                    float _2953 = ((2.0 * lightShadowPlace[_2315].w) * length(_2944)) / (lightShadowPlace[_2315].z / lightShadowTexel);
                    vec3 _2963 = _2944 + ((_401 * _2953) * (1.2000000476837158203125 + (2.0 * (1.0 - clamp(dot(_401, -normalize(_2944)), 0.0, 1.0)))));
                    bool _2969;
                    if (_2312 != 0)
                    {
                        _2969 = _2312 == 3;
                    }
                    else
                    {
                        _2969 = true;
                    }
                    vec3 _3047;
                    vec2 _3048;
                    if (_2969)
                    {
                        int _3038;
                        vec3 _3039;
                        do
                        {
                            vec3 _2987 = abs(_2963);
                            float _2988 = _2987.x;
                            float _2989 = _2987.y;
                            bool _2995;
                            if (_2988 >= _2989)
                            {
                                _2995 = _2988 >= _2987.z;
                            }
                            else
                            {
                                _2995 = false;
                            }
                            if (_2995)
                            {
                                bool _2999 = _2963.x > 0.0;
                                float _3007;
                                if (_2999)
                                {
                                    _3007 = _2963.z;
                                }
                                else
                                {
                                    _3007 = -_2963.z;
                                }
                                _3038 = _2999 ? 0 : 1;
                                _3039 = vec3(_3007, _2963.y, _2988);
                                break;
                            }
                            float _3010 = _2987.z;
                            if (_2989 >= _3010)
                            {
                                bool _3015 = _2963.y > 0.0;
                                float _3023;
                                if (_3015)
                                {
                                    _3023 = _2963.x;
                                }
                                else
                                {
                                    _3023 = -_2963.x;
                                }
                                _3038 = _3015 ? 2 : 3;
                                _3039 = vec3(_3023, _2963.z, _2989);
                                break;
                            }
                            bool _3027 = _2963.z > 0.0;
                            float _3035;
                            if (_3027)
                            {
                                _3035 = -_2963.x;
                            }
                            else
                            {
                                _3035 = _2963.x;
                            }
                            _3038 = _3027 ? 4 : 5;
                            _3039 = vec3(_3035, _2963.y, _3010);
                            break;
                        } while(false);
                        _3047 = _3039;
                        _3048 = lightShadowPlace[_2315].xy + (vec2(float(_3038 - 3 * (_3038 / 3)), float(_3038 / 3)) * lightShadowPlace[_2315].z);
                    }
                    else
                    {
                        bvec3 _2976 = bvec3(abs(lightAim[_2289].y) > 0.9900000095367431640625);
                        vec3 _2979 = normalize(cross(lightAim[_2289].xyz, vec3(_2976.x ? vec3(0.0, 0.0, 1.0).x : vec3(0.0, 1.0, 0.0).x, _2976.y ? vec3(0.0, 0.0, 1.0).y : vec3(0.0, 1.0, 0.0).y, _2976.z ? vec3(0.0, 0.0, 1.0).z : vec3(0.0, 1.0, 0.0).z)));
                        _3047 = vec3(dot(_2963, _2979), dot(_2963, cross(_2979, lightAim[_2289].xyz)), dot(_2963, lightAim[_2289].xyz));
                        _3048 = lightShadowPlace[_2315].xy;
                    }
                    if (_3047.z <= 0.0500000007450580596923828125)
                    {
                        _3117 = 1.0;
                        break;
                    }
                    vec2 _3058 = ((_3047.xy / vec2(_3047.z * lightShadowPlace[_2315].w)) * 0.5) + vec2(0.5);
                    bool _3066;
                    if (!any(lessThan(_3058, vec2(0.0))))
                    {
                        _3066 = any(greaterThan(_3058, vec2(1.0)));
                    }
                    else
                    {
                        _3066 = true;
                    }
                    if (_3066)
                    {
                        _3117 = 1.0;
                        break;
                    }
                    float _3076 = (lightPlace[_2289].w / (lightPlace[_2289].w - 0.0500000007450580596923828125)) * (1.0 - (0.0500000007450580596923828125 / max(_3047.z - (_2953 * 1.5), 0.0500000007450580596923828125)));
                    vec2 _3077 = vec2(lightShadowTexel);
                    vec2 _3078 = _3048 + _3077;
                    vec2 _3081 = (_3048 + vec2(lightShadowPlace[_2315].z)) - _3077;
                    vec2 _3083 = _3048 + (_3058 * lightShadowPlace[_2315].z);
                    float _3084 = lightShadowTexel * 1.7000000476837158203125;
                    float _3092;
                    _3092 = textureLod(lightShadowMap, vec3(clamp(_3083, _3078, _3081), _3076), 0.0) * 1.5;
                    for (int _3095 = 0; _3095 < 8; )
                    {
                        float _3101 = (float(_3095) * 0.785398185253143310546875) + 0.20000000298023223876953125;
                        _3092 += textureLod(lightShadowMap, vec3(clamp(_3083 + ((vec2(cos(_3101), sin(_3101)) * (((_3095 - 2 * (_3095 / 2)) == 0) ? 1.0 : 0.599999964237213134765625)) * _3084), _3078, _3081), _3076), 0.0);
                        _3095++;
                        continue;
                    }
                    _3117 = _3092 * 0.10526315867900848388671875;
                    break;
                } while(false);
                _3119 = _2798 * _3117;
            }
            else
            {
                bool _2813;
                if ((_2311 >= 128) ? _560 : false)
                {
                    _2813 = any(greaterThan(_2798, vec3(0.0)));
                }
                else
                {
                    _2813 = false;
                }
                vec3 _2939;
                if (_2813)
                {
                    vec3 _2816 = lightPlace[_2289].xyz - pass_TEXCOORD0;
                    float _2818 = max(length(_2816), 0.001000000047497451305389404296875);
                    vec3 _2820 = _2816 / vec3(_2818);
                    float _2823 = max(max(lightAim[_2289].w, 0.0199999995529651641845703125) / _2818, 0.00200000009499490261077880859375);
                    float _2825;
                    _2825 = 1.0;
                    float _2826;
                    int _2828 = 0;
                    for (;;)
                    {
                        bool _2836;
                        if (_2828 < 16)
                        {
                            _2836 = _2828 < capsuleCount;
                        }
                        else
                        {
                            _2836 = false;
                        }
                        if (_2836)
                        {
                            vec3 _2841 = capsuleBodies[_2828].xyz - pass_TEXCOORD0;
                            vec3 _2845 = _2841 - (_2820 * clamp(dot(_2841, _2820), 0.0, _2818));
                            if (dot(_2845, _2845) > (capsuleParts[_2828].z * capsuleParts[_2828].z))
                            {
                                _2826 = _2825;
                                int _2829 = _2828 + 1;
                                _2825 = _2826;
                                _2828 = _2829;
                                continue;
                            }
                            int _2855 = int(capsuleParts[_2828].x);
                            int _2858 = int(capsuleParts[_2828].y);
                            float _2860;
                            _2860 = _2825;
                            float _2861;
                            int _2863 = _2855;
                            for (;;)
                            {
                                bool _2872;
                                if (_2863 < (_2855 + _2858))
                                {
                                    _2872 = _2863 < 96;
                                }
                                else
                                {
                                    _2872 = false;
                                }
                                if (_2872)
                                {
                                    float _2937;
                                    do
                                    {
                                        vec3 _2880 = capsuleFrom[_2863].xyz - pass_TEXCOORD0;
                                        vec3 _2884 = capsuleTo[_2863].xyz - capsuleFrom[_2863].xyz;
                                        float _2886 = max(dot(_2884, _2884), 9.9999999392252902907785028219223e-09);
                                        float _2887 = dot(_2820, _2884);
                                        float _2889 = dot(_2884, _2880);
                                        float _2891 = _2886 - (_2887 * _2887);
                                        vec3 _2896 = _2880 + (_2884 * clamp((-_2889) / _2886, 0.0, 1.0));
                                        if (dot(_2896, _2896) < ((2.25 * capsuleFrom[_2863].w) * capsuleFrom[_2863].w))
                                        {
                                            _2937 = 1.0;
                                            break;
                                        }
                                        float _2912;
                                        if (_2891 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _2912 = clamp(((dot(_2820, _2880) * _2886) - (_2887 * _2889)) / _2891, 0.0, _2818);
                                        }
                                        else
                                        {
                                            _2912 = 0.0;
                                        }
                                        vec3 _2918 = _2880 + (_2884 * clamp(((_2887 * _2912) - _2889) / _2886, 0.0, 1.0));
                                        float _2920 = clamp(dot(_2820, _2918), 0.0, _2818);
                                        float _2921 = max(_2920, capsuleFrom[_2863].w);
                                        float _2925 = length(_2918 - (_2820 * _2920)) / _2921;
                                        float _2926 = capsuleFrom[_2863].w / _2921;
                                        _2937 = 1.0 - clamp((min(_2925 + _2926, _2823) - max(_2925 - _2926, -_2823)) / (2.0 * _2823), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _2861 = _2860 * _2937;
                                    _2860 = _2861;
                                    _2863++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _2826 = _2860;
                            int _2829 = _2828 + 1;
                            _2825 = _2826;
                            _2828 = _2829;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _2939 = _2798 * _2825;
                }
                else
                {
                    _2939 = _2798;
                }
                _3119 = _2939;
            }
            _2287 = _2286 + _3119;
            _2286 = _2287;
            _2289++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _3138;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _3131 = texture(texture5, pass_TEXCOORD1).xyz;
        _3138 = surfaceGlow.xyz * (_3131 * ((_3131 * ((_3131 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _3138 = surfaceGlow.xyz;
    }
    vec3 _3142 = (_2286 + _3138) * exposure;
    vec3 _3214;
    do
    {
        if (airHides.y <= 0.0)
        {
            _3214 = _3142;
            break;
        }
        float _3151 = max(length(_422), 0.001000000047497451305389404296875);
        float _3153 = dot(_422, sunDirection) / _3151;
        float _3156 = airAhead * airAhead;
        float _3162 = inversesqrt(max((1.0 + _3156) - ((2.0 * airAhead) * _3153), 9.9999997473787516355514526367188e-05));
        float _3191 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _3194 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _3195 = _3194 - _3191;
        float _3209;
        if (abs(_3195) > 0.001000000047497451305389404296875)
        {
            _3209 = (exp(-_3191) - exp(-_3194)) / _3195;
        }
        else
        {
            _3209 = exp(-_3191);
        }
        _3214 = mix(((airEven * (1.0 + (_3153 * _3153))) + (airForward * ((((1.0 - _3156) * _3162) * _3162) * _3162))) + airAround, _3142, exp((-airHides) * (_3151 * _3209)));
        break;
    } while(false);
    vec3 _3252;
    if (isUnbounded != 0)
    {
        _3252 = _3214;
    }
    else
    {
        vec3 _3251;
        do
        {
            float _3227 = max(_3214.x, max(_3214.y, _3214.z));
            if (_3227 < 0.7599999904632568359375)
            {
                _3251 = _3214;
                break;
            }
            float _3233 = 1.0 - (0.0576000027358531951904296875 / (_3227 + (-0.519999980926513671875)));
            _3251 = mix(mix(vec3(_3233), (_3214 * _3233) / vec3(_3227), vec3(1.0 / ((0.1500000059604644775390625 * (_3227 - _3233)) + 1.0))), mix(_3214, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_3214, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _3214)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _3252 = _3251;
    }
    bool _3257;
    vec3 _3275;
    do
    {
        _3257 = mistAhead.w <= 0.0;
        if (_3257)
        {
            _3275 = viewPos;
            break;
        }
        vec3 _3262 = pass_TEXCOORD0 - mistEye;
        _3275 = mistEye + (_3262 * min(1.0 / max(dot(_3262, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _3347;
    do
    {
        if (fogThickness <= 0.0)
        {
            _3347 = _3252;
            break;
        }
        vec3 _3283 = pass_TEXCOORD0 - _3275;
        float _3288 = sqrt(dot(_3283, _3283) * dot(sunDirection.xz, sunDirection.xz));
        float _3297;
        if (_3288 > 9.9999997473787516355514526367188e-05)
        {
            _3297 = clamp(dot(_3283.xz, sunDirection.xz) / _3288, 0.0, 1.0);
        }
        else
        {
            _3297 = 0.0;
        }
        float _3324 = max((_3275.y - fogFloor) * fogThinning, -4.0);
        float _3327 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _3328 = _3327 - _3324;
        float _3342;
        if (abs(_3328) > 0.001000000047497451305389404296875)
        {
            _3342 = (exp(-_3324) - exp(-_3327)) / _3328;
        }
        else
        {
            _3342 = exp(-_3324);
        }
        _3347 = mix(mix(fogColor, fogSunColor, vec3(_3297)) + (fogGlow * pow(clamp(dot(normalize(_3283), sunDirection), 0.0, 1.0), 12.0)), _3252, vec3(exp(((-fogThickness) * length(_3283)) * _3342)));
        break;
    } while(false);
    vec3 _3481;
    do
    {
        if (_3257)
        {
            _3481 = _3347;
            break;
        }
        vec3 _3354 = pass_TEXCOORD0 - mistEye;
        float _3358 = dot(_3354, mistAhead.xyz);
        vec2 _3372 = vec2(0.5) + ((vec2(dot(_3354, mistAcross.xyz), dot(_3354, mistUpward.xyz)) * 0.5) / vec2(max(_3358, 9.9999997473787516355514526367188e-05)));
        float _3380 = sqrt(clamp(_3358 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _3383 = floor(_3380 + (-0.5));
        float _3384 = (_3380 - 1.0) - _3383;
        float _3385 = _3383 - 1.0;
        vec4 _3410;
        do
        {
            if (_3385 < 0.0)
            {
                _3410 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3400 = mistTile.xy * 0.5;
            _3410 = textureLod(mistMap, (vec2(_3385 - mistTile.z * trunc(_3385 / mistTile.z), floor(_3385 / mistTile.z)) + clamp(_3372, _3400, vec2(1.0) - _3400)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3411 = 0.5 - _3384;
        float _3417 = min(_3383 + 1.0, mistUpward.w - 1.0);
        vec4 _3442;
        do
        {
            if (_3417 < 0.0)
            {
                _3442 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3432 = mistTile.xy * 0.5;
            _3442 = textureLod(mistMap, (vec2(_3417 - mistTile.z * trunc(_3417 / mistTile.z), floor(_3417 / mistTile.z)) + clamp(_3372, _3432, vec2(1.0) - _3432)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _3443 = 0.5 + _3384;
        vec4 _3471;
        do
        {
            if (_3383 < 0.0)
            {
                _3471 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _3461 = mistTile.xy * 0.5;
            _3471 = textureLod(mistMap, (vec2(_3383 - mistTile.z * trunc(_3383 / mistTile.z), floor(_3383 / mistTile.z)) + clamp(_3372, _3461, vec2(1.0) - _3461)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _3476 = ((_3410 * ((0.5 * _3411) * _3411)) + (_3471 * (0.75 - (_3384 * _3384)))) + (_3442 * ((0.5 * _3443) * _3443));
        _3481 = (_3347 * _3476.w) + _3476.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_3481, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _295);
}
