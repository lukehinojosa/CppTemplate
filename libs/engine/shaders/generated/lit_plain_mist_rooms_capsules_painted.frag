// Made from lit_plain_mist_rooms_capsules_painted.frag.hlsl by tools/build_shaders.py; edit that file instead. 6cb59ae1d09f1486
vec3 _245;

uniform vec4 colDiffuse;
uniform vec4 surfaceNumbers;
uniform vec4 surfaceGlow;
uniform vec4 paintLayers[5];
uniform vec4 paintLook;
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
uniform sampler2D texture2;
uniform sampler2D texture3;
uniform sampler2D texture4;
uniform sampler2D bakedMap;
uniform sampler2D reflectionMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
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
    vec3 _265 = normalize(pass_TEXCOORD3);
    vec3 _266 = dFdx(pass_TEXCOORD0);
    vec3 _267 = dFdy(pass_TEXCOORD0);
    vec2 _271 = pass_TEXCOORD0.xz * paintLook.x;
    vec2 _273 = _266.xz * paintLook.x;
    vec2 _275 = _267.xz * paintLook.x;
    float _276 = _265.x;
    float _278 = _265.z;
    bool _280 = abs(_276) > abs(_278);
    vec2 _286;
    if (_280)
    {
        _286 = pass_TEXCOORD0.zy;
    }
    else
    {
        _286 = pass_TEXCOORD0.xy;
    }
    vec2 _287 = _286 * paintLook.x;
    vec2 _293;
    if (_280)
    {
        _293 = _266.zy;
    }
    else
    {
        _293 = _266.xy;
    }
    vec2 _294 = _293 * paintLook.x;
    vec2 _300;
    if (_280)
    {
        _300 = _267.zy;
    }
    else
    {
        _300 = _267.xy;
    }
    vec2 _301 = _300 * paintLook.x;
    float _302 = _265.y;
    float _303 = smoothstep(0.550000011920928955078125, 0.7200000286102294921875, _302);
    float _304 = 1.0 - _303;
    float _305 = _271.x;
    float _307 = _271.y;
    vec2 _314 = vec2((_305 * 0.800000011920928955078125) - (_307 * 0.60000002384185791015625), (_305 * 0.60000002384185791015625) + (_307 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _315 = _273.x;
    float _317 = _273.y;
    vec2 _324 = vec2((_315 * 0.800000011920928955078125) - (_317 * 0.60000002384185791015625), (_315 * 0.60000002384185791015625) + (_317 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _325 = _275.x;
    float _327 = _275.y;
    vec2 _334 = vec2((_325 * 0.800000011920928955078125) - (_327 * 0.60000002384185791015625), (_325 * 0.60000002384185791015625) + (_327 * 0.800000011920928955078125)) * 0.1369999945163726806640625;
    float _256[5];
    _256[1] = clamp(pass_TEXCOORD1.x, 0.0, 1.0);
    _256[2] = clamp(pass_TEXCOORD1.y, 0.0, 1.0);
    _256[3] = clamp(pass_TEXCOORD5.x, 0.0, 1.0);
    _256[4] = clamp(pass_TEXCOORD5.y, 0.0, 1.0);
    _256[0] = clamp((((1.0 - _256[1]) - _256[2]) - _256[3]) - _256[4], 0.0, 1.0);
    float _362;
    _362 = 0.0;
    vec4 _257[5];
    vec3 _258[5];
    float _363;
    for (int _365 = 0; _365 < 5; _362 = _363, _365++)
    {
        _257[_365] = vec4(0.0);
        _258[_365] = vec3(0.0);
        if (_256[_365] > 0.0040000001899898052215576171875)
        {
            vec4 _416;
            if (_304 < 1.0)
            {
                vec4 _415;
                do
                {
                    if (_365 == 0)
                    {
                        _415 = textureGrad(texture0, _271, _273, _275);
                        break;
                    }
                    if (_365 == 1)
                    {
                        _415 = textureGrad(texture1, _271, _273, _275);
                        break;
                    }
                    if (_365 == 2)
                    {
                        _415 = textureGrad(texture2, _271, _273, _275);
                        break;
                    }
                    if (_365 == 3)
                    {
                        _415 = textureGrad(texture3, _271, _273, _275);
                        break;
                    }
                    _415 = textureGrad(texture4, _271, _273, _275);
                    break;
                } while(false);
                _416 = _415;
            }
            else
            {
                _416 = vec4(0.0);
            }
            vec4 _456;
            if (_304 > 0.0)
            {
                vec4 _455;
                do
                {
                    if (_365 == 0)
                    {
                        _455 = textureGrad(texture0, _287, _294, _301);
                        break;
                    }
                    if (_365 == 1)
                    {
                        _455 = textureGrad(texture1, _287, _294, _301);
                        break;
                    }
                    if (_365 == 2)
                    {
                        _455 = textureGrad(texture2, _287, _294, _301);
                        break;
                    }
                    if (_365 == 3)
                    {
                        _455 = textureGrad(texture3, _287, _294, _301);
                        break;
                    }
                    _455 = textureGrad(texture4, _287, _294, _301);
                    break;
                } while(false);
                _456 = _455;
            }
            else
            {
                _456 = vec4(0.0);
            }
            _257[_365] = mix(_416, _456, vec4(_304));
            vec4 _493;
            do
            {
                if (_365 == 0)
                {
                    _493 = textureGrad(texture0, _314, _324, _334);
                    break;
                }
                if (_365 == 1)
                {
                    _493 = textureGrad(texture1, _314, _324, _334);
                    break;
                }
                if (_365 == 2)
                {
                    _493 = textureGrad(texture2, _314, _324, _334);
                    break;
                }
                if (_365 == 3)
                {
                    _493 = textureGrad(texture3, _314, _324, _334);
                    break;
                }
                _493 = textureGrad(texture4, _314, _324, _334);
                break;
            } while(false);
            _257[_365].z *= (0.699999988079071044921875 + (0.60000002384185791015625 * _493.z));
            vec2 _504 = ((_416.xy * 2.0) - vec2(1.0)) * (_303 * 2.0);
            vec2 _509 = ((_456.xy * 2.0) - vec2(1.0)) * (_304 * 2.0);
            vec3 _522;
            if (_280)
            {
                _522 = vec3(0.0, _509.yx);
            }
            else
            {
                _522 = vec3(_509, 0.0);
            }
            _258[_365] = vec3(_504.x, 0.0, _504.y) + _522;
            _363 = max(_362, _257[_365].w + (_256[_365] * 1.60000002384185791015625));
        }
        else
        {
            _363 = _362;
        }
    }
    vec2 _531;
    vec3 _534;
    vec3 _536;
    float _538;
    _531 = vec2(0.0);
    _534 = vec3(0.0);
    _536 = vec3(0.0);
    _538 = 0.0;
    vec2 _532;
    vec3 _535;
    vec3 _537;
    float _539;
    for (int _540 = 0; _540 < 5; _531 = _532, _534 = _535, _536 = _537, _538 = _539, _540++)
    {
        float _559;
        if (_256[_540] > 0.0040000001899898052215576171875)
        {
            _559 = max(((_257[_540].w + (_256[_540] * 1.60000002384185791015625)) - _362) + 0.2199999988079071044921875, 0.0);
        }
        else
        {
            _559 = 0.0;
        }
        _535 = _534 + (paintLayers[_540].xyz * ((_257[_540].z * 2.0) * _559));
        _537 = _536 + (_258[_540] * _559);
        _532 = _531 + (vec2(paintLayers[_540].w, _257[_540].w) * _559);
        _539 = _538 + _559;
    }
    float _577 = max(_538, 9.9999997473787516355514526367188e-05);
    float _580 = clamp(pass_TEXCOORD2.w, 0.0, 1.0);
    vec3 _581 = vec3(_577);
    float _583 = 1.0 - _580;
    vec3 _586 = normalize(_265 - ((_536 / _581) * _583));
    float _604;
    if (_256[0] > 0.0040000001899898052215576171875)
    {
        _604 = 0.5 + _257[0].z;
    }
    else
    {
        _604 = 1.0;
    }
    vec3 _606;
    _606 = vec3(0.0);
    for (int _609 = 0; _609 < 5; )
    {
        _606 += (max((pow(max(paintLayers[_609].xyz, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)) * _256[_609]);
        _609++;
        continue;
    }
    vec3 _634 = clamp((pass_TEXCOORD2.xyz - (_606 * _583)) / vec3(max(_580, 0.0500000007450580596923828125)), vec3(0.0), vec3(1.0)) * paintLook.y;
    vec3 _642 = mix(_534 / _581, (_634 * ((_634 * ((_634 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125))) * _604, vec3(_580));
    vec3 _648 = normalize(viewPos - pass_TEXCOORD0);
    float _661;
    if ((surfaceMaps & 1) != 0)
    {
        _661 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _661 = surfaceNumbers.x;
    }
    float _662 = clamp(mix(_531.x / _577, 1.0, _580), 0.07999999821186065673828125, 1.0);
    vec3 _663 = dFdx(_586);
    vec3 _664 = dFdy(_586);
    float _669 = _662 * _662;
    float _675 = sqrt(sqrt(clamp((_669 * _669) + min(0.25 * (dot(_663, _663) + dot(_664, _664)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _677 = _642 * (1.0 - _661);
    vec3 _685 = mix(vec3(0.039999999105930328369140625 * (1.0 - surfaceDullness)), _642, vec3(_661)) * _583;
    vec3 _690 = normalize(sunDirection);
    float _691 = _675 * _675;
    float _692 = max(_691, 0.02999999932944774627685546875);
    vec3 _693 = _586 * _586;
    float _699 = _693.x;
    float _706 = _693.y;
    float _714 = _693.z;
    vec3 _717 = (((ambientCube[int(_586.x < 0.0)] * _699) + (ambientCube[(_586.y < 0.0) ? 3 : 2] * _706)) + (ambientCube[(_586.z < 0.0) ? 5 : 4] * _714)).xyz;
    float _762;
    vec3 _763;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _726 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _731 = _265 * _265;
        vec3 _756 = ((_726 * _726) * bakedRange) * clamp(_717 / max((((ambientCube[int(_276 < 0.0)] * _731.x) + (ambientCube[(_302 < 0.0) ? 3 : 2] * _731.y)) + (ambientCube[(_278 < 0.0) ? 5 : 4] * _731.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _762 = clamp(dot(_756, vec3(0.333000004291534423828125)) / max(dot(_717, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _763 = _756;
    }
    else
    {
        _762 = 1.0;
        _763 = _717;
    }
    vec3 _772 = -_586;
    vec3 _793 = (((ambientCube[int(_772.x < 0.0)] * _699) + (ambientCube[(_772.y < 0.0) ? 3 : 2] * _706)) + (ambientCube[(_772.z < 0.0) ? 5 : 4] * _714)).xyz;
    vec3 _800 = reflect(-_648, _586);
    vec4 _802 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _675) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _803 = _802.x;
    vec2 _813 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_803 * _803, exp2((-9.27999973297119140625) * max(dot(_586, _648), 0.001000000047497451305389404296875))) * _803) + _802.y)) + _802.zw;
    float _824;
    _824 = 0.0;
    float _825;
    int _827 = 0;
    for (;;)
    {
        bool _837;
        if (_827 < 16)
        {
            _837 = _827 < capsuleCount;
        }
        else
        {
            _837 = false;
        }
        if (_837)
        {
            vec3 _842 = capsuleBodies[_827].xyz - pass_TEXCOORD0;
            if (dot(_842, _842) > (capsuleBodies[_827].w * capsuleBodies[_827].w))
            {
                _825 = _824;
                int _828 = _827 + 1;
                _824 = _825;
                _827 = _828;
                continue;
            }
            int _852 = int(capsuleParts[_827].x);
            int _855 = int(capsuleParts[_827].y);
            float _857;
            _857 = _824;
            float _858;
            int _860 = _852;
            for (;;)
            {
                bool _869;
                if (_860 < (_852 + _855))
                {
                    _869 = _860 < 96;
                }
                else
                {
                    _869 = false;
                }
                if (_869)
                {
                    vec3 _879 = ((capsuleFrom[_860].xyz + capsuleTo[_860].xyz) * 0.5) - pass_TEXCOORD0;
                    if (dot(_879, _879) < (capsuleTo[_860].w * capsuleTo[_860].w))
                    {
                        vec3 _888 = capsuleFrom[_860].xyz - pass_TEXCOORD0;
                        vec3 _889 = capsuleTo[_860].xyz - pass_TEXCOORD0;
                        vec3 _890 = _889 - _888;
                        float _892 = max(dot(_890, _890), 9.9999999392252902907785028219223e-09);
                        float _895 = (-dot(_888, _890)) / _892;
                        vec3 _898 = _888 + (_890 * clamp(_895, 0.0, 1.0));
                        float _900 = max(length(_898), capsuleFrom[_860].w);
                        float _905 = inversesqrt(_892);
                        vec3 _906 = _890 * _905;
                        float _908 = max(length(_888), capsuleFrom[_860].w);
                        float _910 = max(length(_889), capsuleFrom[_860].w);
                        float _936 = capsuleTo[_860].w - ((0.5 * _892) * _905);
                        _858 = _857 + ((clamp((((dot(_586, _888) / _908) + (dot(_586, _889) / _910)) + ((2.0 * dot(_586, _898)) / _900)) * 0.25, 0.0, 1.0) * clamp(2.0 - (((2.0 * _900) * _900) / max(_936 * _936, 9.9999999747524270787835121154785e-07)), 0.0, 1.0)) * (((capsuleFrom[_860].w * capsuleFrom[_860].w) / (_900 * _900)) + (((0.6366198062896728515625 * capsuleFrom[_860].w) / max(length(_888 + (_890 * _895)), capsuleFrom[_860].w)) * abs((dot(_889, _906) / _910) - (dot(_888, _906) / _908)))));
                    }
                    else
                    {
                        _858 = _857;
                    }
                    _857 = _858;
                    _860++;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _825 = _857;
            int _828 = _827 + 1;
            _824 = _825;
            _827 = _828;
            continue;
        }
        else
        {
            break;
        }
    }
    float _950 = mix(0.550000011920928955078125 + (0.449999988079071044921875 * smoothstep(0.0, 0.60000002384185791015625, _531.y / _577)), 1.0, _580) * exp(-_824);
    vec3 _1149;
    do
    {
        vec3 _1096;
        bool _1097;
        int _955 = 0;
        for (;;)
        {
            bool _966;
            if (_955 < 4)
            {
                _966 = _955 < roomCount;
            }
            else
            {
                _966 = false;
            }
            if (_966)
            {
                bool _982;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_955].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _982 = all(lessThan(pass_TEXCOORD0, roomHigh[_955].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _982 = false;
                }
                if (_982)
                {
                    float _989 = _800.x;
                    float _996;
                    if (_989 < 0.0)
                    {
                        _996 = min(_989, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _996 = max(_989, 9.9999997473787516355514526367188e-06);
                    }
                    float _997 = _800.y;
                    float _1004;
                    if (_997 < 0.0)
                    {
                        _1004 = min(_997, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1004 = max(_997, 9.9999997473787516355514526367188e-06);
                    }
                    float _1005 = _800.z;
                    float _1012;
                    if (_1005 < 0.0)
                    {
                        _1012 = min(_1005, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _1012 = max(_1005, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _1013 = vec3(_996, _1004, _1012);
                    vec3 _1021 = max((roomLow[_955].xyz - pass_TEXCOORD0) / _1013, (roomHigh[_955].xyz - pass_TEXCOORD0) / _1013);
                    vec3 _1034 = normalize((pass_TEXCOORD0 + (_1013 * max(min(_1021.x, min(_1021.y, _1021.z)), 0.0))) - roomPlace[_955].xyz);
                    float _1038 = exp2(-floor((clamp((_675 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _1044 = reflectionSize * _1038;
                    vec3 _1054 = _1034 / vec3((abs(_1034.x) + abs(_1034.y)) + abs(_1034.z));
                    vec2 _1072;
                    if (_1054.y >= 0.0)
                    {
                        _1072 = _1054.xz;
                    }
                    else
                    {
                        _1072 = (vec2(1.0) - abs(_1054.zx)) * vec2((_1054.x < 0.0) ? (-1.0) : 1.0, (_1054.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _1096 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _1038), float(_955)) + ((((((_1072 * 0.5) + vec2(0.5)) * (_1044 - 2.0)) + vec2(1.0)) / vec2(_1044)) * _1038)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _762, clamp(_675 * 2.0, 0.0, 1.0));
                    _1097 = true;
                    break;
                }
                _955++;
                continue;
            }
            else
            {
                _1096 = _245;
                _1097 = false;
                break;
            }
        }
        if (_1097)
        {
            _1149 = _1096;
            break;
        }
        vec3 _1147;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _1106 = _800 * _800;
                _1147 = (((ambientCube[int(_800.x < 0.0)] * _1106.x) + (ambientCube[(_800.y < 0.0) ? 3 : 2] * _1106.y)) + (ambientCube[(_800.z < 0.0) ? 5 : 4] * _1106.z)).xyz;
                break;
            }
            float _1135 = _800.y;
            _1147 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_1135, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _691, 0.0199999995529651641845703125 + _691, _1135)));
            break;
        } while(false);
        _1149 = _1147 * _762;
        break;
    } while(false);
    vec3 _1152 = ((((_763 * (1.0 + (surfaceMoreSky + (_580 * paintLook.z)))) + (_793 * (_580 * paintLook.w))) * _677) + (_1149 * ((_685 * _813.x) + vec3(_813.y * clamp(50.0 * _685.y, 0.0, 1.0))))) * _950;
    vec3 _1162;
    if (surfaceGlow.w > 0.0)
    {
        _1162 = _1152 + (((_793 * surfaceGlow.w) * _677) * _950);
    }
    else
    {
        _1162 = _1152;
    }
    vec3 _1652;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _1177;
        int _1181;
        float _1408;
        do
        {
            _1177 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _1178 = dFdx(_1177);
            vec3 _1179 = dFdy(_1177);
            _1181 = shadowsEnabled;
            if (_1181 == 0)
            {
                _1408 = 0.0;
                break;
            }
            float _1185 = dot(_265, _690);
            if (_1185 <= 0.0)
            {
                _1408 = 1.0;
                break;
            }
            if (_1177.z > 1.0)
            {
                _1408 = 0.0;
                break;
            }
            float _1196 = 1.0 - (32.0 * shadowTexel);
            vec2 _1200 = _1177.xy - vec2(0.5);
            vec2 _1205 = abs((_1200 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _1209 = max(_1205.x, _1205.y) * 2.0;
            bool _1216;
            if (_1209 >= _1196)
            {
                _1216 = shadowCount > 1;
            }
            else
            {
                _1216 = false;
            }
            int _1217 = int(_1216);
            bool _1218 = false;
            bool _1219 = true;
            float _1235;
            if (!_1216)
            {
                _1235 = _1209;
            }
            else
            {
                vec2 _1230 = abs((_1200 * shadowAreas[1].x) + shadowAreas[1].yz);
                _1235 = max(_1230.x, _1230.y) * 2.0;
            }
            if (_1235 >= _1196)
            {
                _1408 = 0.0;
                break;
            }
            float _1244 = _1178.x;
            float _1245 = _1179.y;
            float _1247 = _1178.y;
            float _1248 = _1179.x;
            float _1251 = _1178.z;
            float _1253 = _1179.z;
            vec3 _1283 = vec3(_1178.xy * shadowAreas[_1217].x, _1251);
            vec3 _1288 = vec3(_1179.xy * shadowAreas[_1217].x, _1253);
            int _1291 = 0;
            int _1292 = 0;
            float _1298 = shadowTexel * 0.75;
            float _1299 = _1177.z - ((shadowTexelDepth / shadowAreas[_1217].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_1185 * _1185, 1.0)) / _1185, ((length(vec2((_1251 * _1245) - (_1247 * _1253), (_1244 * _1253) - (_1251 * _1248))) / max(abs((_1244 * _1245) - (_1247 * _1248)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _1305 = abs(_1283.xy) + abs(_1288.xy);
            float _1309 = max(max(_1305.x, _1305.y), 1.0000000116860974230803549289703e-07);
            float _1312 = min(1.0, (10.0 * shadowTexel) / _1309);
            float _1313 = 0.560000002384185791015625 * _1312;
            vec3 _1314 = _1283 * _1313;
            float _1315 = 0.189999997615814208984375 * _1312;
            vec3 _1316 = _1283 * _1315;
            vec3 _1317 = _1288 * _1313;
            vec3 _1318 = _1288 * _1315;
            float _1320 = shadowTexel * (-0.75);
            vec3 _1322 = (_1316 + _1317) + vec3(_1320, _1320, 0.0);
            vec2 _1326 = vec2(float(_1217 - 2 * (_1217 / 2)), 0.0) + vec3(((_1200 * shadowAreas[_1217].x) + vec2(0.5)) + shadowAreas[_1217].yz, _1299).xy;
            vec3 _1339 = (_1314 - _1318) + vec3(_1298, _1320, 0.0);
            vec3 _1353 = (_1318 - _1314) + vec3(_1320, _1298, 0.0);
            vec3 _1367 = (vec3(_1298, _1298, 0.0) - _1316) - _1317;
            float _1380 = 2.5 * shadowTexel;
            float _1391 = clamp(((((((textureLod(shadowMap, vec3((_1326 + _1322.xy) * shadowSpace, _1299 + min(_1322.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_1326 + _1339.xy) * shadowSpace, _1299 + min(_1339.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1326 + _1353.xy) * shadowSpace, _1299 + min(_1353.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_1326 + _1367.xy) * shadowSpace, _1299 + min(_1367.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _1380 / clamp(1.5 * _1309, shadowTexel * 0.3125, _1380), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _1392 = 2;
            int _1393 = 1;
            float _1407;
            if ((_1216 ? 2 : 1) < shadowCount)
            {
                _1407 = 1.0 - _1391;
            }
            else
            {
                _1407 = (1.0 - _1391) * clamp((_1196 - _1235) * 8.3333339691162109375, 0.0, 1.0);
            }
            _1408 = _1407;
            break;
        } while(false);
        float _1409 = 1.0 - _1408;
        bool _1416;
        if (_1181 != 0)
        {
            _1416 = shadowCount == 0;
        }
        else
        {
            _1416 = true;
        }
        bool _1422;
        if (!_1416)
        {
            _1422 = _1177.z > 1.0;
        }
        else
        {
            _1422 = true;
        }
        bool _1447;
        if (!_1422)
        {
            int _1428 = shadowCount - 1;
            vec2 _1437 = abs(((_1177.xy - vec2(0.5)) * shadowAreas[_1428].x) + shadowAreas[_1428].yz);
            _1447 = (max(_1437.x, _1437.y) * 2.0) >= (1.0 - (32.0 * shadowTexel));
        }
        else
        {
            _1447 = true;
        }
        float _1571;
        if (_1447)
        {
            float _1453 = max(tan(sunSize), 0.00200000009499490261077880859375);
            float _1455;
            _1455 = 1.0;
            float _1456;
            int _1458 = 0;
            for (;;)
            {
                bool _1468;
                if (_1458 < 16)
                {
                    _1468 = _1458 < capsuleCount;
                }
                else
                {
                    _1468 = false;
                }
                if (_1468)
                {
                    vec3 _1473 = capsuleBodies[_1458].xyz - pass_TEXCOORD0;
                    vec3 _1477 = _1473 - (_690 * clamp(dot(_1473, _690), 0.0, 10000.0));
                    if (dot(_1477, _1477) > (capsuleParts[_1458].z * capsuleParts[_1458].z))
                    {
                        _1456 = _1455;
                        int _1459 = _1458 + 1;
                        _1455 = _1456;
                        _1458 = _1459;
                        continue;
                    }
                    int _1487 = int(capsuleParts[_1458].x);
                    int _1490 = int(capsuleParts[_1458].y);
                    float _1492;
                    _1492 = _1455;
                    float _1493;
                    int _1495 = _1487;
                    for (;;)
                    {
                        bool _1504;
                        if (_1495 < (_1487 + _1490))
                        {
                            _1504 = _1495 < 96;
                        }
                        else
                        {
                            _1504 = false;
                        }
                        if (_1504)
                        {
                            float _1569;
                            do
                            {
                                vec3 _1512 = capsuleFrom[_1495].xyz - pass_TEXCOORD0;
                                vec3 _1516 = capsuleTo[_1495].xyz - capsuleFrom[_1495].xyz;
                                float _1518 = max(dot(_1516, _1516), 9.9999999392252902907785028219223e-09);
                                float _1519 = dot(_690, _1516);
                                float _1521 = dot(_1516, _1512);
                                float _1523 = _1518 - (_1519 * _1519);
                                vec3 _1528 = _1512 + (_1516 * clamp((-_1521) / _1518, 0.0, 1.0));
                                if (dot(_1528, _1528) < ((2.25 * capsuleFrom[_1495].w) * capsuleFrom[_1495].w))
                                {
                                    _1569 = 1.0;
                                    break;
                                }
                                float _1544;
                                if (_1523 > 9.9999999392252902907785028219223e-09)
                                {
                                    _1544 = clamp(((dot(_690, _1512) * _1518) - (_1519 * _1521)) / _1523, 0.0, 10000.0);
                                }
                                else
                                {
                                    _1544 = 0.0;
                                }
                                vec3 _1550 = _1512 + (_1516 * clamp(((_1519 * _1544) - _1521) / _1518, 0.0, 1.0));
                                float _1552 = clamp(dot(_690, _1550), 0.0, 10000.0);
                                float _1553 = max(_1552, capsuleFrom[_1495].w);
                                float _1557 = length(_1550 - (_690 * _1552)) / _1553;
                                float _1558 = capsuleFrom[_1495].w / _1553;
                                _1569 = 1.0 - clamp((min(_1557 + _1558, _1453) - max(_1557 - _1558, -_1453)) / (2.0 * _1453), 0.0, 1.0);
                                break;
                            } while(false);
                            _1493 = _1492 * _1569;
                            _1492 = _1493;
                            _1495++;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1456 = _1492;
                    int _1459 = _1458 + 1;
                    _1455 = _1456;
                    _1458 = _1459;
                    continue;
                }
                else
                {
                    break;
                }
            }
            _1571 = _1409 * _1455;
        }
        else
        {
            _1571 = _1409;
        }
        float _1572 = dot(_586, _690);
        vec3 _1575 = normalize(_690 + _648);
        vec3 _1576 = cross(_586, _1575);
        float _1578 = clamp(dot(_690, _1575), 0.0, 1.0);
        float _1581 = clamp(dot(_586, _1575), 0.0, 1.0) * _692;
        float _1585 = _692 / (dot(_1576, _1576) + (_1581 * _1581));
        float _1648;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _1648 = 1.0;
                break;
            }
            vec2 _1625 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _1627 = abs(_1625 - vec2(0.5));
            _1648 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _1625, 0.0).x, clamp((0.5 - max(_1627.x, _1627.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _1652 = _1162 + ((((sunColor * clamp(_1572, 0.0, 1.0)) * (_677 + (_685 * min((_1585 * _1585) / (max(_1578 * _1578, 0.100000001490116119384765625) * ((_692 * 4.0) + 2.0)), 64.0)))) + ((sunColor * _677) * (surfaceGlow.w * clamp(-_1572, 0.0, 1.0)))) * (_1571 * _1648));
    }
    else
    {
        _1652 = _1162;
    }
    vec3 _1654;
    _1654 = _1652;
    vec3 _1655;
    int _1657 = 0;
    for (;;)
    {
        bool _1667;
        if (_1657 < 32)
        {
            _1667 = _1657 < lightCount;
        }
        else
        {
            _1667 = false;
        }
        if (_1667)
        {
            vec3 _1672 = lightPlace[_1657].xyz - pass_TEXCOORD0;
            float _1673 = dot(_1672, _1672);
            float _1676 = lightPlace[_1657].w * lightPlace[_1657].w;
            if (_1673 < _1676)
            {
                int _1688 = int(lightColor[_1657].w) & 3;
                vec3 _1701;
                if (_1688 >= 2)
                {
                    _1701 = _1672 + (lightSide[_1657].xyz * clamp((-dot(_1672, lightSide[_1657].xyz)) / max(dot(lightSide[_1657].xyz, lightSide[_1657].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1701 = _1672;
                }
                float _1702 = dot(_1701, _1701);
                vec3 _1705 = _1701 * inversesqrt(max(_1702, 9.9999999747524270787835121154785e-07));
                float _1706 = _1673 / _1676;
                float _1709 = clamp(1.0 - (_1706 * _1706), 0.0, 1.0);
                float _1715 = (_1709 * _1709) / max(_1702, max(lightAim[_1657].w * lightAim[_1657].w, 0.00999999977648258209228515625));
                float _1739;
                if (_1688 == 1)
                {
                    float _1727 = clamp((dot(-_1705, lightAim[_1657].xyz) - lightSide[_1657].x) * lightSide[_1657].y, 0.0, 1.0);
                    _1739 = _1715 * (_1727 * _1727);
                }
                else
                {
                    float _1738;
                    if (_1688 == 2)
                    {
                        _1738 = _1715 * clamp(-dot(_1705, lightAim[_1657].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1738 = _1715;
                    }
                    _1739 = _1738;
                }
                bvec3 _1748 = bvec3((int(lightColor[_1657].w) & 64) != 0);
                vec3 _1753 = normalize(_1705 + _648);
                vec3 _1754 = cross(_586, _1753);
                float _1756 = clamp(dot(_1705, _1753), 0.0, 1.0);
                float _1759 = clamp(dot(_586, _1753), 0.0, 1.0) * _692;
                float _1763 = _692 / (dot(_1754, _1754) + (_1759 * _1759));
                vec3 _1775 = (min(lightColor[_1657].xyz * _1739, vec3(1000.0)) * clamp(dot(_586, _1705), 0.0, 1.0)) * (vec3(_1748.x ? vec3(0.0).x : _677.x, _1748.y ? vec3(0.0).y : _677.y, _1748.z ? vec3(0.0).z : _677.z) + (_685 * min((_1763 * _1763) / (max(_1756 * _1756, 0.100000001490116119384765625) * ((_692 * 4.0) + 2.0)), 64.0)));
                bool _1781;
                if (lightColor[_1657].w >= 128.0)
                {
                    _1781 = any(greaterThan(_1775, vec3(0.0)));
                }
                else
                {
                    _1781 = false;
                }
                vec3 _1910;
                if (_1781)
                {
                    float _1785 = max(length(_1672), 0.001000000047497451305389404296875);
                    vec3 _1787 = _1672 / vec3(_1785);
                    float _1792 = max(max(lightAim[_1657].w, 0.0199999995529651641845703125) / _1785, 0.00200000009499490261077880859375);
                    float _1794;
                    _1794 = 1.0;
                    float _1795;
                    int _1797 = 0;
                    for (;;)
                    {
                        bool _1807;
                        if (_1797 < 16)
                        {
                            _1807 = _1797 < capsuleCount;
                        }
                        else
                        {
                            _1807 = false;
                        }
                        if (_1807)
                        {
                            vec3 _1812 = capsuleBodies[_1797].xyz - pass_TEXCOORD0;
                            vec3 _1816 = _1812 - (_1787 * clamp(dot(_1812, _1787), 0.0, _1785));
                            if (dot(_1816, _1816) > (capsuleParts[_1797].z * capsuleParts[_1797].z))
                            {
                                _1795 = _1794;
                                int _1798 = _1797 + 1;
                                _1794 = _1795;
                                _1797 = _1798;
                                continue;
                            }
                            int _1826 = int(capsuleParts[_1797].x);
                            int _1829 = int(capsuleParts[_1797].y);
                            float _1831;
                            _1831 = _1794;
                            float _1832;
                            int _1834 = _1826;
                            for (;;)
                            {
                                bool _1843;
                                if (_1834 < (_1826 + _1829))
                                {
                                    _1843 = _1834 < 96;
                                }
                                else
                                {
                                    _1843 = false;
                                }
                                if (_1843)
                                {
                                    float _1908;
                                    do
                                    {
                                        vec3 _1851 = capsuleFrom[_1834].xyz - pass_TEXCOORD0;
                                        vec3 _1855 = capsuleTo[_1834].xyz - capsuleFrom[_1834].xyz;
                                        float _1857 = max(dot(_1855, _1855), 9.9999999392252902907785028219223e-09);
                                        float _1858 = dot(_1787, _1855);
                                        float _1860 = dot(_1855, _1851);
                                        float _1862 = _1857 - (_1858 * _1858);
                                        vec3 _1867 = _1851 + (_1855 * clamp((-_1860) / _1857, 0.0, 1.0));
                                        if (dot(_1867, _1867) < ((2.25 * capsuleFrom[_1834].w) * capsuleFrom[_1834].w))
                                        {
                                            _1908 = 1.0;
                                            break;
                                        }
                                        float _1883;
                                        if (_1862 > 9.9999999392252902907785028219223e-09)
                                        {
                                            _1883 = clamp(((dot(_1787, _1851) * _1857) - (_1858 * _1860)) / _1862, 0.0, _1785);
                                        }
                                        else
                                        {
                                            _1883 = 0.0;
                                        }
                                        vec3 _1889 = _1851 + (_1855 * clamp(((_1858 * _1883) - _1860) / _1857, 0.0, 1.0));
                                        float _1891 = clamp(dot(_1787, _1889), 0.0, _1785);
                                        float _1892 = max(_1891, capsuleFrom[_1834].w);
                                        float _1896 = length(_1889 - (_1787 * _1891)) / _1892;
                                        float _1897 = capsuleFrom[_1834].w / _1892;
                                        _1908 = 1.0 - clamp((min(_1896 + _1897, _1792) - max(_1896 - _1897, -_1792)) / (2.0 * _1792), 0.0, 1.0);
                                        break;
                                    } while(false);
                                    _1832 = _1831 * _1908;
                                    _1831 = _1832;
                                    _1834++;
                                    continue;
                                }
                                else
                                {
                                    break;
                                }
                            }
                            _1795 = _1831;
                            int _1798 = _1797 + 1;
                            _1794 = _1795;
                            _1797 = _1798;
                            continue;
                        }
                        else
                        {
                            break;
                        }
                    }
                    _1910 = _1775 * _1794;
                }
                else
                {
                    _1910 = _1775;
                }
                _1655 = _1654 + _1910;
            }
            else
            {
                _1655 = _1654;
            }
            _1654 = _1655;
            _1657++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1930;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1923 = texture(texture5, pass_TEXCOORD1).xyz;
        _1930 = surfaceGlow.xyz * (_1923 * ((_1923 * ((_1923 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1930 = surfaceGlow.xyz;
    }
    vec3 _1934 = (_1654 + _1930) * exposure;
    vec3 _2007;
    do
    {
        if (airHides.y <= 0.0)
        {
            _2007 = _1934;
            break;
        }
        vec3 _1942 = pass_TEXCOORD0 - viewPos;
        float _1944 = max(length(_1942), 0.001000000047497451305389404296875);
        float _1946 = dot(_1942, sunDirection) / _1944;
        float _1949 = airAhead * airAhead;
        float _1955 = inversesqrt(max((1.0 + _1949) - ((2.0 * airAhead) * _1946), 9.9999997473787516355514526367188e-05));
        float _1984 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1987 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1988 = _1987 - _1984;
        float _2002;
        if (abs(_1988) > 0.001000000047497451305389404296875)
        {
            _2002 = (exp(-_1984) - exp(-_1987)) / _1988;
        }
        else
        {
            _2002 = exp(-_1984);
        }
        _2007 = mix(((airEven * (1.0 + (_1946 * _1946))) + (airForward * ((((1.0 - _1949) * _1955) * _1955) * _1955))) + airAround, _1934, exp((-airHides) * (_1944 * _2002)));
        break;
    } while(false);
    vec3 _2045;
    if (isUnbounded != 0)
    {
        _2045 = _2007;
    }
    else
    {
        vec3 _2044;
        do
        {
            float _2020 = max(_2007.x, max(_2007.y, _2007.z));
            if (_2020 < 0.7599999904632568359375)
            {
                _2044 = _2007;
                break;
            }
            float _2026 = 1.0 - (0.0576000027358531951904296875 / (_2020 + (-0.519999980926513671875)));
            _2044 = mix(mix(vec3(_2026), (_2007 * _2026) / vec3(_2020), vec3(1.0 / ((0.1500000059604644775390625 * (_2020 - _2026)) + 1.0))), mix(_2007, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_2007, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _2007)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _2045 = _2044;
    }
    bool _2050;
    vec3 _2068;
    do
    {
        _2050 = mistAhead.w <= 0.0;
        if (_2050)
        {
            _2068 = viewPos;
            break;
        }
        vec3 _2055 = pass_TEXCOORD0 - mistEye;
        _2068 = mistEye + (_2055 * min(1.0 / max(dot(_2055, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _2140;
    do
    {
        if (fogThickness <= 0.0)
        {
            _2140 = _2045;
            break;
        }
        vec3 _2076 = pass_TEXCOORD0 - _2068;
        float _2081 = sqrt(dot(_2076, _2076) * dot(sunDirection.xz, sunDirection.xz));
        float _2090;
        if (_2081 > 9.9999997473787516355514526367188e-05)
        {
            _2090 = clamp(dot(_2076.xz, sunDirection.xz) / _2081, 0.0, 1.0);
        }
        else
        {
            _2090 = 0.0;
        }
        float _2117 = max((_2068.y - fogFloor) * fogThinning, -4.0);
        float _2120 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _2121 = _2120 - _2117;
        float _2135;
        if (abs(_2121) > 0.001000000047497451305389404296875)
        {
            _2135 = (exp(-_2117) - exp(-_2120)) / _2121;
        }
        else
        {
            _2135 = exp(-_2117);
        }
        _2140 = mix(mix(fogColor, fogSunColor, vec3(_2090)) + (fogGlow * pow(clamp(dot(normalize(_2076), sunDirection), 0.0, 1.0), 12.0)), _2045, vec3(exp(((-fogThickness) * length(_2076)) * _2135)));
        break;
    } while(false);
    vec3 _2274;
    do
    {
        if (_2050)
        {
            _2274 = _2140;
            break;
        }
        vec3 _2147 = pass_TEXCOORD0 - mistEye;
        float _2151 = dot(_2147, mistAhead.xyz);
        vec2 _2165 = vec2(0.5) + ((vec2(dot(_2147, mistAcross.xyz), dot(_2147, mistUpward.xyz)) * 0.5) / vec2(max(_2151, 9.9999997473787516355514526367188e-05)));
        float _2173 = sqrt(clamp(_2151 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _2176 = floor(_2173 + (-0.5));
        float _2177 = (_2173 - 1.0) - _2176;
        float _2178 = _2176 - 1.0;
        vec4 _2203;
        do
        {
            if (_2178 < 0.0)
            {
                _2203 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2193 = mistTile.xy * 0.5;
            _2203 = textureLod(mistMap, (vec2(_2178 - mistTile.z * trunc(_2178 / mistTile.z), floor(_2178 / mistTile.z)) + clamp(_2165, _2193, vec2(1.0) - _2193)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2204 = 0.5 - _2177;
        float _2210 = min(_2176 + 1.0, mistUpward.w - 1.0);
        vec4 _2235;
        do
        {
            if (_2210 < 0.0)
            {
                _2235 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2225 = mistTile.xy * 0.5;
            _2235 = textureLod(mistMap, (vec2(_2210 - mistTile.z * trunc(_2210 / mistTile.z), floor(_2210 / mistTile.z)) + clamp(_2165, _2225, vec2(1.0) - _2225)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _2236 = 0.5 + _2177;
        vec4 _2264;
        do
        {
            if (_2176 < 0.0)
            {
                _2264 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _2254 = mistTile.xy * 0.5;
            _2264 = textureLod(mistMap, (vec2(_2176 - mistTile.z * trunc(_2176 / mistTile.z), floor(_2176 / mistTile.z)) + clamp(_2165, _2254, vec2(1.0) - _2254)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _2269 = ((_2203 * ((0.5 * _2204) * _2204)) + (_2264 * (0.75 - (_2177 * _2177)))) + (_2235 * ((0.5 * _2236) * _2236));
        _2274 = (_2140 * _2269.w) + _2269.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_2274, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), 1.0);
}
