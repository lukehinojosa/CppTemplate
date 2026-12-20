// Made from lit_plain_mist_rooms.frag.hlsl by tools/build_shaders.py; edit that file instead. bd506fd407498d7e
vec3 _208;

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
uniform sampler2D bakedMap;
uniform sampler2D reflectionMap;
uniform sampler2DShadow shadowMap;
uniform sampler2D cloudShadeMap;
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
    vec4 _228 = texture(texture0, pass_TEXCOORD1);
    vec4 _233 = (_228 * colDiffuse) * clamp(pass_TEXCOORD2, vec4(0.0), vec4(1.0));
    vec3 _234 = _233.xyz;
    vec3 _239 = _234 * ((_234 * ((_234 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125));
    vec3 _244 = normalize(pass_TEXCOORD3);
    vec3 _248 = normalize(viewPos - pass_TEXCOORD0);
    float _261;
    if ((surfaceMaps & 1) != 0)
    {
        _261 = surfaceNumbers.x * texture(texture1, pass_TEXCOORD1).x;
    }
    else
    {
        _261 = surfaceNumbers.x;
    }
    float _272;
    if ((surfaceMaps & 4) != 0)
    {
        _272 = surfaceNumbers.y * texture(texture3, pass_TEXCOORD1).x;
    }
    else
    {
        _272 = surfaceNumbers.y;
    }
    float _282;
    if ((surfaceMaps & 8) != 0)
    {
        _282 = texture(texture4, pass_TEXCOORD1).x;
    }
    else
    {
        _282 = 1.0;
    }
    vec3 _334;
    if ((surfaceMaps & 2) != 0)
    {
        vec3 _297 = ((texture(texture2, pass_TEXCOORD1).xyz * 2.0) - vec3(1.0)) * vec3(surfaceNumbers.z, surfaceNumbers.z, 1.0);
        vec3 _298 = dFdx(pass_TEXCOORD0);
        vec2 _300 = dFdx(pass_TEXCOORD1);
        vec2 _301 = dFdy(pass_TEXCOORD1);
        vec3 _302 = cross(dFdy(pass_TEXCOORD0), _244);
        vec3 _303 = cross(_244, _298);
        vec3 _308 = (_302 * _300.x) + (_303 * _301.x);
        vec3 _313 = (_302 * _300.y) + (_303 * _301.y);
        float _322 = inversesqrt(max(max(dot(_308, _308), dot(_313, _313)), 9.9999996826552253889678874634872e-21)) * ((dot(_298, _302) < 0.0) ? (-1.0) : 1.0);
        _334 = normalize((((_308 * _322) * _297.x) - ((_313 * _322) * _297.y)) + (_244 * _297.z));
    }
    else
    {
        _334 = _244;
    }
    float _335 = clamp(_272, 0.07999999821186065673828125, 1.0);
    vec3 _336 = dFdx(_334);
    vec3 _337 = dFdy(_334);
    float _342 = _335 * _335;
    float _348 = sqrt(sqrt(clamp((_342 * _342) + min(0.25 * (dot(_336, _336) + dot(_337, _337)), 0.180000007152557373046875), 0.0, 1.0)));
    vec3 _350 = _239 * (1.0 - _261);
    vec3 _352 = mix(vec3(0.039999999105930328369140625), _239, vec3(_261));
    vec3 _357 = normalize(sunDirection);
    float _358 = _348 * _348;
    float _359 = max(_358, 0.02999999932944774627685546875);
    vec3 _360 = _334 * _334;
    vec3 _384 = (((ambientCube[int(_334.x < 0.0)] * _360.x) + (ambientCube[(_334.y < 0.0) ? 3 : 2] * _360.y)) + (ambientCube[(_334.z < 0.0) ? 5 : 4] * _360.z)).xyz;
    float _432;
    vec3 _433;
    if ((surfaceMaps & 32) != 0)
    {
        vec3 _393 = texture(bakedMap, pass_TEXCOORD5).xyz;
        vec3 _398 = _244 * _244;
        vec3 _426 = ((_393 * _393) * bakedRange) * clamp(_384 / max((((ambientCube[int(_244.x < 0.0)] * _398.x) + (ambientCube[(_244.y < 0.0) ? 3 : 2] * _398.y)) + (ambientCube[(_244.z < 0.0) ? 5 : 4] * _398.z)).xyz, vec3(9.9999997473787516355514526367188e-05)), vec3(0.4000000059604644775390625), vec3(1.60000002384185791015625));
        _432 = clamp(dot(_426, vec3(0.333000004291534423828125)) / max(dot(_384, vec3(0.333000004291534423828125)), 9.9999997473787516355514526367188e-05), 0.0, 1.0);
        _433 = _426;
    }
    else
    {
        _432 = 1.0;
        _433 = _384;
    }
    vec3 _435 = reflect(-_248, _334);
    vec4 _437 = (vec4(-1.0, -0.0274999998509883880615234375, -0.572000026702880859375, 0.02199999988079071044921875) * _348) + vec4(1.0, 0.0425000004470348358154296875, 1.03999996185302734375, -0.039999999105930328369140625);
    float _438 = _437.x;
    vec2 _448 = (vec2(-1.03999996185302734375, 1.03999996185302734375) * ((min(_438 * _438, exp2((-9.27999973297119140625) * max(dot(_334, _248), 0.001000000047497451305389404296875))) * _438) + _437.y)) + _437.zw;
    vec3 _656;
    do
    {
        vec3 _603;
        bool _604;
        int _462 = 0;
        for (;;)
        {
            bool _473;
            if (_462 < 4)
            {
                _473 = _462 < roomCount;
            }
            else
            {
                _473 = false;
            }
            if (_473)
            {
                bool _489;
                if (all(greaterThan(pass_TEXCOORD0, roomLow[_462].xyz - vec3(0.0500000007450580596923828125))))
                {
                    _489 = all(lessThan(pass_TEXCOORD0, roomHigh[_462].xyz + vec3(0.0500000007450580596923828125)));
                }
                else
                {
                    _489 = false;
                }
                if (_489)
                {
                    float _496 = _435.x;
                    float _503;
                    if (_496 < 0.0)
                    {
                        _503 = min(_496, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _503 = max(_496, 9.9999997473787516355514526367188e-06);
                    }
                    float _504 = _435.y;
                    float _511;
                    if (_504 < 0.0)
                    {
                        _511 = min(_504, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _511 = max(_504, 9.9999997473787516355514526367188e-06);
                    }
                    float _512 = _435.z;
                    float _519;
                    if (_512 < 0.0)
                    {
                        _519 = min(_512, -9.9999997473787516355514526367188e-06);
                    }
                    else
                    {
                        _519 = max(_512, 9.9999997473787516355514526367188e-06);
                    }
                    vec3 _520 = vec3(_503, _511, _519);
                    vec3 _528 = max((roomLow[_462].xyz - pass_TEXCOORD0) / _520, (roomHigh[_462].xyz - pass_TEXCOORD0) / _520);
                    vec3 _541 = normalize((pass_TEXCOORD0 + (_520 * max(min(_528.x, min(_528.y, _528.z)), 0.0))) - roomPlace[_462].xyz);
                    float _545 = exp2(-floor((clamp((_348 - 0.07999999821186065673828125) * 1.086956501007080078125, 0.0, 1.0) * 5.0) + 0.5));
                    float _551 = reflectionSize * _545;
                    vec3 _561 = _541 / vec3((abs(_541.x) + abs(_541.y)) + abs(_541.z));
                    vec2 _579;
                    if (_561.y >= 0.0)
                    {
                        _579 = _561.xz;
                    }
                    else
                    {
                        _579 = (vec2(1.0) - abs(_561.zx)) * vec2((_561.x < 0.0) ? (-1.0) : 1.0, (_561.z < 0.0) ? (-1.0) : 1.0);
                    }
                    _603 = textureLod(reflectionMap, (vec2(2.0 - (2.0 * _545), float(_462)) + ((((((_579 * 0.5) + vec2(0.5)) * (_551 - 2.0)) + vec2(1.0)) / vec2(_551)) * _545)) / vec2(2.0, reflectionRows), 0.0).xyz * mix(1.0, _432, clamp(_348 * 2.0, 0.0, 1.0));
                    _604 = true;
                    break;
                }
                _462++;
                continue;
            }
            else
            {
                _603 = _208;
                _604 = false;
                break;
            }
        }
        if (_604)
        {
            _656 = _603;
            break;
        }
        vec3 _654;
        do
        {
            if (bakedRange > 0.0)
            {
                vec3 _613 = _435 * _435;
                _654 = (((ambientCube[int(_435.x < 0.0)] * _613.x) + (ambientCube[(_435.y < 0.0) ? 3 : 2] * _613.y)) + (ambientCube[(_435.z < 0.0) ? 5 : 4] * _613.z)).xyz;
                break;
            }
            float _642 = _435.y;
            _654 = mix(skyBelow, mix(skyLevel, skyAbove, vec3(sqrt(clamp(_642, 0.0, 1.0)))), vec3(smoothstep((-0.0199999995529651641845703125) - _358, 0.0199999995529651641845703125 + _358, _642)));
            break;
        } while(false);
        _656 = _654 * _432;
        break;
    } while(false);
    vec3 _659 = ((_433 * _350) + (_656 * ((_352 * _448.x) + vec3(_448.y * clamp(50.0 * _352.y, 0.0, 1.0))))) * _282;
    vec3 _982;
    if (any(greaterThan(sunColor, vec3(0.0))))
    {
        vec3 _669 = normalize(_357 + _248);
        vec3 _670 = cross(_334, _669);
        float _672 = clamp(dot(_357, _669), 0.0, 1.0);
        float _675 = clamp(dot(_334, _669), 0.0, 1.0) * _359;
        float _679 = _359 / (dot(_670, _670) + (_675 * _675));
        float _931;
        do
        {
            vec3 _700 = ((pass_TEXCOORD4.xyz / vec3(pass_TEXCOORD4.w)) * 0.5) + vec3(0.5);
            vec3 _701 = dFdx(_700);
            vec3 _702 = dFdy(_700);
            if (shadowsEnabled == 0)
            {
                _931 = 0.0;
                break;
            }
            float _708 = dot(_244, _357);
            if (_708 <= 0.0)
            {
                _931 = 1.0;
                break;
            }
            float _712 = _700.z;
            if (_712 > 1.0)
            {
                _931 = 0.0;
                break;
            }
            float _719 = 1.0 - (20.0 * shadowTexel);
            vec2 _723 = _700.xy - vec2(0.5);
            vec2 _728 = abs((_723 * shadowAreas[0].x) + shadowAreas[0].yz);
            float _732 = max(_728.x, _728.y) * 2.0;
            bool _739;
            if (_732 >= _719)
            {
                _739 = shadowCount > 1;
            }
            else
            {
                _739 = false;
            }
            int _740 = int(_739);
            bool _741 = false;
            bool _742 = true;
            float _758;
            if (!_739)
            {
                _758 = _732;
            }
            else
            {
                vec2 _753 = abs((_723 * shadowAreas[1].x) + shadowAreas[1].yz);
                _758 = max(_753.x, _753.y) * 2.0;
            }
            if (_758 >= _719)
            {
                _931 = 0.0;
                break;
            }
            float _767 = _701.x;
            float _768 = _702.y;
            float _770 = _701.y;
            float _771 = _702.x;
            float _774 = _701.z;
            float _776 = _702.z;
            vec3 _806 = vec3(_701.xy * shadowAreas[_740].x, _774);
            vec3 _811 = vec3(_702.xy * shadowAreas[_740].x, _776);
            int _814 = 0;
            int _815 = 0;
            float _821 = shadowTexel * 0.75;
            float _822 = _712 - ((shadowTexelDepth / shadowAreas[_740].x) * (1.0 + (2.5 * min(max(sqrt(1.0 - min(_708 * _708, 1.0)) / _708, ((length(vec2((_774 * _768) - (_770 * _776), (_767 * _776) - (_774 * _771))) / max(abs((_767 * _768) - (_770 * _771)), 9.9999999600419720025001879548654e-13)) * shadowTexel) / shadowTexelDepth), 40.0))));
            vec2 _828 = abs(_806.xy) + abs(_811.xy);
            float _832 = max(max(_828.x, _828.y), 1.0000000116860974230803549289703e-07);
            float _835 = min(1.0, (10.0 * shadowTexel) / _832);
            float _836 = 0.560000002384185791015625 * _835;
            vec3 _837 = _806 * _836;
            float _838 = 0.189999997615814208984375 * _835;
            vec3 _839 = _806 * _838;
            vec3 _840 = _811 * _836;
            vec3 _841 = _811 * _838;
            float _843 = shadowTexel * (-0.75);
            vec3 _845 = (_839 + _840) + vec3(_843, _843, 0.0);
            vec2 _849 = vec2(float(_740 - 2 * (_740 / 2)), 0.0) + vec3(((_723 * shadowAreas[_740].x) + vec2(0.5)) + shadowAreas[_740].yz, _822).xy;
            vec3 _862 = (_837 - _841) + vec3(_821, _843, 0.0);
            vec3 _876 = (_841 - _837) + vec3(_843, _821, 0.0);
            vec3 _890 = (vec3(_821, _821, 0.0) - _839) - _840;
            float _903 = 2.5 * shadowTexel;
            float _914 = clamp(((((((textureLod(shadowMap, vec3((_849 + _845.xy) * shadowSpace, _822 + min(_845.z, 0.0)), 0.0) + textureLod(shadowMap, vec3((_849 + _862.xy) * shadowSpace, _822 + min(_862.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_849 + _876.xy) * shadowSpace, _822 + min(_876.z, 0.0)), 0.0)) + textureLod(shadowMap, vec3((_849 + _890.xy) * shadowSpace, _822 + min(_890.z, 0.0)), 0.0)) * 0.25) - 0.5) * mix(1.0, _903 / clamp(1.5 * _832, shadowTexel * 0.3125, _903), shadowSharpness)) + 0.5, 0.0, 1.0);
            int _915 = 2;
            int _916 = 1;
            float _930;
            if ((_739 ? 2 : 1) < shadowCount)
            {
                _930 = 1.0 - _914;
            }
            else
            {
                _930 = (1.0 - _914) * clamp((_719 - _758) * 8.3333339691162109375, 0.0, 1.0);
            }
            _931 = _930;
            break;
        } while(false);
        float _978;
        do
        {
            if (cloudShadePlace.z <= 0.0)
            {
                _978 = 1.0;
                break;
            }
            vec2 _955 = ((pass_TEXCOORD0.xz - (cloudShadeLook.xy * (pass_TEXCOORD0.y - cloudShadeLook.z))) - cloudShadePlace.xy) * cloudShadePlace.z;
            vec2 _957 = abs(_955 - vec2(0.5));
            _978 = mix(mix(cloudShadePlace.w, textureLod(cloudShadeMap, _955, 0.0).x, clamp((0.5 - max(_957.x, _957.y)) * 10.0, 0.0, 1.0)), 1.0, clamp((pass_TEXCOORD0.y - cloudShadeLook.w) * 0.00200000009499490261077880859375, 0.0, 1.0));
            break;
        } while(false);
        _982 = _659 + (((sunColor * clamp(dot(_334, _357), 0.0, 1.0)) * (_350 + (_352 * min((_679 * _679) / (max(_672 * _672, 0.100000001490116119384765625) * ((_359 * 4.0) + 2.0)), 64.0)))) * ((1.0 - _931) * _978));
    }
    else
    {
        _982 = _659;
    }
    vec3 _984;
    _984 = _982;
    vec3 _985;
    int _987 = 0;
    for (;;)
    {
        bool _997;
        if (_987 < 32)
        {
            _997 = _987 < lightCount;
        }
        else
        {
            _997 = false;
        }
        if (_997)
        {
            vec3 _1002 = lightPlace[_987].xyz - pass_TEXCOORD0;
            float _1003 = dot(_1002, _1002);
            float _1006 = lightPlace[_987].w * lightPlace[_987].w;
            if (_1003 < _1006)
            {
                int _1017 = int(lightColor[_987].w);
                int _1018 = _1017 & 3;
                vec3 _1031;
                if (_1018 >= 2)
                {
                    _1031 = _1002 + (lightSide[_987].xyz * clamp((-dot(_1002, lightSide[_987].xyz)) / max(dot(lightSide[_987].xyz, lightSide[_987].xyz), 9.9999999747524270787835121154785e-07), -1.0, 1.0));
                }
                else
                {
                    _1031 = _1002;
                }
                float _1032 = dot(_1031, _1031);
                vec3 _1035 = _1031 * inversesqrt(max(_1032, 9.9999999747524270787835121154785e-07));
                float _1036 = _1003 / _1006;
                float _1039 = clamp(1.0 - (_1036 * _1036), 0.0, 1.0);
                float _1045 = (_1039 * _1039) / max(_1032, max(lightAim[_987].w * lightAim[_987].w, 0.00999999977648258209228515625));
                float _1069;
                if (_1018 == 1)
                {
                    float _1057 = clamp((dot(-_1035, lightAim[_987].xyz) - lightSide[_987].x) * lightSide[_987].y, 0.0, 1.0);
                    _1069 = _1045 * (_1057 * _1057);
                }
                else
                {
                    float _1068;
                    if (_1018 == 2)
                    {
                        _1068 = _1045 * clamp(-dot(_1035, lightAim[_987].xyz), 0.0, 1.0);
                    }
                    else
                    {
                        _1068 = _1045;
                    }
                    _1069 = _1068;
                }
                bvec3 _1072 = bvec3((_1017 & 64) != 0);
                vec3 _1080 = normalize(_1035 + _248);
                vec3 _1081 = cross(_334, _1080);
                float _1083 = clamp(dot(_1035, _1080), 0.0, 1.0);
                float _1086 = clamp(dot(_334, _1080), 0.0, 1.0) * _359;
                float _1090 = _359 / (dot(_1081, _1081) + (_1086 * _1086));
                _985 = _984 + ((min(lightColor[_987].xyz * _1069, vec3(1000.0)) * clamp(dot(_334, _1035), 0.0, 1.0)) * (vec3(_1072.x ? vec3(0.0).x : _350.x, _1072.y ? vec3(0.0).y : _350.y, _1072.z ? vec3(0.0).z : _350.z) + (_352 * min((_1090 * _1090) / (max(_1083 * _1083, 0.100000001490116119384765625) * ((_359 * 4.0) + 2.0)), 64.0))));
            }
            else
            {
                _985 = _984;
            }
            _984 = _985;
            _987++;
            continue;
        }
        else
        {
            break;
        }
    }
    vec3 _1122;
    if ((surfaceMaps & 16) != 0)
    {
        vec3 _1115 = texture(texture5, pass_TEXCOORD1).xyz;
        _1122 = surfaceGlow.xyz * (_1115 * ((_1115 * ((_1115 * 0.305306017398834228515625) + vec3(0.6821711063385009765625))) + vec3(0.01252287812530994415283203125)));
    }
    else
    {
        _1122 = surfaceGlow.xyz;
    }
    vec3 _1126 = (_984 + _1122) * exposure;
    vec3 _1199;
    do
    {
        if (airHides.y <= 0.0)
        {
            _1199 = _1126;
            break;
        }
        vec3 _1134 = pass_TEXCOORD0 - viewPos;
        float _1136 = max(length(_1134), 0.001000000047497451305389404296875);
        float _1138 = dot(_1134, sunDirection) / _1136;
        float _1141 = airAhead * airAhead;
        float _1147 = inversesqrt(max((1.0 + _1141) - ((2.0 * airAhead) * _1138), 9.9999997473787516355514526367188e-05));
        float _1176 = max((viewPos.y - airFloor) * airThinning, -4.0);
        float _1179 = max((pass_TEXCOORD0.y - airFloor) * airThinning, -4.0);
        float _1180 = _1179 - _1176;
        float _1194;
        if (abs(_1180) > 0.001000000047497451305389404296875)
        {
            _1194 = (exp(-_1176) - exp(-_1179)) / _1180;
        }
        else
        {
            _1194 = exp(-_1176);
        }
        _1199 = mix(((airEven * (1.0 + (_1138 * _1138))) + (airForward * ((((1.0 - _1141) * _1147) * _1147) * _1147))) + airAround, _1126, exp((-airHides) * (_1136 * _1194)));
        break;
    } while(false);
    vec3 _1237;
    if (isUnbounded != 0)
    {
        _1237 = _1199;
    }
    else
    {
        vec3 _1236;
        do
        {
            float _1212 = max(_1199.x, max(_1199.y, _1199.z));
            if (_1212 < 0.7599999904632568359375)
            {
                _1236 = _1199;
                break;
            }
            float _1218 = 1.0 - (0.0576000027358531951904296875 / (_1212 + (-0.519999980926513671875)));
            _1236 = mix(mix(vec3(_1218), (_1199 * _1218) / vec3(_1212), vec3(1.0 / ((0.1500000059604644775390625 * (_1212 - _1218)) + 1.0))), mix(_1199, vec3(1.0) - (vec3(0.0576000027358531951904296875) / (max(_1199, vec3(0.7599999904632568359375)) + vec3(-0.519999980926513671875))), step(vec3(0.7599999904632568359375), _1199)), vec3(0.699999988079071044921875));
            break;
        } while(false);
        _1237 = _1236;
    }
    bool _1242;
    vec3 _1260;
    do
    {
        _1242 = mistAhead.w <= 0.0;
        if (_1242)
        {
            _1260 = viewPos;
            break;
        }
        vec3 _1247 = pass_TEXCOORD0 - mistEye;
        _1260 = mistEye + (_1247 * min(1.0 / max(dot(_1247, mistAhead.xyz) * mistAcross.w, 9.9999999747524270787835121154785e-07), 1.0));
        break;
    } while(false);
    vec3 _1332;
    do
    {
        if (fogThickness <= 0.0)
        {
            _1332 = _1237;
            break;
        }
        vec3 _1268 = pass_TEXCOORD0 - _1260;
        float _1273 = sqrt(dot(_1268, _1268) * dot(sunDirection.xz, sunDirection.xz));
        float _1282;
        if (_1273 > 9.9999997473787516355514526367188e-05)
        {
            _1282 = clamp(dot(_1268.xz, sunDirection.xz) / _1273, 0.0, 1.0);
        }
        else
        {
            _1282 = 0.0;
        }
        float _1309 = max((_1260.y - fogFloor) * fogThinning, -4.0);
        float _1312 = max((pass_TEXCOORD0.y - fogFloor) * fogThinning, -4.0);
        float _1313 = _1312 - _1309;
        float _1327;
        if (abs(_1313) > 0.001000000047497451305389404296875)
        {
            _1327 = (exp(-_1309) - exp(-_1312)) / _1313;
        }
        else
        {
            _1327 = exp(-_1309);
        }
        _1332 = mix(mix(fogColor, fogSunColor, vec3(_1282)) + (fogGlow * pow(clamp(dot(normalize(_1268), sunDirection), 0.0, 1.0), 12.0)), _1237, vec3(exp(((-fogThickness) * length(_1268)) * _1327)));
        break;
    } while(false);
    vec3 _1466;
    do
    {
        if (_1242)
        {
            _1466 = _1332;
            break;
        }
        vec3 _1339 = pass_TEXCOORD0 - mistEye;
        float _1343 = dot(_1339, mistAhead.xyz);
        vec2 _1357 = vec2(0.5) + ((vec2(dot(_1339, mistAcross.xyz), dot(_1339, mistUpward.xyz)) * 0.5) / vec2(max(_1343, 9.9999997473787516355514526367188e-05)));
        float _1365 = sqrt(clamp(_1343 * mistAcross.w, 0.0, 1.0)) * mistUpward.w;
        float _1368 = floor(_1365 + (-0.5));
        float _1369 = (_1365 - 1.0) - _1368;
        float _1370 = _1368 - 1.0;
        vec4 _1395;
        do
        {
            if (_1370 < 0.0)
            {
                _1395 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1385 = mistTile.xy * 0.5;
            _1395 = textureLod(mistMap, (vec2(_1370 - mistTile.z * trunc(_1370 / mistTile.z), floor(_1370 / mistTile.z)) + clamp(_1357, _1385, vec2(1.0) - _1385)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1396 = 0.5 - _1369;
        float _1402 = min(_1368 + 1.0, mistUpward.w - 1.0);
        vec4 _1427;
        do
        {
            if (_1402 < 0.0)
            {
                _1427 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1417 = mistTile.xy * 0.5;
            _1427 = textureLod(mistMap, (vec2(_1402 - mistTile.z * trunc(_1402 / mistTile.z), floor(_1402 / mistTile.z)) + clamp(_1357, _1417, vec2(1.0) - _1417)) / mistTile.zw, 0.0);
            break;
        } while(false);
        float _1428 = 0.5 + _1369;
        vec4 _1456;
        do
        {
            if (_1368 < 0.0)
            {
                _1456 = vec4(0.0, 0.0, 0.0, 1.0);
                break;
            }
            vec2 _1446 = mistTile.xy * 0.5;
            _1456 = textureLod(mistMap, (vec2(_1368 - mistTile.z * trunc(_1368 / mistTile.z), floor(_1368 / mistTile.z)) + clamp(_1357, _1446, vec2(1.0) - _1446)) / mistTile.zw, 0.0);
            break;
        } while(false);
        vec4 _1461 = ((_1395 * ((0.5 * _1396) * _1396)) + (_1456 * (0.75 - (_1369 * _1369)))) + (_1427 * ((0.5 * _1428) * _1428));
        _1466 = (_1332 * _1461.w) + _1461.xyz;
        break;
    } while(false);
    finalColor = vec4(max((pow(max(_1466, vec3(0.0)), vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875), vec3(0.0)), _233.w);
}
